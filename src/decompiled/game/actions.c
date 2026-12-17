/**
 *    Name:        game/actions.c
 *    Description: the game's actions, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets up the Action family with GameObjectFamily_name set to ActionText and its 0x25 action types via
   NodeStateAction_Register and the other Action_Register calls, then calls GameObjectRegisterFamily. */
void ActionFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ActionFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(ActionFamily_VA) = ActionText_VA;
	GameObjectFamily_startup(ActionFamily_VA) = 0u;
	GameObjectFamily_shutdown(ActionFamily_VA) = 0u;
	GameObjectFamily_version(ActionFamily_VA) = 0u;
	GameObjectFamily_type_count(ActionFamily_VA) = 0x25u;
	NodeStateAction_Register(ActionFamily_VA);
	AIEnabledAction_Register(ActionFamily_VA);
	AIAssignPathAction_Register(ActionFamily_VA);
	LogTextAction_Register(ActionFamily_VA);
	OrientSpawnAction_Register(ActionFamily_VA);
	ApplyDamageAction_Register(ActionFamily_VA);
	PostObjectiveAction_Register(ActionFamily_VA);
	CompleteObjectiveAction_Register(ActionFamily_VA);
	SetClearTimerAction_Register(ActionFamily_VA);
	FreezePlayerAction_Register(ActionFamily_VA);
	LoadMapAction_Register(ActionFamily_VA);
	PlayerAction_Register(ActionFamily_VA);
	SetObjectivePosAction_Register(ActionFamily_VA);
	EnableAIChannelAction_Register(ActionFamily_VA);
	KillAIChannelAction_Register(ActionFamily_VA);
	AIAssignBFOAction_Register(ActionFamily_VA);
	AISetGridNavAction_Register(ActionFamily_VA);
	SpawnAction_Register(ActionFamily_VA);
	AISetImmobileAction_Register(ActionFamily_VA);
	AISetThemeAction_Register(ActionFamily_VA);
	SetVisibilityAction_Register(ActionFamily_VA);
	SetCollisionAction_Register(ActionFamily_VA);
	AISetTransformAction_Register(ActionFamily_VA);
	AILandAction_Register(ActionFamily_VA);
	ResetSpawnAction_Register(ActionFamily_VA);
	AITakeOffAction_Register(ActionFamily_VA);
	SetKeyValAction_Register(ActionFamily_VA);
	QueueIMusicAction_Register(ActionFamily_VA);
	AISetHUDVisibleAction_Register(ActionFamily_VA);
	AIActivateWeaponSetAction_Register(ActionFamily_VA);
	SetHealthAction_Register(ActionFamily_VA);
	MovePlayerAction_Register(ActionFamily_VA);
	RumbleAction_Register(ActionFamily_VA);
	DisableControllerItemsAction_Register(ActionFamily_VA);
	CyclopsDoorsAction_Register(ActionFamily_VA);
	GameObjectRegisterFamily(9u, ActionFamily_VA, &ignored, &ignored_2);
}

/* What GameSystemsShutdown calls for the Action types: 35 calls of DoNothing, one for each of the 35
   types the family registers. */
void ActionTypesShutdown(void)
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
	DoNothing();
	DoNothing();
	DoNothing();
}

typedef volatile struct
{
	uint32_t data;
} AIEnabledAction_Load_Locals;

/* Reads an object of the AIEnabledAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIEnabledAction_Load(uint32_t ecx, uint32_t load_file, uint32_t load_type)
{
	AIEnabledAction_Load_Locals *local = NULL;
	uint32_t action = 0, action_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, load_file_2 = 0, object = 0, object_2 = 0, object_handle = 0, object_handle_2 = 0, type = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (AIEnabledAction_Load_Locals *)XBOX_PTR(frame);
	local->data = ecx;
	load_file_2 = load_file;
	type = load_type;
	local->data = 0u;
	object_handle = GameObjectCreateInFile(load_file_2, 9u, type, frame, 4u);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		g_esp = g_esp + 4u;
		return object_handle;
	}
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &action, &ignored, &ignored_2);
	else
		action = GameObjectLastObject;
	vcFileReadBytes(load_file_2, action, 0x40u);
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action_2 = object;
	}
	else
		action_2 = GameObjectLastObject;
	GameObjectLoad(load_file_2, &object_handle, &ignored_2);
	MEM32(action_2 + 0x48u) = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action_2 = object;
	}
	else
		action_2 = GameObjectLastObject;
	GameObjectLoad(load_file_2, &object_handle, &ignored_2);
	MEM32(action_2 + 0x4Cu) = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		object_2 = object;
		GameObjectLoad(load_file_2, &object_handle, &ignored_2);
		MEM32(object_2 + 0x44u) = object_handle;
		g_esp = g_esp + 4u;
		return object_handle_2;
	}
	action_2 = GameObjectLastObject;
	GameObjectLoad(load_file_2, &object_handle, &ignored_2);
	MEM32(action_2 + 0x44u) = object_handle;
	g_esp = g_esp + 4u;
	return object_handle_2;
}

/* Collects what an object of any Action type refers to that has to be saved (GameObjectCollect). */
uint32_t Action_Collect(uint32_t action_handle, uint32_t changed)
{
	uint32_t action = 0, action_handle_2 = 0, changed_2 = 0, changed_3 = 0, changed_4 = 0, changed_bits = 0, ignored = 0, ignored_2 = 0, object = 0;

	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle_2, &object, &ignored, &ignored_2);
		action = object;
	}
	else
		action = GameObjectLastObject;
	changed_3 = changed;
	changed_2 = GameObjectCollect(MEM32(action + 0x4Cu), changed_3);
	changed_4 = changed_2;
	changed_bits = GameObjectCollect(MEM32(action + 0x48u), changed_3);
	changed_bits |= changed_4;
	return changed_bits;
}

/* Resolves the handle with GameObjectFromHandle and clears the object's action-list fields 0x44, 0x48,
   0x4C and flags field 0x40. */
void ActionClear(uint32_t action_handle)
{
	uint32_t action = 0, action_handle_2 = 0, ignored = 0, ignored_2 = 0;

	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle_2, &action, &ignored, &ignored_2);
		Action_component(action) = 0u;
		Action_target(action) = 0u;
		Action_second_target(action) = 0u;
		Action_done(action) = 0u;
		return;
	}
	action = GameObjectLastObject;
	Action_component(action) = 0u;
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
}

/* Resolves the handle with GameObjectFromHandle and unlinks the action node node from the object's
   action-list fields 0x48 and 0x4C. */
uint32_t ActionRetarget(uint32_t action_handle, uint32_t node)
{
	uint32_t action = 0, action_handle_2 = 0, ignored = 0, ignored_2 = 0, node_2 = 0;

	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(action_handle_2, &action, &ignored, &ignored_2);
	else
		action = GameObjectLastObject;
	if (action != 0u)
	{
		node_2 = node;
		if (Action_target(action) == MEM32(node_2 + 8u))
		{
			Action_target(action) = MEM32(node_2 + 0xCu);
			if (Action_second_target(action) == MEM32(node_2))
				Action_second_target(action) = MEM32(node_2 + 4u);
		}
	}
	return action;
}

/* Unlinks the action node action from the object's action-list fields 0x48 and 0x4C, taking the object
   pointer directly instead of a handle. */
void ObjectRemoveAction(uint32_t object, uint32_t action)
{
	uint32_t action_2 = 0;

	action_2 = action;
	if (MEM32(object + 0x48u) == MEM32(Action_name_VA(action_2) + 0x8u))
	{
		MEM32(object + 0x48u) = MEM32(Action_name_VA(action_2) + 0xCu);
		if (MEM32(object + 0x4Cu) == MEM32(Action_name_VA(action_2)))
			MEM32(object + 0x4Cu) = MEM32(Action_name_VA(action_2) + 0x4u);
	}
}

/* Offsets every spawn point in a counted list of 0x30-byte records by the position difference between
   two objects and then calls GameObjectMoveTo, as used by OrientSpawnActionSpawn. */
