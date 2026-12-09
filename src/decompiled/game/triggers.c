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
	uint32_t box = 0, buffer = 0, count = 0, eax = 0, ebp = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, to = 0, trigger_file = 0, version_2 = 0;
	uint32_t saved_ebp = 0;
	double f0 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebp = eax;
	saved_ebp = ebp;
	if (ebp == 0u)
		return eax;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	count = 1u;
	buffer = esi + 0x40u;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	to = esi + 0x4Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0002BC41u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 >= 1)
	{
		to = esi + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0002BC57u, 2, file, to);
		ignored_2 = g_edx;
		if ((int32_t)version_2 < 2)
		{
			eax = ebp;
			return eax;
		}
		to = esi + 0x54u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0002BC69u, 2, file, to);
		ignored_2 = g_edx;
		if ((int32_t)version_2 >= 3)
		{
			to = esi + 0x58u;
			file = file_2;
			x86_call(vcFileReadU32_entry, 0x0002BC7Bu, 2, file, to);
			ignored_2 = g_edx;
			ebp = esi + 0x5Cu;
			box = ebp;
			file = file_2;
			FileReadBox(file, box);
			f0 = x87_round(FLOAT_AT(esi + 0x68u) + FLOAT_AT(ebp));
			ebp = saved_ebp;
			MEMF(esi + 0x7Cu) = (float)x87_round(f0 * 0.5);
			MEMF(esi + 0x80u) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x6Cu) + FLOAT_AT(esi + 0x60u)) * 0.5);
			MEMF(esi + 0x84u) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x70u) + FLOAT_AT(esi + 0x64u)) * 0.5);
		}
		if ((int32_t)version_2 >= 4)
		{
			to = esi + 0x74u;
			file = file_2;
			x86_call(vcFileReadU32_entry, 0x0002BCCEu, 2, file, to);
			ignored_2 = g_edx;
			to = esi + 0x78u;
			file = file_2;
			x86_call(vcFileReadU32_entry, 0x0002BCD8u, 2, file, to);
			ignored_2 = g_edx;
		}
	}
	eax = ebp;
	return eax;
}

/* Initializes a PlayerProximityTrigger by calling TriggerInitialize, copying globals 0x18F8F0?0x18F900
   into the object, and setting its position, radius (125.0), angle (-1.0), flags and bounding-box
   fields. */
void PlayerProximityTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, edi = 0, handle_2 = 0, handle_3 = 0, player_proximity_trigger = 0, player_proximity_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	edi = 0u;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		player_proximity_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, player_proximity_trigger, data_2);
		player_proximity_trigger_2 = trigger;
		MEM32(Trigger_name_VA(player_proximity_trigger_2)) = MEM32(PlayerProximityTriggerNameText_VA);
		MEM32(Trigger_name_VA(player_proximity_trigger_2) + 0x4u) = MEM32(PlayerProximityTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(player_proximity_trigger_2) + 0x8u) = MEM32(PlayerProximityTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(player_proximity_trigger_2) + 0xCu) = MEM32(PlayerProximityTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(player_proximity_trigger_2) + 0x10u) = MEM8(PlayerProximityTriggerNameText_VA + 0x10u);
		PlayerProximityTrigger_point_BITS(trigger)[0] = edi;
		PlayerProximityTrigger_point_BITS(trigger)[1] = edi;
		PlayerProximityTrigger_point_BITS(trigger)[2] = edi;
		PlayerProximityTrigger_radius_BITS(trigger) = 0x42FA0000u;
		PlayerProximityTrigger_cone_angle_BITS(trigger) = 0xBF800000u;
		PlayerProximityTrigger_flat(trigger) = 1u;
		PlayerProximityTrigger_use_box(trigger) = edi;
		PlayerProximityTrigger_box_min_BITS(trigger)[0] = 0x7F7FFFFFu;
		PlayerProximityTrigger_box_min_BITS(trigger)[1] = 0x7F7FFFFFu;
		PlayerProximityTrigger_box_min_BITS(trigger)[2] = 0x7F7FFFFFu;
		PlayerProximityTrigger_box_max_BITS(trigger)[0] = 0xFF7FFFFFu;
		PlayerProximityTrigger_box_max_BITS(trigger)[1] = 0xFF7FFFFFu;
		PlayerProximityTrigger_box_max_BITS(trigger)[2] = 0xFF7FFFFFu;
		PlayerProximityTrigger_box_heading_BITS(trigger) = edi;
		PlayerProximityTrigger_box_pitch_BITS(trigger) = edi;
		PlayerProximityTrigger_box_center_BITS(trigger)[0] = edi;
		PlayerProximityTrigger_box_center_BITS(trigger)[1] = edi;
		PlayerProximityTrigger_box_center_BITS(trigger)[2] = edi;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Checks whether the player is inside the trigger's radius, angle and bounds using Players(0),
   GameObjectFromHandle, VectorSubtract and VectorNormalize, then calls TriggerFlagSet or
   TriggerFlagClear to change state. */
