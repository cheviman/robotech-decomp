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
	x86_rep_stos32(PlayerFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(PlayerFamily_VA) = PlayerText_VA;
	GameObjectFamily_startup(PlayerFamily_VA) = 0u;
	GameObjectFamily_shutdown(PlayerFamily_VA) = 0u;
	GameObjectFamily_version(PlayerFamily_VA) = 0u;
	GameObjectFamily_type_count(PlayerFamily_VA) = 1u;
	Player_Register(PlayerFamily_VA);
	PlayerCount = 0u;
	GameObjectRegisterFamily(1u, PlayerFamily_VA);
}

/* Gives a player its unit and pad port, and tells the unit that the player is now its controller. */
void PlayerSetUnitHandle(uint32_t player_handle, uint32_t entity_handle, uint32_t port)
{
	uint32_t entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle_2 = 0, port_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_handle_2, &player, &ignored);
	else
		player = GameObjectLastObject;
	entity_handle_2 = entity_handle;
	port_2 = port;
	Player_entity_handle(player) = entity_handle_2;
	Player_pad(player) = port_2;
	GameObjectSendMessage(0x3E8u, player_handle_2, entity_handle_2, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
}

/* Runs a player's read_pad function, which turns the pad into the unit's controls for this update. */
uint32_t PlayerReadPad(uint32_t player_handle)
{
	uint32_t ignored = 0, player = 0, player_handle_2 = 0, result = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_handle_2, &player, &ignored);
	else
		player = GameObjectLastObject;
	result = Player_read_pad(player);
	if (result != 0u)
		result = x86_icall(result, 0x000177D9u, 0x000177DBu, 1, player_handle_2);
	return result;
}

/* Draws a player's view. In split screen, while the view is the sniper view, it first hides the player's
   own unit model. */
void PlayerRenderView(uint32_t player_handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, ignored = 0, player = 0, player_2 = 0, player_handle_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	entity_2 = 0u;
	if (PlayerCount <= 1 || (uint32_t)PlayerView_mode(Player_view_VA(player_2)) != 3u)
	{
		PlayerViewRender(player_2 + 0x50u, p_eax, p_ebp);
		if (entity_2 != 0u)
		{
			x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, MEM32(entity_2 + 0x194u), 0u, 4u);
			*p_eax = g_eax;
		}
		return;
	}
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		PlayerViewRender(player_2 + 0x50u, p_eax, p_ebp);
		if (entity_2 != 0u)
		{
			x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, MEM32(entity_2 + 0x194u), 0u, 4u);
			*p_eax = g_eax;
		}
		return;
	}
	vcSceneObjectChangeFlags(Entity_model(entity_2), 4u, 0u);
	PlayerViewRender(player_2 + 0x50u, p_eax, p_ebp);
	if (entity_2 != 0u)
	{
		x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, MEM32(entity_2 + 0x194u), 0u, 4u);
		*p_eax = g_eax;
	}
}

/* Updates the camera of the view of the player with that handle. */
uint32_t PlayerCameraUpdateByHandle(uint32_t player_handle)
{
	uint32_t ignored = 0, player = 0, player_handle_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		return PlayerCameraUpdate(player + 0x50u);
	}
	return PlayerCameraUpdate(GameObjectLastObject + 0x50u);
}

/* Loads a player from the level file: reads its record, creates the Player from it and counts it in
   PlayerCount. */
uint32_t PlayerCreateFromFile(uint32_t file, uint32_t object_type)
{
	uint32_t file_2 = 0, frame = 0, object_handle = 0;
	uint32_t object_type_2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	object_type_2 = object_type;
	file_2 = file;
	x86_rep_stos32(frame, 0u, 0x12u);
	vcFileReadBytes(file_2, frame + 4u, 0x40u);
	vcFileReadU32(file_2, frame + 0x44u);
	vcFileReadU32(file_2, frame);
	object_handle = GameObjectCreateInFile(file_2, 1u, object_type_2, frame, 0x48u);
	if (object_handle != 0u)
	{
		PlayerCount = PlayerCount + 1u;
		g_esp = g_esp + 0x48u;
		return object_handle;
	}
	g_esp = g_esp + 0x48u;
	return object_handle;
}

typedef volatile struct
{
	uint32_t unit_type;
	float height;
	uint32_t mode;
	union { uint32_t u; float f; } start_data[20];
} PlayerSetupUnit_Locals;

/* Makes a player's unit at their stand-in node (the craft chosen in the menus or the level's, with its
   pack, paint, start speed and mode), gives it to the Player with the pad port, and sets up lock-on, the
   camera and the HUD. */