void OrientSpawnActionOffsetSpawnPositions(uint32_t node_handle, uint32_t points, uint32_t new_position)
{
	uint32_t frame = 0, i = 0, ignored = 0, ignored_2 = 0, new_position_2 = 0, point_list = 0, point_offset = 0, position = 0, position_delta = 0, position_delta_2 = 0, spawn_group_node = 0, spawn_group_node_handle = 0, spawn_point = 0, spawn_point_2 = 0;
	uint32_t stack = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	point_list = points;
	if (point_list != 0u)
	{
		spawn_group_node_handle = node_handle;
		if (spawn_group_node_handle == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		if (spawn_group_node_handle != GameObjectLastHandle)
			GameObjectFromHandle(spawn_group_node_handle, &spawn_group_node, &ignored, &ignored_2);
		else
			spawn_group_node = GameObjectLastObject;
		new_position_2 = new_position;
		position = spawn_group_node + 0x7Cu;
		position_delta = frame;
		f1 = x87_round(FLOAT_AT(new_position_2 + 4u) - FLOAT_AT(position + 4u));
		t1 = x87_round(FLOAT_AT(new_position_2 + 8u) - FLOAT_AT(position + 8u));
		MEMF(position_delta) = (float)x87_round(FLOAT_AT(new_position_2) - FLOAT_AT(position));
		MEMF(position_delta + 4u) = (float)f1;
		MEMF(position_delta + 8u) = (float)t1;
		i = 0u;
		if ((int32_t)MEM32(point_list) <= 0)
		{
			GameObjectMoveTo(i, spawn_group_node_handle, new_position);
			g_esp = g_esp + 0xCu;
			return;
		}
		stack = frame;
		point_offset = 0u;
		do
		{
			spawn_point = MEM32(point_list + 8u) + point_offset;
			spawn_point_2 = spawn_point;
			position_delta_2 = stack;
			f1 = x87_round(FLOAT_AT(spawn_point_2 + 4u) + FLOAT_AT(position_delta_2 + 4u));
			t2 = x87_round(FLOAT_AT(spawn_point_2 + 8u) + FLOAT_AT(position_delta_2 + 8u));
			MEMF(spawn_point) = (float)x87_round(FLOAT_AT(spawn_point_2) + FLOAT_AT(position_delta_2));
			MEMF(spawn_point + 4u) = (float)f1;
			MEMF(spawn_point + 8u) = (float)t2;
			point_offset += 0x30u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(point_list));
		GameObjectMoveTo(i, spawn_group_node_handle, new_position);
		g_esp = g_esp + 0xCu;
		return;
	}
	g_esp = g_esp + 0xCu;
}

/* Copies the template at 0x1A5E24 into the object, clears fields 0x40/0x48/0x4C, sets 0x50 to 1 and
   entry+0x18 to -1. */
void CyclopsDoorsActionStateReset(uint32_t action, uint32_t entry)
{
	uint32_t cyclops_doors_action = 0;

	cyclops_doors_action = action;
	MEM32(Action_name_VA(cyclops_doors_action)) = MEM32(CyclopsDoorsActionNameText_VA);
	MEM32(Action_name_VA(cyclops_doors_action) + 0x4u) = MEM32(CyclopsDoorsActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(cyclops_doors_action) + 0x8u) = MEM32(CyclopsDoorsActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(cyclops_doors_action) + 0xCu) = MEM16(CyclopsDoorsActionNameText_VA + 0xCu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	CyclopsDoorsAction_open(action) = 1u;
	GameObjectEntry_timer(entry) = -1;
}

typedef volatile struct
{
	uint32_t data;
} CyclopsDoorsActionStateCheckAndNotify_Locals;

/* When the object's 0x40 flag is clear, looks up the handle at 0x48 with
   PlayerStandInEntityNodeGetObject, and if its type bits match 0x80000/0xC800 sends
   GameObjectSendMessage 0x3EC with the inverse of the 0x50 flag, then sets 0x40. */
void CyclopsDoorsActionStateCheckAndNotify(uint32_t ecx, uint32_t action, uint32_t handle)
{
	CyclopsDoorsActionStateCheckAndNotify_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t carried_object = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, target = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (CyclopsDoorsActionStateCheckAndNotify_Locals *)XBOX_PTR(frame);
	local->data = ecx;
	if (Action_done(action) == 0u)
	{
		target = Action_target(action);
		if (target != 0u)
		{
			PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored);
			if ((carried_object & 0x7C0000u) == 0x80000u && (carried_object & 0x3F800u) == 0xC800u)
			{
				zero = CyclopsDoorsAction_open(action) == 0u;
				local->data = zero == 0u;
				GameObjectSendMessage(0x3ECu, handle, carried_object, frame, 4u, 0u, &ignored_2, &ignored, &ignored_3);
			}
			Action_done(action) = 1u;
		}
	}
	g_esp = g_esp + 4u;
}

/* Builds the door's status string with crt_sprintf using the format at 0x1A5E34, picking OpenText_VA or
   CloseText_VA from the object's 0x50 flag and the target name from the handle at 0x48 via
   NodeFormatNameAndIndex. */
void CyclopsDoorsActionFormatStatusText(uint32_t edx, uint32_t action, uint32_t text)
{
	uint32_t node_text = 0, open_close_text = 0, target = 0;
	uint32_t text_2 = 0;

	text_2 = text;
	open_close_text = OpenText_VA;
	if (CyclopsDoorsAction_open(action) == 0u)
		open_close_text = CloseText_VA;
	target = Action_target(action);
	if (target == 0u)
		node_text = NotAssignedText_VA;
	else
		NodeFormatNameAndIndex(target, &node_text, &edx);
	g_edx = edx;
	x86_call(crt_sprintf, 0x000DE8CBu, 5, text_2, CyclopsDoorsActionStatusFormat_VA, action, node_text, open_close_text);
}

/* The CyclopsDoorsAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CyclopsDoorsAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t cyclops_doors_action = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		CyclopsDoorsActionStateReset(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		cyclops_doors_action = object;
		CyclopsDoorsActionStateCheckAndNotify(handle, cyclops_doors_action, handle);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id == 0x232Au)
	{
		CyclopsDoorsActionFormatStatusText(game_object_entry, object, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	return 1u;
}

/* Registers the CyclopsDoorsAction type (Action 36), named "Cyclops Doors": fills its GameObjectType and
   stores it in its family. */
void CyclopsDoorsAction_Register(uint32_t family)
{
	GameObjectType_version(CyclopsDoorsActionType_VA) = 0u;
	GameObjectType_flags(CyclopsDoorsActionType_VA) = 0u;
	GameObjectType_size(CyclopsDoorsActionType_VA) = 0x54u;
	GameObjectType_startup(CyclopsDoorsActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(CyclopsDoorsActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(CyclopsDoorsActionType_VA) = CyclopsDoorsAction_StateMachine_VA;
	GameObjectType_load(CyclopsDoorsActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(CyclopsDoorsActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[36] = CyclopsDoorsActionType_VA;
}

/* Reads the bitmask at esi+0x50 and ORs each set bit into the matching ControllerItemsDisabled_VA flag
   (ControllerItems_b, y, white_black_right_thumb, right_stick, dpad_left, dpad_up_down, dpad_right,
   triggers, a, left_x, left_y), then marks the action done at esi+0x40. */
void ControllerItemsDisableFromMask(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t a_off = 0, b_off = 0, dpad_left_off = 0, dpad_right_off = 0, dpad_up_down_off = 0, items = 0, left_x_off = 0, left_y_off = 0, right_stick_off = 0, triggers_off = 0, white_black_right_thumb_off = 0, y_off = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	if (Action_done(object) != 0u)
		return;
	items = DisableControllerItemsAction_items(object);
	if (items == 0u)
	{
		ControllerItemsDisabledClear();
		Action_done(object) = 1u;
		return;
	}
	t1 = items & 1u;
	overflow = 0u;
	zero = t1 == 0u;
	negative = t1 >> 7;
	b_off = ControllerItems_b(ControllerItemsDisabled_VA);
	ControllerItems_x(ControllerItemsDisabled_VA) = ControllerItems_x(ControllerItemsDisabled_VA) | (((negative ^ overflow) | zero) == 0u);
	t2 = MEM8(DisableControllerItemsAction_items_VA(object)) & 2u;
	overflow = 0u;
	zero = t2 == 0u;
	negative = t2 >> 7;
	y_off = ControllerItems_y(ControllerItemsDisabled_VA);
	ControllerItems_b(ControllerItemsDisabled_VA) = b_off | (((negative ^ overflow) | zero) == 0u);
	t3 = MEM8(DisableControllerItemsAction_items_VA(object)) & 4u;
	overflow = 0u;
	zero = t3 == 0u;
	negative = t3 >> 7;
	white_black_right_thumb_off = ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA);
	ControllerItems_y(ControllerItemsDisabled_VA) = y_off | (((negative ^ overflow) | zero) == 0u);
	t4 = MEM8(DisableControllerItemsAction_items_VA(object)) & 8u;
	overflow = 0u;
	zero = t4 == 0u;
	negative = t4 >> 7;
	right_stick_off = ControllerItems_right_stick(ControllerItemsDisabled_VA);
	ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) = white_black_right_thumb_off | (((negative ^ overflow) | zero) == 0u);
	t5 = MEM8(DisableControllerItemsAction_items_VA(object)) & 0x10u;
	overflow = 0u;
	zero = t5 == 0u;
	negative = t5 >> 7;
	dpad_left_off = ControllerItems_dpad_left(ControllerItemsDisabled_VA);
	ControllerItems_right_stick(ControllerItemsDisabled_VA) = right_stick_off | (((negative ^ overflow) | zero) == 0u);
	t6 = MEM8(DisableControllerItemsAction_items_VA(object)) & 0x20u;
	overflow = 0u;
	zero = t6 == 0u;
	negative = t6 >> 7;
	dpad_up_down_off = ControllerItems_dpad_up_down(ControllerItemsDisabled_VA);
	ControllerItems_dpad_left(ControllerItemsDisabled_VA) = dpad_left_off | (((negative ^ overflow) | zero) == 0u);
	t7 = MEM8(DisableControllerItemsAction_items_VA(object)) & 0x40u;
	overflow = 0u;
	zero = t7 == 0u;
	negative = t7 >> 7;
	dpad_right_off = ControllerItems_dpad_right(ControllerItemsDisabled_VA);
	ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) = dpad_up_down_off | (((negative ^ overflow) | zero) == 0u);
	t8 = DisableControllerItemsAction_items(object) & 0x80u;
	overflow = 0u;
	zero = t8 == 0u;
	negative = t8 >> 31;
	triggers_off = ControllerItems_triggers(ControllerItemsDisabled_VA);
	ControllerItems_dpad_right(ControllerItemsDisabled_VA) = dpad_right_off | (((negative ^ overflow) | zero) == 0u);
	t9 = DisableControllerItemsAction_items(object) & 0x100u;
	overflow = 0u;
	zero = t9 == 0u;
	negative = t9 >> 31;
	a_off = ControllerItems_a(ControllerItemsDisabled_VA);
	ControllerItems_triggers(ControllerItemsDisabled_VA) = triggers_off | (((negative ^ overflow) | zero) == 0u);
	t10 = DisableControllerItemsAction_items(object) & 0x200u;
	overflow = 0u;
	zero = t10 == 0u;
	negative = t10 >> 31;
	left_x_off = ControllerItems_left_x(ControllerItemsDisabled_VA);
	ControllerItems_a(ControllerItemsDisabled_VA) = a_off | (((negative ^ overflow) | zero) == 0u);
	t11 = DisableControllerItemsAction_items(object) & 0x400u;
	overflow = 0u;
	zero = t11 == 0u;
	negative = t11 >> 31;
	left_y_off = ControllerItems_left_y(ControllerItemsDisabled_VA);
	ControllerItems_left_x(ControllerItemsDisabled_VA) = left_x_off | (((negative ^ overflow) | zero) == 0u);
	t12 = DisableControllerItemsAction_items(object) & 0x800u;
	overflow = 0u;
	zero = t12 == 0u;
	negative = t12 >> 31;
	ControllerItems_left_y(ControllerItemsDisabled_VA) = left_y_off | (((negative ^ overflow) | zero) == 0u);
	Action_done(object) = 1u;
}

/* The DisableControllerItemsAction type's state machine: how its objects answer each message in each
   state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t DisableControllerItemsAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t disable_controller_items_action = 0, disable_controller_items_action_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2328u)
		{
			ControllerItemsDisableFromMask(object);
			return 1u;
		}
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	disable_controller_items_action = object;
	disable_controller_items_action_2 = disable_controller_items_action;
	x86_rep_movs32(disable_controller_items_action_2, DisableControllerItemsText_VA, 6u);
	MEM8(Action_name_VA(disable_controller_items_action_2) + 0x18u) = MEM8(DisableControllerItemsText_VA + 0x18u);
	Action_target(disable_controller_items_action) = 0u;
	Action_second_target(disable_controller_items_action) = 0u;
	Action_done(disable_controller_items_action) = 0u;
	DisableControllerItemsAction_items(disable_controller_items_action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the DisableControllerItemsAction type (Action 35), named "Disable Controller Items": fills
   its GameObjectType and stores it in its family. */
void DisableControllerItemsAction_Register(uint32_t family)
{
	GameObjectType_size(DisableControllerItemsActionType_VA) = 0x54u;
	GameObjectType_startup(DisableControllerItemsActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(DisableControllerItemsActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(DisableControllerItemsActionType_VA) = DisableControllerItemsAction_StateMachine_VA;
	GameObjectType_load(DisableControllerItemsActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(DisableControllerItemsActionType_VA) = Action_Collect_VA;
	GameObjectType_version(DisableControllerItemsActionType_VA) = 1u;
	GameObjectType_flags(DisableControllerItemsActionType_VA) = 0u;
	GameObjectFamily_types(family)[35] = DisableControllerItemsActionType_VA;
}

/* From RumbleAction_StateMachine, enables vibration via vcPadSetVibrationEnabled when VibrationOn is set
   and applies the motor strengths at esi+0x54/0x58 through vcPadRumbleStart, looping over all four
   motors when esi+0x5C is -1. */
void RumbleActionApplyVibration(uint32_t action)
{
	uint32_t effect = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad = 0;

	if (Action_done(action) != 0u)
		return;
	if (RumbleAction_enable(action) == 0u)
	{
		vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint32_t)VibrationOn == 0u)
		return;
	vcPadSetVibrationEnabled(1u, &ignored, &ignored_2, &ignored_3);
	effect = RumbleAction_effect(action);
	if (effect == 0u)
		return;
	pad = RumbleAction_pad(action);
	if (pad != 0xFFFFFFFFu)
	{
		vcPadRumbleStart(pad, effect, RumbleAction_strength(action), &ignored, &ignored_2);
		return;
	}
	i = 0u;
	do
	{
		vcPadRumbleStart(i, RumbleAction_effect(action), RumbleAction_strength(action), &ignored, &ignored_2);
		i++;
	} while ((int32_t)i < 4);
}

/* Formats the rumble motor values at eax+0x54/0x58/0x5C into the buffer ecx with crt_sprintf, or copies
   the default description string from 0x1A5EA0 when eax+0x50 is zero. */
uint32_t RumbleActionFormatDescription(uint32_t action, uint32_t text)
{
	uint32_t eax = 0, pad = 0;

	if (RumbleAction_enable(action) != 0u)
	{
		pad = RumbleAction_pad(action);
		g_edx = pad;
		eax = x86_call(crt_sprintf, 0x000DED68u, 5, text, RumbleActionDescriptionFormat_VA, RumbleAction_effect(action), pad, RumbleAction_strength(action));
		return eax;
	}
	MEM32(text) = MEM32(DisableRumbleText_VA);
	MEM32(text + 4u) = MEM32(DisableRumbleText_VA + 0x4u);
	action = MEM32(DisableRumbleText_VA + 0x8u);
	MEM32(text + 8u) = action;
	MEM32(text + 0xCu) = MEM32(DisableRumbleText_VA + 0xCu);
	action = (action & ~0xFFu) | MEM8(DisableRumbleText_VA + 0x10u);
	MEM8(text + 0x10u) = action;
	return action;
}

/* The RumbleAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RumbleAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action = 0, game_object_entry = 0, game_object_message = 0, id = 0, rumble_action = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			RumbleActionApplyVibration(object);
			return 1u;
		}
		if (id == 0x232Au)
		{
			action = object;
			RumbleActionFormatDescription(action, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	rumble_action = object;
	MEM32(Action_name_VA(rumble_action)) = MEM32(RumbleActionNameText_VA);
	MEM32(Action_name_VA(rumble_action) + 0x4u) = MEM32(RumbleActionNameText_VA + 0x4u);
	RumbleAction_effect(rumble_action) = 0;
	RumbleAction_strength(rumble_action) = 0;
	RumbleAction_enable(rumble_action) = 1u;
	RumbleAction_pad(rumble_action) = 0;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an object of the RumbleAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t RumbleAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = AIEnabledAction_Load(family_version, file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action = object;
	}
	else
		action = GameObjectLastObject;
	vcFileReadU32(file_2, action + 0x54u);
	vcFileReadU32(file_2, action + 0x58u);
	vcFileReadU32(file_2, action + 0x50u);
	return object_handle_2;
}

/* Registers the RumbleAction type (Action 34), named "Rumble!": fills its GameObjectType and stores it
   in its family. */
void RumbleAction_Register(uint32_t family)
{
	GameObjectType_size(RumbleActionType_VA) = 0x60u;
	GameObjectType_startup(RumbleActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(RumbleActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(RumbleActionType_VA) = RumbleAction_StateMachine_VA;
	GameObjectType_load(RumbleActionType_VA) = RumbleAction_Load_VA;
	GameObjectType_collect(RumbleActionType_VA) = Action_Collect_VA;
	GameObjectType_version(RumbleActionType_VA) = 1u;
	GameObjectType_flags(RumbleActionType_VA) = 0u;
	GameObjectFamily_types(family)[34] = RumbleActionType_VA;
}

typedef volatile struct
{
	union { uint32_t u; float f; } position;
	union { uint32_t u; float f; } at_4;
	union { uint32_t u; float f; } point_z;
	uint32_t matrix3x3_xx;
	uint32_t matrix3x3_xy;
	uint32_t matrix3x3_xz;
	uint32_t matrix3x3_yx;
	uint32_t matrix3x3_yy;
	uint32_t matrix3x3_yz;
	uint32_t matrix3x3_zx;
	uint32_t matrix3x3_zy;
	uint32_t matrix3x3_zz;
} MovePlayerActionMovePlayerToTarget_Locals;

/* Resolves the player GameObject through Players and GameObjectFromHandle, reads its transform with
   vcSceneObjectGetTransform, offsets it by the action's esi+0x50/0x54/0x58/0x5Cu values, transforms the
   point with MatrixSetHeadingPitch/SceneObjectSetTransform and writes the resulting position and
   orientation into the object. */
void MovePlayerActionMovePlayerToTarget(uint32_t object)
{
	MovePlayerActionMovePlayerToTarget_Locals *local = NULL;
	bool L_0DEF79 = false, L_0DEF84 = false;
	uint32_t ebx = 0, entity_handle = 0, esi = 0, frame = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, object_2 = 0, player = 0, player_handle = 0, target = 0;
	float point_x = 0, point_z = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (MovePlayerActionMovePlayerToTarget_Locals *)XBOX_PTR(frame);
	ebx = 0u;
	if (Action_done(object) != 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	player_handle = Players(0);
	if (Action_second_target(object) == player_handle)
	{
		last_handle = GameObjectLastHandle;
		if (player_handle != last_handle)
		{
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			player_handle = Players(0);
			last_handle = GameObjectLastHandle;
			esi = GameObjectLastObject;
		}
		else
		{
			esi = GameObjectLastObject;
			player = esi;
		}
		L_0DEF84 = Player_entity_handle(player) == last_handle;
		if (!L_0DEF84)
		{
			if (player_handle != last_handle)
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			else
				player = esi;
			entity_handle = Player_entity_handle(player);
			L_0DEF79 = true;
		}
	}
	if (!L_0DEF84)
	{
		if (!L_0DEF79)
			target = Action_target(object);
	}
	if (L_0DEF84 || L_0DEF79 || (target & 0x3F800u) == 0x800u)
	{
		if (!L_0DEF84)
		{
			if (!L_0DEF79)
			{
				PlayerStandInEntityNodeGetObject(target, &entity_handle, &ignored);
				if ((entity_handle & 0x7C0000u) != 0x80000u)
				{
					Action_done(object) = 1u;
					g_esp = g_esp + 0x30u;
					return;
				}
			}
			if (L_0DEF79 || entity_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(entity_handle, &object_2, &ignored, &ignored_2);
				esi = object_2;
			}
			else
				esi = GameObjectLastObject;
		}
		if (esi != ebx)
		{
			vcSceneObjectGetTransform(MEM32(esi + 0x194u), frame + 0xCu, frame);
			point_x = MovePlayerAction_point(object)[0];
			point_z = MovePlayerAction_point(object)[2];
			local->at_4.f = MovePlayerAction_point(object)[1];
			local->position.f = point_x;
			local->point_z.f = point_z;
			heading = MovePlayerAction_heading_BITS(object);
			local->at_4.f = (float)x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) + x87_float(local->at_4.u));
			MatrixSetHeadingPitch(frame + 0xCu, heading, ebx, &ignored_3, &ignored);
			SceneObjectSetTransform(MEM32(esi + 0x194u), frame + 0xCu, frame);
			MEM32(esi + 8u) = local->position.u;
			MEM32(esi + 0xCu) = local->at_4.u;
			MEM32(esi + 0x10u) = local->point_z.u;
			MEM32(esi + 0x30u) = local->matrix3x3_xx;
			MEM32(esi + 0x34u) = local->matrix3x3_xy;
			MEM32(esi + 0x38u) = local->matrix3x3_xz;
			MEM32(esi + 0x3Cu) = local->matrix3x3_yx;
			MEM32(esi + 0x40u) = local->matrix3x3_yy;
			MEM32(esi + 0x44u) = local->matrix3x3_yz;
			MEM32(esi + 0x48u) = local->matrix3x3_zx;
			MEM32(esi + 0x4Cu) = local->matrix3x3_zy;
			MEM32(esi + 0x50u) = local->matrix3x3_zz;
			MEM32(esi + 0x20u) = ebx;
			MEM32(esi + 0x2Cu) = ebx;
			MEM32(esi + 0x24u) = ebx;
			MEM32(esi + 0x28u) = ebx;
			MEM32(esi + 0x14u) = ebx;
			MEM32(esi + 0x18u) = ebx;
			MEM32(esi + 0x1Cu) = ebx;
		}
	}
	Action_done(object) = 1u;
	g_esp = g_esp + 0x30u;
}

/* The MovePlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MovePlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, move_player_action = 0, move_player_action_2 = 0;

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
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2328u)
		{
			MovePlayerActionMovePlayerToTarget(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	move_player_action = object;
	move_player_action_2 = move_player_action;
	MEM32(Action_name_VA(move_player_action_2)) = MEM32(MovePlayerActionNameText_VA);
	MEM32(Action_name_VA(move_player_action_2) + 0x4u) = MEM32(MovePlayerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(move_player_action_2) + 0x8u) = MEM32(MovePlayerActionNameText_VA + 0x8u);
	Action_target(move_player_action) = 0u;
	Action_second_target(move_player_action) = 0u;
	Action_done(move_player_action) = 0u;
	MovePlayerAction_point(move_player_action)[0] = 0.0f;
	MovePlayerAction_point(move_player_action)[1] = 0.0f;
	MovePlayerAction_point(move_player_action)[2] = 0.0f;
	MovePlayerAction_heading(move_player_action) = 0.0f;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an object of the MovePlayerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t MovePlayerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	file_2 = file;
	version_2 = version;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action = object;
	}
	else
		action = GameObjectLastObject;
	FileReadTriples(file_2, action + 0x50u, 3u, &ignored_3, &ignored_2);
	if ((int32_t)version_2 > 1)
		vcFileReadU32(file_2, action + 0x5Cu);
	return object_handle_2;
}

/* Registers the MovePlayerAction type (Action 32), named "Move Player": fills its GameObjectType and
   stores it in its family. */
void MovePlayerAction_Register(uint32_t family)
{
	GameObjectType_size(MovePlayerActionType_VA) = 0x60u;
	GameObjectType_startup(MovePlayerActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(MovePlayerActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(MovePlayerActionType_VA) = MovePlayerAction_StateMachine_VA;
	GameObjectType_load(MovePlayerActionType_VA) = MovePlayerAction_Load_VA;
	GameObjectType_collect(MovePlayerActionType_VA) = Action_Collect_VA;
	GameObjectType_version(MovePlayerActionType_VA) = 2u;
	GameObjectType_flags(MovePlayerActionType_VA) = 0u;
	GameObjectFamily_types(family)[32] = MovePlayerActionType_VA;
}

/* Calls ActionClear, copies the constants at 0x1A5EC0 into the action state, zeroes esi+0x4C/0x50 and
   sets the target at entry+0x18 to -1. */
void SetHealthActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t set_health_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	set_health_action = action;
	MEM32(Action_name_VA(set_health_action)) = MEM32(SetHealthActionNameText_VA);
	MEM32(Action_name_VA(set_health_action) + 0x4u) = MEM32(SetHealthActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(set_health_action) + 0x8u) = MEM16(SetHealthActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(set_health_action) + 0xAu) = MEM8(SetHealthActionNameText_VA + 0xAu);
	Action_second_target(action) = 0u;
	SetHealthAction_hit_points(action) = 0.0f;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Resolves the target object from the action's handle at +0x4C (dispatching on the handle's type bits
   18-22: type 5 writes +0x34, type 6 writes +0x48, types 1/2 write +0x174, and a 0x2C0000/0x7800 packed
   reference walks 100 entries of NodeGetOwnPart's result writing +0x174) and stores the action's value
   at +0x50 into it, then sets the done flag at +0x40. */
void SetHealthAction_Apply(uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, members_left = 0, object_2 = 0, own_part = 0, player = 0, second_target = 0, second_target_family = 0, target = 0;
	uint32_t t1 = 0;

	if (Action_done(object) != 0u)
		return;
	second_target = Action_second_target(object);
	second_target_family = ((int32_t)second_target >> 18) & 0x1Fu;
	if (second_target_family != 2u)
	{
		if (second_target_family != 1u)
		{
			if (second_target_family == 5u)
			{
				if (second_target != GameObjectLastHandle)
				{
					GameObjectFromHandle(second_target, &object_2, &ignored, &ignored_2);
					MEMF(object_2 + 0x34u) = SetHealthAction_hit_points(object);
					Action_done(object) = 1u;
					return;
				}
				MEMF(GameObjectLastObject + 0x34u) = SetHealthAction_hit_points(object);
				Action_done(object) = 1u;
				return;
			}
			target = Action_target(object);
			if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			{
				if (second_target_family != 6u)
				{
					Action_done(object) = 1u;
					return;
				}
				if (second_target == GameObjectLastHandle)
				{
					MEMF(GameObjectLastObject + 0x48u) = SetHealthAction_hit_points(object);
					Action_done(object) = 1u;
					return;
				}
				GameObjectFromHandle(second_target, &object_2, &ignored, &ignored_2);
				MEMF(object_2 + 0x48u) = SetHealthAction_hit_points(object);
				Action_done(object) = 1u;
				return;
			}
			own_part = NodeGetOwnPart(target);
			member_slot = own_part + 0x18u;
			members_left = 0x64u;
			do
			{
				if (MEM32(member_slot + 0x194u) != 0u)
				{
					member_handle = MEM32(member_slot);
					if (member_handle != GameObjectLastHandle)
						GameObjectFromHandle(member_handle, &entity, &ignored, &ignored_2);
					else
						entity = GameObjectLastObject;
					if (entity != 0u)
						MEMF(entity + 0x174u) = SetHealthAction_hit_points(object);
				}
				member_slot += 4u;
				t1 = members_left;
				members_left = t1 - 1u;
			} while (t1 != 1u);
			Action_done(object) = 1u;
			return;
		}
		if (second_target != GameObjectLastHandle)
			GameObjectFromHandle(second_target, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		if (player == 0u)
		{
			Action_done(object) = 1u;
			return;
		}
		entity_handle = MEM32(player + 0x44u);
		if (entity_handle != GameObjectLastHandle)
			GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		else
			entity = GameObjectLastObject;
		if (entity != 0u)
		{
			MEMF(entity + 0x174u) = SetHealthAction_hit_points(object);
			Action_done(object) = 1u;
			return;
		}
		Action_done(object) = 1u;
		return;
	}
	if (second_target != GameObjectLastHandle)
		GameObjectFromHandle(second_target, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		MEMF(entity + 0x174u) = SetHealthAction_hit_points(object);
		Action_done(object) = 1u;
		return;
	}
	Action_done(object) = 1u;
}

/* The SetHealthAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetHealthAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		SetHealthActionInit(handle, object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		SetHealthAction_Apply(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Loads an AI enabled action with AIEnabledAction_Load and, when the count it gives is at least 1, reads
   one more u32 from the file into the object's +0x50; the Load of NodeStateAction and SetHealthAction
   (AIEnabledActionLoadValueAlways reads it always). */
uint32_t AIEnabledActionLoadOptionalValue(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &action, &ignored, &ignored_2);
	else
		action = GameObjectLastObject;
	if ((int32_t)version_2 >= 1)
		vcFileReadU32(file_2, action + 0x50u);
	return object_handle_2;
}

/* Registers the SetHealthAction type (Action 31), named "Set Health": fills its GameObjectType and
   stores it in its family. */
void SetHealthAction_Register(uint32_t family)
{
	GameObjectType_size(SetHealthActionType_VA) = 0x54u;
	GameObjectType_startup(SetHealthActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetHealthActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetHealthActionType_VA) = SetHealthAction_StateMachine_VA;
	GameObjectType_load(SetHealthActionType_VA) = AIEnabledActionLoadOptionalValue_VA;
	GameObjectType_collect(SetHealthActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SetHealthActionType_VA) = 1u;
	GameObjectType_flags(SetHealthActionType_VA) = 0u;
	GameObjectFamily_types(family)[31] = SetHealthActionType_VA;
}

typedef volatile struct
{
	uint32_t data;
} AIActivateWeaponSetAction_Apply_Locals;

/* Reads the action's packed reference at +0x48 and, for the 0x2C0000/0x7800 form or the 0x800 form
   (resolving the object via PlayerStandInEntityNodeGetObject and GameObjectFromHandle, clearing bit 0x20
   of its +4 flags), sends message 0x3F1 with the action's +0x50 value, then sets the done flag at +0x40. */
void AIActivateWeaponSetAction_Apply(uint32_t ecx, uint32_t action)
{
	AIActivateWeaponSetAction_Apply_Locals *local = NULL;
	uint32_t carried_object = 0, carried_object_2 = 0, entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, target = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (AIActivateWeaponSetAction_Apply_Locals *)XBOX_PTR(frame);
	local->data = ecx;
	if (Action_done(action) != 0u)
	{
		g_esp = g_esp + 4u;
		return;
	}
	target = Action_target(action);
	if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
	{
		if ((target & 0x3F800u) == 0x800u)
		{
			PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored_2);
			carried_object_2 = carried_object;
			if ((carried_object_2 & 0x7C0000u) != 0x80000u || AIActivateWeaponSetAction_weapon_set(action) < 0)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if (carried_object_2 != GameObjectLastHandle)
				GameObjectFromHandle(carried_object_2, &entity, &ignored_2, &ignored_3);
			else
				entity = GameObjectLastObject;
			if (entity != 0u)
			{
				MEM32(entity + 4u) = MEM32(entity + 4u) & ~0x20u;
				local->data = AIActivateWeaponSetAction_weapon_set(action);
				GameObjectSendMessage(0x3F1u, carried_object_2, carried_object_2, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
			}
			Action_done(action) = 1u;
		}
		g_esp = g_esp + 4u;
		return;
	}
	local->data = AIActivateWeaponSetAction_weapon_set(action);
	GameObjectSendMessage(0x3F1u, target, target, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
	Action_done(action) = 1u;
	g_esp = g_esp + 4u;
}

/* The AIActivateWeaponSetAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIActivateWeaponSetAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ai_activate_weapon_set_action = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, name_cursor = 0;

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
		if (id == 0x2328u)
		{
			AIActivateWeaponSetAction_Apply(handle, object);
			return 1u;
		}
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	ai_activate_weapon_set_action = object;
	name_cursor = ai_activate_weapon_set_action;
	x86_rep_movs32(name_cursor, AIActivateWeaponSetText_VA, 5u);
	name_cursor += 0x14u;
	MEM16(name_cursor) = MEM16(AIActivateWeaponSetText_VA + 0x14u);
	MEM8(name_cursor + 2u) = MEM8(AIActivateWeaponSetText_VA + 0x16u);
	Action_target(ai_activate_weapon_set_action) = 0u;
	Action_second_target(ai_activate_weapon_set_action) = 0u;
	Action_done(ai_activate_weapon_set_action) = 0u;
	AIActivateWeaponSetAction_weapon_set(ai_activate_weapon_set_action) = 0;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the AIActivateWeaponSetAction type (Action 30), named "AI Activate Weapon Set": fills its
   GameObjectType and stores it in its family. */
void AIActivateWeaponSetAction_Register(uint32_t family)
{
	GameObjectType_size(AIActivateWeaponSetActionType_VA) = 0x54u;
	GameObjectType_startup(AIActivateWeaponSetActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AIActivateWeaponSetActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AIActivateWeaponSetActionType_VA) = AIActivateWeaponSetAction_StateMachine_VA;
	GameObjectType_load(AIActivateWeaponSetActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AIActivateWeaponSetActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AIActivateWeaponSetActionType_VA) = 1u;
	GameObjectType_flags(AIActivateWeaponSetActionType_VA) = 0u;
	GameObjectFamily_types(family)[30] = AIActivateWeaponSetActionType_VA;
}

/* Copies the default block at 0x1A5EE4..0x1A5EF4 into the action object and clears its
   +0x40/+0x48/+0x4C/+0x50 fields, setting the context's +0x18 to -1. */
void AISetHUDVisibleAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t ai_set_hud_visible_action = 0;

	ai_set_hud_visible_action = action;
	MEM32(Action_name_VA(ai_set_hud_visible_action)) = MEM32(AISetHUDVisibleActionNameText_VA);
	MEM32(Action_name_VA(ai_set_hud_visible_action) + 0x4u) = MEM32(AISetHUDVisibleActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_set_hud_visible_action) + 0x8u) = MEM32(AISetHUDVisibleActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(ai_set_hud_visible_action) + 0xCu) = MEM32(AISetHUDVisibleActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(ai_set_hud_visible_action) + 0x10u) = MEM16(AISetHUDVisibleActionNameText_VA + 0x10u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	AISetHUDVisibleAction_visible(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* The AISetHUDVisibleAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetHUDVisibleAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t zero = 0;
	uint32_t ai_set_hud_visible_action = 0, id = 0;

	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		AISetHUDVisibleAction_Init(object, entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		ai_set_hud_visible_action = object;
		if (Action_done(ai_set_hud_visible_action) != 0u)
			return 1u;
		HUDVisible = AISetHUDVisibleAction_visible(ai_set_hud_visible_action);
		return 1u;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
			return 0u;
		HUDVisible = 1u;
		return 1u;
	}
	ai_set_hud_visible_action = object;
	if (Action_done(ai_set_hud_visible_action) == 0u)
		return 1u;
	zero = AISetHUDVisibleAction_visible(ai_set_hud_visible_action) == 0u;
	HUDVisible = zero;
	return 1u;
}

/* Registers the AISetHUDVisibleAction type (Action 29), named "AI Set HUDVisible": fills its
   GameObjectType and stores it in its family. */
void AISetHUDVisibleAction_Register(uint32_t family)
{
	GameObjectType_size(AISetHUDVisibleActionType_VA) = 0x54u;
	GameObjectType_startup(AISetHUDVisibleActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AISetHUDVisibleActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AISetHUDVisibleActionType_VA) = AISetHUDVisibleAction_StateMachine_VA;
	GameObjectType_load(AISetHUDVisibleActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AISetHUDVisibleActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AISetHUDVisibleActionType_VA) = 1u;
	GameObjectType_flags(AISetHUDVisibleActionType_VA) = 0u;
	GameObjectFamily_types(family)[29] = AISetHUDVisibleActionType_VA;
}

/* The QueueIMusicAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t QueueIMusicAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t ecx = 0, id = 0, ignored = 0, level_handle = 0, queue_i_music_action = 0, queue_i_music_action_2 = 0, queue_i_music_action_3 = 0;

	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
				return 1u;
			return 0u;
		}
		queue_i_music_action_3 = object;
		ecx = 0u;
		if (Action_done(queue_i_music_action_3) != 0u || (uint32_t)LevelUsesAltMusic != ecx)
			return 1u;
		level_handle = LevelInPlay;
		LevelMusicPlayAction(level_handle, QueueIMusicAction_music(queue_i_music_action_3), &ignored, &level_handle);
		Action_done(queue_i_music_action_3) = 1u;
		return 1u;
	}
	queue_i_music_action = object;
	queue_i_music_action_2 = queue_i_music_action;
	MEM32(Action_name_VA(queue_i_music_action_2)) = MEM32(QueueIMusicActionNameText_VA);
	MEM32(Action_name_VA(queue_i_music_action_2) + 0x4u) = MEM32(QueueIMusicActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(queue_i_music_action_2) + 0x8u) = MEM32(QueueIMusicActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(queue_i_music_action_2) + 0xCu) = MEM16(QueueIMusicActionNameText_VA + 0xCu);
	Action_target(queue_i_music_action) = 0u;
	Action_second_target(queue_i_music_action) = 0u;
	Action_done(queue_i_music_action) = 0u;
	GameObjectEntry_timer(entry) = -1;
	return 1u;
}

/* Reads an object of the QueueIMusicAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t QueueIMusicAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &action, &ignored, &ignored_2);
	else
		action = GameObjectLastObject;
	if ((int32_t)version_2 > 1)
		vcFileReadU32(file_2, action + 0x50u);
	return object_handle_2;
}

/* Registers the QueueIMusicAction type (Action 28), named "Queue I-Music": fills its GameObjectType and
   stores it in its family. */
void QueueIMusicAction_Register(uint32_t family)
{
	GameObjectType_size(QueueIMusicActionType_VA) = 0x54u;
	GameObjectType_startup(QueueIMusicActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(QueueIMusicActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(QueueIMusicActionType_VA) = QueueIMusicAction_StateMachine_VA;
	GameObjectType_load(QueueIMusicActionType_VA) = QueueIMusicAction_Load_VA;
	GameObjectType_collect(QueueIMusicActionType_VA) = Action_Collect_VA;
	GameObjectType_version(QueueIMusicActionType_VA) = 2u;
	GameObjectType_flags(QueueIMusicActionType_VA) = 0u;
	GameObjectFamily_types(family)[28] = QueueIMusicActionType_VA;
}

/* Copies the default block at 0x1A5F08..0x1A5F12 into the action object, clears its +0x40 through +0x68
   fields, sets +0x6C to 1, and sets the context's +0x18 to -1. */
void SetKeyValAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t set_key_val_action = 0;

	set_key_val_action = action;
	MEM32(Action_name_VA(set_key_val_action)) = MEM32(SetKeyValActionNameText_VA);
	MEM32(Action_name_VA(set_key_val_action) + 0x4u) = MEM32(SetKeyValActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(set_key_val_action) + 0x8u) = MEM16(SetKeyValActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(set_key_val_action) + 0xAu) = MEM8(SetKeyValActionNameText_VA + 0xAu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	SetKeyValAction_counter(action) = 0;
	SetKeyValAction_value_int(action) = 0;
	SetKeyValAction_value_float(action) = 0.0f;
	SetKeyValAction_add_int(action) = 0;
	SetKeyValAction_add_float(action) = 0.0f;
	SetKeyValAction_set(action) = 0u;
	SetKeyValAction_use_handle(action) = 1u;
	SetKeyValAction_random(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the action's target from +0x50 (through StatsIndexFromHandle when +0x6C is set) and applies a
   value with StatsSetValue: the StatsGetSlot result's +4 float plus +0x60 and +8 plus +0x5C when +0x64
   is clear, the +0x58/+0x54 pair when +0x68 is clear, otherwise a vcRandom value in 1..+0x54, then sets
   the done flag at +0x40. */
void SetKeyValAction_Apply(uint32_t object)
{
	uint32_t counter_index = 0, random_number = 0, rolled_value = 0, stat_entry = 0, stat_index = 0;
	uint32_t count = 0;
	double f0 = 0;

	if (Action_done(object) != 0u)
		return;
	if (SetKeyValAction_use_handle(object) == 0u)
		counter_index = SetKeyValAction_counter(object);
	else
	{
		stat_index = StatsIndexFromHandle(SetKeyValAction_counter(object));
		counter_index = stat_index;
	}
	stat_entry = StatsGetSlot(counter_index);
	if (SetKeyValAction_set(object) == 0u)
	{
		if (stat_entry != 0u)
		{
			f0 = x87_round((double)StatEntry_sum(stat_entry) + (double)SetKeyValAction_add_float(object));
			count = (uint32_t)StatEntry_count(stat_entry) + SetKeyValAction_add_int(object);
			StatsSetValue(counter_index, float_to_bits((float)f0), count);
		}
		Action_done(object) = 1u;
		return;
	}
	if (SetKeyValAction_random(object) == 0u)
	{
		StatsSetValue(counter_index, SetKeyValAction_value_float_BITS(object), SetKeyValAction_value_int(object));
		Action_done(object) = 1u;
		return;
	}
	rolled_value = 0u;
	if (SetKeyValAction_value_int(object) > 0)
	{
		random_number = vcRandom();
		rolled_value = x86_urem64(0u, random_number, (uint32_t)SetKeyValAction_value_int(object)) + 1u;
	}
	f0 = (double)(int32_t)rolled_value;
	count = rolled_value;
	StatsSetValue(counter_index, float_to_bits((float)f0), count);
	Action_done(object) = 1u;
}

/* Formats the action's text with crt_sprintf: format 0x1A5F48 when +0x50 is -1, otherwise format
   0x1A5F14 with +0x50, the UserValText_VA or GlobalValText_VA base chosen by +0x6C, +0x54 and +0x5C. */
void SetKeyValAction_FormatText(uint32_t action, uint32_t edx, uint32_t text)
{
	uint32_t counter = 0, kind_text = 0;
	uint32_t t1 = 0;

	counter = SetKeyValAction_counter(action);
	if (counter == 0xFFFFFFFFu)
	{
		g_edx = edx;
		x86_call(crt_sprintf, 0x000DFBE4u, 3, text, 0x1A5F48u, action);
		return;
	}
	t1 = SetKeyValAction_use_handle(action);
	kind_text = UserValText_VA;
	if (t1 == 0u)
		kind_text = GlobalValText_VA;
	g_edx = kind_text;
	x86_call(crt_sprintf, 0x000DFC10u, 7, text, SetKeyValActionFormat_VA, action, counter, kind_text, SetKeyValAction_value_int(action), SetKeyValAction_add_int(action));
}

/* The SetKeyValAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetKeyValAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		SetKeyValAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		SetKeyValAction_Apply(object);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id == 0x232Au)
	{
		SetKeyValAction_FormatText(object, handle, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	return 1u;
}

/* Reads an object of the SetKeyValAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetKeyValAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action = object;
	}
	else
		action = GameObjectLastObject;
	vcFileReadU32(file_2, action + 0x50u);
	vcFileReadU32(file_2, action + 0x54u);
	vcFileReadU32(file_2, action + 0x58u);
	vcFileReadU32(file_2, action + 0x5Cu);
	vcFileReadU32(file_2, action + 0x60u);
	vcFileReadU32(file_2, action + 0x64u);
	vcFileReadU32(file_2, action + 0x6Cu);
	if ((int32_t)version_2 < 2)
	{
		MEM32(action + 0x68u) = 0u;
		return object_handle_2;
	}
	vcFileReadU32(file_2, action + 0x68u);
	return object_handle_2;
}

/* Registers the SetKeyValAction type (Action 26), named "Set KeyVal": fills its GameObjectType and
   stores it in its family. */
void SetKeyValAction_Register(uint32_t family)
{
	GameObjectType_size(SetKeyValActionType_VA) = 0x70u;
	GameObjectType_startup(SetKeyValActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetKeyValActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetKeyValActionType_VA) = SetKeyValAction_StateMachine_VA;
	GameObjectType_load(SetKeyValActionType_VA) = SetKeyValAction_Load_VA;
	GameObjectType_collect(SetKeyValActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SetKeyValActionType_VA) = 2u;
	GameObjectType_flags(SetKeyValActionType_VA) = 0u;
	GameObjectFamily_types(family)[26] = SetKeyValActionType_VA;
}

/* Copies the default block at 0x1A5F54..0x1A5F5E into the action object and clears its
   +0x40/+0x48/+0x4C/+0x50 fields, setting the context's +0x18 to -1. */
void AITakeOffAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t ai_take_off_action = 0;

	ai_take_off_action = action;
	MEM32(Action_name_VA(ai_take_off_action)) = MEM32(AITakeOffActionNameText_VA);
	MEM32(Action_name_VA(ai_take_off_action) + 0x4u) = MEM32(AITakeOffActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(ai_take_off_action) + 0x8u) = MEM16(AITakeOffActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(ai_take_off_action) + 0xAu) = MEM8(AITakeOffActionNameText_VA + 0xAu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	AITakeOffAction_place(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the action's target handle at offset 0x48 to a game object (via
   PlayerStandInEntityNodeGetObject and GameObjectFromHandle), and if the target and its EntityGetAI
   result exist, calls AIStartTakeOff with the object, the NodeGetOwnPart of the action's 0x50 field, and
   marks the action's 0x40 done flag. */
void AITakeOffAction_StartTakeOff(uint32_t action)
{
	uint32_t carried_object = 0, entity = 0, entity_ai = 0, entity_ai_3 = 0, ignored = 0, ignored_2 = 0, object = 0, own_part = 0, target_handle = 0;

	if (Action_done(action) != 0u)
		return;
	target_handle = Action_target(action);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
		return;
	if (target_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle, &object, &ignored, &ignored_2);
		entity = object;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		Action_done(action) = 1u;
	else
	{
		entity_ai_3 = EntityGetAI(entity);
		entity_ai = entity_ai_3;
		if (entity_ai != 0u)
		{
			own_part = NodeGetOwnPart(AITakeOffAction_place(action));
			AIStartTakeOff(entity_ai, entity, own_part);
			Action_done(action) = 1u;
			return;
		}
	}
}

/* The AITakeOffAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AITakeOffAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		AITakeOffAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		AITakeOffAction_StartTakeOff(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Calls AIEnabledAction_Load, resolves the resulting handle through GameObjectFromHandle, then loads
   with GameObjectLoad and stores the loaded value into the object's target field at offset 0x50. */
uint32_t AIEnabledAction_LoadTarget(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_2 = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = AIEnabledAction_Load(family_version, file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored_2, &ignored);
		object_2 = object;
		GameObjectLoad(file_2, &object_handle, &ignored);
		MEM32(object_2 + 0x50u) = object_handle;
		return object_handle_2;
	}
	action = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored);
	MEM32(action + 0x50u) = object_handle;
	return object_handle_2;
}

/* Registers the AITakeOffAction type (Action 25), named "AI TakeOff": fills its GameObjectType and
   stores it in its family. */
void AITakeOffAction_Register(uint32_t family)
{
	GameObjectType_size(AITakeOffActionType_VA) = 0x54u;
	GameObjectType_startup(AITakeOffActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AITakeOffActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AITakeOffActionType_VA) = AITakeOffAction_StateMachine_VA;
	GameObjectType_load(AITakeOffActionType_VA) = AIEnabledAction_LoadTarget_VA;
	GameObjectType_collect(AITakeOffActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AITakeOffActionType_VA) = 1u;
	GameObjectType_flags(AITakeOffActionType_VA) = 0u;
	GameObjectFamily_types(family)[25] = AITakeOffActionType_VA;
}

/* If the action is not yet done, resolves the handle at offset 0x48 with NodeGetOwnPart and clears the
   entity's fields, setting offset 0x3C4 to vcGameTime and zeroing 200 dwords across offsets 0x18 and
   0x1AC onward, then sets the action's 0x40 done flag. */
void ResetSpawnAction_ResetEntity(uint32_t action)
{
	uint32_t eax = 0, esi = 0, members_left = 0, target = 0;
	uint32_t t1 = 0;

	esi = 0u;
	if (Action_done(action) == 0u)
	{
		target = Action_target(action);
		if (target != esi && (target & 0x3F800u) == 0x7800u)
		{
			eax = NodeGetOwnPart(target);
			if (eax != esi)
			{
				MEM32(eax + 0x3C4u) = vcGameTime;
				MEM32(eax + 0x350u) = esi;
				MEM32(eax + 0x33Cu) = esi;
				members_left = 0x64u;
				eax += 0x1ACu;
				do
				{
					MEM32(eax - 0x194u) = esi;
					MEM32(eax) = esi;
					t1 = members_left;
					members_left = t1 - 1u;
					eax += 4u;
				} while (t1 != 1u);
				Action_done(action) = 1u;
			}
		}
	}
}

/* The ResetSpawnAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ResetSpawnAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t action = 0, action_2 = 0, game_object_entry = 0, game_object_message = 0, id = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			ResetSpawnAction_ResetEntity(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	action = object;
	action_2 = action;
	MEM32(Action_name_VA(action_2)) = MEM32(ResetSpawnActionNameText_VA);
	MEM32(Action_name_VA(action_2) + 0x4u) = MEM32(ResetSpawnActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(action_2) + 0x8u) = MEM32(ResetSpawnActionNameText_VA + 0x8u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an object of the ResetSpawnAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ResetSpawnAction_Load(uint32_t ecx, uint32_t file, uint32_t type)
{
	return AIEnabledAction_Load(ecx, file, type);
}

/* Registers the ResetSpawnAction type (Action 24), named "Reset Spawn": fills its GameObjectType and
   stores it in its family. */
void ResetSpawnAction_Register(uint32_t family)
{
	GameObjectType_size(ResetSpawnActionType_VA) = 0x50u;
	GameObjectType_startup(ResetSpawnActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ResetSpawnActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ResetSpawnActionType_VA) = ResetSpawnAction_StateMachine_VA;
	GameObjectType_load(ResetSpawnActionType_VA) = ResetSpawnAction_Load_VA;
	GameObjectType_collect(ResetSpawnActionType_VA) = Action_Collect_VA;
	GameObjectType_version(ResetSpawnActionType_VA) = 1u;
	GameObjectType_flags(ResetSpawnActionType_VA) = 0u;
	GameObjectFamily_types(family)[24] = ResetSpawnActionType_VA;
}

/* Resolves the action's target handle at offset 0x48 to a game object (via
   PlayerStandInEntityNodeGetObject and GameObjectFromHandle), and if the target and its EntityGetAI
   result exist, calls AIStartLanding with the object, the NodeGetOwnPart of the action's 0x50 field, and
   marks the action's 0x40 done flag. */
void AILandAction_StartLand(uint32_t action)
{
	uint32_t carried_object = 0, entity = 0, entity_ai = 0, entity_ai_3 = 0, ignored = 0, ignored_2 = 0, object = 0, own_part = 0, target_handle = 0;

	if (Action_done(action) != 0u)
		return;
	target_handle = Action_target(action);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
		return;
	if (target_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle, &object, &ignored, &ignored_2);
		entity = object;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		Action_done(action) = 1u;
	else
	{
		entity_ai_3 = EntityGetAI(entity);
		entity_ai = entity_ai_3;
		if (entity_ai != 0u)
		{
			own_part = NodeGetOwnPart(AILandAction_place(action));
			AIStartLanding(entity_ai, entity, own_part);
			Action_done(action) = 1u;
			return;
		}
	}
}

/* The AILandAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AILandAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ai_land_action = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2328u)
		{
			AILandAction_StartLand(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	ai_land_action = object;
	MEM32(Action_name_VA(ai_land_action)) = MEM32(AILandActionNameText_VA);
	MEM32(Action_name_VA(ai_land_action) + 0x4u) = MEM32(AILandActionNameText_VA + 0x4u);
	Action_target(ai_land_action) = 0u;
	Action_second_target(ai_land_action) = 0u;
	Action_done(ai_land_action) = 0u;
	AILandAction_place(ai_land_action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the AILandAction type (Action 22), named "AI Land": fills its GameObjectType and stores it
   in its family. */
void AILandAction_Register(uint32_t family)
{
	GameObjectType_size(AILandActionType_VA) = 0x54u;
	GameObjectType_startup(AILandActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AILandActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AILandActionType_VA) = AILandAction_StateMachine_VA;
	GameObjectType_load(AILandActionType_VA) = AIEnabledAction_LoadTarget_VA;
	GameObjectType_collect(AILandActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AILandActionType_VA) = 1u;
	GameObjectType_flags(AILandActionType_VA) = 0u;
	GameObjectFamily_types(family)[22] = AILandActionType_VA;
}

/* Initializes an AISetTransformAction by copying the constant data at 0x1A5F74..0x1A5F84 into its first
   fields, zeroing offsets 0x40, 0x48, 0x4C and 0x50, and setting the state machine's state at entry+0x18
   to -1. */
void AISetTransformAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t ai_set_transform_action = 0;

	ai_set_transform_action = action;
	MEM32(Action_name_VA(ai_set_transform_action)) = MEM32(AISetTransformActionNameText_VA);
	MEM32(Action_name_VA(ai_set_transform_action) + 0x4u) = MEM32(AISetTransformActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_set_transform_action) + 0x8u) = MEM32(AISetTransformActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(ai_set_transform_action) + 0xCu) = MEM32(AISetTransformActionNameText_VA + 0xCu);
	MEM8(Action_name_VA(ai_set_transform_action) + 0x10u) = MEM8(AISetTransformActionNameText_VA + 0x10u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	AISetTransformAction_mode(action) = 0;
	GameObjectEntry_timer(entry) = -1;
}

typedef volatile struct
{
	uint32_t data;
} AISetTransformAction_SendTransform_Locals;

/* If the action is not done, resolves the handle at offset 0x48 to a game object (and its parent at
   0x44) and calls GameObjectSendMessage with message 0x3ED and the action's transform and 0x50 value,
   then sets the action's 0x40 done flag. */
void AISetTransformAction_SendTransform(uint32_t ecx, uint32_t action)
{
	AISetTransformAction_SendTransform_Locals *local = NULL;
	uint32_t carried_object = 0, eax = 0, entity = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, player = 0, target = 0;
	uint32_t stack = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (AISetTransformAction_SendTransform_Locals *)XBOX_PTR(frame);
	local->data = ecx;
	if (Action_done(action) != 0u)
	{
		g_esp = g_esp + 4u;
		return;
	}
	target = Action_target(action);
	if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
	{
		if ((target & 0x3F800u) != 0x800u)
		{
			g_esp = g_esp + 4u;
			return;
		}
		PlayerStandInEntityNodeGetObject(target, &eax, &ignored_2);
		carried_object = eax;
		eax = ((int32_t)eax >> 18) & 0x1Fu;
		if (eax != 2u)
		{
			if (eax != 1u)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if (carried_object != GameObjectLastHandle)
			{
				GameObjectFromHandle(carried_object, &object, &ignored_2, &ignored_3);
				player = object;
			}
			else
				player = GameObjectLastObject;
			if (player == 0u || AISetTransformAction_mode(action) < 0)
			{
				g_esp = g_esp + 4u;
				return;
			}
			entity_handle = MEM32(player + 0x44u);
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity, &ignored_2, &ignored_3);
			else
				entity = GameObjectLastObject;
			if (entity == 0u)
			{
				Action_done(action) = 1u;
				g_esp = g_esp + 4u;
				return;
			}
			if (MEM32(player + 0x48u) == 5u && (uint32_t)AISetTransformAction_mode(action) == 0u)
			{
				MEM32(entity + 4u) = MEM32(entity + 4u) | 0x20u;
				Action_done(action) = 1u;
				g_esp = g_esp + 4u;
				return;
			}
			MEM32(entity + 4u) = MEM32(entity + 4u) & ~0x20u;
			local->data = AISetTransformAction_mode(action);
			entity_handle = MEM32(player + 0x44u);
			stack = frame;
			receiver = entity_handle;
			sender = entity_handle;
			GameObjectSendMessage(0x3EDu, sender, receiver, stack, 4u, 0u, &ignored, &ignored_2, &ignored_3);
			Action_done(action) = 1u;
			g_esp = g_esp + 4u;
			return;
		}
		if (AISetTransformAction_mode(action) < 0)
		{
			g_esp = g_esp + 4u;
			return;
		}
		if (carried_object != GameObjectLastHandle)
			GameObjectFromHandle(carried_object, &entity, &ignored_2, &ignored_3);
		else
			entity = GameObjectLastObject;
		if (entity == 0u)
		{
			Action_done(action) = 1u;
			g_esp = g_esp + 4u;
			return;
		}
		MEM32(entity + 4u) = MEM32(entity + 4u) & ~0x20u;
		stack = frame;
		receiver = carried_object;
		local->data = AISetTransformAction_mode(action);
		sender = carried_object;
		GameObjectSendMessage(0x3EDu, sender, receiver, stack, 4u, 0u, &ignored, &ignored_2, &ignored_3);
		Action_done(action) = 1u;
		g_esp = g_esp + 4u;
		return;
	}
	local->data = AISetTransformAction_mode(action);
	GameObjectSendMessage(0x3EDu, target, target, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
	Action_done(action) = 1u;
	g_esp = g_esp + 4u;
}

/* The AISetTransformAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetTransformAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		AISetTransformAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		AISetTransformAction_SendTransform(handle, object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Registers the AISetTransformAction type (Action 23), named "AI Set Transform": fills its
   GameObjectType and stores it in its family. */
void AISetTransformAction_Register(uint32_t family)
{
	GameObjectType_size(AISetTransformActionType_VA) = 0x54u;
	GameObjectType_startup(AISetTransformActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AISetTransformActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AISetTransformActionType_VA) = AISetTransformAction_StateMachine_VA;
	GameObjectType_load(AISetTransformActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AISetTransformActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AISetTransformActionType_VA) = 1u;
	GameObjectType_flags(AISetTransformActionType_VA) = 0u;
	GameObjectFamily_types(family)[23] = AISetTransformActionType_VA;
}

/* Initializes a SetCollisionAction by copying the constant data at 0x1A5F88..0x1A5F94 into its first
   fields, zeroing offsets 0x40, 0x48, 0x4C and 0x50, and setting the state machine's state at entry+0x18
   to -1. */
void SetCollisionAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t set_collision_action = 0;

	set_collision_action = action;
	MEM32(Action_name_VA(set_collision_action)) = MEM32(SetCollisionActionNameText_VA);
	MEM32(Action_name_VA(set_collision_action) + 0x4u) = MEM32(SetCollisionActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_collision_action) + 0x8u) = MEM32(SetCollisionActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(set_collision_action) + 0xCu) = MEM16(SetCollisionActionNameText_VA + 0xCu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	SetCollisionAction_collides(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* The SetCollisionAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetCollisionAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t zero = 0;
	uint32_t game_object_entry = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, set_collision_action = 0, target = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		SetCollisionAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		set_collision_action = object;
		if (Action_done(set_collision_action) == 0u)
		{
			target = Action_target(set_collision_action);
			if (target == 0u)
				return 1u;
			NodeSetCollidable(target, SetCollisionAction_collides(set_collision_action), &ignored, &ignored_2);
			Action_done(set_collision_action) = 1u;
			return 1u;
		}
		return 1u;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	set_collision_action = object;
	if (Action_done(set_collision_action) == 0u)
		return 1u;
	target = Action_target(set_collision_action);
	if (target == 0u)
		return 1u;
	zero = SetCollisionAction_collides(set_collision_action) == 0u;
	NodeSetCollidable(target, zero, &ignored, &ignored_2);
	Action_done(set_collision_action) = 0u;
	return 1u;
}

/* Registers the SetCollisionAction type (Action 21), named "Set Collision": fills its GameObjectType and
   stores it in its family. */
void SetCollisionAction_Register(uint32_t family)
{
	GameObjectType_size(SetCollisionActionType_VA) = 0x54u;
	GameObjectType_startup(SetCollisionActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetCollisionActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetCollisionActionType_VA) = SetCollisionAction_StateMachine_VA;
	GameObjectType_load(SetCollisionActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(SetCollisionActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SetCollisionActionType_VA) = 1u;
	GameObjectType_flags(SetCollisionActionType_VA) = 0u;
	GameObjectFamily_types(family)[21] = SetCollisionActionType_VA;
}

/* Initializes a SetVisibilityAction by copying the constant data at 0x1A5F98..0x1A5FA6 into its first
   fields, zeroing offsets 0x40, 0x48, 0x4C and 0x50, and setting the state machine's state at entry+0x18
   to -1. */
void SetVisibilityAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t set_visibility_action = 0;

	set_visibility_action = action;
	MEM32(Action_name_VA(set_visibility_action)) = MEM32(SetVisibilityActionNameText_VA);
	MEM32(Action_name_VA(set_visibility_action) + 0x4u) = MEM32(SetVisibilityActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_visibility_action) + 0x8u) = MEM32(SetVisibilityActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(set_visibility_action) + 0xCu) = MEM16(SetVisibilityActionNameText_VA + 0xCu);
	MEM8(Action_name_VA(set_visibility_action) + 0xEu) = MEM8(SetVisibilityActionNameText_VA + 0xEu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	SetVisibilityAction_visible(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* The SetVisibilityAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetVisibilityAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t zero = 0;
	uint32_t game_object_entry = 0, handle = 0, id = 0, set_visibility_action = 0, target = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		SetVisibilityAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		set_visibility_action = object;
		if (Action_done(set_visibility_action) == 0u)
		{
			target = Action_target(set_visibility_action);
			if (target == 0u)
				return 1u;
			NodeSetVisible(0u, target, SetVisibilityAction_visible(set_visibility_action));
			Action_done(set_visibility_action) = 1u;
			return 1u;
		}
		return 1u;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	set_visibility_action = object;
	if (Action_done(set_visibility_action) == 0u)
		return 1u;
	target = Action_target(set_visibility_action);
	if (target == 0u)
		return 1u;
	zero = SetVisibilityAction_visible(set_visibility_action) == 0u;
	NodeSetVisible(0u, target, zero);
	Action_done(set_visibility_action) = 0u;
	return 1u;
}

/* Registers the SetVisibilityAction type (Action 20), named "Set Visibility": fills its GameObjectType
   and stores it in its family. */
void SetVisibilityAction_Register(uint32_t family)
{
	GameObjectType_size(SetVisibilityActionType_VA) = 0x54u;
	GameObjectType_startup(SetVisibilityActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetVisibilityActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetVisibilityActionType_VA) = SetVisibilityAction_StateMachine_VA;
	GameObjectType_load(SetVisibilityActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(SetVisibilityActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SetVisibilityActionType_VA) = 1u;
	GameObjectType_flags(SetVisibilityActionType_VA) = 0u;
	GameObjectFamily_types(family)[20] = SetVisibilityActionType_VA;
}

/* Resolves the game object from the theme action's target handle at ebx+0x48, finds its component with
   EntityGetAI, applies the action's value at ebx+0x50 through AISetTheme (over all 100 slots when the
   handle points to a group, then TargetListRequestRebuild), and marks ebx+0x40 done. */
void AISetThemeActionApply(uint32_t object)
{
	uint32_t carried_object = 0, entity = 0, entity_ai = 0, i = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, own_part = 0, target = 0, target_handle = 0, theme = 0;

	if (Action_done(object) != 0u)
		return;
	target_handle = Action_target(object);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(object);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		own_part = NodeGetOwnPart(target);
		if (own_part == 0u)
		{
			Action_done(object) = 1u;
			return;
		}
		i = 0u;
		member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				if (entity != 0u)
				{
					entity_ai = EntityGetAI(entity);
					if (entity_ai == 0u)
						return;
					theme = AISetThemeAction_theme(object);
					if ((int32_t)theme >= 0)
						AISetTheme(entity_ai, theme);
				}
			}
			i++;
			member_slot += 4u;
		} while ((int32_t)i < 0x64);
		TargetListRequestRebuild();
		Action_done(object) = 1u;
		return;
	}
	if (target_handle != GameObjectLastHandle)
		GameObjectFromHandle(target_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	entity_ai = EntityGetAI(entity);
	if (entity_ai == 0u)
		return;
	theme = AISetThemeAction_theme(object);
	if ((int32_t)theme < 0)
	{
		Action_done(object) = 1u;
		return;
	}
	AISetTheme(entity_ai, theme);
	TargetListRequestRebuild();
	Action_done(object) = 1u;
}

/* Same theme-action apply as AISetThemeActionApply (resolves the handle at ebx+0x48, finds the component
   with EntityGetAI, sets the value at ebx+0x50 with AISetTheme, TargetListRequestRebuild over a 100-slot
   group) but returns the last call's result. */
uint32_t AISetThemeActionApplyReturn(uint32_t eax, uint32_t action)
{
	uint32_t carried_object = 0, eax_2 = 0, i = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, target_handle = 0, theme = 0;

	if (eax != 0u)
		return eax;
	target_handle = Action_target(action);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
	{
		eax = Action_target(action);
		if ((eax & 0x7C0000u) != 0x2C0000u || (eax & 0x3F800u) != 0x7800u)
			return eax;
		eax = NodeGetOwnPart(eax);
		if (eax == 0u)
		{
			Action_done(action) = 1u;
			return eax;
		}
		i = 0u;
		member_slot = eax + 0x18u;
		do
		{
			eax = MEM32(member_slot + 0x194u);
			if (eax != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					eax = EntityGetAI(eax);
					if (eax == 0u)
						return eax;
					theme = AISetThemeAction_theme(action);
					if ((int32_t)theme >= 0)
						eax = AISetTheme(eax, theme);
				}
			}
			i++;
			member_slot += 4u;
		} while ((int32_t)i < 0x64);
		TargetListRequestRebuild();
		Action_done(action) = 1u;
		return eax;
	}
	if (target_handle != GameObjectLastHandle)
		GameObjectFromHandle(target_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		Action_done(action) = 1u;
		return eax;
	}
	eax = EntityGetAI(eax);
	if (eax == 0u)
		return eax;
	theme = AISetThemeAction_theme(action);
	if ((int32_t)theme < 0)
	{
		Action_done(action) = 1u;
		return eax;
	}
	eax_2 = AISetTheme(eax, theme);
	TargetListRequestRebuild();
	Action_done(action) = 1u;
	return eax_2;
}

/* The AISetThemeAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetThemeAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ai_set_theme_action = 0, ai_set_theme_action_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2328u)
		{
			AISetThemeActionApply(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	ai_set_theme_action = object;
	ai_set_theme_action_2 = ai_set_theme_action;
	MEM32(Action_name_VA(ai_set_theme_action_2)) = MEM32(AISetThemeActionNameText_VA);
	MEM32(Action_name_VA(ai_set_theme_action_2) + 0x4u) = MEM32(AISetThemeActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_set_theme_action_2) + 0x8u) = MEM32(AISetThemeActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(ai_set_theme_action_2) + 0xCu) = MEM8(AISetThemeActionNameText_VA + 0xCu);
	Action_target(ai_set_theme_action) = 0u;
	Action_second_target(ai_set_theme_action) = 0u;
	Action_done(ai_set_theme_action) = 0u;
	AISetThemeAction_theme(ai_set_theme_action) = -1;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the AISetThemeAction type (Action 19), named "AI Set Theme": fills its GameObjectType and
   stores it in its family. */
void AISetThemeAction_Register(uint32_t family)
{
	GameObjectType_size(AISetThemeActionType_VA) = 0x54u;
	GameObjectType_startup(AISetThemeActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AISetThemeActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AISetThemeActionType_VA) = AISetThemeAction_StateMachine_VA;
	GameObjectType_load(AISetThemeActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AISetThemeActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AISetThemeActionType_VA) = 1u;
	GameObjectType_flags(AISetThemeActionType_VA) = 0u;
	GameObjectFamily_types(family)[19] = AISetThemeActionType_VA;
}

/* Resolves the game object from the immobile action's target handle at ebx+0x48, finds its component
   with EntityGetAI and sets flag 0x40 with the action's value at ebx+0x50 through FlagsSetMask (over all
   100 slots when the handle points to a group), then marks ebx+0x40 done. */
void AISetImmobileActionApply(uint32_t object)
{
	uint32_t carried_object = 0, entity = 0, entity_ai = 0, i = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, own_part = 0, target = 0, target_handle = 0;

	if (Action_done(object) != 0u)
		return;
	target_handle = Action_target(object);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(object);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		own_part = NodeGetOwnPart(target);
		if (own_part == 0u)
		{
			Action_done(object) = 1u;
			return;
		}
		i = 0u;
		member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				if (entity != 0u)
				{
					entity_ai = EntityGetAI(entity);
					if (entity_ai == 0u)
						return;
					FlagsSetMask(entity_ai, 0x40u, AISetImmobileAction_immobile(object));
				}
			}
			i++;
			member_slot += 4u;
		} while ((int32_t)i < 0x64);
		Action_done(object) = 1u;
		return;
	}
	if (target_handle != GameObjectLastHandle)
		GameObjectFromHandle(target_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	entity_ai = EntityGetAI(entity);
	if (entity_ai == 0u)
		return;
	FlagsSetMask(entity_ai, 0x40u, AISetImmobileAction_immobile(object));
	Action_done(object) = 1u;
}

/* The AISetImmobileAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetImmobileAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ai_set_immobile_action = 0, ai_set_immobile_action_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2328u)
		{
			AISetImmobileActionApply(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	ai_set_immobile_action = object;
	ai_set_immobile_action_2 = ai_set_immobile_action;
	MEM32(Action_name_VA(ai_set_immobile_action_2)) = MEM32(AISetImmobileActionNameText_VA);
	MEM32(Action_name_VA(ai_set_immobile_action_2) + 0x4u) = MEM32(AISetImmobileActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_set_immobile_action_2) + 0x8u) = MEM32(AISetImmobileActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(ai_set_immobile_action_2) + 0xCu) = MEM32(AISetImmobileActionNameText_VA + 0xCu);
	Action_target(ai_set_immobile_action) = 0u;
	Action_second_target(ai_set_immobile_action) = 0u;
	Action_done(ai_set_immobile_action) = 0u;
	AISetImmobileAction_immobile(ai_set_immobile_action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an AI action with AIEnabledAction_Load and then always a u32 into +0x50. The Load of the twelve
   actions with one value (ApplyDamageAction, KillAIChannelAction, AISetGridNavAction,
   AISetImmobileAction, AISetThemeAction, SetVisibilityAction, SetCollisionAction and others). Hands back
   its handle. */
uint32_t AIEnabledActionLoadValueAlways(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = AIEnabledAction_Load(family_version, file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 == GameObjectLastHandle)
	{
		vcFileReadU32(file_2, GameObjectLastObject + 0x50u);
		return object_handle_2;
	}
	GameObjectFromHandle(object_handle_2, &object, &ignored_2, &ignored);
	vcFileReadU32(file_2, object + 0x50u);
	return object_handle_2;
}

/* Registers the AISetImmobileAction type (Action 18), named "AI Set Immobile": fills its GameObjectType
   and stores it in its family. */
void AISetImmobileAction_Register(uint32_t family)
{
	GameObjectType_size(AISetImmobileActionType_VA) = 0x54u;
	GameObjectType_startup(AISetImmobileActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AISetImmobileActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AISetImmobileActionType_VA) = AISetImmobileAction_StateMachine_VA;
	GameObjectType_load(AISetImmobileActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AISetImmobileActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AISetImmobileActionType_VA) = 1u;
	GameObjectType_flags(AISetImmobileActionType_VA) = 0u;
	GameObjectFamily_types(family)[18] = AISetImmobileActionType_VA;
}

/* A SpawnAction's work, once (its done flag +0x40): marks the own part of the node of its handle (+0x48)
   with +0x3CC = 1, sends the node state 1 (GameObjectSendSetOrToggleState) when NodeGetState returns
   non-zero, runs SpawnGroupNodeUpdate on it, sends it state 2 when NodeGetState had returned non-zero,
   then clears the mark and sets the done flag. */
void SpawnActionApply(uint32_t action)
{
	uint32_t node_state = 0, node_state_2 = 0, own_part = 0, own_part_2 = 0;

	if (Action_done(action) != 0u)
		return;
	own_part = NodeGetOwnPart(Action_target(action));
	own_part_2 = own_part;
	MEM32(own_part_2 + 0x3CCu) = 1u;
	node_state = NodeGetState(Action_target(action));
	node_state_2 = node_state;
	if (node_state_2 != 0u)
		GameObjectSendSetOrToggleState(Action_target(action), 1u);
	SpawnGroupNodeUpdate(Action_target(action));
	if (node_state_2 != 0u)
		GameObjectSendSetOrToggleState(Action_target(action), 2u);
	MEM32(own_part_2 + 0x3CCu) = 0u;
	Action_done(action) = 1u;
}

/* The SpawnAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t action = 0, action_2 = 0, game_object_entry = 0, game_object_message = 0, id = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			SpawnActionApply(object);
			return 1u;
		}
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	action = object;
	action_2 = action;
	MEM32(Action_name_VA(action_2)) = MEM32(SpawnActionNameText_VA);
	MEM16(Action_name_VA(action_2) + 0x4u) = MEM16(SpawnActionNameText_VA + 0x4u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an AI action with AIEnabledAction_Load and nothing more: PlayerAction and SpawnAction carry no
   value of their own. Hands back its handle. */
uint32_t AIEnabledActionLoadNoValue(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, object_handle_2 = 0;

	object_handle = AIEnabledAction_Load(family_version, file, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &ignored, &ignored_2, &ignored_3);
	return object_handle_2;
}

/* Registers the SpawnAction type (Action 17), named "Spawn": fills its GameObjectType and stores it in
   its family. */
void SpawnAction_Register(uint32_t family)
{
	GameObjectType_size(SpawnActionType_VA) = 0x50u;
	GameObjectType_startup(SpawnActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SpawnActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SpawnActionType_VA) = SpawnAction_StateMachine_VA;
	GameObjectType_load(SpawnActionType_VA) = AIEnabledActionLoadNoValue_VA;
	GameObjectType_collect(SpawnActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SpawnActionType_VA) = 1u;
	GameObjectType_flags(SpawnActionType_VA) = 0u;
	GameObjectFamily_types(family)[17] = SpawnActionType_VA;
}

/* Copies the default AISetGridNav action parameters from the globals at 0x1A5FD0 into the action state
   at eax, clears the state fields at +0x40..+0x50, and sets entry+0x18 to -1. */
void AISetGridNavActionReset(uint32_t action, uint32_t entry)
{
	uint32_t ai_set_grid_nav_action = 0;

	ai_set_grid_nav_action = action;
	MEM32(Action_name_VA(ai_set_grid_nav_action)) = MEM32(AISetGridNavActionNameText_VA);
	MEM32(Action_name_VA(ai_set_grid_nav_action) + 0x4u) = MEM32(AISetGridNavActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_set_grid_nav_action) + 0x8u) = MEM32(AISetGridNavActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(ai_set_grid_nav_action) + 0xCu) = MEM16(AISetGridNavActionNameText_VA + 0xCu);
	MEM8(Action_name_VA(ai_set_grid_nav_action) + 0xEu) = MEM8(AISetGridNavActionNameText_VA + 0xEu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	AISetGridNavAction_enable(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the target handle at action+0x48 (via GameObjectFromHandle) and, using the controller
   returned by EntityGetAI, calls FlagsSetMask with channel 8 and action+0x50; when the handle is a group
   of type 0x2C0000/0x7800 it walks NodeGetOwnPart's 100 child slots and does the same for each, marking
   +0x40 done. */
void AISetGridNavActionApply(uint32_t object)
{
	uint32_t carried_object = 0, entity = 0, entity_ai = 0, i = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, own_part = 0, target = 0, target_handle = 0;

	if (Action_done(object) != 0u)
		return;
	target_handle = Action_target(object);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(object);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		own_part = NodeGetOwnPart(target);
		if (own_part == 0u)
		{
			Action_done(object) = 1u;
			return;
		}
		i = 0u;
		member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				if (entity != 0u)
				{
					entity_ai = EntityGetAI(entity);
					if (entity_ai == 0u)
						return;
					FlagsSetMask(entity_ai, 8u, AISetGridNavAction_enable(object));
				}
			}
			i++;
			member_slot += 4u;
		} while ((int32_t)i < 0x64);
		Action_done(object) = 1u;
		return;
	}
	if (target_handle != GameObjectLastHandle)
		GameObjectFromHandle(target_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	entity_ai = EntityGetAI(entity);
	if (entity_ai == 0u)
		return;
	FlagsSetMask(entity_ai, 8u, AISetGridNavAction_enable(object));
	Action_done(object) = 1u;
}

/* The AISetGridNavAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetGridNavAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		AISetGridNavActionReset(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		AISetGridNavActionApply(object);
		return 1u;
	}
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Registers the AISetGridNavAction type (Action 16), named "AI Set GridNav": fills its GameObjectType
   and stores it in its family. */
void AISetGridNavAction_Register(uint32_t family)
{
	GameObjectType_size(AISetGridNavActionType_VA) = 0x54u;
	GameObjectType_startup(AISetGridNavActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AISetGridNavActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AISetGridNavActionType_VA) = AISetGridNavAction_StateMachine_VA;
	GameObjectType_load(AISetGridNavActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(AISetGridNavActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AISetGridNavActionType_VA) = 1u;
	GameObjectType_flags(AISetGridNavActionType_VA) = 0u;
	GameObjectFamily_types(family)[16] = AISetGridNavActionType_VA;
}

/* Copies the state template at 0x1A5FE0..0x1A5FEC into the action, clears its fields +0x40, +0x48,
   +0x4C, +0x50 and +0x54, and sets the BFO index at +0x58 and the state machine's +0x18 to -1. */
void AIAssignBFOActionInit(uint32_t action, uint32_t entry)
{
	uint32_t ai_assign_bfo_action = 0;

	ai_assign_bfo_action = action;
	MEM32(Action_name_VA(ai_assign_bfo_action)) = MEM32(AIAssignBFOActionNameText_VA);
	MEM32(Action_name_VA(ai_assign_bfo_action) + 0x4u) = MEM32(AIAssignBFOActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_assign_bfo_action) + 0x8u) = MEM32(AIAssignBFOActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(ai_assign_bfo_action) + 0xCu) = MEM16(AIAssignBFOActionNameText_VA + 0xCu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	AIAssignBFOAction_flags(action) = 0u;
	AIAssignBFOAction_object(action) = 0u;
	MEM32(action + 0x58u) = 0xFFFFFFFFu;
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the handle at action+0x48, gets the entity's controller with EntityGetAI, tests
   ObjectHandleIsAlive against action+0x50 and writes the formation fields +0x70, +8 and +0x84 (clearing
   +0xBC when masked), resolving type-1 handles at +0x44 and type-5 handles at +0x40 through
   GameObjectFromHandle. */
void AIAssignBFOActionApply(uint32_t object)
{
	uint32_t alive = 0, ebp = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, ignored = 0, ignored_2 = 0, member_handle = 0, member_slot = 0, members_done = 0, object_2 = 0, object_4 = 0, object_family = 0, own_part = 0, target = 0, target_handle = 0, target_handle_2 = 0, target_type = 0, target_type_2 = 0;
	uint32_t stack = 0;

	ebp = 0u;
	if (Action_done(object) != 0u)
		return;
	target_handle = Action_target(object);
	if (target_handle == ebp)
		return;
	if ((target_handle & 0x3F800u) == 0x800u)
		PlayerStandInEntityNodeGetObject(target_handle, &target_handle, &ignored);
	target_handle_2 = target_handle;
	if ((target_handle_2 & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(object);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		own_part = NodeGetOwnPart(target);
		if (own_part == ebp)
		{
			Action_done(object) = 1u;
			return;
		}
		stack = ebp;
		member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != ebp)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				if (entity != ebp)
				{
					entity_ai = EntityGetAI(entity);
					entity_ai_2 = entity_ai;
					if (entity_ai_2 == ebp)
						return;
					ObjectHandleIsAlive(AIAssignBFOAction_object(object), &alive, &ignored, &ignored_2);
					if (alive == 0u)
					{
						if ((int32_t)MEM32(object + 0x58u) < (int32_t)ebp)
						{
							EntityAI_assigned_target(entity_ai_2) = AIAssignBFOAction_object(object);
							EntityAI_target_flags(entity_ai_2) = ebp;
							EntityAI_target_type(entity_ai_2) = MEM32(object + 0x58u);
						}
						else
						{
							EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(object);
							EntityAI_target_type(entity_ai_2) = MEM32(object + 0x58u);
							EntityAI_assigned_target(entity_ai_2) = ebp;
						}
					}
					else
					{
						object_4 = AIAssignBFOAction_object(object);
						EntityAI_assigned_target(entity_ai_2) = object_4;
						EntityAI_target_type(entity_ai_2) = MEM32(object + 0x58u);
						EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(object);
						object_family = ((int32_t)object_4 >> 18) & 0x1Fu;
						if (object_family != 1u)
						{
							if (object_family == 5u)
							{
								if (object_4 != GameObjectLastHandle)
								{
									GameObjectFromHandle(object_4, &object_2, &ignored, &ignored_2);
									EntityAI_assigned_target(entity_ai_2) = MEM32(object_2 + 0x40u);
								}
								else
									EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x40u);
							}
						}
						else if (object_4 != GameObjectLastHandle)
						{
							GameObjectFromHandle(object_4, &object_2, &ignored, &ignored_2);
							EntityAI_assigned_target(entity_ai_2) = MEM32(object_2 + 0x44u);
						}
						else
							EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x44u);
					}
				}
			}
			member_slot += 4u;
			members_done = stack + 1u;
			stack = members_done;
		} while ((int32_t)members_done < 0x64);
		Action_done(object) = 1u;
		return;
	}
	if (target_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(target_handle_2, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == ebp)
	{
		Action_done(object) = 1u;
		return;
	}
	entity_ai = EntityGetAI(entity);
	entity_ai_2 = entity_ai;
	if (entity_ai_2 == ebp)
		return;
	if ((MEM8(AIAssignBFOAction_flags_VA(object)) & 0x10u) == 0u)
	{
		ObjectHandleIsAlive(AIAssignBFOAction_object(object), &alive, &ignored, &ignored_2);
		if (alive == 0u)
		{
			if ((int32_t)MEM32(object + 0x58u) < (int32_t)ebp)
			{
				EntityAI_assigned_target(entity_ai_2) = AIAssignBFOAction_object(object);
				target_type = MEM32(object + 0x58u);
				EntityAI_target_flags(entity_ai_2) = ebp;
				EntityAI_target_type(entity_ai_2) = target_type;
				Action_done(object) = 1u;
				return;
			}
			EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(object);
			target_type_2 = MEM32(object + 0x58u);
			EntityAI_assigned_target(entity_ai_2) = ebp;
			EntityAI_target_type(entity_ai_2) = target_type_2;
			Action_done(object) = 1u;
			return;
		}
		object_4 = AIAssignBFOAction_object(object);
		EntityAI_assigned_target(entity_ai_2) = object_4;
		EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(object);
		EntityAI_target_type(entity_ai_2) = MEM32(object + 0x58u);
		object_family = ((int32_t)object_4 >> 18) & 0x1Fu;
		if (object_family == 1u)
		{
			if (object_4 != GameObjectLastHandle)
			{
				GameObjectFromHandle(object_4, &object_2, &ignored, &ignored_2);
				EntityAI_assigned_target(entity_ai_2) = MEM32(object_2 + 0x44u);
				Action_done(object) = 1u;
				return;
			}
			EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x44u);
			Action_done(object) = 1u;
			return;
		}
		if (object_family != 5u)
		{
			Action_done(object) = 1u;
			return;
		}
		if (object_4 != GameObjectLastHandle)
		{
			GameObjectFromHandle(object_4, &object_2, &ignored, &ignored_2);
			EntityAI_assigned_target(entity_ai_2) = MEM32(object_2 + 0x40u);
			Action_done(object) = 1u;
			return;
		}
		EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x40u);
		Action_done(object) = 1u;
		return;
	}
	EntityAI_target(entity_ai_2) = ebp;
	EntityAI_assigned_target(entity_ai_2) = ebp;
	EntityAI_target_flags(entity_ai_2) = ebp;
	EntityAI_target_type(entity_ai_2) = ebp;
	Action_done(object) = 1u;
}

/* The AIAssignBFOAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIAssignBFOAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		AIAssignBFOActionInit(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		AIAssignBFOActionApply(object);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	return 1u;
}

/* Reads an object of the AIAssignBFOAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIAssignBFOAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		action = object;
	}
	else
		action = GameObjectLastObject;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	MEM32(action + 0x50u) = object_handle;
	vcFileReadU32(file_2, action + 0x54u);
	if ((int32_t)version_2 > 1)
		vcFileReadU32(file_2, action + 0x58u);
	return object_handle_2;
}

/* Registers the AIAssignBFOAction type (Action 15), named "AI Assign BFO": fills its GameObjectType and
   stores it in its family. */
void AIAssignBFOAction_Register(uint32_t family)
{
	GameObjectType_size(AIAssignBFOActionType_VA) = 0x5Cu;
	GameObjectType_startup(AIAssignBFOActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AIAssignBFOActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AIAssignBFOActionType_VA) = AIAssignBFOAction_StateMachine_VA;
	GameObjectType_load(AIAssignBFOActionType_VA) = AIAssignBFOAction_Load_VA;
	GameObjectType_collect(AIAssignBFOActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AIAssignBFOActionType_VA) = 2u;
	GameObjectType_flags(AIAssignBFOActionType_VA) = 0u;
	GameObjectFamily_types(family)[15] = AIAssignBFOActionType_VA;
}

/* Calls ActionClear, copies the state template at 0x1A5FF0..0x1A5FFC into the action, clears +0x50, and
   sets the state machine's +0x18 to -1. */
void KillAIChannelActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t kill_ai_channel_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	kill_ai_channel_action = action;
	MEM32(Action_name_VA(kill_ai_channel_action)) = MEM32(KillAIChannelActionNameText_VA);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0x4u) = MEM32(KillAIChannelActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0x8u) = MEM32(KillAIChannelActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0xCu) = MEM32(KillAIChannelActionNameText_VA + 0xCu);
	KillAIChannelAction_channels(action) = 0u;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

typedef volatile struct
{
	uint32_t damage_flags;
	uint32_t owner_handle;
	uint32_t damage_amount;
} KillAIChannelActionApply_Locals;

/* Scans the 0x300-byte table entries from 0x2AEBA4 whose flags and channel mask match action+0x50, tests
   each with ObjectHandleIsAlive and applies 10000000 damage through EntityTakeDamage to the resolved
   object. */
void KillAIChannelActionApply(uint32_t action)
{
	KillAIChannelActionApply_Locals *local = NULL;
	uint32_t alive = 0, damage_flags = 0, entity = 0, entity_ai_owner_ptr = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, owner_handle = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (KillAIChannelActionApply_Locals *)XBOX_PTR(frame);
	if (Action_done(action) != 0u)
	{
		g_esp = g_esp + 0x28u;
		return;
	}
	entity_ai_owner_ptr = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if ((int32_t)MEM32(entity_ai_owner_ptr + 8u) >= 0 && (MEM32(entity_ai_owner_ptr - 0x24u) & KillAIChannelAction_channels(action)) != 0u)
		{
			ObjectHandleIsAlive(MEM32(entity_ai_owner_ptr), &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				x86_rep_stos32(frame, 0u, 0xAu);
				owner_handle = MEM32(entity_ai_owner_ptr);
				last_handle = GameObjectLastHandle;
				damage_flags = local->damage_flags | 2u;
				local->damage_amount = 0x4B189680u;
				local->owner_handle = owner_handle;
				local->damage_flags = damage_flags;
				if (owner_handle != last_handle)
					GameObjectFromHandle(owner_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				EntityTakeDamage(MEM32(entity_ai_owner_ptr), entity, frame, &ignored_3, &ignored);
			}
		}
		entity_ai_owner_ptr += 0x300u;
	} while ((int32_t)entity_ai_owner_ptr < 0x2B5DA4);
	Action_done(action) = 1u;
	g_esp = g_esp + 0x28u;
}

/* The KillAIChannelAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t KillAIChannelAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		KillAIChannelActionInit(handle, object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		KillAIChannelActionApply(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Registers the KillAIChannelAction type (Action 14), named "Kill AI Channel": fills its GameObjectType
   and stores it in its family. */
void KillAIChannelAction_Register(uint32_t family)
{
	GameObjectType_version(KillAIChannelActionType_VA) = 0u;
	GameObjectType_flags(KillAIChannelActionType_VA) = 0u;
	GameObjectType_size(KillAIChannelActionType_VA) = 0x54u;
	GameObjectType_startup(KillAIChannelActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(KillAIChannelActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(KillAIChannelActionType_VA) = KillAIChannelAction_StateMachine_VA;
	GameObjectType_load(KillAIChannelActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(KillAIChannelActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[14] = KillAIChannelActionType_VA;
}

/* Calls ActionClear, copies the state template at 0x1A6000..0x1A6010 into the action, sets +0x50 to 0
   and +0x54 to 1, and sets the state machine's +0x18 to -1. */
void EnableAIChannelActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t enable_ai_channel_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	enable_ai_channel_action = action;
	MEM32(Action_name_VA(enable_ai_channel_action)) = MEM32(EnableAIChannelActionNameText_VA);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0x4u) = MEM32(EnableAIChannelActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0x8u) = MEM32(EnableAIChannelActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0xCu) = MEM32(EnableAIChannelActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(enable_ai_channel_action) + 0x10u) = MEM16(EnableAIChannelActionNameText_VA + 0x10u);
	EnableAIChannelAction_channels(action) = 0u;
	EnableAIChannelAction_enable(action) = 1u;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The EnableAIChannelAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EnableAIChannelAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t enable_ai_channel_action = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		game_object_entry_2 = game_object_entry;
		EnableAIChannelActionInit(handle, object, game_object_entry_2);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id != 0x2328u)
	{
		if (id == 0x2329u || id == 0xFFFAu)
			return 1u;
		return 0u;
	}
	enable_ai_channel_action = object;
	if (Action_done(enable_ai_channel_action) != 0u)
		return 1u;
	AIChannelActionSetEnabled(EnableAIChannelAction_channels(enable_ai_channel_action), EnableAIChannelAction_enable(enable_ai_channel_action));
	Action_done(enable_ai_channel_action) = 1u;
	return 1u;
}

/* Reads an object of the EnableAIChannelAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EnableAIChannelAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t enable_ai_channel_action = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		enable_ai_channel_action = object;
	}
	else
		enable_ai_channel_action = GameObjectLastObject;
	vcFileReadU32(file_2, enable_ai_channel_action + 0x50u);
	if ((int32_t)version_2 <= 0)
	{
		MEM32(enable_ai_channel_action + 0x54u) = 1u;
		return object_handle_2;
	}
	vcFileReadU32(file_2, enable_ai_channel_action + 0x54u);
	return object_handle_2;
}

/* Registers the EnableAIChannelAction type (Action 13), named "Enable AI Channel": fills its
   GameObjectType and stores it in its family. */
void EnableAIChannelAction_Register(uint32_t family)
{
	GameObjectType_size(EnableAIChannelActionType_VA) = 0x58u;
	GameObjectType_startup(EnableAIChannelActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(EnableAIChannelActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(EnableAIChannelActionType_VA) = EnableAIChannelAction_StateMachine_VA;
	GameObjectType_load(EnableAIChannelActionType_VA) = EnableAIChannelAction_Load_VA;
	GameObjectType_collect(EnableAIChannelActionType_VA) = Action_Collect_VA;
	GameObjectType_version(EnableAIChannelActionType_VA) = 1u;
	GameObjectType_flags(EnableAIChannelActionType_VA) = 0u;
	GameObjectFamily_types(family)[13] = EnableAIChannelActionType_VA;
}

/* Initializes a SetObjectivePosAction object: calls ActionClear on the object in ecx, copies the global
   block at 0x1A6014 (four words and a halfword) into esi, sets esi+0x50 to 1 and esi+0x54..+0x5C to 0,
   and sets the caller's +0x18 to -1. */
void SetObjectivePosActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t set_objective_pos_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	set_objective_pos_action = action;
	MEM32(Action_name_VA(set_objective_pos_action)) = MEM32(SetObjectivePosActionNameText_VA);
	MEM32(Action_name_VA(set_objective_pos_action) + 0x4u) = MEM32(SetObjectivePosActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_objective_pos_action) + 0x8u) = MEM32(SetObjectivePosActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(set_objective_pos_action) + 0xCu) = MEM32(SetObjectivePosActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(set_objective_pos_action) + 0x10u) = MEM16(SetObjectivePosActionNameText_VA + 0x10u);
	SetObjectivePosAction_objective(action) = 1;
	SetObjectivePosAction_point(action)[0] = 0.0f;
	SetObjectivePosAction_point(action)[1] = 0.0f;
	SetObjectivePosAction_point(action)[2] = 0.0f;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The SetObjectivePosAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetObjectivePosAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t game_object_entry = 0, game_object_entry_2 = 0, id = 0, set_objective_pos_action = 0;

	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
				return 1u;
			return 0u;
		}
		set_objective_pos_action = object;
		if (Action_done(set_objective_pos_action) != 0u)
			return 1u;
		ObjectiveSetTargetPosition(SetObjectivePosAction_objective(set_objective_pos_action), set_objective_pos_action + 0x54u, Action_target(set_objective_pos_action));
		Action_done(set_objective_pos_action) = 1u;
		return 1u;
	}
	game_object_entry = entry;
	game_object_entry_2 = game_object_entry;
	SetObjectivePosActionInit(GameObjectEntry_handle(game_object_entry), object, game_object_entry_2);
	return 1u;
}

/* Reads an object of the SetObjectivePosAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetObjectivePosAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, object_handle = 0, object_handle_2 = 0, set_objective_pos_action = 0;

	file_2 = file;
	object_handle = AIEnabledAction_Load(family_version, file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		set_objective_pos_action = object;
	}
	else
		set_objective_pos_action = GameObjectLastObject;
	vcFileReadU32(file_2, set_objective_pos_action + 0x50u);
	FileReadTriples(file_2, set_objective_pos_action + 0x54u, 1u, &ignored_3, &ignored_2);
	return object_handle_2;
}

/* Registers the SetObjectivePosAction type (Action 12), named "Set Objective Pos": fills its
   GameObjectType and stores it in its family. */
void SetObjectivePosAction_Register(uint32_t family)
{
	GameObjectType_version(SetObjectivePosActionType_VA) = 0u;
	GameObjectType_flags(SetObjectivePosActionType_VA) = 0u;
	GameObjectType_size(SetObjectivePosActionType_VA) = 0x60u;
	GameObjectType_startup(SetObjectivePosActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetObjectivePosActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetObjectivePosActionType_VA) = SetObjectivePosAction_StateMachine_VA;
	GameObjectType_load(SetObjectivePosActionType_VA) = SetObjectivePosAction_Load_VA;
	GameObjectType_collect(SetObjectivePosActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[12] = SetObjectivePosActionType_VA;
}

/* Initializes a PlayerAction object: calls ActionClear on the object in ecx, copies the global block at
   0x1A6028 into esi, and sets the caller's +0x18 to -1. */
void PlayerActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	MEM32(Action_name_VA(action)) = MEM32(PlayerActionNameText_VA);
	MEM32(Action_name_VA(action) + 0x4u) = MEM32(PlayerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(action) + 0x8u) = MEM32(PlayerActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(action) + 0xCu) = MEM16(PlayerActionNameText_VA + 0xCu);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Resolves the target object of the action from its handle at +0x4C, or from +0x48 (through
   PlayerStandInEntityNodeGetObject when the handle type is 0x40000), or from Players(0) following that
   player's +0x44 chain, sets bit 0x20 in the object's flags at +4 via GameObjectFromHandle, and marks
   the action done at +0x40. */
void PlayerActionSetTargetFlag(uint32_t object)
{
	uint32_t carried_object = 0, entity = 0, first_player = 0, ignored = 0, ignored_2 = 0, last_handle = 0, last_object = 0, player = 0, player_entity = 0, player_handle = 0, second_target = 0, target = 0;

	if (Action_done(object) != 0u)
		return;
	second_target = Action_second_target(object);
	if (second_target == 0u)
	{
		target = Action_target(object);
		if (target == 0u)
		{
			player_handle = Players(0);
			if (player_handle == 0u)
			{
				Action_done(object) = 1u;
				return;
			}
			last_handle = GameObjectLastHandle;
			if (player_handle != last_handle)
			{
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				last_handle = GameObjectLastHandle;
				last_object = GameObjectLastObject;
				player_handle = Players(0);
			}
			else
			{
				last_object = GameObjectLastObject;
				player = last_object;
			}
			if (Player_entity_handle(player) != last_handle)
			{
				if (player_handle != last_handle)
					GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				else
					player = last_object;
				GameObjectFromHandle(Player_entity_handle(player), &player_entity, &ignored, &ignored_2);
				last_handle = GameObjectLastHandle;
				last_object = GameObjectLastObject;
				player_handle = Players(0);
			}
			else
				player_entity = last_object;
			if (player_entity == 0u)
			{
				Action_done(object) = 1u;
				return;
			}
			if (player_handle != last_handle)
			{
				GameObjectFromHandle(player_handle, &first_player, &ignored, &ignored_2);
				last_handle = GameObjectLastHandle;
				last_object = GameObjectLastObject;
				player_handle = Players(0);
			}
			else
				first_player = last_object;
			if (MEM32(first_player + 0x44u) != last_handle)
			{
				if (player_handle != last_handle)
					GameObjectFromHandle(player_handle, &first_player, &ignored, &ignored_2);
				else
					first_player = last_object;
				GameObjectFromHandle(MEM32(first_player + 0x44u), &player_entity, &ignored, &ignored_2);
			}
			else
				player_entity = last_object;
			if (player_entity == 0u)
			{
				Action_done(object) = 1u;
				return;
			}
			MEM32(player_entity + 4u) = MEM32(player_entity + 4u) | 0x20u;
			Action_done(object) = 1u;
			return;
		}
		if ((target & 0x7C0000u) != 0x40000u)
		{
			Action_done(object) = 1u;
			return;
		}
		PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored);
		if (carried_object != GameObjectLastHandle)
		{
			PlayerStandInEntityNodeGetObject(Action_target(object), &carried_object, &ignored);
			GameObjectFromHandle(carried_object, &entity, &ignored, &ignored_2);
		}
		else
			entity = GameObjectLastObject;
		if (entity != 0u)
		{
			MEM32(entity + 4u) = MEM32(entity + 4u) | 0x20u;
			Action_done(object) = 1u;
			return;
		}
		Action_done(object) = 1u;
		return;
	}
	if (second_target != GameObjectLastHandle)
	{
		GameObjectFromHandle(second_target, &entity, &ignored, &ignored_2);
		if (entity != 0u)
		{
			MEM32(entity + 4u) = MEM32(entity + 4u) | 0x20u;
			Action_done(object) = 1u;
			return;
		}
		Action_done(object) = 1u;
		return;
	}
	entity = GameObjectLastObject;
	if (entity != 0u)
	{
		MEM32(entity + 4u) = MEM32(entity + 4u) | 0x20u;
		Action_done(object) = 1u;
		return;
	}
	Action_done(object) = 1u;
}

/* The PlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		PlayerActionInit(handle, object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		PlayerActionSetTargetFlag(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Registers the PlayerAction type (Action 11), named "Player Action": fills its GameObjectType and
   stores it in its family. */
void PlayerAction_Register(uint32_t family)
{
	GameObjectType_version(PlayerActionType_VA) = 0u;
	GameObjectType_flags(PlayerActionType_VA) = 0u;
	GameObjectType_size(PlayerActionType_VA) = 0x50u;
	GameObjectType_startup(PlayerActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PlayerActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PlayerActionType_VA) = PlayerAction_StateMachine_VA;
	GameObjectType_load(PlayerActionType_VA) = AIEnabledActionLoadNoValue_VA;
	GameObjectType_collect(PlayerActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[11] = PlayerActionType_VA;
}

/* Initializes a LoadMapAction object: copies the global block at 0x1A6038 into esi, calls ActionClear on
   handle, and clears esi+0x50 and the caller's +0x18. */
void LoadMapActionInit(uint32_t action, uint32_t entry, uint32_t handle)
{
	uint32_t load_map_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	load_map_action = action;
	MEM32(Action_name_VA(load_map_action)) = MEM32(LoadMapActionNameText_VA);
	MEM32(Action_name_VA(load_map_action) + 0x4u) = MEM32(LoadMapActionNameText_VA + 0x4u);
	MEM8(Action_name_VA(load_map_action) + 0x8u) = MEM8(LoadMapActionNameText_VA + 0x8u);
	ActionClear(handle);
	MEM8(LoadMapAction_map_VA(action)) = 0u;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The LoadMapAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LoadMapAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t action = 0, game_object_entry = 0, game_object_message = 0, id = 0, ignored = 0;

	if (state != 0x7FFFu)
		return 0u;
	game_object_message = message;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
				return 1u;
			return 0u;
		}
		action = object;
		if (Action_done(action) != 0u)
			return 1u;
		MissionEndStart(0u, 0xFFFFFFFFu, &ignored, &game_object_message);
		Action_done(action) = 1u;
		return 1u;
	}
	action = object;
	game_object_entry = entry;
	LoadMapActionInit(action, game_object_entry, GameObjectEntry_handle(game_object_entry));
	return 1u;
}

/* Reads an object of the LoadMapAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LoadMapAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0;

	file_2 = file;
	object_handle = AIEnabledAction_Load(family_version, file_2, type);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		vcFileReadBytes(file_2, object + 0x50u, 0x40u);
		return object_handle_2;
	}
	vcFileReadBytes(file_2, GameObjectLastObject + 0x50u, 0x40u);
	return object_handle_2;
}

/* Registers the LoadMapAction type (Action 10), named "Load Map": fills its GameObjectType and stores it
   in its family. */
void LoadMapAction_Register(uint32_t family)
{
	GameObjectType_version(LoadMapActionType_VA) = 0u;
	GameObjectType_flags(LoadMapActionType_VA) = 0u;
	GameObjectType_size(LoadMapActionType_VA) = 0x90u;
	GameObjectType_startup(LoadMapActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(LoadMapActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(LoadMapActionType_VA) = LoadMapAction_StateMachine_VA;
	GameObjectType_load(LoadMapActionType_VA) = LoadMapAction_Load_VA;
	GameObjectType_collect(LoadMapActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[10] = LoadMapActionType_VA;
}

/* Initializes a FreezePlayerAction object: copies the global block at 0x1A6044 into eax, clears +0x40,
   +0x48 and +0x4C, sets +0x50 to 1, and sets the caller's +0x18 to -1. */
void FreezePlayerActionInit(uint32_t action, uint32_t entry)
{
	uint32_t freeze_player_action = 0;

	freeze_player_action = action;
	MEM32(Action_name_VA(freeze_player_action)) = MEM32(FreezePlayerActionNameText_VA);
	MEM32(Action_name_VA(freeze_player_action) + 0x4u) = MEM32(FreezePlayerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(freeze_player_action) + 0x8u) = MEM32(FreezePlayerActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(freeze_player_action) + 0xCu) = MEM16(FreezePlayerActionNameText_VA + 0xCu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	FreezePlayerAction_freeze(action) = 1u;
	GameObjectEntry_timer(entry) = -1;
}

/* Applies the freeze-player action to the target or every player's linked object by clearing or setting
   GameObject flag 2 and sending GameObjectSendMessage 0x3F3, then marks the action done. */
void FreezePlayerActionApplyFreeze(uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entry_entity = 0, entry_entity_handle = 0, entry_entity_handle_2 = 0, entry_handle = 0, entry_player = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, player = 0, player_2 = 0, player_entry = 0, player_handle = 0, second_target = 0, target = 0, target_object = 0, target_object_handle = 0;
	uint32_t second_target_2 = 0, handle = 0;

	if (Action_done(object) != 0u)
		return;
	second_target = Action_second_target(object);
	if (second_target != 0u && (second_target & 0x7C0000u) == 0x80000u)
	{
		second_target_2 = second_target;
		if (FreezePlayerAction_freeze(object) == 0u)
		{
			GameObjectClearFlags(second_target_2, 2u);
			Action_done(object) = 1u;
			return;
		}
		GameObjectSetFlags(second_target_2, 2u);
		second_target = Action_second_target(object);
		GameObjectSendMessage(0x3F3u, second_target, second_target, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
		Action_done(object) = 1u;
		return;
	}
	target = Action_target(object);
	if (target == 0u || (target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x800u)
	{
		player_entry = Players_VA;
		do
		{
			entry_handle = MEM32(player_entry);
			if (entry_handle != 0u)
			{
				if (entry_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(entry_handle, &object_2, &ignored_2, &ignored_3);
					entry_player = object_2;
				}
				else
					entry_player = GameObjectLastObject;
				if (entry_player != 0u)
				{
					entry_entity_handle = MEM32(entry_player + 0x44u);
					if (entry_entity_handle != GameObjectLastHandle)
						GameObjectFromHandle(entry_entity_handle, &entry_entity, &ignored_2, &ignored_3);
					else
						entry_entity = GameObjectLastObject;
					if (entry_entity != 0u)
					{
						if (FreezePlayerAction_freeze(object) == 0u)
							GameObjectClearFlags(MEM32(entry_player + 0x44u), 2u);
						else
						{
							GameObjectSetFlags(MEM32(entry_player + 0x44u), 2u);
							entry_entity_handle_2 = MEM32(entry_player + 0x44u);
							GameObjectSendMessage(0x3F3u, entry_entity_handle_2, entry_entity_handle_2, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
						}
					}
				}
			}
			player_entry += 4u;
		} while ((int32_t)player_entry < 0x1BC988);
		Action_done(object) = 1u;
		return;
	}
	PlayerStandInEntityNodeGetObject(target, &eax, &ignored_2);
	target_object_handle = eax;
	if (target_object_handle == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	eax = ((int32_t)eax >> 18) & 0x1Fu;
	if (eax != 1u)
	{
		if (eax == 7u)
		{
			Action_done(object) = 1u;
			return;
		}
		if (target_object_handle != GameObjectLastHandle)
			GameObjectFromHandle(target_object_handle, &target_object, &ignored_2, &ignored_3);
		else
			target_object = GameObjectLastObject;
		if (target_object == 0u)
		{
			Action_done(object) = 1u;
			return;
		}
		handle = target_object_handle;
		if (FreezePlayerAction_freeze(object) == 0u)
		{
			GameObjectClearFlags(handle, 2u);
			Action_done(object) = 1u;
			return;
		}
		GameObjectSetFlags(handle, 2u);
		GameObjectSendMessage(0x3F3u, target_object_handle, target_object_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
		Action_done(object) = 1u;
		return;
	}
	player_handle = Players(0);
	if (player_handle == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_2 == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored_2, &ignored_3);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		Action_done(object) = 1u;
		return;
	}
	if (FreezePlayerAction_freeze(object) == 0u)
	{
		handle = Player_entity_handle(player_2);
		GameObjectClearFlags(handle, 2u);
		Action_done(object) = 1u;
		return;
	}
	GameObjectSetFlags(Player_entity_handle(player_2), 2u);
	target_object_handle = Player_entity_handle(player_2);
	GameObjectSendMessage(0x3F3u, target_object_handle, target_object_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	Action_done(object) = 1u;
}

/* The FreezePlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FreezePlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		FreezePlayerActionInit(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		FreezePlayerActionApplyFreeze(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Reads an object of the FreezePlayerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t FreezePlayerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, freeze_player_action = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	file_2 = file;
	version_2 = version;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &freeze_player_action, &ignored, &ignored_2);
	else
		freeze_player_action = GameObjectLastObject;
	if ((int32_t)version_2 > 0)
		vcFileReadU32(file_2, freeze_player_action + 0x50u);
	return object_handle_2;
}

/* Registers the FreezePlayerAction type (Action 9), named "Freeze Player": fills its GameObjectType and
   stores it in its family. */
void FreezePlayerAction_Register(uint32_t family)
{
	GameObjectType_size(FreezePlayerActionType_VA) = 0x54u;
	GameObjectType_startup(FreezePlayerActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(FreezePlayerActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(FreezePlayerActionType_VA) = FreezePlayerAction_StateMachine_VA;
	GameObjectType_load(FreezePlayerActionType_VA) = FreezePlayerAction_Load_VA;
	GameObjectType_collect(FreezePlayerActionType_VA) = Action_Collect_VA;
	GameObjectType_version(FreezePlayerActionType_VA) = 1u;
	GameObjectType_flags(FreezePlayerActionType_VA) = 0u;
	GameObjectFamily_types(family)[9] = FreezePlayerActionType_VA;
}

/* Initializes the set-clear-timer action fields and calls ActionClear on the given argument. */
void SetClearTimerActionInit(uint32_t action, uint32_t entry, uint32_t handle)
{
	uint32_t set_clear_timer_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	set_clear_timer_action = action;
	MEM32(Action_name_VA(set_clear_timer_action)) = MEM32(SetClearTimerActionNameText_VA);
	MEM32(Action_name_VA(set_clear_timer_action) + 0x4u) = MEM32(SetClearTimerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_clear_timer_action) + 0x8u) = MEM32(SetClearTimerActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(set_clear_timer_action) + 0xCu) = MEM32(SetClearTimerActionNameText_VA + 0xCu);
	ActionClear(handle);
	SetClearTimerAction_timer(action) = 0;
	SetClearTimerAction_value(action) = 0;
	SetClearTimerAction_rate(action) = 1;
	SetClearTimerAction_shown(action) = 0u;
	SetClearTimerAction_start(action) = 1u;
	SetClearTimerAction_component_timer(action) = 0u;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Clears the set-clear-timer action's timer slot on the resolved GameObject by writing -1 and calling
   ObjectGroupComponentReleaseUnusedTimers, then clears field +0x64. */
void SetClearTimerActionClearTimer(uint32_t action)
{
	uint32_t component = 0, ignored = 0, ignored_2 = 0, object_group_component = 0;

	if (SetClearTimerAction_component_timer(action) == 0u)
		return;
	component = Action_component(action);
	if (component != GameObjectLastHandle)
		GameObjectFromHandle(component, &object_group_component, &ignored, &ignored_2);
	else
		object_group_component = GameObjectLastObject;
	if (object_group_component != 0u)
	{
		ObjectGroupComponent_timers(object_group_component)[(int32_t)((uint32_t)SetClearTimerAction_timer(action))] = -1;
		ObjectGroupComponentReleaseUnusedTimers(Action_component(action));
	}
	SetClearTimerAction_component_timer(action) = 0u;
}

/* Reads the set-clear-timer action's timer value and calls TimerStart with fields +0x5C/+0x58/+0x54 or
   TimerStop when +0x60 is zero, then marks the action done. */
void SetClearTimerActionApplyTimer(uint32_t ecx, uint32_t action)
{
	uint32_t component = 0, ignored = 0, ignored_2 = 0, object_group_component = 0, timer_number = 0;
	uint32_t timer_number_2 = 0;

	timer_number_2 = ecx;
	if (Action_done(action) != 0u)
		return;
	if (SetClearTimerAction_component_timer(action) == 0u)
		timer_number = SetClearTimerAction_timer(action);
	else
	{
		component = Action_component(action);
		if (component != GameObjectLastHandle)
			GameObjectFromHandle(component, &object_group_component, &ignored, &ignored_2);
		else
			object_group_component = GameObjectLastObject;
		if (object_group_component == 0u)
			timer_number = timer_number_2;
		else
			timer_number = ObjectGroupComponent_timers(object_group_component)[(int32_t)((uint32_t)SetClearTimerAction_timer(action))];
	}
	if (SetClearTimerAction_start(action) == 0u)
	{
		TimerStop(timer_number);
		Action_done(action) = 1u;
		return;
	}
	TimerStart(timer_number, SetClearTimerAction_value(action), SetClearTimerAction_rate(action), SetClearTimerAction_shown(action));
	Action_done(action) = 1u;
}

/* The SetClearTimerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetClearTimerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, set_clear_timer_action = 0;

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
		if (id == 0x2328u)
		{
			SetClearTimerActionApplyTimer(handle, object);
			return 1u;
		}
		if (id == 0x2329u)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		SetClearTimerActionClearTimer(object);
		return 1u;
	}
	set_clear_timer_action = object;
	SetClearTimerActionInit(set_clear_timer_action, game_object_entry, handle);
	return 1u;
}

/* Reads an object of the SetClearTimerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetClearTimerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_2 = 0, set_clear_timer_action = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		set_clear_timer_action = object;
	}
	else
		set_clear_timer_action = GameObjectLastObject;
	vcFileReadU32(file_2, set_clear_timer_action + 0x50u);
	vcFileReadU32(file_2, set_clear_timer_action + 0x5Cu);
	vcFileReadU32(file_2, set_clear_timer_action + 0x58u);
	vcFileReadU32(file_2, set_clear_timer_action + 0x54u);
	vcFileReadU32(file_2, set_clear_timer_action + 0x60u);
	if ((int32_t)version_2 < 1)
	{
		MEM32(set_clear_timer_action + 0x64u) = 0u;
		return object_handle_2;
	}
	vcFileReadU32(file_2, set_clear_timer_action + 0x64u);
	return object_handle_2;
}

/* Registers the SetClearTimerAction type (Action 8), named "Set/Clear Timer": fills its GameObjectType
   and stores it in its family. */
void SetClearTimerAction_Register(uint32_t family)
{
	GameObjectType_size(SetClearTimerActionType_VA) = 0x68u;
	GameObjectType_startup(SetClearTimerActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SetClearTimerActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SetClearTimerActionType_VA) = SetClearTimerAction_StateMachine_VA;
	GameObjectType_load(SetClearTimerActionType_VA) = SetClearTimerAction_Load_VA;
	GameObjectType_collect(SetClearTimerActionType_VA) = Action_Collect_VA;
	GameObjectType_version(SetClearTimerActionType_VA) = 1u;
	GameObjectType_flags(SetClearTimerActionType_VA) = 0u;
	GameObjectFamily_types(family)[8] = SetClearTimerActionType_VA;
}

/* Initializes the complete-objective action's fields and constants, resetting +0x40/+0x50 and the
   +0x68/+0x16C/+0x170 slots. */
void CompleteObjectiveActionInit(uint32_t action, uint32_t entry)
{
	uint32_t complete_objective_action = 0;

	complete_objective_action = action;
	MEM32(Action_name_VA(complete_objective_action)) = MEM32(CompleteObjectiveActionNameText_VA);
	MEM32(Action_name_VA(complete_objective_action) + 0x4u) = MEM32(CompleteObjectiveActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(complete_objective_action) + 0x8u) = MEM32(CompleteObjectiveActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(complete_objective_action) + 0xCu) = MEM32(CompleteObjectiveActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(complete_objective_action) + 0x10u) = MEM16(CompleteObjectiveActionNameText_VA + 0x10u);
	MEM8(Action_name_VA(complete_objective_action) + 0x12u) = MEM8(CompleteObjectiveActionNameText_VA + 0x12u);
	CompleteObjectiveAction_succeeded(action) = 1u;
	CompleteObjectiveAction_failed(action) = 1u;
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	CompleteObjectiveAction_objective(action) = -1;
	CompleteObjectiveAction_pause_game(action) = 0u;
	MEM8(CompleteObjectiveAction_voice_VA(action)) = 0u;
	CompleteObjectiveAction_portrait(action) = 0u;
	MEM32(action + 0x170u) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* Runs the complete-objective action: checks ObjectiveEntrySetOnce, plays CompleteObjectiveActionSound
   via SoundSlotPlayObject, calls MissionEndStart, and marks the current Level finished with
   LevelSetFinished and SavedGameSetLevelFinished. */
void CompleteObjectiveActionFinishObjective(uint32_t action)
{
	uint32_t zero = 0;
	uint32_t ecx = 0, finish = 0, ignored = 0, level = 0, message_urgency = 0, result_stored = 0;

	if (Action_done(action) != 0u)
		return;
	ObjectiveEntrySetOnce(CompleteObjectiveAction_objective(action), CompleteObjectiveAction_succeeded(action), &result_stored, &ecx);
	if (result_stored == 0u)
	{
		Action_done(action) = 1u;
		return;
	}
	if (CompleteObjectiveAction_failed(action) != 0u)
	{
		message_urgency = 0u;
		if (CompleteObjectiveAction_pause_game(action) != 0u)
			message_urgency = 0x64u;
		MissionMessageShow(CompleteObjectiveAction_text(action), 0x2EE0u, message_urgency, CompleteObjectiveAction_portrait(action), action + 0x68u);
		ecx = CompleteObjectiveActionSound;
		SoundSlotPlayObject(ecx, &ignored, &ecx);
	}
	if (CompleteObjectiveAction_pause_game(action) != 0u)
	{
		zero = CompleteObjectiveAction_succeeded(action) == 0u;
		MissionEndStart(zero, 0xFFFFFFFFu, &ignored, &ecx);
	}
	finish = CompleteObjectiveAction_finish(action);
	if (finish == 0u)
	{
		Action_done(action) = 1u;
		return;
	}
	MissionCompleted = finish;
	MissionTime = TimedEventsTime;
	level = LevelGetCurrent();
	LevelSetFinished(level, 1u);
	level = LevelGetCurrent();
	SavedGameSetLevelFinished(level, 1u);
	Action_done(action) = 1u;
}

/* Builds the success/fail message for a CompleteObjectiveAction: picks SuccessText_VA or FailText_VA by
   MEM32(esi+0x58), fetches the string number at esi+0x64 via StringTableGet and vcStringManagerGetText,
   and crt_sprintf's it with the value at esi+0x50 into text. */
void CompleteObjectiveActionFormatText(uint32_t action, uint32_t text)
{
	uint32_t ignored = 0, ignored_2 = 0, result_text = 0, string_table = 0, text_2 = 0, text_3 = 0;
	uint32_t text_5 = 0;

	result_text = SuccessText_VA;
	if (CompleteObjectiveAction_succeeded(action) == 0u)
		result_text = FailText_VA;
	text_5 = CompleteObjectiveAction_text(action);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, text_5, &text_2, &ignored, &ignored_2);
	text_3 = text;
	g_edx = text_3;
	x86_call(crt_sprintf, 0x000E2B57u, 6, text_3, CompleteObjectiveActionFormat_VA, action, CompleteObjectiveAction_objective(action), result_text, text_2);
}

/* The CompleteObjectiveAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CompleteObjectiveAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entry_2 = 0, game_object_message = 0, id = 0;

	entry_2 = entry;
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		CompleteObjectiveActionInit(object, entry_2);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		CompleteObjectiveActionFinishObjective(object);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id == 0x232Au)
	{
		CompleteObjectiveActionFormatText(object, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	vcObjectRelease(CompleteObjectiveAction_portrait(object));
	return 1u;
}

/* Reads an object of the CompleteObjectiveAction type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t CompleteObjectiveAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t text_char = 0;
	uint32_t action_handle = 0, complete_objective_action = 0, empty_text_end = 0, entry_index = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, new_entry_index = 0, object = 0, object_handle = 0, random_number = 0, string_table = 0, string_table_2 = 0, text_cursor = 0, text_key = 0, type_2 = 0, version_2 = 0;
	uint32_t action_handle_3 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	action_handle = object_handle;
	action_handle_3 = action_handle;
	if (action_handle == 0u)
	{
		g_esp = g_esp + 0x90u;
		return object_handle;
	}
	if (action_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle, &object, &ignored, &ignored_2);
		complete_objective_action = object;
	}
	else
		complete_objective_action = GameObjectLastObject;
	vcFileReadU32(file_2, complete_objective_action + 0x50u);
	vcFileReadU32(file_2, complete_objective_action + 0x54u);
	vcFileReadU32(file_2, complete_objective_action + 0x58u);
	vcFileReadU32(file_2, complete_objective_action + 0x5Cu);
	if ((int32_t)version_2 >= 1)
		vcFileReadU32(file_2, complete_objective_action + 0x64u);
	else
	{
		vcFileReadBytes(file_2, frame + 0x10u, 0x80u);
		text_cursor = frame + 0x10u;
		empty_text_end = text_cursor + 1u;
		do
		{
			text_char = MEM8(text_cursor);
			text_cursor++;
		} while (text_char != 0u);
		if (text_cursor != empty_text_end)
		{
			string_table = StringTableGet();
			string_table_2 = string_table;
			entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 0x10u);
			if (entry_index == 0xFFFFFFFFu)
			{
				do
				{
					random_number = vcRandom();
					text_key = frame;
					g_edx = text_key;
					x86_call(crt_sprintf, 0x000E2D44u, 3, text_key, ActionTextIdFormat_VA, x86_urem64(0u, random_number, 0x186A0u));
					entry_index = vcObjectCacheFindNamedEntryIndex(string_table_2, frame);
				} while (entry_index != 0xFFFFFFFFu);
				ObjectAddString(string_table_2, frame, frame + 0x10u, &new_entry_index, &ignored_2);
				action_handle = action_handle_3;
				MEM32(complete_objective_action + 0x64u) = new_entry_index;
			}
			else
			{
				action_handle = action_handle_3;
				MEM32(complete_objective_action + 0x64u) = entry_index;
			}
		}
	}
	if ((int32_t)version_2 <= 1)
		MEM32(complete_objective_action + 0x60u) = 0u;
	else
		vcFileReadU32(file_2, complete_objective_action + 0x60u);
	if ((int32_t)version_2 > 2)
	{
		vcFileReadBytes(file_2, complete_objective_action + 0x68u, 0x104u);
		object_handle = vcObjectLoad(file_2);
		MEM32(complete_objective_action + 0x16Cu) = object_handle;
	}
	if ((int32_t)version_2 >= 4)
		vcFileReadU32(file_2, complete_objective_action + 0x170u);
	g_esp = g_esp + 0x90u;
	return action_handle;
}

/* The CompleteObjectiveAction type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CompleteObjectiveAction_Startup(void)
{
	uint32_t complete_objective_action_sound = 0;

	complete_objective_action_sound = ObjectCreateFromDefinition(LoadSaveCompleteSWavText_VA);
	CompleteObjectiveActionSound = complete_objective_action_sound;
	return complete_objective_action_sound;
}

/* The CompleteObjectiveAction type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CompleteObjectiveAction_Shutdown(void)
{
	uint32_t eax = 0;

	eax = CompleteObjectiveActionSound;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	return eax;
}

/* Registers the CompleteObjectiveAction type (Action 7), named "Complete Objective": fills its
   GameObjectType and stores it in its family. */
void CompleteObjectiveAction_Register(uint32_t family)
{
	GameObjectType_size(CompleteObjectiveActionType_VA) = 0x174u;
	GameObjectType_startup(CompleteObjectiveActionType_VA) = CompleteObjectiveAction_Startup_VA;
	GameObjectType_shutdown(CompleteObjectiveActionType_VA) = CompleteObjectiveAction_Shutdown_VA;
	GameObjectType_state_machine(CompleteObjectiveActionType_VA) = CompleteObjectiveAction_StateMachine_VA;
	GameObjectType_load(CompleteObjectiveActionType_VA) = CompleteObjectiveAction_Load_VA;
	GameObjectType_collect(CompleteObjectiveActionType_VA) = Action_Collect_VA;
	GameObjectType_version(CompleteObjectiveActionType_VA) = 4u;
	GameObjectType_flags(CompleteObjectiveActionType_VA) = 0u;
	GameObjectFamily_types(family)[7] = CompleteObjectiveActionType_VA;
}

/* Initializes a PostObjectiveAction: copies the vtable words from 0x1A60C0, clears its fields, and sets
   entry+0x18 to -1. */
void PostObjectiveActionInit(uint32_t action, uint32_t entry)
{
	uint32_t post_objective_action = 0;

	post_objective_action = action;
	MEM32(Action_name_VA(post_objective_action)) = MEM32(PostObjectiveActionNameText_VA);
	MEM32(Action_name_VA(post_objective_action) + 0x4u) = MEM32(PostObjectiveActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(post_objective_action) + 0x8u) = MEM32(PostObjectiveActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(post_objective_action) + 0xCu) = MEM16(PostObjectiveActionNameText_VA + 0xCu);
	MEM8(Action_name_VA(post_objective_action) + 0xEu) = MEM8(PostObjectiveActionNameText_VA + 0xEu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	PostObjectiveAction_objective(action) = 0;
	PostObjectiveAction_text(action) = -1;
	PostObjectiveAction_detail_text(action) = -1;
	PostObjectiveAction_announce(action) = 1u;
	PostObjectiveAction_flag(action) = 0u;
	MEM8(PostObjectiveAction_voice_VA(action)) = 0u;
	PostObjectiveAction_portrait(action) = 0u;
	MEM32(action + 0x16Cu) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* The PostObjectiveAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PostObjectiveAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t id = 0, post_objective_action = 0;

	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		PostObjectiveActionInit(object, entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		post_objective_action = object;
		if (Action_done(post_objective_action) != 0u)
			return 1u;
		ObjectiveEntrySet(PostObjectiveAction_objective(post_objective_action), PostObjectiveAction_text(post_objective_action), PostObjectiveAction_detail_text(post_objective_action), PostObjectiveAction_announce(post_objective_action), PostObjectiveAction_flag(post_objective_action), PostObjectiveAction_portrait(post_objective_action), post_objective_action + 0x64u);
		Action_done(post_objective_action) = 1u;
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	vcObjectRelease(PostObjectiveAction_portrait(object));
	return 1u;
}

/* Reads an object of the PostObjectiveAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PostObjectiveAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t detail_text_char = 0, text_char = 0;
	uint32_t action_handle = 0, detail_text_cursor = 0, detail_text_entry_index = 0, edi = 0, empty_detail_text_end = 0, empty_text_end = 0, entry_index = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, post_objective_action = 0, random_number = 0, string_table = 0, string_table_2 = 0, text_cursor = 0, text_entry_index = 0, text_key = 0, type_2 = 0, version_2 = 0;
	uint32_t action_handle_3 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	type_2 = type;
	version_2 = version;
	edi = file;
	object_handle = AIEnabledAction_Load(type_2, edi, type_2);
	action_handle = object_handle;
	action_handle_3 = action_handle;
	if (action_handle == 0u)
	{
		g_esp = g_esp + 0x90u;
		return object_handle;
	}
	if (action_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle, &object, &ignored, &ignored_2);
		post_objective_action = object;
	}
	else
		post_objective_action = GameObjectLastObject;
	vcFileReadU32(edi, post_objective_action + 0x50u);
	vcFileReadU32(edi, post_objective_action + 0x5Cu);
	if ((int32_t)version_2 < 3)
	{
		string_table = StringTableGet();
		string_table_2 = string_table;
		vcFileReadBytes(edi, frame + 0x10u, 0x80u);
		text_cursor = frame + 0x10u;
		empty_text_end = text_cursor + 1u;
		do
		{
			text_char = MEM8(text_cursor);
			text_cursor++;
		} while (text_char != 0u);
		if (text_cursor != empty_text_end)
		{
			text_entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 0x10u);
			if (text_entry_index == 0xFFFFFFFFu)
			{
				do
				{
					random_number = vcRandom();
					text_key = frame;
					g_edx = text_key;
					x86_call(crt_sprintf, 0x000E3092u, 3, text_key, ActionTextIdFormat_VA, x86_urem64(0u, random_number, 0x186A0u));
					entry_index = vcObjectCacheFindNamedEntryIndex(string_table_2, frame);
				} while (entry_index != 0xFFFFFFFFu);
				ObjectAddString(string_table_2, frame, frame + 0x10u, &text_entry_index, &ignored_2);
			}
			MEM32(post_objective_action + 0x54u) = text_entry_index;
		}
		if ((int32_t)version_2 >= 1)
		{
			vcFileReadBytes(edi, frame + 0x10u, 0x80u);
			detail_text_cursor = frame + 0x10u;
			empty_detail_text_end = detail_text_cursor + 1u;
			do
			{
				detail_text_char = MEM8(detail_text_cursor);
				detail_text_cursor++;
			} while (detail_text_char != 0u);
			if (detail_text_cursor != empty_detail_text_end)
			{
				detail_text_entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 0x10u);
				if (detail_text_entry_index == 0xFFFFFFFFu)
				{
					do
					{
						random_number = vcRandom();
						text_key = frame;
						g_edx = text_key;
						x86_call(crt_sprintf, 0x000E3120u, 3, text_key, ActionTextIdFormat_VA, x86_urem64(0u, random_number, 0x186A0u));
						entry_index = vcObjectCacheFindNamedEntryIndex(string_table_2, frame);
					} while (entry_index != 0xFFFFFFFFu);
					ObjectAddString(string_table_2, frame, frame + 0x10u, &detail_text_entry_index, &ignored_2);
				}
				MEM32(post_objective_action + 0x58u) = detail_text_entry_index;
			}
		}
		action_handle = action_handle_3;
	}
	if ((int32_t)version_2 >= 2)
		vcFileReadU32(edi, post_objective_action + 0x60u);
	if ((int32_t)version_2 >= 3)
	{
		vcFileReadU32(edi, post_objective_action + 0x54u);
		vcFileReadU32(edi, post_objective_action + 0x58u);
	}
	if ((int32_t)version_2 >= 4)
	{
		vcFileReadBytes(edi, post_objective_action + 0x64u, 0x104u);
		object_handle = vcObjectLoad(edi);
		MEM32(post_objective_action + 0x168u) = object_handle;
	}
	if ((int32_t)version_2 >= 5)
		vcFileReadU32(edi, post_objective_action + 0x16Cu);
	g_esp = g_esp + 0x90u;
	return action_handle;
}

/* Registers the PostObjectiveAction type (Action 6), named "Post Objective": fills its GameObjectType
   and stores it in its family. */
void PostObjectiveAction_Register(uint32_t family)
{
	GameObjectType_size(PostObjectiveActionType_VA) = 0x170u;
	GameObjectType_startup(PostObjectiveActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PostObjectiveActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PostObjectiveActionType_VA) = PostObjectiveAction_StateMachine_VA;
	GameObjectType_load(PostObjectiveActionType_VA) = PostObjectiveAction_Load_VA;
	GameObjectType_collect(PostObjectiveActionType_VA) = Action_Collect_VA;
	GameObjectType_version(PostObjectiveActionType_VA) = 5u;
	GameObjectType_flags(PostObjectiveActionType_VA) = 0u;
	GameObjectFamily_types(family)[6] = PostObjectiveActionType_VA;
}

/* Initializes an ApplyDamageAction: copies the vtable words from 0x1A60D0, clears its fields, sets the
   amount at +0x50 to 0x3E8, and sets entry+0x18 to -1. */
void ApplyDamageActionInit(uint32_t action, uint32_t entry)
{
	uint32_t apply_damage_action = 0;

	apply_damage_action = action;
	MEM32(Action_name_VA(apply_damage_action)) = MEM32(ApplyDamageActionNameText_VA);
	MEM32(Action_name_VA(apply_damage_action) + 0x4u) = MEM32(ApplyDamageActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(apply_damage_action) + 0x8u) = MEM32(ApplyDamageActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(apply_damage_action) + 0xCu) = MEM8(ApplyDamageActionNameText_VA + 0xCu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	ApplyDamageAction_damage(action) = 0x3E8;
	GameObjectEntry_timer(entry) = -1;
}

typedef volatile struct
{
	union { uint32_t u; float f; } data[7];
} ApplyDamageActionSendDamage_Locals;

/* sends message 0xF001 to the object from the action's handle with the action's damage value and the
   object's position via GameObjectSendMessage. */
void ApplyDamageActionSendDamage(uint32_t action, uint32_t action_handle)
{
	ApplyDamageActionSendDamage_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, target = 0, target_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (ApplyDamageActionSendDamage_Locals *)XBOX_PTR(frame);
	if (Action_done(action) == 0u)
	{
		target = Action_target(action);
		if (target == 0u)
		{
			g_esp = g_esp + 0x28u;
			return;
		}
		if (target != GameObjectLastHandle)
		{
			GameObjectFromHandle(target, &node, &ignored, &ignored_2);
			node_2 = node;
		}
		else
			node_2 = GameObjectLastObject;
		if (node_2 != 0u)
		{
			f0 = (double)(int32_t)ApplyDamageAction_damage(action);
			x86_rep_stos32(frame, 0u, 0xAu);
			local->data[2].f = (float)f0;
			local->data[0].u = 0u;
			local->data[1].u = 0u;
			local->data[3].u = 0u;
			local->data[4].f = Node_position(node_2)[0];
			local->data[5].f = Node_position(node_2)[1];
			target_2 = Action_target(action);
			local->data[6].f = Node_position(node_2)[2];
			GameObjectSendMessage(0xF001u, action_handle, target_2, frame, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
		}
		Action_done(action) = 1u;
	}
	g_esp = g_esp + 0x28u;
}

/* The ApplyDamageAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ApplyDamageAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t apply_damage_action = 0, data_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, node_text = 0, target = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		ApplyDamageActionInit(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		apply_damage_action = object;
		ApplyDamageActionSendDamage(apply_damage_action, handle);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id != 0x232Au)
	{
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	apply_damage_action = object;
	target = Action_target(apply_damage_action);
	if (target == 0u)
		node_text = NotAssignedText_VA;
	else
		NodeFormatNameAndIndex(target, &node_text, &ignored);
	data_2 = data;
	g_edx = data_2;
	x86_call(crt_sprintf, 0x000E33ECu, 5, data_2, ApplyDamageActionFormat_VA, apply_damage_action, node_text, ApplyDamageAction_damage(apply_damage_action));
	return 1u;
}

/* Registers the ApplyDamageAction type (Action 5), named "Apply Damage": fills its GameObjectType and
   stores it in its family. */
void ApplyDamageAction_Register(uint32_t family)
{
	GameObjectType_version(ApplyDamageActionType_VA) = 0u;
	GameObjectType_flags(ApplyDamageActionType_VA) = 0u;
	GameObjectType_size(ApplyDamageActionType_VA) = 0x54u;
	GameObjectType_startup(ApplyDamageActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ApplyDamageActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ApplyDamageActionType_VA) = ApplyDamageAction_StateMachine_VA;
	GameObjectType_load(ApplyDamageActionType_VA) = AIEnabledActionLoadValueAlways_VA;
	GameObjectType_collect(ApplyDamageActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[5] = ApplyDamageActionType_VA;
}

/* Initializes an OrientSpawnAction: copies the vtable words from 0x1A60F0, clears its fields, sets +0x50
   to 0 and +0x54 to 2000.0f, and sets entry+0x18 to -1. */
void OrientSpawnActionInit(uint32_t action, uint32_t entry)
{
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	OrientSpawnAction_heading(action) = 0.0f;
	OrientSpawnAction_distance(action) = 2e+03;
	GameObjectEntry_timer(entry) = -1;
	MEM32(Action_name_VA(action)) = MEM32(OrientSpawnActionNameText_VA);
	MEM32(Action_name_VA(action) + 0x4u) = MEM32(OrientSpawnActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(action) + 0x8u) = MEM32(OrientSpawnActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(action) + 0xCu) = MEM8(OrientSpawnActionNameText_VA + 0xCu);
}

/* Reads an object of the OrientSpawnAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OrientSpawnAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, object_handle = 0, object_handle_2 = 0, orient_spawn_action = 0, own_part = 0, target = 0, type_2 = 0, version_2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	type_2 = type;
	version_2 = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return object_handle;
	}
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		orient_spawn_action = object;
	}
	else
		orient_spawn_action = GameObjectLastObject;
	if (version_2 == 1u)
	{
		FileReadTriples(file_2, frame, version_2, &ignored_3, &ignored_2);
		vcFileReadU32(file_2, orient_spawn_action + 0x54u);
		MEM32(orient_spawn_action + 0x50u) = 0u;
		target = MEM32(orient_spawn_action + 0x48u);
		if (target != 0u)
		{
			own_part = NodeGetOwnPart(target);
			MEM32(own_part + 0x3CCu) = 0u;
		}
		g_esp = g_esp + 0xCu;
		return object_handle_2;
	}
	if ((int32_t)version_2 <= 1)
	{
		target = MEM32(orient_spawn_action + 0x48u);
		if (target != 0u)
		{
			own_part = NodeGetOwnPart(target);
			MEM32(own_part + 0x3CCu) = 0u;
		}
		g_esp = g_esp + 0xCu;
		return object_handle_2;
	}
	vcFileReadU32(file_2, orient_spawn_action + 0x50u);
	vcFileReadU32(file_2, orient_spawn_action + 0x54u);
	target = MEM32(orient_spawn_action + 0x48u);
	if (target != 0u)
	{
		own_part = NodeGetOwnPart(target);
		MEM32(own_part + 0x3CCu) = 0u;
	}
	g_esp = g_esp + 0xCu;
	return object_handle_2;
}

typedef volatile struct
{
	float new_position[3];
	union { uint32_t u; float f; } vector3_x;
	union { uint32_t u; float f; } direction_y;
	union { uint32_t u; float f; } direction_z;
	float heading;
	uint32_t pitch;
	uint32_t roll;
	float matrix_xx;
	float matrix_xy;
	union { uint32_t u; float f; } matrix_xz;
	float matrix_yx;
	float matrix_yy;
	union { uint32_t u; float f; } matrix_yz;
	float matrix_zx;
	float matrix_zy;
	union { uint32_t u; float f; } matrix_zz;
} OrientSpawnActionSpawn_Locals;

/* Spawns the object at edi+0x48 via OrientSpawnActionOffsetSpawnPositions at a position taken from the
   target of Players(0), transformed with MatrixGetHeadingPitchRoll/MatrixSetEulerAngles, raised by
   edi+0x50 and clamped to LevelBoundsMax/LevelBoundsMin, then marks edi+0x40 done. */
void OrientSpawnActionSpawn(uint32_t object)
{
	OrientSpawnActionSpawn_Locals *local = NULL;
	uint32_t direction = 0, direction_y = 0, direction_z = 0, ebx = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_state = 0, node_state_2 = 0, offset = 0, offset_2 = 0, own_part = 0, own_part_2 = 0, player = 0, player_handle = 0, position = 0, spawn_position = 0;
	float distance = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (OrientSpawnActionSpawn_Locals *)XBOX_PTR(frame);
	if (Action_done(object) != 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	own_part = NodeGetOwnPart(Action_target(object));
	local->matrix_xx = Entity_orientation(entity_2)[0];
	local->matrix_xy = Entity_orientation(entity_2)[1];
	own_part_2 = own_part;
	local->matrix_xz.f = Entity_orientation(entity_2)[2];
	local->matrix_yx = Entity_orientation(entity_2)[3];
	local->matrix_yy = Entity_orientation(entity_2)[4];
	local->matrix_yz.f = Entity_orientation(entity_2)[5];
	local->matrix_zx = Entity_orientation(entity_2)[6];
	local->matrix_zy = Entity_orientation(entity_2)[7];
	local->matrix_zz.f = Entity_orientation(entity_2)[8];
	MatrixGetHeadingPitchRoll(frame + 0x24u, frame + 0x18u, frame + 0x1Cu, frame + 0x20u);
	MatrixSetEulerAngles(frame + 0x24u, float_to_bits((float)x87_round((double)local->heading + (double)OrientSpawnAction_heading(object))), local->pitch, local->roll);
	direction_y = local->matrix_yz.u;
	direction_z = local->matrix_zz.u;
	local->vector3_x.u = local->matrix_xz.u;
	local->direction_y.u = direction_y;
	local->direction_z.u = direction_z;
	VectorNormalize(frame + 0xCu, &ignored_3, &ignored64);
	distance = OrientSpawnAction_distance(object);
	direction = frame + 0xCu;
	offset = frame + 0xCu;
	f1 = x87_round(x87_float(local->direction_y.u) * distance);
	t1 = x87_round(x87_float(local->direction_z.u) * distance);
	local->vector3_x.f = (float)x87_round(x87_float(local->vector3_x.u) * distance);
	local->direction_y.f = (float)f1;
	local->direction_z.f = (float)t1;
	position = entity_2 + 8u;
	offset_2 = frame + 0xCu;
	spawn_position = frame;
	f1 = x87_round(FLOAT_AT(position + 4u) + x87_float(local->direction_y.u));
	t2 = x87_round(FLOAT_AT(position + 8u) + x87_float(local->direction_z.u));
	local->new_position[0] = (float)x87_round(FLOAT_AT(position) + x87_float(local->vector3_x.u));
	local->new_position[1] = (float)f1;
	local->new_position[2] = (float)t2;
	f0 = x87_round((double)LevelBoundsMax(0) - 1e+02);
	if (f0 < (double)local->new_position[0])
		local->new_position[0] = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(0) + 1e+02);
	if (f0 > (double)local->new_position[0])
		local->new_position[0] = (float)f0;
	f0 = x87_round((double)LevelBoundsMax(1) - 1e+02);
	if (f0 < (double)local->new_position[1])
		local->new_position[1] = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(1) + 1e+02);
	if (f0 > (double)local->new_position[1])
		local->new_position[1] = (float)f0;
	f0 = x87_round((double)LevelBoundsMax(2) - 1e+02);
	if (f0 < (double)local->new_position[2])
		local->new_position[2] = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(2) + 1e+02);
	if (f0 > (double)local->new_position[2])
		local->new_position[2] = (float)f0;
	OrientSpawnActionOffsetSpawnPositions(Action_target(object), own_part_2, frame);
	ebx = 1u;
	MEM32(own_part_2 + 0x3CCu) = 1u;
	node_state = NodeGetState(Action_target(object));
	node_state_2 = node_state;
	if (node_state_2 != 0u)
		GameObjectSendSetOrToggleState(Action_target(object), ebx);
	SpawnGroupNodeUpdate(Action_target(object));
	if (node_state_2 != 0u)
		GameObjectSendSetOrToggleState(Action_target(object), 2u);
	MEM32(own_part_2 + 0x3CCu) = 0u;
	Action_done(object) = ebx;
	g_esp = g_esp + 0x48u;
}

/* The OrientSpawnAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OrientSpawnAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t entry_2 = 0, game_object_message = 0, id = 0;

	entry_2 = entry;
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		OrientSpawnActionInit(object, entry_2);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		OrientSpawnActionSpawn(object);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Registers the OrientSpawnAction type (Action 4), named "Orient Spawn": fills its GameObjectType and
   stores it in its family. */
void OrientSpawnAction_Register(uint32_t family)
{
	GameObjectType_size(OrientSpawnActionType_VA) = 0x58u;
	GameObjectType_startup(OrientSpawnActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(OrientSpawnActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(OrientSpawnActionType_VA) = OrientSpawnAction_StateMachine_VA;
	GameObjectType_load(OrientSpawnActionType_VA) = OrientSpawnAction_Load_VA;
	GameObjectType_collect(OrientSpawnActionType_VA) = Action_Collect_VA;
	GameObjectType_version(OrientSpawnActionType_VA) = 2u;
	GameObjectType_flags(OrientSpawnActionType_VA) = 0u;
	GameObjectFamily_types(family)[4] = OrientSpawnActionType_VA;
}

/* Initializes a LogTextAction: copies the vtable words from 0x1A6100, clears its fields, sets +0x50 to
   -1 and +0x54 to 0, and sets entry+0x18 to -1. */
void LogTextActionInit(uint32_t action, uint32_t entry)
{
	uint32_t log_text_action = 0;

	log_text_action = action;
	MEM32(Action_name_VA(log_text_action)) = MEM32(LogTextActionNameText_VA);
	MEM32(Action_name_VA(log_text_action) + 0x4u) = MEM32(LogTextActionNameText_VA + 0x4u);
	MEM8(Action_name_VA(log_text_action) + 0x8u) = MEM8(LogTextActionNameText_VA + 0x8u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	LogTextAction_text(action) = -1;
	MEM8(LogTextAction_voice_VA(action)) = 0u;
	LogTextAction_portrait(action) = 0u;
	MEM32(action + 0x15Cu) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

typedef volatile struct
{
	uint32_t text_rows[52];
} LogTextActionUseXboxText_Locals;

/* Swaps a tutorial text for its Xbox version (0x531 "IDS_006B" for 0x7BB "IDS_006B_XBOX", from a table
   of 12 groups of four) and the sound it plays for 10SecSilence_mono.wav. */
void LogTextActionUseXboxText(uint32_t text_ptr, uint32_t voice)
{
	LogTextActionUseXboxText_Locals *local = NULL;
	uint32_t esi = 0, frame = 0, row_index = 0, row_ptr = 0, row_text = 0, text_number = 0, voice_2 = 0;

	g_esp = g_esp - 0xD0u;
	frame = g_esp;
	local = (LogTextActionUseXboxText_Locals *)XBOX_PTR(frame);
	esi = 0xFFFFFFFFu;
	row_text = 0x531u;
	text_number = MEM32(text_ptr);
	local->text_rows[0] = 0x531u;
	local->text_rows[1] = 0x7B9u;
	local->text_rows[2] = 0x7BBu;
	local->text_rows[3] = 0x7BAu;
	local->text_rows[4] = 0x53Du;
	local->text_rows[5] = 0x7BCu;
	local->text_rows[6] = 0x7BEu;
	local->text_rows[7] = 0x7BDu;
	local->text_rows[8] = 0x544u;
	local->text_rows[9] = 0x7BFu;
	local->text_rows[10] = 0x7C1u;
	local->text_rows[11] = 0x7C0u;
	local->text_rows[12] = 0x545u;
	local->text_rows[13] = 0x7C2u;
	local->text_rows[14] = 0x7C4u;
	local->text_rows[15] = 0x7C3u;
	local->text_rows[16] = 0x546u;
	local->text_rows[17] = 0x7C5u;
	local->text_rows[18] = 0x7C7u;
	local->text_rows[19] = 0x7C6u;
	local->text_rows[20] = 0x54Bu;
	local->text_rows[21] = 0x7C8u;
	local->text_rows[22] = 0x7CAu;
	local->text_rows[23] = 0x7C9u;
	local->text_rows[24] = 0x54Cu;
	local->text_rows[25] = 0x7CBu;
	local->text_rows[26] = 0x7CDu;
	local->text_rows[27] = 0x7CCu;
	local->text_rows[28] = 0x55Du;
	local->text_rows[29] = 0x7CEu;
	local->text_rows[30] = 0x7D0u;
	local->text_rows[31] = 0x7CFu;
	local->text_rows[32] = 0x562u;
	local->text_rows[33] = 0x7D1u;
	local->text_rows[34] = 0x7D3u;
	local->text_rows[35] = 0x7D2u;
	local->text_rows[36] = 0x563u;
	local->text_rows[37] = 0x7DAu;
	local->text_rows[38] = 0x7DCu;
	local->text_rows[39] = 0x7DBu;
	local->text_rows[40] = 0x564u;
	local->text_rows[41] = 0x7D4u;
	local->text_rows[42] = 0x7D6u;
	local->text_rows[43] = 0x7D5u;
	local->text_rows[44] = 0x567u;
	local->text_rows[45] = 0x7D7u;
	local->text_rows[46] = 0x7D9u;
	local->text_rows[47] = 0x7D8u;
	local->text_rows[48] = 0xFFFFFFFFu;
	local->text_rows[49] = 0xFFFFFFFFu;
	local->text_rows[50] = 0xFFFFFFFFu;
	local->text_rows[51] = 0xFFFFFFFFu;
	row_index = 0u;
	row_ptr = frame;
	while (row_text != text_number)
	{
		row_text = MEM32(row_ptr + 0x10u);
		row_index++;
		row_ptr += 0x10u;
		if (row_text == esi)
		{
			g_esp = g_esp + 0xD0u;
			return;
		}
	}
	voice_2 = voice;
	MEM32(text_ptr) = MEM32(frame + 8u + (row_index << 4));
	x86_rep_movs32(voice_2, 0x18F44Cu, 5u);
	MEM16(voice_2 + 0x14u) = MEM16(0x18F460u);
	g_esp = g_esp + 0xD0u;
}

/* The LogTextAction's act: unless it has been done, swaps the text for its Xbox version
   (LogTextActionUseXboxText) and shows it as a message of the mission (MissionMessageShow). */
void LogTextActionApply(uint32_t object)
{
	uint32_t text_number = 0, text_ptr = 0, voice = 0;

	if (Action_done(object) == 0u)
	{
		voice = object + 0x54u;
		text_ptr = object + 0x50u;
		LogTextActionUseXboxText(text_ptr, voice);
		text_number = MEM32(text_ptr);
		if (text_number != 0xFFFFFFFFu)
			MissionMessageShow(text_number, MEM32(object + 0x15Cu), 0u, LogTextAction_portrait(object), voice);
	}
}

/* The LogTextAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LogTextAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t entry_2 = 0, game_object_message = 0, id = 0, log_text_action = 0;

	entry_2 = entry;
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		LogTextActionInit(object, entry_2);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		LogTextActionApply(object);
		return 1u;
	}
	if (id == 0x2329u)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	log_text_action = object;
	vcObjectRelease(LogTextAction_portrait(log_text_action));
	LogTextAction_portrait(log_text_action) = 0u;
	return 1u;
}

/* Reads an object of the LogTextAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LogTextAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t text_char = 0;
	uint32_t action_handle = 0, empty_text_end = 0, entry_index = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, log_text_action = 0, new_entry_index = 0, object = 0, object_handle = 0, random_number = 0, string_table = 0, string_table_2 = 0, text_cursor = 0, text_key = 0, type_2 = 0, version_2 = 0;
	uint32_t action_handle_3 = 0;

	g_esp = g_esp - 0x110u;
	frame = g_esp;
	type_2 = type;
	file_2 = file;
	version_2 = version;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	action_handle = object_handle;
	action_handle_3 = action_handle;
	if (action_handle == 0u)
	{
		g_esp = g_esp + 0x110u;
		return object_handle;
	}
	if (action_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle, &object, &ignored, &ignored_2);
		log_text_action = object;
	}
	else
		log_text_action = GameObjectLastObject;
	if ((int32_t)version_2 >= 1)
	{
		vcFileReadU32(file_2, log_text_action + 0x50u);
		if ((int32_t)version_2 > 1)
		{
			vcFileReadBytes(file_2, log_text_action + 0x54u, 0x104u);
			object_handle = vcObjectLoad(file_2);
			MEM32(log_text_action + 0x158u) = object_handle;
		}
	}
	else
	{
		vcFileReadBytes(file_2, frame + 0x10u, 0x100u);
		text_cursor = frame + 0x10u;
		empty_text_end = text_cursor + 1u;
		do
		{
			text_char = MEM8(text_cursor);
			text_cursor++;
		} while (text_char != 0u);
		if (text_cursor == empty_text_end)
		{
			if ((int32_t)version_2 >= 3)
				vcFileReadU32(file_2, log_text_action + 0x15Cu);
			g_esp = g_esp + 0x110u;
			return action_handle;
		}
		string_table = StringTableGet();
		string_table_2 = string_table;
		entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 0x10u);
		if (entry_index != 0xFFFFFFFFu)
		{
			action_handle = action_handle_3;
			MEM32(log_text_action + 0x50u) = entry_index;
			if ((int32_t)version_2 >= 3)
				vcFileReadU32(file_2, log_text_action + 0x15Cu);
			g_esp = g_esp + 0x110u;
			return action_handle;
		}
		do
		{
			random_number = vcRandom();
			text_key = frame;
			g_edx = text_key;
			x86_call(crt_sprintf, 0x000E3D6Eu, 3, text_key, ActionTextIdFormat_VA, x86_urem64(0u, random_number, 0x186A0u));
			entry_index = vcObjectCacheFindNamedEntryIndex(string_table_2, frame);
		} while (entry_index != 0xFFFFFFFFu);
		ObjectAddString(string_table_2, frame, frame + 0x10u, &new_entry_index, &ignored_2);
		action_handle = action_handle_3;
		MEM32(log_text_action + 0x50u) = new_entry_index;
	}
	if ((int32_t)version_2 >= 3)
		vcFileReadU32(file_2, log_text_action + 0x15Cu);
	g_esp = g_esp + 0x110u;
	return action_handle;
}

/* Registers the LogTextAction type (Action 3), named "Log Text": fills its GameObjectType and stores it
   in its family. */
void LogTextAction_Register(uint32_t family)
{
	GameObjectType_size(LogTextActionType_VA) = 0x160u;
	GameObjectType_startup(LogTextActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(LogTextActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(LogTextActionType_VA) = LogTextAction_StateMachine_VA;
	GameObjectType_load(LogTextActionType_VA) = LogTextAction_Load_VA;
	GameObjectType_collect(LogTextActionType_VA) = Action_Collect_VA;
	GameObjectType_version(LogTextActionType_VA) = 3u;
	GameObjectType_flags(LogTextActionType_VA) = 0u;
	GameObjectFamily_types(family)[3] = LogTextActionType_VA;
}

/* Initializes the action called from AIAssignPathAction_StateMachine: copies the constant template at
   0x1A610C into it, clears its state fields, sets field 0x58 to 0x64, and writes -1 into the second
   argument's field 0x18. */
void AIAssignPathAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t ai_assign_path_action = 0, choice_flags_ptr = 0, choices_left = 0, edx = 0;
	uint32_t t1 = 0;

	ai_assign_path_action = action;
	MEM32(Action_name_VA(ai_assign_path_action)) = MEM32(AIAssignPathActionNameText_VA);
	MEM32(Action_name_VA(ai_assign_path_action) + 0x4u) = MEM32(AIAssignPathActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(ai_assign_path_action) + 0x8u) = MEM32(AIAssignPathActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(ai_assign_path_action) + 0xCu) = MEM16(AIAssignPathActionNameText_VA + 0xCu);
	MEM8(Action_name_VA(ai_assign_path_action) + 0xEu) = MEM8(AIAssignPathActionNameText_VA + 0xEu);
	edx = 0u;
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	choice_flags_ptr = action + 0x54u;
	choices_left = 5u;
	do
	{
		MEM32(choice_flags_ptr - 4u) = edx;
		MEM32(choice_flags_ptr) = edx;
		MEM32(choice_flags_ptr + 4u) = edx;
		t1 = choices_left;
		choices_left = t1 - 1u;
		choice_flags_ptr += 0xCu;
	} while (t1 != 1u);
	AIPathChoice_weight(AIAssignPathAction_choices(action, 0)) = 0x64;
	AIAssignPathAction_chosen(action) = edx;
	GameObjectEntry_timer(entry) = -1;
}

typedef volatile struct
{
	uint32_t sign_out;
} AIAssignPathActionAssignTarget_Locals;

/* Picks a weighted random entry from the action's up-to-5 target table with vcRandom and assigns the
   corresponding game object as target via AIAssignPath, detaching its attachment with AILeavePath and
   entering object state 6 with AIStartActivity. */
void AIAssignPathActionAssignTarget(uint32_t object)
{
	AIAssignPathActionAssignTarget_Locals *local = NULL;
	uint16_t flags = 0;
	uint32_t carried_object = 0, choice_weight_ptr = 0, chosen = 0, chosen_path = 0, done = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, member = 0, member_handle = 0, member_slot = 0, own_part = 0, random_number = 0, target = 0, target_entity = 0, target_handle = 0, total_weight = 0, weight_roll = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIAssignPathActionAssignTarget_Locals *)XBOX_PTR(frame);
	done = Action_done(object);
	i = 0u;
	local->sign_out = 1u;
	if (done != 0u || Action_target(object) == i)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	choice_weight_ptr = object + 0x58u;
	if ((uint32_t)AIPathChoice_weight(AIAssignPathAction_choices(object, 0)) == 0x64u)
		AIAssignPathAction_chosen(object) = i;
	else
	{
		total_weight = 0u;
		i_2 = 0u;
		do
		{
			if (MEM32(choice_weight_ptr - 8u) == i)
				break;
			total_weight += MEM32(choice_weight_ptr);
			MEM32(frame + 4u + i_2 * 4u) = total_weight;
			choice_weight_ptr += 0xCu;
			i_2++;
		} while ((int32_t)i_2 < 5);
		if (i_2 == 1u || total_weight == i)
			AIAssignPathAction_chosen(object) = i;
		else
		{
			random_number = vcRandom();
			weight_roll = x86_urem64(0u, random_number, total_weight);
			chosen = 0u;
			if ((int32_t)i < (int32_t)i_2)
			{
				do
				{
					if ((int32_t)weight_roll <= (int32_t)MEM32(frame + 4u + chosen * 4u))
						break;
					chosen++;
				} while ((int32_t)chosen < (int32_t)i_2);
			}
			AIAssignPathAction_chosen(object) = chosen;
		}
	}
	if (MEM32(object + AIAssignPathAction_chosen(object) * 3u * 4u + 0x50u) == i)
	{
		Action_done(object) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	target_handle = Action_target(object);
	if ((target_handle & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(target_handle, &carried_object, &ignored);
		target_handle = carried_object;
	}
	if ((target_handle & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(object);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
		{
			g_esp = g_esp + 0x18u;
			return;
		}
		own_part = NodeGetOwnPart(target);
		if (own_part == i)
		{
			Action_done(object) = 1u;
			g_esp = g_esp + 0x18u;
			return;
		}
		member_slot = own_part + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != GameObjectLastHandle)
					GameObjectFromHandle(member_handle, &member, &ignored, &ignored_2);
				else
					member = GameObjectLastObject;
				if (member != 0u)
				{
					entity_ai = EntityGetAI(member);
					entity_ai_2 = entity_ai;
					if (entity_ai_2 == 0u)
					{
						g_esp = g_esp + 0x18u;
						return;
					}
					flags = (uint16_t)MEM32(object + (AIAssignPathAction_chosen(object) + 7u) * 3u * 4u);
					AIAssignPathActionGetDirection(flags, frame);
					chosen = AIAssignPathAction_chosen(object);
					chosen_path = MEM32(object + chosen * 3u * 4u + 0x50u);
					if ((chosen_path & 0x3F800u) == 0x7000u)
						AIAssignPath(entity_ai_2, chosen_path, local->sign_out, MEM32(object + (chosen * 3u + 0x15u) * 4u));
					if (MEM32(object + AIAssignPathAction_chosen(object) * 3u * 4u + 0x50u) == 0u && EntityAI_path(entity_ai_2) != 0u)
						AILeavePath(entity_ai_2);
					AIStartActivity(entity_ai_2, 6u);
				}
			}
			member_slot += 4u;
			i++;
		} while ((int32_t)i < 0x64);
		Action_done(object) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	if (target_handle != GameObjectLastHandle)
		GameObjectFromHandle(target_handle, &target_entity, &ignored, &ignored_2);
	else
		target_entity = GameObjectLastObject;
	if (target_entity == i)
	{
		Action_done(object) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_ai = EntityGetAI(target_entity);
	entity_ai_2 = entity_ai;
	if (entity_ai_2 == i)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	flags = (uint16_t)MEM32(object + (AIAssignPathAction_chosen(object) + 7u) * 3u * 4u);
	AIAssignPathActionGetDirection(flags, frame);
	chosen = AIAssignPathAction_chosen(object);
	chosen_path = MEM32(object + chosen * 3u * 4u + 0x50u);
	if ((chosen_path & 0x3F800u) == 0x7000u)
		AIAssignPath(entity_ai_2, chosen_path, local->sign_out, MEM32(object + (chosen * 3u + 0x15u) * 4u));
	if (MEM32(object + AIAssignPathAction_chosen(object) * 3u * 4u + 0x50u) == i && EntityAI_path(entity_ai_2) != i)
		AILeavePath(entity_ai_2);
	AIStartActivity(entity_ai_2, 6u);
	Action_done(object) = 1u;
	g_esp = g_esp + 0x18u;
}

/* The AIAssignPathAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIAssignPathAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	if (id == 0xFFF9u)
	{
		AIAssignPathAction_Init(object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2328u)
	{
		AIAssignPathActionAssignTarget(object);
		return 1u;
	}
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2329u || id == 0xFFFAu)
		return 1u;
	return 0u;
}

/* Reads an object of the AIAssignPathAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIAssignPathAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t action_handle = 0, ai_assign_path_action = 0, choice_flags_ptr = 0, choice_path_ptr = 0, choice_weight_ptr = 0, choice_weight_ptr_2 = 0, file_2 = 0, file_version = 0, flags_left = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, paths_left = 0, type_2 = 0, weights_left = 0, weights_left_2 = 0;
	uint32_t action_handle_3 = 0, version_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	version_2 = version;
	type_2 = type;
	file_version = version;
	file_2 = file;
	object_handle = AIEnabledAction_Load(type_2, file_2, type_2);
	action_handle = object_handle;
	action_handle_3 = action_handle;
	if (action_handle == 0u)
		return object_handle;
	if (action_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(action_handle, &object, &ignored, &ignored_2);
		ai_assign_path_action = object;
	}
	else
		ai_assign_path_action = GameObjectLastObject;
	if ((int32_t)file_version >= 1)
	{
		GameObjectLoad(file_2, &object_handle, &ignored_2);
		MEM32(ai_assign_path_action + 0x50u) = object_handle;
		choice_path_ptr = ai_assign_path_action + 0x5Cu;
		paths_left = 4u;
		do
		{
			if ((int32_t)version_2 <= 3)
				object_handle = 0u;
			else
				GameObjectLoad(file_2, &object_handle, &ignored_2);
			MEM32(choice_path_ptr) = object_handle;
			choice_path_ptr += 0xCu;
			t1 = paths_left;
			paths_left = t1 - 1u;
		} while (t1 != 1u);
		file_version = version_2;
		action_handle = action_handle_3;
	}
	if ((int32_t)file_version > 2)
		vcFileReadU32(file_2, ai_assign_path_action + 0x54u);
	if ((int32_t)file_version <= 3)
	{
		MEM32(ai_assign_path_action + 0x58u) = 0x64u;
		choice_weight_ptr_2 = ai_assign_path_action + 0x64u;
		weights_left = 4u;
		do
		{
			MEM32(choice_weight_ptr_2) = 0u;
			choice_weight_ptr_2 += 0xCu;
			t2 = weights_left;
			weights_left = t2 - 1u;
		} while (t2 != 1u);
		return action_handle;
	}
	choice_flags_ptr = ai_assign_path_action + 0x60u;
	flags_left = 4u;
	do
	{
		vcFileReadU32(file_2, choice_flags_ptr);
		choice_flags_ptr += 0xCu;
		t3 = flags_left;
		flags_left = t3 - 1u;
	} while (t3 != 1u);
	choice_weight_ptr = ai_assign_path_action + 0x58u;
	weights_left_2 = 5u;
	do
	{
		vcFileReadU32(file_2, choice_weight_ptr);
		choice_weight_ptr += 0xCu;
		t4 = weights_left_2;
		weights_left_2 = t4 - 1u;
	} while (t4 != 1u);
	return action_handle_3;
}

/* Registers the AIAssignPathAction type (Action 2), named "AI Assign Path": fills its GameObjectType and
   stores it in its family. */
void AIAssignPathAction_Register(uint32_t family)
{
	GameObjectType_size(AIAssignPathActionType_VA) = 0x90u;
	GameObjectType_startup(AIAssignPathActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AIAssignPathActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AIAssignPathActionType_VA) = AIAssignPathAction_StateMachine_VA;
	GameObjectType_load(AIAssignPathActionType_VA) = AIAssignPathAction_Load_VA;
	GameObjectType_collect(AIAssignPathActionType_VA) = Action_Collect_VA;
	GameObjectType_version(AIAssignPathActionType_VA) = 4u;
	GameObjectType_flags(AIAssignPathActionType_VA) = 0u;
	GameObjectFamily_types(family)[2] = AIAssignPathActionType_VA;
}

/* Resolves the game object the state references (a path or a single handle) with
   NodeGetOwnPart/GameObjectFromHandle and toggles the enabled flag of it and, for a path, each of its
   up-to-100 objects with EntitySetAIEnabled. */
uint32_t AIEnabledActionToggleObjectsEnabled(uint32_t action)
{
	uint32_t eax = 0, i = 0, ignored = 0, ignored_2 = 0, member = 0, member_slot = 0, second_target_entity = 0;

	eax = Action_done(action);
	if (eax != 0u)
		return eax;
	eax = Action_second_target(action);
	if (eax == 0u)
		return eax;
	if ((eax & 0x7C0000u) != 0x80000u)
	{
		eax = Action_target(action);
		if ((eax & 0x7C0000u) != 0x2C0000u || (eax & 0x3F800u) != 0x7800u)
			return eax;
		eax = NodeGetOwnPart(eax);
		if (eax == 0u)
		{
			Action_done(action) = 1u;
			return eax;
		}
		i = 0u;
		member_slot = eax + 0x18u;
		do
		{
			eax = MEM32(member_slot + 0x194u);
			if (eax != 0u)
			{
				eax = MEM32(member_slot);
				if (eax != GameObjectLastHandle)
				{
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
					member = eax;
				}
				else
					member = GameObjectLastObject;
				if (member != 0u)
				{
					eax = EntityGetAI(member);
					if (eax == 0u)
						return eax;
					eax = EntitySetAIEnabled(member, ~EntityAI_flags(eax) & 1u);
				}
			}
			i++;
			member_slot += 4u;
		} while ((int32_t)i < 0x64);
		Action_done(action) = 1u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		second_target_entity = eax;
	}
	else
		second_target_entity = GameObjectLastObject;
	if (second_target_entity == 0u)
	{
		Action_done(action) = 1u;
		return eax;
	}
	eax = EntityGetAI(second_target_entity);
	if (eax == 0u)
		return eax;
	eax = EntitySetAIEnabled(second_target_entity, ~EntityAI_flags(eax) & 1u);
	Action_done(action) = 1u;
	return eax;
}

/* When the action's +0x40 flag is set and +0x48 is non-zero, takes the game object from EntityGetAI(0)
   and calls EntitySetAIEnabled with the inverse of its enabled bit, then clears +0x40. */
uint32_t AIEnabledActionToggleObjectEnabled(uint32_t action)
{
	uint32_t eax = 0;

	eax = Action_done(action);
	if (eax != 0u)
	{
		eax = Action_target(action);
		if (eax != 0u)
		{
			eax = EntityGetAI(0u);
			if (eax != 0u)
			{
				eax = EntitySetAIEnabled(0u, ~EntityAI_flags(eax) & 1u);
				Action_done(action) = 0u;
			}
		}
	}
	return eax;
}

/* The AIEnabledAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIEnabledAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action = 0, action_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0xF009u)
		{
			ActionRetarget(handle, data);
			return 1u;
		}
		if (id == 0x2328u)
		{
			AIEnabledActionToggleObjectsEnabled(object);
			return 1u;
		}
		if (id == 0x2329u)
		{
			AIEnabledActionToggleObjectEnabled(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	action = object;
	action_2 = action;
	MEM32(Action_name_VA(action_2)) = MEM32(AIEnabledActionNameText_VA);
	MEM32(Action_name_VA(action_2) + 0x4u) = MEM32(AIEnabledActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(action_2) + 0x8u) = MEM16(AIEnabledActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(action_2) + 0xAu) = MEM8(AIEnabledActionNameText_VA + 0xAu);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the AIEnabledAction type (Action 1), named "AI Enabled": fills its GameObjectType and stores
   it in its family. */
void AIEnabledAction_Register(uint32_t family)
{
	GameObjectType_version(AIEnabledActionType_VA) = 0u;
	GameObjectType_flags(AIEnabledActionType_VA) = 0u;
	GameObjectType_size(AIEnabledActionType_VA) = 0x50u;
	GameObjectType_startup(AIEnabledActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AIEnabledActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AIEnabledActionType_VA) = AIEnabledAction_StateMachine_VA;
	GameObjectType_load(AIEnabledActionType_VA) = AIEnabledAction_Load_VA;
	GameObjectType_collect(AIEnabledActionType_VA) = Action_Collect_VA;
	GameObjectFamily_types(family)[1] = AIEnabledActionType_VA;
}

/* Clears the node's actions with ActionClear and copies the default node-state block (globals
   0x1A6128-0x1A6132) into the state, zeroing field 0x50 and setting the caller's field 0x18 to -1. */
void NodeStateActionResetNode(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t node_state_action = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ActionClear(handle);
	node_state_action = action;
	MEM32(Action_name_VA(node_state_action)) = MEM32(NodeStateActionNameText_VA);
	MEM32(Action_name_VA(node_state_action) + 0x4u) = MEM32(NodeStateActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(node_state_action) + 0x8u) = MEM16(NodeStateActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(node_state_action) + 0xAu) = MEM8(NodeStateActionNameText_VA + 0xAu);
	NodeStateAction_state(action) = 0;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* If the node's applied flag at offset 0x40 is clear, resolves the object handle at 0x48 with
   GameObjectFromHandle and calls GameObjectSendSetOrToggleState with state 1 or 2 (taken from the node's
   mode field 0x50, or inverted from the object's field 0xC8 when the mode is 0), then sets the flag. */
void NodeStateActionActivateObject(uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, state = 0, state_2 = 0, target = 0;

	if (Action_done(object) != 0u)
		return;
	target = Action_target(object);
	if (target == 0u)
		return;
	if (target != GameObjectLastHandle)
		GameObjectFromHandle(target, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	state_2 = NodeStateAction_state(object);
	if (state_2 != 0u)
	{
		if (state_2 == 1u)
		{
			GameObjectSendSetOrToggleState(Action_target(object), state_2);
			Action_done(object) = 1u;
			return;
		}
		if (state_2 == 2u)
			GameObjectSendSetOrToggleState(Action_target(object), state_2);
		Action_done(object) = 1u;
		return;
	}
	state = Node_state(node);
	if (state == 2u)
	{
		GameObjectSendSetOrToggleState(Action_target(object), 1u);
		Action_done(object) = 1u;
		return;
	}
	if (state == 1u)
	{
		GameObjectSendSetOrToggleState(Action_target(object), 2u);
		Action_done(object) = 1u;
		return;
	}
	Action_done(object) = 1u;
}

/* If the node's applied flag at offset 0x40 is set, resolves the object handle at 0x48 with
   GameObjectFromHandle and calls GameObjectSendSetOrToggleState with the opposite state (1 when the
   object's field 0xC8 is 2, else 2), then clears the flag. */
void NodeStateActionDeactivateObject(uint32_t action)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, state = 0, target = 0;

	if (Action_done(action) == 0u)
		return;
	target = Action_target(action);
	if (target == 0u)
		return;
	if (target != GameObjectLastHandle)
		GameObjectFromHandle(target, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	state = Node_state(node);
	if (state == 2u)
	{
		GameObjectSendSetOrToggleState(Action_target(action), 1u);
		Action_done(action) = 0u;
		return;
	}
	if (state == 1u)
		GameObjectSendSetOrToggleState(Action_target(action), 2u);
	Action_done(action) = 0u;
}

/* Builds a label with crt_sprintf from a mode string chosen by the node's field 0x50 (an "Off"/"?"/text
   constant) and the object name at 0x48 fetched via NodeFormatNameAndIndex or NotAssignedText_VA. */
void NodeStateActionFormatText(uint32_t action, uint32_t text)
{
	uint8_t on_text_end = 0, toggle_text_end = 0;
	uint16_t toggle_text_tail = 0;
	uint32_t frame = 0, ignored = 0, node_text = 0, state = 0, state_less_one = 0, target = 0, text_buffer = 0;
	uint32_t text_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	text_2 = text;
	MEM32(frame + 1u) = 0u;
	MEM32(frame + 5u) = 0u;
	MEM32(frame + 9u) = 0u;
	MEM16(frame + 0xDu) = 0u;
	MEM8(frame + 0xFu) = 0u;
	t1 = NodeStateAction_state(action);
	state = t1;
	if (t1 == 0u)
	{
		toggle_text_tail = MEM16(ToggleText_VA + 0x4u);
		MEM32(frame) = MEM32(ToggleText_VA);
		toggle_text_end = MEM8(ToggleText_VA + 0x6u);
		MEM16(frame + 4u) = toggle_text_tail;
		MEM8(frame + 6u) = toggle_text_end;
	}
	else
	{
		t2 = state;
		state_less_one = t2 - 1u;
		if (t2 == 1u)
		{
			on_text_end = MEM8(NodeStateOnText_VA + 0x2u);
			MEM16(frame) = MEM16(NodeStateOnText_VA);
			MEM8(frame + 2u) = on_text_end;
		}
		else if (state_less_one == 1u)
			MEM32(frame) = 0x66664Fu;
		else
			MEM16(frame) = 0x3Fu;
	}
	target = Action_target(action);
	if (target == 0u)
		node_text = NotAssignedText_VA;
	else
		NodeFormatNameAndIndex(target, &node_text, &ignored);
	text_buffer = text_2;
	g_edx = text_buffer;
	x86_call(crt_sprintf, 0x000E486Du, 4, text_buffer, NodeStateActionFormat_VA, node_text, frame);
	g_esp = g_esp + 0x10u;
}

/* The NodeStateAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t NodeStateAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		NodeStateActionResetNode(handle, object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xF009u)
	{
		ActionRetarget(handle, data);
		return 1u;
	}
	if (id == 0x2328u)
	{
		NodeStateActionActivateObject(object);
		return 1u;
	}
	if (id == 0x2329u)
	{
		NodeStateActionDeactivateObject(object);
		return 1u;
	}
	if (id == 0x232Au)
	{
		NodeStateActionFormatText(object_2, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	return 1u;
}

/* Registers the NodeStateAction type (Action 0), named "Node State": fills its GameObjectType and stores
   it in its family. */
void NodeStateAction_Register(uint32_t family)
{
	GameObjectType_size(NodeStateActionType_VA) = 0x54u;
	GameObjectType_startup(NodeStateActionType_VA) = DoNothing_VA;
	GameObjectType_shutdown(NodeStateActionType_VA) = DoNothing_VA;
	GameObjectType_state_machine(NodeStateActionType_VA) = NodeStateAction_StateMachine_VA;
	GameObjectType_load(NodeStateActionType_VA) = AIEnabledActionLoadOptionalValue_VA;
	GameObjectType_collect(NodeStateActionType_VA) = Action_Collect_VA;
	GameObjectType_version(NodeStateActionType_VA) = 1u;
	GameObjectType_flags(NodeStateActionType_VA) = 0u;
	GameObjectFamily_types(family)[0] = NodeStateActionType_VA;
}

void ActionFamilyRegister_entry(void)
{
	ActionFamilyRegister();
	g_esp += 4u;
}

void ActionTypesShutdown_entry(void)
{
	ActionTypesShutdown();
	g_esp += 4u;
}

void AIEnabledAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledAction_Load(g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Action_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Action_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ActionClear_entry(void)
{
	ActionClear(ARG32(0));
	g_esp += 4u;
}

void ActionRetarget_entry(void)
{
	g_eax = ActionRetarget(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectRemoveAction_entry(void)
{
	ObjectRemoveAction(g_eax, ARG32(1));
	g_esp += 4u;
}

void OrientSpawnActionOffsetSpawnPositions_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OrientSpawnActionOffsetSpawnPositions(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDoorsActionStateReset_entry(void)
{
	CyclopsDoorsActionStateReset(g_eax, ARG32(0));
	g_esp += 4u;
}

void CyclopsDoorsActionStateCheckAndNotify_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CyclopsDoorsActionStateCheckAndNotify(g_ecx, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDoorsActionFormatStatusText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CyclopsDoorsActionFormatStatusText(g_edx, g_esi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDoorsAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsDoorsAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDoorsAction_Register_entry(void)
{
	CyclopsDoorsAction_Register(ARG32(0));
	g_esp += 4u;
}

void ControllerItemsDisableFromMask_entry(void)
{
	ControllerItemsDisableFromMask(g_esi);
	g_esp += 4u;
}

void DisableControllerItemsAction_StateMachine_entry(void)
{
	g_eax = DisableControllerItemsAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void DisableControllerItemsAction_Register_entry(void)
{
	DisableControllerItemsAction_Register(ARG32(0));
	g_esp += 4u;
}

void RumbleActionApplyVibration_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RumbleActionApplyVibration(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RumbleActionFormatDescription_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RumbleActionFormatDescription(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RumbleAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RumbleAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RumbleAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RumbleAction_Load(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RumbleAction_Register_entry(void)
{
	RumbleAction_Register(ARG32(0));
	g_esp += 4u;
}

void MovePlayerActionMovePlayerToTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MovePlayerActionMovePlayerToTarget(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovePlayerAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovePlayerAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovePlayerAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovePlayerAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovePlayerAction_Register_entry(void)
{
	MovePlayerAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetHealthActionInit_entry(void)
{
	SetHealthActionInit(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void SetHealthAction_Apply_entry(void)
{
	SetHealthAction_Apply(g_ebx);
	g_esp += 4u;
}

void SetHealthAction_StateMachine_entry(void)
{
	g_eax = SetHealthAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AIEnabledActionLoadOptionalValue_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledActionLoadOptionalValue(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetHealthAction_Register_entry(void)
{
	SetHealthAction_Register(ARG32(0));
	g_esp += 4u;
}

void AIActivateWeaponSetAction_Apply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIActivateWeaponSetAction_Apply(g_ecx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActivateWeaponSetAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActivateWeaponSetAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActivateWeaponSetAction_Register_entry(void)
{
	AIActivateWeaponSetAction_Register(ARG32(0));
	g_esp += 4u;
}

void AISetHUDVisibleAction_Init_entry(void)
{
	AISetHUDVisibleAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void AISetHUDVisibleAction_StateMachine_entry(void)
{
	g_eax = AISetHUDVisibleAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void AISetHUDVisibleAction_Register_entry(void)
{
	AISetHUDVisibleAction_Register(ARG32(0));
	g_esp += 4u;
}

void QueueIMusicAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = QueueIMusicAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QueueIMusicAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = QueueIMusicAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QueueIMusicAction_Register_entry(void)
{
	QueueIMusicAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetKeyValAction_Init_entry(void)
{
	SetKeyValAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void SetKeyValAction_Apply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SetKeyValAction_Apply(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetKeyValAction_FormatText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SetKeyValAction_FormatText(g_eax, g_edx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetKeyValAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetKeyValAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetKeyValAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetKeyValAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetKeyValAction_Register_entry(void)
{
	SetKeyValAction_Register(ARG32(0));
	g_esp += 4u;
}

void AITakeOffAction_Init_entry(void)
{
	AITakeOffAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void AITakeOffAction_StartTakeOff_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AITakeOffAction_StartTakeOff(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITakeOffAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AITakeOffAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnabledAction_LoadTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledAction_LoadTarget(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITakeOffAction_Register_entry(void)
{
	AITakeOffAction_Register(ARG32(0));
	g_esp += 4u;
}

void ResetSpawnAction_ResetEntity_entry(void)
{
	ResetSpawnAction_ResetEntity(g_edi);
	g_esp += 4u;
}

void ResetSpawnAction_StateMachine_entry(void)
{
	g_eax = ResetSpawnAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void ResetSpawnAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ResetSpawnAction_Load(g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ResetSpawnAction_Register_entry(void)
{
	ResetSpawnAction_Register(ARG32(0));
	g_esp += 4u;
}

void AILandAction_StartLand_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AILandAction_StartLand(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AILandAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AILandAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AILandAction_Register_entry(void)
{
	AILandAction_Register(ARG32(0));
	g_esp += 4u;
}

void AISetTransformAction_Init_entry(void)
{
	AISetTransformAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void AISetTransformAction_SendTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AISetTransformAction_SendTransform(g_ecx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AISetTransformAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AISetTransformAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AISetTransformAction_Register_entry(void)
{
	AISetTransformAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetCollisionAction_Init_entry(void)
{
	SetCollisionAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void SetCollisionAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetCollisionAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetCollisionAction_Register_entry(void)
{
	SetCollisionAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetVisibilityAction_Init_entry(void)
{
	SetVisibilityAction_Init(g_eax, ARG32(0));
	g_esp += 4u;
}

void SetVisibilityAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetVisibilityAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetVisibilityAction_Register_entry(void)
{
	SetVisibilityAction_Register(ARG32(0));
	g_esp += 4u;
}

void AISetThemeActionApply_entry(void)
{
	AISetThemeActionApply(g_ebx);
	g_esp += 4u;
}

void AISetThemeActionApplyReturn_entry(void)
{
	g_eax = AISetThemeActionApplyReturn(g_eax, g_ebx);
	g_esp += 4u;
}

void AISetThemeAction_StateMachine_entry(void)
{
	g_eax = AISetThemeAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AISetThemeAction_Register_entry(void)
{
	AISetThemeAction_Register(ARG32(0));
	g_esp += 4u;
}

void AISetImmobileActionApply_entry(void)
{
	AISetImmobileActionApply(g_ebx);
	g_esp += 4u;
}

void AISetImmobileAction_StateMachine_entry(void)
{
	g_eax = AISetImmobileAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AIEnabledActionLoadValueAlways_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledActionLoadValueAlways(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AISetImmobileAction_Register_entry(void)
{
	AISetImmobileAction_Register(ARG32(0));
	g_esp += 4u;
}

void SpawnActionApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpawnActionApply(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnabledActionLoadNoValue_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledActionLoadNoValue(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnAction_Register_entry(void)
{
	SpawnAction_Register(ARG32(0));
	g_esp += 4u;
}

void AISetGridNavActionReset_entry(void)
{
	AISetGridNavActionReset(g_eax, ARG32(0));
	g_esp += 4u;
}

void AISetGridNavActionApply_entry(void)
{
	AISetGridNavActionApply(g_ebx);
	g_esp += 4u;
}

void AISetGridNavAction_StateMachine_entry(void)
{
	g_eax = AISetGridNavAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AISetGridNavAction_Register_entry(void)
{
	AISetGridNavAction_Register(ARG32(0));
	g_esp += 4u;
}

void AIAssignBFOActionInit_entry(void)
{
	AIAssignBFOActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIAssignBFOActionApply_entry(void)
{
	AIAssignBFOActionApply(g_edi);
	g_esp += 4u;
}

void AIAssignBFOAction_StateMachine_entry(void)
{
	g_eax = AIAssignBFOAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AIAssignBFOAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIAssignBFOAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAssignBFOAction_Register_entry(void)
{
	AIAssignBFOAction_Register(ARG32(0));
	g_esp += 4u;
}

void KillAIChannelActionInit_entry(void)
{
	KillAIChannelActionInit(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void KillAIChannelActionApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	KillAIChannelActionApply(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KillAIChannelAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = KillAIChannelAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KillAIChannelAction_Register_entry(void)
{
	KillAIChannelAction_Register(ARG32(0));
	g_esp += 4u;
}

void EnableAIChannelActionInit_entry(void)
{
	EnableAIChannelActionInit(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void EnableAIChannelAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EnableAIChannelAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnableAIChannelAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EnableAIChannelAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnableAIChannelAction_Register_entry(void)
{
	EnableAIChannelAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetObjectivePosActionInit_entry(void)
{
	SetObjectivePosActionInit(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void SetObjectivePosAction_StateMachine_entry(void)
{
	g_eax = SetObjectivePosAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void SetObjectivePosAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetObjectivePosAction_Load(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetObjectivePosAction_Register_entry(void)
{
	SetObjectivePosAction_Register(ARG32(0));
	g_esp += 4u;
}

void PlayerActionInit_entry(void)
{
	PlayerActionInit(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void PlayerActionSetTargetFlag_entry(void)
{
	PlayerActionSetTargetFlag(g_edi);
	g_esp += 4u;
}

void PlayerAction_StateMachine_entry(void)
{
	g_eax = PlayerAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void PlayerAction_Register_entry(void)
{
	PlayerAction_Register(ARG32(0));
	g_esp += 4u;
}

void LoadMapActionInit_entry(void)
{
	LoadMapActionInit(g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void LoadMapAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LoadMapAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LoadMapAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LoadMapAction_Load(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LoadMapAction_Register_entry(void)
{
	LoadMapAction_Register(ARG32(0));
	g_esp += 4u;
}

void FreezePlayerActionInit_entry(void)
{
	FreezePlayerActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void FreezePlayerActionApplyFreeze_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FreezePlayerActionApplyFreeze(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FreezePlayerAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FreezePlayerAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FreezePlayerAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FreezePlayerAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FreezePlayerAction_Register_entry(void)
{
	FreezePlayerAction_Register(ARG32(0));
	g_esp += 4u;
}

void SetClearTimerActionInit_entry(void)
{
	SetClearTimerActionInit(g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SetClearTimerActionClearTimer_entry(void)
{
	SetClearTimerActionClearTimer(g_esi);
	g_esp += 4u;
}

void SetClearTimerActionApplyTimer_entry(void)
{
	SetClearTimerActionApplyTimer(g_ecx, g_esi);
	g_esp += 4u;
}

void SetClearTimerAction_StateMachine_entry(void)
{
	g_eax = SetClearTimerAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void SetClearTimerAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SetClearTimerAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SetClearTimerAction_Register_entry(void)
{
	SetClearTimerAction_Register(ARG32(0));
	g_esp += 4u;
}

void CompleteObjectiveActionInit_entry(void)
{
	CompleteObjectiveActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void CompleteObjectiveActionFinishObjective_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CompleteObjectiveActionFinishObjective(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveActionFormatText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CompleteObjectiveActionFormatText(g_esi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CompleteObjectiveAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CompleteObjectiveAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveAction_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CompleteObjectiveAction_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveAction_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CompleteObjectiveAction_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CompleteObjectiveAction_Register_entry(void)
{
	CompleteObjectiveAction_Register(ARG32(0));
	g_esp += 4u;
}

void PostObjectiveActionInit_entry(void)
{
	PostObjectiveActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void PostObjectiveAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PostObjectiveAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PostObjectiveAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PostObjectiveAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PostObjectiveAction_Register_entry(void)
{
	PostObjectiveAction_Register(ARG32(0));
	g_esp += 4u;
}

void ApplyDamageActionInit_entry(void)
{
	ApplyDamageActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void ApplyDamageActionSendDamage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ApplyDamageActionSendDamage(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ApplyDamageAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ApplyDamageAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ApplyDamageAction_Register_entry(void)
{
	ApplyDamageAction_Register(ARG32(0));
	g_esp += 4u;
}

void OrientSpawnActionInit_entry(void)
{
	OrientSpawnActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void OrientSpawnAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OrientSpawnAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OrientSpawnActionSpawn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OrientSpawnActionSpawn(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OrientSpawnAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OrientSpawnAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OrientSpawnAction_Register_entry(void)
{
	OrientSpawnAction_Register(ARG32(0));
	g_esp += 4u;
}

void LogTextActionInit_entry(void)
{
	LogTextActionInit(g_eax, ARG32(0));
	g_esp += 4u;
}

void LogTextActionUseXboxText_entry(void)
{
	LogTextActionUseXboxText(g_ebx, ARG32(0));
	g_esp += 4u;
}

void LogTextActionApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LogTextActionApply(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LogTextAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LogTextAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LogTextAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LogTextAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LogTextAction_Register_entry(void)
{
	LogTextAction_Register(ARG32(0));
	g_esp += 4u;
}

void AIAssignPathAction_Init_entry(void)
{
	AIAssignPathAction_Init(g_ecx, ARG32(0));
	g_esp += 4u;
}

void AIAssignPathActionAssignTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIAssignPathActionAssignTarget(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAssignPathAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIAssignPathAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAssignPathAction_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIAssignPathAction_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAssignPathAction_Register_entry(void)
{
	AIAssignPathAction_Register(ARG32(0));
	g_esp += 4u;
}

void AIEnabledActionToggleObjectsEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledActionToggleObjectsEnabled(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnabledActionToggleObjectEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledActionToggleObjectEnabled(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnabledAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnabledAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnabledAction_Register_entry(void)
{
	AIEnabledAction_Register(ARG32(0));
	g_esp += 4u;
}

void NodeStateActionResetNode_entry(void)
{
	NodeStateActionResetNode(g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void NodeStateActionActivateObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeStateActionActivateObject(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeStateActionDeactivateObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeStateActionDeactivateObject(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeStateActionFormatText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeStateActionFormatText(g_ecx, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeStateAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeStateAction_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeStateAction_Register_entry(void)
{
	NodeStateAction_Register(ARG32(0));
	g_esp += 4u;
}