void PlayerProximityTriggerUpdate(uint32_t ebx, uint32_t ebp, uint32_t trigger, uint32_t data)
{
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, player_proximity_trigger = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_68 = 0, stack_6C = 0, saved_data = 0;
	double box_heading = 0, f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, radius = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x60u;
	saved_data = data;
	MEM32(data) = Trigger_state(trigger);
	player_handle = Players(0);
	if (player_handle == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	player_handle_2 = player_handle;
	ObjectHandleIsAlive(player_handle_2, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	player_handle_3 = Players(0);
	edx = GameObjectLastHandle;
	if (player_handle_3 != edx)
	{
		player_handle_2 = player_handle_3;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		player_handle_3 = Players(0);
		edx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		player = edi;
	}
	if (Player_entity_handle(player) != edx)
	{
		if (player_handle_3 != edx)
		{
			player_handle_2 = player_handle_3;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = edi;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		edi = entity;
	}
	if (edi == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if (PlayerProximityTrigger_use_box(trigger) == 0u)
	{
		edx = 1u;
		if ((1u & ((uint16_t)x87_status((double)PlayerProximityTrigger_cone_angle(trigger), 0.0f, 0u) >> 8)) == 0u)
		{
			b = edi + 8u;
			a_2 = trigger + 0x40u;
			out = g_esp + 0x30u;
			VectorSubtract(out, a_2, b);
			edx = MEM32(edi + 0x44u);
			eax = MEM32(edi + 0x50u);
			MEM32(g_esp + 0x24u) = MEM32(edi + 0x38u);
			ecx = g_esp + 0x30u;
			vector = ecx;
			MEM32(g_esp + 0x28u) = edx;
			MEM32(g_esp + 0x2Cu) = eax;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			if (PlayerProximityTrigger_flat(trigger) != 0u)
			{
				MEM32(g_esp + 0x34u) = 0u;
				MEM32(g_esp + 0x28u) = 0u;
			}
			b_2 = g_esp + 0x24u;
			a = g_esp + 0x30u;
			f0_2 = Vector3DotProduct(a, b_2);
			if (!(x87_round(57.29578f * x87_CIacos(0x2C08Cu, f0_2)) < (double)PlayerProximityTrigger_cone_angle(trigger)))
				edx = 0u;
			else
				edx = 1u;
		}
		stack_68 = edi + 8u;
		stack_6C = trigger + 0x40u;
		stack = g_esp + 0x18u;
		ebx_2 = stack_6C;
		ecx = stack_68;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		stack = g_esp + 0x18u;
		stack_68 = g_esp + 0x18u;
		ebx_2 = stack_68;
		ecx = stack;
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
		stack_6C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx)))));
		radius = (double)PlayerProximityTrigger_radius(trigger);
		if (!(x87_float(stack_6C) < x87_round(radius * radius)) || edx == 0u)
		{
			if ((MEM8(Trigger_state_VA(trigger)) & 2u) == 0u)
			{
				MEM32(saved_data) = Trigger_state(trigger);
				g_esp = g_esp + 0x60u;
				return;
			}
			player_proximity_trigger = trigger;
			TriggerFlagClear(player_proximity_trigger);
			MEM32(saved_data) = Trigger_state(trigger);
			g_esp = g_esp + 0x60u;
			return;
		}
		if ((MEM8(Trigger_state_VA(trigger)) & 2u) != 0u)
		{
			MEM32(saved_data) = Trigger_state(trigger);
			g_esp = g_esp + 0x60u;
			return;
		}
		player_proximity_trigger = trigger;
		TriggerFlagSet(player_proximity_trigger);
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if ((double)PlayerProximityTrigger_box_pitch(trigger) > 1.0 || (double)PlayerProximityTrigger_box_pitch(trigger) < -1.0 || (double)PlayerProximityTrigger_box_heading(trigger) > 1.0 || (double)PlayerProximityTrigger_box_heading(trigger) < -1.0)
	{
		f0 = x87_round((double)PlayerProximityTrigger_box_pitch(trigger) * -1.0);
		MEM32(g_esp + 0x3Cu) = 0x3F800000u;
		pitch = float_to_bits((float)f0);
		MEM32(g_esp + 0x40u) = 0u;
		box_heading = (double)PlayerProximityTrigger_box_heading(trigger);
		MEM32(g_esp + 0x44u) = 0u;
		MEM32(g_esp + 0x48u) = 0u;
		MEM32(g_esp + 0x4Cu) = 0x3F800000u;
		MEM32(g_esp + 0x50u) = 0u;
		heading = float_to_bits((float)x87_round(box_heading * -1.0));
		out = g_esp + 0x3Cu;
		MEM32(g_esp + 0x54u) = 0u;
		MEM32(g_esp + 0x58u) = 0u;
		MEM32(g_esp + 0x5Cu) = 0x3F800000u;
		MatrixSetHeadingPitch(out, heading, pitch, &ignored_3, &ignored);
		ebp_2 = trigger + 0x7Cu;
		stack_68 = ebp_2;
		stack = edi + 8u;
		stack_6C = g_esp + 0xCu;
		ebx_2 = stack;
		ecx = stack_68;
		eax = stack_6C;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		vector_2 = g_esp + 0xCu;
		matrix = g_esp + 0x3Cu;
		out = g_esp;
		Matrix3x3MultiplyVector(out, matrix, vector_2);
		stack_68 = ebp_2;
		stack_6C = g_esp;
		stack = g_esp;
		ebx_2 = stack_6C;
		ecx = stack_68;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
	}
	else
	{
		MEM32(g_esp) = MEM32(edi + 8u);
		MEM32(g_esp + 4u) = MEM32(edi + 0xCu);
		MEM32(g_esp + 8u) = MEM32(edi + 0x10u);
	}
	if (!(FLOAT_AT(g_esp) >= (double)PlayerProximityTrigger_box_min(trigger)[0]) || !(FLOAT_AT(g_esp + 4u) >= (double)PlayerProximityTrigger_box_min(trigger)[1]) || !(FLOAT_AT(g_esp + 8u) >= (double)PlayerProximityTrigger_box_min(trigger)[2]) || !(FLOAT_AT(g_esp) <= (double)PlayerProximityTrigger_box_max(trigger)[0]) || !(FLOAT_AT(g_esp + 4u) <= (double)PlayerProximityTrigger_box_max(trigger)[1]) || !(FLOAT_AT(g_esp + 8u) <= (double)PlayerProximityTrigger_box_max(trigger)[2]))
	{
		if ((MEM8(Trigger_state_VA(trigger)) & 2u) != 0u)
		{
			player_proximity_trigger = trigger;
			TriggerFlagClear(player_proximity_trigger);
		}
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	if ((MEM8(Trigger_state_VA(trigger)) & 2u) != 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		g_esp = g_esp + 0x60u;
		return;
	}
	player_proximity_trigger = trigger;
	TriggerFlagSet(player_proximity_trigger);
	MEM32(saved_data) = Trigger_state(trigger);
	g_esp = g_esp + 0x60u;
}

/* The PlayerProximityTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerProximityTrigger_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, player_proximity_trigger = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			player_proximity_trigger = object;
			data_3 = data;
			PlayerProximityTriggerUpdate(ebx, ebp, player_proximity_trigger, data_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	player_proximity_trigger = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	PlayerProximityTriggerInit(data_2, player_proximity_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Registers the PlayerProximityTrigger type (Trigger 1), named "Player Proximity": fills its
   GameObjectType and stores it in its family. */
void PlayerProximityTrigger_Register(uint32_t family)
{
	GameObjectType_size(PlayerProximityTriggerType_VA) = 0x88u;
	GameObjectType_startup(PlayerProximityTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(PlayerProximityTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(PlayerProximityTriggerType_VA) = 0x2C170u;
	GameObjectType_load(PlayerProximityTriggerType_VA) = 0x2BBE0u;
	GameObjectType_collect(PlayerProximityTriggerType_VA) = 0xD3330u;
	GameObjectType_version(PlayerProximityTriggerType_VA) = 4u;
	GameObjectType_flags(PlayerProximityTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[1] = PlayerProximityTriggerType_VA;
}

/* Reads an object of the EntityProximityTrigger type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t EntityProximityTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t box = 0, buffer = 0, count = 0, eax = 0, ebp = 0, entity = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, to = 0, trigger_file = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebp = eax;
	if (ebp == 0u)
		return eax;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	count = 1u;
	buffer = esi + 0x44u;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0002C2BBu, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 >= 1)
	{
		to = esi + 0x74u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0002C2CDu, 2, file, to);
		ignored_2 = g_edx;
		box = esi + 0x54u;
		file = file_2;
		FileReadBox(file, box);
	}
	if ((int32_t)version_2 >= 2)
	{
		to = esi + 0x6Cu;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0002C2E9u, 2, file, to);
		ignored_2 = g_edx;
		to = esi + 0x70u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0002C2F3u, 2, file, to);
		ignored_2 = g_edx;
		MEMF(esi + 0x78u) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x60u) + FLOAT_AT(esi + 0x54u)) * 0.5);
		MEMF(esi + 0x7Cu) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x64u) + FLOAT_AT(esi + 0x58u)) * 0.5);
		MEMF(esi + 0x80u) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x68u) + FLOAT_AT(esi + 0x5Cu)) * 0.5);
	}
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi + 0x40u) = eax;
	if ((int32_t)version_2 < 3 && eax != 0u && (eax & 0x7C0000u) != 0x2C0000u)
	{
		entity = eax;
		eax = PlayerStandInEntityNodeFindByEntity(entity);
		MEM32(esi + 0x40u) = eax;
	}
	eax = ebp;
	return eax;
}

/* Collects a trigger (Trigger_Collect) and the object whose handle is at +0x40 (GameObjectCollect), for
   the three triggers that watch one: EntityProximityTrigger, SpawnStateTrigger and
   SpawnLevelQuotaTrigger. */
uint32_t TriggerCollectWithWatchedNode(uint32_t trigger_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, object_handle = 0, trigger_handle_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	trigger_handle_2 = trigger_handle;
	if (trigger_handle_2 != GameObjectLastHandle)
	{
		handle = trigger_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	changed = esi;
	trigger_handle = trigger_handle_2;
	eax = Trigger_Collect(trigger_handle, changed);
	edi = eax;
	list = esi;
	object_handle = MEM32(ebx + 0x40u);
	eax = GameObjectCollect(object_handle, list);
	eax |= edi;
	return eax;
}

/* Initializes the proximity trigger by calling TriggerInitialize, copying defaults from 0x18F904, and
   setting its transform, bounding-box, and state fields. */
void EntityProximityTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, edi = 0, entity_proximity_trigger = 0, entity_proximity_trigger_2 = 0, handle_2 = 0, handle_3 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	edi = 0u;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		entity_proximity_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, entity_proximity_trigger, data_2);
		entity_proximity_trigger_2 = trigger;
		MEM32(Trigger_name_VA(entity_proximity_trigger_2)) = MEM32(EntityProximityTriggerNameText_VA);
		MEM32(Trigger_name_VA(entity_proximity_trigger_2) + 0x4u) = MEM32(EntityProximityTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(entity_proximity_trigger_2) + 0x8u) = MEM32(EntityProximityTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(entity_proximity_trigger_2) + 0xCu) = MEM32(EntityProximityTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(entity_proximity_trigger_2) + 0x10u) = MEM8(EntityProximityTriggerNameText_VA + 0x10u);
		EntityProximityTrigger_point_BITS(trigger)[0] = edi;
		EntityProximityTrigger_point_BITS(trigger)[1] = edi;
		EntityProximityTrigger_point_BITS(trigger)[2] = edi;
		EntityProximityTrigger_radius_BITS(trigger) = 0x42FA0000u;
		EntityProximityTrigger_watched(trigger) = edi;
		EntityProximityTrigger_use_box(trigger) = edi;
		EntityProximityTrigger_box_min_BITS(trigger)[0] = 0x7F7FFFFFu;
		EntityProximityTrigger_box_min_BITS(trigger)[1] = 0x7F7FFFFFu;
		EntityProximityTrigger_box_min_BITS(trigger)[2] = 0x7F7FFFFFu;
		EntityProximityTrigger_box_max_BITS(trigger)[0] = 0xFF7FFFFFu;
		EntityProximityTrigger_box_max_BITS(trigger)[1] = 0xFF7FFFFFu;
		EntityProximityTrigger_box_max_BITS(trigger)[2] = 0xFF7FFFFFu;
		EntityProximityTrigger_box_heading_BITS(trigger) = edi;
		EntityProximityTrigger_box_pitch_BITS(trigger) = edi;
		EntityProximityTrigger_box_center_BITS(trigger)[0] = edi;
		EntityProximityTrigger_box_center_BITS(trigger)[1] = edi;
		EntityProximityTrigger_box_center_BITS(trigger)[2] = edi;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Answers message 8000 for an EntityProximityTrigger: true while the watched node's object (or, with
   none, any live entity of side -1) is inside its sphere or its turned box, by TriggerFlagSet and
   TriggerFlagClear; it hands the trigger's state word back to who asked. */
void EntityProximityTriggerUpdate(uint32_t proximity_trigger, uint32_t data)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_proximity_trigger = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_handle = 0, out = 0, pitch = 0, point = 0, position = 0, radius = 0, vector = 0, vector_2 = 0, watched = 0;
	uint32_t saved_eax = 0, stack = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, stack_58 = 0, stack_5C = 0, stack_60 = 0, stack_64 = 0, saved_proximity_trigger = 0, saved_data = 0;
	uint32_t t7 = 0;
	double box_heading = 0, f0 = 0, f1 = 0, f2 = 0, radius_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x3Cu;
	saved_data = data;
	MEM32(data) = Trigger_state(proximity_trigger);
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
			MEM32(g_esp + 0x18u) = 0x3F800000u;
			MEM32(g_esp + 0x1Cu) = 0u;
			pitch = float_to_bits((float)f0);
			MEM32(g_esp + 0x20u) = 0u;
			box_heading = (double)EntityProximityTrigger_box_heading(proximity_trigger);
			MEM32(g_esp + 0x24u) = 0u;
			MEM32(g_esp + 0x28u) = 0x3F800000u;
			MEM32(g_esp + 0x2Cu) = 0u;
			MEM32(g_esp + 0x30u) = 0u;
			heading = float_to_bits((float)x87_round(box_heading * -1.0));
			out = g_esp + 0x18u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0x3F800000u;
			MatrixSetHeadingPitch(out, heading, pitch, &ignored, &ignored_2);
			stack_58 = proximity_trigger + 0x54u;
			stack_60 = proximity_trigger + 0x60u;
			ebx = stack_60;
			ecx = stack_58;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack_64 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		}
		eax = GameObjectFamilies(2);
		stack_58 = edi;
		if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)edi)
		{
			if ((MEM8(Trigger_state_VA(proximity_trigger)) & 2u) == 0u)
			{
				MEM32(saved_data) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			saved_proximity_trigger = proximity_trigger;
			entity_proximity_trigger = saved_proximity_trigger;
			TriggerFlagClear(entity_proximity_trigger);
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		stack_60 = 0x10u;
		do
		{
			edi = MEM32(stack_60 + eax);
			if (edi != 0u)
			{
				eax = MEM32(edi + 0x28u);
				ebp = 0u;
				saved_eax = eax;
				if ((int32_t)eax > 0)
				{
					for (;;)
					{
						eax = MEM32((MEM32(edi) + 0x1Cu) * ebp + MEM32(edi + 0x24u));
						if ((int32_t)(eax & 0x7F800000u) <= 0)
						{
							ebp++;
							if ((int32_t)saved_eax <= (int32_t)ebp)
								break;
							continue;
						}
						if (eax != GameObjectLastHandle)
						{
							handle = eax;
							GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
							ecx = eax;
						}
						else
							ecx = GameObjectLastObject;
						if (ecx == 0u || MEM32(ecx + 0x184u) != 0xFFFFFFFFu || !(FLOAT_AT(ecx + 0x174u) > 0.0f))
						{
							ebp++;
							if ((int32_t)saved_eax <= (int32_t)ebp)
								break;
							continue;
						}
						if (EntityProximityTrigger_use_box(proximity_trigger) != 0u)
						{
							if (!(x87_float(stack_64) > 0.0f))
							{
								MEM32(g_esp) = MEM32(ecx + 8u);
								MEM32(g_esp + 4u) = MEM32(ecx + 0xCu);
								MEM32(g_esp + 8u) = MEM32(ecx + 0x10u);
								if (!(FLOAT_AT(g_esp) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[0]) || !(FLOAT_AT(g_esp + 4u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[1]) || !(FLOAT_AT(g_esp + 8u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[2]) || !(FLOAT_AT(g_esp) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[0]) || !(FLOAT_AT(g_esp + 4u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[1]) || !(FLOAT_AT(g_esp + 8u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[2]))
								{
									ebp++;
									if ((int32_t)saved_eax <= (int32_t)ebp)
										break;
									continue;
								}
								stack_5C = 1u;
								break;
							}
							stack_50 = ecx + 8u;
							stack_54 = proximity_trigger + 0x78u;
							stack_4C = g_esp + 0xCu;
							ebx = stack_54;
							ecx = stack_50;
							eax = stack_4C;
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t1;
							stack_4C = g_esp + 0xCu;
							stack_50 = g_esp + 0xCu;
							ebx = stack_50;
							ecx = stack_4C;
							t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
							stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
							if (x87_round(x87_float(stack_64) * x87_float(stack_64)) > x87_float(stack))
							{
								vector = g_esp + 0xCu;
								matrix = g_esp + 0x18u;
								out = g_esp;
								Matrix3x3MultiplyVector(out, matrix, vector);
								if (FLOAT_AT(g_esp) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[0] && FLOAT_AT(g_esp + 4u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[1] && FLOAT_AT(g_esp + 8u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[2] && FLOAT_AT(g_esp) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[0] && FLOAT_AT(g_esp + 4u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[1] && FLOAT_AT(g_esp + 8u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[2])
								{
									stack_5C = 1u;
									break;
								}
							}
							ebp++;
							if ((int32_t)saved_eax <= (int32_t)ebp)
								break;
							continue;
						}
						stack_50 = ecx + 8u;
						stack_4C = proximity_trigger + 0x44u;
						stack_54 = g_esp;
						ebx = stack_4C;
						ecx = stack_50;
						eax = stack_54;
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t3;
						stack_4C = g_esp;
						stack_50 = g_esp;
						ebx = stack_50;
						ecx = stack_4C;
						t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
						stack_48 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
						radius_2 = (double)EntityProximityTrigger_radius(proximity_trigger);
						if (x87_float(stack_48) < x87_round(radius_2 * radius_2))
						{
							stack_5C = 1u;
							break;
						}
						ebp++;
						if ((int32_t)saved_eax <= (int32_t)ebp)
							break;
					}
				}
			}
			eax = GameObjectFamilies(2);
			ecx = stack_58 + 1u;
			stack_58 = ecx;
			stack_60 = stack_60 + 4u;
		} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
		if (stack_5C == 0u)
		{
			if ((MEM8(Trigger_state_VA(proximity_trigger)) & 2u) == 0u)
			{
				MEM32(saved_data) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			saved_proximity_trigger = proximity_trigger;
			entity_proximity_trigger = saved_proximity_trigger;
			TriggerFlagClear(entity_proximity_trigger);
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		if ((MEM8(Trigger_state_VA(proximity_trigger)) & 2u) != 0u)
		{
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		entity_proximity_trigger = proximity_trigger;
		TriggerFlagSet(entity_proximity_trigger);
		MEM32(saved_data) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	ecx = g_esp;
	edx = proximity_trigger + 0x78u;
	if (EntityProximityTrigger_use_box(proximity_trigger) == edi)
		edx = proximity_trigger + 0x44u;
	point = edx;
	position = ecx;
	object_handle = watched;
	NodeGetObjectPosition(object_handle, position, point);
	if (EntityProximityTrigger_use_box(proximity_trigger) != edi)
	{
		if ((double)EntityProximityTrigger_box_pitch(proximity_trigger) > 1.0 || (double)EntityProximityTrigger_box_pitch(proximity_trigger) < -1.0 || (double)EntityProximityTrigger_box_heading(proximity_trigger) > 1.0 || (double)EntityProximityTrigger_box_heading(proximity_trigger) < -1.0)
		{
			f0 = x87_round((double)EntityProximityTrigger_box_pitch(proximity_trigger) * -1.0);
			MEM32(g_esp + 0x18u) = 0x3F800000u;
			MEM32(g_esp + 0x1Cu) = 0u;
			pitch = float_to_bits((float)f0);
			MEM32(g_esp + 0x20u) = 0u;
			box_heading = (double)EntityProximityTrigger_box_heading(proximity_trigger);
			MEM32(g_esp + 0x24u) = 0u;
			MEM32(g_esp + 0x28u) = 0x3F800000u;
			MEM32(g_esp + 0x2Cu) = 0u;
			MEM32(g_esp + 0x30u) = 0u;
			heading = float_to_bits((float)x87_round(box_heading * -1.0));
			out = g_esp + 0x18u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0x3F800000u;
			MatrixSetHeadingPitch(out, heading, pitch, &ignored, &ignored_2);
			stack_5C = g_esp;
			stack_60 = proximity_trigger + 0x78u;
			stack_58 = g_esp + 0xCu;
			ebx = stack_60;
			ecx = stack_5C;
			eax = stack_58;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			vector = g_esp + 0xCu;
			matrix = g_esp + 0x18u;
			out = g_esp;
			Matrix3x3MultiplyVector(out, matrix, vector);
		}
		if (FLOAT_AT(g_esp) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[0] && FLOAT_AT(g_esp + 4u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[1] && FLOAT_AT(g_esp + 8u) >= (double)EntityProximityTrigger_box_min(proximity_trigger)[2] && FLOAT_AT(g_esp) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[0] && FLOAT_AT(g_esp + 4u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[1] && FLOAT_AT(g_esp + 8u) <= (double)EntityProximityTrigger_box_max(proximity_trigger)[2])
		{
			eax_2 = MEM8(Trigger_state_VA(proximity_trigger));
			if ((eax_2 & 2u) != 0u)
			{
				MEM32(saved_data) = Trigger_state(proximity_trigger);
				g_esp = g_esp + 0x3Cu;
				return;
			}
			entity_proximity_trigger = proximity_trigger;
			TriggerFlagSet(entity_proximity_trigger);
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		eax_2 = MEM8(Trigger_state_VA(proximity_trigger));
		if ((eax_2 & 2u) == 0u)
		{
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		saved_proximity_trigger = proximity_trigger;
		entity_proximity_trigger = saved_proximity_trigger;
		TriggerFlagClear(entity_proximity_trigger);
		MEM32(saved_data) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	stack_5C = g_esp;
	stack_60 = proximity_trigger + 0x44u;
	stack_58 = g_esp;
	ebx = stack_60;
	ecx = stack_5C;
	eax = stack_58;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t6 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t6;
	radius = EntityProximityTrigger_radius_BITS(proximity_trigger);
	vector_2 = g_esp;
	eax = VectorSquaredLengthLessThanSquaredValue(vector_2, radius);
	t7 = eax;
	eax_2 = MEM8(Trigger_state_VA(proximity_trigger));
	if (t7 == 0u)
	{
		if ((eax_2 & 2u) == 0u)
		{
			MEM32(saved_data) = Trigger_state(proximity_trigger);
			g_esp = g_esp + 0x3Cu;
			return;
		}
		saved_proximity_trigger = proximity_trigger;
		entity_proximity_trigger = saved_proximity_trigger;
		TriggerFlagClear(entity_proximity_trigger);
		MEM32(saved_data) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	if ((eax_2 & 2u) != 0u)
	{
		MEM32(saved_data) = Trigger_state(proximity_trigger);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	entity_proximity_trigger = proximity_trigger;
	TriggerFlagSet(entity_proximity_trigger);
	MEM32(saved_data) = Trigger_state(proximity_trigger);
	g_esp = g_esp + 0x3Cu;
}

/* The EntityProximityTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityProximityTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, entity_proximity_trigger = 0, entity_proximity_trigger_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			entity_proximity_trigger_2 = object;
			data_3 = data;
			EntityProximityTriggerUpdate(entity_proximity_trigger_2, data_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xF009u)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			root_handle = handle;
			TriggerDestroyTree(root_handle);
			eax = 1u;
			return eax;
		}
		data_2 = data;
		if (data_2 == 0u)
		{
			eax = 1u;
			return eax;
		}
		entity_proximity_trigger = object;
		if (EntityProximityTrigger_watched(entity_proximity_trigger) != MEM32(data_2 + 8u))
		{
			eax = 1u;
			return eax;
		}
		EntityProximityTrigger_watched(entity_proximity_trigger) = MEM32(data_2 + 0xCu);
		eax = 1u;
		return eax;
	}
	entity_proximity_trigger_2 = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	EntityProximityTrigger_Init(data_2, entity_proximity_trigger_2, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Registers the EntityProximityTrigger type (Trigger 3), named "Entity Proximity": fills its
   GameObjectType and stores it in its family. */
void EntityProximityTrigger_Register(uint32_t family)
{
	GameObjectType_size(EntityProximityTriggerType_VA) = 0x84u;
	GameObjectType_startup(EntityProximityTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(EntityProximityTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(EntityProximityTriggerType_VA) = 0x2CAD0u;
	GameObjectType_load(EntityProximityTriggerType_VA) = 0x2C260u;
	GameObjectType_collect(EntityProximityTriggerType_VA) = 0x2C360u;
	GameObjectType_version(EntityProximityTriggerType_VA) = 3u;
	GameObjectType_flags(EntityProximityTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[3] = EntityProximityTriggerType_VA;
}

/* The OnWeaponHitTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnWeaponHitTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, on_weapon_hit_trigger = 0, on_weapon_hit_trigger_2 = 0, on_weapon_hit_trigger_3 = 0, on_weapon_hit_trigger_4 = 0, root_handle = 0, trigger_handle = 0, trigger_handle_2 = 0;
	uint32_t saved_data = 0, saved_object = 0;

	saved_object = object;
	saved_data = data;
	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xF009u)
		{
			if (id != 0x1F40u)
			{
				if (id != 0xFFFAu)
				{
					eax = 0u;
					return eax;
				}
				root_handle = handle;
				TriggerDestroyTree(root_handle);
				eax = 1u;
				return eax;
			}
			on_weapon_hit_trigger_3 = object;
			if (OnWeaponHitTrigger_registered(on_weapon_hit_trigger_3) == 0u)
			{
				trigger_handle_2 = handle;
				on_weapon_hit_trigger = on_weapon_hit_trigger_3;
				WeaponHitTriggerTargetListAdd(on_weapon_hit_trigger, trigger_handle_2);
			}
			MEM32(saved_data) = Trigger_state(on_weapon_hit_trigger_3);
			if ((MEM8(Trigger_state_VA(on_weapon_hit_trigger_3)) & 2u) == 0u)
			{
				eax = 1u;
				return eax;
			}
			on_weapon_hit_trigger_4 = on_weapon_hit_trigger_3;
			OnWeaponHitTrigger_hit_count(on_weapon_hit_trigger_3) = 0;
			TriggerFlagClear(on_weapon_hit_trigger_4);
			eax = 1u;
			return eax;
		}
		data_3 = data;
		trigger_handle = handle;
		on_weapon_hit_trigger_2 = saved_object;
		WeaponHitTriggerRetarget(data_3, on_weapon_hit_trigger_2, trigger_handle);
		eax = 1u;
		return eax;
	}
	on_weapon_hit_trigger_3 = object;
	data_2 = data;
	trigger_handle = handle;
	game_object_entry_2 = game_object_entry;
	WeaponHitTriggerInit(data_2, on_weapon_hit_trigger_3, game_object_entry_2, trigger_handle);
	eax = 1u;
	return eax;
}

/* Not a function: the end of OnWeaponHitTrigger_StateMachine's switch: a return. Nothing calls it. */
uint32_t OnWeaponHitTrigger_StateMachineTail(uint32_t eax)
{
	return eax;
}

/* Reads an object of the OnWeaponHitTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnWeaponHitTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebp = eax;
	if (ebp == 0u)
		return eax;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	edi = esi + 0x44u;
	to = edi;
	file = file_2;
	MEM32(esi + 0x40u) = eax;
	x86_call(vcFileReadU32_entry, 0x000A0EC7u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000A0ED1u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)MEM32(edi) < 0)
		MEM32(edi) = 0u;
	eax = ebp;
	return eax;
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
	GameObjectType_startup(OnWeaponHitTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(OnWeaponHitTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(OnWeaponHitTriggerType_VA) = 0xA0D80u;
	GameObjectType_load(OnWeaponHitTriggerType_VA) = 0xA0E70u;
	GameObjectType_collect(OnWeaponHitTriggerType_VA) = 0xD3330u;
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
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(TriggerFamily_VA, 0u, 0x86u);
	family = TriggerFamily_VA;
	GameObjectFamily_name(TriggerFamily_VA) = TriggerText_VA;
	GameObjectFamily_startup(TriggerFamily_VA) = 0u;
	GameObjectFamily_shutdown(TriggerFamily_VA) = 0u;
	GameObjectFamily_version(TriggerFamily_VA) = 0u;
	GameObjectFamily_type_count(TriggerFamily_VA) = 0x10u;
	BooleanANDTrigger_Register(family);
	family = TriggerFamily_VA;
	PlayerProximityTrigger_Register(family);
	family = TriggerFamily_VA;
	ObjectiveStateTrigger_Register(family);
	family = TriggerFamily_VA;
	EntityProximityTrigger_Register(family);
	family = TriggerFamily_VA;
	OnTimeTrigger_Register(family);
	family = TriggerFamily_VA;
	SpawnStateTrigger_Register(family);
	family = TriggerFamily_VA;
	EntityHealthTrigger_Register(family);
	family = TriggerFamily_VA;
	BooleanORTrigger_Register(family);
	family = TriggerFamily_VA;
	ItemHeldTrigger_Register(family);
	family = TriggerFamily_VA;
	SpawnLevelQuotaTrigger_Register(family);
	family = TriggerFamily_VA;
	KeyValCompareTrigger_Register(family);
	family = TriggerFamily_VA;
	OnAITargetTrigger_Register(family);
	family = TriggerFamily_VA;
	OnWeaponHitTrigger_Register(family);
	family = TriggerFamily_VA;
	EntityToEntityProximityTrigger_Register(family);
	family = TriggerFamily_VA;
	OnRandomValueTrigger_Register(family);
	family = TriggerFamily_VA;
	HasLOSTrigger_Register(family);
	definition = TriggerFamily_VA;
	family = 8u;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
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
	uint32_t child_handle = 0, owner = 0, owner_2 = 0, parent_handle = 0, state = 0, trigger_2 = 0, trigger_start = 0;
	uint32_t saved_data = 0, saved_handle = 0;

	saved_handle = handle;
	saved_data = data;
	trigger_2 = trigger;
	x86_rep_stos32(trigger_2, 0u, 0x10u);
	trigger_start = saved_data;
	state = Trigger_state(trigger_2);
	Trigger_flags(trigger_2) = TriggerStart_flags(trigger_start);
	MEM32(trigger_2 + 0x24u) = MEM32(trigger_start + 0x4u);
	MEM32(trigger_2 + 0x28u) = MEM32(trigger_start + 0x8u);
	owner_2 = TriggerStart_owner(trigger_start);
	Trigger_state(trigger_2) = state | 1u;
	Trigger_owner(trigger_2) = owner_2;
	owner = TriggerStart_owner(trigger_start);
	if (owner != 0u)
	{
		child_handle = saved_handle;
		parent_handle = owner;
		GameObjectListAdd(parent_handle, child_handle);
	}
}

/* Sets the owner of the object for handle trigger_handle to handle owner, removing it from its previous
   owner's list with GameObjectListRemove and adding it with GameObjectListAdd. */
void TriggerSetOwner(uint32_t trigger_handle, uint32_t owner)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, owner_2 = 0, parent_handle = 0, trigger = 0, trigger_2 = 0, trigger_handle_2 = 0, trigger_handle_3 = 0;
	uint32_t saved_owner = 0;

	saved_owner = owner;
	trigger_handle_2 = trigger_handle;
	if (trigger_handle_2 != GameObjectLastHandle)
	{
		trigger_handle = trigger_handle_2;
		GameObjectFromHandle(trigger_handle, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	owner_2 = Trigger_owner(trigger_2);
	if (owner_2 != 0u && (owner_2 & 0x7C0000u) == 0x200000u)
		GameObjectListRemove(owner_2, trigger_handle_2);
	eax = saved_owner;
	if (eax == 0u)
		return;
	if ((Trigger_owner(trigger_2) & 0x7C0000u) == 0x200000u)
	{
		trigger_handle_3 = trigger_handle_2;
		parent_handle = eax;
		GameObjectListAdd(parent_handle, trigger_handle_3);
		return;
	}
	Trigger_owner(trigger_2) = eax;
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

/* Reads a BooleanANDTrigger or a BooleanORTrigger from a file (GameObjectLoad). Hands back its handle. */
uint32_t BooleanTrigger_Load(uint32_t trigger_file, uint32_t trigger_type)
{
	uint32_t bytes = 0, child_handle = 0, data = 0, eax = 0, ebx = 0, edi = 0, family = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0, parent_handle = 0, size = 0, to = 0, trigger_file_2 = 0, type = 0;
	uint32_t saved_trigger_type = 0;

	g_esp = g_esp - 0x14u;
	saved_trigger_type = trigger_type;
	MEM32(g_esp + 4u) = 0u;
	trigger_file_2 = trigger_file;
	MEM32(g_esp + 8u) = 0u;
	to = g_esp + 4u;
	MEM32(g_esp + 0xCu) = 0u;
	file = trigger_file_2;
	MEM32(g_esp + 0x10u) = 0u;
	x86_call(vcFileReadU32_entry, 0x000D3266u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0xCu;
	file = trigger_file_2;
	x86_call(vcFileReadU32_entry, 0x000D3271u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 8u;
	file = trigger_file_2;
	x86_call(vcFileReadU32_entry, 0x000D327Cu, 2, file, to);
	ignored = g_edx;
	size = 0x10u;
	data = g_esp + 4u;
	type = saved_trigger_type;
	family = 8u;
	file = trigger_file_2;
	MEM32(g_esp + 0x10u) = 0u;
	eax = GameObjectCreateInFile(file, family, type, data, size);
	ebx = eax;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x14u;
		return eax;
	}
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	to = edi + 0x2Cu;
	file = trigger_file_2;
	x86_call(vcFileReadU32_entry, 0x000D32CDu, 2, file, to);
	ignored = g_edx;
	bytes = 0x20u;
	to = edi;
	file = trigger_file_2;
	x86_call(vcFileReadBytes_entry, 0x000D32D6u, 3, file, to, bytes);
	to = g_esp;
	file = trigger_file_2;
	x86_call(vcFileReadU32_entry, 0x000D32E1u, 2, file, to);
	ignored = g_edx;
	edi = 0u;
	if ((int32_t)MEM32(g_esp) <= 0)
	{
		eax = ebx;
		g_esp = g_esp + 0x14u;
		return eax;
	}
	for (;;)
	{
		file = trigger_file_2;
		GameObjectLoad(file, &eax, &ignored);
		if (eax == 0u)
			break;
		child_handle = eax;
		parent_handle = ebx;
		GameObjectListAdd(parent_handle, child_handle);
		edi++;
		if ((int32_t)MEM32(g_esp) <= (int32_t)edi)
		{
			eax = ebx;
			g_esp = g_esp + 0x14u;
			return eax;
		}
	}
	eax = 0u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Collects what a trigger refers to that has to be saved (GameObjectCollect): every trigger's collect
   but EntityProximityTrigger's, SpawnLevelQuotaTrigger's and Trigger 5's. */
uint32_t Trigger_Collect(uint32_t trigger_handle, uint32_t changed)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, object_handle = 0, trigger_handle_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	trigger_handle_2 = trigger_handle;
	ebx = 0u;
	if (trigger_handle_2 != GameObjectLastHandle)
	{
		handle = trigger_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		esi = MEM32(eax + 0x34u);
		if (esi == 0u)
		{
			eax = ebx;
			return eax;
		}
		ebp = saved_changed;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			list = ebp;
			object_handle = esi;
			eax = GameObjectCollect(object_handle, list);
			esi = MEM32(edi + 0x38u);
			ebx |= eax;
		} while (esi != 0u);
	}
	eax = ebx;
	return eax;
}

/* Destroys every child of the game object (field 0x34) with GameObjectDestroy and unlinks the object
   from its parent's child chain, updating the sibling links and calling ComponentRemoveTrigger when the
   parent's type is 7. */
void TriggerDestroyTree(uint32_t root_handle)
{
	uint32_t component_handle = 0, destroy = 0, eax = 0, ebx = 0, first_listed = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_listed = 0, owner = 0, previous_listed = 0, trigger = 0, trigger_2 = 0, trigger_handle = 0, trigger_handle_2 = 0, trigger_handle_3 = 0, trigger_handle_4 = 0;

	trigger_handle = root_handle;
	if (trigger_handle != GameObjectLastHandle)
	{
		trigger_handle_2 = trigger_handle;
		GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	ebx = 0u;
	if (Trigger_first_listed(trigger_2) != 0u)
	{
		do
		{
			first_listed = Trigger_first_listed(trigger_2);
			GameObjectDestroy(first_listed, &ignored_3, &ignored, &ignored_2);
		} while (Trigger_first_listed(trigger_2) != ebx);
	}
	owner = Trigger_owner(trigger_2);
	eax = ((int32_t)owner >> 18) & 0x1Fu;
	if (eax != 8u)
	{
		if (eax == 7u)
		{
			destroy = ebx;
			trigger_handle_4 = trigger_handle;
			component_handle = owner;
			ComponentRemoveTrigger(component_handle, trigger_handle_4, destroy);
		}
		Trigger_owner(trigger_2) = ebx;
		Trigger_next_listed(trigger_2) = ebx;
		Trigger_previous_listed(trigger_2) = ebx;
		Trigger_first_listed(trigger_2) = ebx;
		return;
	}
	if (owner != GameObjectLastHandle)
	{
		handle = owner;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (MEM32(eax + 0x34u) == trigger_handle)
	{
		trigger_handle_3 = Trigger_previous_listed(trigger_2);
		if (trigger_handle_3 == ebx)
			trigger_handle_3 = Trigger_next_listed(trigger_2);
		MEM32(eax + 0x34u) = trigger_handle_3;
	}
	previous_listed = Trigger_previous_listed(trigger_2);
	if (previous_listed != ebx)
	{
		if (previous_listed != GameObjectLastHandle)
		{
			trigger_handle_2 = previous_listed;
			GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
		}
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
		trigger_handle_2 = next_listed;
		GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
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
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, has_los_trigger = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		has_los_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, has_los_trigger, data_2);
		MEM32(Trigger_name_VA(trigger)) = MEM32(HasLOSTriggerNameText_VA);
		MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(HasLOSTriggerNameText_VA + 0x4u);
		HasLOSTrigger_watcher(trigger) = 0u;
		HasLOSTrigger_seen(trigger) = 0u;
		HasLOSTrigger_resolved(trigger) = 0u;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Evaluates a trigger's target handles: resolves the object in esi+0x40 (directly when it is a game
   object, or by walking the nodes of the NodeGetOwnPart path when it is a path) and tests it against
   esi+0x44 with EntityOrChildrenTestAgainstObject, calling TriggerFlagSet on a hit and TriggerFlagClear
   otherwise. */
void HasLOSTriggerEvaluate(uint32_t trigger, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, handle = 0, has_los_trigger = 0, has_los_trigger_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, watcher = 0, watcher_2 = 0;

	has_los_trigger = trigger;
	MEM32(data) = Trigger_state(has_los_trigger);
	ebx = 0u;
	if (HasLOSTrigger_watcher(has_los_trigger) == 0u || HasLOSTrigger_seen(has_los_trigger) == ebx)
	{
		if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) != 0u)
		{
			has_los_trigger_2 = has_los_trigger;
			TriggerFlagClear(has_los_trigger_2);
		}
		return;
	}
	if (HasLOSTrigger_resolved(has_los_trigger) == ebx)
	{
		AITargetTriggerResolveTargetHandles(has_los_trigger);
		HasLOSTrigger_resolved(has_los_trigger) = 1u;
	}
	watcher = HasLOSTrigger_watcher(has_los_trigger);
	eax = ((int32_t)watcher >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 0xBu || (watcher & 0x3F800u) != 0x7800u)
		{
			if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) == 0u)
				return;
			has_los_trigger_2 = has_los_trigger;
			TriggerFlagClear(has_los_trigger_2);
			return;
		}
		node_handle = watcher;
		eax = NodeGetOwnPart(node_handle);
		ebp = eax;
		if (ebp == ebx)
		{
			HasLOSTrigger_watcher(has_los_trigger) = ebx;
			return;
		}
		if ((int32_t)MEM32(ebp + 0x350u) <= (int32_t)ebx)
		{
			if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) == 0u)
				return;
			has_los_trigger_2 = has_los_trigger;
			TriggerFlagClear(has_los_trigger_2);
			return;
		}
		edi = ebp + 0x18u;
		do
		{
			if (MEM32(edi + 0x194u) != 0u)
			{
				eax = MEM32(edi);
				if (eax != 0u)
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					}
					else
						eax = GameObjectLastObject;
					if (eax != 0u && MEM32(eax + 0x1A0u) != 0u && MEM16(eax + 0x1A4u) != 0u)
					{
						watcher_2 = eax;
						eax = HasLOSTrigger_seen(has_los_trigger);
						eax = EntityOrChildrenTestAgainstObject(eax, watcher_2);
						if (eax != 0u)
						{
							if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) != 0u)
								return;
							has_los_trigger_2 = has_los_trigger;
							TriggerFlagSet(has_los_trigger_2);
							return;
						}
					}
				}
			}
			edi += 4u;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(ebp + 0x350u));
		if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) == 0u)
			return;
		has_los_trigger_2 = has_los_trigger;
		TriggerFlagClear(has_los_trigger_2);
		return;
	}
	if (watcher != GameObjectLastHandle)
	{
		handle = watcher;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == ebx)
	{
		HasLOSTrigger_watcher(has_los_trigger) = ebx;
		return;
	}
	watcher_2 = eax;
	eax = HasLOSTrigger_seen(has_los_trigger);
	eax = EntityOrChildrenTestAgainstObject(eax, watcher_2);
	if (eax == ebx)
	{
		if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) == 0u)
			return;
		has_los_trigger_2 = has_los_trigger;
		TriggerFlagClear(has_los_trigger_2);
		return;
	}
	if ((MEM8(Trigger_state_VA(has_los_trigger)) & 2u) != 0u)
		return;
	has_los_trigger_2 = has_los_trigger;
	TriggerFlagSet(has_los_trigger_2);
}

/* The HasLOSTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HasLOSTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, has_los_trigger = 0, has_los_trigger_2 = 0, id = 0, root_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		HasLOSTrigger_resolved(object) = 0u;
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			has_los_trigger = saved_object;
			data_2 = data;
			HasLOSTriggerEvaluate(has_los_trigger, data_2);
			eax = 1u;
			return eax;
		}
		if (id == 0xF009u)
		{
			data_4 = data;
			has_los_trigger = object;
			TriggerReplaceStoredHandles(has_los_trigger, data_4);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	has_los_trigger_2 = object;
	handle_2 = handle;
	data_3 = data;
	game_object_entry_2 = game_object_entry;
	TriggerInitializeTargetHandles(data_3, has_los_trigger_2, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the HasLOSTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t HasLOSTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	file = file_2;
	MEM32(edi + 0x40u) = eax;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(edi + 0x44u) = eax;
	eax = esi;
	return eax;
}

/* Registers the HasLOSTrigger type (Trigger 15), named "Has LOS": fills its GameObjectType and stores it
   in its family. */
void HasLOSTrigger_Register(uint32_t family)
{
	GameObjectType_size(HasLOSTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(HasLOSTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(HasLOSTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(HasLOSTriggerType_VA) = 0x102270u;
	GameObjectType_load(HasLOSTriggerType_VA) = 0x102350u;
	GameObjectType_collect(HasLOSTriggerType_VA) = 0xD3330u;
	GameObjectType_version(HasLOSTriggerType_VA) = 1u;
	GameObjectType_flags(HasLOSTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[15] = HasLOSTriggerType_VA;
}

/* Initializes the random-value trigger state by calling TriggerInitialize, copying the four globals at
   0x1A860C-0x1A8618 into the state's first four dwords, and clearing the state's +0x40 and the owner's
   +0x18 to -1. */
void OnRandomValueTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, on_random_value_trigger = 0, on_random_value_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		on_random_value_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, on_random_value_trigger, data_2);
		on_random_value_trigger_2 = trigger;
		MEM32(Trigger_name_VA(on_random_value_trigger_2)) = MEM32(OnRandomValueTriggerNameText_VA);
		MEM32(Trigger_name_VA(on_random_value_trigger_2) + 0x4u) = MEM32(OnRandomValueTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(on_random_value_trigger_2) + 0x8u) = MEM32(OnRandomValueTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(on_random_value_trigger_2) + 0xCu) = MEM32(OnRandomValueTriggerNameText_VA + 0xCu);
		OnRandomValueTrigger_percent(trigger) = 0;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Draws a value from vcRandom and compares it mod 100 with the trigger's value at esi+0x40, calling
   TriggerFlagSet or TriggerFlagClear depending on which is greater. */
void OnRandomValueTriggerEvaluate(uint32_t data, uint32_t trigger)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, edx = 0, ignored = 0, on_random_value_trigger = 0;

	MEM32(data) = Trigger_state(trigger);
	x86_call(vcRandom_entry, 0x0010246Au, 0);
	eax = g_eax;
	ignored = g_ecx;
	edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, 0x64u);
	eax_2 = MEM8(Trigger_state_VA(trigger));
	if (OnRandomValueTrigger_percent(trigger) <= (int32_t)edx)
	{
		if ((eax_2 & 2u) != 0u)
		{
			on_random_value_trigger = trigger;
			TriggerFlagClear(on_random_value_trigger);
		}
		return;
	}
	if ((eax_2 & 2u) != 0u)
		return;
	on_random_value_trigger = trigger;
	TriggerFlagSet(on_random_value_trigger);
}

/* The OnRandomValueTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnRandomValueTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, on_random_value_trigger = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			on_random_value_trigger = object;
			data_2 = data;
			OnRandomValueTriggerEvaluate(data_2, on_random_value_trigger);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	on_random_value_trigger = object;
	data_3 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	OnRandomValueTriggerInit(data_3, on_random_value_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the OnRandomValueTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnRandomValueTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi == GameObjectLastHandle)
	{
		to = GameObjectLastObject + 0x40u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010257Eu, 2, file, to);
		ignored = g_edx;
		eax = esi;
		return eax;
	}
	handle = esi;
	GameObjectFromHandle(handle, &eax, &ignored_2, &ignored);
	to = eax + 0x40u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00102599u, 2, file, to);
	ignored = g_edx;
	eax = esi;
	return eax;
}

/* Registers the OnRandomValueTrigger type (Trigger 14), named "On Random Value": fills its
   GameObjectType and stores it in its family. */
void OnRandomValueTrigger_Register(uint32_t family)
{
	GameObjectType_version(OnRandomValueTriggerType_VA) = 0u;
	GameObjectType_flags(OnRandomValueTriggerType_VA) = 0u;
	GameObjectType_size(OnRandomValueTriggerType_VA) = 0x44u;
	GameObjectType_startup(OnRandomValueTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(OnRandomValueTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(OnRandomValueTriggerType_VA) = 0x1024A0u;
	GameObjectType_load(OnRandomValueTriggerType_VA) = 0x102540u;
	GameObjectType_collect(OnRandomValueTriggerType_VA) = 0xD3330u;
	GameObjectFamily_types(family)[14] = OnRandomValueTriggerType_VA;
}

/* Initializes the entity-to-entity proximity trigger by calling TriggerInitialize, copying
   EntityToEntityProximityText_VA into the state, zeroing its two handles (+0x40, +0x44), setting its
   distance (+0x48) to 500.0 and +0x4C to 0, and setting the owner's +0x18 to -1. */
void EntityToEntityProximityTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, edi = 0, entity_to_entity_proximity_trigger = 0, handle_2 = 0, handle_3 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		entity_to_entity_proximity_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, entity_to_entity_proximity_trigger, data_2);
		edi = trigger;
		x86_rep_movs32(edi, EntityToEntityProximityText_VA, 6u);
		edi += 0x18u;
		MEM16(edi) = MEM16(EntityToEntityProximityText_VA + 0x18u);
		MEM8(edi + 2u) = MEM8(EntityToEntityProximityText_VA + 0x1Au);
		EntityToEntityProximityTrigger_first(trigger) = 0u;
		EntityToEntityProximityTrigger_second(trigger) = 0u;
		EntityToEntityProximityTrigger_distance_BITS(trigger) = 0x43FA0000u;
		EntityToEntityProximityTrigger_classified(trigger) = 0u;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Reads an object of the EntityToEntityProximityTrigger type from a file (GameObjectLoad). Hands back
   its handle. */
uint32_t EntityToEntityProximityTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	edi = eax;
	if (edi == 0u)
		return eax;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	file = file_2;
	MEM32(esi + 0x40u) = eax;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi + 0x44u) = eax;
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0010291Fu, 2, file, to);
	ignored_2 = g_edx;
	eax = edi;
	return eax;
}

/* Checks the two objects at offsets 0x40 and 0x44 of the trigger for proximity using
   GameObjectFromHandle, SpawnGroupNodeCountAlive, NodeGetOwnPart, VectorSubtract and Vector3DotProduct
   against the squared radius at 0x48, then calls TriggerFlagSet or TriggerFlagClear. */
void EntityToEntityProximityTrigger_CheckProximity(uint32_t data, uint32_t proximity_trigger)
{
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, classified = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, entity_to_entity_proximity_trigger = 0, entity_to_entity_proximity_trigger_2 = 0, entity_to_entity_proximity_trigger_3 = 0, esi = 0, first = 0, first_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, out = 0, second = 0, second_2 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, saved_proximity_trigger = 0;
	double distance = 0, f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_proximity_trigger = proximity_trigger;
	entity_to_entity_proximity_trigger = proximity_trigger;
	MEM32(data) = Trigger_state(entity_to_entity_proximity_trigger);
	classified = EntityToEntityProximityTrigger_classified(entity_to_entity_proximity_trigger);
	ebp = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (classified == 0u)
	{
		entity_to_entity_proximity_trigger_2 = entity_to_entity_proximity_trigger;
		EntityToEntityProximityTriggerClassifyPair(entity_to_entity_proximity_trigger_2);
		EntityToEntityProximityTrigger_classified(entity_to_entity_proximity_trigger) = 1u;
	}
	eax = EntityToEntityProximityTrigger_pair_kind(entity_to_entity_proximity_trigger);
	if (eax == ebp)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	distance = (double)EntityToEntityProximityTrigger_distance(entity_to_entity_proximity_trigger);
	eax--;
	stack_18 = float_to_bits((float)x87_round(distance * distance));
	if (eax > 4u)
	{
		EntityToEntityProximityTrigger_pair_kind(entity_to_entity_proximity_trigger) = ebp;
		g_esp = g_esp + 0xCu;
		return;
	}
	switch (eax)
	{
	case 0:
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			handle = first;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		second = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		if (second != GameObjectLastHandle)
		{
			handle = second;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (edi == ebp || eax == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		b = eax + 8u;
		a_2 = edi + 8u;
		out = g_esp;
		VectorSubtract(out, a_2, b);
		b_2 = g_esp;
		a = g_esp;
		f0 = Vector3DotProduct(a, b_2);
		if (f0 < x87_float(stack_18))
		{
			if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) != 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
			TriggerFlagSet(entity_to_entity_proximity_trigger_3);
			g_esp = g_esp + 0xCu;
			return;
		}
		if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
		TriggerFlagClear(entity_to_entity_proximity_trigger_3);
		g_esp = g_esp + 0xCu;
		return;
	case 1:
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			handle = first;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		second = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		if (second != GameObjectLastHandle)
		{
			handle = second;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (edi == ebp || eax == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		b = eax;
		a_2 = edi + 8u;
		out = g_esp;
		VectorSubtract(out, a_2, b);
		b_2 = g_esp;
		a = g_esp;
		f0 = Vector3DotProduct(a, b_2);
		if (f0 < x87_float(stack_18))
		{
			if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) != 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
			TriggerFlagSet(entity_to_entity_proximity_trigger_3);
			g_esp = g_esp + 0xCu;
			return;
		}
		if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
		TriggerFlagClear(entity_to_entity_proximity_trigger_3);
		g_esp = g_esp + 0xCu;
		return;
	case 2:
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		eax = SpawnGroupNodeCountAlive(second_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			handle = first;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			esi = eax;
		}
		else
			esi = GameObjectLastObject;
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		eax = NodeGetOwnPart(second_2);
		if (esi == ebp || eax == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		ebx = 0u;
		edi = eax + 0x18u;
		do
		{
			if (MEM32(edi + 0x194u) != 0u)
			{
				eax = MEM32(edi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					b = eax + 8u;
					a_2 = esi + 8u;
					out = g_esp;
					VectorSubtract(out, a_2, b);
					b_2 = g_esp;
					a = g_esp;
					f0 = Vector3DotProduct(a, b_2);
					if (f0 < x87_float(stack_18))
					{
						entity_to_entity_proximity_trigger = saved_proximity_trigger;
						if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) != 0u)
						{
							g_esp = g_esp + 0xCu;
							return;
						}
						entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
						TriggerFlagSet(entity_to_entity_proximity_trigger_3);
						g_esp = g_esp + 0xCu;
						return;
					}
				}
			}
			edi += 4u;
			ebx++;
		} while ((int32_t)ebx < 0x64);
		entity_to_entity_proximity_trigger = saved_proximity_trigger;
		if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
		TriggerFlagClear(entity_to_entity_proximity_trigger_3);
		g_esp = g_esp + 0xCu;
		return;
	case 3:
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		eax = SpawnGroupNodeCountAlive(second_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		first = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		if (first != GameObjectLastHandle)
		{
			handle = first;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			esi = eax;
		}
		else
			esi = GameObjectLastObject;
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		eax = NodeGetOwnPart(second_2);
		if (esi == ebp || eax == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		ebx = 0u;
		edi = eax + 0x18u;
		do
		{
			if (MEM32(edi + 0x194u) != 0u)
			{
				eax = MEM32(edi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					b = eax + 8u;
					a_2 = esi;
					out = g_esp;
					VectorSubtract(out, a_2, b);
					b_2 = g_esp;
					a = g_esp;
					f0 = Vector3DotProduct(a, b_2);
					if (f0 < x87_float(stack_18))
					{
						entity_to_entity_proximity_trigger = saved_proximity_trigger;
						if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) != 0u)
						{
							g_esp = g_esp + 0xCu;
							return;
						}
						entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
						TriggerFlagSet(entity_to_entity_proximity_trigger_3);
						g_esp = g_esp + 0xCu;
						return;
					}
				}
			}
			edi += 4u;
			ebx++;
		} while ((int32_t)ebx < 0x64);
		entity_to_entity_proximity_trigger = saved_proximity_trigger;
		if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
		TriggerFlagClear(entity_to_entity_proximity_trigger_3);
		g_esp = g_esp + 0xCu;
		return;
	case 4:
		first_2 = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		eax = SpawnGroupNodeCountAlive(first_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		eax = SpawnGroupNodeCountAlive(second_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		first_2 = EntityToEntityProximityTrigger_first(entity_to_entity_proximity_trigger);
		eax = NodeGetOwnPart(first_2);
		second_2 = EntityToEntityProximityTrigger_second(entity_to_entity_proximity_trigger);
		edi = eax;
		eax = NodeGetOwnPart(second_2);
		saved_eax = eax;
		if (edi == ebp || eax == ebp)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		stack = ebp;
		ebp = edi + 0x18u;
		do
		{
			if (MEM32(ebp + 0x194u) != 0u)
			{
				eax = MEM32(ebp);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					esi = eax;
				}
				else
					esi = GameObjectLastObject;
				ebx = 0u;
				edi = saved_eax + 0x18u;
				do
				{
					if (MEM32(edi + 0x194u) != 0u)
					{
						eax = MEM32(edi);
						if (eax != GameObjectLastHandle)
						{
							handle = eax;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						}
						else
							eax = GameObjectLastObject;
						b = eax + 8u;
						a_2 = esi + 8u;
						out = g_esp;
						VectorSubtract(out, a_2, b);
						b_2 = g_esp;
						a = g_esp;
						f0 = Vector3DotProduct(a, b_2);
						if (f0 < x87_float(stack_18))
						{
							entity_to_entity_proximity_trigger = saved_proximity_trigger;
							if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) != 0u)
							{
								g_esp = g_esp + 0xCu;
								return;
							}
							entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
							TriggerFlagSet(entity_to_entity_proximity_trigger_3);
							g_esp = g_esp + 0xCu;
							return;
						}
					}
					edi += 4u;
					ebx++;
				} while ((int32_t)ebx < 0x64);
				entity_to_entity_proximity_trigger = saved_proximity_trigger;
			}
			ebp += 4u;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < 0x64);
		if ((MEM8(Trigger_state_VA(entity_to_entity_proximity_trigger)) & 2u) == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		entity_to_entity_proximity_trigger_3 = entity_to_entity_proximity_trigger;
		TriggerFlagClear(entity_to_entity_proximity_trigger_3);
		g_esp = g_esp + 0xCu;
		return;
	}
}

/* The EntityToEntityProximityTrigger type's state machine: how its objects answer each message in each
   state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityToEntityProximityTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, entity_to_entity_proximity_trigger = 0, entity_to_entity_proximity_trigger_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			entity_to_entity_proximity_trigger_2 = object;
			data_3 = data;
			EntityToEntityProximityTrigger_CheckProximity(data_3, entity_to_entity_proximity_trigger_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	entity_to_entity_proximity_trigger = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	EntityToEntityProximityTriggerInit(data_2, entity_to_entity_proximity_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Registers the EntityToEntityProximityTrigger type (Trigger 13), named "Entity to Entity Proximity":
   fills its GameObjectType and stores it in its family. */
void EntityToEntityProximityTrigger_Register(uint32_t family)
{
	GameObjectType_version(EntityToEntityProximityTriggerType_VA) = 0u;
	GameObjectType_flags(EntityToEntityProximityTriggerType_VA) = 0u;
	GameObjectType_size(EntityToEntityProximityTriggerType_VA) = 0x54u;
	GameObjectType_startup(EntityToEntityProximityTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(EntityToEntityProximityTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(EntityToEntityProximityTriggerType_VA) = 0x102D80u;
	GameObjectType_load(EntityToEntityProximityTriggerType_VA) = 0x1028C0u;
	GameObjectType_collect(EntityToEntityProximityTriggerType_VA) = 0xD3330u;
	GameObjectFamily_types(family)[13] = EntityToEntityProximityTriggerType_VA;
}

/* The OnAITargetTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnAITargetTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, on_ai_target_trigger = 0, on_ai_target_trigger_2 = 0, on_ai_target_trigger_3 = 0, root_handle = 0, trigger_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		OnAITargetTrigger_resolved(object) = 0u;
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0xF009u)
		{
			data_4 = data;
			on_ai_target_trigger = object;
			AITargetTriggerReplaceTargetHandles(on_ai_target_trigger, data_4);
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			on_ai_target_trigger_2 = saved_object;
			data_2 = data;
			AITargetTriggerEvaluate(on_ai_target_trigger_2, data_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	on_ai_target_trigger_3 = object;
	trigger_handle = handle;
	data_3 = data;
	game_object_entry_2 = game_object_entry;
	AITargetTriggerReset(data_3, on_ai_target_trigger_3, game_object_entry_2, trigger_handle);
	eax = 1u;
	return eax;
}

/* Reads an object of the OnAITargetTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnAITargetTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebp = eax;
	if (ebp == 0u)
		return eax;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	ebx = esi + 0x4Cu;
	to = ebx;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0010340Eu, 2, file, to);
	ignored_2 = g_edx;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	file = file_2;
	MEM32(esi + 0x40u) = eax;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi + 0x44u) = eax;
	if ((int32_t)MEM32(ebx) >= 0)
		MEM32(esi + 0x44u) = 0u;
	eax = ebp;
	return eax;
}

/* Registers the OnAITargetTrigger type (Trigger 11), named "On AI Target": fills its GameObjectType and
   stores it in its family. */
void OnAITargetTrigger_Register(uint32_t family)
{
	GameObjectType_size(OnAITargetTriggerType_VA) = 0x50u;
	GameObjectType_startup(OnAITargetTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(OnAITargetTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(OnAITargetTriggerType_VA) = 0x1032E0u;
	GameObjectType_load(OnAITargetTriggerType_VA) = 0x1033C0u;
	GameObjectType_collect(OnAITargetTriggerType_VA) = 0xD3330u;
	GameObjectType_version(OnAITargetTriggerType_VA) = 1u;
	GameObjectType_flags(OnAITargetTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[11] = OnAITargetTriggerType_VA;
}

/* Initializes a KeyValCompareTrigger by calling TriggerInitialize, installing the vtable, clearing the
   two operand-handle slots at +0x40/+0x44, the comparison mode at +0x48 and the flag at +0x4C used by
   KeyValCompareTrigger_StateMachine. */
void KeyValCompareTriggerConstruct(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, key_val_compare_trigger = 0, key_val_compare_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		key_val_compare_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, key_val_compare_trigger, data_2);
		key_val_compare_trigger_2 = trigger;
		MEM32(Trigger_name_VA(key_val_compare_trigger_2)) = MEM32(KeyValCompareTriggerNameText_VA);
		MEM32(Trigger_name_VA(key_val_compare_trigger_2) + 0x4u) = MEM32(KeyValCompareTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(key_val_compare_trigger_2) + 0x8u) = MEM32(KeyValCompareTriggerNameText_VA + 0x8u);
		MEM16(Trigger_name_VA(key_val_compare_trigger_2) + 0xCu) = MEM16(KeyValCompareTriggerNameText_VA + 0xCu);
		MEM8(Trigger_name_VA(key_val_compare_trigger_2) + 0xEu) = MEM8(KeyValCompareTriggerNameText_VA + 0xEu);
		KeyValCompareTrigger_counter(trigger) = 0;
		KeyValCompareTrigger_other(trigger) = 0;
		KeyValCompareTrigger_comparison(trigger) = 0;
		KeyValCompareTrigger_flags(trigger) = 1u;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* KeyValCompareTrigger state-machine step: fetches both operands with
   StatsAllocSlot/StatsAllocSlotByHandle, applies the comparison selected by +0x48 (equal, less, greater,
   not-equal, less-or-equal, greater-than-or-equal) and calls TriggerFlagSet or TriggerFlagClear to set
   or clear the trigger, writing the resulting state to the caller's out pointer. */
void KeyValCompareTriggerUpdate(uint32_t esi, uint32_t data)
{
	uint8_t flags = 0;
	uint32_t count = 0, counter = 0, eax = 0, ecx = 0, handle = 0, key_val_compare_trigger = 0, other = 0, stat_entry = 0;
	uint32_t saved_data = 0;
	uint8_t t1 = 0;

	saved_data = data;
	if ((MEM8(KeyValCompareTrigger_flags_VA(esi)) & 1u) == 0u)
	{
		counter = KeyValCompareTrigger_counter(esi);
		stat_entry = StatsAllocSlot(counter);
	}
	else
	{
		counter = KeyValCompareTrigger_counter(esi);
		stat_entry = StatsAllocSlotByHandle(counter);
	}
	if (stat_entry == 0u)
		return;
	count = StatEntry_count(stat_entry);
	flags = (uint8_t)KeyValCompareTrigger_flags(esi);
	if ((flags & 4u) == 0u)
	{
		t1 = flags & 2u;
		eax = KeyValCompareTrigger_other(esi);
		if (t1 != 0u)
		{
			handle = eax;
			stat_entry = StatsAllocSlotByHandle(handle);
			if (stat_entry == 0u)
			{
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			eax = StatEntry_count(stat_entry);
		}
	}
	else
	{
		other = KeyValCompareTrigger_other(esi);
		stat_entry = StatsAllocSlot(other);
		if (stat_entry == 0u)
		{
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		eax = StatEntry_count(stat_entry);
	}
	ecx = KeyValCompareTrigger_comparison(esi) - 1u;
	if (ecx > 5u)
	{
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	switch (ecx)
	{
	case 0:
		if (count == eax)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagSet(key_val_compare_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		key_val_compare_trigger = esi;
		TriggerFlagClear(key_val_compare_trigger);
		MEM32(saved_data) = Trigger_state(esi);
		return;
	case 2:
		if ((int32_t)count < (int32_t)eax)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagSet(key_val_compare_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			key_val_compare_trigger = esi;
			TriggerFlagClear(key_val_compare_trigger);
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	case 1:
		if ((int32_t)eax < (int32_t)count)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagSet(key_val_compare_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			key_val_compare_trigger = esi;
			TriggerFlagClear(key_val_compare_trigger);
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	case 3:
		if (count != eax)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagSet(key_val_compare_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			key_val_compare_trigger = esi;
			TriggerFlagClear(key_val_compare_trigger);
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	case 5:
		if ((int32_t)count <= (int32_t)eax)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagSet(key_val_compare_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			key_val_compare_trigger = esi;
			TriggerFlagClear(key_val_compare_trigger);
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	case 4:
		if ((int32_t)count < (int32_t)eax)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				key_val_compare_trigger = esi;
				TriggerFlagClear(key_val_compare_trigger);
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			key_val_compare_trigger = esi;
			TriggerFlagSet(key_val_compare_trigger);
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
}

/* The KeyValCompareTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t KeyValCompareTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, key_val_compare_trigger = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			key_val_compare_trigger = object;
			data_3 = data;
			KeyValCompareTriggerUpdate(key_val_compare_trigger, data_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	key_val_compare_trigger = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	KeyValCompareTriggerConstruct(data_2, key_val_compare_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the KeyValCompareTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t KeyValCompareTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebx = eax;
	if (ebx == 0u)
		return eax;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	to = esi + 0x40u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001036CDu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x44u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001036D7u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001036E1u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x4Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001036EBu, 2, file, to);
	ignored_2 = g_edx;
	eax = ebx;
	return eax;
}

/* Registers the KeyValCompareTrigger type (Trigger 10), named "KeyVal Compare": fills its GameObjectType
   and stores it in its family. */
void KeyValCompareTrigger_Register(uint32_t family)
{
	GameObjectType_size(KeyValCompareTriggerType_VA) = 0x50u;
	GameObjectType_startup(KeyValCompareTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(KeyValCompareTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(KeyValCompareTriggerType_VA) = 0x1035F0u;
	GameObjectType_load(KeyValCompareTriggerType_VA) = 0x103680u;
	GameObjectType_collect(KeyValCompareTriggerType_VA) = 0xD3330u;
	GameObjectType_version(KeyValCompareTriggerType_VA) = 1u;
	GameObjectType_flags(KeyValCompareTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[10] = KeyValCompareTriggerType_VA;
}

/* Initializes a SpawnLevelQuotaTrigger by calling TriggerInitialize, installing the vtable and clearing
   the count/threshold fields at +0x40 and +0x44 used by SpawnLevelQuotaTrigger_StateMachine. */
void SpawnLevelQuotaTriggerConstruct(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, spawn_level_quota_trigger = 0, spawn_level_quota_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		spawn_level_quota_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, spawn_level_quota_trigger, data_2);
		spawn_level_quota_trigger_2 = trigger;
		MEM32(Trigger_name_VA(spawn_level_quota_trigger_2)) = MEM32(SpawnLevelQuotaTriggerNameText_VA);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger_2) + 0x4u) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger_2) + 0x8u) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(spawn_level_quota_trigger_2) + 0xCu) = MEM32(SpawnLevelQuotaTriggerNameText_VA + 0xCu);
		MEM16(Trigger_name_VA(spawn_level_quota_trigger_2) + 0x10u) = MEM16(SpawnLevelQuotaTriggerNameText_VA + 0x10u);
		SpawnLevelQuotaTrigger_node(trigger) = 0u;
		SpawnLevelQuotaTrigger_count(trigger) = 0;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* SpawnLevelQuotaTrigger step: walks GameObjectFamilies(11), sums each object's value via
   SpawnGroupNodeCountAlive and calls TriggerFlagSet to fire the trigger when the total is below the
   quota at +0x44, writing the state to the caller's out pointer. */
void SpawnLevelQuotaTriggerUpdate(uint32_t trigger, uint32_t data)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, node_handle = 0, spawn_level_quota_trigger = 0, spawn_level_quota_trigger_2 = 0;
	uint32_t saved_data = 0, stack_1FFFF8 = 0;

	stack_1FFFF8 = trigger;
	saved_data = data;
	spawn_level_quota_trigger = stack_1FFFF8;
	MEM32(data) = Trigger_state(spawn_level_quota_trigger);
	esi = MEM32(GameObjectFamilies(11) + 0x4Cu);
	ebx = MEM32(esi + 0x28u);
	edi = 0u;
	stack_1FFFF8 = 0u;
	if ((int32_t)ebx <= 0)
	{
		if (SpawnLevelQuotaTrigger_count(spawn_level_quota_trigger) <= (int32_t)stack_1FFFF8)
		{
			MEM32(saved_data) = Trigger_state(spawn_level_quota_trigger);
			return;
		}
		spawn_level_quota_trigger_2 = spawn_level_quota_trigger;
		TriggerFlagSet(spawn_level_quota_trigger_2);
		MEM32(saved_data) = Trigger_state(spawn_level_quota_trigger);
		return;
	}
	do
	{
		eax = MEM32((MEM32(esi) + 0x1Cu) * edi + MEM32(esi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			node_handle = eax;
			eax = SpawnGroupNodeCountAlive(node_handle);
			stack_1FFFF8 = stack_1FFFF8 + eax;
		}
		edi++;
	} while ((int32_t)edi < (int32_t)ebx);
	if (SpawnLevelQuotaTrigger_count(spawn_level_quota_trigger) <= (int32_t)stack_1FFFF8)
	{
		MEM32(saved_data) = Trigger_state(spawn_level_quota_trigger);
		return;
	}
	spawn_level_quota_trigger_2 = spawn_level_quota_trigger;
	TriggerFlagSet(spawn_level_quota_trigger_2);
	MEM32(saved_data) = Trigger_state(spawn_level_quota_trigger);
}

/* The SpawnLevelQuotaTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnLevelQuotaTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, root_handle = 0, spawn_level_quota_trigger = 0, spawn_level_quota_trigger_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			data_3 = data;
			spawn_level_quota_trigger_2 = object;
			SpawnLevelQuotaTriggerUpdate(spawn_level_quota_trigger_2, data_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	spawn_level_quota_trigger = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	SpawnLevelQuotaTriggerConstruct(data_2, spawn_level_quota_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the SpawnLevelQuotaTrigger type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t SpawnLevelQuotaTrigger_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;

	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(edi + 0x40u) = eax;
	to = edi + 0x44u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00103946u, 2, file, to);
	ignored_2 = g_edx;
	eax = esi;
	return eax;
}

/* Registers the SpawnLevelQuotaTrigger type (Trigger 9), named "Spawn Level Quota": fills its
   GameObjectType and stores it in its family. */
void SpawnLevelQuotaTrigger_Register(uint32_t family)
{
	GameObjectType_size(SpawnLevelQuotaTriggerType_VA) = 0x48u;
	GameObjectType_startup(SpawnLevelQuotaTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(SpawnLevelQuotaTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(SpawnLevelQuotaTriggerType_VA) = 0x103850u;
	GameObjectType_load(SpawnLevelQuotaTriggerType_VA) = 0x1038F0u;
	GameObjectType_collect(SpawnLevelQuotaTriggerType_VA) = 0x2C360u;
	GameObjectType_version(SpawnLevelQuotaTriggerType_VA) = 1u;
	GameObjectType_flags(SpawnLevelQuotaTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[9] = SpawnLevelQuotaTriggerType_VA;
}

/* Initializes an ItemHeldTrigger by calling TriggerInitialize, installing the vtable and clearing the
   item field at +0x40 used by ItemHeldTrigger_StateMachine. */
void ItemHeldTriggerConstruct(uint32_t data, uint32_t handle, uint32_t trigger, uint32_t entry)
{
	uint32_t data_2 = 0, handle_2 = 0, item_held_trigger = 0, item_held_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	data_2 = data;
	item_held_trigger = trigger;
	handle_2 = handle;
	TriggerInitialize(handle_2, item_held_trigger, data_2);
	item_held_trigger_2 = trigger;
	MEM32(Trigger_name_VA(item_held_trigger_2)) = MEM32(ItemHeldTriggerNameText_VA);
	MEM32(Trigger_name_VA(item_held_trigger_2) + 0x4u) = MEM32(ItemHeldTriggerNameText_VA + 0x4u);
	MEM16(Trigger_name_VA(item_held_trigger_2) + 0x8u) = MEM16(ItemHeldTriggerNameText_VA + 0x8u);
	ItemHeldTrigger_item_handle(trigger) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* ItemHeldTrigger step: gets Players(0), resolves the object it holds through ObjectHandleIsAlive and
   GameObjectFromHandle, compares its +0x190 item against the field at +0x40 and calls TriggerFlagSet or
   TriggerFlagClear to set or clear the trigger. */
void ItemHeldTriggerUpdate(uint32_t trigger, uint32_t data)
{
	uint32_t zero = 0;
	uint32_t eax = 0, edx = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, item_handle = 0, item_held_trigger = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0;
	uint32_t saved_trigger = 0, saved_data = 0;

	saved_data = data;
	player_handle = Players(0);
	if (player_handle == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		return;
	}
	player_handle_2 = player_handle;
	ObjectHandleIsAlive(player_handle_2, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		return;
	}
	player_handle_3 = Players(0);
	edx = GameObjectLastHandle;
	if (player_handle_3 != edx)
	{
		player_handle_2 = player_handle_3;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		player_handle_3 = Players(0);
		edx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != edx)
	{
		if (player_handle_3 != edx)
		{
			player_handle_2 = player_handle_3;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = player_2;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = player_2;
	if (eax == 0u)
	{
		MEM32(saved_data) = Trigger_state(trigger);
		return;
	}
	item_handle = ItemHeldTrigger_item_handle(trigger);
	if (item_handle != 0u)
	{
		zero = MEM32(eax + 0x190u) - item_handle == 0u;
		eax = zero;
	}
	else
	{
		zero = MEM32(eax + 0x190u) == 0u;
		eax = (item_handle & ~0xFFu) | (zero == 0u);
	}
	saved_trigger = trigger;
	if (eax != 0u)
	{
		item_held_trigger = saved_trigger;
		TriggerFlagSet(item_held_trigger);
		MEM32(saved_data) = Trigger_state(trigger);
		return;
	}
	item_held_trigger = saved_trigger;
	TriggerFlagClear(item_held_trigger);
	MEM32(saved_data) = Trigger_state(trigger);
}

/* The ItemHeldTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ItemHeldTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, item_held_trigger = 0, item_held_trigger_2 = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			item_held_trigger_2 = object;
			data_3 = data;
			ItemHeldTriggerUpdate(item_held_trigger_2, data_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	item_held_trigger = object;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	ItemHeldTriggerConstruct(data_2, handle, item_held_trigger, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the ItemHeldTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ItemHeldTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, trigger_file = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if ((int32_t)version_2 <= 0)
	{
		MEM32(edi + 0x40u) = 0u;
		eax = esi;
		return eax;
	}
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(edi + 0x40u) = eax;
	eax = esi;
	return eax;
}

/* Registers the ItemHeldTrigger type (Trigger 8), named "Item Held": fills its GameObjectType and stores
   it in its family. */
void ItemHeldTrigger_Register(uint32_t family)
{
	GameObjectType_size(ItemHeldTriggerType_VA) = 0x44u;
	GameObjectType_startup(ItemHeldTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(ItemHeldTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(ItemHeldTriggerType_VA) = 0x103AD0u;
	GameObjectType_load(ItemHeldTriggerType_VA) = 0x103B70u;
	GameObjectType_collect(ItemHeldTriggerType_VA) = 0xD3330u;
	GameObjectType_version(ItemHeldTriggerType_VA) = 1u;
	GameObjectType_flags(ItemHeldTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[8] = ItemHeldTriggerType_VA;
}

/* Calls TriggerInitialize with the trigger and its argument, then copies the constant block at 0x1A8678
   into the state in esi and sets the field at entry+0x18 to -1. */
void BooleanORTriggerStateInit(uint32_t data, uint32_t handle, uint32_t trigger, uint32_t entry)
{
	uint32_t data_2 = 0, handle_2 = 0, trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	data_2 = data;
	trigger_2 = trigger;
	handle_2 = handle;
	TriggerInitialize(handle_2, trigger_2, data_2);
	MEM32(Trigger_name_VA(trigger)) = MEM32(BooleanORTriggerNameText_VA);
	MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(BooleanORTriggerNameText_VA + 0x4u);
	MEM16(Trigger_name_VA(trigger) + 0x8u) = MEM16(BooleanORTriggerNameText_VA + 0x8u);
	MEM8(Trigger_name_VA(trigger) + 0xAu) = MEM8(BooleanORTriggerNameText_VA + 0xAu);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Walks the child list at trigger+0x34 (next at +0x38), sends message 0x1F40 to each child with
   GameObjectSendMessage and compares bit 2 of the child's field at +0x20 with bit 2 of the reply,
   finishing with TriggerFlagSet when a child differs or TriggerFlagClear when the list ends, and writing
   trigger+0x2C to the caller's out pointer. */
void BooleanORTriggerStateEvaluate(uint32_t ecx, uint32_t ebp, uint32_t esi, uint32_t trigger_handle, uint32_t arg0, uint32_t trigger, uint32_t data, uint32_t arg3, uint32_t arg4)
{
	uint8_t eax_2 = 0, ecx_2 = 0;
	uint32_t arg5 = 0, data_2 = 0, data_size = 0, eax = 0, ebp_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = trigger;
	MEM32(g_esp + 0xCu) = data;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 0x34u);
	if (esi_2 == 0u)
	{
		MEM32(MEM32(g_esp + 0x18u)) = MEM32(ebp_2 + 0x2Cu);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	for (;;)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		eax = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = trigger_handle;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x1F40u;
		MEM32(g_esp + 0x28u) = 0u;
		message_id = MEM32(g_esp);
		sender = MEM32(g_esp + 4u);
		receiver = MEM32(g_esp + 8u);
		data_2 = MEM32(g_esp + 0xCu);
		data_size = MEM32(g_esp + 0x10u);
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data_2, data_size, arg5, &eax, &ignored, &ignored_2, &esi_2);
		g_esp = g_esp + 0x14u;
		if (eax == 0u)
		{
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		if (esi_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		ecx_2 = (uint8_t)MEM32(eax + 0x20u);
		eax_2 = MEM8(g_esp + 0x14u);
		t1 = ecx_2 & 2u;
		MEM32(g_esp + 8u) = t1;
		if (t1 != 0u)
		{
			if ((eax_2 & 2u) == 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = trigger_handle;
				trigger = MEM32(g_esp + 4u);
				TriggerFlagSet(trigger);
				eax = MEM32(g_esp + 0x20u);
				g_esp = g_esp + 8u;
				MEM32(eax) = MEM32(ebp_2 + 0x2Cu);
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x18u;
				return;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		if ((eax_2 & 2u) == 0u)
		{
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = trigger_handle;
		trigger = MEM32(g_esp + 4u);
		TriggerFlagSet(trigger);
		eax = MEM32(g_esp + 0x20u);
		g_esp = g_esp + 8u;
		MEM32(eax) = MEM32(ebp_2 + 0x2Cu);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = trigger_handle;
	trigger = MEM32(g_esp + 4u);
	TriggerFlagClear(trigger);
	edx = MEM32(g_esp + 0x20u);
	g_esp = g_esp + 8u;
	MEM32(edx) = MEM32(ebp_2 + 0x2Cu);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
}

/* The BooleanORTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BooleanORTrigger_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, root_handle = 0, sender = 0, sender_2 = 0, time_2 = 0, trigger = 0, trigger_handle = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	sender = GameObjectMessage_sender(game_object_message);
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0x1F40u)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			root_handle = handle;
			TriggerDestroyTree(root_handle);
			eax = 1u;
			return eax;
		}
		sender_2 = sender;
		time_2 = time;
		data_3 = saved_data;
		game_object_entry_2 = game_object_entry;
		trigger_handle = handle;
		BooleanORTriggerStateEvaluate(handle, ebp, sender, trigger_handle, game_object_entry_2, object, data_3, time_2, sender_2);
		eax = 1u;
		return eax;
	}
	trigger = object;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	BooleanORTriggerStateInit(data_2, handle, trigger, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* Registers the BooleanORTrigger type (Trigger 7), named "Boolean OR": fills its GameObjectType and
   stores it in its family. */
void BooleanORTrigger_Register(uint32_t family)
{
	GameObjectType_version(BooleanORTriggerType_VA) = 0u;
	GameObjectType_flags(BooleanORTriggerType_VA) = 0u;
	GameObjectType_size(BooleanORTriggerType_VA) = 0x40u;
	GameObjectType_startup(BooleanORTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(BooleanORTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(BooleanORTriggerType_VA) = 0x103D50u;
	GameObjectType_load(BooleanORTriggerType_VA) = 0xD3240u;
	GameObjectType_collect(BooleanORTriggerType_VA) = 0xD3330u;
	GameObjectFamily_types(family)[7] = BooleanORTriggerType_VA;
}

/* Compares the packed value at state+0x40 with the fields of the struct in edx: if its type bits are 11
   with bit 0x800 set and it equals edx+8, or its type bits are 2 and it equals edx, it replaces the
   value with edx+0xC. */
void EntityHealthTriggerMatchCondition(uint32_t data, uint32_t trigger)
{
	uint32_t eax = 0, watched = 0;

	if (data == 0u)
		return;
	watched = EntityHealthTrigger_watched(trigger);
	eax = ((int32_t)watched >> 18) & 0x1Fu;
	if (eax == 0xBu && (watched & 0x3F800u) == 0x800u && watched == ObjectReplacedMessage_old_node(data))
	{
		EntityHealthTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
		return;
	}
	if (eax == 2u && watched == ObjectReplacedMessage_old_object(data))
		EntityHealthTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
}

/* Calls TriggerInitialize, copies the constant block at 0x1A8684 into the state in esi, sets state+0x44
   to 50 and state+0x48 to 1, and sets the field at entry+0x18 to -1. */
void EntityHealthTriggerStateInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, entity_health_trigger = 0, entity_health_trigger_2 = 0, handle_2 = 0, handle_3 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		entity_health_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, entity_health_trigger, data_2);
		entity_health_trigger_2 = trigger;
		MEM32(Trigger_name_VA(entity_health_trigger_2)) = MEM32(EntityHealthTriggerNameText_VA);
		MEM32(Trigger_name_VA(entity_health_trigger_2) + 0x4u) = MEM32(EntityHealthTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(entity_health_trigger_2) + 0x8u) = MEM32(EntityHealthTriggerNameText_VA + 0x8u);
		MEM16(Trigger_name_VA(entity_health_trigger_2) + 0xCu) = MEM16(EntityHealthTriggerNameText_VA + 0xCu);
		EntityHealthTrigger_percent(trigger) = 0x32;
		EntityHealthTrigger_below(trigger) = 1u;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Evaluates the target handle in esi+0x40 by its type field (2, 1, 5, 6, 0xB) against the threshold in
   esi+0x44, reading the target's value through GameObjectHandleGetMaxHitPoints,
   EntityAverageChildHealth, EntityAverageChildMaxHealth, NodeGetOwnPart and GameObjectHandleIsValid,
   then sets or clears the trigger state bit via TriggerFlagSet or TriggerFlagClear and copies the state
   at esi+0x2C into the caller's arg2. */
void EntityHealthTrigger_CheckCondition(uint32_t esi, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_health_trigger = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, watched = 0, watched_2 = 0;
	uint32_t stack = 0, stack_8 = 0, saved_data = 0;
	double f0 = 0;

	saved_data = data;
	MEM32(data) = Trigger_state(esi);
	watched = EntityHealthTrigger_watched(esi);
	ebx = 0u;
	stack_8 = 0u;
	stack = 0u;
	if (watched == 0u)
	{
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			entity_health_trigger = esi;
			TriggerFlagClear(entity_health_trigger);
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	ecx = ((int32_t)watched >> 18) & 0x1Fu;
	if (ecx != 2u)
	{
		if (ecx != 1u)
		{
			if (ecx != 5u)
			{
				if (ecx != 0xBu)
				{
					if (ecx != 6u)
						return;
					object_handle = watched;
					ItemIsAlive(object_handle, &eax, &ignored, &ignored_2);
					if (eax != 0u)
					{
						watched = EntityHealthTrigger_watched(esi);
						if (watched != GameObjectLastHandle)
						{
							handle = watched;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							edi = eax;
						}
						else
							edi = GameObjectLastObject;
						watched_2 = EntityHealthTrigger_watched(esi);
						f0 = GameObjectHandleGetMaxHitPoints(watched_2);
						edx = MEM32(edi + 0x48u);
						stack = edx;
						stack_8 = float_to_bits((float)f0);
					}
					else
					{
						if (EntityHealthTrigger_below(esi) == 0u)
						{
							if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
							{
								if (ebx == 0u)
								{
									if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
									{
										entity_health_trigger = esi;
										TriggerFlagClear(entity_health_trigger);
									}
									MEM32(saved_data) = Trigger_state(esi);
									return;
								}
							}
							if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagSet(entity_health_trigger);
								MEM32(saved_data) = Trigger_state(esi);
								return;
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						ebx = 1u;
					}
					if (EntityHealthTrigger_below(esi) == 0u)
					{
						if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
						{
							if (ebx == 0u)
							{
								if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
								{
									entity_health_trigger = esi;
									TriggerFlagClear(entity_health_trigger);
								}
								MEM32(saved_data) = Trigger_state(esi);
								return;
							}
						}
						if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagSet(entity_health_trigger);
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack))
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagSet(entity_health_trigger);
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((watched & 0x3F800u) != 0x7800u)
				{
					if (EntityHealthTrigger_below(esi) == 0u)
					{
						if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
						{
							if (ebx == 0u)
							{
								if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
								{
									entity_health_trigger = esi;
									TriggerFlagClear(entity_health_trigger);
								}
								MEM32(saved_data) = Trigger_state(esi);
								return;
							}
						}
					}
					else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
					{
						if (ebx == 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagSet(entity_health_trigger);
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				node_handle = watched;
				eax = NodeGetOwnPart(node_handle);
				if ((int32_t)MEM32(eax + 0x33Cu) <= 0)
				{
					if (MEM32(eax + 0x3CCu) != 0u)
					{
						if (EntityHealthTrigger_below(esi) == 0u || (int32_t)MEM32(eax + 0x350u) <= 0)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagSet(entity_health_trigger);
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if (EntityHealthTrigger_below(esi) == 0u || !((double)(int32_t)EntityHealthTrigger_percent(esi) <= 0.0001f))
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				watched_2 = EntityHealthTrigger_watched(esi);
				f0 = EntityAverageChildHealth(watched_2);
				stack = float_to_bits((float)f0);
				watched_2 = EntityHealthTrigger_watched(esi);
				f0 = EntityAverageChildMaxHealth(watched_2);
				stack_8 = float_to_bits((float)f0);
				if (EntityHealthTrigger_below(esi) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
					{
						if (ebx == 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
					}
				}
				else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if (watched != GameObjectLastHandle)
			{
				handle = watched;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			if (edi == 0u)
			{
				if (EntityHealthTrigger_below(esi) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
					{
						if (ebx == 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
					}
				}
				else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if (FLOAT_AT(edi + 0x34u) <= 0.0001f)
			{
				if (EntityHealthTrigger_below(esi) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
					{
						if (ebx == 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				ebx = 1u;
				if (EntityHealthTrigger_below(esi) == 0u)
				{
					if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
					{
						if (ebx == 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							{
								entity_health_trigger = esi;
								TriggerFlagClear(entity_health_trigger);
							}
							MEM32(saved_data) = Trigger_state(esi);
							return;
						}
					}
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack))
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagSet(entity_health_trigger);
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			watched_2 = EntityHealthTrigger_watched(esi);
			f0 = GameObjectHandleGetMaxHitPoints(watched_2);
			edx = MEM32(edi + 0x34u);
			stack = edx;
			stack_8 = float_to_bits((float)f0);
			if (EntityHealthTrigger_below(esi) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
				}
			}
			else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if (watched != GameObjectLastHandle)
		{
			handle = watched;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			ebp = eax;
		}
		else
			ebp = GameObjectLastObject;
		object_handle = MEM32(ebp + 0x44u);
		eax = GameObjectHandleIsValid(object_handle);
		if (eax == 0u)
		{
			if (EntityHealthTrigger_below(esi) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			ebx = 1u;
			if (EntityHealthTrigger_below(esi) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack))
			{
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if (ebx == 0u)
			{
				if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagClear(entity_health_trigger);
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		eax = MEM32(ebp + 0x44u);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi == 0u)
		{
			if (EntityHealthTrigger_below(esi) == 0u)
			{
				if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
				{
					if (ebx == 0u)
					{
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						{
							entity_health_trigger = esi;
							TriggerFlagClear(entity_health_trigger);
						}
						MEM32(saved_data) = Trigger_state(esi);
						return;
					}
				}
			}
			else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagSet(entity_health_trigger);
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		edx = MEM32(ebp + 0x44u);
		object_handle = edx;
		f0 = GameObjectHandleGetMaxHitPoints(object_handle);
		stack = MEM32(edi + 0x174u);
		stack_8 = float_to_bits((float)f0);
		if (EntityHealthTrigger_below(esi) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
			}
		}
		else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
		{
			if (ebx == 0u)
			{
				if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagClear(entity_health_trigger);
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			entity_health_trigger = esi;
			TriggerFlagSet(entity_health_trigger);
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	object_handle = watched;
	eax = GameObjectHandleIsValid(object_handle);
	if (eax == 0u)
	{
		if (EntityHealthTrigger_below(esi) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		ebx = 1u;
		if (EntityHealthTrigger_below(esi) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if (x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack))
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if (ebx == 0u)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagClear(entity_health_trigger);
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			entity_health_trigger = esi;
			TriggerFlagSet(entity_health_trigger);
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	watched = EntityHealthTrigger_watched(esi);
	if (watched != GameObjectLastHandle)
	{
		handle = watched;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
	{
		if (EntityHealthTrigger_below(esi) == 0u)
		{
			if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
			{
				if (ebx == 0u)
				{
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
					{
						entity_health_trigger = esi;
						TriggerFlagClear(entity_health_trigger);
					}
					MEM32(saved_data) = Trigger_state(esi);
					return;
				}
			}
		}
		else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
		{
			if (ebx == 0u)
			{
				if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagClear(entity_health_trigger);
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagSet(entity_health_trigger);
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			entity_health_trigger = esi;
			TriggerFlagSet(entity_health_trigger);
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	edx = EntityHealthTrigger_watched(esi);
	object_handle = edx;
	f0 = GameObjectHandleGetMaxHitPoints(object_handle);
	stack = MEM32(edi + 0x174u);
	stack_8 = float_to_bits((float)f0);
	if (EntityHealthTrigger_below(esi) == 0u)
	{
		if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) < x87_float(stack)))
		{
			if (ebx == 0u)
			{
				if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
				{
					entity_health_trigger = esi;
					TriggerFlagClear(entity_health_trigger);
				}
				MEM32(saved_data) = Trigger_state(esi);
				return;
			}
		}
	}
	else if (!(x87_round(x87_round((double)(int32_t)EntityHealthTrigger_percent(esi) * x87_float(stack_8)) * 0.01f) > x87_float(stack)))
	{
		if (ebx == 0u)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				entity_health_trigger = esi;
				TriggerFlagClear(entity_health_trigger);
			}
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
		{
			entity_health_trigger = esi;
			TriggerFlagSet(entity_health_trigger);
			MEM32(saved_data) = Trigger_state(esi);
			return;
		}
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
	{
		entity_health_trigger = esi;
		TriggerFlagSet(entity_health_trigger);
		MEM32(saved_data) = Trigger_state(esi);
		return;
	}
	MEM32(saved_data) = Trigger_state(esi);
}

/* The EntityHealthTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EntityHealthTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, entity_health_trigger = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, root_handle = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			entity_health_trigger = object;
			data_3 = data;
			EntityHealthTrigger_CheckCondition(entity_health_trigger, data_3);
			eax = 1u;
			return eax;
		}
		if (id == 0xF009u)
		{
			entity_health_trigger = object;
			data_4 = data;
			EntityHealthTriggerMatchCondition(data_4, entity_health_trigger);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	entity_health_trigger = object;
	handle_2 = handle;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	EntityHealthTriggerStateInit(data_2, entity_health_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the EntityHealthTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EntityHealthTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, edi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, to = 0, trigger_file = 0, version_2 = 0;
	uint32_t saved_eax = 0, stack = 0;
	double f0 = 0, f0_2 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	ebx = edi + 0x44u;
	to = ebx;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001042C6u, 2, file, to);
	ignored_2 = g_edx;
	to = edi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001042D0u, 2, file, to);
	ignored_2 = g_edx;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(edi + 0x40u) = eax;
	if ((int32_t)version_2 >= 1)
	{
		eax = saved_eax;
		return eax;
	}
	if ((eax & 0x7C0000u) != 0x80000u)
	{
		MEM32(ebx) = 0u;
		eax = saved_eax;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		MEM32(ebx) = 0u;
		eax = saved_eax;
		return eax;
	}
	object_handle = MEM32(edi + 0x40u);
	f0 = GameObjectHandleGetMaxHitPoints(object_handle);
	stack = float_to_bits((float)f0);
	if (f0 > 0.0f)
	{
		f0_2 = (double)(int32_t)MEM32(ebx);
		if (x87_float(stack) > f0_2)
		{
			MEM32(ebx) = x87_ftol(x87_round(x87_round(f0_2 / x87_float(stack)) * 1e+02));
			eax = saved_eax;
			return eax;
		}
	}
	eax = saved_eax;
	MEM32(ebx) = 0x32u;
	return eax;
}

/* Registers the EntityHealthTrigger type (Trigger 6), named "Entity Health": fills its GameObjectType
   and stores it in its family. */
void EntityHealthTrigger_Register(uint32_t family)
{
	GameObjectType_size(EntityHealthTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(EntityHealthTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(EntityHealthTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(EntityHealthTriggerType_VA) = 0x1041A0u;
	GameObjectType_load(EntityHealthTriggerType_VA) = 0x104270u;
	GameObjectType_collect(EntityHealthTriggerType_VA) = 0xD3330u;
	GameObjectType_version(EntityHealthTriggerType_VA) = 1u;
	GameObjectType_flags(EntityHealthTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[6] = EntityHealthTriggerType_VA;
}

/* Starts a SpawnStateTrigger: TriggerInitialize, the name "Spawn State", no spawn group (+0x40), mode 1
   (+0x48), count 0 (+0x44). */
void SpawnStateTriggerInitialize(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t handle_2 = 0, handle_3 = 0, spawn_state_trigger = 0, spawn_state_trigger_2 = 0, trigger_start = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		trigger_start = data;
		handle_2 = handle;
		spawn_state_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, spawn_state_trigger, trigger_start);
		spawn_state_trigger_2 = trigger;
		MEM32(Trigger_name_VA(spawn_state_trigger_2)) = MEM32(SpawnStateTriggerNameText_VA);
		MEM32(Trigger_name_VA(spawn_state_trigger_2) + 0x4u) = MEM32(SpawnStateTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(spawn_state_trigger_2) + 0x8u) = MEM32(SpawnStateTriggerNameText_VA + 0x8u);
		SpawnStateTrigger_spawn_group(trigger) = 0u;
		SpawnStateTrigger_condition(trigger) = 1;
		SpawnStateTrigger_count(trigger) = 0;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* The SpawnStateTrigger's update (message 8000): when its spawn group node (+0x40, a node of class 0xF)
   is in the state its mode (+0x48) asks, sets the trigger's flag (TriggerFlagSet), else clears it. Mode
   0 the group's path is done, 1 it has spawned and none of its children is active, 2 it has spawned, 3
   at most the count at +0x44 of its children are active. */
void SpawnStateTriggerUpdate(uint32_t data, uint32_t spawn_trigger)
{
	uint32_t condition = 0, eax = 0, edi = 0, spawn_group = 0, spawn_group_2 = 0, spawn_group_node_handle = 0, spawn_state_trigger = 0;

	MEM32(data) = Trigger_state(spawn_trigger);
	spawn_group = SpawnStateTrigger_spawn_group(spawn_trigger);
	if (spawn_group == 0u || (spawn_group & 0x3F800u) != 0x7800u)
	{
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	}
	condition = SpawnStateTrigger_condition(spawn_trigger);
	if (condition > 3u)
	{
		if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagClear(spawn_state_trigger);
		}
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	}
	switch (condition)
	{
	case 0:
		spawn_group_node_handle = spawn_group;
		eax = NodeGetOwnPart(spawn_group_node_handle);
		spawn_group_2 = SpawnStateTrigger_spawn_group(spawn_trigger);
		edi = eax;
		eax = NodeGetState(spawn_group_2);
		if (eax == 1u || (int32_t)MEM32(edi + 0x350u) > 0)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagSet(spawn_state_trigger);
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagClear(spawn_state_trigger);
		}
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	case 2:
		spawn_group_node_handle = spawn_group;
		eax = SpawnGroupNodeHasSpawnedAll(spawn_group_node_handle);
		if (eax != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagSet(spawn_state_trigger);
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagClear(spawn_state_trigger);
		}
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	case 1:
		spawn_group_node_handle = spawn_group;
		eax = SpawnGroupNodeHasSpawnedAll(spawn_group_node_handle);
		if (eax == 0u)
		{
			if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
			{
				spawn_state_trigger = spawn_trigger;
				TriggerFlagClear(spawn_state_trigger);
			}
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		spawn_group_2 = SpawnStateTrigger_spawn_group(spawn_trigger);
		eax = SpawnGroupNodeHasNoneAlive(spawn_group_2);
		if (eax != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagSet(spawn_state_trigger);
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagClear(spawn_state_trigger);
		}
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	case 3:
		spawn_group_node_handle = spawn_group;
		eax = SpawnGroupNodeHasSpawnedAll(spawn_group_node_handle);
		if (eax == 0u)
		{
			if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
			{
				spawn_state_trigger = spawn_trigger;
				TriggerFlagClear(spawn_state_trigger);
			}
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		spawn_group_2 = SpawnStateTrigger_spawn_group(spawn_trigger);
		eax = SpawnGroupNodeCountAlive(spawn_group_2);
		if ((int32_t)eax <= SpawnStateTrigger_count(spawn_trigger))
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagSet(spawn_state_trigger);
			MEM32(data) = Trigger_state(spawn_trigger);
			return;
		}
		if ((MEM8(Trigger_state_VA(spawn_trigger)) & 2u) != 0u)
		{
			spawn_state_trigger = spawn_trigger;
			TriggerFlagClear(spawn_state_trigger);
		}
		MEM32(data) = Trigger_state(spawn_trigger);
		return;
	}
}

/* The SpawnStateTrigger's state machine, for messages of class 0x7FFF: creation (0xFFF9) runs
   SpawnStateTriggerInitialize, the update message 0x1F40 runs SpawnStateTriggerUpdate, destruction
   (0xFFFA) runs TriggerDestroyTree, and 0xFFFF and 0xFFFE are answered 1 with nothing done; any other
   message answers 0. */
uint32_t SpawnStateTrigger_StateMachine(uint32_t arg0, uint32_t object, uint32_t state, uint32_t message, uint32_t arg4)
{
	uint32_t data = 0, data_2 = 0, eax = 0, ecx = 0, edx = 0, entry = 0, game_object_message = 0, handle = 0, id = 0, root_handle = 0, spawn_state_trigger = 0;

	edx = arg0;
	game_object_message = message;
	ecx = MEM32(edx);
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			data_2 = arg4;
			spawn_state_trigger = object;
			SpawnStateTriggerUpdate(data_2, spawn_state_trigger);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = ecx;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	spawn_state_trigger = object;
	data = arg4;
	handle = ecx;
	entry = edx;
	SpawnStateTriggerInitialize(data, spawn_state_trigger, entry, handle);
	eax = 1u;
	return eax;
}

/* Reads a SpawnStateTrigger from a level: the trigger's own record, its mode (+0x48), the spawn group
   node it watches (+0x40) and, from version 1, the count of the mode that compares one (+0x44). Hands
   back its handle. */
uint32_t SpawnStateTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebx = eax;
	if (ebx == 0u)
		return eax;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001045FFu, 2, file, to);
	ignored_2 = g_edx;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi + 0x40u) = eax;
	if ((int32_t)version_2 > 0)
	{
		to = esi + 0x44u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x00104619u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = ebx;
	return eax;
}

/* Registers the SpawnStateTrigger type (Trigger 5), named "Spawn State": fills its GameObjectType and
   stores it in its family. */
void SpawnStateTrigger_Register(uint32_t family)
{
	GameObjectType_size(SpawnStateTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(SpawnStateTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(SpawnStateTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(SpawnStateTriggerType_VA) = 0x104510u;
	GameObjectType_load(SpawnStateTriggerType_VA) = 0x1045B0u;
	GameObjectType_collect(SpawnStateTriggerType_VA) = 0x2C360u;
	GameObjectType_version(SpawnStateTriggerType_VA) = 1u;
	GameObjectType_flags(SpawnStateTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[5] = SpawnStateTriggerType_VA;
}

/* Initializes an OnTimeTrigger object by calling the base constructor, setting its vtable and clearing
   its object handle, time and flag fields. */
void OnTimeTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, on_time_trigger = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		on_time_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, on_time_trigger, data_2);
		MEM32(Trigger_name_VA(trigger)) = MEM32(OnTimeTriggerNameText_VA);
		MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(OnTimeTriggerNameText_VA + 0x4u);
		OnTimeTrigger_timer(trigger) = 0;
		OnTimeTrigger_time(trigger) = 0;
		OnTimeTrigger_at_least(trigger) = 1u;
		OnTimeTrigger_component_timer(trigger) = 0u;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Updates an OnTimeTrigger by resolving its target object, comparing its time against the object's value
   and calling the trigger state transition functions. */
void OnTimeTrigger_Update(uint32_t data, uint32_t trigger)
{
	uint32_t at_least = 0, eax = 0, edi = 0, handle = 0, ignored = 0, ignored_2 = 0, mission_timer = 0, object_group_component_handle = 0, object_group_component_handle_2 = 0, object_handle = 0, on_time_trigger = 0, owner = 0, owner_2 = 0, timer_slot = 0;

	edi = OnTimeTrigger_timer(trigger);
	MEM32(data) = Trigger_state(trigger);
	if (OnTimeTrigger_component_timer(trigger) != 0u)
	{
		owner_2 = Trigger_owner(trigger);
		if ((owner_2 & 0x7C0000u) != 0x1C0000u)
		{
			object_handle = owner_2;
			object_group_component_handle_2 = TriggerFindComponent(object_handle);
			if (object_group_component_handle_2 != GameObjectLastHandle)
			{
				owner = Trigger_owner(trigger);
				object_group_component_handle_2 = TriggerFindComponent(owner);
				object_group_component_handle = object_group_component_handle_2;
				GameObjectFromHandle(object_group_component_handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
		}
		else if (owner_2 != GameObjectLastHandle)
		{
			handle = owner_2;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
			edi = MEM32(eax + OnTimeTrigger_timer(trigger) * 4u + 0xA04u);
	}
	timer_slot = edi;
	mission_timer = TimerGet(timer_slot);
	if (mission_timer == 0u || MissionTimer_running(mission_timer) == 0u)
	{
		on_time_trigger = trigger;
		TriggerFlagClear(on_time_trigger);
		return;
	}
	at_least = OnTimeTrigger_at_least(trigger);
	if (at_least == 0u)
	{
		if (OnTimeTrigger_time(trigger) < MissionTimer_value(mission_timer))
		{
			on_time_trigger = trigger;
			TriggerFlagClear(on_time_trigger);
			return;
		}
		on_time_trigger = trigger;
		TriggerFlagSet(on_time_trigger);
		return;
	}
	if (OnTimeTrigger_time(trigger) <= MissionTimer_value(mission_timer))
	{
		on_time_trigger = trigger;
		TriggerFlagSet(on_time_trigger);
		return;
	}
	if (at_least != 0u)
	{
		on_time_trigger = trigger;
		TriggerFlagClear(on_time_trigger);
		return;
	}
	if (OnTimeTrigger_time(trigger) < MissionTimer_value(mission_timer))
	{
		on_time_trigger = trigger;
		TriggerFlagClear(on_time_trigger);
		return;
	}
	on_time_trigger = trigger;
	TriggerFlagSet(on_time_trigger);
}

/* The OnTimeTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OnTimeTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, on_time_trigger = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			on_time_trigger = object;
			data_2 = data;
			OnTimeTrigger_Update(data_2, on_time_trigger);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	on_time_trigger = object;
	data_3 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	OnTimeTrigger_Init(data_3, on_time_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the OnTimeTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OnTimeTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebx = eax;
	if (ebx == 0u)
		return eax;
	if (ebx == GameObjectLastHandle)
	{
		esi = GameObjectLastObject;
		to = esi + 0x40u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010488Fu, 2, file, to);
		ignored_2 = g_edx;
		to = esi + 0x44u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x00104899u, 2, file, to);
		ignored_2 = g_edx;
		to = esi + 0x48u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x001048A3u, 2, file, to);
		ignored_2 = g_edx;
		if ((int32_t)version_2 < 1)
		{
			MEM32(esi + 0x4Cu) = 0u;
			eax = ebx;
			return eax;
		}
		to = esi + 0x4Cu;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x001048B5u, 2, file, to);
		ignored_2 = g_edx;
		eax = ebx;
		return eax;
	}
	handle = ebx;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	esi = eax;
	to = esi + 0x40u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0010488Fu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x44u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00104899u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001048A3u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 < 1)
	{
		MEM32(esi + 0x4Cu) = 0u;
		eax = ebx;
		return eax;
	}
	to = esi + 0x4Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001048B5u, 2, file, to);
	ignored_2 = g_edx;
	eax = ebx;
	return eax;
}

/* Registers the OnTimeTrigger type (Trigger 4), named "On Time": fills its GameObjectType and stores it
   in its family. */
void OnTimeTrigger_Register(uint32_t family)
{
	GameObjectType_size(OnTimeTriggerType_VA) = 0x50u;
	GameObjectType_startup(OnTimeTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(OnTimeTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(OnTimeTriggerType_VA) = 0x1047A0u;
	GameObjectType_load(OnTimeTriggerType_VA) = 0x104840u;
	GameObjectType_collect(OnTimeTriggerType_VA) = 0xD3330u;
	GameObjectType_version(OnTimeTriggerType_VA) = 1u;
	GameObjectType_flags(OnTimeTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[4] = OnTimeTriggerType_VA;
}

/* Initializes an ObjectiveStateTrigger object by calling the base constructor, setting its vtable and
   clearing its objective state fields. */
void ObjectiveStateTrigger_Init(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t handle)
{
	uint32_t data_2 = 0, handle_2 = 0, handle_3 = 0, objective_state_trigger = 0, objective_state_trigger_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		handle_2 = handle;
		objective_state_trigger = trigger;
		handle_3 = handle_2;
		TriggerInitialize(handle_3, objective_state_trigger, data_2);
		objective_state_trigger_2 = trigger;
		MEM32(Trigger_name_VA(objective_state_trigger_2)) = MEM32(ObjectiveStateTriggerNameText_VA);
		MEM32(Trigger_name_VA(objective_state_trigger_2) + 0x4u) = MEM32(ObjectiveStateTriggerNameText_VA + 0x4u);
		MEM32(Trigger_name_VA(objective_state_trigger_2) + 0x8u) = MEM32(ObjectiveStateTriggerNameText_VA + 0x8u);
		MEM32(Trigger_name_VA(objective_state_trigger_2) + 0xCu) = MEM32(ObjectiveStateTriggerNameText_VA + 0xCu);
		ObjectiveStateTrigger_objective(trigger) = 0;
		MEM32(trigger + 0x44u) = 1u;
		ObjectiveStateTrigger_state(trigger) = 0;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Updates an ObjectiveStateTrigger by checking the objective state from ObjectiveGetEntry and calling
   the trigger state transition functions. */
void ObjectiveStateTrigger_Update(uint32_t data, uint32_t trigger)
{
	uint32_t objective = 0, objective_2 = 0, objective_state_trigger = 0, state = 0;
	uint32_t saved_trigger = 0;

	MEM32(data) = Trigger_state(trigger);
	objective = ObjectiveStateTrigger_objective(trigger);
	objective_2 = ObjectiveGetEntry(objective);
	state = ObjectiveStateTrigger_state(trigger);
	if (state != 2u)
	{
		if (Objective_has_result(objective_2) != 0u && ((state == 0u && (uint32_t)Objective_result(objective_2) != 0u) || (state == 1u && (uint32_t)Objective_result(objective_2) == 0u)))
		{
			objective_state_trigger = trigger;
			TriggerFlagSet(objective_state_trigger);
			MEM32(data) = Trigger_state(trigger);
			return;
		}
		saved_trigger = trigger;
		objective_state_trigger = saved_trigger;
		TriggerFlagClear(objective_state_trigger);
		MEM32(data) = Trigger_state(trigger);
		return;
	}
	saved_trigger = trigger;
	if (Objective_has_result(objective_2) != 0u)
	{
		objective_state_trigger = saved_trigger;
		TriggerFlagClear(objective_state_trigger);
		MEM32(data) = Trigger_state(trigger);
		return;
	}
	objective_state_trigger = saved_trigger;
	TriggerFlagSet(objective_state_trigger);
	MEM32(data) = Trigger_state(trigger);
}

/* The ObjectiveStateTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectiveStateTrigger_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, objective_state_trigger = 0, root_handle = 0;

	game_object_entry = entry;
	game_object_message = message;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x1F40u)
		{
			objective_state_trigger = object;
			data_3 = data;
			ObjectiveStateTrigger_Update(data_3, objective_state_trigger);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		root_handle = handle;
		TriggerDestroyTree(root_handle);
		eax = 1u;
		return eax;
	}
	objective_state_trigger = object;
	data_2 = data;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	ObjectiveStateTrigger_Init(data_2, objective_state_trigger, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the ObjectiveStateTrigger type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectiveStateTrigger_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, to = 0, trigger_file = 0;
	uint32_t saved_version = 0;

	saved_version = version;
	file_2 = file;
	trigger_file = file_2;
	eax = BooleanTrigger_Load(trigger_file, type);
	ebp = eax;
	if (ebp == 0u)
		return eax;
	if (ebp == GameObjectLastHandle)
	{
		esi = GameObjectLastObject;
		to = esi + 0x40u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x00104AEEu, 2, file, to);
		ignored_2 = g_edx;
		ebx = esi + 0x44u;
		to = ebx;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x00104AF8u, 2, file, to);
		ignored_2 = g_edx;
		if ((int32_t)saved_version < 1)
		{
			zero = MEM32(ebx) == 0u;
			eax = ebp;
			MEM32(esi + 0x48u) = zero;
			return eax;
		}
		to = esi + 0x48u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x00104B0Eu, 2, file, to);
		ignored_2 = g_edx;
		eax = ebp;
		return eax;
	}
	handle = ebp;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	esi = eax;
	to = esi + 0x40u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00104AEEu, 2, file, to);
	ignored_2 = g_edx;
	ebx = esi + 0x44u;
	to = ebx;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00104AF8u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)saved_version < 1)
	{
		zero = MEM32(ebx) == 0u;
		eax = ebp;
		MEM32(esi + 0x48u) = zero;
		return eax;
	}
	to = esi + 0x48u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00104B0Eu, 2, file, to);
	ignored_2 = g_edx;
	eax = ebp;
	return eax;
}

/* Registers the ObjectiveStateTrigger type (Trigger 2), named "Objective State": fills its
   GameObjectType and stores it in its family. */
void ObjectiveStateTrigger_Register(uint32_t family)
{
	GameObjectType_size(ObjectiveStateTriggerType_VA) = 0x4Cu;
	GameObjectType_startup(ObjectiveStateTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(ObjectiveStateTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(ObjectiveStateTriggerType_VA) = 0x104A00u;
	GameObjectType_load(ObjectiveStateTriggerType_VA) = 0x104AA0u;
	GameObjectType_collect(ObjectiveStateTriggerType_VA) = 0xD3330u;
	GameObjectType_version(ObjectiveStateTriggerType_VA) = 1u;
	GameObjectType_flags(ObjectiveStateTriggerType_VA) = 0u;
	GameObjectFamily_types(family)[2] = ObjectiveStateTriggerType_VA;
}

/* Updates a BooleanANDTrigger by walking its child list, sending GameObjectSendMessage and calling the
   trigger state transition functions based on the children's flag bits. */
void BooleanANDTrigger_Update(uint32_t ecx, uint32_t ebp, uint32_t esi, uint32_t trigger_handle, uint32_t arg0, uint32_t trigger, uint32_t data, uint32_t arg3, uint32_t arg4)
{
	uint8_t eax_2 = 0, ecx_2 = 0;
	uint32_t arg5 = 0, data_2 = 0, data_size = 0, eax = 0, ebp_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = trigger;
	MEM32(g_esp + 0xCu) = data;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 0x34u);
	if (esi_2 == 0u)
	{
		MEM32(MEM32(g_esp + 0x18u)) = MEM32(ebp_2 + 0x2Cu);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	for (;;)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		eax = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = trigger_handle;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x1F40u;
		MEM32(g_esp + 0x28u) = 0u;
		message_id = MEM32(g_esp);
		sender = MEM32(g_esp + 4u);
		receiver = MEM32(g_esp + 8u);
		data_2 = MEM32(g_esp + 0xCu);
		data_size = MEM32(g_esp + 0x10u);
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data_2, data_size, arg5, &eax, &ignored, &ignored_2, &esi_2);
		g_esp = g_esp + 0x14u;
		if (eax == 0u)
		{
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		if (esi_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		ecx_2 = (uint8_t)MEM32(eax + 0x20u);
		eax_2 = MEM8(g_esp + 0x14u);
		t1 = ecx_2 & 2u;
		MEM32(g_esp + 8u) = t1;
		if (t1 == 0u)
		{
			if ((eax_2 & 2u) == 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = trigger_handle;
				trigger = MEM32(g_esp + 4u);
				TriggerFlagClear(trigger);
				edx = MEM32(g_esp + 0x20u);
				g_esp = g_esp + 8u;
				MEM32(edx) = MEM32(ebp_2 + 0x2Cu);
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x18u;
				return;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		if ((eax_2 & 2u) == 0u)
		{
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			esi_2 = MEM32(eax + 0x38u);
			if (esi_2 == 0u)
				break;
			continue;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = trigger_handle;
		trigger = MEM32(g_esp + 4u);
		TriggerFlagClear(trigger);
		edx = MEM32(g_esp + 0x20u);
		g_esp = g_esp + 8u;
		MEM32(edx) = MEM32(ebp_2 + 0x2Cu);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = trigger_handle;
	trigger = MEM32(g_esp + 4u);
	TriggerFlagSet(trigger);
	eax = MEM32(g_esp + 0x20u);
	g_esp = g_esp + 8u;
	MEM32(eax) = MEM32(ebp_2 + 0x2Cu);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
}

/* The BooleanANDTrigger type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BooleanANDTrigger_StateMachine(uint32_t ebp, uint32_t esi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, root_handle = 0, sender = 0, sender_2 = 0, time_2 = 0, time_3 = 0, trigger = 0, trigger_2 = 0;

	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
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
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0x1F40u)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			root_handle = handle;
			TriggerDestroyTree(root_handle);
			eax = 1u;
			return eax;
		}
		data_3 = data;
		sender_2 = sender;
		time_2 = time;
		time_3 = time_2;
		data_2 = data_3;
		game_object_entry_2 = game_object_entry;
		BooleanANDTrigger_Update(time_2, ebp, esi, handle, game_object_entry_2, object, data_2, time_3, sender_2);
		eax = 1u;
		return eax;
	}
	trigger = object;
	data_2 = data;
	trigger_2 = trigger;
	handle_2 = handle;
	TriggerInitialize(handle_2, trigger_2, data_2);
	MEM32(Trigger_name_VA(trigger)) = MEM32(BooleanANDTriggerNameText_VA);
	MEM32(Trigger_name_VA(trigger) + 0x4u) = MEM32(BooleanANDTriggerNameText_VA + 0x4u);
	MEM32(Trigger_name_VA(trigger) + 0x8u) = MEM32(BooleanANDTriggerNameText_VA + 0x8u);
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Registers the BooleanANDTrigger type (Trigger 0), named "Boolean AND": fills its GameObjectType and
   stores it in its family. */
void BooleanANDTrigger_Register(uint32_t family)
{
	GameObjectType_version(BooleanANDTriggerType_VA) = 0u;
	GameObjectType_flags(BooleanANDTriggerType_VA) = 0u;
	GameObjectType_size(BooleanANDTriggerType_VA) = 0x40u;
	GameObjectType_startup(BooleanANDTriggerType_VA) = 0x59010u;
	GameObjectType_shutdown(BooleanANDTriggerType_VA) = 0x59010u;
	GameObjectType_state_machine(BooleanANDTriggerType_VA) = 0x104C60u;
	GameObjectType_load(BooleanANDTriggerType_VA) = 0xD3240u;
	GameObjectType_collect(BooleanANDTriggerType_VA) = 0xD3330u;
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
	PlayerProximityTriggerUpdate(g_ebx, g_ebp, g_esi, ARG32(2));
	g_esp += 4u;
}

void PlayerProximityTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerProximityTrigger_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	BooleanORTriggerStateEvaluate(g_ecx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanORTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BooleanORTrigger_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	BooleanANDTrigger_Update(g_ecx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BooleanANDTrigger_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BooleanANDTrigger_StateMachine(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