uint32_t PlayerSetupUnit(uint32_t player_index, uint32_t two_players)
{
	PlayerSetupUnit_Locals *local = NULL;
	uint32_t carried_object = 0, chosen_pack = 0, chosen_paint = 0, chosen_type = 0, eax = 0, entity_spec = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_on = 0, object = 0, object_handle = 0, old_unit_object = 0, pitch_ptr = 0, player = 0, player_handle = 0, player_index_2 = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0, requested_mode = 0, result = 0, roll_ptr = 0, type = 0, unit = 0, unit_handle = 0, unit_object = 0, unit_type = 0;
	uint32_t name = 0, unit_handle_2 = 0, player_handle_4 = 0, two_players_2 = 0, unit_object_2 = 0, port_2 = 0;
	double f0 = 0, height = 0, start_speed = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (PlayerSetupUnit_Locals *)XBOX_PTR(frame);
	two_players_2 = two_players;
	player_index_2 = player_index;
	old_unit_object = PlayerUnitObjects(player_index_2);
	if (old_unit_object != 0u)
	{
		vcObjectRelease(old_unit_object);
		PlayerUnitObjects(player_index_2) = 0u;
	}
	result = PlayerStandInEntityNodeFindNthPlayer(player_index_2);
	player_stand_in_entity_node_handle = result;
	if (player_stand_in_entity_node_handle == 0u)
	{
		g_esp = g_esp + 0x68u;
		return result;
	}
	PlayerStandInEntityNodeGetObject(player_stand_in_entity_node_handle, &carried_object, &ignored_2);
	Players(player_index_2) = carried_object;
	PlayerGetStartingUnit(carried_object, frame, frame + 8u);
	chosen_type = PlayerChosenEntityTypes(player_index_2);
	if (chosen_type != 0xFFFFFFFFu)
		local->unit_type = chosen_type;
	if (player_stand_in_entity_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(frame + 0xCu, 0u, 0x17u);
	local->start_data[13].u = 0u;
	local->start_data[15].u = Players(player_index_2);
	chosen_pack = PlayerChosenPacks(player_index_2);
	unit_object_2 = 0u;
	local->start_data[18].u = chosen_pack;
	if (chosen_pack == 2u)
		local->mode = 0u;
	roll_ptr = player_stand_in_entity_node_2 + 0xB4u;
	pitch_ptr = player_stand_in_entity_node_2 + 0xB0u;
	MatrixGetHeadingPitchRoll(player_stand_in_entity_node_2 + 0x88u, player_stand_in_entity_node_2 + 0xACu, pitch_ptr, roll_ptr);
	local->start_data[3].f = Node_rotation_angles(player_stand_in_entity_node_2)[0];
	local->start_data[4].u = MEM32(pitch_ptr);
	local->start_data[5].u = MEM32(roll_ptr);
	local->start_data[0].f = Node_position(player_stand_in_entity_node_2)[0];
	local->start_data[1].f = Node_position(player_stand_in_entity_node_2)[1];
	local->start_data[2].f = Node_position(player_stand_in_entity_node_2)[2];
	local->start_data[6].u = 0u;
	local->start_data[7].u = 0u;
	local->start_data[8].u = 0u;
	local->start_data[16].u = 0u;
	if (two_players_2 != 0u)
	{
		unit_type = local->unit_type;
		if (unit_type <= 0x1Du)
		{
			switch (unit_type)
			{
			case 0:
				local->unit_type = 0x3Bu;
				break;
			case 26:
				local->unit_type = 0x3Cu;
				break;
			case 27:
				local->unit_type = 0x3Du;
				break;
			case 28:
				local->unit_type = 0x3Eu;
				break;
			case 29:
				local->unit_type = 0x3Fu;
				break;
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
			case 21:
			case 22:
			case 23:
			case 24:
			case 25:
				break;
			}
		}
	}
	eax = vcDefault_ReturnOne();
	if (eax != 0u)
	{
		unit_type = local->unit_type;
		if (unit_type <= 0x3Fu)
		{
			switch (unit_type)
			{
			case 0:
				name = Vt1dText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 26:
				name = Vf1aText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 27:
				name = Vf1bText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 28:
				name = Vf1jText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 29:
				name = Vf1sText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 59:
				name = Mp1dText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 60:
				name = Mp1aText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 61:
				name = Mp1bText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 62:
				name = Mp1jText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 63:
				name = Mp1sText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 24:
				name = PfpaText_VA;
				object_handle = vcObjectGet(0x1Cu, name);
				unit_object_2 = object_handle;
				break;
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
			case 21:
			case 22:
			case 23:
			case 25:
			case 30:
			case 31:
			case 32:
			case 33:
			case 34:
			case 35:
			case 36:
			case 37:
			case 38:
			case 39:
			case 40:
			case 41:
			case 42:
			case 43:
			case 44:
			case 45:
			case 46:
			case 47:
			case 48:
			case 49:
			case 50:
			case 51:
			case 52:
			case 53:
			case 54:
			case 55:
			case 56:
			case 57:
			case 58:
				break;
			}
		}
	}
	type = local->unit_type;
	local->start_data[19].u = 1u;
	local->start_data[17].u = (player_index_2 == 0u) * 2u - 1u;
	GameObjectCreate(2u, type, frame + 0xCu, 0x5Cu, &object_handle, &ignored_2, &ignored_3);
	unit_handle = object_handle;
	if (unit_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(unit_handle, &object, &ignored_2);
		unit = object;
	}
	else
		unit = GameObjectLastObject;
	start_speed = PlayerGetStartSpeed(Players(player_index_2));
	MEMF(unit + 0x260u) = (float)start_speed;
	LevelTerrainGetHeight(unit + 8u, &ignored, &player_index_2, &unit_handle, &height);
	local->height = (float)height;
	if (height != -1.0)
	{
		entity_spec = MEM32(unit);
		if (entity_spec == 0u)
			f0 = 0.0f;
		else
			f0 = FLOAT_AT(MEM32(entity_spec + 0x30u));
		if (x87_round(FLOAT_AT(unit + 0xCu) - f0) < (double)local->height)
			MEMF(unit + 0xCu) = (float)x87_round(f0 + (double)local->height);
	}
	level_on = GameplayLevelIsOn();
	if (level_on == 0u)
	{
		port_2 = PlayerPorts(player_index_2);
		unit_handle_2 = unit_handle;
		player_handle_4 = Players(player_index_2);
	}
	else
	{
		port_2 = PlayerPorts(player_index_2) + 4u;
		unit_handle_2 = unit_handle;
		player_handle_4 = Players(player_index_2);
	}
	PlayerSetUnitHandle(player_handle_4, unit_handle_2, port_2);
	requested_mode = local->mode;
	if ((int32_t)requested_mode > 0)
		EntityRequestMode(unit_handle, requested_mode);
	chosen_paint = PlayerChosenPaints(player_index_2);
	if (chosen_paint != 0xFFFFFFFFu)
	{
		eax = ((int32_t)unit_handle >> 11) & 0x7Fu;
		if (eax <= 0x3Fu)
		{
			switch (eax)
			{
			case 0:
			case 26:
			case 27:
			case 28:
			case 29:
			case 59:
			case 60:
			case 61:
			case 62:
			case 63:
				SkinTextApplyToHandle(unit_handle, chosen_paint);
				break;
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
			case 21:
			case 22:
			case 23:
			case 24:
			case 25:
			case 30:
			case 31:
			case 32:
			case 33:
			case 34:
			case 35:
			case 36:
			case 37:
			case 38:
			case 39:
			case 40:
			case 41:
			case 42:
			case 43:
			case 44:
			case 45:
			case 46:
			case 47:
			case 48:
			case 49:
			case 50:
			case 51:
			case 52:
			case 53:
			case 54:
			case 55:
			case 56:
			case 57:
			case 58:
				break;
			}
		}
	}
	EntitySetLockOnEnabled(unit, 1u);
	GameObjectSendMessage(0x3EEu, Players(player_index_2), unit_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	TargetListBuild();
	unit_object = unit_object_2;
	if (unit_object != 0u)
		PlayerUnitObjects(player_index_2) = unit_object;
	PlayerCameraCreate(Players(player_index_2), 0u);
	player_handle = Players(player_index_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_2);
	else
		player = GameObjectLastObject;
	result = HUDScreenSetEnemyTargetVisible(Player_hud(player), 1u);
	g_esp = g_esp + 0x68u;
	return result;
}

/* Releases the objects PlayerSetupUnit took for the players' craft. */
uint32_t PlayerUnitObjectsRelease(void)
{
	uint32_t result = 0, unit_object = 0;

	unit_object = PlayerUnitObjects(0);
	if (unit_object != 0u)
	{
		vcObjectRelease(unit_object);
		PlayerUnitObjects(0) = 0u;
	}
	result = PlayerUnitObjects(1);
	if (result != 0u)
	{
		g_eax = result;
		result = vcObjectRelease(result);
		PlayerUnitObjects(1) = 0u;
	}
	return result;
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
	uint32_t stack_1FFFF0 = 0;
	float stack = 0;
	double f1 = 0, ramp_2 = 0, swing = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	stack_1FFFF0 = offset;
	ramp_2 = x87_float(ramp);
	stack = (float)x87_round(ramp_2 + ramp_2);
	swing = 1.0;
	if (x87_float(offset) < 0.0f)
	{
		swing = -1.0;
		stack_1FFFF0 = float_to_bits((float)-x87_float(offset));
	}
	if (!(x87_float(stack_1FFFF0) < x87_float(dead_zone)))
		f1 = x87_round(x87_float(stack_1FFFF0) - x87_float(dead_zone));
	else
		f1 = 0.0f;
	if (f1 < x87_float(ramp))
	{
		t1 = x87_round(x87_round(x87_float(dead_zone) + x87_float(ramp)) - 32.5);
		t2 = x87_round(t1 * x87_round(f1 / x87_float(ramp)));
		swing = x87_round(swing * t2);
		return swing;
	}
	if (f1 > x87_float(ramp) && f1 < stack)
	{
		t3 = x87_round(x87_round(x87_round(stack - f1) / x87_float(ramp)) * x87_round(x87_round(x87_float(dead_zone) + x87_float(ramp)) - 32.5));
		swing = x87_round(swing * t3);
		return swing;
	}
	if (f1 >= stack)
		f1 = 0.0f;
	t4 = f1;
	swing = x87_round(swing * t4);
	return swing;
}

/* Destroys what a player's view holds: its camera, radar, sniper screen and HUD. */
void PlayerViewDestroy(uint32_t view)
{
	uint32_t camera = 0, hud_handle = 0, ignored = 0, ignored_2 = 0, player_view = 0, radar = 0, sniper_screen_handle = 0;

	player_view = view;
	camera = PlayerView_camera(player_view);
	if (camera != 0u)
		CameraFree(camera, camera);
	radar = PlayerView_radar(player_view);
	if (radar != 0u)
	{
		GameObjectDestroy(radar, &ignored, &ignored_2);
		PlayerView_radar(player_view) = 0u;
	}
	sniper_screen_handle = PlayerView_sniper_screen_handle(player_view);
	if (sniper_screen_handle != 0u)
	{
		GameObjectDestroy(sniper_screen_handle, &ignored, &ignored_2);
		PlayerView_sniper_screen_handle(player_view) = 0u;
	}
	hud_handle = MEM32(player_view + 0x34Cu);
	if (hud_handle != 0u)
	{
		GameObjectDestroy(hud_handle, &ignored, &ignored_2);
		MEM32(player_view + 0x34Cu) = 0u;
	}
}

/* Draws one player's view: the world through its camera, then the radar, sniper screen, letterbox,
   reticles, HUD, texts and pause or reconnect screen, and shows the frame after the last view. */
void PlayerViewRender(uint32_t view, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint8_t draw_flags = 0;
	uint32_t attached_handle = 0, camera_2 = 0, camera_3 = 0, confirm_dialog_screen_handle = 0, eax = 0, ecx = 0, frame = 0, hud_handle = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mode = 0, node_handle = 0, node_kind = 0, node_type = 0, object_count = 0, player_handle = 0, player_view = 0, radar = 0, screen_handle = 0, sniper_screen_handle = 0;
	uint32_t object_count_2 = 0, attached_handle_2 = 0, saved_ebp = 0, clear_color = 0, camera_4 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	player_view = view;
	ObjectListsReset(PlayerView_camera(player_view));
	SceneBoundsTreeQueueDraws(PlayerView_camera(player_view));
	CameraSortDrawLists(PlayerView_camera(player_view));
	if (PlayerCount <= 1)
	{
		clear_color = 0u;
		camera_4 = PlayerView_camera(player_view);
	}
	else
	{
		mode = PlayerView_mode(player_view);
		if (mode == 6u || mode == 7u)
		{
			clear_color = 1u;
			camera_4 = PlayerView_camera(player_view);
		}
		else
		{
			t1 = MissionEndTimerOn;
			camera_2 = PlayerView_camera(player_view);
			if (t1 != 0u)
			{
				ScreenClearViewport(camera_2, 1u, 0xFF000000u, 1u, 0x3F800000u);
				eax = Players(1);
				if (PlayerView_player_handle(player_view) != eax)
				{
					g_esp = g_esp + 0x10u;
					*p_eax = eax;
					return;
				}
				ScreenShow();
				eax = MissionEndTimerUpdate(player_view);
				g_esp = g_esp + 0x10u;
				*p_eax = eax;
				return;
			}
			clear_color = 0u;
			camera_4 = camera_2;
		}
	}
	ScreenClearViewport(camera_4, clear_color, 0xFF000000u, 1u, 0x3F800000u);
	ScreenFrameUpdate(PlayerView_camera(player_view));
	SkyNodesRender(PlayerView_camera(player_view));
	draw_flags = 0u;
	LevelTerrainDraw(PlayerView_camera(player_view), 0u, draw_flags);
	CameraDrawQueued(PlayerView_camera(player_view), &ignored, &ignored_2);
	camera_3 = PlayerView_camera(player_view);
	WaterNodesUpdateWithThunder(camera_3, camera_3);
	if ((uint32_t)PlayerView_mode(player_view) != 3u)
	{
		radar = PlayerView_radar(player_view);
		if (radar != 0u && Players(1) == 0u)
			GameObjectSendMessage(0x2EE1u, 0u, radar, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	}
	saved_ebp = *p_ebp;
	ScreenUpdate(PlayerView_camera(player_view), &ignored, &ignored_2);
	LightingRenderStatesReset(PlayerView_camera(player_view), &ignored, &ignored_2);
	ecx = GameObjectFamilies(11);
	node_type = GameObjectFamily_types(ecx)[16];
	object_count = MEM32(node_type + 0x28u);
	i = 0u;
	object_count_2 = object_count;
	if ((int32_t)object_count > 0)
	{
		do
		{
			ecx = MEM32(node_type + 0x24u);
			node_handle = MEM32((MEM32(node_type) + 0x1Cu) * i + ecx);
			if ((int32_t)(node_handle & 0x7F800000u) > 0)
			{
				GameObjectGetAttachedObject(node_handle, &attached_handle, &ecx);
				attached_handle_2 = attached_handle;
				WaterNodeGetKind(node_handle, &node_kind, &ecx);
				if (node_kind == 2u)
					LensFlareDraw(attached_handle_2, MEM32(player_view), &ignored, &ecx, &player_view);
			}
			i++;
		} while ((int32_t)i < (int32_t)object_count_2);
	}
	screen_handle = GameRootHandleGet();
	*p_ebp = saved_ebp;
	if (screen_handle != 0u)
	{
		screen_handle = GameRootHandleGet();
		GameObjectSendMessage(0x32CAu, 0u, screen_handle, 0u, 0u, 0u, &ignored, &ecx, &ignored_3);
	}
	if (MEM32(player_view + 4u) != 3u)
		HudPlainGunAmmoGauge = 1u;
	else
	{
		HudPlainGunAmmoGauge = 0u;
		sniper_screen_handle = MEM32(player_view + 0x348u);
		if (sniper_screen_handle != 0u)
			GameObjectSendMessage(0x32CAu, 0u, sniper_screen_handle, 0u, 0u, 0u, &ignored, &ecx, &ignored_3);
	}
	LetterboxDraw(&ignored, &ecx);
	CinemaNodesDraw(&ignored, &ecx);
	hud_handle = MEM32(player_view + 0x34Cu);
	if (hud_handle != 0u)
		GameObjectSendMessage(0x32CAu, 0u, hud_handle, 0u, 0u, 0u, &ignored, &ecx, &ignored_3);
	confirm_dialog_screen_handle = PadReconnectText;
	if (confirm_dialog_screen_handle == 0u)
	{
		if (GamePauseScreen != 0u)
		{
			player_handle = Players(1);
			if (player_handle == 0u || MEM32(player_view + 8u) == player_handle)
			{
				vcScreenGetRect(frame);
				vcScreenSetViewport(frame);
				GameObjectSendMessage(0x32CAu, 0u, GamePauseScreen, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
				ScreenUpdate(MEM32(player_view), &ignored, &ecx);
			}
		}
	}
	else
	{
		GameObjectSendMessage(0x32CAu, 0u, confirm_dialog_screen_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
		ecx = PadReconnectText;
		GameObjectSendMessage(0x32CBu, 0u, ecx, 0u, 0u, 0u, &ignored, &ecx, &ignored_3);
	}
	eax = GameIsPaused();
	if (eax == 0u)
		TimedTextDraw(&eax, &ecx);
	TextObjectDrawPendingAligned(eax, ecx);
	RenderStatesGetPrevious();
	DoNothingStub();
	eax = Players(1);
	if (eax == 0u || MEM32(player_view + 8u) == eax)
	{
		eax = ScreenShow();
		g_esp = g_esp + 0x10u;
		*p_eax = eax;
		return;
	}
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Sets the field of view of a view's camera in degrees, keeping the level's near and far planes; the
   sniper zoom uses it. */
uint32_t PlayerViewSetFieldOfView(uint32_t object, uint32_t fov)
{
	uint32_t fov_degrees = 0;

	fov_degrees = fov;
	return CameraSetProjection(PlayerView_camera(object), LevelNearPlane_BITS, LevelFarPlane_BITS, fov_degrees);
}

/* Sets the view's gun_tilt, the angle that pitches the sniper view up or down. */
uint32_t PlayerViewSetGunTilt(uint32_t object, uint32_t time)
{
	uint32_t player_view = 0;

	player_view = object;
	PlayerView_gun_tilt(player_view) = (float)x87_float(time);
	return player_view;
}

typedef volatile struct
{
	uint32_t history_ptr;
	uint32_t at_4;
	uint32_t at_8[3];
} CameraUpdateHistoryAndSmoothing_Locals;

/* Smooths the chase camera: averages the unit's direction over the last camera_lag updates and eases
   distance, height and look-ahead toward the spec's, with double distance in split screen. */
void CameraUpdateHistoryAndSmoothing(uint32_t view, uint32_t position)
{
	CameraUpdateHistoryAndSmoothing_Locals *local = NULL;
	uint8_t size_bytes = 0;
	uint32_t copy_size = 0, entity = 0, entity_2 = 0, frame = 0, history_count = 0, history_limit = 0, history_place = 0, history_ptr = 0, i = 0, ignored = 0, last_handle = 0, player = 0, player_handle = 0, player_view = 0, shift_dest = 0, shift_source = 0, sum_ptr = 0, sum_ptr_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t sum_ptr_3 = 0;
	float stack = 0;
	double camera_back = 0, camera_height = 0, camera_look_ahead = 0, f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (CameraUpdateHistoryAndSmoothing_Locals *)XBOX_PTR(frame);
	last_handle = GameObjectLastHandle;
	vector3 = position;
	player_view = view;
	player_handle = PlayerView_player_handle(player_view);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored);
		last_handle = GameObjectLastHandle;
		entity_2 = GameObjectLastObject;
	}
	else
	{
		entity_2 = GameObjectLastObject;
		player = entity_2;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = PlayerView_player_handle(player_view);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored);
		else
			player = entity_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored);
		entity_2 = entity;
	}
	history_limit = MEM32(MEM32(MEM32(entity_2) + 0xD4u));
	if ((int32_t)history_limit > 0x3C)
		history_limit = 0x3Cu;
	history_count = PlayerView_history_count(player_view);
	if (history_count != history_limit)
	{
		if ((int32_t)history_count <= (int32_t)history_limit)
		{
			PlayerView_history(player_view)[(int32_t)(history_count * 3u)] = Vector3_x(vector3);
			PlayerView_history(player_view)[(int32_t)((PlayerView_history_count(player_view) * 3u) + 1)] = Vector3_y(vector3);
			MEMF(player_view + (PlayerView_history_count(player_view) + 3u) * 3u * 4u) = Vector3_z(vector3);
			history_count = PlayerView_history_count(player_view) + 1u;
		}
		else
		{
			copy_size = (history_count * 3u - 6u) << 2;
			size_bytes = (uint8_t)copy_size;
			copy_size = copy_size >> 2;
			shift_source = player_view + 0x34u;
			shift_dest = player_view + 0x1Cu;
			x86_rep_movs32(shift_dest, shift_source, copy_size);
			x86_rep_movs8(shift_dest + copy_size * 4u, shift_source + copy_size * 4u, 0u);
			MEMF(player_view + PlayerView_history_count(player_view) * 3u * 4u + 4u) = Vector3_x(vector3);
			MEMF(player_view + PlayerView_history_count(player_view) * 3u * 4u + 8u) = Vector3_y(vector3);
			MEMF(player_view + (PlayerView_history_count(player_view) + 1u) * 3u * 4u) = Vector3_z(vector3);
			history_count = PlayerView_history_count(player_view) - 1u;
		}
		PlayerView_history_count(player_view) = history_count;
	}
	else
	{
		copy_size = history_count * 3u * 4u - 0xCu;
		size_bytes = (uint8_t)copy_size;
		copy_size = copy_size >> 2;
		shift_source = player_view + 0x28u;
		shift_dest = player_view + 0x1Cu;
		x86_rep_movs32(shift_dest, shift_source, copy_size);
		x86_rep_movs8(shift_dest + copy_size * 4u, shift_source + copy_size * 4u, size_bytes & 3u);
		MEMF(player_view + PlayerView_history_count(player_view) * 3u * 4u + 0x10u) = Vector3_x(vector3);
		MEMF(player_view + PlayerView_history_count(player_view) * 3u * 4u + 0x14u) = Vector3_y(vector3);
		MEMF(player_view + (PlayerView_history_count(player_view) + 2u) * 3u * 4u) = Vector3_z(vector3);
	}
	history_count = PlayerView_history_count(player_view);
	i = 0u;
	local->at_8[0] = 0u;
	local->at_8[1] = 0u;
	local->at_8[2] = 0u;
	if ((int32_t)history_count > 0)
	{
		local->at_4 = frame + 8u;
		sum_ptr_3 = frame + 8u;
		history_ptr = player_view + 0x1Cu;
		do
		{
			local->history_ptr = history_ptr;
			sum_ptr = local->at_4;
			history_place = local->history_ptr;
			sum_ptr_2 = sum_ptr_3;
			f1 = x87_round(FLOAT_AT(sum_ptr + 4u) + FLOAT_AT(history_place + 4u));
			t1 = x87_round(FLOAT_AT(sum_ptr + 8u) + FLOAT_AT(history_place + 8u));
			MEMF(sum_ptr_2) = (float)x87_round(FLOAT_AT(sum_ptr) + FLOAT_AT(history_place));
			MEMF(sum_ptr_2 + 4u) = (float)f1;
			MEMF(sum_ptr_2 + 8u) = (float)t1;
			i++;
			history_ptr += 0xCu;
		} while ((int32_t)i < PlayerView_history_count(player_view));
	}
	f0 = (double)(int32_t)PlayerView_history_count(player_view);
	local->at_4 = frame + 8u;
	stack = (float)x87_round(1.0 / f0);
	sum_ptr = local->at_4;
	vector3_2 = position;
	y = x87_round(FLOAT_AT(sum_ptr + 4u) * stack);
	t2 = x87_round(FLOAT_AT(sum_ptr + 8u) * stack);
	Vector3_x(vector3_2) = (float)x87_round(FLOAT_AT(sum_ptr) * stack);
	Vector3_y(vector3_2) = (float)y;
	Vector3_z(vector3_2) = (float)t2;
	camera_back = x87_round(FLOAT_AT(MEM32(MEM32(entity_2) + 0xC4u)) + (double)PlayerView_camera_back_offset(player_view));
	if (Players(1) != 0u)
		camera_back = x87_round(camera_back + camera_back);
	if (fabs(x87_round((double)PlayerView_camera_back(player_view) - camera_back)) > 1.0)
	{
		t3 = camera_back;
		camera_back = (double)PlayerView_camera_back(player_view);
		if (!(t3 > (double)PlayerView_camera_back(player_view)))
			camera_back = x87_round(camera_back - 2.5);
		else
			camera_back = x87_round(camera_back + 2.5);
	}
	PlayerView_camera_back(player_view) = (float)camera_back;
	camera_height = x87_round(FLOAT_AT(MEM32(MEM32(entity_2) + 0xCCu)) + (double)PlayerView_camera_height_offset(player_view));
	f1 = fabs(x87_round((double)PlayerView_camera_height(player_view) - camera_height));
	if (!(f1 > 0.05000000074505806))
	{
		if (f1 > 0.019999999552965164)
		{
			t4 = camera_height;
			camera_height = (double)PlayerView_camera_height(player_view);
			if (!(t4 > (double)PlayerView_camera_height(player_view)))
				camera_height = x87_round(camera_height - 0.02f);
			else
				camera_height = x87_round(camera_height + 0.02f);
		}
	}
	else
	{
		t5 = camera_height;
		camera_height = (double)PlayerView_camera_height(player_view);
		if (!(t5 > (double)PlayerView_camera_height(player_view)))
			camera_height = x87_round(camera_height - 0.05f);
		else
			camera_height = x87_round(camera_height + 0.05f);
	}
	PlayerView_camera_height(player_view) = (float)camera_height;
	f0 = x87_round(FLOAT_AT(MEM32(MEM32(entity_2) + 0xD0u)) + (double)PlayerView_look_ahead_offset(player_view));
	f1 = fabs(x87_round((double)PlayerView_camera_look_ahead(player_view) - f0));
	if (f1 > 0.15000000596046448)
	{
		t6 = f0;
		camera_look_ahead = (double)PlayerView_camera_look_ahead(player_view);
		if (!(t6 > (double)PlayerView_camera_look_ahead(player_view)))
		{
			PlayerView_camera_look_ahead(player_view) = (float)x87_round(camera_look_ahead - 0.15f);
			g_esp = g_esp + 0x14u;
			return;
		}
		PlayerView_camera_look_ahead(player_view) = (float)x87_round(camera_look_ahead + 0.15f);
		g_esp = g_esp + 0x14u;
		return;
	}
	if (!(f1 > 0.02500000037252903))
	{
		PlayerView_camera_look_ahead(player_view) = (float)f0;
		g_esp = g_esp + 0x14u;
		return;
	}
	t7 = f0;
	f0 = (double)PlayerView_camera_look_ahead(player_view);
	if (t7 > (double)PlayerView_camera_look_ahead(player_view))
	{
		PlayerView_camera_look_ahead(player_view) = (float)x87_round(f0 + 0.025f);
		g_esp = g_esp + 0x14u;
		return;
	}
	f0 = x87_round(f0 - 0.025f);
	PlayerView_camera_look_ahead(player_view) = (float)f0;
	g_esp = g_esp + 0x14u;
}

typedef volatile struct
{
	uint32_t rect_copy;
	union { uint32_t u; float f; } at_4[2];
	uint32_t at_C;
	uint8_t gap_10[28];
	uint32_t at_2C;
	uint8_t gap_30[4];
	uint32_t at_34;
} PlayerCameraSetMode_Locals;

/* Puts a player's view in a camera mode: sets the viewport (half the screen with two players) and the
   HUD's place, resets the projection and updates the view and the sound listener. */
uint32_t PlayerCameraSetMode(uint32_t view, uint32_t mode)
{
	PlayerCameraSetMode_Locals *local = NULL;
	bool L_0229C2 = false;
	uint32_t camera = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, last_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0, player_view = 0, rect_copy = 0, result = 0, viewport_bottom = 0, viewport_ptr = 0, viewport_top = 0;
	uint32_t mode_2 = 0;
	float level_far_plane = 0, level_near_plane = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (PlayerCameraSetMode_Locals *)XBOX_PTR(frame);
	mode_2 = mode;
	player_view = view;
	result = PlayerView_player_handle(player_view);
	if (result == 0u)
	{
		g_esp = g_esp + 0x5Cu;
		return result;
	}
	last_handle = GameObjectLastHandle;
	if (result != last_handle)
	{
		local->at_C = result;
		GameObjectFromHandle(local->at_C, &player, &ignored);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = PlayerView_player_handle(player_view);
		if (player_handle != last_handle)
		{
			local->at_C = player_handle;
			GameObjectFromHandle(local->at_C, &player, &ignored);
		}
		else
			player = player_2;
		local->at_C = Player_entity_handle(player);
		GameObjectFromHandle(local->at_C, &result, &ignored);
	}
	else
		result = player_2;
	if (result == 0u)
	{
		g_esp = g_esp + 0x5Cu;
		return result;
	}
	if (PlayerCount > 1)
	{
		local->at_C = frame + 0x28u;
		vcScreenGetRect(local->at_C);
		player_handle_3 = PlayerView_player_handle(player_view);
		L_0229C2 = player_handle_3 != Players(0);
		if (!L_0229C2)
		{
			camera = PlayerView_camera(player_view);
			viewport_bottom = Camera_viewport(camera)[3];
			L_0229C2 = viewport_bottom != local->at_34;
			if (!L_0229C2)
			{
				Camera_viewport(camera)[3] = (int32_t)(viewport_bottom - ((int32_t)viewport_bottom >> 31)) >> 1;
				viewport_ptr = PlayerView_camera(player_view) + 0x2C0u;
				rect_copy = frame;
				MEM32(rect_copy) = MEM32(viewport_ptr);
				MEM32(rect_copy + 4u) = MEM32(viewport_ptr + 4u);
				ecx = MEM32(viewport_ptr + 8u);
				edx = MEM32(viewport_ptr + 0xCu);
				MEM32(rect_copy + 8u) = ecx;
				MEM32(rect_copy + 0xCu) = edx;
				HUDScreenPlaceElements(MEM32(player_view + 0x34Cu), local->rect_copy, local->at_4[0].u, local->at_4[1].u, local->at_C);
			}
		}
		if (L_0229C2)
		{
			if (player_handle_3 == Players(1))
			{
				camera = PlayerView_camera(player_view);
				viewport_top = Camera_viewport(camera)[1];
				if (viewport_top == local->at_2C)
				{
					viewport_bottom = Camera_viewport(camera)[3];
					Camera_viewport(camera)[1] = ((int32_t)(viewport_bottom - ((int32_t)viewport_bottom >> 31)) >> 1) + viewport_top;
					viewport_ptr = PlayerView_camera(player_view) + 0x2C0u;
					rect_copy = frame;
					MEM32(rect_copy) = MEM32(viewport_ptr);
					MEM32(rect_copy + 4u) = MEM32(viewport_ptr + 4u);
					ecx = MEM32(viewport_ptr + 8u);
					edx = MEM32(viewport_ptr + 0xCu);
					MEM32(rect_copy + 8u) = ecx;
					MEM32(rect_copy + 0xCu) = edx;
					HUDScreenPlaceElements(MEM32(player_view + 0x34Cu), local->rect_copy, local->at_4[0].u, local->at_4[1].u, local->at_C);
				}
			}
		}
	}
	if ((uint32_t)PlayerView_mode(player_view) == 3u)
		PlayerView_history_count(player_view) = 0;
	PlayerView_mode(player_view) = mode_2;
	camera = PlayerView_camera(player_view);
	PlayerView_orbit_pitch(player_view) = 0.0f;
	PlayerView_orbit_yaw(player_view) = 0.0f;
	PlayerView_camera_back_offset(player_view) = 0.0f;
	PlayerView_camera_height_offset(player_view) = 0.0f;
	PlayerView_look_ahead_offset(player_view) = 0.0f;
	PlayerView_gun_tilt(player_view) = 0.0f;
	level_far_plane = LevelFarPlane;
	level_near_plane = LevelNearPlane;
	local->at_C = 0x42820000u;
	local->at_4[1].f = level_far_plane;
	local->at_4[0].f = level_near_plane;
	local->rect_copy = camera;
	CameraSetProjection(local->rect_copy, local->at_4[0].u, local->at_4[1].u, local->at_C);
	CameraUpdateView(player_view, frame + 0x38u, frame + 0x1Cu);
	CameraBuildViewProjectionMatrices(PlayerView_camera(player_view), frame + 0x38u, frame + 0x1Cu);
	result = vcSoundSetListener(frame + 0x38u, frame + 0x1Cu, 0u);
	g_esp = g_esp + 0x5Cu;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[9];
	uint32_t matrix3x3_xx;
	uint32_t matrix3x3_xy;
	uint32_t matrix3x3_xz;
	uint32_t matrix3x3_yx;
	uint32_t matrix3x3_yy;
	uint32_t matrix3x3_yz;
	uint32_t matrix3x3_zx;
	uint32_t matrix3x3_zy;
	uint32_t matrix3x3_zz;
	uint8_t gap_54[4];
	uint32_t at_58;
	uint8_t gap_5C[4];
	uint32_t at_60;
} PlayerCameraUpdate_Locals;

/* Updates a player's camera each frame: moves the viewport edges for the versus wipe, works out the view
   for its mode (or from CameraNode), builds the view and projection matrices and puts the sound listener
   there. */
uint32_t PlayerCameraUpdate(uint32_t view)
{
	PlayerCameraUpdate_Locals *local = NULL;
	uint32_t camera = 0, camera_3 = 0, camera_4 = 0, eax = 0, ecx = 0, edx = 0, frame = 0, gun_tilt = 0, ignored = 0, mode = 0, player_handle = 0, player_view = 0, result = 0, wipe_edge = 0, wipe_limit = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	local = (PlayerCameraUpdate_Locals *)XBOX_PTR(frame);
	player_view = view;
	if (PlayerCount > 1 && (uint32_t)MissionEndTimerOn != 0u && (uint32_t)VersusWinner != 0xFFFFFFFFu)
	{
		vcScreenGetRect(frame + 0x54u);
		t1 = Players((uint32_t)VersusWinner);
		result = PlayerView_camera(player_view);
		if (PlayerView_player_handle(player_view) != t1)
		{
			PlayerView_mode(player_view) = 6;
			t2 = Camera_viewport(result)[1];
			wipe_edge = VersusWinnerWipeEdge;
			if (t2 != 0u)
			{
				Camera_viewport(result)[1] = wipe_edge;
				camera = PlayerView_camera(player_view);
				if ((uint32_t)Camera_viewport(camera)[3] != wipe_edge)
				{
					g_esp = g_esp + 0x88u;
					return result;
				}
				Camera_viewport(camera)[1] = wipe_edge - 1u;
				g_esp = g_esp + 0x88u;
				return result;
			}
			Camera_viewport(result)[3] = wipe_edge;
			camera = PlayerView_camera(player_view);
			result = Camera_viewport(camera)[3];
			if (result != 0u)
			{
				g_esp = g_esp + 0x88u;
				return result;
			}
			Camera_viewport(camera)[3] = 1;
			g_esp = g_esp + 0x88u;
			return result;
		}
		PlayerView_mode(player_view) = 7;
		wipe_edge = Camera_viewport(result)[1];
		if (wipe_edge != 0u)
		{
			wipe_limit = local->at_58;
			wipe_edge -= 7u;
			if ((int32_t)wipe_edge <= (int32_t)wipe_limit)
				wipe_edge = wipe_limit;
			Camera_viewport(result)[1] = wipe_edge;
			camera_3 = PlayerView_camera(player_view);
			VersusWinnerWipeEdge = Camera_viewport(camera_3)[1];
		}
		else
		{
			wipe_limit = local->at_60;
			wipe_edge = Camera_viewport(result)[3] + 7u;
			if ((int32_t)wipe_limit <= (int32_t)wipe_edge)
				wipe_edge = wipe_limit;
			Camera_viewport(result)[3] = wipe_edge;
			camera_3 = PlayerView_camera(player_view);
			VersusWinnerWipeEdge = Camera_viewport(camera_3)[3];
		}
		CameraSetProjection(camera_3, LevelNearPlane_BITS, LevelFarPlane_BITS, 0x42820000u);
	}
	CameraNodesBuildWorldTransforms();
	if ((uint32_t)CameraNodeActive == 0u)
	{
		result = PlayerView_player_handle(player_view);
		if (result == 0u)
		{
			g_esp = g_esp + 0x88u;
			return result;
		}
		ObjectHandleIsAlive(result, &result, &ignored);
		if (result == 0u)
		{
			g_esp = g_esp + 0x88u;
			return result;
		}
		mode = PlayerView_mode(player_view);
		if (mode <= 7u)
		{
			switch (mode)
			{
			case 0:
				CameraUpdateView(player_view, frame + 0xCu, frame);
				break;
			case 1:
				PlayerViewUpdateFromNode(player_view, frame + 0xCu, frame);
				break;
			case 3:
				PlayerViewUpdateSniper(player_view, frame + 0xCu, frame);
				break;
			case 4:
				PlayerViewUpdateIntoSniper(player_view, frame + 0xCu, frame);
				break;
			case 5:
				PlayerViewUpdateOutOfSniper(player_view, frame + 0xCu, frame);
				break;
			case 7:
				PlayerViewUpdateWinner(player_view, frame + 0xCu, frame);
				break;
			case 2:
			case 6:
				break;
			}
		}
		mode = PlayerView_mode(player_view);
		if (mode != 3u && mode != 4u && mode != 5u && (double)PlayerView_gun_tilt(player_view) != 0.0f)
		{
			ecx = local->at_C[1];
			edx = local->at_C[2];
			local->matrix3x3_xx = local->at_C[0];
			eax = local->at_C[3];
			local->matrix3x3_xy = ecx;
			ecx = local->at_C[4];
			local->matrix3x3_yx = eax;
			eax = local->at_C[6];
			local->matrix3x3_yy = ecx;
			ecx = local->at_C[7];
			local->matrix3x3_zx = eax;
			gun_tilt = PlayerView_gun_tilt_BITS(player_view);
			local->matrix3x3_xz = edx;
			edx = local->at_C[5];
			local->matrix3x3_zy = ecx;
			local->matrix3x3_yz = edx;
			local->matrix3x3_zz = local->at_C[8];
			MatrixSetEulerAngles(frame + 0x64u, 0u, gun_tilt, 0u);
			Matrix3x3Multiply(frame + 0xCu, frame + 0x30u, frame + 0x64u);
		}
		CameraBuildViewProjectionMatrices(PlayerView_camera(player_view), frame + 0xCu, frame);
		player_handle = PlayerView_player_handle(player_view);
		eax = 0u;
		if (player_handle != Players(0) && player_handle == Players(1))
			eax = 1u;
		result = vcSoundSetListener(frame + 0xCu, frame, eax);
		g_esp = g_esp + 0x88u;
		return result;
	}
	camera_4 = PlayerView_camera(player_view);
	PlayerView_history_count(player_view) = 0;
	CameraSetProjection(camera_4, LevelNearPlane_BITS, LevelFarPlane_BITS, 0x42820000u);
	CameraBuildViewProjectionMatrices(PlayerView_camera(player_view), CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA);
	result = vcSoundSetListener(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA, 0u);
	g_esp = g_esp + 0x88u;
	return result;
}

typedef volatile struct
{
	uint32_t screen_rect_left;
	uint32_t screen_rect_top;
	uint32_t screen_rect_right;
	uint32_t screen_rect_bottom;
	uint8_t gap_10[16];
	uint32_t at_20;
	uint8_t gap_24[4];
	uint32_t player_handle;    /* the handle of a Player */
	uint8_t gap_2C[24];
	uint32_t pad;
	uint32_t at_48;
	uint32_t player_handle_2;    /* the handle of a Player */
} PlayerCameraCreate_Locals;

/* Builds a player's view: the camera on the whole or half screen, the sniper screen, HUD and radar, the
   camera distances from the unit's spec, and the camera mode. */
void PlayerCameraCreate(uint32_t player_handle, uint32_t mode)
{
	PlayerCameraCreate_Locals *local = NULL;
	uint32_t camera_2 = 0, eax = 0, ebp = 0, entity = 0, frame = 0, history_left = 0, history_ptr = 0, ignored = 0, ignored_3 = 0, last_handle = 0, object_handle = 0, player = 0, player_2 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, player_handle_5 = 0, player_view = 0, radar = 0, screen_bottom = 0, sniper_screen_handle = 0;
	uint32_t mode_2 = 0, stack = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (PlayerCameraCreate_Locals *)XBOX_PTR(frame);
	mode_2 = mode;
	last_handle = GameObjectLastHandle;
	player_handle_3 = player_handle;
	PlayerCameraUnused(0) = 0u;
	if (player_handle_3 != last_handle)
	{
		GameObjectFromHandle(player_handle_3, &player, &ignored);
		last_handle = GameObjectLastHandle;
		ebp = GameObjectLastObject;
		stack = player;
	}
	else
	{
		ebp = GameObjectLastObject;
		stack = ebp;
	}
	if (player_handle_3 != last_handle)
	{
		GameObjectFromHandle(player_handle_3, &player, &ignored);
		last_handle = GameObjectLastHandle;
		ebp = GameObjectLastObject;
	}
	else
		player = ebp;
	if (Player_entity_handle(player) != last_handle)
	{
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored);
		else
			player = ebp;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored);
		ebp = entity;
	}
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x50u;
		return;
	}
	player_view = stack + 0x50u;
	x86_rep_stos32(player_view, 0u, 0xD4u);
	camera_2 = CameraCreate();
	PlayerView_camera(player_view) = camera_2;
	PlayerView_player_handle(player_view) = player_handle_3;
	PlayerView_gun_text_slot(player_view) = -1;
	PlayerView_history_count(player_view) = 0;
	PlayerView_camera_back(player_view) = MEMF(MEM32(MEM32(ebp) + 0xC4u));
	PlayerView_camera_height(player_view) = MEMF(MEM32(MEM32(ebp) + 0xCCu));
	PlayerView_camera_look_ahead(player_view) = MEMF(MEM32(MEM32(ebp) + 0xD0u));
	history_ptr = player_view + 0x20u;
	history_left = 0x3Cu;
	do
	{
		MEM32(history_ptr - 4u) = 0u;
		MEM32(history_ptr) = 0u;
		MEM32(history_ptr + 4u) = 0u;
		t1 = history_left;
		history_left = t1 - 1u;
		history_ptr += 0xCu;
	} while (t1 != 1u);
	vcScreenGetRect(frame);
	player_handle_2 = Players(0);
	if (player_handle_2 != 0u)
	{
		player_handle_5 = Players(1);
		if (player_handle_5 != 0u)
		{
			player_handle_4 = PlayerView_player_handle(player_view);
			if (player_handle_4 != player_handle_2)
			{
				if (player_handle_4 == player_handle_5)
				{
					screen_bottom = local->screen_rect_bottom;
					local->screen_rect_top = local->screen_rect_top + ((int32_t)(screen_bottom - ((int32_t)screen_bottom >> 31)) >> 1);
				}
			}
			else
			{
				screen_bottom = local->screen_rect_bottom;
				local->screen_rect_bottom = (int32_t)(screen_bottom - ((int32_t)screen_bottom >> 31)) >> 1;
			}
		}
	}
	CameraSetPerspective(PlayerView_camera(player_view), LevelNearPlane_BITS, LevelFarPlane_BITS, 0x42820000u, frame);
	player_2 = stack;
	x86_rep_stos32(frame + 0x2Cu, 0u, 9u);
	local->at_48 = 0u;
	local->pad = Player_pad(player_2);
	local->player_handle_2 = player_handle_3;
	vcRectCopy(frame + 0x2Cu, PlayerView_camera(player_view) + 0x2C0u);
	GameObjectCreate(0xDu, 3u, frame + 0x2Cu, 0x24u, &sniper_screen_handle, &ignored, &ignored_3);
	PlayerView_sniper_screen_handle(player_view) = sniper_screen_handle;
	x86_rep_stos32(frame + 0x2Cu, 0u, 9u);
	local->at_48 = 0u;
	local->pad = Player_pad(player_2);
	local->player_handle_2 = player_handle_3;
	vcRectCopy(frame + 0x2Cu, PlayerView_camera(player_view) + 0x2C0u);
	GameObjectCreate(0xDu, 0xAu, frame + 0x2Cu, 0x24u, &object_handle, &ignored, &ignored_3);
	MEM32(player_view + 0x34Cu) = object_handle;
	x86_rep_stos32(frame + 0x10u, 0u, 7u);
	vcScreenGetRect(frame);
	vcRectSet(frame + 0x10u, 0u, 0u, 0x12Cu, 0xE6u);
	vcRectOffset(frame + 0x10u, local->screen_rect_right - local->screen_rect_left - 0x12Cu, 0u);
	local->player_handle = player_handle_3;
	local->at_20 = 0xFu;
	GameObjectCreate(0xCu, 0u, frame + 0x10u, 0x1Cu, &radar, &ignored, &ignored_3);
	PlayerView_radar(player_view) = radar;
	PlayerCameraSetMode(player_view, mode_2);
	eax = PlayerCameraMade;
	PlayerCameraUnused(2) = 0u;
	PlayerCameraUnused(3) = 0u;
	if (eax == 0u)
		PlayerCameraMade = 1u;
	g_esp = g_esp + 0x50u;
}

