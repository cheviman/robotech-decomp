/**
 *    Name:        game/triggers.c
 *    Description: the game's triggers, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Reads an object of the PlayerProximityTrigger type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t PlayerProximityTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t box_min = 0, file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, object_handle = 0, player_proximity_trigger = 0, trigger_handle = 0, version_2 = 0;
	uint32_t trigger_handle_3 = 0;
	double f0 = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	trigger_handle = object_handle;
	trigger_handle_3 = trigger_handle;
	if (trigger_handle == 0u)
		return object_handle;
	if (trigger_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(trigger_handle, &object, &ignored, &ignored_2);
		player_proximity_trigger = object;
	}
	else
		player_proximity_trigger = GameObjectLastObject;
	FileReadTriples(file_2, player_proximity_trigger + 0x40u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(file_2, player_proximity_trigger + 0x4Cu);
	if ((int32_t)version_2 >= 1)
	{
		vcFileReadU32(file_2, player_proximity_trigger + 0x50u);
		if ((int32_t)version_2 < 2)
			return trigger_handle;
		vcFileReadU32(file_2, player_proximity_trigger + 0x54u);
		if ((int32_t)version_2 >= 3)
		{
			vcFileReadU32(file_2, player_proximity_trigger + 0x58u);
			box_min = player_proximity_trigger + 0x5Cu;
			FileReadBox(file_2, box_min);
			f0 = x87_round((double)Vector3_x(PlayerProximityTrigger_box_max_VA(player_proximity_trigger)) + (double)Vector3_x(box_min));
			trigger_handle = trigger_handle_3;
			Vector3_x(PlayerProximityTrigger_box_center_VA(player_proximity_trigger)) = (float)x87_round(f0 * 0.5);
			Vector3_y(PlayerProximityTrigger_box_center_VA(player_proximity_trigger)) = (float)x87_round(x87_round((double)Vector3_y(PlayerProximityTrigger_box_max_VA(player_proximity_trigger)) + (double)Vector3_y(PlayerProximityTrigger_box_min_VA(player_proximity_trigger))) * 0.5);
			Vector3_z(PlayerProximityTrigger_box_center_VA(player_proximity_trigger)) = (float)x87_round(x87_round((double)Vector3_z(PlayerProximityTrigger_box_max_VA(player_proximity_trigger)) + (double)Vector3_z(PlayerProximityTrigger_box_min_VA(player_proximity_trigger))) * 0.5);
		}
		if ((int32_t)version_2 >= 4)
		{
			vcFileReadU32(file_2, player_proximity_trigger + 0x74u);
			vcFileReadU32(file_2, player_proximity_trigger + 0x78u);
		}
	}
	return trigger_handle;
}

/* Initializes a PlayerProximityTrigger by calling TriggerInitialize, copying globals 0x18F8F0?0x18F900
   into the object, and setting its position, radius (125.0), angle (-1.0), flags and bounding-box
   fields. */
void PlayerProximityTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, edi = 0, handle_2 = 0, player_proximity_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	edi = 0u;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		player_proximity_trigger = trigger;
		MEM32(Trigger_name_VA(player_proximity_trigger)) = MEM32(PlayerProximityTriggerNameText_VA);
		MEM32(Trigger_name_VA(player_proximity_trigger) + 0x4u) = MEM32(PlayerProximityTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(player_proximity_trigger) + 0x8u) = MEM32(PlayerProximityTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(player_proximity_trigger) + 0xCu) = MEM32(PlayerProximityTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(player_proximity_trigger) + 0x10u) = MEM8(PlayerProximityTriggerNameText_VA + 0x10u);
		Vector3_x(PlayerProximityTrigger_point_VA(trigger)) = 0.0f;
		Vector3_y(PlayerProximityTrigger_point_VA(trigger)) = 0.0f;
		Vector3_z(PlayerProximityTrigger_point_VA(trigger)) = 0.0f;
		PlayerProximityTrigger_radius(trigger) = 125.0;
		PlayerProximityTrigger_cone_angle(trigger) = -1.0;
		PlayerProximityTrigger_flat(trigger) = 1u;
		PlayerProximityTrigger_use_box(trigger) = edi;
		Vector3_x(PlayerProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_y(PlayerProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_z(PlayerProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_x(PlayerProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		Vector3_y(PlayerProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		Vector3_z(PlayerProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		PlayerProximityTrigger_box_heading(trigger) = 0.0f;
		PlayerProximityTrigger_box_pitch(trigger) = 0.0f;
		Vector3_x(PlayerProximityTrigger_box_center_VA(trigger)) = 0.0f;
		Vector3_y(PlayerProximityTrigger_box_center_VA(trigger)) = 0.0f;
		Vector3_z(PlayerProximityTrigger_box_center_VA(trigger)) = 0.0f;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[24];
	uint32_t at_24;
	uint32_t facing_y;
	uint32_t facing_z;
	uint8_t gap_30[4];
	uint32_t at_34;
	uint8_t gap_38[4];
	uint32_t at_3C[9];
} PlayerProximityTriggerUpdate_Locals;

/* Checks whether the player is inside the trigger's radius, angle and bounds using Players(0),
   GameObjectFromHandle, VectorSubtract and VectorNormalize, then calls TriggerFlagSet or
   TriggerFlagClear to change state. */
void PlayerProximityTriggerUpdate(uint32_t trigger, uint32_t data)
{
	PlayerProximityTriggerUpdate_Locals *local = NULL;
	uint32_t alive = 0, box_center = 0, box_offset = 0, entity = 0, entity_box_position = 0, entity_position = 0, facing_y = 0, facing_z = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, local_position = 0, offset_left = 0, offset_right = 0, pitch = 0, player = 0, player_handle = 0, player_handle_3 = 0, point = 0, resolved_object = 0, rotated_offset = 0, sphere_offset = 0, vector3 = 0, within_cone = 0;
	uint32_t data_2 = 0;
	double box_heading = 0, dot = 0, f0 = 0, ignored64 = 0, radius = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (PlayerProximityTriggerUpdate_Locals *)XBOX_PTR(frame);
	data_2 = data;
	TriggerStateReply_state(data) = Trigger_state(trigger);
	player_handle = Players(0);
	if (player_handle == 0u)
	{
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	ObjectHandleIsAlive(player_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	player_handle_3 = Players(0);
	last_handle = GameObjectLastHandle;
	if (player_handle_3 != last_handle)
	{
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		player_handle_3 = Players(0);
		last_handle = GameObjectLastHandle;
		resolved_object = GameObjectLastObject;
	}
	else
	{
		resolved_object = GameObjectLastObject;
		player = resolved_object;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		else
			player = resolved_object;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		resolved_object = entity;
	}
	if (resolved_object == 0u)
	{
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if (PlayerProximityTrigger_use_box(trigger) == 0u)
	{
		within_cone = 1u;
		if ((1u & ((uint16_t)x87_status((double)PlayerProximityTrigger_cone_angle(trigger), 0.0f, 0u) >> 8)) == 0u)
		{
			VectorSubtract(frame + 0x30u, trigger + 0x40u, resolved_object + 8u);
			facing_y = MEM32(resolved_object + 0x44u);
			facing_z = MEM32(resolved_object + 0x50u);
			local->at_24 = MEM32(resolved_object + 0x38u);
			local->facing_y = facing_y;
			local->facing_z = facing_z;
			VectorNormalize(frame + 0x30u, &ignored_3, &ignored64);
			if (PlayerProximityTrigger_flat(trigger) != 0u)
			{
				local->at_34 = 0u;
				local->facing_y = 0u;
			}
			dot = Vector3DotProduct(frame + 0x30u, frame + 0x24u);
			if (!(x87_round(57.29578f * x87_CIacos(0x2C08Cu, dot)) < (double)PlayerProximityTrigger_cone_angle(trigger)))
				within_cone = 0u;
			else
				within_cone = 1u;
		}
		point = trigger + 0x40u;
		entity_position = resolved_object + 8u;
		sphere_offset = frame + 0x18u;
		y = x87_round((double)Vector3_y(point) - (double)Vector3_y(entity_position));
		t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(entity_position));
		Vector3_x(sphere_offset) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(entity_position));
		Vector3_y(sphere_offset) = (float)y;
		Vector3_z(sphere_offset) = (float)t1;
		offset_left = frame + 0x18u;
		offset_right = frame + 0x18u;
		radius = (double)PlayerProximityTrigger_radius(trigger);
		if (!((float)x87_round(x87_round((double)Vector3_z(offset_left) * (double)Vector3_z(offset_right)) + x87_round(x87_round((double)Vector3_y(offset_left) * (double)Vector3_y(offset_right)) + x87_round((double)Vector3_x(offset_left) * (double)Vector3_x(offset_right)))) < x87_round(radius * radius)) || within_cone == 0u)
		{
			if ((((uint8_t)Trigger_state(trigger)) & 2u) == 0u)
			{
				TriggerStateReply_state(data_2) = Trigger_state(trigger);
				g_esp = g_esp + 0x60u;
				return;
			}
			TriggerFlagClear(trigger);
			TriggerStateReply_state(data_2) = Trigger_state(trigger);
			g_esp = g_esp + 0x60u;
			return;
		}
		if ((((uint8_t)Trigger_state(trigger)) & 2u) != 0u)
		{
			TriggerStateReply_state(data_2) = Trigger_state(trigger);
			g_esp = g_esp + 0x60u;
			return;
		}
		TriggerFlagSet(trigger);
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if ((double)PlayerProximityTrigger_box_pitch(trigger) > 1.0 || (double)PlayerProximityTrigger_box_pitch(trigger) < -1.0 || (double)PlayerProximityTrigger_box_heading(trigger) > 1.0 || (double)PlayerProximityTrigger_box_heading(trigger) < -1.0)
	{
		f0 = x87_round((double)PlayerProximityTrigger_box_pitch(trigger) * -1.0);
		local->at_3C[0] = 0x3F800000u;
		pitch = float_to_bits((float)f0);
		local->at_3C[1] = 0u;
		box_heading = (double)PlayerProximityTrigger_box_heading(trigger);
		local->at_3C[2] = 0u;
		local->at_3C[3] = 0u;
		local->at_3C[4] = 0x3F800000u;
		local->at_3C[5] = 0u;
		local->at_3C[6] = 0u;
		local->at_3C[7] = 0u;
		local->at_3C[8] = 0x3F800000u;
		MatrixSetHeadingPitch(frame + 0x3Cu, float_to_bits((float)x87_round(box_heading * -1.0)), pitch, &ignored_3, &ignored);
		box_center = trigger + 0x7Cu;
		entity_box_position = resolved_object + 8u;
		vector3 = box_center;
		box_offset = frame + 0xCu;
		y = x87_round((double)Vector3_y(entity_box_position) - (double)Vector3_y(vector3));
		t2 = x87_round((double)Vector3_z(entity_box_position) - (double)Vector3_z(vector3));
		Vector3_x(box_offset) = (float)x87_round((double)Vector3_x(entity_box_position) - (double)Vector3_x(vector3));
		Vector3_y(box_offset) = (float)y;
		Vector3_z(box_offset) = (float)t2;
		Matrix3x3MultiplyVector(frame, frame + 0x3Cu, frame + 0xCu);
		rotated_offset = frame;
		vector3 = box_center;
		local_position = frame;
		y = x87_round((double)Vector3_y(rotated_offset) + (double)Vector3_y(vector3));
		t3 = x87_round((double)Vector3_z(rotated_offset) + (double)Vector3_z(vector3));
		Vector3_x(local_position) = (float)x87_round((double)Vector3_x(rotated_offset) + (double)Vector3_x(vector3));
		Vector3_y(local_position) = (float)y;
		Vector3_z(local_position) = (float)t3;
	}
	else
	{
		local->at_0[0] = MEM32(resolved_object + 8u);
		local->at_0[1] = MEM32(resolved_object + 0xCu);
		local->at_0[2] = MEM32(resolved_object + 0x10u);
	}
	if (!(x87_float(local->at_0[0]) >= (double)Vector3_x(PlayerProximityTrigger_box_min_VA(trigger))) || !(x87_float(local->at_0[1]) >= (double)Vector3_y(PlayerProximityTrigger_box_min_VA(trigger))) || !(x87_float(local->at_0[2]) >= (double)Vector3_z(PlayerProximityTrigger_box_min_VA(trigger))) || !(x87_float(local->at_0[0]) <= (double)Vector3_x(PlayerProximityTrigger_box_max_VA(trigger))) || !(x87_float(local->at_0[1]) <= (double)Vector3_y(PlayerProximityTrigger_box_max_VA(trigger))) || !(x87_float(local->at_0[2]) <= (double)Vector3_z(PlayerProximityTrigger_box_max_VA(trigger))))
	{
		if ((((uint8_t)Trigger_state(trigger)) & 2u) != 0u)
			TriggerFlagClear(trigger);
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if ((((uint8_t)Trigger_state(trigger)) & 2u) != 0u)
	{
		TriggerStateReply_state(data_2) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	TriggerFlagSet(trigger);
	TriggerStateReply_state(data_2) = Trigger_state(trigger);
	g_esp = g_esp + 0x60u;
}

/* The PlayerProximityTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerProximityTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, player_proximity_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			PlayerProximityTriggerUpdate(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	player_proximity_trigger = object;
	PlayerProximityTriggerInit(data, player_proximity_trigger, game_object_entry, handle);
	return 1u;
}

/* Registers the PlayerProximityTrigger type (Trigger 1), named "Player Proximity": fills its
   GameObjectType and stores it in its family. */
void PlayerProximityTrigger_Register(uint32_t family)
{
	GameObjectType_size(PlayerProximityTriggerType_VA) = 0x88u;
	GameObjectType_startup(PlayerProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PlayerProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PlayerProximityTriggerType_VA) = PlayerProximityTrigger_StateMachine_VA;
	GameObjectType_load(PlayerProximityTriggerType_VA) = PlayerProximityTrigger_Load_VA;
	GameObjectType_collect(PlayerProximityTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(PlayerProximityTriggerType_VA) = 4u;
	GameObjectType_flags(PlayerProximityTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[1] = PlayerProximityTriggerType_VA;
}

/* Reads an object of the EntityProximityTrigger type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t EntityProximityTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t entity_proximity_trigger = 0, file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, object_handle = 0, object_handle_2 = 0, player_stand_in_entity_node_handle = 0, version_2 = 0, watched = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		entity_proximity_trigger = object;
	}
	else
		entity_proximity_trigger = GameObjectLastObject;
	FileReadTriples(file_2, entity_proximity_trigger + 0x44u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(file_2, entity_proximity_trigger + 0x50u);
	if ((int32_t)version_2 >= 1)
	{
		vcFileReadU32(file_2, entity_proximity_trigger + 0x74u);
		FileReadBox(file_2, entity_proximity_trigger + 0x54u);
	}
	if ((int32_t)version_2 >= 2)
	{
		vcFileReadU32(file_2, entity_proximity_trigger + 0x6Cu);
		vcFileReadU32(file_2, entity_proximity_trigger + 0x70u);
		Vector3_x(EntityProximityTrigger_box_center_VA(entity_proximity_trigger)) = (float)x87_round(x87_round((double)Vector3_x(EntityProximityTrigger_box_max_VA(entity_proximity_trigger)) + (double)Vector3_x(EntityProximityTrigger_box_min_VA(entity_proximity_trigger))) * 0.5);
		Vector3_y(EntityProximityTrigger_box_center_VA(entity_proximity_trigger)) = (float)x87_round(x87_round((double)Vector3_y(EntityProximityTrigger_box_max_VA(entity_proximity_trigger)) + (double)Vector3_y(EntityProximityTrigger_box_min_VA(entity_proximity_trigger))) * 0.5);
		Vector3_z(EntityProximityTrigger_box_center_VA(entity_proximity_trigger)) = (float)x87_round(x87_round((double)Vector3_z(EntityProximityTrigger_box_max_VA(entity_proximity_trigger)) + (double)Vector3_z(EntityProximityTrigger_box_min_VA(entity_proximity_trigger))) * 0.5);
	}
	GameObjectLoad(file_2, &watched, &ignored_2);
	EntityProximityTrigger_watched(entity_proximity_trigger) = watched;
	if ((int32_t)version_2 < 3 && watched != 0u && (watched & 0x7C0000u) != 0x2C0000u)
	{
		player_stand_in_entity_node_handle = PlayerStandInEntityNodeFindByEntity(watched);
		EntityProximityTrigger_watched(entity_proximity_trigger) = player_stand_in_entity_node_handle;
	}
	return object_handle_2;
}

/* Collects a trigger (Trigger_Collect) and the object whose handle is at +0x40 (GameObjectCollect), for
   the three triggers that watch one: EntityProximityTrigger, SpawnStateTrigger and
   SpawnLevelQuotaTrigger. */
uint32_t TriggerCollectWithWatchedNode(uint32_t trigger_handle, uint32_t changed)
{
	uint32_t all_changed = 0, changed_2 = 0, ignored = 0, ignored_2 = 0, trigger = 0, trigger_changed = 0, trigger_changed_kept = 0, watching_trigger = 0, watching_trigger_handle = 0;

	watching_trigger_handle = trigger_handle;
	if (watching_trigger_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(watching_trigger_handle, &watching_trigger, &ignored, &ignored_2);
		trigger = watching_trigger;
	}
	else
		trigger = GameObjectLastObject;
	changed_2 = changed;
	trigger_changed = Trigger_Collect(watching_trigger_handle, changed_2);
	trigger_changed_kept = trigger_changed;
	all_changed = GameObjectCollect(WatchingTrigger_watched(trigger), changed_2);
	all_changed |= trigger_changed_kept;
	return all_changed;
}

/* Initializes the proximity trigger by calling TriggerInitialize, copying defaults from 0x18F904, and
   setting its transform, bounding-box, and state fields. */
void EntityProximityTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, edi = 0, entity_proximity_trigger = 0, handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	edi = 0u;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		entity_proximity_trigger = trigger;
		MEM32(Trigger_name_VA(entity_proximity_trigger)) = MEM32(EntityProximityTriggerNameText_VA);
		MEM32(Trigger_name_VA(entity_proximity_trigger) + 0x4u) = MEM32(EntityProximityTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(entity_proximity_trigger) + 0x8u) = MEM32(EntityProximityTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(entity_proximity_trigger) + 0xCu) = MEM32(EntityProximityTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(entity_proximity_trigger) + 0x10u) = MEM8(EntityProximityTriggerNameText_VA + 0x10u);
		Vector3_x(EntityProximityTrigger_point_VA(trigger)) = 0.0f;
		Vector3_y(EntityProximityTrigger_point_VA(trigger)) = 0.0f;
		Vector3_z(EntityProximityTrigger_point_VA(trigger)) = 0.0f;
		EntityProximityTrigger_radius(trigger) = 125.0;
		EntityProximityTrigger_watched(trigger) = edi;
		EntityProximityTrigger_use_box(trigger) = edi;
		Vector3_x(EntityProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_y(EntityProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_z(EntityProximityTrigger_box_min_VA(trigger)) = 3.4028235e+38f;
		Vector3_x(EntityProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		Vector3_y(EntityProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		Vector3_z(EntityProximityTrigger_box_max_VA(trigger)) = -3.4028235e+38f;
		EntityProximityTrigger_box_heading(trigger) = 0.0f;
		EntityProximityTrigger_box_pitch(trigger) = 0.0f;
		Vector3_x(EntityProximityTrigger_box_center_VA(trigger)) = 0.0f;
		Vector3_y(EntityProximityTrigger_box_center_VA(trigger)) = 0.0f;
		Vector3_z(EntityProximityTrigger_box_center_VA(trigger)) = 0.0f;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

typedef volatile struct
{
	float at_0[3];
	uint8_t gap_C[12];
	uint32_t at_18[9];
} EntityProximityTriggerUpdate_Locals;

/* Answers message 8000 for an EntityProximityTrigger: true while the watched node's object (or, with
   none, any live entity of side -1) is inside its sphere or its turned box, by TriggerFlagSet and
   TriggerFlagClear; it hands the trigger's state word back to who asked. */
void EntityProximityTriggerUpdate(uint32_t proximity_trigger, uint32_t data)
{
	EntityProximityTriggerUpdate_Locals *local = NULL;
	uint8_t state_bits = 0;
	uint32_t box_center = 0, box_max = 0, box_min = 0, box_offset = 0, box_offset_left = 0, box_offset_right = 0, edi = 0, entity = 0, entity_type = 0, entries_made = 0, entry_handle = 0, frame = 0, game_object_family = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_type_index = 0, object = 0, offset_left = 0, offset_right = 0, pitch = 0, point = 0, position_out = 0, shorter = 0, sphere_offset = 0, trigger_center = 0, watched = 0, watched_box_offset = 0, watched_box_position = 0, watched_position = 0, watched_sphere_offset = 0;
	uint32_t entries_made_2 = 0, stack = 0, stack_5C = 0, stack_60 = 0, stack_64 = 0, proximity_trigger_2 = 0, data_2 = 0;
	uint32_t t5 = 0;
	double box_heading = 0, f0 = 0, f1 = 0, f2 = 0, radius = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (EntityProximityTriggerUpdate_Locals *)XBOX_PTR(frame);
	data_2 = data;
	TriggerStateReply_state(data) = Trigger_state(proximity_trigger);
	watched = EntityProximityTrigger_watched(proximity_trigger);
	edi = 0u;
	if (watched == 0u)
	{
		stack_5C = edi;
		if (EntityProximityTrigger_use_box(proximity_trigger) == edi || (!((double)EntityProximityTrigger_box_pitch(proximity_trigger) > 1.0) && !((double)EntityProximityTrigger_box_pitch(proximity_trigger) < -1.0) && !((double)EntityProximityTrigger_box_heading(proximity_trigger) > 1.0) && !((double)EntityProximityTrigger_box_heading(proximity_trigger) < -1.0)))
			stack_64 = 0u;
		else
		{
			f0 = x87_round((double)EntityProximityTrigger_box_pitch(proximity_trigger) * -1.0);
			local->at_18[0] = 0x3F800000u;
			local->at_18[1] = 0u;
			pitch = float_to_bits((float)f0);
			local->at_18[2] = 0u;
			box_heading = (double)EntityProximityTrigger_box_heading(proximity_trigger);
			local->at_18[3] = 0u;
			local->at_18[4] = 0x3F800000u;
			local->at_18[5] = 0u;
			local->at_18[6] = 0u;
			local->at_18[7] = 0u;
			local->at_18[8] = 0x3F800000u;
			MatrixSetHeadingPitch(frame + 0x18u, float_to_bits((float)x87_round(box_heading * -1.0)), pitch, &ignored, &ignored_2);
			box_max = proximity_trigger + 0x60u;
			box_min = proximity_trigger + 0x54u;
			f0 = x87_round((double)Vector3_x(box_max) - (double)Vector3_x(box_min));
			f1 = x87_round((double)Vector3_y(box_max) - (double)Vector3_y(box_min));
			f2 = x87_round((double)Vector3_z(box_max) - (double)Vector3_z(box_min));
			stack_64 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		}
		game_object_family = GameObjectFamilies(2);
		stack = edi;
		if (GameObjectFamily_type_count(game_object_family) <= (int32_t)edi)
		{
			if ((((uint8_t)Trigger_state(proximity_trigger)) & 2u) == 0u)
			{
				TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			proximity_trigger_2 = proximity_trigger;
			TriggerFlagClear(proximity_trigger_2);
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		stack_60 = 0x10u;
		do
		{
			entity_type = MEM32(stack_60 + game_object_family);
			if (entity_type != 0u)
			{
				entries_made = GameObjectType_entries_made(entity_type);
				i = 0u;
				entries_made_2 = entries_made;
				if ((int32_t)entries_made > 0)
				{
					for (;;)
					{
						entry_handle = MEM32((GameObjectType_size(entity_type) + 0x1Cu) * i + GameObjectType_entries(entity_type));
						if ((int32_t)(entry_handle & 0x7F800000u) > 0)
						{
							if (entry_handle != GameObjectLastHandle)
							{
								GameObjectFromHandle(entry_handle, &object, &ignored_2, &ignored_3);
								entity = object;
							}
							else
								entity = GameObjectLastObject;
							if (entity != 0u && (uint32_t)Entity_side(entity) == 0xFFFFFFFFu && (double)Entity_hit_points(entity) > 0.0f)
							{
								if (EntityProximityTrigger_use_box(proximity_trigger) == 0u)
								{
									point = proximity_trigger + 0x44u;
									sphere_offset = frame;
									entity += 8u;
									y = x87_round((double)Vector3_y(point) - FLOAT_AT(entity + 4u));
									t1 = x87_round((double)Vector3_z(point) - FLOAT_AT(entity + 8u));
									Vector3_x(sphere_offset) = (float)x87_round((double)Vector3_x(point) - FLOAT_AT(entity));
									Vector3_y(sphere_offset) = (float)y;
									Vector3_z(sphere_offset) = (float)t1;
									offset_left = frame;
									offset_right = frame;
									radius = (double)EntityProximityTrigger_radius(proximity_trigger);
									if ((float)x87_round(x87_round((double)Vector3_z(offset_left) * (double)Vector3_z(offset_right)) + x87_round(x87_round((double)Vector3_y(offset_left) * (double)Vector3_y(offset_right)) + x87_round((double)Vector3_x(offset_left) * (double)Vector3_x(offset_right)))) < x87_round(radius * radius))
									{
										stack_5C = 1u;
										break;
									}
									i++;
									if ((int32_t)entries_made_2 <= (int32_t)i)
										break;
									continue;
								}
								if (!(x87_float(stack_64) > 0.0f))
								{
									local->at_0[0] = Entity_position(entity)[0];
									local->at_0[1] = Entity_position(entity)[1];
									local->at_0[2] = Entity_position(entity)[2];
									if (!((double)local->at_0[0] >= (double)Vector3_x(EntityProximityTrigger_box_min_VA(proximity_trigger))) || !((double)local->at_0[1] >= (double)Vector3_y(EntityProximityTrigger_box_min_VA(proximity_trigger))) || !((double)local->at_0[2] >= (double)Vector3_z(EntityProximityTrigger_box_min_VA(proximity_trigger))) || !((double)local->at_0[0] <= (double)Vector3_x(EntityProximityTrigger_box_max_VA(proximity_trigger))) || !((double)local->at_0[1] <= (double)Vector3_y(EntityProximityTrigger_box_max_VA(proximity_trigger))) || !((double)local->at_0[2] <= (double)Vector3_z(EntityProximityTrigger_box_max_VA(proximity_trigger))))
									{
										i++;
										if ((int32_t)entries_made_2 <= (int32_t)i)
											break;
										continue;
									}
									stack_5C = 1u;
									break;
								}
								box_center = proximity_trigger + 0x78u;
								box_offset = frame + 0xCu;
								entity += 8u;
								y = x87_round((double)Vector3_y(box_center) - FLOAT_AT(entity + 4u));
								t2 = x87_round((double)Vector3_z(box_center) - FLOAT_AT(entity + 8u));
								Vector3_x(box_offset) = (float)x87_round((double)Vector3_x(box_center) - FLOAT_AT(entity));
								Vector3_y(box_offset) = (float)y;
								Vector3_z(box_offset) = (float)t2;
								box_offset_left = frame + 0xCu;
								box_offset_right = frame + 0xCu;
								if (x87_round(x87_float(stack_64) * x87_float(stack_64)) > (float)x87_round(x87_round((double)Vector3_z(box_offset_left) * (double)Vector3_z(box_offset_right)) + x87_round(x87_round((double)Vector3_y(box_offset_left) * (double)Vector3_y(box_offset_right)) + x87_round((double)Vector3_x(box_offset_left) * (double)Vector3_x(box_offset_right)))))
								{
									Matrix3x3MultiplyVector(frame, frame + 0x18u, frame + 0xCu);
									if ((double)local->at_0[0] >= (double)Vector3_x(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[1] >= (double)Vector3_y(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[2] >= (double)Vector3_z(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[0] <= (double)Vector3_x(EntityProximityTrigger_box_max_VA(proximity_trigger)) && (double)local->at_0[1] <= (double)Vector3_y(EntityProximityTrigger_box_max_VA(proximity_trigger)) && (double)local->at_0[2] <= (double)Vector3_z(EntityProximityTrigger_box_max_VA(proximity_trigger)))
									{
										stack_5C = 1u;
										break;
									}
								}
							}
						}
						i++;
						if ((int32_t)entries_made_2 <= (int32_t)i)
							break;
					}
				}
			}
			game_object_family = GameObjectFamilies(2);
			next_type_index = stack + 1u;
			stack = next_type_index;
			stack_60 = stack_60 + 4u;
		} while ((int32_t)next_type_index < GameObjectFamily_type_count(game_object_family));
		if (stack_5C == 0u)
		{
			if ((((uint8_t)Trigger_state(proximity_trigger)) & 2u) == 0u)
			{
				TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			proximity_trigger_2 = proximity_trigger;
			TriggerFlagClear(proximity_trigger_2);
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		if ((((uint8_t)Trigger_state(proximity_trigger)) & 2u) != 0u)
		{
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		TriggerFlagSet(proximity_trigger);
		TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	position_out = frame;
	trigger_center = proximity_trigger + 0x78u;
	if (EntityProximityTrigger_use_box(proximity_trigger) == edi)
		trigger_center = proximity_trigger + 0x44u;
	NodeGetObjectPosition(watched, position_out, trigger_center);
	if (EntityProximityTrigger_use_box(proximity_trigger) != edi)
	{
		if ((double)EntityProximityTrigger_box_pitch(proximity_trigger) > 1.0 || (double)EntityProximityTrigger_box_pitch(proximity_trigger) < -1.0 || (double)EntityProximityTrigger_box_heading(proximity_trigger) > 1.0 || (double)EntityProximityTrigger_box_heading(proximity_trigger) < -1.0)
		{
			f0 = x87_round((double)EntityProximityTrigger_box_pitch(proximity_trigger) * -1.0);
			local->at_18[0] = 0x3F800000u;
			local->at_18[1] = 0u;
			pitch = float_to_bits((float)f0);
			local->at_18[2] = 0u;
			box_heading = (double)EntityProximityTrigger_box_heading(proximity_trigger);
			local->at_18[3] = 0u;
			local->at_18[4] = 0x3F800000u;
			local->at_18[5] = 0u;
			local->at_18[6] = 0u;
			local->at_18[7] = 0u;
			local->at_18[8] = 0x3F800000u;
			MatrixSetHeadingPitch(frame + 0x18u, float_to_bits((float)x87_round(box_heading * -1.0)), pitch, &ignored, &ignored_2);
			box_center = proximity_trigger + 0x78u;
			watched_box_position = frame;
			watched_box_offset = frame + 0xCu;
			y = x87_round((double)Vector3_y(box_center) - (double)Vector3_y(watched_box_position));
			t3 = x87_round((double)Vector3_z(box_center) - (double)Vector3_z(watched_box_position));
			Vector3_x(watched_box_offset) = (float)x87_round((double)Vector3_x(box_center) - (double)Vector3_x(watched_box_position));
			Vector3_y(watched_box_offset) = (float)y;
			Vector3_z(watched_box_offset) = (float)t3;
			Matrix3x3MultiplyVector(frame, frame + 0x18u, frame + 0xCu);
		}
		if ((double)local->at_0[0] >= (double)Vector3_x(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[1] >= (double)Vector3_y(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[2] >= (double)Vector3_z(EntityProximityTrigger_box_min_VA(proximity_trigger)) && (double)local->at_0[0] <= (double)Vector3_x(EntityProximityTrigger_box_max_VA(proximity_trigger)) && (double)local->at_0[1] <= (double)Vector3_y(EntityProximityTrigger_box_max_VA(proximity_trigger)) && (double)local->at_0[2] <= (double)Vector3_z(EntityProximityTrigger_box_max_VA(proximity_trigger)))
		{
			state_bits = ((uint8_t)Trigger_state(proximity_trigger));
			if ((state_bits & 2u) != 0u)
			{
				TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			TriggerFlagSet(proximity_trigger);
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		state_bits = ((uint8_t)Trigger_state(proximity_trigger));
		if ((state_bits & 2u) == 0u)
		{
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		proximity_trigger_2 = proximity_trigger;
		TriggerFlagClear(proximity_trigger_2);
		TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	point = proximity_trigger + 0x44u;
	watched_position = frame;
	watched_sphere_offset = frame;
	y = x87_round((double)Vector3_y(point) - (double)Vector3_y(watched_position));
	t4 = x87_round((double)Vector3_z(point) - (double)Vector3_z(watched_position));
	Vector3_x(watched_sphere_offset) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(watched_position));
	Vector3_y(watched_sphere_offset) = (float)y;
	Vector3_z(watched_sphere_offset) = (float)t4;
	shorter = VectorSquaredLengthLessThanSquaredValue(frame, EntityProximityTrigger_radius_BITS(proximity_trigger));
	t5 = shorter;
	state_bits = ((uint8_t)Trigger_state(proximity_trigger));
	if (t5 == 0u)
	{
		if ((state_bits & 2u) == 0u)
		{
			TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		proximity_trigger_2 = proximity_trigger;
		TriggerFlagClear(proximity_trigger_2);
		TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	if ((state_bits & 2u) != 0u)
	{
		TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	TriggerFlagSet(proximity_trigger);
	TriggerStateReply_state(data_2) = Trigger_state(proximity_trigger);
	g_esp = g_esp + 0x3Cu;
}

/* The EntityProximityTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityProximityTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, entity_proximity_trigger = 0, entity_proximity_trigger_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			EntityProximityTriggerUpdate(object, data);
			return 1u;
		}
		if (id != 0xF009u)
		{
			if (id != 0xFFFAu)
				return 0u;
			TriggerDestroyTree(handle);
			return 1u;
		}
		data_2 = data;
		if (data_2 == 0u)
			return 1u;
		entity_proximity_trigger = object;
		if (EntityProximityTrigger_watched(entity_proximity_trigger) != MEM32(data_2 + 8u))
			return 1u;
		EntityProximityTrigger_watched(entity_proximity_trigger) = MEM32(data_2 + 0xCu);
		return 1u;
	}
	entity_proximity_trigger_2 = object;
	EntityProximityTrigger_Init(data, entity_proximity_trigger_2, game_object_entry, handle);
	return 1u;
}

/* Registers the EntityProximityTrigger type (Trigger 3), named "Entity Proximity": fills its
   GameObjectType and stores it in its family. */
void EntityProximityTrigger_Register(uint32_t family)
{
	GameObjectType_size(EntityProximityTriggerType_VA) = 0x84u;
	GameObjectType_startup(EntityProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(EntityProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(EntityProximityTriggerType_VA) = EntityProximityTrigger_StateMachine_VA;
	GameObjectType_load(EntityProximityTriggerType_VA) = EntityProximityTrigger_Load_VA;
	GameObjectType_collect(EntityProximityTriggerType_VA) = TriggerCollectWithWatchedNode_VA;
	GameObjectType_version(EntityProximityTriggerType_VA) = 3u;
	GameObjectType_flags(EntityProximityTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[3] = EntityProximityTriggerType_VA;
}

/* The OnWeaponHitTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnWeaponHitTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, on_weapon_hit_trigger = 0, trigger_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0xF009u)
		{
			if (id != 0x1F40u)
			{
				if (id != 0xFFFAu)
					return 0u;
				TriggerDestroyTree(handle);
				return 1u;
			}
			on_weapon_hit_trigger = object;
			if (OnWeaponHitTrigger_registered(on_weapon_hit_trigger) == 0u)
				WeaponHitTriggerTargetListAdd(on_weapon_hit_trigger, handle);
			MEM32(data) = Trigger_state(on_weapon_hit_trigger);
			if ((((uint8_t)Trigger_state(on_weapon_hit_trigger)) & 2u) == 0u)
				return 1u;
			OnWeaponHitTrigger_hit_count(on_weapon_hit_trigger) = 0;
			TriggerFlagClear(on_weapon_hit_trigger);
			return 1u;
		}
		trigger_handle = handle;
		WeaponHitTriggerRetarget(data, object_2, trigger_handle);
		return 1u;
	}
	on_weapon_hit_trigger = object;
	WeaponHitTriggerInit(data, on_weapon_hit_trigger, game_object_entry, handle);
	return 1u;
}

/* Not a function: the end of OnWeaponHitTrigger_StateMachine's switch: a return. Nothing calls it. */
uint32_t OnWeaponHitTrigger_StateMachineTail(uint32_t answered)
{
	return answered;
}

/* Reads an object of the OnWeaponHitTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnWeaponHitTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, on_weapon_hit_trigger = 0, weapon_kind = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		on_weapon_hit_trigger = object;
	}
	else
		on_weapon_hit_trigger = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	weapon_kind = on_weapon_hit_trigger + 0x44u;
	MEM32(on_weapon_hit_trigger + 0x40u) = object_handle;
	vcFileReadU32(file_2, weapon_kind);
	vcFileReadU32(file_2, on_weapon_hit_trigger + 0x48u);
	if ((int32_t)MEM32(weapon_kind) < 0)
		MEM32(weapon_kind) = 0u;
	return object_handle_2;
}

/* Registers the OnWeaponHitTrigger type (Trigger 12), named "On Weapon Hit": fills its GameObjectType
   and stores it in its family. */
uint32_t OnWeaponHitTrigger_Register(uint32_t family)
{
	uint32_t game_object_family = 0;

	GameObjectType_version(OnWeaponHitTriggerType_VA) = 0u;
	GameObjectType_flags(OnWeaponHitTriggerType_VA) = 0u;
	game_object_family = family;
	GameObjectType_size(OnWeaponHitTriggerType_VA) = 0x54u;
	GameObjectType_startup(OnWeaponHitTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(OnWeaponHitTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(OnWeaponHitTriggerType_VA) = OnWeaponHitTrigger_StateMachine_VA;
	GameObjectType_load(OnWeaponHitTriggerType_VA) = OnWeaponHitTrigger_Load_VA;
	GameObjectType_collect(OnWeaponHitTriggerType_VA) = Trigger_Collect_VA;
	GameObjectFamily_types(game_object_family)[12] = OnWeaponHitTriggerType_VA;
	return game_object_family;
}

/* Registers the Trigger game object family with sixteen trigger types, calling
   BooleanANDTrigger_Register, PlayerProximityTrigger_Register, ObjectiveStateTrigger_Register,
   EntityProximityTrigger_Register, OnTimeTrigger_Register, EntityHealthTrigger_Register,
   BooleanORTrigger_Register, ItemHeldTrigger_Register, SpawnLevelQuotaTrigger_Register,
   KeyValCompareTrigger_Register, OnAITargetTrigger_Register, OnWeaponHitTrigger_Register,
   EntityToEntityProximityTrigger_Register, OnRandomValueTrigger_Register, HasLOSTrigger_Register and
   GameObjectRegisterFamily. */
void TriggerFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(TriggerFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(TriggerFamily_VA) = TriggerText_VA;
	GameObjectFamily_startup(TriggerFamily_VA) = 0u;
	GameObjectFamily_shutdown(TriggerFamily_VA) = 0u;
	GameObjectFamily_version(TriggerFamily_VA) = 0u;
	GameObjectFamily_type_count(TriggerFamily_VA) = 0x10u;
	BooleanANDTrigger_Register(TriggerFamily_VA);
	PlayerProximityTrigger_Register(TriggerFamily_VA);
	ObjectiveStateTrigger_Register(TriggerFamily_VA);
	EntityProximityTrigger_Register(TriggerFamily_VA);
	OnTimeTrigger_Register(TriggerFamily_VA);
	SpawnStateTrigger_Register(TriggerFamily_VA);
	EntityHealthTrigger_Register(TriggerFamily_VA);
	BooleanORTrigger_Register(TriggerFamily_VA);
	ItemHeldTrigger_Register(TriggerFamily_VA);
	SpawnLevelQuotaTrigger_Register(TriggerFamily_VA);
	KeyValCompareTrigger_Register(TriggerFamily_VA);
	OnAITargetTrigger_Register(TriggerFamily_VA);
	OnWeaponHitTrigger_Register(TriggerFamily_VA);
	EntityToEntityProximityTrigger_Register(TriggerFamily_VA);
	OnRandomValueTrigger_Register(TriggerFamily_VA);
	HasLOSTrigger_Register(TriggerFamily_VA);
	GameObjectRegisterFamily(8u, TriggerFamily_VA, &ignored, &ignored_2);
}

/* Calls DoNothing once for each of the trigger family's sixteen registered types. */
void TriggerFamilyShutdown(void)
{
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
}

/* Initializes a trigger object's state from the definition at data, copying fields into +0x20 through
   +0x30 and attaching it to the owner via GameObjectListAdd. */
void TriggerInitialize(uint32_t handle, uint32_t trigger, uint32_t data)
{
	uint32_t child_handle = 0, owner = 0, owner_2 = 0, state = 0, trigger_2 = 0, trigger_start = 0;

	trigger_2 = trigger;
	x86_rep_stos32(trigger_2, 0u, 0x10u);
	trigger_start = data;
	state = Trigger_state(trigger_2);
	Trigger_flags(trigger_2) = TriggerStart_flags(trigger_start);
	Trigger_unused_second_word(trigger_2) = TriggerStart_unused_second_word(trigger_start);
	Trigger_unused_third_word(trigger_2) = TriggerStart_unused_third_word(trigger_start);
	owner_2 = TriggerStart_owner(trigger_start);
	Trigger_state(trigger_2) = state | 1u;
	Trigger_owner(trigger_2) = owner_2;
	owner = TriggerStart_owner(trigger_start);
	if (owner != 0u)
	{
		child_handle = handle;
		GameObjectListAdd(owner, child_handle);
	}
}

/* Sets the owner of the object for handle trigger_handle to handle owner, removing it from its previous
   owner's list with GameObjectListRemove and adding it with GameObjectListAdd. */
void TriggerSetOwner(uint32_t trigger_handle, uint32_t owner)
{
	uint32_t ignored = 0, ignored_2 = 0, owner_2 = 0, trigger = 0, trigger_2 = 0, trigger_handle_2 = 0;

	trigger_handle_2 = trigger_handle;
	if (trigger_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	owner_2 = Trigger_owner(trigger_2);
	if (owner_2 != 0u && (owner_2 & 0x7C0000u) == 0x200000u)
		GameObjectListRemove(owner_2, trigger_handle_2);
	owner_2 = owner;
	if (owner_2 == 0u)
		return;
	if ((Trigger_owner(trigger_2) & 0x7C0000u) == 0x200000u)
	{
		GameObjectListAdd(owner_2, trigger_handle_2);
		return;
	}
	Trigger_owner(trigger_2) = owner_2;
}

/* Sets bit 2 of the field at offset 0x2C of a trigger object. */
void TriggerFlagSet(uint32_t trigger)
{
	Trigger_state(trigger) |= 2u;
}

/* Clears bit 2 of the field at offset 0x2C of a trigger object. */
void TriggerFlagClear(uint32_t trigger)
{
	Trigger_state(trigger) &= ~2u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	uint32_t at_C[2];
} BooleanTrigger_Load_Locals;

/* Reads a BooleanANDTrigger or a BooleanORTrigger from a file (GameObjectLoad). Hands back its handle. */
uint32_t BooleanTrigger_Load(uint32_t trigger_file, uint32_t trigger_type)
{
	BooleanTrigger_Load_Locals *local = NULL;
	uint32_t frame = 0, i = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, trigger = 0, trigger_file_2 = 0;
	uint32_t trigger_type_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (BooleanTrigger_Load_Locals *)XBOX_PTR(frame);
	trigger_type_2 = trigger_type;
	local->at_4 = 0u;
	trigger_file_2 = trigger_file;
	local->at_8 = 0u;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	vcFileReadU32(trigger_file_2, frame + 4u);
	vcFileReadU32(trigger_file_2, frame + 0xCu);
	vcFileReadU32(trigger_file_2, frame + 8u);
	local->at_C[1] = 0u;
	object_handle = GameObjectCreateInFile(trigger_file_2, 8u, trigger_type_2, frame + 4u, 0x10u);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		g_esp = g_esp + 0x14u;
		return object_handle;
	}
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored_2, &ignored);
		trigger = object;
	}
	else
		trigger = GameObjectLastObject;
	vcFileReadU32(trigger_file_2, trigger + 0x2Cu);
	vcFileReadBytes(trigger_file_2, trigger, 0x20u);
	vcFileReadU32(trigger_file_2, frame);
	i = 0u;
	if ((int32_t)local->at_0 <= 0)
	{
		g_esp = g_esp + 0x14u;
		return object_handle_2;
	}
	for (;;)
	{
		GameObjectLoad(trigger_file_2, &object_handle, &ignored);
		if (object_handle == 0u)
			break;
		GameObjectListAdd(object_handle_2, object_handle);
		i++;
		if ((int32_t)local->at_0 <= (int32_t)i)
		{
			g_esp = g_esp + 0x14u;
			return object_handle_2;
		}
	}
	g_esp = g_esp + 0x14u;
	return 0u;
}

/* Collects what a trigger refers to that has to be saved (GameObjectCollect): every trigger's collect
   but EntityProximityTrigger's, SpawnLevelQuotaTrigger's and Trigger 5's. */
uint32_t Trigger_Collect(uint32_t trigger_handle, uint32_t changed)
{
	uint32_t any_changed = 0, changed_2 = 0, changed_3 = 0, ignored = 0, ignored_2 = 0, listed_handle = 0, listed_trigger = 0, trigger = 0, trigger_handle_2 = 0;

	trigger_handle_2 = trigger_handle;
	any_changed = 0u;
	if (trigger_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
	else
		trigger = GameObjectLastObject;
	if (trigger != 0u)
	{
		listed_handle = Trigger_first_listed(trigger);
		if (listed_handle == 0u)
			return any_changed;
		changed_3 = changed;
		do
		{
			if (listed_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(listed_handle, &trigger, &ignored, &ignored_2);
				listed_trigger = trigger;
			}
			else
				listed_trigger = GameObjectLastObject;
			changed_2 = GameObjectCollect(listed_handle, changed_3);
			listed_handle = Trigger_next_listed(listed_trigger);
			any_changed |= changed_2;
		} while (listed_handle != 0u);
	}
	return any_changed;
}

/* Destroys every child of the game object (field 0x34) with GameObjectDestroy and unlinks the object
   from its parent's child chain, updating the sibling links and calling ComponentRemoveTrigger when the
   parent's type is 7. */
void TriggerDestroyTree(uint32_t root_handle)
{
	uint32_t ebx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_listed = 0, owner = 0, owner_family = 0, owner_trigger = 0, previous_listed = 0, trigger = 0, trigger_2 = 0, trigger_handle = 0, trigger_handle_3 = 0;

	trigger_handle = root_handle;
	if (trigger_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(trigger_handle, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	ebx = 0u;
	if (Trigger_first_listed(trigger_2) != 0u)
	{
		do
		{
			GameObjectDestroy(Trigger_first_listed(trigger_2), &ignored_3, &ignored, &ignored_2);
		} while (Trigger_first_listed(trigger_2) != ebx);
	}
	owner = Trigger_owner(trigger_2);
	owner_family = ((int32_t)owner >> 18) & 0x1Fu;
	if (owner_family != 8u)
	{
		if (owner_family == 7u)
			ComponentRemoveTrigger(owner, trigger_handle, ebx);
		Trigger_owner(trigger_2) = ebx;
		Trigger_next_listed(trigger_2) = ebx;
		Trigger_previous_listed(trigger_2) = ebx;
		Trigger_first_listed(trigger_2) = ebx;
		return;
	}
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &owner_trigger, &ignored, &ignored_2);
	else
		owner_trigger = GameObjectLastObject;
	if (MEM32(owner_trigger + 0x34u) == trigger_handle)
	{
		trigger_handle_3 = Trigger_previous_listed(trigger_2);
		if (trigger_handle_3 == ebx)
			trigger_handle_3 = Trigger_next_listed(trigger_2);
		MEM32(owner_trigger + 0x34u) = trigger_handle_3;
	}
	previous_listed = Trigger_previous_listed(trigger_2);
	if (previous_listed != ebx)
	{
		if (previous_listed != GameObjectLastHandle)
			GameObjectFromHandle(previous_listed, &trigger, &ignored, &ignored_2);
		else
			trigger = GameObjectLastObject;
		Trigger_next_listed(trigger) = Trigger_next_listed(trigger_2);
	}
	next_listed = Trigger_next_listed(trigger_2);
	if (next_listed == ebx)
	{
		Trigger_owner(trigger_2) = ebx;
		Trigger_next_listed(trigger_2) = ebx;
		Trigger_previous_listed(trigger_2) = ebx;
		Trigger_first_listed(trigger_2) = ebx;
		return;
	}
	if (next_listed != GameObjectLastHandle)
	{
		GameObjectFromHandle(next_listed, &trigger, &ignored, &ignored_2);
		Trigger_previous_listed(trigger) = Trigger_previous_listed(trigger_2);
		Trigger_owner(trigger_2) = ebx;
		Trigger_next_listed(trigger_2) = ebx;
		Trigger_previous_listed(trigger_2) = ebx;
		Trigger_first_listed(trigger_2) = ebx;
		return;
	}
	Trigger_previous_listed(GameObjectLastObject) = Trigger_previous_listed(trigger_2);
	Trigger_owner(trigger_2) = ebx;
	Trigger_next_listed(trigger_2) = ebx;
	Trigger_previous_listed(trigger_2) = ebx;
	Trigger_first_listed(trigger_2) = ebx;
}

/* Replaces a trigger's two stored object handles (at eax+0x40 and eax+0x44) with the handle pair in
   edx's record when the stored handle's type bits (0x2C0000/0xB and 0x80000/0x2) and encoding (0x800)
   match edx's old handle, so the trigger keeps pointing at the replaced object. */
void TriggerReplaceStoredHandles(uint32_t trigger, uint32_t data)
{
	uint32_t seen = 0, watcher = 0;

	if (data == 0u)
		return;
	watcher = HasLOSTrigger_watcher(trigger);
	if ((watcher & 0x7C0000u) != 0x2C0000u || (watcher & 0x3F800u) != 0x800u || watcher != ObjectReplacedMessage_old_node(data))
	{
		seen = HasLOSTrigger_seen(trigger);
		if ((seen & 0x7C0000u) == 0x2C0000u && (seen & 0x3F800u) == 0x800u && seen == ObjectReplacedMessage_old_node(data))
			HasLOSTrigger_seen(trigger) = ObjectReplacedMessage_new_node(data);
	}
	else
		HasLOSTrigger_watcher(trigger) = ObjectReplacedMessage_new_node(data);
	watcher = HasLOSTrigger_watcher(trigger);
	if ((watcher & 0x7C0000u) == 0x80000u && watcher == ObjectReplacedMessage_old_object(data))
	{
		HasLOSTrigger_watcher(trigger) = ObjectReplacedMessage_new_object(data);
		return;
	}
	seen = HasLOSTrigger_seen(trigger);
	if ((seen & 0x7C0000u) == 0x80000u && seen == ObjectReplacedMessage_old_object(data))
		HasLOSTrigger_seen(trigger) = ObjectReplacedMessage_new_object(data);
}

/* Calls TriggerInitialize on the trigger and then clears its target handle slots (0x40, 0x44, 0x48) and
   sets the handle at saved_arg0+0x18 to -1. */
void TriggerInitializeTargetHandles(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		MEM32(Trigger_name_VA(trigger)) = MEM32(HasLOSTriggerNameText_VA);
		MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(HasLOSTriggerNameText_VA + 0x4u);
		HasLOSTrigger_watcher(trigger) = 0u;
		HasLOSTrigger_seen(trigger) = 0u;
		HasLOSTrigger_resolved(trigger) = 0u;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Evaluates a trigger's target handles: resolves the object in esi+0x40 (directly when it is a game
   object, or by walking the nodes of the NodeGetOwnPart path when it is a path) and tests it against
   esi+0x44 with EntityOrChildrenTestAgainstObject, calling TriggerFlagSet on a hit and TriggerFlagClear
   otherwise. */
void HasLOSTriggerEvaluate(uint32_t trigger, uint32_t data)
{
	uint32_t eax = 0, has_los_trigger = 0, i = 0, ignored = 0, ignored_2 = 0, member_cursor = 0, member_entity = 0, member_handle = 0, own_part = 0, own_part_2 = 0, watcher = 0, watcher_2 = 0, watcher_entity = 0, watcher_family = 0;

	has_los_trigger = trigger;
	TriggerStateReply_state(data) = Trigger_state(has_los_trigger);
	i = 0u;
	if (HasLOSTrigger_watcher(has_los_trigger) == 0u || HasLOSTrigger_seen(has_los_trigger) == i)
	{
		if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) != 0u)
			TriggerFlagClear(has_los_trigger);
		return;
	}
	if (HasLOSTrigger_resolved(has_los_trigger) == i)
	{
		AITargetTriggerResolveTargetHandles(has_los_trigger);
		HasLOSTrigger_resolved(has_los_trigger) = 1u;
	}
	watcher = HasLOSTrigger_watcher(has_los_trigger);
	watcher_family = ((int32_t)watcher >> 18) & 0x1Fu;
	if (watcher_family != 2u)
	{
		if (watcher_family != 0xBu || (watcher & 0x3F800u) != 0x7800u)
		{
			if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) == 0u)
				return;
			TriggerFlagClear(has_los_trigger);
			return;
		}
		own_part = NodeGetOwnPart(watcher);
		own_part_2 = own_part;
		if (own_part_2 == i)
		{
			HasLOSTrigger_watcher(has_los_trigger) = i;
			return;
		}
		if ((int32_t)MEM32(own_part_2 + 0x350u) <= (int32_t)i)
		{
			if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) == 0u)
				return;
			TriggerFlagClear(has_los_trigger);
			return;
		}
		member_cursor = own_part_2 + 0x18u;
		do
		{
			if (MEM32(member_cursor + 0x194u) != 0u)
			{
				member_handle = MEM32(member_cursor);
				if (member_handle != 0u)
				{
					if (member_handle != GameObjectLastHandle)
						GameObjectFromHandle(member_handle, &member_entity, &ignored, &ignored_2);
					else
						member_entity = GameObjectLastObject;
					if (member_entity != 0u && MEM32(member_entity + 0x1A0u) != 0u && MEM16(member_entity + 0x1A4u) != 0u)
					{
						watcher_2 = member_entity;
						eax = HasLOSTrigger_seen(has_los_trigger);
						eax = EntityOrChildrenTestAgainstObject(eax, watcher_2);
						if (eax != 0u)
						{
							if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) != 0u)
								return;
							TriggerFlagSet(has_los_trigger);
							return;
						}
					}
				}
			}
			member_cursor += 4u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(own_part_2 + 0x350u));
		if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) == 0u)
			return;
		TriggerFlagClear(has_los_trigger);
		return;
	}
	if (watcher != GameObjectLastHandle)
		GameObjectFromHandle(watcher, &watcher_entity, &ignored, &ignored_2);
	else
		watcher_entity = GameObjectLastObject;
	if (watcher_entity == i)
	{
		HasLOSTrigger_watcher(has_los_trigger) = i;
		return;
	}
	watcher_2 = watcher_entity;
	eax = HasLOSTrigger_seen(has_los_trigger);
	eax = EntityOrChildrenTestAgainstObject(eax, watcher_2);
	if (eax == i)
	{
		if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) == 0u)
			return;
		TriggerFlagClear(has_los_trigger);
		return;
	}
	if ((((uint8_t)Trigger_state(has_los_trigger)) & 2u) != 0u)
		return;
	TriggerFlagSet(has_los_trigger);
}

/* The HasLOSTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HasLOSTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, has_los_trigger = 0, id = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		HasLOSTrigger_resolved(object) = 0u;
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			HasLOSTriggerEvaluate(object_2, data);
			return 1u;
		}
		if (id == 0xF009u)
		{
			TriggerReplaceStoredHandles(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	has_los_trigger = object;
	handle_2 = handle;
	TriggerInitializeTargetHandles(data, has_los_trigger, game_object_entry, handle_2);
	return 1u;
}

/* Reads an object of the HasLOSTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t HasLOSTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, has_los_trigger = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		has_los_trigger = object;
	}
	else
		has_los_trigger = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(has_los_trigger + 0x40u) = object_handle;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(has_los_trigger + 0x44u) = object_handle;
	return object_handle_2;
}

/* Registers the HasLOSTrigger type (Trigger 15), named "Has LOS": fills its GameObjectType and stores it
   in its family. */
void HasLOSTrigger_Register(uint32_t family)
{
	GameObjectType_size(HasLOSTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(HasLOSTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(HasLOSTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(HasLOSTriggerType_VA) = HasLOSTrigger_StateMachine_VA;
	GameObjectType_load(HasLOSTriggerType_VA) = HasLOSTrigger_Load_VA;
	GameObjectType_collect(HasLOSTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(HasLOSTriggerType_VA) = 1u;
	GameObjectType_flags(HasLOSTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[15] = HasLOSTriggerType_VA;
}

/* Initializes the random-value trigger state by calling TriggerInitialize, copying the four globals at
   0x1A860C-0x1A8618 into the state's first four dwords, and clearing the state's +0x40 and the owner's
   +0x18 to -1. */
void OnRandomValueTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, on_random_value_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		on_random_value_trigger = trigger;
		MEM32(Trigger_name_VA(on_random_value_trigger)) = MEM32(OnRandomValueTriggerNameText_VA);
		MEM32(Trigger_name_VA(on_random_value_trigger) + 0x4u) = MEM32(OnRandomValueTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(on_random_value_trigger) + 0x8u) = MEM32(OnRandomValueTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(on_random_value_trigger) + 0xCu) = MEM32(OnRandomValueTriggerNameText_VA + 0xCu);
		OnRandomValueTrigger_percent(trigger) = 0;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Draws a value from vcRandom and compares it mod 100 with the trigger's value at esi+0x40, calling
   TriggerFlagSet or TriggerFlagClear depending on which is greater. */
void OnRandomValueTriggerEvaluate(uint32_t data, uint32_t trigger)
{
	uint8_t state_bits = 0;
	uint32_t random_number = 0, random_percent = 0;

	TriggerStateReply_state(data) = Trigger_state(trigger);
	random_number = vcRandom();
	random_percent = x86_srem64((uint32_t)((int32_t)random_number >> 31), random_number, 0x64u);
	state_bits = ((uint8_t)Trigger_state(trigger));
	if (OnRandomValueTrigger_percent(trigger) <= (int32_t)random_percent)
	{
		if ((state_bits & 2u) != 0u)
			TriggerFlagClear(trigger);
		return;
	}
	if ((state_bits & 2u) != 0u)
		return;
	TriggerFlagSet(trigger);
}

/* The OnRandomValueTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnRandomValueTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, on_random_value_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			OnRandomValueTriggerEvaluate(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	on_random_value_trigger = object;
	OnRandomValueTriggerInit(data, on_random_value_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the OnRandomValueTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnRandomValueTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 == GameObjectLastHandle)
	{
		vcFileReadU32(file_2, GameObjectLastObject + 0x40u);
		return object_handle_2;
	}
	GameObjectFromHandle(object_handle_2, &object, &ignored_2, &ignored);
	vcFileReadU32(file_2, object + 0x40u);
	return object_handle_2;
}

/* Registers the OnRandomValueTrigger type (Trigger 14), named "On Random Value": fills its
   GameObjectType and stores it in its family. */
void OnRandomValueTrigger_Register(uint32_t family)
{
	GameObjectType_version(OnRandomValueTriggerType_VA) = 0u;
	GameObjectType_flags(OnRandomValueTriggerType_VA) = 0u;
	GameObjectType_size(OnRandomValueTriggerType_VA) = 0x44u;
	GameObjectType_startup(OnRandomValueTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(OnRandomValueTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(OnRandomValueTriggerType_VA) = OnRandomValueTrigger_StateMachine_VA;
	GameObjectType_load(OnRandomValueTriggerType_VA) = OnRandomValueTrigger_Load_VA;
	GameObjectType_collect(OnRandomValueTriggerType_VA) = Trigger_Collect_VA;
	GameObjectFamily_types(family)[14] = OnRandomValueTriggerType_VA;
}

/* Initializes the entity-to-entity proximity trigger by calling TriggerInitialize, copying
   EntityToEntityProximityText_VA into the state, zeroing its two handles (+0x40, +0x44), setting its
   distance (+0x48) to 500.0 and +0x4C to 0, and setting the owner's +0x18 to -1. */
void EntityToEntityProximityTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, name_cursor = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		name_cursor = trigger;
		x86_rep_movs32(name_cursor, EntityToEntityProximityText_VA, 6u);
		name_cursor += 0x18u;
		MEM16(name_cursor) = MEM16(EntityToEntityProximityText_VA + 0x18u);
		MEM8(name_cursor + 2u) = MEM8(EntityToEntityProximityText_VA + 0x1Au);
		EntityToEntityProximityTrigger_first(trigger) = 0u;
		EntityToEntityProximityTrigger_second(trigger) = 0u;
		EntityToEntityProximityTrigger_distance(trigger) = 5e+02;
		EntityToEntityProximityTrigger_classified(trigger) = 0u;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Reads an object of the EntityToEntityProximityTrigger type from a file (GameObjectLoad). Hands back
   its handle. */
uint32_t EntityToEntityProximityTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t entity_to_entity_proximity_trigger = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		entity_to_entity_proximity_trigger = object;
	}
	else
		entity_to_entity_proximity_trigger = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(entity_to_entity_proximity_trigger + 0x40u) = object_handle;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(entity_to_entity_proximity_trigger + 0x44u) = object_handle;
	vcFileReadU32(file_2, entity_to_entity_proximity_trigger + 0x48u);
	return object_handle_2;
}

typedef volatile struct
{
	uint32_t at_0[3];
} EntityToEntityProximityTrigger_CheckProximity_Locals;

/* Checks the two objects at offsets 0x40 and 0x44 of the trigger for proximity using
   GameObjectFromHandle, SpawnGroupNodeCountAlive, NodeGetOwnPart, VectorSubtract and Vector3DotProduct
   against the squared radius at 0x48, then calls TriggerFlagSet or TriggerFlagClear. */
void EntityToEntityProximityTrigger_CheckProximity(uint32_t data, uint32_t proximity_trigger)
{
	EntityToEntityProximityTrigger_CheckProximity_Locals *local = NULL;
	uint32_t alive_count = 0, classified = 0, ebp = 0, entity_to_entity_proximity_trigger = 0, first = 0, first_entity = 0, first_group_entity = 0, first_group_handle = 0, first_group_next = 0, first_group_slot = 0, frame = 0, group_member = 0, group_member_handle = 0, group_member_slot = 0, i = 0, ignored = 0, ignored_2 = 0, lone_entity = 0, lone_structure = 0, members_entity = 0, members_handle = 0, members_slot = 0, object = 0, own_part = 0, own_part_2 = 0, pair_entity = 0, pair_kind = 0, pair_structure = 0, second = 0, second_entity = 0, second_group_entity = 0, second_group_handle = 0, second_group_slot = 0;
	uint32_t own_part_3 = 0, stack = 0, proximity_trigger_2 = 0;
	float stack_18 = 0;
	double distance = 0, dot = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (EntityToEntityProximityTrigger_CheckProximity_Locals *)XBOX_PTR(frame);
	proximity_trigger_2 = proximity_trigger;
	entity_to_entity_proximity_trigger = proximity_trigger;
	TriggerStateReply_state(data) = Trigger_state(entity_to_entity_proximity_trigger);
	classified = EntityToEntityProximityTrigger_classified(entity_to_entity_proximity_trigger);
	ebp = 0u;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if (classified == 0u)
	{
		EntityToEntityProximityTriggerClassifyPair(entity_to_entity_proximity_trigger);
		EntityToEntityProximityTrigger_classified(entity_to_entity_proximity_trigger) = 1u;
	}
	pair_kind = EntityToEntityProximityTrigger_pair_kind(entity_to_entity_proximity_trigger);
	if (pair_kind == ebp)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	distance = (double)EntityToEntityProximityTrigger_distance(entity_to_entity_proximity_trigger);
	pair_kind--;
	stack_18 = (float)x87_round(distance * distance);
	if (pair_kind > 4u)
	{
		EntityToEntityProximityTrigger_pair_kind(entity_to_entity_proximity_trigger) = ebp;
		g_esp = g_esp + 0xCu;
		return;
	}
	switch (pair_kind)
	{
	case 0:
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			GameObjectFromHandle(first, &object, &ignored, &ignored_2);
			first_entity = object;
		}
		else
			first_entity = GameObjectLastObject;
		second = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		if (second != GameObjectLastHandle)
			GameObjectFromHandle(second, &second_entity, &ignored, &ignored_2);
		else
			second_entity = GameObjectLastObject;
		if (first_entity == ebp || second_entity == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		VectorSubtract(frame, first_entity + 8u, second_entity + 8u);
		dot = Vector3DotProduct(frame, frame);
		if (dot < stack_18)
		{
			if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) != 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			TriggerFlagSet(entity_to_entity_proximity_trigger);
			g_esp = g_esp + 0xCu;
			return;
		}
		if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		TriggerFlagClear(entity_to_entity_proximity_trigger);
		g_esp = g_esp + 0xCu;
		return;
	case 1:
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			GameObjectFromHandle(first, &object, &ignored, &ignored_2);
			pair_entity = object;
		}
		else
			pair_entity = GameObjectLastObject;
		second = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		if (second != GameObjectLastHandle)
			GameObjectFromHandle(second, &pair_structure, &ignored, &ignored_2);
		else
			pair_structure = GameObjectLastObject;
		if (pair_entity == ebp || pair_structure == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		VectorSubtract(frame, pair_entity + 8u, pair_structure);
		dot = Vector3DotProduct(frame, frame);
		if (dot < stack_18)
		{
			if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) != 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			TriggerFlagSet(entity_to_entity_proximity_trigger);
			g_esp = g_esp + 0xCu;
			return;
		}
		if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		TriggerFlagClear(entity_to_entity_proximity_trigger);
		g_esp = g_esp + 0xCu;
		return;
	case 2:
		alive_count = SpawnGroupNodeCountAlive(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		if (alive_count == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			GameObjectFromHandle(first, &object, &ignored, &ignored_2);
			lone_entity = object;
		}
		else
			lone_entity = GameObjectLastObject;
		own_part = NodeGetOwnPart(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		if (lone_entity == ebp || own_part == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		i = 0u;
		group_member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(group_member_slot + 0x194u) != 0u)
			{
				group_member_handle = MEM32(group_member_slot);
				if (group_member_handle != GameObjectLastHandle)
					GameObjectFromHandle(group_member_handle, &group_member, &ignored, &ignored_2);
				else
					group_member = GameObjectLastObject;
				if (group_member != 0u)
				{
					VectorSubtract(frame, lone_entity + 8u, group_member + 8u);
					dot = Vector3DotProduct(frame, frame);
					if (dot < stack_18)
					{
						entity_to_entity_proximity_trigger = proximity_trigger_2;
						if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) != 0u)
						{
							g_esp = g_esp + 0xCu;
							return;
						}
						TriggerFlagSet(entity_to_entity_proximity_trigger);
						g_esp = g_esp + 0xCu;
						return;
					}
				}
			}
			group_member_slot += 4u;
			i++;
		} while ((int32_t)i < 0x64);
		entity_to_entity_proximity_trigger = proximity_trigger_2;
		if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		TriggerFlagClear(entity_to_entity_proximity_trigger);
		g_esp = g_esp + 0xCu;
		return;
	case 3:
		alive_count = SpawnGroupNodeCountAlive(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		if (alive_count == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			GameObjectFromHandle(first, &object, &ignored, &ignored_2);
			lone_structure = object;
		}
		else
			lone_structure = GameObjectLastObject;
		own_part = NodeGetOwnPart(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		if (lone_structure == ebp || own_part == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		i = 0u;
		members_slot = own_part + 0x18u;
		do
		{
			if (MEM32(members_slot + 0x194u) != 0u)
			{
				members_handle = MEM32(members_slot);
				if (members_handle != GameObjectLastHandle)
					GameObjectFromHandle(members_handle, &members_entity, &ignored, &ignored_2);
				else
					members_entity = GameObjectLastObject;
				if (members_entity != 0u)
				{
					VectorSubtract(frame, lone_structure, members_entity + 8u);
					dot = Vector3DotProduct(frame, frame);
					if (dot < stack_18)
					{
						entity_to_entity_proximity_trigger = proximity_trigger_2;
						if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) != 0u)
						{
							g_esp = g_esp + 0xCu;
							return;
						}
						TriggerFlagSet(entity_to_entity_proximity_trigger);
						g_esp = g_esp + 0xCu;
						return;
					}
				}
			}
			members_slot += 4u;
			i++;
		} while ((int32_t)i < 0x64);
		entity_to_entity_proximity_trigger = proximity_trigger_2;
		if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		TriggerFlagClear(entity_to_entity_proximity_trigger);
		g_esp = g_esp + 0xCu;
		return;
	case 4:
		alive_count = SpawnGroupNodeCountAlive(EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger));
		if (alive_count == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		alive_count = SpawnGroupNodeCountAlive(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		if (alive_count == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		own_part = NodeGetOwnPart(EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger));
		own_part_2 = own_part;
		own_part = NodeGetOwnPart(EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger));
		own_part_3 = own_part;
		if (own_part_2 == ebp || own_part == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		stack = ebp;
		first_group_slot = own_part_2 + 0x18u;
		do
		{
			if (MEM32(first_group_slot + 0x194u) != 0u)
			{
				first_group_handle = MEM32(first_group_slot);
				if (first_group_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(first_group_handle, &object, &ignored, &ignored_2);
					first_group_entity = object;
				}
				else
					first_group_entity = GameObjectLastObject;
				i = 0u;
				second_group_slot = own_part_3 + 0x18u;
				do
				{
					if (MEM32(second_group_slot + 0x194u) != 0u)
					{
						second_group_handle = MEM32(second_group_slot);
						if (second_group_handle != GameObjectLastHandle)
							GameObjectFromHandle(second_group_handle, &second_group_entity, &ignored, &ignored_2);
						else
							second_group_entity = GameObjectLastObject;
						VectorSubtract(frame, first_group_entity + 8u, second_group_entity + 8u);
						dot = Vector3DotProduct(frame, frame);
						if (dot < stack_18)
						{
							entity_to_entity_proximity_trigger = proximity_trigger_2;
							if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) != 0u)
							{
								g_esp = g_esp + 0xCu;
								return;
							}
							TriggerFlagSet(entity_to_entity_proximity_trigger);
							g_esp = g_esp + 0xCu;
							return;
						}
					}
					second_group_slot += 4u;
					i++;
				} while ((int32_t)i < 0x64);
				entity_to_entity_proximity_trigger = proximity_trigger_2;
			}
			first_group_slot += 4u;
			first_group_next = stack + 1u;
			stack = first_group_next;
		} while ((int32_t)first_group_next < 0x64);
		if ((((uint8_t)Trigger_state(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		TriggerFlagClear(entity_to_entity_proximity_trigger);
		g_esp = g_esp + 0xCu;
		return;
	}
}

/* The EntityToEntityProximityTrigger type's state machine: how its objects answer each message in each
   state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityToEntityProximityTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entity_to_entity_proximity_trigger = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			EntityToEntityProximityTrigger_CheckProximity(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	entity_to_entity_proximity_trigger = object;
	EntityToEntityProximityTriggerInit(data, entity_to_entity_proximity_trigger, game_object_entry, handle);
	return 1u;
}

/* Registers the EntityToEntityProximityTrigger type (Trigger 13), named "Entity to Entity Proximity":
   fills its GameObjectType and stores it in its family. */
void EntityToEntityProximityTrigger_Register(uint32_t family)
{
	GameObjectType_version(EntityToEntityProximityTriggerType_VA) = 0u;
	GameObjectType_flags(EntityToEntityProximityTriggerType_VA) = 0u;
	GameObjectType_size(EntityToEntityProximityTriggerType_VA) = 0x54u;
	GameObjectType_startup(EntityToEntityProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(EntityToEntityProximityTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(EntityToEntityProximityTriggerType_VA) = EntityToEntityProximityTrigger_StateMachine_VA;
	GameObjectType_load(EntityToEntityProximityTriggerType_VA) = EntityToEntityProximityTrigger_Load_VA;
	GameObjectType_collect(EntityToEntityProximityTriggerType_VA) = Trigger_Collect_VA;
	GameObjectFamily_types(family)[13] = EntityToEntityProximityTriggerType_VA;
}

/* The OnAITargetTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnAITargetTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, on_ai_target_trigger = 0, trigger_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		OnAITargetTrigger_resolved(object) = 0u;
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0xF009u)
		{
			AITargetTriggerReplaceTargetHandles(object, data);
			return 1u;
		}
		if (id == 0x1F40u)
		{
			AITargetTriggerEvaluate(object_2, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	on_ai_target_trigger = object;
	trigger_handle = handle;
	AITargetTriggerReset(data, on_ai_target_trigger, game_object_entry, trigger_handle);
	return 1u;
}

/* Reads an object of the OnAITargetTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnAITargetTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, on_ai_target_trigger = 0, target_type = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		on_ai_target_trigger = object;
	}
	else
		on_ai_target_trigger = GameObjectLastObject;
	target_type = on_ai_target_trigger + 0x4Cu;
	vcFileReadU32(file_2, target_type);
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(on_ai_target_trigger + 0x40u) = object_handle;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(on_ai_target_trigger + 0x44u) = object_handle;
	if ((int32_t)MEM32(target_type) >= 0)
		MEM32(on_ai_target_trigger + 0x44u) = 0u;
	return object_handle_2;
}

/* Registers the OnAITargetTrigger type (Trigger 11), named "On AI Target": fills its GameObjectType and
   stores it in its family. */
void OnAITargetTrigger_Register(uint32_t family)
{
	GameObjectType_size(OnAITargetTriggerType_VA) = 0x50u;
	GameObjectType_startup(OnAITargetTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(OnAITargetTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(OnAITargetTriggerType_VA) = OnAITargetTrigger_StateMachine_VA;
	GameObjectType_load(OnAITargetTriggerType_VA) = OnAITargetTrigger_Load_VA;
	GameObjectType_collect(OnAITargetTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(OnAITargetTriggerType_VA) = 1u;
	GameObjectType_flags(OnAITargetTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[11] = OnAITargetTriggerType_VA;
}

/* Initializes a KeyValCompareTrigger by calling TriggerInitialize, installing the vtable, clearing the
   two operand-handle slots at +0x40/+0x44, the comparison mode at +0x48 and the flag at +0x4C used by
   KeyValCompareTrigger_StateMachine. */
void KeyValCompareTriggerConstruct(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, key_val_compare_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		key_val_compare_trigger = trigger;
		MEM32(Trigger_name_VA(key_val_compare_trigger)) = MEM32(KeyValCompareTriggerNameText_VA);
		MEM32(Trigger_name_VA(key_val_compare_trigger) + 0x4u) = MEM32(KeyValCompareTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(key_val_compare_trigger) + 0x8u) = MEM32(KeyValCompareTriggerNameText_VA + 0x8u);
		MEM16(Trigger_name_VA(key_val_compare_trigger) + 0xCu) = MEM16(KeyValCompareTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(key_val_compare_trigger) + 0xEu) = MEM8(KeyValCompareTriggerNameText_VA + 0xEu);
		KeyValCompareTrigger_counter(trigger) = 0;
		KeyValCompareTrigger_other(trigger) = 0;
		KeyValCompareTrigger_comparison(trigger) = 0;
		KeyValCompareTrigger_flags(trigger) = 1u;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* KeyValCompareTrigger state-machine step: fetches both operands with
   StatsAllocSlot/StatsAllocSlotByHandle, applies the comparison selected by +0x48 (equal, less, greater,
   not-equal, less-or-equal, greater-than-or-equal) and calls TriggerFlagSet or TriggerFlagClear to set
   or clear the trigger, writing the resulting state to the caller's out pointer. */
void KeyValCompareTriggerUpdate(uint32_t object, uint32_t data)
{
	uint8_t flags = 0;
	uint32_t comparison_index = 0, count = 0, right_value = 0, stat_entry = 0;
	uint8_t t1 = 0;

	if ((((uint8_t)KeyValCompareTrigger_flags(object)) & 1u) == 0u)
		stat_entry = StatsAllocSlot(KeyValCompareTrigger_counter(object));
	else
		stat_entry = StatsAllocSlotByHandle(KeyValCompareTrigger_counter(object));
	if (stat_entry == 0u)
		return;
	count = StatEntry_count(stat_entry);
	flags = (uint8_t)KeyValCompareTrigger_flags(object);
	if ((flags & 4u) == 0u)
	{
		t1 = flags & 2u;
		right_value = KeyValCompareTrigger_other(object);
		if (t1 != 0u)
		{
			stat_entry = StatsAllocSlotByHandle(right_value);
			if (stat_entry == 0u)
			{
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			right_value = StatEntry_count(stat_entry);
		}
	}
	else
	{
		stat_entry = StatsAllocSlot(KeyValCompareTrigger_other(object));
		if (stat_entry == 0u)
		{
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		right_value = StatEntry_count(stat_entry);
	}
	comparison_index = KeyValCompareTrigger_comparison(object) - 1u;
	if (comparison_index > 5u)
	{
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	switch (comparison_index)
	{
	case 0:
		if (count == right_value)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	case 2:
		if ((int32_t)count < (int32_t)right_value)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
			TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	case 1:
		if ((int32_t)right_value < (int32_t)count)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
			TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	case 3:
		if (count != right_value)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
			TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	case 5:
		if ((int32_t)count <= (int32_t)right_value)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
			TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	case 4:
		if ((int32_t)count < (int32_t)right_value)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
				TriggerFlagClear(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerFlagSet(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
}

/* The KeyValCompareTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t KeyValCompareTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, key_val_compare_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			KeyValCompareTriggerUpdate(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	key_val_compare_trigger = object;
	KeyValCompareTriggerConstruct(data, key_val_compare_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the KeyValCompareTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t KeyValCompareTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, key_val_compare_trigger = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		key_val_compare_trigger = object;
	}
	else
		key_val_compare_trigger = GameObjectLastObject;
	vcFileReadU32(file_2, key_val_compare_trigger + 0x40u);
	vcFileReadU32(file_2, key_val_compare_trigger + 0x44u);
	vcFileReadU32(file_2, key_val_compare_trigger + 0x48u);
	vcFileReadU32(file_2, key_val_compare_trigger + 0x4Cu);
	return object_handle_2;
}

/* Registers the KeyValCompareTrigger type (Trigger 10), named "KeyVal Compare": fills its GameObjectType
   and stores it in its family. */
void KeyValCompareTrigger_Register(uint32_t family)
{
	GameObjectType_size(KeyValCompareTriggerType_VA) = 0x50u;
	GameObjectType_startup(KeyValCompareTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(KeyValCompareTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(KeyValCompareTriggerType_VA) = KeyValCompareTrigger_StateMachine_VA;
	GameObjectType_load(KeyValCompareTriggerType_VA) = KeyValCompareTrigger_Load_VA;
	GameObjectType_collect(KeyValCompareTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(KeyValCompareTriggerType_VA) = 1u;
	GameObjectType_flags(KeyValCompareTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[10] = KeyValCompareTriggerType_VA;
}

/* Initializes a SpawnLevelQuotaTrigger by calling TriggerInitialize, installing the vtable and clearing
   the count/threshold fields at +0x40 and +0x44 used by SpawnLevelQuotaTrigger_StateMachine. */
void SpawnLevelQuotaTriggerConstruct(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, spawn_level_quota_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		spawn_level_quota_trigger = trigger;
		MEM32(Trigger_name_VA(spawn_level_quota_trigger)) = MEM32(SpawnLevelQuotaTriggerNameText_VA);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger) + 0x4u) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger) + 0x8u) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger) + 0xCu) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0xCu);
		MEM16(Trigger_name_VA(spawn_level_quota_trigger) + 0x10u) = MEM16(SpawnLevelQuotaTriggerNameText_VA + 0x10u);
		SpawnLevelQuotaTrigger_node(trigger) = 0u;
		SpawnLevelQuotaTrigger_count(trigger) = 0;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* SpawnLevelQuotaTrigger step: walks GameObjectFamilies(11), sums each object's value via
   SpawnGroupNodeCountAlive and calls TriggerFlagSet to fire the trigger when the total is below the
   quota at +0x44, writing the state to the caller's out pointer. */
void SpawnLevelQuotaTriggerUpdate(uint32_t trigger, uint32_t data)
{
	uint32_t alive_count = 0, entries_made = 0, entry_handle = 0, i = 0, spawn_group_type = 0, spawn_level_quota_trigger = 0;
	uint32_t stack_1FFFF8 = 0;

	spawn_level_quota_trigger = trigger;
	TriggerStateReply_state(data) = Trigger_state(spawn_level_quota_trigger);
	spawn_group_type = GameObjectFamily_types(GameObjectFamilies(11))[15];
	entries_made = MEM32(spawn_group_type + 0x28u);
	i = 0u;
	stack_1FFFF8 = 0u;
	if ((int32_t)entries_made <= 0)
	{
		if (SpawnLevelQuotaTrigger_count(spawn_level_quota_trigger) <= (int32_t)stack_1FFFF8)
		{
			TriggerStateReply_state(data) = Trigger_state(spawn_level_quota_trigger);
			return;
		}
		TriggerFlagSet(spawn_level_quota_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_level_quota_trigger);
		return;
	}
	do
	{
		entry_handle = MEM32((MEM32(spawn_group_type) + 0x1Cu) * i + MEM32(spawn_group_type + 0x24u));
		if ((int32_t)(entry_handle & 0x7F800000u) > 0)
		{
			alive_count = SpawnGroupNodeCountAlive(entry_handle);
			stack_1FFFF8 = stack_1FFFF8 + alive_count;
		}
		i++;
	} while ((int32_t)i < (int32_t)entries_made);
	if (SpawnLevelQuotaTrigger_count(spawn_level_quota_trigger) <= (int32_t)stack_1FFFF8)
	{
		TriggerStateReply_state(data) = Trigger_state(spawn_level_quota_trigger);
		return;
	}
	TriggerFlagSet(spawn_level_quota_trigger);
	TriggerStateReply_state(data) = Trigger_state(spawn_level_quota_trigger);
}

/* The SpawnLevelQuotaTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnLevelQuotaTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, spawn_level_quota_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			SpawnLevelQuotaTriggerUpdate(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	spawn_level_quota_trigger = object;
	SpawnLevelQuotaTriggerConstruct(data, spawn_level_quota_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the SpawnLevelQuotaTrigger type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t SpawnLevelQuotaTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, spawn_level_quota_trigger = 0;

	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		spawn_level_quota_trigger = object;
	}
	else
		spawn_level_quota_trigger = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(spawn_level_quota_trigger + 0x40u) = object_handle;
	vcFileReadU32(file_2, spawn_level_quota_trigger + 0x44u);
	return object_handle_2;
}

/* Registers the SpawnLevelQuotaTrigger type (Trigger 9), named "Spawn Level Quota": fills its
   GameObjectType and stores it in its family. */
void SpawnLevelQuotaTrigger_Register(uint32_t family)
{
	GameObjectType_size(SpawnLevelQuotaTriggerType_VA) = 0x48u;
	GameObjectType_startup(SpawnLevelQuotaTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SpawnLevelQuotaTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SpawnLevelQuotaTriggerType_VA) = SpawnLevelQuotaTrigger_StateMachine_VA;
	GameObjectType_load(SpawnLevelQuotaTriggerType_VA) = SpawnLevelQuotaTrigger_Load_VA;
	GameObjectType_collect(SpawnLevelQuotaTriggerType_VA) = TriggerCollectWithWatchedNode_VA;
	GameObjectType_version(SpawnLevelQuotaTriggerType_VA) = 1u;
	GameObjectType_flags(SpawnLevelQuotaTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[9] = SpawnLevelQuotaTriggerType_VA;
}

/* Initializes an ItemHeldTrigger by calling TriggerInitialize, installing the vtable and clearing the
   item field at +0x40 used by ItemHeldTrigger_StateMachine. */
void ItemHeldTriggerConstruct(uint32_t data, uint32_t handle, uint32_t trigger, uint32_t entry)
{
	uint32_t item_held_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	TriggerInitialize(handle, trigger, data);
	item_held_trigger = trigger;
	MEM32(Trigger_name_VA(item_held_trigger)) = MEM32(ItemHeldTriggerNameText_VA);
	MEM32(Trigger_name_VA(item_held_trigger) + 0x4u) = MEM32(ItemHeldTriggerNameText_VA + 0x4u);
	MEM16(Trigger_name_VA(item_held_trigger) + 0x8u) = MEM16(ItemHeldTriggerNameText_VA + 0x8u);
	ItemHeldTrigger_item_handle(trigger) = 0u;
	GameObjectEntry_timer(entry_2) = -1;
}

/* ItemHeldTrigger step: gets Players(0), resolves the object it holds through ObjectHandleIsAlive and
   GameObjectFromHandle, compares its +0x190 item against the field at +0x40 and calls TriggerFlagSet or
   TriggerFlagClear to set or clear the trigger. */
void ItemHeldTriggerUpdate(uint32_t trigger, uint32_t data)
{
	uint32_t zero = 0;
	uint32_t alive = 0, carrying = 0, ignored = 0, ignored_2 = 0, item_handle = 0, last_handle = 0, player = 0, player_2 = 0, player_entity = 0, player_handle = 0, player_handle_3 = 0;
	uint32_t trigger_2 = 0;

	player_handle = Players(0);
	if (player_handle == 0u)
	{
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	ObjectHandleIsAlive(player_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	player_handle_3 = Players(0);
	last_handle = GameObjectLastHandle;
	if (player_handle_3 != last_handle)
	{
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		player_handle_3 = Players(0);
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
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &player_entity, &ignored, &ignored_2);
	}
	else
		player_entity = player_2;
	if (player_entity == 0u)
	{
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	item_handle = ItemHeldTrigger_item_handle(trigger);
	if (item_handle != 0u)
	{
		zero = MEM32(player_entity + 0x190u) - item_handle == 0u;
		carrying = zero;
	}
	else
	{
		zero = MEM32(player_entity + 0x190u) == 0u;
		carrying = (item_handle & ~0xFFu) | (zero == 0u);
	}
	trigger_2 = trigger;
	if (carrying != 0u)
	{
		TriggerFlagSet(trigger_2);
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	TriggerFlagClear(trigger_2);
	TriggerStateReply_state(data) = Trigger_state(trigger);
}

/* The ItemHeldTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ItemHeldTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			ItemHeldTriggerUpdate(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	ItemHeldTriggerConstruct(data, handle, object, game_object_entry);
	return 1u;
}

/* Reads an object of the ItemHeldTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ItemHeldTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, item_held_trigger = 0, object = 0, object_handle = 0, object_handle_2 = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		item_held_trigger = object;
	}
	else
		item_held_trigger = GameObjectLastObject;
	if ((int32_t)version_2 <= 0)
	{
		MEM32(item_held_trigger + 0x40u) = 0u;
		return object_handle_2;
	}
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(item_held_trigger + 0x40u) = object_handle;
	return object_handle_2;
}

/* Registers the ItemHeldTrigger type (Trigger 8), named "Item Held": fills its GameObjectType and stores
   it in its family. */
void ItemHeldTrigger_Register(uint32_t family)
{
	GameObjectType_size(ItemHeldTriggerType_VA) = 0x44u;
	GameObjectType_startup(ItemHeldTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ItemHeldTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ItemHeldTriggerType_VA) = ItemHeldTrigger_StateMachine_VA;
	GameObjectType_load(ItemHeldTriggerType_VA) = ItemHeldTrigger_Load_VA;
	GameObjectType_collect(ItemHeldTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(ItemHeldTriggerType_VA) = 1u;
	GameObjectType_flags(ItemHeldTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[8] = ItemHeldTriggerType_VA;
}

/* Calls TriggerInitialize with the trigger and its argument, then copies the constant block at 0x1A8678
   into the state in esi and sets the field at entry+0x18 to -1. */
void BooleanORTriggerStateInit(uint32_t data, uint32_t handle, uint32_t trigger, uint32_t entry)
{
	uint32_t entry_2 = 0;

	entry_2 = entry;
	TriggerInitialize(handle, trigger, data);
	MEM32(Trigger_name_VA(trigger)) = MEM32(BooleanORTriggerNameText_VA);
	MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(BooleanORTriggerNameText_VA + 0x4u);
	MEM16(Trigger_name_VA(trigger) + 0x8u) = MEM16(BooleanORTriggerNameText_VA + 0x8u);
	MEM8(Trigger_name_VA(trigger) + 0xAu) = MEM8(BooleanORTriggerNameText_VA + 0xAu);
	GameObjectEntry_timer(entry_2) = -1;
}

/* Walks the child list at trigger+0x34 (next at +0x38), sends message 0x1F40 to each child with
   GameObjectSendMessage and compares bit 2 of the child's field at +0x20 with bit 2 of the reply,
   finishing with TriggerFlagSet when a child differs or TriggerFlagClear when the list ends, and writing
   trigger+0x2C to the caller's out pointer. */
void BooleanORTriggerStateEvaluate(uint32_t trigger_handle, uint32_t game_object_entry, uint32_t trigger, uint32_t data, uint32_t time, uint32_t sender)
{
	uint8_t child_state_bits = 0, flags = 0;
	uint32_t answered = 0, frame = 0, ignored = 0, ignored_2 = 0, trigger_2 = 0, trigger_3 = 0, trigger_handle_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	MEM32(frame) = game_object_entry;
	MEM32(frame + 4u) = trigger;
	MEM32(frame + 8u) = data;
	MEM32(frame + 0xCu) = time;
	MEM32(frame + 0x10u) = sender;
	trigger_2 = MEM32(frame + 4u);
	trigger_handle_2 = Trigger_first_listed(trigger_2);
	if (trigger_handle_2 == 0u)
	{
		MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
		g_esp = g_esp + 0x14u;
		return;
	}
	for (;;)
	{
		MEM32(frame + 4u) = 0u;
		GameObjectSendMessage(0x1F40u, trigger_handle, trigger_handle_2, frame + 4u, 4u, 0u, &answered, &ignored, &ignored_2);
		if (answered != 0u)
		{
			if (trigger_handle_2 != GameObjectLastHandle)
				GameObjectFromHandle(trigger_handle_2, &trigger_3, &ignored, &ignored_2);
			else
				trigger_3 = GameObjectLastObject;
			flags = (uint8_t)Trigger_flags(trigger_3);
			child_state_bits = MEM8(frame + 4u);
			if ((flags & 2u) != 0u)
			{
				if ((child_state_bits & 2u) == 0u)
					break;
			}
			else if ((child_state_bits & 2u) != 0u)
				break;
		}
		if (trigger_handle_2 != GameObjectLastHandle)
			GameObjectFromHandle(trigger_handle_2, &trigger_3, &ignored, &ignored_2);
		else
			trigger_3 = GameObjectLastObject;
		trigger_handle_2 = Trigger_next_listed(trigger_3);
		if (trigger_handle_2 == 0u)
		{
			TriggerFlagClear(trigger_2);
			MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
			g_esp = g_esp + 0x14u;
			return;
		}
	}
	TriggerFlagSet(trigger_2);
	MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
	g_esp = g_esp + 0x14u;
}

/* The BooleanORTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BooleanORTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
	uint32_t data_4 = 0;

	data_4 = data;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	sender = GameObjectMessage_sender(game_object_message);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x1F40u)
		{
			if (id != 0xFFFAu)
				return 0u;
			TriggerDestroyTree(handle);
			return 1u;
		}
		BooleanORTriggerStateEvaluate(handle, game_object_entry, object, data_4, time, sender);
		return 1u;
	}
	BooleanORTriggerStateInit(data, handle, object, game_object_entry);
	return 1u;
}

/* Registers the BooleanORTrigger type (Trigger 7), named "Boolean OR": fills its GameObjectType and
   stores it in its family. */
void BooleanORTrigger_Register(uint32_t family)
{
	GameObjectType_version(BooleanORTriggerType_VA) = 0u;
	GameObjectType_flags(BooleanORTriggerType_VA) = 0u;
	GameObjectType_size(BooleanORTriggerType_VA) = 0x40u;
	GameObjectType_startup(BooleanORTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(BooleanORTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(BooleanORTriggerType_VA) = BooleanORTrigger_StateMachine_VA;
	GameObjectType_load(BooleanORTriggerType_VA) = BooleanTrigger_Load_VA;
	GameObjectType_collect(BooleanORTriggerType_VA) = Trigger_Collect_VA;
	GameObjectFamily_types(family)[7] = BooleanORTriggerType_VA;
}

/* Compares the packed value at state+0x40 with the fields of the struct in edx: if its type bits are 11
   with bit 0x800 set and it equals edx+8, or its type bits are 2 and it equals edx, it replaces the
   value with edx+0xC. */
void EntityHealthTriggerMatchCondition(uint32_t data, uint32_t trigger)
{
	uint32_t watched = 0, watched_family = 0;

	if (data == 0u)
		return;
	watched = EntityHealthTrigger_watched(trigger);
	watched_family = ((int32_t)watched >> 18) & 0x1Fu;
	if (watched_family == 0xBu && (watched & 0x3F800u) == 0x800u && watched == ObjectReplacedMessage_old_node(data))
	{
		EntityHealthTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
		return;
	}
	if (watched_family == 2u && watched == ObjectReplacedMessage_old_object(data))
		EntityHealthTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
}

/* Calls TriggerInitialize, copies the constant block at 0x1A8684 into the state in esi, sets state+0x44
   to 50 and state+0x48 to 1, and sets the field at entry+0x18 to -1. */
void EntityHealthTriggerStateInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, entity_health_trigger = 0, handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		entity_health_trigger = trigger;
		MEM32(Trigger_name_VA(entity_health_trigger)) = MEM32(EntityHealthTriggerNameText_VA);
		MEM32(Trigger_name_VA(entity_health_trigger) + 0x4u) = MEM32(EntityHealthTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(entity_health_trigger) + 0x8u) = MEM32(EntityHealthTriggerNameText_VA + 0x8u);
		MEM16(Trigger_name_VA(entity_health_trigger) + 0xCu) = MEM16(EntityHealthTriggerNameText_VA + 0xCu);
		EntityHealthTrigger_percent(trigger) = 0x32;
		EntityHealthTrigger_below(trigger) = 1u;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Evaluates the target handle in esi+0x40 by its type field (2, 1, 5, 6, 0xB) against the threshold in
   esi+0x44, reading the target's value through GameObjectHandleGetMaxHitPoints,
   EntityAverageChildHealth, EntityAverageChildMaxHealth, NodeGetOwnPart and GameObjectHandleIsValid,
   then sets or clears the trigger state bit via TriggerFlagSet or TriggerFlagClear and copies the state
   at esi+0x2C into the caller's arg2. */
void EntityHealthTrigger_CheckCondition(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, item = 0, object_2 = 0, own_part = 0, player = 0, player_entity_handle = 0, structure = 0, valid = 0, watched = 0, watched_family = 0, watched_gone = 0;
	uint32_t stack_8 = 0;
	float stack = 0;
	float hit_points = 0;
	double f0 = 0;

	TriggerStateReply_state(data) = Trigger_state(object);
	watched = EntityHealthTrigger_watched(object);
	watched_gone = 0u;
	stack_8 = 0u;
	stack = 0.0f;
	if (watched == 0u)
	{
		if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
			TriggerFlagClear(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	watched_family = ((int32_t)watched >> 18) & 0x1Fu;
	if (watched_family != 2u)
	{
		if (watched_family != 1u)
		{
			if (watched_family != 5u)
			{
				if (watched_family != 0xBu)
				{
					if (watched_family != 6u)
						return;
					ItemIsAlive(watched, &eax, &ignored, &ignored_2);
					if (eax != 0u)
					{
						watched = EntityHealthTrigger_watched(object);
						if (watched != GameObjectLastHandle)
						{
							GameObjectFromHandle(watched, &object_2, &ignored, &ignored_2);
							item = object_2;
						}
						else
							item = GameObjectLastObject;
						f0 = GameObjectHandleGetMaxHitPoints(EntityHealthTrigger_watched(object));
						hit_points = Item_hit_points(item);
						stack = hit_points;
						stack_8 = float_to_bits((float)f0);
					}
					else
					{
						if (EntityHealthTrigger_below(object) == 0u)
						{
							if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
							{
								if (watched_gone == 0u)
								{
									if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
										TriggerFlagClear(object);
									TriggerStateReply_state(data) = Trigger_state(object);
									return;
								}
							}
							if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
							{
								TriggerFlagSet(object);
								TriggerStateReply_state(data) = Trigger_state(object);
								return;
							}
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						watched_gone = 1u;
					}
					if (EntityHealthTrigger_below(object) == 0u)
					{
						if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
						{
							if (watched_gone == 0u)
							{
								if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
									TriggerFlagClear(object);
								TriggerStateReply_state(data) = Trigger_state(object);
								return;
							}
						}
						if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
						{
							TriggerFlagSet(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
						{
							TriggerFlagSet(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((watched & 0x3F800u) != 0x7800u)
				{
					if (EntityHealthTrigger_below(object) == 0u)
					{
						if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
						{
							if (watched_gone == 0u)
							{
								if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
									TriggerFlagClear(object);
								TriggerStateReply_state(data) = Trigger_state(object);
								return;
							}
						}
					}
					else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
					{
						if (watched_gone == 0u)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
						{
							TriggerFlagSet(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				own_part = NodeGetOwnPart(watched);
				if ((int32_t)MEM32(own_part + 0x33Cu) <= 0)
				{
					if (MEM32(own_part + 0x3CCu) != 0u)
					{
						if (EntityHealthTrigger_below(object) == 0u || (int32_t)MEM32(own_part + 0x350u) <= 0)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
						{
							TriggerFlagSet(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if (EntityHealthTrigger_below(object) == 0u || !((double)(int32_t)EntityHealthTrigger_percent(object) <= 0.0001f))
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				f0 = EntityAverageChildHealth(EntityHealthTrigger_watched(object));
				stack = (float)f0;
				f0 = EntityAverageChildMaxHealth(EntityHealthTrigger_watched(object));
				stack_8 = float_to_bits((float)f0);
				if (EntityHealthTrigger_below(object) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
					{
						if (watched_gone == 0u)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
					}
				}
				else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if (watched != GameObjectLastHandle)
			{
				GameObjectFromHandle(watched, &object_2, &ignored, &ignored_2);
				structure = object_2;
			}
			else
				structure = GameObjectLastObject;
			if (structure == 0u)
			{
				if (EntityHealthTrigger_below(object) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
					{
						if (watched_gone == 0u)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
					}
				}
				else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((double)Structure_hit_points(structure) <= 0.0001f)
			{
				if (EntityHealthTrigger_below(object) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
					{
						if (watched_gone == 0u)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				watched_gone = 1u;
				if (EntityHealthTrigger_below(object) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
					{
						if (watched_gone == 0u)
						{
							if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
								TriggerFlagClear(object);
							TriggerStateReply_state(data) = Trigger_state(object);
							return;
						}
					}
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
					{
						TriggerFlagSet(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			f0 = GameObjectHandleGetMaxHitPoints(EntityHealthTrigger_watched(object));
			hit_points = Structure_hit_points(structure);
			stack = hit_points;
			stack_8 = float_to_bits((float)f0);
			if (EntityHealthTrigger_below(object) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
				}
			}
			else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if (watched != GameObjectLastHandle)
		{
			GameObjectFromHandle(watched, &object_2, &ignored, &ignored_2);
			player = object_2;
		}
		else
			player = GameObjectLastObject;
		valid = GameObjectHandleIsValid(Player_entity_handle(player));
		if (valid == 0u)
		{
			if (EntityHealthTrigger_below(object) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			watched_gone = 1u;
			if (EntityHealthTrigger_below(object) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack)
			{
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if (watched_gone == 0u)
			{
				if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
					TriggerFlagClear(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		player_entity_handle = Player_entity_handle(player);
		if (player_entity_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(player_entity_handle, &entity, &ignored, &ignored_2);
			entity_2 = entity;
		}
		else
			entity_2 = GameObjectLastObject;
		if (entity_2 == 0u)
		{
			if (EntityHealthTrigger_below(object) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
				{
					if (watched_gone == 0u)
					{
						if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
							TriggerFlagClear(object);
						TriggerStateReply_state(data) = Trigger_state(object);
						return;
					}
				}
			}
			else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
				{
					TriggerFlagSet(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		entity_handle = Player_entity_handle(player);
		f0 = GameObjectHandleGetMaxHitPoints(entity_handle);
		stack = Entity_hit_points(entity_2);
		stack_8 = float_to_bits((float)f0);
		if (EntityHealthTrigger_below(object) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
			}
		}
		else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
		{
			if (watched_gone == 0u)
			{
				if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
					TriggerFlagClear(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerFlagSet(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	valid = GameObjectHandleIsValid(watched);
	if (valid == 0u)
	{
		if (EntityHealthTrigger_below(object) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		watched_gone = 1u;
		if (EntityHealthTrigger_below(object) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if (watched_gone == 0u)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
				TriggerFlagClear(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerFlagSet(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	watched = EntityHealthTrigger_watched(object);
	if (watched != GameObjectLastHandle)
	{
		GameObjectFromHandle(watched, &object_2, &ignored, &ignored_2);
		entity_2 = object_2;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		if (EntityHealthTrigger_below(object) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
			{
				if (watched_gone == 0u)
				{
					if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
						TriggerFlagClear(object);
					TriggerStateReply_state(data) = Trigger_state(object);
					return;
				}
			}
		}
		else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
		{
			if (watched_gone == 0u)
			{
				if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
					TriggerFlagClear(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
			{
				TriggerFlagSet(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerFlagSet(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	entity_handle = EntityHealthTrigger_watched(object);
	f0 = GameObjectHandleGetMaxHitPoints(entity_handle);
	stack = Entity_hit_points(entity_2);
	stack_8 = float_to_bits((float)f0);
	if (EntityHealthTrigger_below(object) == 0u)
	{
		if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) < stack))
		{
			if (watched_gone == 0u)
			{
				if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
					TriggerFlagClear(object);
				TriggerStateReply_state(data) = Trigger_state(object);
				return;
			}
		}
	}
	else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(object) * x87_float(stack_8)) * 0.01f) > stack))
	{
		if (watched_gone == 0u)
		{
			if ((((uint8_t)Trigger_state(object)) & 2u) != 0u)
				TriggerFlagClear(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
		{
			TriggerFlagSet(object);
			TriggerStateReply_state(data) = Trigger_state(object);
			return;
		}
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	if ((((uint8_t)Trigger_state(object)) & 2u) == 0u)
	{
		TriggerFlagSet(object);
		TriggerStateReply_state(data) = Trigger_state(object);
		return;
	}
	TriggerStateReply_state(data) = Trigger_state(object);
}

/* The EntityHealthTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityHealthTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entity_health_trigger = 0, game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			EntityHealthTrigger_CheckCondition(object, data);
			return 1u;
		}
		if (id == 0xF009u)
		{
			EntityHealthTriggerMatchCondition(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	entity_health_trigger = object;
	handle_2 = handle;
	EntityHealthTriggerStateInit(data, entity_health_trigger, game_object_entry, handle_2);
	return 1u;
}

/* Reads an object of the EntityHealthTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EntityHealthTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t entity_health_trigger = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, percent = 0, version_2 = 0, watched = 0, watched_object = 0;
	uint32_t object_handle_2 = 0;
	float stack = 0;
	double f0 = 0, max_hit_points = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle == 0u)
		return object_handle;
	if (object_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle, &object, &ignored, &ignored_2);
		entity_health_trigger = object;
	}
	else
		entity_health_trigger = GameObjectLastObject;
	percent = entity_health_trigger + 0x44u;
	vcFileReadU32(file_2, percent);
	vcFileReadU32(file_2, entity_health_trigger + 0x48u);
	GameObjectLoad(file_2, &watched, &ignored_2);
	EntityHealthTrigger_watched(entity_health_trigger) = watched;
	if ((int32_t)version_2 >= 1)
		return object_handle_2;
	if ((watched & 0x7C0000u) != 0x80000u)
	{
		MEM32(percent) = 0u;
		return object_handle_2;
	}
	if (watched != GameObjectLastHandle)
		GameObjectFromHandle(watched, &watched_object, &ignored, &ignored_2);
	else
		watched_object = GameObjectLastObject;
	if (watched_object == 0u)
	{
		MEM32(percent) = 0u;
		return object_handle_2;
	}
	max_hit_points = GameObjectHandleGetMaxHitPoints(EntityHealthTrigger_watched(entity_health_trigger));
	stack = (float)max_hit_points;
	if (max_hit_points > 0.0f)
	{
		f0 = (double)(int32_t)MEM32(percent);
		if (stack > f0)
		{
			MEM32(percent) = x87_ftol(x87_round(x87_round(f0 / stack) * 1e+02));
			return object_handle_2;
		}
	}
	MEM32(percent) = 0x32u;
	return object_handle_2;
}

/* Registers the EntityHealthTrigger type (Trigger 6), named "Entity Health": fills its GameObjectType
   and stores it in its family. */
void EntityHealthTrigger_Register(uint32_t family)
{
	GameObjectType_size(EntityHealthTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(EntityHealthTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(EntityHealthTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(EntityHealthTriggerType_VA) = EntityHealthTrigger_StateMachine_VA;
	GameObjectType_load(EntityHealthTriggerType_VA) = EntityHealthTrigger_Load_VA;
	GameObjectType_collect(EntityHealthTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(EntityHealthTriggerType_VA) = 1u;
	GameObjectType_flags(EntityHealthTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[6] = EntityHealthTriggerType_VA;
}

/* Starts a SpawnStateTrigger: TriggerInitialize, the name "Spawn State", no spawn group (+0x40), mode 1
   (+0x48), count 0 (+0x44). */
void SpawnStateTriggerInitialize(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t handle_2 = 0, spawn_state_trigger = 0, trigger_start = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		trigger_start = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, trigger_start);
		spawn_state_trigger = trigger;
		MEM32(Trigger_name_VA(spawn_state_trigger)) = MEM32(SpawnStateTriggerNameText_VA);
		MEM32(Trigger_name_VA(spawn_state_trigger) + 0x4u) = MEM32(SpawnStateTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(spawn_state_trigger) + 0x8u) = MEM32(SpawnStateTriggerNameText_VA + 0x8u);
		SpawnStateTrigger_spawn_group(trigger) = 0u;
		SpawnStateTrigger_condition(trigger) = 1;
		SpawnStateTrigger_count(trigger) = 0;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* The SpawnStateTrigger's update (message 8000): when its spawn group node (+0x40, a node of class 0xF)
   is in the state its mode (+0x48) asks, sets the trigger's flag (TriggerFlagSet), else clears it. Mode
   0 the group's path is done, 1 it has spawned and none of its children is active, 2 it has spawned, 3
   at most the count at +0x44 of its children are active. */
void SpawnStateTriggerUpdate(uint32_t data, uint32_t spawn_trigger)
{
	uint32_t alive_count = 0, condition = 0, node_state = 0, none_alive = 0, own_part = 0, own_part_2 = 0, spawn_group = 0, spawned_all = 0;

	TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
	spawn_group = SpawnStateTrigger_spawn_group(spawn_trigger);
	if (spawn_group == 0u || (spawn_group & 0x3F800u) != 0x7800u)
	{
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	}
	condition = SpawnStateTrigger_condition(spawn_trigger);
	if (condition > 3u)
	{
		if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
			TriggerFlagClear(spawn_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	}
	switch (condition)
	{
	case 0:
		own_part = NodeGetOwnPart(spawn_group);
		own_part_2 = own_part;
		node_state = NodeGetState(SpawnStateTrigger_spawn_group(spawn_trigger));
		if (node_state == 1u || (int32_t)MEM32(own_part_2 + 0x350u) > 0)
		{
			TriggerFlagSet(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
			TriggerFlagClear(spawn_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	case 2:
		spawned_all = SpawnGroupNodeHasSpawnedAll(spawn_group);
		if (spawned_all != 0u)
		{
			TriggerFlagSet(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
			TriggerFlagClear(spawn_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	case 1:
		spawned_all = SpawnGroupNodeHasSpawnedAll(spawn_group);
		if (spawned_all == 0u)
		{
			if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
				TriggerFlagClear(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		none_alive = SpawnGroupNodeHasNoneAlive(SpawnStateTrigger_spawn_group(spawn_trigger));
		if (none_alive != 0u)
		{
			TriggerFlagSet(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
			TriggerFlagClear(spawn_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	case 3:
		spawned_all = SpawnGroupNodeHasSpawnedAll(spawn_group);
		if (spawned_all == 0u)
		{
			if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
				TriggerFlagClear(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		alive_count = SpawnGroupNodeCountAlive(SpawnStateTrigger_spawn_group(spawn_trigger));
		if ((int32_t)alive_count <= SpawnStateTrigger_count(spawn_trigger))
		{
			TriggerFlagSet(spawn_trigger);
			TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((((uint8_t)Trigger_state(spawn_trigger)) & 2u) != 0u)
			TriggerFlagClear(spawn_trigger);
		TriggerStateReply_state(data) = Trigger_state(spawn_trigger);
		return;
	}
}

/* The SpawnStateTrigger's state machine, for messages of class 0x7FFF: creation (0xFFF9) runs
   SpawnStateTriggerInitialize, the update message 0x1F40 runs SpawnStateTriggerUpdate, destruction
   (0xFFFA) runs TriggerDestroyTree, and 0xFFFF and 0xFFFE are answered 1 with nothing done; any other
   message answers 0. */
uint32_t SpawnStateTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, spawn_state_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			SpawnStateTriggerUpdate(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	spawn_state_trigger = object;
	SpawnStateTriggerInitialize(data, spawn_state_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads a SpawnStateTrigger from a level: the trigger's own record, its mode (+0x48), the spawn group
   node it watches (+0x40) and, from version 1, the count of the mode that compares one (+0x44). Hands
   back its handle. */
uint32_t SpawnStateTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, spawn_state_trigger = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		spawn_state_trigger = object;
	}
	else
		spawn_state_trigger = GameObjectLastObject;
	vcFileReadU32(file_2, spawn_state_trigger + 0x48u);
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(spawn_state_trigger + 0x40u) = object_handle;
	if ((int32_t)version_2 > 0)
		vcFileReadU32(file_2, spawn_state_trigger + 0x44u);
	return object_handle_2;
}

/* Registers the SpawnStateTrigger type (Trigger 5), named "Spawn State": fills its GameObjectType and
   stores it in its family. */
void SpawnStateTrigger_Register(uint32_t family)
{
	GameObjectType_size(SpawnStateTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(SpawnStateTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SpawnStateTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SpawnStateTriggerType_VA) = SpawnStateTrigger_StateMachine_VA;
	GameObjectType_load(SpawnStateTriggerType_VA) = SpawnStateTrigger_Load_VA;
	GameObjectType_collect(SpawnStateTriggerType_VA) = TriggerCollectWithWatchedNode_VA;
	GameObjectType_version(SpawnStateTriggerType_VA) = 1u;
	GameObjectType_flags(SpawnStateTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[5] = SpawnStateTriggerType_VA;
}

/* Initializes an OnTimeTrigger object by calling the base constructor, setting its vtable and clearing
   its object handle, time and flag fields. */
void OnTimeTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		MEM32(Trigger_name_VA(trigger)) = MEM32(OnTimeTriggerNameText_VA);
		MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(OnTimeTriggerNameText_VA + 0x4u);
		OnTimeTrigger_timer(trigger) = 0;
		OnTimeTrigger_time(trigger) = 0;
		OnTimeTrigger_at_least(trigger) = 1u;
		OnTimeTrigger_component_timer(trigger) = 0u;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Updates an OnTimeTrigger by resolving its target object, comparing its time against the object's value
   and calling the trigger state transition functions. */
void OnTimeTrigger_Update(uint32_t data, uint32_t trigger)
{
	uint32_t at_least = 0, component = 0, ignored = 0, ignored_2 = 0, mission_timer = 0, object_group_component_handle = 0, owner = 0, timer_slot = 0;

	timer_slot = OnTimeTrigger_timer(trigger);
	TriggerStateReply_state(data) = Trigger_state(trigger);
	if (OnTimeTrigger_component_timer(trigger) != 0u)
	{
		owner = Trigger_owner(trigger);
		if ((owner & 0x7C0000u) != 0x1C0000u)
		{
			object_group_component_handle = TriggerFindComponent(owner);
			if (object_group_component_handle != GameObjectLastHandle)
			{
				object_group_component_handle = TriggerFindComponent(Trigger_owner(trigger));
				GameObjectFromHandle(object_group_component_handle, &component, &ignored, &ignored_2);
			}
			else
				component = GameObjectLastObject;
		}
		else if (owner != GameObjectLastHandle)
			GameObjectFromHandle(owner, &component, &ignored, &ignored_2);
		else
			component = GameObjectLastObject;
		if (component != 0u)
			timer_slot = MEM32(component + OnTimeTrigger_timer(trigger) * 4u + 0xA04u);
	}
	mission_timer = TimerGet(timer_slot);
	if (mission_timer == 0u || MissionTimer_running(mission_timer) == 0u)
	{
		TriggerFlagClear(trigger);
		return;
	}
	at_least = OnTimeTrigger_at_least(trigger);
	if (at_least == 0u)
	{
		if (OnTimeTrigger_time(trigger) < MissionTimer_value(mission_timer))
		{
			TriggerFlagClear(trigger);
			return;
		}
		TriggerFlagSet(trigger);
		return;
	}
	if (OnTimeTrigger_time(trigger) <= MissionTimer_value(mission_timer))
	{
		TriggerFlagSet(trigger);
		return;
	}
	if (at_least != 0u)
	{
		TriggerFlagClear(trigger);
		return;
	}
	if (OnTimeTrigger_time(trigger) < MissionTimer_value(mission_timer))
	{
		TriggerFlagClear(trigger);
		return;
	}
	TriggerFlagSet(trigger);
}

/* The OnTimeTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnTimeTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, on_time_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			OnTimeTrigger_Update(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	on_time_trigger = object;
	OnTimeTrigger_Init(data, on_time_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the OnTimeTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnTimeTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, on_time_trigger = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 == GameObjectLastHandle)
	{
		on_time_trigger = GameObjectLastObject;
		vcFileReadU32(file_2, on_time_trigger + 0x40u);
		vcFileReadU32(file_2, on_time_trigger + 0x44u);
		vcFileReadU32(file_2, on_time_trigger + 0x48u);
		if ((int32_t)version_2 < 1)
		{
			MEM32(on_time_trigger + 0x4Cu) = 0u;
			return object_handle_2;
		}
		vcFileReadU32(file_2, on_time_trigger + 0x4Cu);
		return object_handle_2;
	}
	GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
	on_time_trigger = object;
	vcFileReadU32(file_2, on_time_trigger + 0x40u);
	vcFileReadU32(file_2, on_time_trigger + 0x44u);
	vcFileReadU32(file_2, on_time_trigger + 0x48u);
	if ((int32_t)version_2 < 1)
	{
		MEM32(on_time_trigger + 0x4Cu) = 0u;
		return object_handle_2;
	}
	vcFileReadU32(file_2, on_time_trigger + 0x4Cu);
	return object_handle_2;
}

/* Registers the OnTimeTrigger type (Trigger 4), named "On Time": fills its GameObjectType and stores it
   in its family. */
void OnTimeTrigger_Register(uint32_t family)
{
	GameObjectType_size(OnTimeTriggerType_VA) = 0x50u;
	GameObjectType_startup(OnTimeTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(OnTimeTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(OnTimeTriggerType_VA) = OnTimeTrigger_StateMachine_VA;
	GameObjectType_load(OnTimeTriggerType_VA) = OnTimeTrigger_Load_VA;
	GameObjectType_collect(OnTimeTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(OnTimeTriggerType_VA) = 1u;
	GameObjectType_flags(OnTimeTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[4] = OnTimeTriggerType_VA;
}

/* Initializes an ObjectiveStateTrigger object by calling the base constructor, setting its vtable and
   clearing its objective state fields. */
void ObjectiveStateTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, objective_state_trigger = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		TriggerInitialize(handle_2, trigger, data_2);
		objective_state_trigger = trigger;
		MEM32(Trigger_name_VA(objective_state_trigger)) = MEM32(ObjectiveStateTriggerNameText_VA);
		MEM32(Trigger_name_VA(objective_state_trigger) + 0x4u) = MEM32(ObjectiveStateTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(objective_state_trigger) + 0x8u) = MEM32(ObjectiveStateTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(objective_state_trigger) + 0xCu) = MEM32(ObjectiveStateTriggerNameText_VA + 0xCu);
		ObjectiveStateTrigger_objective(trigger) = 0;
		ObjectiveStateTrigger_succeeded(trigger) = 1u;
		ObjectiveStateTrigger_state(trigger) = 0;
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Updates an ObjectiveStateTrigger by checking the objective state from ObjectiveGetEntry and calling
   the trigger state transition functions. */
void ObjectiveStateTrigger_Update(uint32_t data, uint32_t trigger)
{
	uint32_t objective_2 = 0, state = 0;
	uint32_t trigger_2 = 0;

	TriggerStateReply_state(data) = Trigger_state(trigger);
	objective_2 = ObjectiveGetEntry(ObjectiveStateTrigger_objective(trigger));
	state = ObjectiveStateTrigger_state(trigger);
	if (state != 2u)
	{
		if (Objective_has_result(objective_2) != 0u && ((state == 0u && (uint32_t)Objective_result(objective_2) != 0u) || (state == 1u && (uint32_t)Objective_result(objective_2) == 0u)))
		{
			TriggerFlagSet(trigger);
			TriggerStateReply_state(data) = Trigger_state(trigger);
			return;
		}
		trigger_2 = trigger;
		TriggerFlagClear(trigger_2);
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	trigger_2 = trigger;
	if (Objective_has_result(objective_2) != 0u)
	{
		TriggerFlagClear(trigger_2);
		TriggerStateReply_state(data) = Trigger_state(trigger);
		return;
	}
	TriggerFlagSet(trigger_2);
	TriggerStateReply_state(data) = Trigger_state(trigger);
}

/* The ObjectiveStateTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectiveStateTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, objective_state_trigger = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x1F40u)
		{
			ObjectiveStateTrigger_Update(data, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		TriggerDestroyTree(handle);
		return 1u;
	}
	objective_state_trigger = object;
	ObjectiveStateTrigger_Init(data, objective_state_trigger, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the ObjectiveStateTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectiveStateTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t zero = 0;
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, objective_state_trigger = 0, succeeded = 0;
	uint32_t version_2 = 0;

	version_2 = version;
	file_2 = file;
	object_handle = BooleanTrigger_Load(file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 == GameObjectLastHandle)
	{
		objective_state_trigger = GameObjectLastObject;
		vcFileReadU32(file_2, objective_state_trigger + 0x40u);
		succeeded = objective_state_trigger + 0x44u;
		vcFileReadU32(file_2, succeeded);
		if ((int32_t)version_2 < 1)
		{
			zero = MEM32(succeeded) == 0u;
			MEM32(objective_state_trigger + 0x48u) = zero;
			return object_handle_2;
		}
		vcFileReadU32(file_2, objective_state_trigger + 0x48u);
		return object_handle_2;
	}
	GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
	objective_state_trigger = object;
	vcFileReadU32(file_2, objective_state_trigger + 0x40u);
	succeeded = objective_state_trigger + 0x44u;
	vcFileReadU32(file_2, succeeded);
	if ((int32_t)version_2 < 1)
	{
		zero = MEM32(succeeded) == 0u;
		MEM32(objective_state_trigger + 0x48u) = zero;
		return object_handle_2;
	}
	vcFileReadU32(file_2, objective_state_trigger + 0x48u);
	return object_handle_2;
}

/* Registers the ObjectiveStateTrigger type (Trigger 2), named "Objective State": fills its
   GameObjectType and stores it in its family. */
void ObjectiveStateTrigger_Register(uint32_t family)
{
	GameObjectType_size(ObjectiveStateTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(ObjectiveStateTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ObjectiveStateTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ObjectiveStateTriggerType_VA) = ObjectiveStateTrigger_StateMachine_VA;
	GameObjectType_load(ObjectiveStateTriggerType_VA) = ObjectiveStateTrigger_Load_VA;
	GameObjectType_collect(ObjectiveStateTriggerType_VA) = Trigger_Collect_VA;
	GameObjectType_version(ObjectiveStateTriggerType_VA) = 1u;
	GameObjectType_flags(ObjectiveStateTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[2] = ObjectiveStateTriggerType_VA;
}

/* Updates a BooleanANDTrigger by walking its child list, sending GameObjectSendMessage and calling the
   trigger state transition functions based on the children's flag bits. */
void BooleanANDTrigger_Update(uint32_t trigger_handle, uint32_t game_object_entry, uint32_t trigger, uint32_t data, uint32_t time, uint32_t sender)
{
	uint8_t child_state_bits = 0, flags = 0;
	uint32_t answered = 0, frame = 0, ignored = 0, ignored_2 = 0, trigger_2 = 0, trigger_3 = 0, trigger_handle_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	MEM32(frame) = game_object_entry;
	MEM32(frame + 4u) = trigger;
	MEM32(frame + 8u) = data;
	MEM32(frame + 0xCu) = time;
	MEM32(frame + 0x10u) = sender;
	trigger_2 = MEM32(frame + 4u);
	trigger_handle_2 = Trigger_first_listed(trigger_2);
	if (trigger_handle_2 == 0u)
	{
		MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
		g_esp = g_esp + 0x14u;
		return;
	}
	for (;;)
	{
		MEM32(frame + 4u) = 0u;
		GameObjectSendMessage(0x1F40u, trigger_handle, trigger_handle_2, frame + 4u, 4u, 0u, &answered, &ignored, &ignored_2);
		if (answered != 0u)
		{
			if (trigger_handle_2 != GameObjectLastHandle)
				GameObjectFromHandle(trigger_handle_2, &trigger_3, &ignored, &ignored_2);
			else
				trigger_3 = GameObjectLastObject;
			flags = (uint8_t)Trigger_flags(trigger_3);
			child_state_bits = MEM8(frame + 4u);
			if ((flags & 2u) == 0u)
			{
				if ((child_state_bits & 2u) == 0u)
					break;
			}
			else if ((child_state_bits & 2u) != 0u)
				break;
		}
		if (trigger_handle_2 != GameObjectLastHandle)
			GameObjectFromHandle(trigger_handle_2, &trigger_3, &ignored, &ignored_2);
		else
			trigger_3 = GameObjectLastObject;
		trigger_handle_2 = Trigger_next_listed(trigger_3);
		if (trigger_handle_2 == 0u)
		{
			TriggerFlagSet(trigger_2);
			MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
			g_esp = g_esp + 0x14u;
			return;
		}
	}
	TriggerFlagClear(trigger_2);
	MEM32(MEM32(frame + 8u)) = Trigger_state(trigger_2);
	g_esp = g_esp + 0x14u;
}

/* The BooleanANDTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BooleanANDTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_3 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0, trigger = 0;

	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x1F40u)
		{
			if (id != 0xFFFAu)
				return 0u;
			TriggerDestroyTree(handle);
			return 1u;
		}
		data_3 = data;
		BooleanANDTrigger_Update(handle, game_object_entry, object, data_3, time, sender);
		return 1u;
	}
	trigger = object;
	TriggerInitialize(handle, trigger, data);
	MEM32(Trigger_name_VA(trigger)) = MEM32(BooleanANDTriggerNameText_VA);
	MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(BooleanANDTriggerNameText_VA + 0x4u);
	MEM32(Trigger_name_VA(trigger) + 0x8u) = MEM32(BooleanANDTriggerNameText_VA + 0x8u);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the BooleanANDTrigger type (Trigger 0), named "Boolean AND": fills its GameObjectType and
   stores it in its family. */
void BooleanANDTrigger_Register(uint32_t family)
{
	GameObjectType_version(BooleanANDTriggerType_VA) = 0u;
	GameObjectType_flags(BooleanANDTriggerType_VA) = 0u;
	GameObjectType_size(BooleanANDTriggerType_VA) = 0x40u;
	GameObjectType_startup(BooleanANDTriggerType_VA) = DoNothing_VA;
	GameObjectType_shutdown(BooleanANDTriggerType_VA) = DoNothing_VA;
	GameObjectType_state_machine(BooleanANDTriggerType_VA) = BooleanANDTrigger_StateMachine_VA;
	GameObjectType_load(BooleanANDTriggerType_VA) = BooleanTrigger_Load_VA;
	GameObjectType_collect(BooleanANDTriggerType_VA) = Trigger_Collect_VA;
	GameObjectFamily_types(family)[0] = BooleanANDTriggerType_VA;
}

void PlayerProximityTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerProximityTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerProximityTriggerInit_entry(void)
{
	PlayerProximityTriggerInit(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerProximityTriggerUpdate_entry(void)
{
	PlayerProximityTriggerUpdate(g_esi, ARG32(2));
	g_esp += 4u;
}

void PlayerProximityTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerProximityTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerProximityTrigger_Register_entry(void)
{
	PlayerProximityTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void EntityProximityTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityProximityTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TriggerCollectWithWatchedNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TriggerCollectWithWatchedNode(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityProximityTrigger_Init_entry(void)
{
	EntityProximityTrigger_Init(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EntityProximityTriggerUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EntityProximityTriggerUpdate(g_esi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityProximityTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityProximityTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityProximityTrigger_Register_entry(void)
{
	EntityProximityTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void OnWeaponHitTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnWeaponHitTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnWeaponHitTrigger_StateMachineTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnWeaponHitTrigger_StateMachineTail(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnWeaponHitTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnWeaponHitTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnWeaponHitTrigger_Register_entry(void)
{
	g_eax = OnWeaponHitTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void TriggerFamilyRegister_entry(void)
{
	TriggerFamilyRegister();
	g_esp += 4u;
}

void TriggerFamilyShutdown_entry(void)
{
	TriggerFamilyShutdown();
	g_esp += 4u;
}

void TriggerInitialize_entry(void)
{
	TriggerInitialize(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TriggerSetOwner_entry(void)
{
	TriggerSetOwner(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TriggerFlagSet_entry(void)
{
	TriggerFlagSet(ARG32(1));
	g_esp += 4u;
}

void TriggerFlagClear_entry(void)
{
	TriggerFlagClear(ARG32(1));
	g_esp += 4u;
}

void BooleanTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BooleanTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Trigger_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Trigger_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TriggerDestroyTree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TriggerDestroyTree(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TriggerReplaceStoredHandles_entry(void)
{
	TriggerReplaceStoredHandles(g_eax, g_edx);
	g_esp += 4u;
}

void TriggerInitializeTargetHandles_entry(void)
{
	TriggerInitializeTargetHandles(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void HasLOSTriggerEvaluate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HasLOSTriggerEvaluate(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HasLOSTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HasLOSTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HasLOSTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HasLOSTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HasLOSTrigger_Register_entry(void)
{
	HasLOSTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void OnRandomValueTriggerInit_entry(void)
{
	OnRandomValueTriggerInit(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void OnRandomValueTriggerEvaluate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OnRandomValueTriggerEvaluate(g_ecx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnRandomValueTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnRandomValueTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnRandomValueTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnRandomValueTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnRandomValueTrigger_Register_entry(void)
{
	OnRandomValueTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void EntityToEntityProximityTriggerInit_entry(void)
{
	EntityToEntityProximityTriggerInit(g_eax, g_ebx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EntityToEntityProximityTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityToEntityProximityTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityToEntityProximityTrigger_CheckProximity_entry(void)
{
	EntityToEntityProximityTrigger_CheckProximity(g_ecx, ARG32(2));
	g_esp += 4u;
}

void EntityToEntityProximityTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityToEntityProximityTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityToEntityProximityTrigger_Register_entry(void)
{
	EntityToEntityProximityTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void OnAITargetTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnAITargetTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnAITargetTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnAITargetTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnAITargetTrigger_Register_entry(void)
{
	OnAITargetTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void KeyValCompareTriggerConstruct_entry(void)
{
	KeyValCompareTriggerConstruct(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void KeyValCompareTriggerUpdate_entry(void)
{
	KeyValCompareTriggerUpdate(g_esi, ARG32(2));
	g_esp += 4u;
}

void KeyValCompareTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = KeyValCompareTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KeyValCompareTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = KeyValCompareTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KeyValCompareTrigger_Register_entry(void)
{
	KeyValCompareTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void SpawnLevelQuotaTriggerConstruct_entry(void)
{
	SpawnLevelQuotaTriggerConstruct(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SpawnLevelQuotaTriggerUpdate_entry(void)
{
	SpawnLevelQuotaTriggerUpdate(ARG32(2), ARG32(3));
	g_esp += 4u;
}

void SpawnLevelQuotaTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnLevelQuotaTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnLevelQuotaTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnLevelQuotaTrigger_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnLevelQuotaTrigger_Register_entry(void)
{
	SpawnLevelQuotaTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void ItemHeldTriggerConstruct_entry(void)
{
	ItemHeldTriggerConstruct(g_eax, g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void ItemHeldTriggerUpdate_entry(void)
{
	ItemHeldTriggerUpdate(g_edi, ARG32(2));
	g_esp += 4u;
}

void ItemHeldTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemHeldTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemHeldTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldTrigger_Register_entry(void)
{
	ItemHeldTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void BooleanORTriggerStateInit_entry(void)
{
	BooleanORTriggerStateInit(g_eax, g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void BooleanORTriggerStateEvaluate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BooleanORTriggerStateEvaluate(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanORTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BooleanORTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanORTrigger_Register_entry(void)
{
	BooleanORTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void EntityHealthTriggerMatchCondition_entry(void)
{
	EntityHealthTriggerMatchCondition(g_edx, g_esi);
	g_esp += 4u;
}

void EntityHealthTriggerStateInit_entry(void)
{
	EntityHealthTriggerStateInit(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EntityHealthTrigger_CheckCondition_entry(void)
{
	EntityHealthTrigger_CheckCondition(g_esi, ARG32(2));
	g_esp += 4u;
}

void EntityHealthTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityHealthTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityHealthTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityHealthTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityHealthTrigger_Register_entry(void)
{
	EntityHealthTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void SpawnStateTriggerInitialize_entry(void)
{
	SpawnStateTriggerInitialize(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SpawnStateTriggerUpdate_entry(void)
{
	SpawnStateTriggerUpdate(g_ebx, g_esi);
	g_esp += 4u;
}

void SpawnStateTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnStateTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnStateTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnStateTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnStateTrigger_Register_entry(void)
{
	SpawnStateTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void OnTimeTrigger_Init_entry(void)
{
	OnTimeTrigger_Init(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void OnTimeTrigger_Update_entry(void)
{
	OnTimeTrigger_Update(g_ecx, g_esi);
	g_esp += 4u;
}

void OnTimeTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnTimeTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnTimeTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OnTimeTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OnTimeTrigger_Register_entry(void)
{
	OnTimeTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void ObjectiveStateTrigger_Init_entry(void)
{
	ObjectiveStateTrigger_Init(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectiveStateTrigger_Update_entry(void)
{
	ObjectiveStateTrigger_Update(g_ebx, g_esi);
	g_esp += 4u;
}

void ObjectiveStateTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectiveStateTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectiveStateTrigger_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectiveStateTrigger_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectiveStateTrigger_Register_entry(void)
{
	ObjectiveStateTrigger_Register(ARG32(0));
	g_esp += 4u;
}

void BooleanANDTrigger_Update_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BooleanANDTrigger_Update(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanANDTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BooleanANDTrigger_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanANDTrigger_Register_entry(void)
{
	BooleanANDTrigger_Register(ARG32(0));
	g_esp += 4u;
}