/* Turns every pad item back on (clears ControllerItemsDisabled): as a level starts, and for a
   DisableControllerItemsAction with no items. */
uint32_t ControllerItemsDisabledClear(void)
{
	x86_rep_stos32(ControllerItemsDisabled_VA, 0u, 0xCu);
	return 0u;
}

/* Counts and returns how many of the four pad ports give a nonzero result from vcPadIsOpen. */
uint32_t PadCountOpenPorts(void)
{
	uint32_t i = 0, is_open = 0, open_count = 0;

	open_count = 0u;
	i = 0u;
	do
	{
		is_open = vcPadIsOpen(i);
		if (is_open != 0u)
			open_count++;
		i++;
	} while ((int32_t)i < 4);
	return open_count;
}

/* Returns the port index of the nth-th open pad, or 0xFFFFFFFF when fewer than nth of the four
   vcPadIsOpen ports are open. */
uint32_t PadGetNthOpenPort(uint32_t nth)
{
	uint32_t i = 0, is_open = 0, ports_left = 0;

	ports_left = nth;
	if ((int32_t)ports_left >= 4)
		return 0xFFFFFFFFu;
	i = 0u;
	for (;;)
	{
		is_open = vcPadIsOpen(i);
		if (is_open != 0u)
		{
			ports_left--;
			if ((int32_t)ports_left <= 0)
				break;
		}
		i++;
		if ((int32_t)i >= 4)
			return 0xFFFFFFFFu;
	}
	return i;
}

/* Whether any of the four pads just pressed A or START; puts that pad's port in the argument. */
uint32_t AnyPadStartOrAPressed(uint32_t found_port)
{
	uint32_t pad2_a = 0, pad2_start = 0, pad3_a = 0, pad3_start = 0, port = 0, vc_pad_pressed_start_ptr = 0;

	pad3_start = vcPad_pressed_start(vcPads(3));
	pad2_a = vcPad_pressed_a(vcPads(2));
	pad3_a = vcPad_pressed_a(vcPads(3));
	pad2_start = vcPad_pressed_start(vcPads(2));
	port = 0u;
	vc_pad_pressed_start_ptr = vcPad_pressed_start_VA(vcPads_VA);
	for (;;)
	{
		if ((int32_t)vc_pad_pressed_start_ptr < 0x2BE1F0)
		{
			if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || pad2_a != 0u || pad2_start != 0u || pad3_a != 0u || pad3_start != 0u)
				break;
		}
		else if (MEM32(vc_pad_pressed_start_ptr - 0x14u) != 0u || MEM32(vc_pad_pressed_start_ptr) != 0u)
			break;
		vc_pad_pressed_start_ptr += 0x210u;
		port++;
		if ((int32_t)vc_pad_pressed_start_ptr >= 0x2BEA30)
			return 0u;
	}
	MEM32(found_port) = port;
	return 1u;
}

/* Empties a player's two sniper model slots. */
uint32_t SniperModelsClear(uint32_t list)
{
	uint32_t list_2 = 0;

	list_2 = list;
	MEM32(list_2) = 0u;
	MEM32(list_2 + 4u) = 0u;
	return 0u;
}

/* Stores item in the first empty of the two slots at list and returns 1, or returns 0 when both slots
   are taken. */
void SniperModelsAdd(uint32_t list, uint32_t item)
{
	uint32_t i = 0, list_2 = 0;

	list_2 = list;
	i = 0u;
	do
	{
		if (MEM32(list_2 + i * 4u) == 0u)
		{
			MEM32(list_2 + i * 4u) = item;
			return;
		}
		i++;
	} while ((int32_t)i < 2);
}

/* The end of SniperModelsAdd. */
uint32_t SniperModelsAddTail(uint32_t slot, uint32_t list, uint32_t item)
{
	MEM32(list + slot * 4u) = item;
	return 1u;
}

/* Takes a model out of a player's sniper model slots. */
void SniperModelsRemove(uint32_t list, uint32_t item)
{
	uint32_t i = 0, item_2 = 0, list_2 = 0;

	item_2 = item;
	list_2 = list;
	i = 0u;
	do
	{
		if (MEM32(list_2 + i * 4u) == item_2)
			MEM32(list_2 + i * 4u) = 0u;
		i++;
	} while ((int32_t)i < 2);
}

/* Shows (arg 1) or hides the sniper models in the two-slot list: GameSessionFrame draws each player's
   view with that player's own sniper model hidden (scene flag 4). */
uint32_t SniperModelsSetVisible(uint32_t list, uint32_t visible)
{
	uint32_t i = 0, list_2 = 0, result = 0, visible_2 = 0;
	uint32_t clear = 0, set = 0;

	list_2 = list;
	visible_2 = visible;
	i = 0u;
	do
	{
		result = MEM32(list_2 + i * 4u);
		if (result != 0u)
		{
			if (visible_2 != 0u)
			{
				if (visible_2 == 1u)
				{
					clear = 4u;
					set = 0u;
					x86_call(vcSceneObjectChangeFlags_entry, 0x00027B8Fu, 3, result, set, clear);
					result = g_eax;
				}
			}
			else
			{
				clear = visible_2;
				set = 4u;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00027B8Fu, 3, result, set, clear);
				result = g_eax;
			}
		}
		i++;
	} while ((int32_t)i < 2);
	return result;
}

/* Adds hits to a player's count: shots_hit shots, missiles missiles. */
void PlayerHitsAdd(uint32_t player_index, uint32_t shots_hit, uint32_t missiles)
{
	uint32_t missiles_hit = 0, player_index_2 = 0;

	player_index_2 = player_index;
	missiles_hit = PlayerMissilesHit(player_index_2);
	PlayerShotsHit(player_index_2) = PlayerShotsHit(player_index_2) + shots_hit;
	PlayerMissilesHit(player_index_2) = missiles_hit + missiles;
}

/* Sets the text, the colour and the size of a player's HUD timer and whether it shows. */
uint32_t PlayerTimerSetText(uint32_t player_index, uint32_t text, uint32_t colour, uint32_t size, uint32_t visible)
{
	uint32_t hud = 0, ignored = 0, player = 0, player_handle = 0, result = 0;

	player_handle = Players(player_index);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored);
	else
		player = GameObjectLastObject;
	hud = Player_hud(player);
	if (hud != GameObjectLastHandle)
		GameObjectFromHandle(hud, &result, &ignored);
	else
		result = GameObjectLastObject;
	if (result != 0u)
	{
		result = HUDScreen_timer(result);
		if (result == 0u)
			return result;
		return TimerElementSetText(result, text, colour, size, visible);
	}
	return result;
}

/* Shows or hides a player's HUD timer. */
void PlayerTimerSetVisible(uint32_t player, uint32_t visible)
{
	uint32_t hud = 0, hud_screen = 0, ignored = 0, player_2 = 0, player_handle = 0, timer = 0;

	player_handle = Players(player);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player_2, &ignored);
	else
		player_2 = GameObjectLastObject;
	hud = Player_hud(player_2);
	if (hud != GameObjectLastHandle)
		GameObjectFromHandle(hud, &hud_screen, &ignored);
	else
		hud_screen = GameObjectLastObject;
	if (hud_screen != 0u)
	{
		timer = HUDScreen_timer(hud_screen);
		if (timer != 0u)
		{
			TimerElementSetVisible(timer, visible);
			return;
		}
	}
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	union { uint32_t u; float f; } dot;
	uint32_t at_C;
} PlayerUpdateLockOnTarget_Locals;

/* Moves a player's lock to the next enemy that is on screen and in sight (the nearest never targeted,
   else the one targeted longest ago), and drops it in cinema, with buttons off, or in versus with auto
   target off. */
uint32_t PlayerUpdateLockOnTarget(uint32_t player, uint32_t entity)
{
	PlayerUpdateLockOnTarget_Locals *local = NULL;
	uint32_t best_handle = 0, best_target = 0, camera = 0, demo_active = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, frame = 0, i = 0, ignored = 0, level_on = 0, lock_time = 0, object = 0, player_2 = 0, screen_x = 0, screen_y = 0, target = 0, target_handle = 0, target_list = 0, target_position = 0, visible = 0;
	uint32_t best_target_2 = 0, best_handle_2 = 0, stack = 0, targeted_time = 0, camera_3 = 0, stick_down = 0, stick_up = 0, stick_right = 0, stick_left = 0, entity_5 = 0, player_3 = 0;
	uint32_t t1 = 0;
	double dot = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (PlayerUpdateLockOnTarget_Locals *)XBOX_PTR(frame);
	player_3 = player;
	entity_5 = entity;
	player_2 = player;
	i = 0u;
	camera_3 = PlayerView_camera(Player_view_VA(player_2));
	t1 = ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA);
	local->at_C = 0x4CBEBC20u;
	best_handle_2 = 0u;
	targeted_time = 0xFFFFFFFFu;
	best_target_2 = 0u;
	if (t1 != 0u || CinemaPlaying != 0u)
	{
		entity_2 = entity;
		Entity_lock_targets(entity_2)[0] = 0u;
		Entity_lock_count(entity_2) = 0;
		g_esp = g_esp + 0x1Cu;
		return 0u;
	}
	if (PlayerCount <= 1 || (uint32_t)VersusAutoTargetOff == 0u)
	{
		TargetListBuild();
		entity_3 = entity_5;
		if ((uint32_t)Entity_side(entity_3) != 1u)
		{
			target_list = TargetListPositive_VA;
			stack = TargetListPositiveCount;
		}
		else
		{
			target_list = TargetListNegative_VA;
			stack = TargetListNegativeCount;
		}
		entity_handle = Entity_lock_targets(entity_3)[0];
		if (entity_handle == 0u)
		{
			stick_down = 0u;
			stick_up = 0u;
			stick_right = 0u;
			stick_left = 0u;
			AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, 1u);
			g_esp = g_esp + 0x1Cu;
			return Entity_lock_targets(entity_3)[0];
		}
		if (entity_handle != GameObjectLastHandle)
			GameObjectFromHandle(entity_handle, &entity_2, &ignored);
		else
			entity_2 = GameObjectLastObject;
		if (entity_2 == 0u)
		{
			stick_down = 0u;
			stick_up = 0u;
			stick_right = 0u;
			stick_left = 0u;
			AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, 1u);
			g_esp = g_esp + 0x1Cu;
			return Entity_lock_targets(entity_3)[0];
		}
		if ((int32_t)stack <= 0)
		{
			stick_down = 0u;
			stick_up = 0u;
			stick_right = 0u;
			stick_left = 0u;
			AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, 1u);
			g_esp = g_esp + 0x1Cu;
			return Entity_lock_targets(entity_3)[0];
		}
		for (;;)
		{
			target_handle = MEM32(target_list + i * 4u);
			if (target_handle != Entity_lock_targets(entity_3)[0])
			{
				if (target_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(target_handle, &object, &ignored);
					target = object;
				}
				else
					target = GameObjectLastObject;
				if (target != 0u)
				{
					level_on = GameplayLevelIsOn();
					if (level_on != 0u)
					{
						local->screen_x = 0xFFFFFFFFu;
						local->screen_y = 0xFFFFFFFFu;
						Entity_targeted_time(target) = 0u;
					}
					else
					{
						demo_active = DemoPlaybackIsActive();
						if (demo_active != 0u)
						{
							local->screen_x = 0xFFFFFFFFu;
							local->screen_y = 0xFFFFFFFFu;
							Entity_targeted_time(target) = 0u;
						}
						else
						{
							target_position = target + 8u;
							CameraProjectToScreen(camera_3, target_position, frame, frame + 4u);
							screen_x = local->screen_x;
							if ((int32_t)screen_x < 0)
								Entity_targeted_time(target) = 0u;
							else
							{
								screen_y = local->screen_y;
								if ((int32_t)screen_y < 0)
									Entity_targeted_time(target) = 0u;
								else
								{
									camera = camera_3;
									if (Camera_viewport(camera)[2] < (int32_t)screen_x || Camera_viewport(camera)[3] < (int32_t)screen_y)
										Entity_targeted_time(target) = 0u;
									else
									{
										lock_time = Entity_targeted_time(target);
										if (lock_time != 0u)
										{
											if (lock_time < targeted_time)
											{
												visible = ObjectPairIsVisible(entity_5, MEM32(target_list + i * 4u), target, 0u);
												if (visible != 0u)
												{
													targeted_time = Entity_targeted_time(target);
													best_handle_2 = MEM32(target_list + i * 4u);
													best_target_2 = target;
												}
												else
													Entity_targeted_time(target) = 0u;
											}
										}
										else
										{
											VectorSubtract(frame + 0x10u, target_position, entity_5 + 8u);
											dot = Vector3DotProduct(frame + 0x10u, frame + 0x10u);
											local->dot.f = (float)dot;
											if (dot < x87_float(local->at_C))
											{
												visible = ObjectPairIsVisible(entity_5, MEM32(target_list + i * 4u), target, 0u);
												if (visible == 0u)
													Entity_targeted_time(target) = 0u;
												else
												{
													local->at_C = local->dot.u;
													targeted_time = Entity_targeted_time(target);
													best_handle_2 = MEM32(target_list + i * 4u);
													best_target_2 = target;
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
			i++;
			if ((int32_t)stack <= (int32_t)i)
				break;
			entity_3 = entity_5;
		}
		best_handle = best_handle_2;
		if (best_handle == 0u)
		{
			entity_3 = entity_5;
			player_2 = player_3;
			stick_down = 0u;
			stick_up = 0u;
			stick_right = 0u;
			stick_left = 0u;
			AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, 1u);
			g_esp = g_esp + 0x1Cu;
			return Entity_lock_targets(entity_3)[0];
		}
		best_target = best_target_2;
		if (best_target == 0u)
		{
			entity_3 = entity_5;
			player_2 = player_3;
			stick_down = 0u;
			stick_up = 0u;
			stick_right = 0u;
			stick_left = 0u;
			AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, 1u);
			g_esp = g_esp + 0x1Cu;
			return Entity_lock_targets(entity_3)[0];
		}
		entity_3 = entity_5;
		Entity_lock_count(entity_3) = 1;
		Entity_lock_targets(entity_3)[0] = best_handle;
		Entity_targeted_time(best_target) = vcGameTime;
		SoundPlayTargetSwitch();
		g_esp = g_esp + 0x1Cu;
		return Entity_lock_targets(entity_3)[0];
	}
	entity_2 = entity;
	Entity_lock_targets(entity_2)[0] = 0u;
	Entity_lock_count(entity_2) = 0;
	g_esp = g_esp + 0x1Cu;
	return 0u;
}

/* When the controller of a watched player (MenuPlayer1PadWatched, MenuPlayer2PadWatched) is out, shows
   the screen that asks to reconnect it into its port and press START. */
uint32_t PlayerPadCheck(void)
{
	uint32_t ignored = 0, is_open = 0, pad_port = 0, result = 0, string_table = 0, string_table_2 = 0, text = 0;
	uint32_t stack = 0;

	string_table = StringTableGet();
	string_table_2 = string_table;
	if ((uint32_t)MenuPlayer1PadWatched != 0u)
	{
		is_open = vcPadIsOpen(PlayerPorts(0));
		if (is_open == 0u)
		{
			stack = PlayerPorts(0) + 1u;
			vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored);
			x86_call(crt_sprintf, 0x000358E6u, 4, PlayerPadReconnectMessage_VA, text, 1u, stack);
			pad_port = PlayerPorts(0);
			result = ScreenCreateTextObject(0u, PlayerPadReconnectMessage_VA, 3u, 0u, 1u, pad_port);
			return result;
		}
	}
	result = MenuPlayer2PadWatched;
	if (result == 0u)
		return result;
	result = vcPadIsOpen(PlayerPorts(1));
	if (result != 0u)
		return result;
	stack = PlayerPorts(1) + 1u;
	vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored);
	x86_call(crt_sprintf, 0x0003592Cu, 4, PlayerPadReconnectMessage_VA, text, 2u, stack);
	pad_port = PlayerPorts(1);
	result = ScreenCreateTextObject(0u, PlayerPadReconnectMessage_VA, 3u, 0u, 1u, pad_port);
	return result;
}

typedef volatile struct
{
	uint32_t data;
} PlayerRequestModeChange_Locals;

/* Sends the entity the player controls the message that asks for another mode: 0 battloid, 1 guardian, 2
   fighter, 3 sniper (VeritechBattloidChangeMode, VeritechGuardianChangeMode, VeritechFighterChangeMode
   answer it). */
uint32_t PlayerRequestModeChange(uint32_t ecx, uint32_t player_handle, uint32_t mode)
{
	PlayerRequestModeChange_Locals *local = NULL;
	uint32_t answered = 0, frame = 0, ignored = 0, ignored_2 = 0, player = 0;
	uint32_t mode_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (PlayerRequestModeChange_Locals *)XBOX_PTR(frame);
	mode_2 = mode;
	local->data = ecx;
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored);
	else
		player = GameObjectLastObject;
	local->data = mode_2;
	GameObjectSendMessage(0x3EDu, player_handle, Player_entity_handle(player), frame, 4u, local->data, &answered, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	return answered;
}

typedef volatile struct
{
	uint32_t pitch;
} PlayerSniperEnter_Locals;

/* Sets a player's view up for sniper mode (PlayerSetControls): the zoom at 0.3, the pitch from the
   model's node named by "GunEffectsText", the camera sound. */
void PlayerSniperEnter(uint32_t player)
{
	PlayerSniperEnter_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, gun_text_slot = 0, ignored = 0, ignored_2 = 0, sound_handle = 0, view = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (PlayerSniperEnter_Locals *)XBOX_PTR(frame);
	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	t1 = PlayerView_gun_text_slot(Player_view_VA(player));
	Player_sniper_zoom(player) = 0.3f;
	if (t1 == 0xFFFFFFFFu)
	{
		gun_text_slot = ObjectFindEmbeddedChildIndex(Entity_model(entity_2), GunEffectsText_VA);
		PlayerView_gun_text_slot(Player_view_VA(player)) = gun_text_slot;
	}
	SceneObjectGetAttachedTransform(Entity_model(entity_2), PlayerView_gun_text_slot(Player_view_VA(player)), frame + 0x14u, frame + 8u, &ignored_2, &ignored);
	MatrixGetHeadingPitch(frame + 0x14u, frame + 4u, frame);
	if (!(x87_float(local->pitch) < -6e+01))
	{
		if (x87_float(local->pitch) > 6e+01)
			local->pitch = 0x42700000u;
	}
	else
		local->pitch = 0xC2700000u;
	sound_handle = PlayerCameraSound;
	Player_sniper_pitch(player) = (float)x87_round(x87_float(local->pitch) * 0.016666668f);
	SoundSlotPlayBuffer(sound_handle);
	view = player + 0x50u;
	PlayerViewSetFieldOfView(view, float_to_bits((float)x87_round(65.0 - x87_round((double)Player_sniper_zoom(player) * 63.0))));
	PlayerViewSetGunTilt(view, local->pitch);
	Player_sniper_zoom_speed(player) = 0.0f;
	Player_sniper_pitch_speed(player) = 0.0f;
	Player_sniper_yaw_speed(player) = 0.0f;
	g_esp = g_esp + 0x38u;
}

/* Starts the camera's half-second turn into or out of the sniper view: finds the unit's "gun effects"
   node if the view has not yet and records the time and the duration. */
void PlayerViewStartSniperTurn(uint32_t player)
{
	uint32_t entity = 0, entity_handle = 0, gun_text_slot = 0, ignored = 0;

	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored);
	else
		entity = GameObjectLastObject;
	if ((uint32_t)PlayerView_gun_text_slot(Player_view_VA(player)) != 0xFFFFFFFFu)
	{
		PlayerView_transition_start(Player_view_VA(player)) = vcGameTime;
		PlayerView_transition_duration(Player_view_VA(player)) = 0x1F4;
		return;
	}
	gun_text_slot = ObjectFindEmbeddedChildIndex(Entity_model(entity), GunEffectsText_VA);
	PlayerView_gun_text_slot(Player_view_VA(player)) = gun_text_slot;
	PlayerView_transition_start(Player_view_VA(player)) = vcGameTime;
	PlayerView_transition_duration(Player_view_VA(player)) = 0x1F4;
}

/* Writes the 22 just-pressed flags of a pad (vcPad.pressed_left_x to pressed_back) into stats 0x46 to
   0x5B, counters the level's logic reads by number. */
uint32_t StatsSetPadPresses(uint32_t port)
{
	uint32_t i = 0, pressed_ptr = 0, stored_index = 0;

	i = 0x46u;
	pressed_ptr = vcPad_pressed_left_x_VA(vcPads(port));
	do
	{
		stored_index = StatsSetValue(i, 0u, MEM32(pressed_ptr));
		i++;
		pressed_ptr += 4u;
	} while ((int32_t)i <= 0x5B);
	return stored_index;
}

/* Within PlayerBoundsMargin of the level's ceiling with the nose up, or of its floor with the nose down,
   overrides the unit's pitch control to turn it back (capping its boost near the floor) and shows the
   HUD's boundary warning. */
uint32_t PlayerKeepInsideHeight(uint32_t entity)
{
	uint32_t controller = 0, ecx = 0, entity_2 = 0, ignored = 0, player = 0, result = 0;
	double control_boost = 0, control_pitch = 0, control_pitch_2 = 0, f0 = 0, player_bounds_margin = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	entity_2 = entity;
	player = Entity_flags(entity_2);
	if ((int8_t)(player >> 8) >= 0)
		ecx = entity;
	else
	{
		controller = Entity_controller(entity_2);
		if (controller != GameObjectLastHandle)
		{
			GameObjectFromHandle(controller, &player, &ignored);
			ecx = Player_hud(player);
		}
		else
		{
			player = GameObjectLastObject;
			ecx = Player_hud(player);
		}
	}
	player_bounds_margin = (double)PlayerBoundsMargin;
	t1 = 0.0001f;
	result = (player & ~0xFFFFu) | (uint16_t)x87_status(player_bounds_margin, t1, 0u);
	if (player_bounds_margin <= t1)
		return result;
	if (!((double)Entity_orientation(entity_2)[5] > -0.1f) || !(x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_y(Entity_position_VA(entity_2))))
	{
		f0 = (double)Entity_orientation(entity_2)[5];
		t2 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 < t2))
		{
			if (ecx != 0u)
				result = HUDScreenSetBoundaryWarning(ecx, 1u, 0u);
			return result;
		}
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin);
		t3 = (double)Vector3_y(Entity_position_VA(entity_2));
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (!(f0 >= t3))
		{
			if (ecx != 0u)
				result = HUDScreenSetBoundaryWarning(ecx, 1u, 0u);
			return result;
		}
		if (!((double)Vector3_y(Entity_position_VA(entity_2)) <= (double)LevelBox_min_y(PlayerLevelBounds_VA)))
		{
			control_pitch = x87_round(x87_round(1.0 - x87_round(x87_round((double)Vector3_y(Entity_position_VA(entity_2)) - (double)LevelBox_min_y(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin)) * 5.0);
			if (!(control_pitch > (double)Entity_control_pitch(entity_2)))
			{
				if (!((double)Entity_control_pitch(entity_2) > 1.0))
					control_pitch = (double)Entity_control_pitch(entity_2);
				else
					control_pitch = 1.0;
			}
			Entity_control_pitch(entity_2) = (float)control_pitch;
		}
		else
			Entity_control_pitch(entity_2) = 1.0;
		control_boost = (double)Entity_control_boost(entity_2);
		t4 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(control_boost, t4, 0u);
		if (control_boost < t4)
		{
			control_boost = 0.0f;
			Entity_control_boost(entity_2) = (float)control_boost;
			if (ecx == 0u)
				return result;
			return HUDScreenSetBoundaryWarning(ecx, 1u, 1u);
		}
		control_boost = (double)Entity_control_boost(entity_2);
		t5 = 0.3f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(control_boost, t5, 0u);
		if (!(control_boost > t5))
		{
			control_boost = (double)Entity_control_boost(entity_2);
			Entity_control_boost(entity_2) = (float)control_boost;
			if (ecx == 0u)
				return result;
			return HUDScreenSetBoundaryWarning(ecx, 1u, 1u);
		}
		control_boost = 0.3f;
		Entity_control_boost(entity_2) = (float)control_boost;
		if (ecx == 0u)
			return result;
		return HUDScreenSetBoundaryWarning(ecx, 1u, 1u);
	}
	y = (double)Vector3_y(Entity_position_VA(entity_2));
	t6 = (double)LevelBox_max_y(PlayerLevelBounds_VA);
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(y, t6, 0u);
	if (y >= t6)
	{
		Entity_control_pitch(entity_2) = -1.0;
		if (ecx == 0u)
			return result;
		return HUDScreenSetBoundaryWarning(ecx, 1u, 1u);
	}
	control_pitch = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)Vector3_y(Entity_position_VA(entity_2))) / (double)PlayerBoundsMargin));
	control_pitch_2 = (double)Entity_control_pitch(entity_2);
	t7 = -1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(control_pitch_2, t7, 1u);
	if (!(control_pitch_2 < t7))
	{
		control_pitch = x87_round(control_pitch * -5.0);
		t8 = (double)Entity_control_pitch(entity_2);
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(control_pitch, t8, 1u);
		if (!(control_pitch < t8))
			control_pitch = (double)Entity_control_pitch(entity_2);
	}
	else
		control_pitch = -1.0;
	Entity_control_pitch(entity_2) = (float)control_pitch;
	if (ecx == 0u)
		return result;
	return HUDScreenSetBoundaryWarning(ecx, 1u, 1u);
}

/* Within PlayerBoundsMargin of the sides of the level's box, turns the unit back (overriding its turn,
   sideways and boost controls and stopping the ones that would carry it out) and shows the HUD's
   boundary warning, keeping the edges it is near in the Player's bounds_bits. */
uint32_t PlayerKeepInsideBounds(uint32_t player, uint32_t entity)
{
	uint32_t at_edge = 0, bounds_bits = 0, controller = 0, entity_2 = 0, ignored = 0, player_2 = 0, player_3 = 0, result = 0;
	uint32_t stack = 0, result_2 = 0;
	double control_boost = 0, control_forward = 0, f0 = 0, player_bounds_margin = 0, t1 = 0;

	result_2 = entity;
	entity_2 = entity;
	result = Entity_flags(entity_2);
	at_edge = 0u;
	stack = 0x3F800000u;
	if ((int8_t)(result >> 8) < 0)
	{
		controller = Entity_controller(entity_2);
		if (controller != GameObjectLastHandle)
			GameObjectFromHandle(controller, &player_2, &ignored);
		else
			player_2 = GameObjectLastObject;
		result = Player_hud(player_2);
		result_2 = result;
	}
	player_bounds_margin = (double)PlayerBoundsMargin;
	t1 = 0.0001f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(player_bounds_margin, t1, 0u);
	if (player_bounds_margin <= t1)
		return result;
	player_3 = player;
	if (!((double)Entity_orientation(entity_2)[2] > -0.1f) || !(x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_x(Entity_position_VA(entity_2))))
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((bounds_bits & 2u) == 0u)
			bounds_bits &= ~2u;
		else
		{
			bounds_bits = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[2] < -0.9f)
				bounds_bits &= ~2u;
			else
				bounds_bits |= 2u;
		}
	}
	else
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[2] < -0.9f)
			bounds_bits &= ~2u;
		else
			bounds_bits |= 2u;
	}
	Player_bounds_bits(player_3) = bounds_bits;
	if (!((double)Entity_orientation(entity_2)[2] < 0.1f) || !(x87_round((double)LevelBox_min_x(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Vector3_x(Entity_position_VA(entity_2))))
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((bounds_bits & 1u) == 0u)
			bounds_bits &= ~1u;
		else
		{
			bounds_bits = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[2] > 0.9f)
				bounds_bits &= ~1u;
			else
				bounds_bits |= 1u;
		}
	}
	else
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[2] > 0.9f)
			bounds_bits &= ~1u;
		else
			bounds_bits |= 1u;
	}
	Player_bounds_bits(player_3) = bounds_bits;
	if ((double)Entity_control_forward(entity_2) < -0.0001f)
	{
		if ((x87_round((double)LevelBox_min_z(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Vector3_z(Entity_position_VA(entity_2)) && (double)Entity_orientation(entity_2)[8] > 0.0f) || (x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_z(Entity_position_VA(entity_2)) && (double)Entity_orientation(entity_2)[8] < 0.0f))
		{
			Entity_control_forward(entity_2) = 0.0f;
			at_edge = 1u;
		}
		if ((x87_round((double)LevelBox_min_x(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Vector3_x(Entity_position_VA(entity_2)) && (double)Entity_orientation(entity_2)[2] > 0.0f) || (x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_x(Entity_position_VA(entity_2)) && (double)Entity_orientation(entity_2)[2] < 0.0f))
		{
			Entity_control_forward(entity_2) = 0.0f;
			at_edge = 1u;
		}
	}
	if (!((double)Entity_control_jetpack(entity_2) < -0.0001f))
	{
		if ((double)Entity_control_jetpack(entity_2) > 0.0001f && x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_y(Entity_position_VA(entity_2)))
		{
			Entity_control_jetpack(entity_2) = 0.0f;
			at_edge = 1u;
		}
	}
	else if (x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Vector3_y(Entity_position_VA(entity_2)))
	{
		Entity_control_jetpack(entity_2) = 0.0f;
		at_edge = 1u;
	}
	if (!((double)Entity_orientation(entity_2)[8] < 0.1f) || !(x87_round((double)LevelBox_min_z(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Vector3_z(Entity_position_VA(entity_2))))
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((4u & bounds_bits) == 0u)
			bounds_bits &= ~4u;
		else
		{
			bounds_bits = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[8] > 0.9f)
				bounds_bits &= ~4u;
			else
				bounds_bits |= 4u;
		}
	}
	else
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[8] > 0.9f)
			bounds_bits &= ~4u;
		else
			bounds_bits |= 4u;
	}
	Player_bounds_bits(player_3) = bounds_bits;
	if (!((double)Entity_orientation(entity_2)[8] > -0.1f) || !(x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Vector3_z(Entity_position_VA(entity_2))))
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((bounds_bits & 8u) == 0u)
			bounds_bits &= ~8u;
		else
		{
			bounds_bits = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[8] < -0.9f)
				bounds_bits &= ~8u;
			else
				bounds_bits |= 8u;
		}
	}
	else
	{
		bounds_bits = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[8] < -0.9f)
			bounds_bits &= ~8u;
		else
			bounds_bits |= 8u;
	}
	Player_bounds_bits(player_3) = bounds_bits;
	if ((bounds_bits & 2u) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[8] > 0.0f)
			stack = 0xBF800000u;
		if (!((double)Vector3_x(Entity_position_VA(entity_2)) >= (double)LevelBox_max_x(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)Vector3_x(Entity_position_VA(entity_2))) / (double)PlayerBoundsMargin));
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
		at_edge = 1u;
	}
	if ((((uint8_t)Player_bounds_bits(player_3)) & 1u) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[8] < 0.0f)
			stack = 0xBF800000u;
		if (!((double)Vector3_x(Entity_position_VA(entity_2)) <= (double)LevelBox_min_x(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)Vector3_x(Entity_position_VA(entity_2)) - (double)LevelBox_min_x(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin));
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
		at_edge = 1u;
	}
	if ((((uint8_t)Player_bounds_bits(player_3)) & 4u) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[2] > 0.0f)
			stack = 0xBF800000u;
		if (!((double)Vector3_z(Entity_position_VA(entity_2)) <= (double)LevelBox_min_z(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)Vector3_z(Entity_position_VA(entity_2)) - (double)LevelBox_min_z(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin));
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
		at_edge = 1u;
	}
	if ((((uint8_t)Player_bounds_bits(player_3)) & 8u) == 0u)
	{
		if (at_edge == 0u)
		{
			result = result_2;
			if (result != 0u)
				result = HUDScreenSetBoundaryWarning(result, 0u, 0u);
			return result;
		}
	}
	else
	{
		if ((double)Entity_orientation(entity_2)[2] < 0.0f)
			stack = 0xBF800000u;
		if (!((double)Vector3_z(Entity_position_VA(entity_2)) >= (double)LevelBox_max_z(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)Vector3_z(Entity_position_VA(entity_2))) / (double)PlayerBoundsMargin));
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
	Entity_control_sideways(entity_2) = 0.0f;
	if (!(control_forward < 0.0f))
	{
		if (!((double)Entity_control_forward(entity_2) > 1.0))
			control_forward = (double)Entity_control_forward(entity_2);
		else
			control_forward = 1.0;
	}
	else
		control_forward = 0.0f;
	Entity_control_forward(entity_2) = (float)control_forward;
	if ((double)Entity_control_boost(entity_2) < 0.0f)
	{
		control_boost = 0.0f;
		result = result_2;
		Entity_control_boost(entity_2) = (float)control_boost;
		if (result == 0u)
			return result;
		return HUDScreenSetBoundaryWarning(result, 0u, 1u);
	}
	if (!((double)Entity_control_boost(entity_2) > 0.3f))
	{
		control_boost = (double)Entity_control_boost(entity_2);
		result = result_2;
		Entity_control_boost(entity_2) = (float)control_boost;
		if (result == 0u)
			return result;
		return HUDScreenSetBoundaryWarning(result, 0u, 1u);
	}
	control_boost = 0.3f;
	result = result_2;
	Entity_control_boost(entity_2) = (float)control_boost;
	if (result == 0u)
		return result;
	return HUDScreenSetBoundaryWarning(result, 0u, 1u);
}

/* Handles B in the modes that lock several targets: pressing it drops the locks, holding it adds one
   every 200 ms (EntityAcquireTarget), and letting it go pulls the entity's second trigger, so the
   missiles fire at them. */
uint32_t PlayerControlsReadSecondTrigger(uint32_t lock_entity, uint32_t entity_handle, uint32_t player, uint32_t port)
{
	uint32_t b_disabled = 0, entity = 0, entity_handle_2 = 0, flags = 0, ignored = 0, now = 0, player_3 = 0, result = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0;
	uint32_t stack = 0, port_2 = 0, player_4 = 0, entity_3 = 0;
	double f0 = 0, t1 = 0;

	player_4 = player;
	port_2 = port;
	entity_handle_2 = entity_handle;
	now = vcGameTime;
	if (entity_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle_2, &entity, &ignored);
	else
		entity = GameObjectLastObject;
	entity_3 = entity;
	result = Entity_flags(lock_entity);
	if ((result & 4u) == 0u)
		result &= ~0x18u;
	else
		result &= ~8u;
	Entity_flags(lock_entity) = result;
	b_disabled = ControllerItems_b(ControllerItemsDisabled_VA);
	if (b_disabled == 0u)
	{
		vc_pad_offset_2 = port * 0x210u;
		if (MEM32(vc_pad_offset_2 + vcPad_pressed_b_VA(vcPads_VA)) == 0u)
		{
			player_3 = player;
			if (FLOAT_AT(vc_pad_offset_2 + vcPad_b_VA(vcPads_VA)) == 0.0f || now < Player_lock_on_time(player_3))
			{
				result = MEM32(vc_pad_offset_2 + vcPad_released_b_VA(vcPads_VA));
				if (result != 0u)
				{
					flags = Entity_flags(lock_entity) | 0x18u;
					Entity_flags(lock_entity) = flags;
					return flags;
				}
			}
			else
			{
				Player_lock_on_time(player_3) = now + 0xC8u;
				result = EntityAcquireTarget(entity_3, lock_entity);
				b_disabled = ControllerItems_b(ControllerItemsDisabled_VA);
				if (b_disabled == 0u)
				{
					result = MEM32(vc_pad_offset_2 + vcPad_released_b_VA(vcPads_VA));
					if (result != 0u)
					{
						flags = Entity_flags(lock_entity) | 0x18u;
						Entity_flags(lock_entity) = flags;
						return flags;
					}
				}
			}
		}
		else
		{
			result = EntityLockOnKeepFirst(lock_entity);
			player_3 = player_4;
			Player_lock_on_time(player_3) = now + 0xC8u;
			b_disabled = ControllerItems_b(ControllerItemsDisabled_VA);
			if (b_disabled == 0u)
			{
				if (FLOAT_AT(vc_pad_offset_2 + vcPad_b_VA(vcPads_VA)) == 0.0f || now < Player_lock_on_time(player_3))
				{
					result = MEM32(vc_pad_offset_2 + vcPad_released_b_VA(vcPads_VA));
					if (result != 0u)
					{
						flags = Entity_flags(lock_entity) | 0x18u;
						Entity_flags(lock_entity) = flags;
						return flags;
					}
				}
				else
				{
					Player_lock_on_time(player_3) = now + 0xC8u;
					result = EntityAcquireTarget(entity_3, lock_entity);
					b_disabled = ControllerItems_b(ControllerItemsDisabled_VA);
					if (b_disabled == 0u)
					{
						result = MEM32(vc_pad_offset_2 + vcPad_released_b_VA(vcPads_VA));
						if (result != 0u)
						{
							flags = Entity_flags(lock_entity) | 0x18u;
							Entity_flags(lock_entity) = flags;
							return flags;
						}
					}
				}
			}
		}
	}
	if (Entity_lock_count(lock_entity) <= 1 || b_disabled != 0u)
		return result;
	vc_pad_offset = port_2 * 0x210u;
	if (FLOAT_AT(vc_pad_offset + vcPad_b_VA(vcPads_VA)) != 0.0f)
		stack = 0u;
	else
	{
		result = MEM32(vc_pad_offset + vcPad_released_b_VA(vcPads_VA));
		stack = 1u;
		if (result != 0u)
		{
			stack = 0u;
			f0 = (double)(int32_t)stack;
			t1 = 0.0f;
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (f0 != t1)
				result = EntityLockOnKeepFirst(lock_entity);
			return result;
		}
	}
	f0 = (double)(int32_t)stack;
	t1 = 0.0f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 != t1)
		result = EntityLockOnKeepFirst(lock_entity);
	return result;
}

/* The sniper view's pad: the triggers zoom, the left stick looks up and down (ControlsInvertSniper) and
   turns the unit, more slowly the more it is zoomed in; X or B held charges the shot and letting go
   fires it with a random recoil; the lock-on buttons and the right stick choose a target and START
   pauses. Y, or sinking to 60 units over the level's floor, leaves the mode. */
uint32_t PlayerSniperControls(uint32_t player_handle)
{
	bool L_03E40F = false, L_03E415 = false, L_03E4B6 = false, L_03E5D0 = false;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, entity_spec = 0, ignored = 0, ignored_2 = 0, level_on = 0, lock_on = 0, pad_offset = 0, pad_offset_2 = 0, paused = 0, player = 0, player_3 = 0, player_handle_2 = 0, player_sniper_lock_on_button_time = 0, result = 0, right_stick_disabled = 0, stick_down = 0, stick_left = 0, stick_right = 0, stick_up = 0, view = 0;
	uint32_t pad_offset_3 = 0, stick_down_3 = 0, result_2 = 0, pad_offset_4 = 0;
	float sniper_pitch_speed = 0;
	double f0 = 0, f1 = 0, hit_points = 0, random_unit = 0, sniper_charge = 0, sniper_pitch_speed_2 = 0, sniper_yaw_speed = 0, sniper_zoom_speed = 0, turn = 0, t1 = 0, t2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	entity_handle = Player_entity_handle(player_3);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	pad_offset_2 = Player_pad(player_3);
	result = vcGameTime;
	pad_offset_3 = pad_offset_2;
	result_2 = result;
	if (entity_2 != 0u)
	{
		hit_points = (double)Entity_hit_points(entity_2);
		t1 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return result;
		pad_offset_2 = pad_offset_2 * 0x210u;
		Entity_control_forward(entity_2) = 0.0f;
		Entity_control_sideways(entity_2) = 0.0f;
		Entity_control_jetpack(entity_2) = 0.0f;
		pad_offset_4 = pad_offset_2;
		sniper_zoom_speed = (double)Player_sniper_zoom_speed(player_3);
		f1 = x87_round(x87_round(x87_round(x87_round(x87_round(fabs(x87_round(FLOAT_AT(pad_offset_2 + vcPad_right_trigger_VA(vcPads_VA)) - FLOAT_AT(pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA)))) * FLOAT_AT(pad_offset_2 + vcPad_right_trigger_VA(vcPads_VA))) - FLOAT_AT(pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.85f))) * 0.01f) + (double)Player_sniper_zoom_speed(player_3));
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
				Player_sniper_zoom(player_3) = 1.0;
			}
		}
		else
		{
			Player_sniper_zoom(player_3) = 0.0f;
			Player_sniper_zoom_speed(player_3) = (float)sniper_zoom_speed;
		}
		sniper_zoom_speed = x87_round((double)Player_sniper_zoom_speed(player_3) * 0.7f);
		Player_sniper_zoom_speed(player_3) = (float)sniper_zoom_speed;
		if (fabs(sniper_zoom_speed) < 0.0001f)
			Player_sniper_zoom_speed(player_3) = 0.0f;
		view = player_3 + 0x50u;
		PlayerViewSetFieldOfView(view, float_to_bits((float)x87_round(65.0 - x87_round((double)Player_sniper_zoom(player_3) * 63.0))));
		sniper_pitch_speed_2 = x87_round(fabs(FLOAT_AT(pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
		if ((uint32_t)ControlsInvertSniper != 0u)
			sniper_pitch_speed_2 = -sniper_pitch_speed_2;
		sniper_pitch_speed = Player_sniper_pitch_speed(player_3);
		sniper_pitch_speed_2 = x87_round(x87_round(x87_round(sniper_pitch_speed_2 * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.975f))) * 0.007f) + (double)Player_sniper_pitch_speed(player_3));
		Player_sniper_pitch_speed(player_3) = (float)sniper_pitch_speed_2;
		if (!(sniper_pitch_speed_2 < -0.07f))
		{
			if (sniper_pitch_speed_2 > 0.07f)
				sniper_pitch_speed_2 = 0.07f;
		}
		else
			sniper_pitch_speed_2 = -0.07f;
		Player_sniper_pitch_speed(player_3) = (float)sniper_pitch_speed_2;
		Player_sniper_pitch(player_3) = (float)x87_round(x87_round((double)Player_sniper_pitch(player_3) - sniper_pitch_speed_2) + (double)Player_sniper_recoil_pitch(player_3));
		if (!(fabs((double)Player_sniper_recoil_pitch(player_3)) < 0.0001f))
			Player_sniper_recoil_pitch(player_3) = (float)x87_round((double)Player_sniper_recoil_decay(player_3) * (double)Player_sniper_recoil_pitch(player_3));
		else
			Player_sniper_recoil_pitch(player_3) = 0.0f;
		if (!((double)Player_sniper_pitch(player_3) < -1.0))
		{
			if ((double)Player_sniper_pitch(player_3) > 1.0)
			{
				Player_sniper_pitch_speed(player_3) = sniper_pitch_speed;
				Player_sniper_pitch(player_3) = 1.0;
			}
		}
		else
		{
			Player_sniper_pitch_speed(player_3) = sniper_pitch_speed;
			Player_sniper_pitch(player_3) = -1.0;
		}
		sniper_pitch_speed_2 = x87_round((double)Player_sniper_pitch_speed(player_3) * 0.7f);
		Player_sniper_pitch_speed(player_3) = (float)sniper_pitch_speed_2;
		if (fabs(sniper_pitch_speed_2) < 0.0001f)
			Player_sniper_pitch_speed(player_3) = 0.0f;
		PlayerViewSetGunTilt(view, float_to_bits((float)x87_round((double)Player_sniper_pitch(player_3) * 6e+01)));
		turn = (double)Entity_turn(entity_2);
		f1 = x87_round(x87_round(x87_round(x87_round(fabs(FLOAT_AT(pad_offset_2 + vcPads_VA)) * FLOAT_AT(pad_offset_2 + vcPads_VA)) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.975f))) * 0.1f) + (double)Player_sniper_yaw_speed(player_3));
		Player_sniper_yaw_speed(player_3) = (float)f1;
		if (!(f1 < -0.5))
		{
			if (f1 > 0.5)
				f1 = 0.5;
		}
		else
			f1 = -0.5;
		Player_sniper_yaw_speed(player_3) = (float)f1;
		f1 = x87_round(f1 + (double)Entity_turn(entity_2));
		Entity_turn(entity_2) = (float)f1;
		Entity_turn(entity_2) = (float)x87_round(f1 + (double)Player_sniper_recoil_yaw(player_3));
		if (!(fabs((double)Player_sniper_recoil_yaw(player_3)) < 0.0001f))
			Player_sniper_recoil_yaw(player_3) = (float)x87_round((double)Player_sniper_recoil_decay(player_3) * (double)Player_sniper_recoil_yaw(player_3));
		else
			Player_sniper_recoil_yaw(player_3) = 0.0f;
		if (!((double)Entity_turn(entity_2) < -1.0))
		{
			if ((double)Entity_turn(entity_2) > 1.0)
			{
				Player_sniper_yaw_speed(player_3) = (float)turn;
				Entity_turn(entity_2) = 1.0;
			}
		}
		else
		{
			Player_sniper_yaw_speed(player_3) = (float)turn;
			Entity_turn(entity_2) = -1.0;
		}
		sniper_yaw_speed = x87_round((double)Player_sniper_yaw_speed(player_3) * 0.65f);
		Player_sniper_yaw_speed(player_3) = (float)sniper_yaw_speed;
		if (fabs(sniper_yaw_speed) < 0.0001f)
			Player_sniper_yaw_speed(player_3) = 0.0f;
		turn = x87_round((double)Entity_turn(entity_2) * 0.65f);
		Entity_turn(entity_2) = (float)turn;
		if (fabs(turn) < 0.0001f)
			Entity_turn(entity_2) = 0.0f;
		if ((ControllerItems_x(ControllerItemsDisabled_VA) != 0u || !(FLOAT_AT(pad_offset_2 + vcPad_x_VA(vcPads_VA)) > 0.0f)) && (ControllerItems_b(ControllerItemsDisabled_VA) != 0u || !(FLOAT_AT(pad_offset_2 + vcPad_b_VA(vcPads_VA)) > 0.0f)))
		{
			if ((double)Entity_sniper_charge(entity_2) > 0.0f)
			{
				Entity_flags(entity_2) |= 0x14u;
				random_unit = vcRandomUnit();
				stick_down_3 = 0x3F800000u;
				if (!(random_unit >= 0.5))
					stick_down_3 = 0xBF800000u;
				random_unit = vcRandomUnit();
				entity_spec = Entity_spec(entity_2);
				Player_sniper_recoil_pitch(player_3) = (float)x87_round(x87_round(x87_round(x87_round(x87_round(random_unit * x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(entity_spec)))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.9f))) * 0.01f) + 0.001f) * x87_float(stick_down_3));
				random_unit = vcRandomUnit();
				stick_down_3 = 0x3F800000u;
				if (!(random_unit >= 0.5))
					stick_down_3 = 0xBF800000u;
				random_unit = vcRandomUnit();
				Player_sniper_recoil_yaw(player_3) = (float)x87_round(x87_round(x87_round(x87_round(x87_round(random_unit * x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(Entity_spec(entity_2))))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.9f))) * 0.2f) + 0.005f) * x87_float(stick_down_3));
				Player_sniper_recoil_decay(player_3) = (float)x87_round(x87_round((double)Player_sniper_zoom(player_3) * 0.1f) + 0.6f);
			}
		}
		else
		{
			sniper_charge = x87_round((double)Entity_sniper_charge(entity_2) + 0.65999997f);
			Entity_sniper_charge(entity_2) = (float)sniper_charge;
			if (sniper_charge > (double)Entity_gun_ammo(entity_2))
				Entity_sniper_charge(entity_2) = Entity_gun_ammo(entity_2);
			vcPadRumbleStart(Player_pad(player_3), 0xFu, x87_ftol(x87_round(x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(Entity_spec(entity_2)))) * 255.0)), &ignored_2, &ignored);
		}
		if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == 0u)
		{
			if (FLOAT_AT(pad_offset_2 + vcPad_white_VA(vcPads_VA)) > 0.0f || FLOAT_AT(pad_offset_2 + vcPad_black_VA(vcPads_VA)) > 0.0f)
				stick_down_3 = 1u;
			else
			{
				stick_down_3 = 0u;
				if (FLOAT_AT(pad_offset_2 + vcPad_right_thumb_VA(vcPads_VA)) > 0.0f)
					stick_down_3 = 1u;
			}
			L_03E40F = !((double)(int32_t)stick_down_3 > 0.0f);
			if (!L_03E40F)
			{
				player_sniper_lock_on_button_time = result_2;
				L_03E4B6 = player_sniper_lock_on_button_time - PlayerSniperLockOnButtonTime <= 0xC8u;
				if (!L_03E4B6)
				{
					PlayerUpdateLockOnTarget(player_3, entity_2);
					PlayerSniperLockOnButtonTime = player_sniper_lock_on_button_time;
					L_03E415 = true;
				}
			}
		}
		if (L_03E40F || !L_03E4B6)
		{
			if (L_03E40F || !L_03E415)
				PlayerSniperLockOnButtonTime = 0u;
		}
		if (L_03E4B6 || ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == 0u)
		{
			if (fabs(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA))) > 0.5 || fabs(FLOAT_AT(pad_offset_2 + vcPad_right_y_VA(vcPads_VA))) > 0.5)
			{
				L_03E5D0 = Player_lock_stick_held(player_3) != 0u;
				if (!L_03E5D0)
				{
					lock_on = EntityLockOnIsEnabled(entity_2);
					if (lock_on != 0u)
					{
						right_stick_disabled = ControllerItems_right_stick(ControllerItemsDisabled_VA);
						stick_up = 0u;
						if (right_stick_disabled != 0u || !(FLOAT_AT(pad_offset_2 + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
						{
							stick_down_3 = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								if (right_stick_disabled != 0u)
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
							else
							{
								stick_up = 1u;
								if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
						}
						else
						{
							stick_down_3 = 1u;
							if (!(FLOAT_AT(pad_offset_2 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								if (right_stick_disabled != 0u)
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
							else
							{
								stick_up = 1u;
								if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_2 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
						}
						AimTargetSelectNearest(player_3, entity_2, stick_left, stick_right, stick_up, stick_down_3, 1u);
						Player_lock_stick_held(player_3) = 1u;
						Player_lock_stick_time(player_3) = result_2;
						Player_lock_stick_delay(player_3) = 0x1F4u;
					}
					L_03E5D0 = Player_lock_stick_held(player_3) != 0u;
				}
				if (L_03E5D0)
				{
					if (Player_lock_stick_delay(player_3) < result_2 - Player_lock_stick_time(player_3))
					{
						right_stick_disabled = ControllerItems_right_stick(ControllerItemsDisabled_VA);
						if (right_stick_disabled != 0u || !(FLOAT_AT(pad_offset_2 + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
						{
							stick_down = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_up = 0u;
								if (right_stick_disabled != 0u)
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
							else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								stick_up = 0u;
								if (right_stick_disabled != 0u)
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
							else
							{
								stick_up = 1u;
								if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
						}
						else
						{
							stick_down = 1u;
							if (!(FLOAT_AT(pad_offset_4 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								stick_up = 0u;
								if (right_stick_disabled != 0u)
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
							else
							{
								stick_up = 1u;
								if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									stick_right = 0u;
									if (right_stick_disabled != 0u)
										stick_left = 0u;
									else if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
								else
								{
									stick_right = 1u;
									if (!(FLOAT_AT(pad_offset_4 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										stick_left = 0u;
									else
										stick_left = 1u;
								}
							}
						}
						AimTargetSelectNearest(player_3, entity_2, stick_left, stick_right, stick_up, stick_down, 1u);
						Player_lock_stick_time(player_3) = result_2;
						Player_lock_stick_delay(player_3) = 0x1F4u;
					}
				}
			}
			else
				Player_lock_stick_held(player_3) = 0u;
		}
		else
			Player_lock_stick_held(player_3) = 0u;
		pad_offset = pad_offset_4;
		if (MEM32(pad_offset + vcPad_pressed_start_VA(vcPads_VA)) != 0u)
		{
			paused = GameIsPaused();
			if (paused == 0u)
			{
				level_on = GameplayLevelIsOn();
				if (level_on == 0u)
					GameSetPaused(1u, pad_offset_3, level_on);
			}
		}
		result = ControllerItems_y(ControllerItemsDisabled_VA);
		if (result != 0u)
			pad_offset_4 = 0u;
		else
		{
			result = MEM32(pad_offset + vcPad_pressed_y_VA(vcPads_VA));
			pad_offset_4 = 1u;
			if (result == 0u)
			{
				pad_offset_4 = 0u;
				if ((double)(int32_t)pad_offset_4 > 0.0f)
					Entity_flags(entity_2) |= 0x20u;
				f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
				t2 = (double)Vector3_y(Entity_position_VA(entity_2));
				result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
				if (f0 >= t2)
					Entity_flags(entity_2) |= 0x20u;
				return result;
			}
		}
		if ((double)(int32_t)pad_offset_4 > 0.0f)
			Entity_flags(entity_2) |= 0x20u;
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t2 = (double)Vector3_y(Entity_position_VA(entity_2));
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 >= t2)
			Entity_flags(entity_2) |= 0x20u;
	}
	return result;
}

/* Reads an object of the Player type from a file (GameObjectLoad). Hands back its handle. */
uint32_t Player_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, level_on = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	player_handle = PlayerCreateFromFile(file_2, type);
	player_handle_3 = player_handle;
	if (player_handle_3 == 0u)
		return player_handle;
	if ((int32_t)version_2 < 1)
		return player_handle_3;
	if (player_handle_3 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_3, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	vcFileReadU32(file_2, player_2 + 0x3F0u);
	vcFileReadU32(file_2, player_2 + 0x3ECu);
	if ((int32_t)version_2 >= 2)
		vcFileReadU32(file_2, player_2 + 0x3F4u);
	level_on = GameplayLevelIsOn();
	if (level_on != 0u)
		Player_pad(player_2) += 4u;
	if ((int32_t)version_2 > 2)
	{
		vcFileReadU32(file_2, player_2 + 0x3F8u);
		return player_handle_3;
	}
	Player_start_speed(player_2) = 0.0f;
	return player_handle_3;
}

/* The Player type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Player_Startup(void)
{
	uint32_t player_camera_sound = 0, player_click_sound = 0, result = 0;

	player_camera_sound = ObjectCreateFromDefinition(CameraWavText_VA);
	PlayerCameraSound = player_camera_sound;
	player_click_sound = ObjectCreateFromDefinition(ClickWavText_VA);
	PlayerClickSound = player_click_sound;
	vcObjectListCreate(PlayerDisabledControlSounds_VA, 8u, PlayerDisabledControlClickWavText_VA, 0x42C80000u, 0x43480000u);
	result = vcObjectListCreate(PlayerNoAmmoSounds_VA, 2u, PlayerNoAmmoClickWavText_VA, 0x43FA0000u, 0x447A0000u);
	LevelBox_min_x(PlayerLevelBounds_VA) = -5e+04;
	LevelBox_min_y(PlayerLevelBounds_VA) = -5e+04;
	LevelBox_min_z(PlayerLevelBounds_VA) = -5e+04;
	LevelBox_max_x(PlayerLevelBounds_VA) = 5e+04;
	LevelBox_max_y(PlayerLevelBounds_VA) = 5e+04;
	LevelBox_max_z(PlayerLevelBounds_VA) = 5e+04;
	return result;
}

/* The Player type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Player_Shutdown(void)
{
	uint32_t handle = 0;

	vcObjectRelease(PlayerCameraSound);
	handle = PlayerSpareSound;
	PlayerCameraSound = 0u;
	vcObjectRelease(handle);
	handle = PlayerClickSound;
	PlayerSpareSound = 0u;
	vcObjectRelease(handle);
	PlayerClickSound = 0u;
	vcObjectListRelease(PlayerNoAmmoSounds_VA);
	return vcObjectListRelease(PlayerDisabledControlSounds_VA);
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
	uint32_t ignored = 0, player = 0, player_handle_2 = 0, result = 0, unit_type_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_handle_2, &player, &ignored);
	else
		player = GameObjectLastObject;
	unit_type_2 = unit_type;
	MEM32(unit_type_2) = Player_start_unit(player);
	MEM32(mode) = Player_start_mode(player);
	result = GameplayLevelIsOn();
	if (result == 0u)
	{
		result = DemoPlaybackIsActive();
		if (result != 0u)
			MEM32(unit_type_2) = 0x1Cu;
		return result;
	}
	MEM32(unit_type_2) = 0x1Cu;
	return result;
}

/* A Player's start speed (its +0x3F8, read from the level's file): the fraction of its top speed its
   unit starts moving at; PlayerSetupUnit stores it in the unit's launch_speed. */
double PlayerGetStartSpeed(uint32_t player_handle)
{
	uint32_t ignored = 0, player = 0, player_handle_2 = 0;
	double start_speed = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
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
uint32_t PlayerControlsReadButtons(uint32_t player, uint32_t player_handle, uint32_t entity_record)
{
	bool L_03EEA4 = false, L_03EEAA = false, L_03EEB6 = false, L_03EFDB = false;
	uint32_t can_put_down = 0, controls = 0, eax = 0, ecx = 0, entity = 0, ignored = 0, ignored_2 = 0, lock_on = 0, now = 0, object_handle = 0, pad_port = 0, player_2 = 0, player_handle_2 = 0, port = 0, right_stick_disabled = 0, stick_down = 0, stick_left = 0, stick_right = 0, stick_up = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0, vc_pad_offset_3 = 0;
	uint32_t stack = 0, now_2 = 0, pad_port_3 = 0, mode_2 = 0, entity_record_2 = 0;
	double f0 = 0, hit_points = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	entity_record_2 = entity_record;
	now = vcGameTime;
	entity = entity_record;
	hit_points = (double)Entity_hit_points(entity);
	t1 = 0.0f;
	player_2 = player;
	player_handle_2 = player_handle;
	ecx = Player_pad(player_2);
	player = (player & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
	pad_port_3 = ecx;
	now_2 = now;
	if (hit_points <= t1)
		return player;
	controls = Player_controls(player_2);
	if (controls == 6u || controls == 8u)
	{
		if ((uint32_t)PlayerModeRequestPending != 0u)
		{
			if (now < PlayerModeRequestTime)
			{
				if (ControllerItems_y(ControllerItemsDisabled_VA) != 0u)
					stack = 0u;
				else
				{
					stack = 1u;
					if (vcPad_pressed_y(vcPads(ecx)) == 0u)
						stack = 0u;
				}
				if ((double)(int32_t)stack > 0.0f)
				{
					mode_2 = PlayerModeRequestMode;
					PlayerRequestModeChange(ecx, player_handle_2, mode_2);
					ecx = pad_port_3;
				}
			}
			else
				PlayerModeRequestPending = 0u;
		}
		else if (ControllerItems_dpad_left(ControllerItemsDisabled_VA) != 0u || vcPad_pressed_left(vcPads(ecx)) == 0u)
		{
			if (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != 0u)
			{
				if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == 0u && vcPad_pressed_right(vcPads(ecx)) != 0u)
				{
					PlayerModeRequestPending = 1u;
					PlayerModeRequestTime = now + 0x1F4u;
					PlayerModeRequestMode = 2u;
				}
			}
			else
			{
				vc_pad_offset_2 = ecx * 0x210u;
				if (MEM32(vc_pad_offset_2 + vcPad_pressed_up_VA(vcPads_VA)) == 0u)
				{
					if (MEM32(vc_pad_offset_2 + vcPad_pressed_down_VA(vcPads_VA)) == 0u)
					{
						if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == 0u && vcPad_pressed_right(vcPads(ecx)) != 0u)
						{
							PlayerModeRequestPending = 1u;
							PlayerModeRequestTime = now + 0x1F4u;
							PlayerModeRequestMode = 2u;
						}
					}
					else
					{
						PlayerModeRequestPending = 1u;
						PlayerModeRequestTime = now + 0x1F4u;
						PlayerModeRequestMode = 1u;
						Entity_control_forward(entity) = 0.0f;
					}
				}
				else
				{
					PlayerModeRequestPending = 1u;
					PlayerModeRequestTime = now + 0x1F4u;
					PlayerModeRequestMode = 1u;
					Entity_control_forward(entity) = 1.0;
				}
			}
		}
		else
		{
			PlayerModeRequestPending = 1u;
			PlayerModeRequestTime = now + 0x1F4u;
			PlayerModeRequestMode = 0u;
		}
	}
	else if (ControllerItems_dpad_left(ControllerItemsDisabled_VA) != 0u || vcPad_pressed_left(vcPads(ecx)) == 0u)
	{
		if (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != 0u)
		{
			if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == 0u && vcPad_pressed_right(vcPads(ecx)) != 0u)
			{
				mode_2 = 2u;
				PlayerRequestModeChange(ecx, player_handle_2, mode_2);
				ecx = pad_port_3;
			}
		}
		else
		{
			vc_pad_offset_2 = ecx * 0x210u;
			if (MEM32(vc_pad_offset_2 + vcPad_pressed_up_VA(vcPads_VA)) == 0u)
			{
				if (MEM32(vc_pad_offset_2 + vcPad_pressed_down_VA(vcPads_VA)) == 0u)
				{
					if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == 0u && vcPad_pressed_right(vcPads(ecx)) != 0u)
					{
						mode_2 = 2u;
						PlayerRequestModeChange(ecx, player_handle_2, mode_2);
						ecx = pad_port_3;
					}
				}
				else
				{
					Entity_control_forward(entity) = 0.0f;
					mode_2 = 1u;
					PlayerRequestModeChange(ecx, player_handle_2, mode_2);
					ecx = pad_port_3;
				}
			}
			else
			{
				Entity_control_forward(entity) = 1.0;
				mode_2 = 1u;
				PlayerRequestModeChange(ecx, player_handle_2, mode_2);
				ecx = pad_port_3;
			}
		}
	}
	else
	{
		mode_2 = 0u;
		PlayerRequestModeChange(ecx, player_handle_2, mode_2);
		ecx = pad_port_3;
	}
	if (ControllerItems_x(ControllerItemsDisabled_VA) == 0u && (double)vcPad_x(vcPads(ecx)) > 0.0f)
		Entity_flags(entity) |= 0x14u;
	if (ControllerItems_b(ControllerItemsDisabled_VA) == 0u && (double)vcPad_b(vcPads(ecx)) > 0.0f)
		Entity_flags(entity) |= 0x18u;
	if (ControllerItems_y(ControllerItemsDisabled_VA) != 0u)
		stack = 0u;
	else
	{
		stack = 1u;
		if (vcPad_pressed_y(vcPads(ecx)) == 0u)
			stack = 0u;
	}
	if ((double)(int32_t)stack > 0.0f)
	{
		controls = Player_controls(player_2);
		if (controls == 6u || controls == 8u)
		{
			if ((uint32_t)PlayerModeRequestPending == 0u)
			{
				PlayerRequestModeChange(ecx, player_handle_2, 3u);
				ecx = pad_port_3;
			}
		}
		else if (Entity_carried(entity) == 0u)
		{
			Entity_flags(entity) |= 0x20u;
			ecx = pad_port_3;
		}
		else
		{
			can_put_down = VeritechGuardianCanPutDown(entity);
			if (can_put_down != 0u)
			{
				Entity_flags(entity) |= 0x20u;
				ecx = pad_port_3;
			}
			else
			{
				SoundSlotPlayObject(PlayerClickSound, &ignored, &ignored_2);
				ecx = pad_port_3;
			}
		}
	}
	if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == 0u)
	{
		ecx = ecx * 0x210u;
		if (FLOAT_AT(ecx + vcPad_white_VA(vcPads_VA)) > 0.0f || FLOAT_AT(ecx + vcPad_black_VA(vcPads_VA)) > 0.0f)
			stack = 1u;
		else
		{
			stack = 0u;
			if (FLOAT_AT(ecx + vcPad_right_thumb_VA(vcPads_VA)) > 0.0f)
				stack = 1u;
		}
		L_03EEA4 = !((double)(int32_t)stack > 0.0f);
		if (!L_03EEA4)
		{
			L_03EEB6 = now_2 - PlayerLockOnButtonTime <= 0xC8u;
			if (!L_03EEB6)
			{
				PlayerUpdateLockOnTarget(player_2, entity);
				PlayerLockOnButtonTime = now_2;
				L_03EEAA = true;
			}
		}
	}
	if (L_03EEA4 || !L_03EEB6)
	{
		if (L_03EEA4 || !L_03EEAA)
			PlayerLockOnButtonTime = 0u;
	}
	if (!L_03EEB6 && ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) != 0u)
		Player_lock_stick_held(player_2) = 0u;
	else
	{
		vc_pad_offset_3 = pad_port_3 * 0x210u;
		if (fabs(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA))) > 0.5 || fabs(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA))) > 0.5)
		{
			L_03EFDB = Player_lock_stick_held(player_2) != 0u;
			if (!L_03EFDB)
			{
				lock_on = EntityLockOnIsEnabled(entity);
				if (lock_on != 0u)
				{
					right_stick_disabled = ControllerItems_right_stick(ControllerItemsDisabled_VA);
					if (right_stick_disabled != 0u || !(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
					{
						stick_down = 0u;
						if (right_stick_disabled != 0u)
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else
						{
							stick_up = 1u;
							if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
					}
					else
					{
						stick_down = 1u;
						if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else
						{
							stick_up = 1u;
							if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
					}
					AimTargetSelectNearest(player_2, entity_record_2, stick_left, stick_right, stick_up, stick_down, 1u);
					entity = entity_record_2;
					Player_lock_stick_held(player_2) = 1u;
					Player_lock_stick_time(player_2) = now_2;
					Player_lock_stick_delay(player_2) = 0x1F4u;
				}
				L_03EFDB = Player_lock_stick_held(player_2) != 0u;
			}
			if (L_03EFDB)
			{
				if (Player_lock_stick_delay(player_2) < now_2 - Player_lock_stick_time(player_2))
				{
					right_stick_disabled = ControllerItems_right_stick(ControllerItemsDisabled_VA);
					if (right_stick_disabled != 0u || !(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
					{
						stick_down = 0u;
						if (right_stick_disabled != 0u)
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else
						{
							stick_up = 1u;
							if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
					}
					else
					{
						stick_down = 1u;
						if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							stick_up = 0u;
							if (right_stick_disabled != 0u)
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
						else
						{
							stick_up = 1u;
							if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								stick_right = 0u;
								if (right_stick_disabled != 0u)
									stick_left = 0u;
								else if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
							else
							{
								stick_right = 1u;
								if (!(FLOAT_AT(vc_pad_offset_3 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									stick_left = 0u;
								else
									stick_left = 1u;
							}
						}
					}
					AimTargetSelectNearest(player_2, entity_record_2, stick_left, stick_right, stick_up, stick_down, 1u);
					entity = entity_record_2;
					Player_lock_stick_time(player_2) = now_2;
					Player_lock_stick_delay(player_2) = 0x1F4u;
				}
			}
		}
		else
			Player_lock_stick_held(player_2) = 0u;
	}
	pad_port = pad_port_3;
	port = pad_port;
	StatsSetPadPresses(port);
	vc_pad_offset = pad_port * 0x210u;
	player = MEM32(vc_pad_offset + vcPad_pressed_start_VA(vcPads_VA));
	if (player != 0u)
	{
		player = GameIsPaused();
		if (player == 0u)
		{
			player = GameplayLevelIsOn();
			if (player == 0u && (uint32_t)MissionEndTimerOn == 0u)
			{
				eax = GameSetPaused(1u, pad_port, 0u);
				Entity_control_forward(entity) = 0.0f;
				Entity_control_sideways(entity) = 0.0f;
				Entity_control_jetpack(entity) = 0.0f;
				Entity_control_boost(entity) = 0.0f;
				return eax;
			}
		}
	}
	if ((ControllerItems_dpad_left(ControllerItemsDisabled_VA) != 0u && MEM32(vc_pad_offset + vcPad_pressed_left_VA(vcPads_VA)) != 0u) || (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != 0u && MEM32(vc_pad_offset + vcPad_pressed_up_VA(vcPads_VA)) != 0u) || (ControllerItems_dpad_right(ControllerItemsDisabled_VA) != 0u && MEM32(vc_pad_offset + vcPad_pressed_right_VA(vcPads_VA)) != 0u))
	{
		object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
		player = vcSoundPlayAtPoint(object_handle, entity + 8u);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	if (ControllerItems_x(ControllerItemsDisabled_VA) != 0u)
	{
		f0 = FLOAT_AT(vc_pad_offset + vcPad_x_VA(vcPads_VA));
		t2 = 0.0f;
		player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 > t2)
		{
			object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
			player = vcSoundPlayAtPoint(object_handle, entity + 8u);
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
	}
	if (ControllerItems_b(ControllerItemsDisabled_VA) != 0u)
	{
		f0 = FLOAT_AT(vc_pad_offset + vcPad_b_VA(vcPads_VA));
		t3 = 0.0f;
		player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 > t3)
		{
			object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
			player = vcSoundPlayAtPoint(object_handle, entity + 8u);
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
	}
	if (ControllerItems_y(ControllerItemsDisabled_VA) != 0u && MEM32(vc_pad_offset + vcPad_pressed_y_VA(vcPads_VA)) != 0u)
	{
		object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
		player = vcSoundPlayAtPoint(object_handle, entity + 8u);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
	{
		f0 = FLOAT_AT(vc_pad_offset + vcPad_a_VA(vcPads_VA));
		t4 = 0.0f;
		player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
		if (f0 > t4)
		{
			object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
			player = vcSoundPlayAtPoint(object_handle, entity + 8u);
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
	}
	if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == 0u)
	{
		if (ControllerItems_right_stick(ControllerItemsDisabled_VA) == 0u)
		{
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
		if (FLOAT_AT(vc_pad_offset + vcPad_right_x_VA(vcPads_VA)) < 0.0f || FLOAT_AT(vc_pad_offset + vcPad_right_x_VA(vcPads_VA)) > 0.0f || FLOAT_AT(vc_pad_offset + vcPad_right_y_VA(vcPads_VA)) < 0.0f)
		{
			object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
			player = vcSoundPlayAtPoint(object_handle, entity + 8u);
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
		f0 = FLOAT_AT(vc_pad_offset + vcPad_right_y_VA(vcPads_VA));
		t5 = 0.0f;
		player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
		object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
		player = vcSoundPlayAtPoint(object_handle, entity + 8u);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	if (fabs(FLOAT_AT(vc_pad_offset + vcPad_right_x_VA(vcPads_VA))) > 0.5)
	{
		object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
		player = vcSoundPlayAtPoint(object_handle, entity + 8u);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	f0 = fabs(FLOAT_AT(vc_pad_offset + vcPad_right_y_VA(vcPads_VA)));
	t6 = 0.5;
	player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
	if (f0 > t6)
	{
		object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
		player = vcSoundPlayAtPoint(object_handle, entity + 8u);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	if (ControllerItems_right_stick(ControllerItemsDisabled_VA) == 0u)
	{
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		return player;
	}
	if (!(FLOAT_AT(vc_pad_offset + vcPad_right_x_VA(vcPads_VA)) < 0.0f) && !(FLOAT_AT(vc_pad_offset + vcPad_right_x_VA(vcPads_VA)) > 0.0f) && !(FLOAT_AT(vc_pad_offset + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
	{
		f0 = FLOAT_AT(vc_pad_offset + vcPad_right_y_VA(vcPads_VA));
		t5 = 0.0f;
		player = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			return player;
		}
	}
	object_handle = vcObjectListGetNext(PlayerDisabledControlSounds_VA);
	player = vcSoundPlayAtPoint(object_handle, entity + 8u);
	Entity_control_forward(entity) = 0.0f;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	return player;
}

/* Gives a player without a unit a new one, of the craft, pack and paint chosen, at one of the level's
   multiplayer spawn points (picked at random by their weights) or else at the player's stand-in node,
   fading in with a new camera and HUD. The other player's unit gets its hit points back (not in a
   survivor versus) and is pushed away when it is too close. */
uint32_t PlayerRespawnUnit(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t player)
{
	uint32_t chosen_pack = 0, chosen_paint = 0, chosen_type = 0, demo_active = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity_spec = 0, esi_2 = 0, game_object_family = 0, hud_handle = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, instance_count = 0, last_handle = 0, level_on = 0, node_handle = 0, node_type = 0, object = 0, object_handle = 0, player_entry = 0, player_handle = 0, player_handle_3 = 0, player_index = 0, player_index_2 = 0, player_record = 0, player_stand_in_entity_node_handle = 0, player_view = 0, point_kind = 0, random_number = 0, rect_copy = 0, spawn_handle = 0, type_count = 0, type_count_2 = 0, unit = 0, unit_handle = 0, unit_model = 0, unit_model_2 = 0, unit_type = 0, unit_type_2 = 0, viewport_ptr = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, height = 0, length = 0, random_unit = 0, t1 = 0, t2 = 0, t3 = 0;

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
	player_index = MEM32(g_esp + 0xACu);
	player_index_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	if (player_index != 0u && esi_2 != 0u)
	{
		if (Players(1) == esi_2)
		{
			MEM32(g_esp + 0x24u) = 1u;
			player_index_2 = MEM32(g_esp + 0x24u);
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player_index_2;
		player_index = PlayerStandInEntityNodeFindNthPlayer(MEM32(g_esp));
		g_esp = g_esp + 4u;
		if (player_index != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = player_index_2;
			player_stand_in_entity_node_handle = PlayerStandInEntityNodeFindNthPlayer(MEM32(g_esp));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = player_stand_in_entity_node_handle;
			GameObjectFromHandle(MEM32(g_esp), &player_index, &ignored);
			ebp_2 = player_index;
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
			PlayerGetStartingUnit(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			chosen_type = PlayerChosenEntityTypes(player_index_2);
			g_esp = g_esp + 0xCu;
			if (chosen_type != 0xFFFFFFFFu)
				MEM32(g_esp + 0x10u) = chosen_type;
			level_on = GameplayLevelIsOn();
			if (level_on != 0u)
				MEM32(g_esp + 0x10u) = 0x1Cu;
			else
			{
				demo_active = DemoPlaybackIsActive();
				if (demo_active != 0u)
					MEM32(g_esp + 0x10u) = 0x1Cu;
			}
			x86_rep_stos32(g_esp + 0x50u, 0u, 0x17u);
			MEM32(g_esp + 0x84u) = 0u;
			chosen_pack = PlayerChosenPacks(player_index_2);
			MEM32(g_esp + 0x8Cu) = esi_2;
			MEM32(g_esp + 0x98u) = chosen_pack;
			if (chosen_pack == 2u)
				MEM32(g_esp + 0x18u) = 0u;
			game_object_family = GameObjectFamilies(11);
			type_count = GameObjectFamily_type_count(game_object_family);
			MEM32(g_esp + 0x1Cu) = 0u;
			if ((int32_t)type_count > 0)
			{
				MEM32(g_esp + 0x14u) = 0x10u;
				do
				{
					node_type = MEM32(MEM32(g_esp + 0x14u) + game_object_family);
					if (node_type != 0u)
					{
						instance_count = MEM32(node_type + 0x28u);
						i = 0u;
						MEM32(g_esp + 0x20u) = instance_count;
						if ((int32_t)instance_count > 0)
						{
							do
							{
								node_handle = MEM32((MEM32(node_type) + 0x1Cu) * i + MEM32(node_type + 0x24u));
								if ((int32_t)(node_handle & 0x7F800000u) > 0 && (node_handle & 0x3F800u) == 0x5000u)
								{
									g_esp = g_esp - 4u;
									MEM32(g_esp) = node_handle;
									point_kind = PointNodeGetKind(MEM32(g_esp));
									g_esp = g_esp + 4u;
									if (point_kind == 7u)
									{
										if (MEM32(g_esp + 0x28u) == 0u)
											MEM32(g_esp + 0x28u) = node_handle;
										if (node_handle != GameObjectLastHandle)
										{
											g_esp = g_esp - 4u;
											MEM32(g_esp) = node_handle;
											GameObjectFromHandle(MEM32(g_esp), &object, &ignored);
											ebp_2 = object;
											g_esp = g_esp + 4u;
										}
										else
											ebp_2 = GameObjectLastObject;
										if (ebp_2 != 0u)
										{
											random_number = vcRandomCosmetic();
											if (x86_urem64(0u, random_number, 0x64u) < MEM32(ebp_2 + 0x48u))
											{
												MEM32(g_esp + 0x28u) = node_handle;
												break;
											}
										}
									}
								}
								i++;
							} while ((int32_t)i < (int32_t)MEM32(g_esp + 0x20u));
						}
					}
					game_object_family = GameObjectFamilies(11);
					type_count_2 = GameObjectFamily_type_count(game_object_family);
					esi_2 = MEM32(g_esp + 0x14u) + 4u;
					ecx = MEM32(g_esp + 0x1Cu) + 1u;
					MEM32(g_esp + 0x1Cu) = ecx;
					MEM32(g_esp + 0x14u) = esi_2;
				} while ((int32_t)ecx < (int32_t)type_count_2);
			}
			spawn_handle = MEM32(g_esp + 0x28u);
			if (spawn_handle != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = spawn_handle;
				GameObjectFromHandle(MEM32(g_esp), &object, &ignored);
				esi_2 = object;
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
				MatrixGetHeadingPitchRoll(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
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
				MatrixGetHeadingPitchRoll(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
				MEM32(g_esp + 0x6Cu) = MEM32(ebp_2);
				MEM32(g_esp + 0x70u) = MEM32(ebx_2);
				MEM32(g_esp + 0x74u) = MEM32(edi_2);
				MEM32(g_esp + 0x60u) = MEM32(esi_2 + 0x7Cu);
				MEM32(g_esp + 0x64u) = MEM32(esi_2 + 0x80u);
				MEM32(g_esp + 0x68u) = MEM32(esi_2 + 0x84u);
			}
			player_index_2 = MEM32(g_esp + 0x34u);
			unit_type = MEM32(g_esp + 0x20u);
			g_esp = g_esp + 0x10u;
			MEM32(g_esp + 0x68u) = 0u;
			MEM32(g_esp + 0x6Cu) = 0u;
			MEM32(g_esp + 0x70u) = 0u;
			MEM32(g_esp + 0x90u) = 0u;
			MEM32(g_esp + 0x9Cu) = 1u;
			MEM32(g_esp + 0x94u) = (player_index_2 == 0u) * 2u - 1u;
			if (unit_type != 0x18u && unit_type <= 0x1Du)
			{
				switch (unit_type)
				{
				case 0:
					MEM32(g_esp + 0x10u) = 0x3Bu;
					break;
				case 26:
					MEM32(g_esp + 0x10u) = 0x3Cu;
					break;
				case 27:
					MEM32(g_esp + 0x10u) = 0x3Du;
					break;
				case 28:
					MEM32(g_esp + 0x10u) = 0x3Eu;
					break;
				case 29:
					MEM32(g_esp + 0x10u) = 0x3Fu;
					break;
				case 1:
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
				case 12:
				case 13:
				case 14:
				case 15:
				case 16:
				case 17:
				case 18:
				case 19:
				case 20:
				case 21:
				case 22:
				case 23:
				case 24:
				case 25:
					break;
				}
			}
			unit_type_2 = MEM32(g_esp + 0x10u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x5Cu;
			eax_2 = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = unit_type_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &object_handle, &ignored, &ignored_3);
			unit_handle = object_handle;
			player_index = GameObjectLastHandle;
			g_esp = g_esp + 0x10u;
			if (unit_handle != player_index)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_handle;
				GameObjectFromHandle(MEM32(g_esp), &player_index, &ignored);
				unit = player_index;
				g_esp = g_esp + 4u;
			}
			else
				unit = GameObjectLastObject;
			if (unit != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit + 8u;
				LevelTerrainGetHeight(MEM32(g_esp), &ignored_2, &player_index_2, &unit_handle, &height);
				MEMF(g_esp + 0x18u) = (float)height;
				g_esp = g_esp + 4u;
				if (height != -1.0)
				{
					entity_spec = Entity_spec(unit);
					if (entity_spec == 0u)
						f0 = 0.0f;
					else
						f0 = FLOAT_AT(EntitySpec_radius(entity_spec));
					if (x87_round((double)Vector3_y(Entity_position_VA(unit)) - f0) < FLOAT_AT(g_esp + 0x14u))
						Vector3_y(Entity_position_VA(unit)) = (float)x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
				}
				player_handle_3 = Players(player_index_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = PlayerPorts(player_index_2);
				player_entry = player_index_2 * 4u + Players_VA;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_handle;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = player_handle_3;
				PlayerSetUnitHandle(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				eax_2 = MEM32(g_esp + 0x24u);
				g_esp = g_esp + 0xCu;
				if ((int32_t)eax_2 > 0)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = unit_handle;
					EntityRequestMode(MEM32(g_esp), MEM32(g_esp + 4u));
					g_esp = g_esp + 8u;
				}
				chosen_paint = PlayerChosenPaints(player_index_2);
				if (chosen_paint != 0xFFFFFFFFu)
				{
					eax_2 = ((int32_t)unit_handle >> 11) & 0x7Fu;
					if (eax_2 <= 0x3Fu)
					{
						switch (eax_2)
						{
						case 0:
						case 26:
						case 27:
						case 28:
						case 29:
						case 59:
						case 60:
						case 61:
						case 62:
						case 63:
							g_esp = g_esp - 4u;
							MEM32(g_esp) = chosen_paint;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = unit_handle;
							SkinTextApplyToHandle(MEM32(g_esp), MEM32(g_esp + 4u));
							g_esp = g_esp + 8u;
							break;
						case 1:
						case 2:
						case 3:
						case 4:
						case 5:
						case 6:
						case 7:
						case 8:
						case 9:
						case 10:
						case 11:
						case 12:
						case 13:
						case 14:
						case 15:
						case 16:
						case 17:
						case 18:
						case 19:
						case 20:
						case 21:
						case 22:
						case 23:
						case 24:
						case 25:
						case 30:
						case 31:
						case 32:
						case 33:
						case 34:
						case 35:
						case 36:
						case 37:
						case 38:
						case 39:
						case 40:
						case 41:
						case 42:
						case 43:
						case 44:
						case 45:
						case 46:
						case 47:
						case 48:
						case 49:
						case 50:
						case 51:
						case 52:
						case 53:
						case 54:
						case 55:
						case 56:
						case 57:
						case 58:
							break;
						}
					}
				}
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 1u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_handle;
				EntitySetLockOnEnabled(MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				ecx = MEM32(player_entry);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_handle;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x3EEu;
				GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored_2, &ignored, &ignored_3);
				TargetListBuild();
				edx = MEM32(player_entry);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				PlayerCameraCreate(MEM32(g_esp), MEM32(g_esp + 4u));
				player_record = MEM32(g_esp + 0xD8u);
				player_view = player_record + 0x50u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = player_view;
				PlayerCameraSetMode(MEM32(g_esp), MEM32(g_esp + 4u));
				viewport_ptr = MEM32(player_view) + 0x2C0u;
				g_esp = g_esp + 0x20u;
				rect_copy = g_esp;
				MEM32(rect_copy) = MEM32(viewport_ptr);
				MEM32(rect_copy + 4u) = MEM32(viewport_ptr + 4u);
				edx = MEM32(viewport_ptr + 8u);
				eax_2 = MEM32(viewport_ptr + 0xCu);
				MEM32(rect_copy + 8u) = edx;
				MEM32(rect_copy + 0xCu) = eax_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(player_record + 0x39Cu);
				HUDScreenPlaceElements(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
				hud_handle = MEM32(player_record + 0x39Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = hud_handle;
				HUDScreenSetEnemyTargetVisible(MEM32(g_esp), MEM32(g_esp + 4u));
				unit_model = Entity_model(unit);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_model;
				x86_call(vcSceneObjectChangeFlags_entry, 0x0003F711u, 0);
				unit_model_2 = Entity_model(unit);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFA0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = unit_model_2;
				ObjectFadeIn(MEM32(g_esp), MEM32(g_esp + 4u));
				unit_type = MEM32(g_esp + 0x40u);
				g_esp = g_esp + 0x30u;
				if (unit_type != 0x18u)
				{
					if (unit_handle != GameObjectLastHandle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = unit_handle;
						GameObjectFromHandle(MEM32(g_esp), &eax_2, &ignored);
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
							ArmourPackWeaponSetPiecesUsed(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
							g_esp = g_esp + 0xCu;
						}
					}
				}
				player_index = MEM32(g_esp + 0x24u) != 1u;
				MEM32(player_record + 0x3B8u) = vcGameTime + 0xBB8u;
				player_handle = Players(player_index);
				if (player_handle != 0u)
				{
					last_handle = GameObjectLastHandle;
					if (player_handle != last_handle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = player_handle;
						GameObjectFromHandle(MEM32(g_esp), &player_index, &ignored);
						last_handle = GameObjectLastHandle;
						edx = GameObjectLastObject;
						g_esp = g_esp + 4u;
					}
					else
					{
						edx = GameObjectLastObject;
						player_index = edx;
					}
					if (MEM32(player_index + 0x44u) != last_handle)
					{
						if (player_handle != last_handle)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = player_handle;
							GameObjectFromHandle(MEM32(g_esp), &eax_2, &ignored);
							g_esp = g_esp + 4u;
						}
						else
							eax_2 = edx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(eax_2 + 0x44u);
						GameObjectFromHandle(MEM32(g_esp), &player_index, &ignored);
						esi_2 = player_index;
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
						VectorNormalize(MEM32(g_esp), &eax_2, &length);
						t2 = 25.0;
						player_index = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(length, t2, 0u);
						g_esp = g_esp + 4u;
						if (length < t2)
						{
							random_unit = vcRandomUnit();
							MEMF(g_esp + 0x10u) = (float)x87_round(random_unit * 0.45f);
							random_unit = vcRandomUnit();
							MEMF(g_esp + 0x2Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) - x87_round(random_unit * FLOAT_AT(g_esp + 0x10u)));
							MEMF(g_esp + 0x30u) = (float)x87_round(1.0 - FLOAT_AT(g_esp + 0x10u));
							f0_2 = vcRandomUnit();
							f0_2 = x87_round(FLOAT_AT(g_esp + 0x10u) - x87_round(f0_2 * FLOAT_AT(g_esp + 0x10u)));
							MEM32(g_esp + 0x18u) = g_esp + 0x2Cu;
							MEM32(g_esp + 0x1Cu) = g_esp + 0x38u;
							MEMF(g_esp + 0x34u) = (float)f0_2;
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
							player_index = VectorScale(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
	return player_index;
}

/* The controls of a player in no mode (a transformation, or no unit): zeroes the unit's boost, turn,
   pitch and roll, and when the player has been without a unit for 3 seconds of a mission not yet ending,
   makes it a new one (PlayerRespawnUnit). */
uint32_t PlayerIdleControls(uint32_t ebx, uint32_t ebp, uint32_t player_handle)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, player = 0, player_3 = 0, player_handle_2 = 0, result = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 == GameObjectLastHandle)
		player = GameObjectLastObject;
	else
	{
		GameObjectFromHandle(player_handle_2, &ignored, &ignored_2);
		if (player_handle_2 != GameObjectLastHandle)
		{
			GameObjectFromHandle(player_handle_2, &player_3, &ignored_2);
			player = player_3;
		}
		else
			player = GameObjectLastObject;
	}
	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		Entity_control_boost(entity) = 0.0f;
		Entity_turn(entity) = 0.0f;
		Entity_control_roll(entity) = 0.0f;
		Entity_control_pitch(entity) = 0.0f;
	}
	if ((uint32_t)MissionEndTimerOn != 0u || entity != 0u)
		return entity;
	entity = Player_no_unit_time(player);
	if (entity == 0u)
	{
		Player_no_unit_time(player) = vcGameTime;
		return entity;
	}
	if (vcGameTime - entity <= 0xBB8u)
		return entity;
	result = player_handle_2;
	result = PlayerRespawnUnit(result, ebx, ebp, player, player_handle_2, player);
	return result;
}

/* The battloid's pad: the left stick walks forward and back and turns, the triggers strafe and A boosts;
   A pressed while it stands still fires the jetpack until A is let go. Keeps it inside the level's box
   and turns it into a fighter within 60 units of the level's floor. */
uint32_t PlayerBattloidControls(uint32_t player_handle)
{
	uint32_t entity = 0, ignored = 0, pad = 0, pad_a_ptr = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_4 = 0, result = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0;
	uint32_t player_5 = 0, player_handle_5 = 0;
	float control_sideways = 0;
	double control_forward = 0, f0 = 0, f1 = 0, f2 = 0, hit_points = 0, turn = 0, t1 = 0, t2 = 0;

	player_handle_5 = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_handle_2, &player, &ignored);
	else
		player = GameObjectLastObject;
	player_5 = player;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	result = Player_entity_handle(player_2);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_2);
	if (entity != 0u)
	{
		hit_points = (double)Entity_hit_points(entity);
		t1 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return result;
		player = player_2;
		player_handle_4 = player_handle_5;
		PlayerControlsReadButtons(player, player_handle_4, entity);
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset_2 = pad * 0x210u;
			control_forward = x87_round(fabs(FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			control_forward = 0.0f;
		Entity_control_forward(entity) = (float)control_forward;
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			f1 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
			f2 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f1 = 0.0f;
			f2 = 0.0f;
		}
		control_sideways = (float)x87_round(f1 - f2);
		Entity_control_sideways(entity) = control_sideways;
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			turn = x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPads_VA)) * FLOAT_AT(vc_pad_offset + vcPads_VA));
		}
		else
			turn = 0.0f;
		Entity_turn(entity) = (float)turn;
		if (!((double)Entity_boost_energy(entity) > 0.0f))
		{
			Player_jetpack_latch(player_5) = 0u;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			result = PlayerKeepInsideBounds(player_5, entity);
			f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
			t2 = (double)Vector3_y(Entity_position_VA(entity));
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (!(f0 >= t2))
				return result;
			result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
			return result;
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u && (double)vcPad_a(vcPads(pad)) != 0.0f && control_forward == 0.0f && control_sideways == 0.0f)
			Player_jetpack_latch(player_5) = 1u;
		player_3 = player_5;
		if (Player_jetpack_latch(player_3) != 0u)
		{
			if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
				Player_jetpack_latch(player_3) = 0u;
			else
			{
				vc_pad_offset = pad * 0x210u;
				pad_a_ptr = vc_pad_offset + vcPad_a_VA(vcPads_VA);
				if (FLOAT_AT(vc_pad_offset + vcPad_a_VA(vcPads_VA)) == 0.0f)
				{
					Player_jetpack_latch(player_3) = 0u;
					if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
						Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
					else
						Entity_control_boost(entity) = (float)0.0f;
					result = PlayerKeepInsideBounds(player_5, entity);
					f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
					t2 = (double)Vector3_y(Entity_position_VA(entity));
					result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
					if (f0 >= t2)
						result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
					return result;
				}
				Entity_control_jetpack(entity) = MEMF(pad_a_ptr);
			}
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
		{
			Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
			result = PlayerKeepInsideBounds(player_5, entity);
			f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
			t2 = (double)Vector3_y(Entity_position_VA(entity));
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 >= t2)
				result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
			return result;
		}
		Entity_control_boost(entity) = (float)0.0f;
		result = PlayerKeepInsideBounds(player_5, entity);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t2 = (double)Vector3_y(Entity_position_VA(entity));
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 >= t2)
			result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
		return result;
	}
	return result;
}

/* The pad of a battloid wearing the sumo pack: as PlayerBattloidControls, but B locks several targets
   (PlayerControlsReadSecondTrigger) and the level's floor does not turn it into a fighter. */
uint32_t PlayerSumoBattloidControls(uint32_t player_handle)
{
	uint32_t entity = 0, ignored = 0, pad = 0, pad_a_ptr = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_4 = 0, result = 0, vc_pad_offset = 0;
	uint32_t player_handle_5 = 0;
	float control_sideways = 0;
	double control_forward = 0, f1 = 0, f2 = 0, hit_points = 0, turn = 0, t1 = 0;

	player_handle_5 = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	result = Player_entity_handle(player_3);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity != 0u)
	{
		hit_points = (double)Entity_hit_points(entity);
		t1 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return result;
		player = player_3;
		player_handle_4 = player_handle_5;
		PlayerControlsReadButtons(player, player_handle_4, entity);
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			control_forward = x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			control_forward = 0.0f;
		Entity_control_forward(entity) = (float)control_forward;
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			f1 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
			f2 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f1 = 0.0f;
			f2 = 0.0f;
		}
		control_sideways = (float)x87_round(f1 - f2);
		Entity_control_sideways(entity) = control_sideways;
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			turn = x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPads_VA)) * FLOAT_AT(vc_pad_offset + vcPads_VA));
		}
		else
			turn = 0.0f;
		Entity_turn(entity) = (float)turn;
		if (!((double)Entity_boost_energy(entity) > 0.0f))
		{
			Player_jetpack_latch(player_2) = 0u;
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
			result = PlayerKeepInsideBounds(player_2, entity);
			return result;
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u && (double)vcPad_a(vcPads(pad)) != 0.0f && control_forward == 0.0f && control_sideways == 0.0f)
			Player_jetpack_latch(player_2) = 1u;
		if (Player_jetpack_latch(player_2) != 0u)
		{
			if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
				Player_jetpack_latch(player_2) = 0u;
			else
			{
				vc_pad_offset = pad * 0x210u;
				pad_a_ptr = vc_pad_offset + vcPad_a_VA(vcPads_VA);
				if (FLOAT_AT(vc_pad_offset + vcPad_a_VA(vcPads_VA)) == 0.0f)
				{
					Player_jetpack_latch(player_2) = 0u;
					if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
						Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
					else
						Entity_control_boost(entity) = (float)0.0f;
					PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
					result = PlayerKeepInsideBounds(player_2, entity);
					return result;
				}
				Entity_control_jetpack(entity) = MEMF(pad_a_ptr);
			}
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
		{
			Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
			PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
			result = PlayerKeepInsideBounds(player_2, entity);
			return result;
		}
		Entity_control_boost(entity) = (float)0.0f;
		PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
		result = PlayerKeepInsideBounds(player_2, entity);
		return result;
	}
	return result;
}

/* The guardian's pad: the d-pad's up and down raise or lower a forward speed it keeps (by half, again
   each second held), the left stick turns and climbs or dives (ControlsInvertFlight), the triggers
   strafe, A boosts and B locks several targets. Keeps it inside the level and turns it into a fighter
   within 60 units of the level's floor. */
uint32_t PlayerGuardianControls(uint32_t player_handle)
{
	uint32_t control_forward = 0, entity = 0, entity_3 = 0, entity_handle = 0, ignored = 0, now = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_4 = 0, port = 0, result = 0, speed_down_time = 0, speed_up_time = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0, vc_pad_offset_3 = 0;
	uint32_t result_2 = 0, player_5 = 0, player_handle_5 = 0;
	double control_boost = 0, control_forward_2 = 0, control_jetpack = 0, control_sideways = 0, f0 = 0, hit_points = 0, turn = 0, t1 = 0, t2 = 0;

	player_handle_5 = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_5 = player;
		player_2 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player_5 = player_2;
	}
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	hit_points = (double)Entity_hit_points(entity_3);
	result = Entity_control_forward_BITS(entity_3);
	t1 = 0.0f;
	pad = Player_pad(player_2);
	now = vcGameTime;
	result_2 = result;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
	if (hit_points <= t1)
		return result;
	player = player_2;
	PlayerControlsReadButtons(player, player_handle_5, entity_3);
	control_forward_2 = x87_float(result_2);
	Entity_control_forward(entity_3) = (float)control_forward_2;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset_3 = pad * 0x210u;
		turn = x87_round(fabs(FLOAT_AT(vc_pad_offset_3 + vcPads_VA)) * FLOAT_AT(vc_pad_offset_3 + vcPads_VA));
	}
	else
		turn = 0.0f;
	Entity_turn(entity_3) = (float)turn;
	if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		control_jetpack = -x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		control_jetpack = 0.0f;
	Entity_control_jetpack(entity_3) = (float)control_jetpack;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		control_sideways = x87_round(FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA)) - FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA)));
	}
	else
		control_sideways = 0.0f;
	Entity_control_sideways(entity_3) = (float)control_sideways;
	if ((uint32_t)ControlsInvertFlight != 0u)
		Entity_control_jetpack(entity_3) = (float)-control_jetpack;
	vc_pad_offset_2 = pad * 0x210u;
	if (FLOAT_AT(vc_pad_offset_2 + vcPad_up_VA(vcPads_VA)) == 0.0f)
		PlayerGuardianSpeedUpHeld = 0u;
	if (FLOAT_AT(vc_pad_offset_2 + vcPad_down_VA(vcPads_VA)) == 0.0f)
		PlayerGuardianSpeedDownHeld = 0u;
	if (MEM32(vc_pad_offset_2 + vcPad_pressed_up_VA(vcPads_VA)) == 0u)
		speed_up_time = PlayerGuardianSpeedUpTime;
	else
	{
		speed_up_time = now;
		PlayerGuardianSpeedUpTime = speed_up_time;
		PlayerGuardianSpeedUpHeld = 1u;
	}
	if (MEM32(vc_pad_offset_2 + vcPad_pressed_down_VA(vcPads_VA)) == 0u)
		speed_down_time = PlayerGuardianSpeedDownTime;
	else
	{
		speed_down_time = now;
		PlayerGuardianSpeedDownTime = speed_down_time;
		PlayerGuardianSpeedDownHeld = 1u;
	}
	if ((uint32_t)PlayerGuardianSpeedUpHeld != 0u && (speed_up_time == now || now - speed_up_time > 0x3E8u))
	{
		control_forward_2 = x87_round(control_forward_2 + 0.5);
		PlayerGuardianSpeedUpTime = now;
		if (control_forward_2 > 1.0)
			control_forward_2 = 1.0;
	}
	if ((uint32_t)PlayerGuardianSpeedDownHeld != 0u && (speed_down_time == now || now - speed_down_time > 0x3E8u))
	{
		control_forward_2 = x87_round(control_forward_2 - 0.5);
		PlayerGuardianSpeedDownTime = now;
		if (control_forward_2 < 0.0f)
			control_forward_2 = 0.0f;
	}
	player_handle_4 = player_handle_5;
	Entity_control_forward(entity_3) = (float)control_forward_2;
	port = pad;
	player_3 = player_5;
	PlayerControlsReadSecondTrigger(entity_3, player_handle_4, player_3, port);
	if (!((double)Entity_boost_energy(entity_3) > 0.0f))
	{
		control_forward = Entity_control_forward_BITS(entity_3);
		Entity_control_boost(entity_3) = 0.0f;
		if (control_forward == 0x3DCCCCCDu)
			Entity_control_forward(entity_3) = 0.0f;
	}
	else
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
			control_boost = FLOAT_AT(vc_pad_offset_2 + vcPad_a_VA(vcPads_VA));
		else
			control_boost = 0.0f;
		Entity_control_boost(entity_3) = (float)control_boost;
		if (control_boost == 0.0f)
		{
			if (Entity_control_forward_BITS(entity_3) == 0x3DCCCCCDu)
				Entity_control_forward(entity_3) = 0.0f;
		}
		else if ((double)Entity_control_forward(entity_3) == 0.0f)
			Entity_control_forward(entity_3) = 0.1f;
	}
	PlayerKeepInsideHeight(entity_3);
	result = PlayerKeepInsideBounds(player_3, entity_3);
	f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
	t2 = (double)Vector3_y(Entity_position_VA(entity_3));
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 >= t2)
		result = PlayerRequestModeInControls(player_handle_4, 2u, 3u);
	return result;
}

/* The fighter's pad: it always flies forward; the left stick turns and pitches (ControlsInvertFlight),
   the triggers strafe and roll (a full roll while A is held), A boosts and B locks several targets. The
   stick pulled down with both triggers makes it flip (entity flag 0x800, pitch_speed negated), during
   which the level's limits are not enforced. */
uint32_t PlayerFighterControls(uint32_t player_handle)
{
	uint32_t entity_2 = 0, ignored = 0, pad = 0, player = 0, player_2 = 0, player_handle_2 = 0, result = 0, triggers_disabled = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0;
	double control_pitch = 0, f0 = 0, f1 = 0, hit_points = 0, pitch_speed = 0, turn = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	result = Player_entity_handle(player_2);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		entity_2 = result;
	}
	else
		entity_2 = GameObjectLastObject;
	pad = Player_pad(player_2);
	if (entity_2 != 0u)
	{
		hit_points = (double)Entity_hit_points(entity_2);
		t1 = 0.0f;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return result;
		player = player_2;
		PlayerControlsReadButtons(player, player_handle_2, entity_2);
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			f0 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
			f1 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f0 = 0.0f;
			f1 = 0.0f;
		}
		Entity_control_sideways(entity_2) = (float)x87_round(f0 - f1);
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset = pad * 0x210u;
			turn = x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPads_VA)) * FLOAT_AT(vc_pad_offset + vcPads_VA));
		}
		else
			turn = 0.0f;
		Entity_turn(entity_2) = (float)turn;
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
		{
			vc_pad_offset_2 = pad * 0x210u;
			control_pitch = -x87_round(fabs(-FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			control_pitch = 0.0f;
		Entity_control_pitch(entity_2) = (float)control_pitch;
		Entity_control_forward(entity_2) = 1.0;
		if ((uint32_t)ControlsInvertFlight != 0u)
			Entity_control_pitch(entity_2) = (float)-control_pitch;
		PlayerControlsReadSecondTrigger(entity_2, player_handle_2, player_2, pad);
		if (!((double)Entity_boost_energy(entity_2) > 0.0f))
			Entity_control_boost(entity_2) = 0.0f;
		else if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
			Entity_control_boost(entity_2) = (float)(double)vcPad_a(vcPads(pad));
		else
			Entity_control_boost(entity_2) = (float)0.0f;
		if (Player_flip_latch(player_2) == 0u)
		{
			PlayerKeepInsideHeight(entity_2);
			PlayerKeepInsideBounds(player_2, entity_2);
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
		{
			if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
			{
				vc_pad_offset = pad * 0x210u;
				f0 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
				f1 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
			}
			else
			{
				f0 = 0.0f;
				f1 = 0.0f;
			}
		}
		else
		{
			vc_pad_offset_2 = pad * 0x210u;
			if (!(FLOAT_AT(vc_pad_offset_2 + vcPad_a_VA(vcPads_VA)) > 0.0001f))
			{
				if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
				{
					vc_pad_offset = pad * 0x210u;
					f0 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
					f1 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
				}
				else
				{
					f0 = 0.0f;
					f1 = 0.0f;
				}
			}
			else
			{
				triggers_disabled = ControllerItems_triggers(ControllerItemsDisabled_VA);
				if (triggers_disabled != 0u || !(FLOAT_AT(vc_pad_offset_2 + vcPad_right_trigger_VA(vcPads_VA)) > 0.0001f))
				{
					f0 = 0.0f;
					if (triggers_disabled != 0u)
						f1 = 0.0f;
					else if (!(FLOAT_AT(vc_pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA)) > 0.0001f))
						f1 = 0.0f;
					else
						f1 = 1.0;
				}
				else
				{
					f0 = 1.0;
					if (!(FLOAT_AT(vc_pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA)) > 0.0001f))
						f1 = 0.0f;
					else
						f1 = 1.0;
				}
			}
		}
		Entity_control_roll(entity_2) = (float)x87_round(f0 - f1);
		if (Player_flip_latch(player_2) == 0u)
		{
			if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
			{
				vc_pad_offset_2 = pad * 0x210u;
				if (-x87_round(fabs(-FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) > 0.5 && ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u && FLOAT_AT(vc_pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA)) > 0.5 && FLOAT_AT(vc_pad_offset_2 + vcPad_right_trigger_VA(vcPads_VA)) > 0.5 && (0x800u & Entity_flags(entity_2)) == 0u)
				{
					Player_flip_latch(player_2) = 1u;
					pitch_speed = x87_round((double)Entity_pitch_speed(entity_2) * -1.0);
					Entity_flags(entity_2) |= 0x800u;
					Entity_pitch_speed(entity_2) = (float)pitch_speed;
				}
			}
			result = Player_flip_latch(player_2);
			if (result == 0u)
				return result;
		}
		result = ControllerItems_left_y(ControllerItemsDisabled_VA);
		if (result == 0u)
		{
			vc_pad_offset_2 = pad * 0x210u;
			f0 = -x87_round(fabs(-FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
			t2 = 0.5;
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 > t2)
			{
				result = ControllerItems_triggers(ControllerItemsDisabled_VA);
				if (result == 0u)
				{
					f0 = FLOAT_AT(vc_pad_offset_2 + vcPad_left_trigger_VA(vcPads_VA));
					t3 = 0.5;
					result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
					if (f0 > t3)
					{
						f0 = FLOAT_AT(vc_pad_offset_2 + vcPad_right_trigger_VA(vcPads_VA));
						t4 = 0.5;
						result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
						if (f0 > t4)
							return result;
					}
				}
			}
		}
		Player_flip_latch(player_2) = 0u;
	}
	return result;
}

/* The battloid's pad in a level without terrain: the left stick turns, and moves it up and down
   (ControlsInvertFlight), or forward and back while A is held, when A also pushes the jetpack; the
   triggers strafe. Keeps it inside the level's box. */
uint32_t PlayerBattloidNoTerrainControls(uint32_t player_handle)
{
	uint32_t ecx = 0, entity = 0, ignored = 0, left_y_disabled = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_4 = 0, result = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0;
	uint32_t player_handle_5 = 0;
	float control_sideways = 0;
	double control_jetpack = 0, f0 = 0, f1 = 0, turn = 0, t1 = 0;

	player_handle_5 = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	result = Player_entity_handle(player_3);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity == 0u)
		return result;
	player = player_3;
	player_handle_4 = player_handle_5;
	PlayerControlsReadButtons(player, player_handle_4, entity);
	left_y_disabled = ControllerItems_left_y(ControllerItemsDisabled_VA);
	if (Player_jetpack_latch(player_2) == 0u)
	{
		if (left_y_disabled == 0u)
		{
			vc_pad_offset_2 = pad * 0x210u;
			control_jetpack = x87_round(fabs(FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			control_jetpack = 0.0f;
		control_jetpack = -control_jetpack;
		Entity_control_boost(entity) = 1.0;
		Entity_control_jetpack(entity) = (float)control_jetpack;
		if ((uint32_t)ControlsInvertFlight != 0u)
			Entity_control_jetpack(entity) = (float)-control_jetpack;
	}
	else if (left_y_disabled == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		Entity_control_forward(entity) = (float)x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		Entity_control_forward(entity) = (float)0.0f;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		f0 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
		f1 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
	}
	else
	{
		f0 = 0.0f;
		f1 = 0.0f;
	}
	control_sideways = (float)x87_round(f0 - f1);
	Entity_control_sideways(entity) = control_sideways;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset_2 = pad * 0x210u;
		turn = x87_round(fabs(FLOAT_AT(vc_pad_offset_2 + vcPads_VA)) * FLOAT_AT(vc_pad_offset_2 + vcPads_VA));
	}
	else
		turn = 0.0f;
	Entity_turn(entity) = (float)turn;
	if (!((double)Entity_boost_energy(entity) > 0.0f))
	{
		Player_jetpack_latch(player_2) = 0u;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		result = PlayerKeepInsideBounds(player_2, entity);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t1 = (double)Vector3_y(Entity_position_VA(entity));
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 >= t1)
			result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
		return result;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u && (double)vcPad_a(vcPads(pad)) != 0.0f && (double)Entity_control_forward(entity) == 0.0f && control_sideways == 0.0f)
		Player_jetpack_latch(player_2) = 1u;
	if (Player_jetpack_latch(player_2) != 0u)
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
			Player_jetpack_latch(player_2) = 0u;
		else
		{
			ecx = pad * 0x210u;
			f0 = FLOAT_AT(ecx + vcPad_a_VA(vcPads_VA));
			ecx += 0x2BE17Cu;
			if (f0 == 0.0f)
			{
				Player_jetpack_latch(player_2) = 0u;
				if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
					Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
				else
					Entity_control_boost(entity) = (float)0.0f;
				result = PlayerKeepInsideBounds(player_2, entity);
				f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
				t1 = (double)Vector3_y(Entity_position_VA(entity));
				result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
				if (f0 >= t1)
					result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
				return result;
			}
			Entity_control_jetpack(entity) = MEMF(ecx);
		}
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
	{
		Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
		result = PlayerKeepInsideBounds(player_2, entity);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t1 = (double)Vector3_y(Entity_position_VA(entity));
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 >= t1)
			result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
		return result;
	}
	Entity_control_boost(entity) = (float)0.0f;
	result = PlayerKeepInsideBounds(player_2, entity);
	f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
	t1 = (double)Vector3_y(Entity_position_VA(entity));
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 >= t1)
		result = PlayerRequestModeInControls(player_handle_4, 2u, 1u);
	return result;
}

/* The pad of a battloid wearing the sumo pack in a level without terrain: as
   PlayerBattloidNoTerrainControls, with B locking several targets (PlayerControlsReadSecondTrigger). */
uint32_t PlayerSumoBattloidNoTerrainControls(uint32_t player_handle)
{
	uint32_t ecx = 0, entity = 0, ignored = 0, left_y_disabled = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_4 = 0, result = 0, vc_pad_offset = 0, vc_pad_offset_2 = 0;
	uint32_t player_handle_5 = 0;
	float control_sideways = 0;
	double control_jetpack = 0, f0 = 0, f1 = 0, turn = 0;

	player_handle_5 = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	result = Player_entity_handle(player_3);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity == 0u)
		return result;
	player = player_3;
	player_handle_4 = player_handle_5;
	PlayerControlsReadButtons(player, player_handle_4, entity);
	left_y_disabled = ControllerItems_left_y(ControllerItemsDisabled_VA);
	if (Player_jetpack_latch(player_2) == 0u)
	{
		if (left_y_disabled == 0u)
		{
			vc_pad_offset_2 = pad * 0x210u;
			control_jetpack = x87_round(fabs(FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset_2 + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			control_jetpack = 0.0f;
		control_jetpack = -control_jetpack;
		Entity_control_boost(entity) = 1.0;
		Entity_control_jetpack(entity) = (float)control_jetpack;
		if ((uint32_t)ControlsInvertFlight != 0u)
			Entity_control_jetpack(entity) = (float)-control_jetpack;
	}
	else if (left_y_disabled == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		Entity_control_forward(entity) = (float)x87_round(fabs(FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		Entity_control_forward(entity) = (float)0.0f;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset = pad * 0x210u;
		f0 = FLOAT_AT(vc_pad_offset + vcPad_right_trigger_VA(vcPads_VA));
		f1 = FLOAT_AT(vc_pad_offset + vcPad_left_trigger_VA(vcPads_VA));
	}
	else
	{
		f0 = 0.0f;
		f1 = 0.0f;
	}
	control_sideways = (float)x87_round(f0 - f1);
	Entity_control_sideways(entity) = control_sideways;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
	{
		vc_pad_offset_2 = pad * 0x210u;
		turn = x87_round(fabs(FLOAT_AT(vc_pad_offset_2 + vcPads_VA)) * FLOAT_AT(vc_pad_offset_2 + vcPads_VA));
	}
	else
		turn = 0.0f;
	Entity_turn(entity) = (float)turn;
	if (!((double)Entity_boost_energy(entity) > 0.0f))
	{
		Player_jetpack_latch(player_2) = 0u;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
		result = PlayerKeepInsideBounds(player_2, entity);
		return result;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u && (double)vcPad_a(vcPads(pad)) != 0.0f && (double)Entity_control_forward(entity) == 0.0f && control_sideways == 0.0f)
		Player_jetpack_latch(player_2) = 1u;
	if (Player_jetpack_latch(player_2) != 0u)
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
			Player_jetpack_latch(player_2) = 0u;
		else
		{
			ecx = pad * 0x210u;
			f0 = FLOAT_AT(ecx + vcPad_a_VA(vcPads_VA));
			ecx += 0x2BE17Cu;
			if (f0 == 0.0f)
			{
				Player_jetpack_latch(player_2) = 0u;
				if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
					Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
				else
					Entity_control_boost(entity) = (float)0.0f;
				PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
				result = PlayerKeepInsideBounds(player_2, entity);
				return result;
			}
			Entity_control_jetpack(entity) = MEMF(ecx);
		}
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
	{
		Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
		PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
		result = PlayerKeepInsideBounds(player_2, entity);
		return result;
	}
	Entity_control_boost(entity) = (float)0.0f;
	PlayerControlsReadSecondTrigger(entity, player_handle_4, player_2, pad);
	result = PlayerKeepInsideBounds(player_2, entity);
	return result;
}

typedef volatile struct
{
	uint32_t data[3];
} Player_Update_Locals;

/* A Player's update, every frame (its GameObjectEntry's update, set by PlayerStateMachineInit): while
   its entity's flag 0x2000 is on, a sound of the set at 0x1EB398 every 165 ms; with two players, once
   its +0x3B8's time has passed, its entity's model's scene flag 0x10 off; with one player and
   DEATHGRIP's cheat (Cheats' 0x4000), once its entity's first target locked on (the entity's +0x1A8) has
   stayed the same for 250 ms, X on its pad (unless ControllerItemsDisabled has it off) sends that target
   a damage of 100000. With its entity gone, its +0x3A0 becomes PlayerIdleControls. */
uint32_t Player_Update(uint32_t entry, uint32_t player, uint32_t time)
{
	Player_Update_Locals *local = NULL;
	uint32_t answered = 0, cheat_target = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, last_handle = 0, no_ammo_sound_time = 0, object = 0, object_handle = 0, player_2 = 0, player_handle = 0, player_object = 0, resolved_object = 0, result = 0, vc_pad_offset = 0;
	uint32_t time_2 = 0, player_3 = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (Player_Update_Locals *)XBOX_PTR(frame);
	player_3 = player;
	time_2 = time;
	last_handle = GameObjectLastHandle;
	player_handle = GameObjectEntry_handle(entry);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_object, &ignored);
		last_handle = GameObjectLastHandle;
		resolved_object = GameObjectLastObject;
	}
	else
	{
		resolved_object = GameObjectLastObject;
		player_object = resolved_object;
	}
	if (MEM32(player_object + 0x44u) != last_handle)
	{
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_object, &ignored);
		else
			player_object = resolved_object;
		GameObjectFromHandle(MEM32(player_object + 0x44u), &object, &ignored);
		resolved_object = object;
	}
	result = PlayerUpdateAiming(player_handle);
	if (resolved_object == 0u)
	{
		Player_read_pad(player_3) = PlayerIdleControls_VA;
		g_esp = g_esp + 0x28u;
		return result;
	}
	result = MEM32(resolved_object + 4u);
	player_2 = player_3;
	no_ammo_sound_time = time_2;
	if (((result >> 8) & 0x20u) != 0u && Player_no_ammo_sound_time(player_2) + 0xA5u < no_ammo_sound_time)
	{
		object_handle = vcObjectListGetNext(PlayerNoAmmoSounds_VA);
		result = vcSoundPlayAtPoint(object_handle, resolved_object + 8u);
		Player_no_ammo_sound_time(player_2) = no_ammo_sound_time;
	}
	if (PlayerCount > 1)
	{
		result = Player_respawn_flag_until(player_2);
		if (result != 0u && result < no_ammo_sound_time)
		{
			x86_call(vcSceneObjectChangeFlags_entry, 0x00040A71u, 3, MEM32(resolved_object + 0x194u), 0u, 0x10u);
			result = g_eax;
			Player_respawn_flag_until(player_2) = 0u;
		}
	}
	if (PlayerCount >= 2)
	{
		g_esp = g_esp + 0x28u;
		return result;
	}
	result = CheatIsOn(0x4000u);
	if (result == 0u)
	{
		g_esp = g_esp + 0x28u;
		return result;
	}
	cheat_target = MEM32(resolved_object + 0x1A8u);
	if (cheat_target == 0u || cheat_target != Player_cheat_target(player_2))
	{
		Player_cheat_target(player_2) = cheat_target;
		Player_cheat_target_time(player_2) = no_ammo_sound_time + 0xFAu;
		g_esp = g_esp + 0x28u;
		return result;
	}
	if (no_ammo_sound_time <= Player_cheat_target_time(player_2))
	{
		g_esp = g_esp + 0x28u;
		return result;
	}
	result = ControllerItems_x(ControllerItemsDisabled_VA);
	if (result != 0u)
	{
		g_esp = g_esp + 0x28u;
		return result;
	}
	vc_pad_offset = Player_pad(player_2) * 0x210u;
	f0 = FLOAT_AT(vc_pad_offset + vcPad_x_VA(vcPads_VA));
	t1 = 0.0f;
	result = (vc_pad_offset & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 == t1)
	{
		g_esp = g_esp + 0x28u;
		return result;
	}
	x86_rep_stos32(frame, 0u, 0xAu);
	entity_handle = Player_entity_handle(player_2);
	local->data[0] = 1u;
	local->data[1] = entity_handle;
	local->data[2] = 0x47C35000u;
	GameObjectSendMessage(0xF001u, 0u, cheat_target, frame, 0x28u, 0u, &answered, &ignored, &ignored_2);
	g_esp = g_esp + 0x28u;
	return answered;
}

/* Sets up a new Player from its creation record, with no unit or controls yet, and takes the level's
   bounds into PlayerLevelBounds. */
void PlayerStateMachineInit(uint32_t player_object, uint32_t start, uint32_t entry, uint32_t time)
{
	uint32_t game_object_entry = 0;

	game_object_entry = entry;
	Player_read_pad(player_object) = 0u;
	Player_entity_handle(player_object) = 0u;
	Player_controls(player_object) = 0u;
	Player_pad(player_object) = MEM32(start);
	x86_rep_movs32(player_object, start + 4u, 0x11u);
	Player_lock_stick_held(player_object) = 0u;
	Player_no_unit_time(player_object) = 0u;
	Player_respawn_flag_until(player_object) = 0u;
	Player_sniper_zoom(player_object) = 0.3f;
	Player_jetpack_latch(player_object) = 0u;
	Player_flip_latch(player_object) = 0u;
	Player_next_aim_time(player_object) = 0u;
	Player_start_mode(player_object) = 0u;
	Player_start_unit(player_object) = 0x1Cu;
	Player_no_ammo_sound_time(player_object) = time;
	Player_bounds_bits(player_object) = 0u;
	Player_cheat_target(player_object) = 0u;
	Player_cheat_target_time(player_object) = 0u;
	LevelGetBounds(LevelInPlay, PlayerLevelBounds_VA);
	vcObjectCacheResolveFields(LevelInPlay, PlayerBoundsMargin_VA, 0u);
	GameObjectEntry_update(game_object_entry) = Player_Update_VA;
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Gives a player a set of controls: stores controls and the read_pad function for it and puts the view
   in the camera mode that goes with it; with no controls and while turning into or out of sniper it also
   clears the unit's controls. */
void PlayerSetControls(uint32_t player_handle, uint32_t object, uint32_t data, uint32_t handle)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, last_handle = 0, new_controls = 0, player = 0, player_2 = 0, player_3 = 0;
	uint32_t mode_2 = 0, player_view = 0;

	player = object;
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &ignored, &ignored_2);
	new_controls = MEM32(data);
	if (new_controls > 0xAu)
	{
		Player_controls(player) = MEM32(data);
		return;
	}
	switch (new_controls)
	{
	case 0:
		Player_read_pad(player) = PlayerIdleControls_VA;
		last_handle = GameObjectLastHandle;
		if (handle != last_handle)
		{
			GameObjectFromHandle(handle, &player_2, &ignored_2);
			last_handle = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) == last_handle)
		{
			entity = player_3;
			if (entity == 0u)
			{
				Player_controls(player) = MEM32(data);
				return;
			}
			Entity_control_jetpack(entity) = 0.0f;
			Entity_control_forward(entity) = 0.0f;
			Entity_control_sideways(entity) = 0.0f;
			Entity_control_boost(entity) = 0.0f;
			Entity_turn(entity) = 0.0f;
			Entity_control_roll(entity) = 0.0f;
			Entity_control_pitch(entity) = 0.0f;
			Player_controls(player) = MEM32(data);
			return;
		}
		if (handle != last_handle)
			GameObjectFromHandle(handle, &player_2, &ignored_2);
		else
			player_2 = player_3;
		GameObjectFromHandle(Player_entity_handle(player_2), &entity, &ignored_2);
		if (entity == 0u)
		{
			Player_controls(player) = MEM32(data);
			return;
		}
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		Entity_turn(entity) = 0.0f;
		Entity_control_roll(entity) = 0.0f;
		Entity_control_pitch(entity) = 0.0f;
		Player_controls(player) = MEM32(data);
		return;
	case 1:
		Player_read_pad(player) = PlayerBattloidControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 6:
		Player_read_pad(player) = PlayerSumoBattloidControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 7:
		Player_read_pad(player) = PlayerBattloidNoTerrainControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 8:
		Player_read_pad(player) = PlayerSumoBattloidNoTerrainControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 3:
		Player_read_pad(player) = PlayerGuardianControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 4:
		Player_read_pad(player) = PlayerFighterControls_VA;
		PlayerCameraSetMode(player + 0x50u, 0u);
		Player_controls(player) = MEM32(data);
		return;
	case 5:
		Player_read_pad(player) = PlayerSniperControls_VA;
		PlayerCameraSetMode(player + 0x50u, 3u);
		PlayerSniperEnter(player);
		Player_controls(player) = MEM32(data);
		return;
	case 9:
		Player_read_pad(player) = PlayerIdleControls_VA;
		last_handle = GameObjectLastHandle;
		if (handle != last_handle)
		{
			GameObjectFromHandle(handle, &player_2, &ignored_2);
			last_handle = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) != last_handle)
		{
			if (handle != last_handle)
				GameObjectFromHandle(handle, &player_2, &ignored_2);
			else
				player_2 = player_3;
			GameObjectFromHandle(Player_entity_handle(player_2), &entity, &ignored_2);
		}
		else
			entity = player_3;
		if (entity == 0u)
		{
			Player_controls(player) = MEM32(data);
			return;
		}
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		Entity_turn(entity) = 0.0f;
		Entity_control_roll(entity) = 0.0f;
		Entity_control_pitch(entity) = 0.0f;
		mode_2 = 4u;
		player_view = player + 0x50u;
		PlayerCameraSetMode(player_view, mode_2);
		PlayerViewStartSniperTurn(player);
		Player_controls(player) = MEM32(data);
		return;
	case 10:
		Player_read_pad(player) = PlayerIdleControls_VA;
		last_handle = GameObjectLastHandle;
		if (handle != last_handle)
		{
			GameObjectFromHandle(handle, &player_2, &ignored_2);
			last_handle = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) != last_handle)
		{
			if (handle != last_handle)
				GameObjectFromHandle(handle, &player_2, &ignored_2);
			else
				player_2 = player_3;
			GameObjectFromHandle(Player_entity_handle(player_2), &entity, &ignored_2);
		}
		else
			entity = player_3;
		if (entity == 0u)
		{
			Player_controls(player) = MEM32(data);
			return;
		}
		mode_2 = 5u;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		Entity_turn(entity) = 0.0f;
		Entity_control_roll(entity) = 0.0f;
		Entity_control_pitch(entity) = 0.0f;
		player_view = player + 0x50u;
		PlayerCameraSetMode(player_view, mode_2);
		PlayerViewStartSniperTurn(player);
		Player_controls(player) = MEM32(data);
		return;
	case 2:
		Player_controls(player) = MEM32(data);
		return;
	}
}

/* The Player type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t Player_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, entity = 0, entity_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sender = 0;

	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			GameObjectDestroy(Player_entity_handle(object), &ignored, &ignored_2);
			TargetListRequestRebuild();
			return 1u;
		}
		if (id == 0xFFFEu)
		{
			PlayerViewDestroy(object + 0x50u);
			return 1u;
		}
		if (id == 0x3E8u)
		{
			PlayerSetControls(sender, object, data, handle);
			return 1u;
		}
		if (id == 0xF003u)
		{
			entity_handle = Player_entity_handle(object);
			if (entity_handle == 0u)
				return 1u;
			data_2 = data;
			GameObjectSendMessage(0xF003u, handle, entity_handle, data_2, 0x30u, 0u, &ignored, &ignored_2, &ignored_3);
			return 1u;
		}
		if (id != 0xF006u)
			return 0u;
		entity_handle = Player_entity_handle(object);
		if (entity_handle != GameObjectLastHandle)
			GameObjectFromHandle(entity_handle, &entity, &ignored_2);
		else
			entity = GameObjectLastObject;
		if (entity != 0u)
			MEM32(data) = Entity_model(entity);
		return 1u;
	}
	PlayerStateMachineInit(object, data, game_object_entry, time);
	return 1u;
}

/* Registers the Player type (Player 0): fills its GameObjectType and stores it in its family. */
void Player_Register(uint32_t family)
{
	GameObjectType_size(PlayerType_VA) = 0x40Cu;
	GameObjectType_startup(PlayerType_VA) = Player_Startup_VA;
	GameObjectType_shutdown(PlayerType_VA) = Player_Shutdown_VA;
	GameObjectType_state_machine(PlayerType_VA) = Player_StateMachine_VA;
	GameObjectType_load(PlayerType_VA) = Player_Load_VA;
	GameObjectType_collect(PlayerType_VA) = vcDefault_ReturnZero_VA;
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
	GameObjectType_startup(PlayerType_VA) = Player_Startup_VA;
	GameObjectType_shutdown(PlayerType_VA) = Player_Shutdown_VA;
	GameObjectType_state_machine(PlayerType_VA) = Player_StateMachine_VA;
	GameObjectType_load(PlayerType_VA) = Player_Load_VA;
	GameObjectType_collect(PlayerType_VA) = vcDefault_ReturnZero_VA;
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	PlayerRenderView(ARG32(0), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerCameraUpdateByHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerCameraUpdateByHandle(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	PlayerViewDestroy(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewRender_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	PlayerViewRender(ARG32(0), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerViewSetFieldOfView_entry(void)
{
	g_eax = PlayerViewSetFieldOfView(ARG32(0), ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerCameraSetMode(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerCameraUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerCameraUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerCameraCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerCameraCreate(ARG32(0), ARG32(1));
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
	SniperModelsRemove(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SniperModelsSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperModelsSetVisible(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerHitsAdd_entry(void)
{
	PlayerHitsAdd(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PlayerTimerSetText_entry(void)
{
	g_eax = PlayerTimerSetText(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRequestModeChange(g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerSniperEnter_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerSniperEnter(g_esi);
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerControlsReadSecondTrigger(g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = Player_Update(ARG32(0), ARG32(1), ARG32(2));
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
	PlayerSetControls(g_eax, g_ecx, g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
