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
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ActionFamily_VA, 0u, 0x86u);
	family = ActionFamily_VA;
	GameObjectFamily_name(ActionFamily_VA) = ActionText_VA;
	GameObjectFamily_startup(ActionFamily_VA) = 0u;
	GameObjectFamily_shutdown(ActionFamily_VA) = 0u;
	GameObjectFamily_version(ActionFamily_VA) = 0u;
	GameObjectFamily_type_count(ActionFamily_VA) = 0x25u;
	NodeStateAction_Register(family);
	family = ActionFamily_VA;
	AIEnabledAction_Register(family);
	family = ActionFamily_VA;
	AIAssignPathAction_Register(family);
	family = ActionFamily_VA;
	LogTextAction_Register(family);
	family = ActionFamily_VA;
	OrientSpawnAction_Register(family);
	family = ActionFamily_VA;
	ApplyDamageAction_Register(family);
	family = ActionFamily_VA;
	PostObjectiveAction_Register(family);
	family = ActionFamily_VA;
	CompleteObjectiveAction_Register(family);
	family = ActionFamily_VA;
	SetClearTimerAction_Register(family);
	family = ActionFamily_VA;
	FreezePlayerAction_Register(family);
	family = ActionFamily_VA;
	LoadMapAction_Register(family);
	family = ActionFamily_VA;
	PlayerAction_Register(family);
	family = ActionFamily_VA;
	SetObjectivePosAction_Register(family);
	family = ActionFamily_VA;
	EnableAIChannelAction_Register(family);
	family = ActionFamily_VA;
	KillAIChannelAction_Register(family);
	family = ActionFamily_VA;
	AIAssignBFOAction_Register(family);
	family = ActionFamily_VA;
	AISetGridNavAction_Register(family);
	family = ActionFamily_VA;
	SpawnAction_Register(family);
	family = ActionFamily_VA;
	AISetImmobileAction_Register(family);
	family = ActionFamily_VA;
	AISetThemeAction_Register(family);
	family = ActionFamily_VA;
	SetVisibilityAction_Register(family);
	family = ActionFamily_VA;
	SetCollisionAction_Register(family);
	family = ActionFamily_VA;
	AISetTransformAction_Register(family);
	family = ActionFamily_VA;
	AILandAction_Register(family);
	family = ActionFamily_VA;
	ResetSpawnAction_Register(family);
	family = ActionFamily_VA;
	AITakeOffAction_Register(family);
	family = ActionFamily_VA;
	SetKeyValAction_Register(family);
	family = ActionFamily_VA;
	QueueIMusicAction_Register(family);
	family = ActionFamily_VA;
	AISetHUDVisibleAction_Register(family);
	family = ActionFamily_VA;
	AIActivateWeaponSetAction_Register(family);
	family = ActionFamily_VA;
	SetHealthAction_Register(family);
	family = ActionFamily_VA;
	MovePlayerAction_Register(family);
	family = ActionFamily_VA;
	RumbleAction_Register(family);
	family = ActionFamily_VA;
	DisableControllerItemsAction_Register(family);
	family = ActionFamily_VA;
	CyclopsDoorsAction_Register(family);
	definition = ActionFamily_VA;
	family = 9u;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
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

/* Reads an object of the AIEnabledAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIEnabledAction_Load(uint32_t ecx, uint32_t load_file, uint32_t load_type)
{
	uint32_t bytes = 0, data = 0, eax = 0, ebx = 0, esi = 0, family = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file_2 = 0, size = 0, to = 0, type = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	load_file_2 = load_file;
	size = 4u;
	data = g_esp;
	type = load_type;
	family = 9u;
	file = load_file_2;
	MEM32(g_esp) = 0u;
	eax = GameObjectCreateInFile(file, family, type, data, size);
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 4u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	bytes = 0x40u;
	to = eax;
	file = load_file_2;
	x86_call(vcFileReadBytes_entry, 0x00039B62u, 3, file, to, bytes);
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	file = load_file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(ebx + 0x48u) = eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	file = load_file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(ebx + 0x4Cu) = eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		file = load_file_2;
		ebx = eax;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(ebx + 0x44u) = eax;
		eax = esi;
		g_esp = g_esp + 4u;
		return eax;
	}
	ebx = GameObjectLastObject;
	file = load_file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(ebx + 0x44u) = eax;
	eax = esi;
	g_esp = g_esp + 4u;
	return eax;
}

/* Collects what an object of any Action type refers to that has to be saved (GameObjectCollect). */
uint32_t Action_Collect(uint32_t action_handle, uint32_t changed)
{
	uint32_t action_handle_2 = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, object_handle = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
	{
		handle = action_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_changed;
	list = edi;
	object_handle = MEM32(esi + 0x4Cu);
	eax = GameObjectCollect(object_handle, list);
	list = edi;
	object_handle = MEM32(esi + 0x48u);
	ebx = eax;
	eax = GameObjectCollect(object_handle, list);
	eax |= ebx;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and clears the object's action-list fields 0x44, 0x48,
   0x4C and flags field 0x40. */
void ActionClear(uint32_t action_handle)
{
	uint32_t action = 0, action_handle_2 = 0, ignored = 0, ignored_2 = 0;

	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
	{
		action_handle = action_handle_2;
		GameObjectFromHandle(action_handle, &action, &ignored, &ignored_2);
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
	uint32_t action = 0, action_handle_2 = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_node = 0;

	saved_node = node;
	action_handle_2 = action_handle;
	if (action_handle_2 != GameObjectLastHandle)
	{
		action_handle = action_handle_2;
		GameObjectFromHandle(action_handle, &action, &ignored, &ignored_2);
	}
	else
		action = GameObjectLastObject;
	if (action != 0u)
	{
		ecx = saved_node;
		if (Action_target(action) == MEM32(ecx + 8u))
		{
			Action_target(action) = MEM32(ecx + 0xCu);
			if (Action_second_target(action) == MEM32(ecx))
				Action_second_target(action) = MEM32(ecx + 4u);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, position = 0, spawn_group_node = 0, spawn_group_node_handle = 0, spawn_group_node_handle_2 = 0;
	uint32_t saved_eax = 0, stack = 0, saved_new_position = 0, stack_1FFFFC = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_1FFFFC = points;
	saved_new_position = new_position;
	edi = stack_1FFFFC;
	if (edi != 0u)
	{
		spawn_group_node_handle = node_handle;
		if (spawn_group_node_handle == 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		if (spawn_group_node_handle != GameObjectLastHandle)
		{
			spawn_group_node_handle_2 = spawn_group_node_handle;
			GameObjectFromHandle(spawn_group_node_handle_2, &spawn_group_node, &ignored, &ignored_2);
		}
		else
			spawn_group_node = GameObjectLastObject;
		stack = spawn_group_node + 0x7Cu;
		stack_1FFFFC = g_esp;
		ebx = saved_new_position;
		ecx = stack;
		eax = stack_1FFFFC;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edx = 0u;
		if ((int32_t)MEM32(edi) <= 0)
		{
			position = saved_new_position;
			spawn_group_node_handle_2 = spawn_group_node_handle;
			GameObjectMoveTo(edx, spawn_group_node_handle_2, position);
			g_esp = g_esp + 0xCu;
			return;
		}
		stack = g_esp;
		esi = 0u;
		do
		{
			eax = MEM32(edi + 8u) + esi;
			saved_eax = eax;
			stack_1FFFFC = eax;
			ebx = saved_eax;
			ecx = stack;
			eax = stack_1FFFFC;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			edx++;
			esi += 0x30u;
		} while ((int32_t)edx < (int32_t)MEM32(edi));
		position = saved_new_position;
		spawn_group_node_handle_2 = spawn_group_node_handle;
		GameObjectMoveTo(edx, spawn_group_node_handle_2, position);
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

/* When the object's 0x40 flag is clear, looks up the handle at 0x48 with
   PlayerStandInEntityNodeGetObject, and if its type bits match 0x80000/0xC800 sends
   GameObjectSendMessage 0x3EC with the inverse of the 0x50 flag, then sets 0x40. */
void CyclopsDoorsActionStateCheckAndNotify(uint32_t ecx, uint32_t action, uint32_t handle)
{
	uint32_t zero = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, receiver = 0, sender = 0, target = 0;
	uint32_t saved_handle = 0;

	g_esp = g_esp - 4u;
	saved_handle = handle;
	MEM32(g_esp) = ecx;
	if (Action_done(action) == 0u)
	{
		target = Action_target(action);
		if (target != 0u)
		{
			node_handle = target;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			if ((eax & 0x7C0000u) == 0x80000u && (eax & 0x3F800u) == 0xC800u)
			{
				zero = CyclopsDoorsAction_open(action) == 0u;
				data_size = 4u;
				data = g_esp;
				receiver = eax;
				sender = saved_handle;
				message_id = 0x3ECu;
				MEM32(g_esp) = zero == 0u;
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &action);
			}
			MEM32(action + 0x40u) = 1u;
		}
	}
	g_esp = g_esp + 4u;
}

/* Builds the door's status string with crt_sprintf using the format at 0x1A5E34, picking OpenText_VA or
   CloseText_VA from the object's 0x50 flag and the target name from the handle at 0x48 via
   NodeFormatNameAndIndex. */
void CyclopsDoorsActionFormatStatusText(uint32_t edx, uint32_t action, uint32_t text)
{
	uint32_t arg3 = 0, arg4 = 0, buffer = 0, cyclops_doors_action = 0, eax = 0, edi = 0, format = 0, node_handle = 0, target = 0;
	uint32_t saved_text = 0;

	saved_text = text;
	edi = OpenText_VA;
	if (CyclopsDoorsAction_open(action) == 0u)
		edi = CloseText_VA;
	target = Action_target(action);
	if (target == 0u)
		eax = NotAssignedText_VA;
	else
	{
		node_handle = target;
		NodeFormatNameAndIndex(node_handle, &eax, &edx);
	}
	arg4 = edi;
	arg3 = eax;
	cyclops_doors_action = action;
	format = CyclopsDoorsActionStatusFormat_VA;
	buffer = saved_text;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000DE8CBu, 5, buffer, format, cyclops_doors_action, arg3, arg4);
}

/* The CyclopsDoorsAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CyclopsDoorsAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, cyclops_doors_action = 0, cyclops_doors_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, node = 0, text = 0;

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
	if (id == 0xFFF9u)
	{
		cyclops_doors_action = object;
		game_object_entry_2 = game_object_entry;
		CyclopsDoorsActionStateReset(cyclops_doors_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		cyclops_doors_action_2 = object;
		handle_2 = handle;
		CyclopsDoorsActionStateCheckAndNotify(handle, cyclops_doors_action_2, handle_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x232Au)
	{
		cyclops_doors_action_2 = object;
		text = data;
		CyclopsDoorsActionFormatStatusText(game_object_entry, cyclops_doors_action_2, text);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Registers the CyclopsDoorsAction type (Action 36), named "Cyclops Doors": fills its GameObjectType and
   stores it in its family. */
void CyclopsDoorsAction_Register(uint32_t family)
{
	GameObjectType_version(CyclopsDoorsActionType_VA) = 0u;
	GameObjectType_flags(CyclopsDoorsActionType_VA) = 0u;
	GameObjectType_size(CyclopsDoorsActionType_VA) = 0x54u;
	GameObjectType_startup(CyclopsDoorsActionType_VA) = 0x59010u;
	GameObjectType_shutdown(CyclopsDoorsActionType_VA) = 0x59010u;
	GameObjectType_state_machine(CyclopsDoorsActionType_VA) = 0xDE8D0u;
	GameObjectType_load(CyclopsDoorsActionType_VA) = 0xE0E80u;
	GameObjectType_collect(CyclopsDoorsActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[36] = CyclopsDoorsActionType_VA;
}

/* Reads the bitmask at esi+0x50 and ORs each set bit into the matching ControllerItemsDisabled_VA flag
   (ControllerItems_b, y, white_black_right_thumb, right_stick, dpad_left, dpad_up_down, dpad_right,
   triggers, a, left_x, left_y), then marks the action done at esi+0x40. */
void ControllerItemsDisableFromMask(uint32_t esi)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, items = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	if (Action_done(esi) != 0u)
		return;
	items = DisableControllerItemsAction_items(esi);
	if (items == 0u)
	{
		ControllerItemsDisabledClear();
		Action_done(esi) = 1u;
		return;
	}
	t1 = items & 1u;
	overflow = 0u;
	zero = t1 == 0u;
	negative = t1 >> 7;
	edx = ControllerItems_b(ControllerItemsDisabled_VA);
	ControllerItems_x(ControllerItemsDisabled_VA) = ControllerItems_x(ControllerItemsDisabled_VA) | (((negative ^ overflow) | zero) == 0u);
	t2 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 2u;
	overflow = 0u;
	zero = t2 == 0u;
	negative = t2 >> 7;
	eax = ControllerItems_y(ControllerItemsDisabled_VA);
	ControllerItems_b(ControllerItemsDisabled_VA) = edx | (((negative ^ overflow) | zero) == 0u);
	t3 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 4u;
	overflow = 0u;
	zero = t3 == 0u;
	negative = t3 >> 7;
	ecx = ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA);
	ControllerItems_y(ControllerItemsDisabled_VA) = eax | (((negative ^ overflow) | zero) == 0u);
	t4 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 8u;
	overflow = 0u;
	zero = t4 == 0u;
	negative = t4 >> 7;
	edx = ControllerItems_right_stick(ControllerItemsDisabled_VA);
	ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) = ecx | (((negative ^ overflow) | zero) == 0u);
	t5 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 0x10u;
	overflow = 0u;
	zero = t5 == 0u;
	negative = t5 >> 7;
	eax = ControllerItems_dpad_left(ControllerItemsDisabled_VA);
	ControllerItems_right_stick(ControllerItemsDisabled_VA) = edx | (((negative ^ overflow) | zero) == 0u);
	t6 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 0x20u;
	overflow = 0u;
	zero = t6 == 0u;
	negative = t6 >> 7;
	ecx = ControllerItems_dpad_up_down(ControllerItemsDisabled_VA);
	ControllerItems_dpad_left(ControllerItemsDisabled_VA) = eax | (((negative ^ overflow) | zero) == 0u);
	t7 = MEM8(DisableControllerItemsAction_items_VA(esi)) & 0x40u;
	overflow = 0u;
	zero = t7 == 0u;
	negative = t7 >> 7;
	edx = ControllerItems_dpad_right(ControllerItemsDisabled_VA);
	ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) = ecx | (((negative ^ overflow) | zero) == 0u);
	t8 = DisableControllerItemsAction_items(esi) & 0x80u;
	overflow = 0u;
	zero = t8 == 0u;
	negative = t8 >> 31;
	eax = ControllerItems_triggers(ControllerItemsDisabled_VA);
	ControllerItems_dpad_right(ControllerItemsDisabled_VA) = edx | (((negative ^ overflow) | zero) == 0u);
	t9 = DisableControllerItemsAction_items(esi) & 0x100u;
	overflow = 0u;
	zero = t9 == 0u;
	negative = t9 >> 31;
	ecx = ControllerItems_a(ControllerItemsDisabled_VA);
	ControllerItems_triggers(ControllerItemsDisabled_VA) = eax | (((negative ^ overflow) | zero) == 0u);
	t10 = DisableControllerItemsAction_items(esi) & 0x200u;
	overflow = 0u;
	zero = t10 == 0u;
	negative = t10 >> 31;
	edx = ControllerItems_left_x(ControllerItemsDisabled_VA);
	ControllerItems_a(ControllerItemsDisabled_VA) = ecx | (((negative ^ overflow) | zero) == 0u);
	t11 = DisableControllerItemsAction_items(esi) & 0x400u;
	overflow = 0u;
	zero = t11 == 0u;
	negative = t11 >> 31;
	eax = ControllerItems_left_y(ControllerItemsDisabled_VA);
	ControllerItems_left_x(ControllerItemsDisabled_VA) = edx | (((negative ^ overflow) | zero) == 0u);
	t12 = DisableControllerItemsAction_items(esi) & 0x800u;
	overflow = 0u;
	zero = t12 == 0u;
	negative = t12 >> 31;
	ControllerItems_left_y(ControllerItemsDisabled_VA) = eax | (((negative ^ overflow) | zero) == 0u);
	Action_done(esi) = 1u;
}

/* The DisableControllerItemsAction type's state machine: how its objects answer each message in each
   state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t DisableControllerItemsAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, disable_controller_items_action = 0, disable_controller_items_action_2 = 0, disable_controller_items_action_3 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
		if (id == 0x2328u)
		{
			disable_controller_items_action_3 = object;
			ControllerItemsDisableFromMask(disable_controller_items_action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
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
	eax = 1u;
	return eax;
}

/* Registers the DisableControllerItemsAction type (Action 35), named "Disable Controller Items": fills
   its GameObjectType and stores it in its family. */
void DisableControllerItemsAction_Register(uint32_t family)
{
	GameObjectType_size(DisableControllerItemsActionType_VA) = 0x54u;
	GameObjectType_startup(DisableControllerItemsActionType_VA) = 0x59010u;
	GameObjectType_shutdown(DisableControllerItemsActionType_VA) = 0x59010u;
	GameObjectType_state_machine(DisableControllerItemsActionType_VA) = 0xDEB80u;
	GameObjectType_load(DisableControllerItemsActionType_VA) = 0xE0E80u;
	GameObjectType_collect(DisableControllerItemsActionType_VA) = 0x39C00u;
	GameObjectType_version(DisableControllerItemsActionType_VA) = 1u;
	GameObjectType_flags(DisableControllerItemsActionType_VA) = 0u;
	GameObjectFamily_types(family)[35] = DisableControllerItemsActionType_VA;
}

/* From RumbleAction_StateMachine, enables vibration via vcPadSetVibrationEnabled when VibrationOn is set
   and applies the motor strengths at esi+0x54/0x58 through vcPadRumbleStart, looping over all four
   motors when esi+0x5C is -1. */
void RumbleActionApplyVibration(uint32_t action)
{
	uint32_t edi = 0, effect = 0, effect_2 = 0, enabled = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad = 0, port = 0, strength = 0;

	if (Action_done(action) != 0u)
		return;
	if (RumbleAction_enable(action) == 0u)
	{
		enabled = 0u;
		vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint32_t)VibrationOn == 0u)
		return;
	enabled = 1u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	effect = RumbleAction_effect(action);
	if (effect == 0u)
		return;
	pad = RumbleAction_pad(action);
	if (pad != 0xFFFFFFFFu)
	{
		strength = RumbleAction_strength(action);
		effect_2 = effect;
		port = pad;
		vcPadRumbleStart(port, effect_2, strength, &ignored, &ignored_2);
		return;
	}
	edi = 0u;
	do
	{
		strength = RumbleAction_strength(action);
		effect_2 = RumbleAction_effect(action);
		port = edi;
		vcPadRumbleStart(port, effect_2, strength, &ignored, &ignored_2);
		edi++;
	} while ((int32_t)edi < 4);
}

/* Formats the rumble motor values at eax+0x54/0x58/0x5C into the buffer ecx with crt_sprintf, or copies
   the default description string from 0x1A5EA0 when eax+0x50 is zero. */
uint32_t RumbleActionFormatDescription(uint32_t action, uint32_t text)
{
	uint32_t buffer = 0, eax = 0, effect = 0, format = 0, pad = 0, pad_2 = 0, strength = 0;

	if (RumbleAction_enable(action) != 0u)
	{
		strength = RumbleAction_strength(action);
		pad = RumbleAction_pad(action);
		pad_2 = pad;
		effect = RumbleAction_effect(action);
		format = RumbleActionDescriptionFormat_VA;
		buffer = text;
		g_edx = pad;
		eax = x86_call(crt_sprintf, 0x000DED68u, 5, buffer, format, effect, pad_2, strength);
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
	uint32_t action = 0, eax = 0, game_object_entry = 0, game_object_message = 0, id = 0, rumble_action = 0, rumble_action_2 = 0, text = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			rumble_action_2 = object;
			RumbleActionApplyVibration(rumble_action_2);
			eax = 1u;
			return eax;
		}
		if (id == 0x232Au)
		{
			action = object;
			text = data;
			RumbleActionFormatDescription(action, text);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	rumble_action = object;
	MEM32(Action_name_VA(rumble_action)) = MEM32(RumbleActionNameText_VA);
	MEM32(Action_name_VA(rumble_action) + 0x4u) = MEM32(RumbleActionNameText_VA + 0x4u);
	RumbleAction_effect(rumble_action) = 0;
	RumbleAction_strength(rumble_action) = 0;
	RumbleAction_enable(rumble_action) = 1u;
	RumbleAction_pad(rumble_action) = 0;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Reads an object of the RumbleAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t RumbleAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, edi = 0, esi = 0, family_version_2 = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	family_version_2 = family_version;
	file_2 = file;
	load_file = file_2;
	eax = AIEnabledAction_Load(family_version_2, load_file, type);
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
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DEE8Du, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x58u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DEE97u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DEEA1u, 2, file, to);
	ignored_2 = g_edx;
	eax = edi;
	return eax;
}

/* Registers the RumbleAction type (Action 34), named "Rumble!": fills its GameObjectType and stores it
   in its family. */
void RumbleAction_Register(uint32_t family)
{
	GameObjectType_size(RumbleActionType_VA) = 0x60u;
	GameObjectType_startup(RumbleActionType_VA) = 0x59010u;
	GameObjectType_shutdown(RumbleActionType_VA) = 0x59010u;
	GameObjectType_state_machine(RumbleActionType_VA) = 0xDED70u;
	GameObjectType_load(RumbleActionType_VA) = 0xDEE40u;
	GameObjectType_collect(RumbleActionType_VA) = 0x39C00u;
	GameObjectType_version(RumbleActionType_VA) = 1u;
	GameObjectType_flags(RumbleActionType_VA) = 0u;
	GameObjectFamily_types(family)[34] = RumbleActionType_VA;
}

/* Resolves the player GameObject through Players and GameObjectFromHandle, reads its transform with
   vcSceneObjectGetTransform, offsets it by the action's esi+0x50/0x54/0x58/0x5Cu values, transforms the
   point with MatrixSetHeadingPitch/SceneObjectSetTransform and writes the resulting position and
   orientation into the object. */
void MovePlayerActionMovePlayerToTarget(uint32_t edi)
{
	bool L_0DEF79 = false, L_0DEF84 = false;
	uint32_t eax = 0, ebx = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node_handle = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, position = 0, rotation = 0, target = 0;

	ebx = 0u;
	g_esp = g_esp - 0x30u;
	if (Action_done(edi) != 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	player_handle = Players(0);
	if (Action_second_target(edi) == player_handle)
	{
		edx = GameObjectLastHandle;
		if (player_handle != edx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
			player_handle = Players(0);
			edx = GameObjectLastHandle;
			esi = GameObjectLastObject;
		}
		else
		{
			esi = GameObjectLastObject;
			player = esi;
		}
		L_0DEF84 = Player_entity_handle(player) == edx;
		if (!L_0DEF84)
		{
			if (player_handle != edx)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
			}
			else
				player = esi;
			eax = Player_entity_handle(player);
			L_0DEF79 = true;
		}
	}
	if (!L_0DEF84)
	{
		if (!L_0DEF79)
			target = Action_target(edi);
	}
	if (L_0DEF84 || L_0DEF79 || (target & 0x3F800u) == 0x800u)
	{
		if (!L_0DEF84)
		{
			if (!L_0DEF79)
			{
				node_handle = target;
				PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
				if ((eax & 0x7C0000u) != 0x80000u)
				{
					Action_done(edi) = 1u;
					g_esp = g_esp + 0x30u;
					return;
				}
			}
			if (L_0DEF79 || eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
		}
		if (esi != ebx)
		{
			position = g_esp;
			rotation = g_esp + 0xCu;
			handle = MEM32(esi + 0x194u);
			x86_call(vcSceneObjectGetTransform_entry, 0x000DEFA2u, 3, handle, rotation, position);
			ignored_3 = g_eax;
			ignored = g_ecx;
			eax = MovePlayerAction_point_BITS(edi)[0];
			edx = MovePlayerAction_point_BITS(edi)[2];
			MEM32(g_esp + 4u) = MovePlayerAction_point_BITS(edi)[1];
			MEM32(g_esp) = eax;
			MEM32(g_esp + 8u) = edx;
			pitch = ebx;
			heading = MovePlayerAction_heading_BITS(edi);
			out = g_esp + 0xCu;
			MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) + FLOAT_AT(g_esp + 4u));
			MatrixSetHeadingPitch(out, heading, pitch, &ignored_3, &ignored);
			position = g_esp;
			matrix = g_esp + 0xCu;
			handle = MEM32(esi + 0x194u);
			SceneObjectSetTransform(handle, matrix, position);
			MEM32(esi + 8u) = MEM32(g_esp);
			MEM32(esi + 0xCu) = MEM32(g_esp + 4u);
			MEM32(esi + 0x10u) = MEM32(g_esp + 8u);
			MEM32(esi + 0x30u) = MEM32(g_esp + 0xCu);
			MEM32(esi + 0x34u) = MEM32(g_esp + 0x10u);
			MEM32(esi + 0x38u) = MEM32(g_esp + 0x14u);
			MEM32(esi + 0x3Cu) = MEM32(g_esp + 0x18u);
			MEM32(esi + 0x40u) = MEM32(g_esp + 0x1Cu);
			MEM32(esi + 0x44u) = MEM32(g_esp + 0x20u);
			MEM32(esi + 0x48u) = MEM32(g_esp + 0x24u);
			MEM32(esi + 0x4Cu) = MEM32(g_esp + 0x28u);
			MEM32(esi + 0x50u) = MEM32(g_esp + 0x2Cu);
			MEM32(esi + 0x20u) = ebx;
			MEM32(esi + 0x2Cu) = ebx;
			MEM32(esi + 0x24u) = ebx;
			MEM32(esi + 0x28u) = ebx;
			MEM32(esi + 0x14u) = ebx;
			MEM32(esi + 0x18u) = ebx;
			MEM32(esi + 0x1Cu) = ebx;
		}
	}
	Action_done(edi) = 1u;
	g_esp = g_esp + 0x30u;
}

/* The MovePlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MovePlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, move_player_action = 0, move_player_action_2 = 0, move_player_action_3 = 0, node = 0;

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
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2328u)
		{
			move_player_action_3 = object;
			MovePlayerActionMovePlayerToTarget(move_player_action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	move_player_action = object;
	move_player_action_2 = move_player_action;
	MEM32(Action_name_VA(move_player_action_2)) = MEM32(MovePlayerActionNameText_VA);
	MEM32(Action_name_VA(move_player_action_2) + 0x4u) = MEM32(MovePlayerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(move_player_action_2) + 0x8u) = MEM32(MovePlayerActionNameText_VA + 0x8u);
	Action_target(move_player_action) = 0u;
	Action_second_target(move_player_action) = 0u;
	Action_done(move_player_action) = 0u;
	MovePlayerAction_point_BITS(move_player_action)[0] = 0u;
	MovePlayerAction_point_BITS(move_player_action)[1] = 0u;
	MovePlayerAction_point_BITS(move_player_action)[2] = 0u;
	MovePlayerAction_heading_BITS(move_player_action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Reads an object of the MovePlayerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t MovePlayerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, edi = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	file_2 = file;
	version_2 = version;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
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
	count = 3u;
	buffer = esi + 0x50u;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	if ((int32_t)version_2 > 1)
	{
		to = esi + 0x5Cu;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000DF1F3u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = edi;
	return eax;
}

/* Registers the MovePlayerAction type (Action 32), named "Move Player": fills its GameObjectType and
   stores it in its family. */
void MovePlayerAction_Register(uint32_t family)
{
	GameObjectType_size(MovePlayerActionType_VA) = 0x60u;
	GameObjectType_startup(MovePlayerActionType_VA) = 0x59010u;
	GameObjectType_shutdown(MovePlayerActionType_VA) = 0x59010u;
	GameObjectType_state_machine(MovePlayerActionType_VA) = 0xDF0B0u;
	GameObjectType_load(MovePlayerActionType_VA) = 0xDF190u;
	GameObjectType_collect(MovePlayerActionType_VA) = 0x39C00u;
	GameObjectType_version(MovePlayerActionType_VA) = 2u;
	GameObjectType_flags(MovePlayerActionType_VA) = 0u;
	GameObjectFamily_types(family)[32] = MovePlayerActionType_VA;
}

/* Calls ActionClear, copies the constants at 0x1A5EC0 into the action state, zeroes esi+0x4C/0x50 and
   sets the target at entry+0x18 to -1. */
void SetHealthActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0, set_health_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	set_health_action = action;
	MEM32(Action_name_VA(set_health_action)) = MEM32(SetHealthActionNameText_VA);
	MEM32(Action_name_VA(set_health_action) + 0x4u) = MEM32(SetHealthActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(set_health_action) + 0x8u) = MEM16(SetHealthActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(set_health_action) + 0xAu) = MEM8(SetHealthActionNameText_VA + 0xAu);
	Action_second_target(action) = 0u;
	SetHealthAction_hit_points_BITS(action) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Resolves the target object from the action's handle at +0x4C (dispatching on the handle's type bits
   18-22: type 5 writes +0x34, type 6 writes +0x48, types 1/2 write +0x174, and a 0x2C0000/0x7800 packed
   reference walks 100 entries of NodeGetOwnPart's result writing +0x174) and stores the action's value
   at +0x50 into it, then sets the done flag at +0x40. */
void SetHealthAction_Apply(uint32_t ebx)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, second_target = 0, target = 0;
	uint32_t t1 = 0;

	if (Action_done(ebx) != 0u)
		return;
	second_target = Action_second_target(ebx);
	eax = ((int32_t)second_target >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 1u)
		{
			if (eax == 5u)
			{
				if (second_target != GameObjectLastHandle)
				{
					handle = second_target;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					MEM32(eax + 0x34u) = SetHealthAction_hit_points_BITS(ebx);
					Action_done(ebx) = 1u;
					return;
				}
				MEM32(GameObjectLastObject + 0x34u) = SetHealthAction_hit_points_BITS(ebx);
				Action_done(ebx) = 1u;
				return;
			}
			target = Action_target(ebx);
			if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			{
				if (eax != 6u)
				{
					Action_done(ebx) = 1u;
					return;
				}
				if (second_target == GameObjectLastHandle)
				{
					MEM32(GameObjectLastObject + 0x48u) = SetHealthAction_hit_points_BITS(ebx);
					Action_done(ebx) = 1u;
					return;
				}
				handle = second_target;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				MEM32(eax + 0x48u) = SetHealthAction_hit_points_BITS(ebx);
				Action_done(ebx) = 1u;
				return;
			}
			node_handle = target;
			eax = NodeGetOwnPart(node_handle);
			esi = eax + 0x18u;
			edi = 0x64u;
			do
			{
				if (MEM32(esi + 0x194u) != 0u)
				{
					eax = MEM32(esi);
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					}
					else
						eax = GameObjectLastObject;
					if (eax != 0u)
						MEM32(eax + 0x174u) = SetHealthAction_hit_points_BITS(ebx);
				}
				esi += 4u;
				t1 = edi;
				edi = t1 - 1u;
			} while (t1 != 1u);
			Action_done(ebx) = 1u;
			return;
		}
		if (second_target != GameObjectLastHandle)
		{
			handle = second_target;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		eax = MEM32(eax + 0x44u);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
		{
			MEM32(eax + 0x174u) = SetHealthAction_hit_points_BITS(ebx);
			Action_done(ebx) = 1u;
			return;
		}
		Action_done(ebx) = 1u;
		return;
	}
	if (second_target != GameObjectLastHandle)
	{
		handle = second_target;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		MEM32(eax + 0x174u) = SetHealthAction_hit_points_BITS(ebx);
		Action_done(ebx) = 1u;
		return;
	}
	Action_done(ebx) = 1u;
}

/* The SetHealthAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetHealthAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0, set_health_action = 0, set_health_action_2 = 0;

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
	if (id == 0xFFF9u)
	{
		set_health_action = object;
		game_object_entry_2 = game_object_entry;
		SetHealthActionInit(handle, set_health_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		set_health_action_2 = object;
		SetHealthAction_Apply(set_health_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Loads an AI enabled action with AIEnabledAction_Load and, when the count it gives is at least 1, reads
   one more u32 from the file into the object's +0x50; the Load of NodeStateAction and SetHealthAction
   (AIEnabledActionLoadValueAlways reads it always). */
uint32_t AIEnabledActionLoadOptionalValue(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if ((int32_t)version_2 >= 1)
	{
		to = eax + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000DF550u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi;
	return eax;
}

/* Registers the SetHealthAction type (Action 31), named "Set Health": fills its GameObjectType and
   stores it in its family. */
void SetHealthAction_Register(uint32_t family)
{
	GameObjectType_size(SetHealthActionType_VA) = 0x54u;
	GameObjectType_startup(SetHealthActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetHealthActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetHealthActionType_VA) = 0xDF440u;
	GameObjectType_load(SetHealthActionType_VA) = 0xDF500u;
	GameObjectType_collect(SetHealthActionType_VA) = 0x39C00u;
	GameObjectType_version(SetHealthActionType_VA) = 1u;
	GameObjectType_flags(SetHealthActionType_VA) = 0u;
	GameObjectFamily_types(family)[31] = SetHealthActionType_VA;
}

/* Reads the action's packed reference at +0x48 and, for the 0x2C0000/0x7800 form or the 0x800 form
   (resolving the object via PlayerStandInEntityNodeGetObject and GameObjectFromHandle, clearing bit 0x20
   of its +4 flags), sends message 0x3F1 with the action's +0x50 value, then sets the done flag at +0x40. */
void AIActivateWeaponSetAction_Apply(uint32_t ecx, uint32_t esi, uint32_t action)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, receiver = 0, sender = 0, target = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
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
			node_handle_3 = target;
			PlayerStandInEntityNodeGetObject(node_handle_3, &eax, &ignored_2);
			esi_2 = eax;
			if ((esi_2 & 0x7C0000u) != 0x80000u || AIActivateWeaponSetAction_weapon_set(action) < 0)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				handle = esi_2;
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 4u) = MEM32(eax + 4u) & ~0x20u;
				data_size = 4u;
				data = g_esp;
				receiver = esi_2;
				sender = esi_2;
				message_id = 0x3F1u;
				MEM32(g_esp) = AIActivateWeaponSetAction_weapon_set(action);
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
			}
			Action_done(action) = 1u;
		}
		g_esp = g_esp + 4u;
		return;
	}
	data_size = 4u;
	data = g_esp;
	node_handle = target;
	node_handle_2 = target;
	message_id = 0x3F1u;
	MEM32(g_esp) = AIActivateWeaponSetAction_weapon_set(action);
	arg5 = 0u;
	GameObjectSendMessage(message_id, node_handle_2, node_handle, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	Action_done(action) = 1u;
	g_esp = g_esp + 4u;
}

/* The AIActivateWeaponSetAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIActivateWeaponSetAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_activate_weapon_set_action = 0, ai_activate_weapon_set_action_2 = 0, eax = 0, edi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0, sender = 0;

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
		if (id == 0x2328u)
		{
			ai_activate_weapon_set_action_2 = object;
			AIActivateWeaponSetAction_Apply(handle, sender, ai_activate_weapon_set_action_2);
			eax = 1u;
			return eax;
		}
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	ai_activate_weapon_set_action = object;
	edi = ai_activate_weapon_set_action;
	x86_rep_movs32(edi, AIActivateWeaponSetText_VA, 5u);
	edi += 0x14u;
	MEM16(edi) = MEM16(AIActivateWeaponSetText_VA + 0x14u);
	MEM8(edi + 2u) = MEM8(AIActivateWeaponSetText_VA + 0x16u);
	Action_target(ai_activate_weapon_set_action) = 0u;
	Action_second_target(ai_activate_weapon_set_action) = 0u;
	Action_done(ai_activate_weapon_set_action) = 0u;
	AIActivateWeaponSetAction_weapon_set(ai_activate_weapon_set_action) = 0;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Registers the AIActivateWeaponSetAction type (Action 30), named "AI Activate Weapon Set": fills its
   GameObjectType and stores it in its family. */
void AIActivateWeaponSetAction_Register(uint32_t family)
{
	GameObjectType_size(AIActivateWeaponSetActionType_VA) = 0x54u;
	GameObjectType_startup(AIActivateWeaponSetActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AIActivateWeaponSetActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AIActivateWeaponSetActionType_VA) = 0xDF690u;
	GameObjectType_load(AIActivateWeaponSetActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AIActivateWeaponSetActionType_VA) = 0x39C00u;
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
	uint32_t ai_set_hud_visible_action = 0, eax = 0, id = 0;

	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		ai_set_hud_visible_action = object;
		AISetHUDVisibleAction_Init(ai_set_hud_visible_action, entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_set_hud_visible_action = object;
		if (Action_done(ai_set_hud_visible_action) != 0u)
		{
			eax = 1u;
			return eax;
		}
		HUDVisible = AISetHUDVisibleAction_visible(ai_set_hud_visible_action);
		eax = 1u;
		return eax;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		HUDVisible = 1u;
		eax = 1u;
		return eax;
	}
	ai_set_hud_visible_action = object;
	if (Action_done(ai_set_hud_visible_action) == 0u)
	{
		eax = 1u;
		return eax;
	}
	zero = AISetHUDVisibleAction_visible(ai_set_hud_visible_action) == 0u;
	eax = 1u;
	HUDVisible = zero;
	return eax;
}

/* Registers the AISetHUDVisibleAction type (Action 29), named "AI Set HUDVisible": fills its
   GameObjectType and stores it in its family. */
void AISetHUDVisibleAction_Register(uint32_t family)
{
	GameObjectType_size(AISetHUDVisibleActionType_VA) = 0x54u;
	GameObjectType_startup(AISetHUDVisibleActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AISetHUDVisibleActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AISetHUDVisibleActionType_VA) = 0xDF810u;
	GameObjectType_load(AISetHUDVisibleActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AISetHUDVisibleActionType_VA) = 0x39C00u;
	GameObjectType_version(AISetHUDVisibleActionType_VA) = 1u;
	GameObjectType_flags(AISetHUDVisibleActionType_VA) = 0u;
	GameObjectFamily_types(family)[29] = AISetHUDVisibleActionType_VA;
}

/* The QueueIMusicAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t QueueIMusicAction_StateMachine(uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t eax = 0, ecx = 0, edx = 0, id = 0, ignored = 0, level_handle = 0, music = 0, queue_i_music_action = 0, queue_i_music_action_2 = 0, queue_i_music_action_3 = 0;

	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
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
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
			{
				eax = 1u;
				return eax;
			}
			eax = 0u;
			return eax;
		}
		queue_i_music_action_3 = object;
		ecx = 0u;
		if (Action_done(queue_i_music_action_3) != 0u || (uint32_t)LevelUsesAltMusic != ecx)
		{
			eax = 1u;
			return eax;
		}
		edx = LevelInPlay;
		music = QueueIMusicAction_music(queue_i_music_action_3);
		level_handle = edx;
		LevelMusicPlayAction(level_handle, music, &ignored, &edx, &edi);
		Action_done(queue_i_music_action_3) = 1u;
		eax = 1u;
		return eax;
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
	eax = 1u;
	return eax;
}

/* Reads an object of the QueueIMusicAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t QueueIMusicAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if ((int32_t)version_2 > 1)
	{
		to = eax + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000DFA50u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi;
	return eax;
}

/* Registers the QueueIMusicAction type (Action 28), named "Queue I-Music": fills its GameObjectType and
   stores it in its family. */
void QueueIMusicAction_Register(uint32_t family)
{
	GameObjectType_size(QueueIMusicActionType_VA) = 0x54u;
	GameObjectType_startup(QueueIMusicActionType_VA) = 0x59010u;
	GameObjectType_shutdown(QueueIMusicActionType_VA) = 0x59010u;
	GameObjectType_state_machine(QueueIMusicActionType_VA) = 0xDF930u;
	GameObjectType_load(QueueIMusicActionType_VA) = 0xDFA00u;
	GameObjectType_collect(QueueIMusicActionType_VA) = 0x39C00u;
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
	SetKeyValAction_value_float_BITS(action) = 0u;
	SetKeyValAction_add_int(action) = 0;
	SetKeyValAction_add_float_BITS(action) = 0u;
	SetKeyValAction_set(action) = 0u;
	SetKeyValAction_use_handle(action) = 1u;
	SetKeyValAction_random(action) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the action's target from +0x50 (through StatsIndexFromHandle when +0x6C is set) and applies a
   value with StatsSetValue: the StatsGetSlot result's +4 float plus +0x60 and +8 plus +0x5C when +0x64
   is clear, the +0x58/+0x54 pair when +0x68 is clear, otherwise a vcRandom value in 1..+0x54, then sets
   the done flag at +0x40. */
void SetKeyValAction_Apply(uint32_t esi)
{
	uint32_t count = 0, counter = 0, eax = 0, edi = 0, edx = 0, ignored = 0, stat_entry = 0, stat_index = 0, sum = 0, value_float = 0, value_int = 0;
	uint32_t stack = 0, stack_C = 0;
	double f0 = 0;

	if (Action_done(esi) != 0u)
		return;
	if (SetKeyValAction_use_handle(esi) == 0u)
		edi = SetKeyValAction_counter(esi);
	else
	{
		counter = SetKeyValAction_counter(esi);
		eax = StatsIndexFromHandle(counter);
		edi = eax;
	}
	stat_index = edi;
	stat_entry = StatsGetSlot(stat_index);
	if (SetKeyValAction_set(esi) == 0u)
	{
		if (stat_entry != 0u)
		{
			f0 = x87_round((double)StatEntry_sum(stat_entry) + (double)SetKeyValAction_add_float(esi));
			stack_C = (uint32_t)StatEntry_count(stat_entry) + SetKeyValAction_add_int(esi);
			sum = float_to_bits((float)f0);
			stat_index = edi;
			count = stack_C;
			StatsSetValue(stat_index, sum, count);
		}
		Action_done(esi) = 1u;
		return;
	}
	if (SetKeyValAction_random(esi) == 0u)
	{
		value_int = SetKeyValAction_value_int(esi);
		value_float = SetKeyValAction_value_float_BITS(esi);
		stat_index = edi;
		StatsSetValue(stat_index, value_float, value_int);
		Action_done(esi) = 1u;
		return;
	}
	edx = 0u;
	stack = 0u;
	if (SetKeyValAction_value_int(esi) > 0)
	{
		x86_call(vcRandom_entry, 0x000DFB70u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, (uint32_t)SetKeyValAction_value_int(esi)) + 1u;
		stack = edx;
	}
	f0 = (double)(int32_t)stack;
	stack_C = edx;
	sum = float_to_bits((float)f0);
	stat_index = edi;
	count = stack_C;
	StatsSetValue(stat_index, sum, count);
	Action_done(esi) = 1u;
}

/* Formats the action's text with crt_sprintf: format 0x1A5F48 when +0x50 is -1, otherwise format
   0x1A5F14 with +0x50, the UserValText_VA or GlobalValText_VA base chosen by +0x6C, +0x54 and +0x5C. */
void SetKeyValAction_FormatText(uint32_t action, uint32_t edx, uint32_t text)
{
	uint32_t add_int = 0, arg4 = 0, buffer = 0, counter = 0, counter_2 = 0, edx_2 = 0, format = 0, set_key_val_action = 0, value_int = 0;
	uint32_t t1 = 0;

	counter = SetKeyValAction_counter(action);
	if (counter == 0xFFFFFFFFu)
	{
		set_key_val_action = action;
		format = 0x1A5F48u;
		buffer = text;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000DFBE4u, 3, buffer, format, set_key_val_action);
		return;
	}
	t1 = SetKeyValAction_use_handle(action);
	edx_2 = UserValText_VA;
	if (t1 == 0u)
		edx_2 = GlobalValText_VA;
	add_int = SetKeyValAction_add_int(action);
	value_int = SetKeyValAction_value_int(action);
	arg4 = edx_2;
	counter_2 = counter;
	set_key_val_action = action;
	format = SetKeyValActionFormat_VA;
	buffer = text;
	g_edx = edx_2;
	x86_call(crt_sprintf, 0x000DFC10u, 7, buffer, format, set_key_val_action, counter_2, arg4, value_int, add_int);
}

/* The SetKeyValAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetKeyValAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, set_key_val_action = 0, set_key_val_action_2 = 0, text = 0;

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
	if (id == 0xFFF9u)
	{
		set_key_val_action = object;
		game_object_entry_2 = game_object_entry;
		SetKeyValAction_Init(set_key_val_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		set_key_val_action_2 = object;
		SetKeyValAction_Apply(set_key_val_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x232Au)
	{
		text = data;
		set_key_val_action = object;
		SetKeyValAction_FormatText(set_key_val_action, handle, text);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Reads an object of the SetKeyValAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetKeyValAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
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
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD2Fu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD39u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x58u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD43u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x5Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD4Du, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x60u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD57u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x64u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD61u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x6Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD6Bu, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 < 2)
	{
		MEM32(esi + 0x68u) = 0u;
		eax = ebx;
		return eax;
	}
	to = esi + 0x68u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000DFD7Du, 2, file, to);
	ignored_2 = g_edx;
	eax = ebx;
	return eax;
}

/* Registers the SetKeyValAction type (Action 26), named "Set KeyVal": fills its GameObjectType and
   stores it in its family. */
void SetKeyValAction_Register(uint32_t family)
{
	GameObjectType_size(SetKeyValActionType_VA) = 0x70u;
	GameObjectType_startup(SetKeyValActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetKeyValActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetKeyValActionType_VA) = 0xDFC20u;
	GameObjectType_load(SetKeyValActionType_VA) = 0xDFCE0u;
	GameObjectType_collect(SetKeyValActionType_VA) = 0x39C00u;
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
void AITakeOffAction_StartTakeOff(uint32_t action, uint32_t ebp)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, owner_entity = 0, place = 0, point = 0;

	if (Action_done(action) != 0u)
		return;
	esi = Action_target(action);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		esi = eax;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
		return;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
		Action_done(action) = 1u;
	else
	{
		entity = edi;
		entity_ai_3 = EntityGetAI(entity);
		entity_ai = entity_ai_3;
		if (entity_ai != 0u)
		{
			place = AITakeOffAction_place(action);
			eax = NodeGetOwnPart(place);
			point = eax;
			owner_entity = edi;
			entity_ai_2 = entity_ai;
			AIStartTakeOff(ebp, entity_ai_2, owner_entity, point);
			Action_done(action) = 1u;
			return;
		}
	}
}

/* The AITakeOffAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AITakeOffAction_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_take_off_action = 0, ai_take_off_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
	if (id == 0xFFF9u)
	{
		ai_take_off_action = object;
		game_object_entry_2 = game_object_entry;
		AITakeOffAction_Init(ai_take_off_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_take_off_action_2 = object;
		AITakeOffAction_StartTakeOff(ai_take_off_action_2, ebp);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Calls AIEnabledAction_Load, resolves the resulting handle through GameObjectFromHandle, then loads
   with GameObjectLoad and stores the loaded value into the object's target field at offset 0x50. */
uint32_t AIEnabledAction_LoadTarget(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, edi = 0, esi = 0, family_version_2 = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0;

	family_version_2 = family_version;
	file_2 = file;
	load_file = file_2;
	eax = AIEnabledAction_Load(family_version_2, load_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored);
		file = file_2;
		edi = eax;
		GameObjectLoad(file, &eax, &ignored);
		MEM32(edi + 0x50u) = eax;
		eax = esi;
		return eax;
	}
	edi = GameObjectLastObject;
	file = file_2;
	GameObjectLoad(file, &eax, &ignored);
	MEM32(edi + 0x50u) = eax;
	eax = esi;
	return eax;
}

/* Registers the AITakeOffAction type (Action 25), named "AI TakeOff": fills its GameObjectType and
   stores it in its family. */
void AITakeOffAction_Register(uint32_t family)
{
	GameObjectType_size(AITakeOffActionType_VA) = 0x54u;
	GameObjectType_startup(AITakeOffActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AITakeOffActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AITakeOffActionType_VA) = 0xDFEE0u;
	GameObjectType_load(AITakeOffActionType_VA) = 0xDFFA0u;
	GameObjectType_collect(AITakeOffActionType_VA) = 0x39C00u;
	GameObjectType_version(AITakeOffActionType_VA) = 1u;
	GameObjectType_flags(AITakeOffActionType_VA) = 0u;
	GameObjectFamily_types(family)[25] = AITakeOffActionType_VA;
}

/* If the action is not yet done, resolves the handle at offset 0x48 with NodeGetOwnPart and clears the
   entity's fields, setting offset 0x3C4 to vcGameTime and zeroing 200 dwords across offsets 0x18 and
   0x1AC onward, then sets the action's 0x40 done flag. */
void ResetSpawnAction_ResetEntity(uint32_t action)
{
	uint32_t eax = 0, ecx = 0, esi = 0, node_handle = 0, target = 0;
	uint32_t t1 = 0;

	esi = 0u;
	if (Action_done(action) == 0u)
	{
		target = Action_target(action);
		if (target != esi && (target & 0x3F800u) == 0x7800u)
		{
			node_handle = target;
			eax = NodeGetOwnPart(node_handle);
			if (eax != esi)
			{
				MEM32(eax + 0x3C4u) = vcGameTime;
				MEM32(eax + 0x350u) = esi;
				MEM32(eax + 0x33Cu) = esi;
				ecx = 0x64u;
				eax += 0x1ACu;
				do
				{
					MEM32(eax - 0x194u) = esi;
					MEM32(eax) = esi;
					t1 = ecx;
					ecx = t1 - 1u;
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
	uint32_t action = 0, action_2 = 0, action_3 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, id = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			action_3 = object;
			ResetSpawnAction_ResetEntity(action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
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
	eax = 1u;
	return eax;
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
	GameObjectType_startup(ResetSpawnActionType_VA) = 0x59010u;
	GameObjectType_shutdown(ResetSpawnActionType_VA) = 0x59010u;
	GameObjectType_state_machine(ResetSpawnActionType_VA) = 0xE00E0u;
	GameObjectType_load(ResetSpawnActionType_VA) = 0xE01A0u;
	GameObjectType_collect(ResetSpawnActionType_VA) = 0x39C00u;
	GameObjectType_version(ResetSpawnActionType_VA) = 1u;
	GameObjectType_flags(ResetSpawnActionType_VA) = 0u;
	GameObjectFamily_types(family)[24] = ResetSpawnActionType_VA;
}

/* Resolves the action's target handle at offset 0x48 to a game object (via
   PlayerStandInEntityNodeGetObject and GameObjectFromHandle), and if the target and its EntityGetAI
   result exist, calls AIStartLanding with the object, the NodeGetOwnPart of the action's 0x50 field, and
   marks the action's 0x40 done flag. */
void AILandAction_StartLand(uint32_t action, uint32_t ebp)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, owner_entity = 0, place = 0, point = 0;

	if (Action_done(action) != 0u)
		return;
	esi = Action_target(action);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		esi = eax;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
		return;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
		Action_done(action) = 1u;
	else
	{
		entity = edi;
		entity_ai_3 = EntityGetAI(entity);
		entity_ai = entity_ai_3;
		if (entity_ai != 0u)
		{
			place = AILandAction_place(action);
			eax = NodeGetOwnPart(place);
			point = eax;
			owner_entity = edi;
			entity_ai_2 = entity_ai;
			AIStartLanding(ebp, entity_ai_2, owner_entity, point);
			Action_done(action) = 1u;
			return;
		}
	}
}

/* The AILandAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AILandAction_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_land_action = 0, ai_land_action_2 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2328u)
		{
			ai_land_action_2 = object;
			AILandAction_StartLand(ai_land_action_2, ebp);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	ai_land_action = object;
	MEM32(Action_name_VA(ai_land_action)) = MEM32(AILandActionNameText_VA);
	MEM32(Action_name_VA(ai_land_action) + 0x4u) = MEM32(AILandActionNameText_VA + 0x4u);
	Action_target(ai_land_action) = 0u;
	Action_second_target(ai_land_action) = 0u;
	Action_done(ai_land_action) = 0u;
	AILandAction_place(ai_land_action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Registers the AILandAction type (Action 22), named "AI Land": fills its GameObjectType and stores it
   in its family. */
void AILandAction_Register(uint32_t family)
{
	GameObjectType_size(AILandActionType_VA) = 0x54u;
	GameObjectType_startup(AILandActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AILandActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AILandActionType_VA) = 0xE02A0u;
	GameObjectType_load(AILandActionType_VA) = 0xDFFA0u;
	GameObjectType_collect(AILandActionType_VA) = 0x39C00u;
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

/* If the action is not done, resolves the handle at offset 0x48 to a game object (and its parent at
   0x44) and calls GameObjectSendMessage with message 0x3ED and the action's transform and 0x50 value,
   then sets the action's 0x40 done flag. */
void AISetTransformAction_SendTransform(uint32_t ecx, uint32_t esi, uint32_t action)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, receiver = 0, sender = 0, target = 0;
	uint32_t stack_C = 0, stack = 0, stack_14 = 0, stack_18 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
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
		node_handle_3 = target;
		PlayerStandInEntityNodeGetObject(node_handle_3, &eax, &ignored_2);
		esi_2 = eax;
		eax = ((int32_t)eax >> 18) & 0x1Fu;
		if (eax != 2u)
		{
			if (eax != 1u)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				handle = esi_2;
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
				esi_2 = eax;
			}
			else
				esi_2 = GameObjectLastObject;
			if (esi_2 == 0u || AISetTransformAction_mode(action) < 0)
			{
				g_esp = g_esp + 4u;
				return;
			}
			eax = MEM32(esi_2 + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
			{
				Action_done(action) = 1u;
				g_esp = g_esp + 4u;
				return;
			}
			if (MEM32(esi_2 + 0x48u) == 5u && (uint32_t)AISetTransformAction_mode(action) == 0u)
			{
				MEM32(eax + 4u) = MEM32(eax + 4u) | 0x20u;
				Action_done(action) = 1u;
				g_esp = g_esp + 4u;
				return;
			}
			MEM32(eax + 4u) = MEM32(eax + 4u) & ~0x20u;
			stack_C = 4u;
			MEM32(g_esp) = AISetTransformAction_mode(action);
			eax = MEM32(esi_2 + 0x44u);
			stack = g_esp;
			stack_14 = eax;
			stack_18 = eax;
			message_id = 0x3EDu;
			sender = stack_18;
			receiver = stack_14;
			data = stack;
			data_size = stack_C;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
			Action_done(action) = 1u;
			g_esp = g_esp + 4u;
			return;
		}
		if (AISetTransformAction_mode(action) < 0)
		{
			g_esp = g_esp + 4u;
			return;
		}
		if (esi_2 != GameObjectLastHandle)
		{
			handle = esi_2;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			Action_done(action) = 1u;
			g_esp = g_esp + 4u;
			return;
		}
		MEM32(eax + 4u) = MEM32(eax + 4u) & ~0x20u;
		stack_C = 4u;
		stack = g_esp;
		stack_14 = esi_2;
		MEM32(g_esp) = AISetTransformAction_mode(action);
		stack_18 = esi_2;
		message_id = 0x3EDu;
		sender = stack_18;
		receiver = stack_14;
		data = stack;
		data_size = stack_C;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
		Action_done(action) = 1u;
		g_esp = g_esp + 4u;
		return;
	}
	data_size = 4u;
	data = g_esp;
	node_handle = target;
	node_handle_2 = target;
	message_id = 0x3EDu;
	MEM32(g_esp) = AISetTransformAction_mode(action);
	arg5 = 0u;
	GameObjectSendMessage(message_id, node_handle_2, node_handle, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	Action_done(action) = 1u;
	g_esp = g_esp + 4u;
}

/* The AISetTransformAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetTransformAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_set_transform_action = 0, ai_set_transform_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0, sender = 0;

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
	if (id == 0xFFF9u)
	{
		ai_set_transform_action = object;
		game_object_entry_2 = game_object_entry;
		AISetTransformAction_Init(ai_set_transform_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_set_transform_action_2 = object;
		AISetTransformAction_SendTransform(handle, sender, ai_set_transform_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Registers the AISetTransformAction type (Action 23), named "AI Set Transform": fills its
   GameObjectType and stores it in its family. */
void AISetTransformAction_Register(uint32_t family)
{
	GameObjectType_size(AISetTransformActionType_VA) = 0x54u;
	GameObjectType_startup(AISetTransformActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AISetTransformActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AISetTransformActionType_VA) = 0xE0580u;
	GameObjectType_load(AISetTransformActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AISetTransformActionType_VA) = 0x39C00u;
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
	uint32_t action_handle = 0, collidable = 0, collides = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, set_collision_action = 0, set_collision_action_2 = 0, target = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		set_collision_action_2 = object;
		game_object_entry_2 = game_object_entry;
		SetCollisionAction_Init(set_collision_action_2, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		set_collision_action = object;
		if (Action_done(set_collision_action) == 0u)
		{
			target = Action_target(set_collision_action);
			if (target == 0u)
			{
				eax = 1u;
				return eax;
			}
			collides = SetCollisionAction_collides(set_collision_action);
			node_handle = target;
			NodeSetCollidable(node_handle, collides, &ignored, &ignored_2);
			Action_done(set_collision_action) = 1u;
			eax = 1u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	set_collision_action = object;
	if (Action_done(set_collision_action) == 0u)
	{
		eax = 1u;
		return eax;
	}
	target = Action_target(set_collision_action);
	if (target == 0u)
	{
		eax = 1u;
		return eax;
	}
	zero = SetCollisionAction_collides(set_collision_action) == 0u;
	collidable = zero;
	node_handle = target;
	NodeSetCollidable(node_handle, collidable, &ignored, &ignored_2);
	Action_done(set_collision_action) = 0u;
	eax = 1u;
	return eax;
}

/* Registers the SetCollisionAction type (Action 21), named "Set Collision": fills its GameObjectType and
   stores it in its family. */
void SetCollisionAction_Register(uint32_t family)
{
	GameObjectType_size(SetCollisionActionType_VA) = 0x54u;
	GameObjectType_startup(SetCollisionActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetCollisionActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetCollisionActionType_VA) = 0xE06F0u;
	GameObjectType_load(SetCollisionActionType_VA) = 0xE0E80u;
	GameObjectType_collect(SetCollisionActionType_VA) = 0x39C00u;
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
	uint32_t action_handle = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0, node = 0, node_handle = 0, set_visibility_action = 0, set_visibility_action_2 = 0, target = 0, visible = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		set_visibility_action_2 = object;
		game_object_entry_2 = game_object_entry;
		SetVisibilityAction_Init(set_visibility_action_2, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		set_visibility_action = object;
		if (Action_done(set_visibility_action) == 0u)
		{
			target = Action_target(set_visibility_action);
			if (target == 0u)
			{
				eax = 1u;
				return eax;
			}
			visible = SetVisibilityAction_visible(set_visibility_action);
			node_handle = target;
			NodeSetVisible(0u, node_handle, visible);
			Action_done(set_visibility_action) = 1u;
			eax = 1u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	if (id != 0x2329u)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	set_visibility_action = object;
	if (Action_done(set_visibility_action) == 0u)
	{
		eax = 1u;
		return eax;
	}
	target = Action_target(set_visibility_action);
	if (target == 0u)
	{
		eax = 1u;
		return eax;
	}
	zero = SetVisibilityAction_visible(set_visibility_action) == 0u;
	visible = zero;
	node_handle = target;
	NodeSetVisible(0u, node_handle, visible);
	Action_done(set_visibility_action) = 0u;
	eax = 1u;
	return eax;
}

/* Registers the SetVisibilityAction type (Action 20), named "Set Visibility": fills its GameObjectType
   and stores it in its family. */
void SetVisibilityAction_Register(uint32_t family)
{
	GameObjectType_size(SetVisibilityActionType_VA) = 0x54u;
	GameObjectType_startup(SetVisibilityActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetVisibilityActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetVisibilityActionType_VA) = 0xE08A0u;
	GameObjectType_load(SetVisibilityActionType_VA) = 0xE0E80u;
	GameObjectType_collect(SetVisibilityActionType_VA) = 0x39C00u;
	GameObjectType_version(SetVisibilityActionType_VA) = 1u;
	GameObjectType_flags(SetVisibilityActionType_VA) = 0u;
	GameObjectFamily_types(family)[20] = SetVisibilityActionType_VA;
}

/* Resolves the game object from the theme action's target handle at ebx+0x48, finds its component with
   EntityGetAI, applies the action's value at ebx+0x50 through AISetTheme (over all 100 slots when the
   handle points to a group, then TargetListRequestRebuild), and marks ebx+0x40 done. */
void AISetThemeActionApply(uint32_t ebx)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, target = 0, theme = 0, theme_number = 0;

	if (Action_done(ebx) != 0u)
		return;
	esi = Action_target(ebx);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		esi = eax;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(ebx);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		node_handle = target;
		eax = NodeGetOwnPart(node_handle);
		if (eax == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		edi = 0u;
		esi = eax + 0x18u;
		do
		{
			if (MEM32(esi + 0x194u) != 0u)
			{
				eax = MEM32(esi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					entity = eax;
					entity_ai_2 = EntityGetAI(entity);
					if (entity_ai_2 == 0u)
						return;
					theme = AISetThemeAction_theme(ebx);
					if ((int32_t)theme >= 0)
					{
						theme_number = theme;
						entity_ai = entity_ai_2;
						AISetTheme(entity_ai, theme_number);
					}
				}
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 0x64);
		TargetListRequestRebuild();
		Action_done(ebx) = 1u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		Action_done(ebx) = 1u;
		return;
	}
	entity = eax;
	entity_ai_2 = EntityGetAI(entity);
	if (entity_ai_2 == 0u)
		return;
	theme = AISetThemeAction_theme(ebx);
	if ((int32_t)theme < 0)
	{
		Action_done(ebx) = 1u;
		return;
	}
	theme_number = theme;
	entity_ai = entity_ai_2;
	AISetTheme(entity_ai, theme_number);
	TargetListRequestRebuild();
	Action_done(ebx) = 1u;
}

/* Same theme-action apply as AISetThemeActionApply (resolves the handle at ebx+0x48, finds the component
   with EntityGetAI, sets the value at ebx+0x50 with AISetTheme, TargetListRequestRebuild over a 100-slot
   group) but returns the last call's result. */
uint32_t AISetThemeActionApplyReturn(uint32_t eax, uint32_t action)
{
	uint32_t eax_2 = 0, edi = 0, entity = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, theme = 0, theme_number = 0;

	if (eax != 0u)
		return eax;
	esi = Action_target(action);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax_2, &ignored);
		esi = eax_2;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
	{
		eax = Action_target(action);
		if ((eax & 0x7C0000u) != 0x2C0000u || (eax & 0x3F800u) != 0x7800u)
			return eax;
		node_handle = eax;
		eax = NodeGetOwnPart(node_handle);
		if (eax == 0u)
		{
			Action_done(action) = 1u;
			return eax;
		}
		edi = 0u;
		esi = eax + 0x18u;
		do
		{
			eax = MEM32(esi + 0x194u);
			if (eax != 0u)
			{
				eax_2 = MEM32(esi);
				if (eax_2 != GameObjectLastHandle)
				{
					handle = eax_2;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					entity = eax;
					eax = EntityGetAI(entity);
					if (eax == 0u)
						return eax;
					theme = AISetThemeAction_theme(action);
					if ((int32_t)theme >= 0)
					{
						theme_number = theme;
						entity_ai = eax;
						eax = AISetTheme(entity_ai, theme_number);
					}
				}
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 0x64);
		TargetListRequestRebuild();
		Action_done(action) = 1u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		Action_done(action) = 1u;
		return eax;
	}
	entity = eax;
	eax = EntityGetAI(entity);
	if (eax == 0u)
		return eax;
	theme = AISetThemeAction_theme(action);
	if ((int32_t)theme < 0)
	{
		Action_done(action) = 1u;
		return eax;
	}
	theme_number = theme;
	entity_ai = eax;
	eax_2 = AISetTheme(entity_ai, theme_number);
	TargetListRequestRebuild();
	Action_done(action) = 1u;
	return eax_2;
}

/* The AISetThemeAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetThemeAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_set_theme_action = 0, ai_set_theme_action_2 = 0, ai_set_theme_action_3 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2328u)
		{
			ai_set_theme_action_3 = object;
			AISetThemeActionApply(ai_set_theme_action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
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
	eax = 1u;
	return eax;
}

/* Registers the AISetThemeAction type (Action 19), named "AI Set Theme": fills its GameObjectType and
   stores it in its family. */
void AISetThemeAction_Register(uint32_t family)
{
	GameObjectType_size(AISetThemeActionType_VA) = 0x54u;
	GameObjectType_startup(AISetThemeActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AISetThemeActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AISetThemeActionType_VA) = 0xE0B40u;
	GameObjectType_load(AISetThemeActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AISetThemeActionType_VA) = 0x39C00u;
	GameObjectType_version(AISetThemeActionType_VA) = 1u;
	GameObjectType_flags(AISetThemeActionType_VA) = 0u;
	GameObjectFamily_types(family)[19] = AISetThemeActionType_VA;
}

/* Resolves the game object from the immobile action's target handle at ebx+0x48, finds its component
   with EntityGetAI and sets flag 0x40 with the action's value at ebx+0x50 through FlagsSetMask (over all
   100 slots when the handle points to a group), then marks ebx+0x40 done. */
void AISetImmobileActionApply(uint32_t ebx)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, immobile = 0, mask = 0, node_handle = 0, target = 0;

	if (Action_done(ebx) != 0u)
		return;
	esi = Action_target(ebx);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		esi = eax;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(ebx);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		node_handle = target;
		eax = NodeGetOwnPart(node_handle);
		if (eax == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		edi = 0u;
		esi = eax + 0x18u;
		do
		{
			if (MEM32(esi + 0x194u) != 0u)
			{
				eax = MEM32(esi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					entity = eax;
					entity_ai_2 = EntityGetAI(entity);
					if (entity_ai_2 == 0u)
						return;
					immobile = AISetImmobileAction_immobile(ebx);
					mask = 0x40u;
					entity_ai = entity_ai_2;
					FlagsSetMask(entity_ai, mask, immobile);
				}
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 0x64);
		Action_done(ebx) = 1u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		Action_done(ebx) = 1u;
		return;
	}
	entity = eax;
	entity_ai_2 = EntityGetAI(entity);
	if (entity_ai_2 == 0u)
		return;
	immobile = AISetImmobileAction_immobile(ebx);
	mask = 0x40u;
	entity_ai = entity_ai_2;
	FlagsSetMask(entity_ai, mask, immobile);
	Action_done(ebx) = 1u;
}

/* The AISetImmobileAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetImmobileAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_set_immobile_action = 0, ai_set_immobile_action_2 = 0, ai_set_immobile_action_3 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2328u)
		{
			ai_set_immobile_action_3 = object;
			AISetImmobileActionApply(ai_set_immobile_action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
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
	eax = 1u;
	return eax;
}

/* Reads an AI action with AIEnabledAction_Load and then always a u32 into +0x50. The Load of the twelve
   actions with one value (ApplyDamageAction, KillAIChannelAction, AISetGridNavAction,
   AISetImmobileAction, AISetThemeAction, SetVisibilityAction, SetCollisionAction and others). Hands back
   its handle. */
uint32_t AIEnabledActionLoadValueAlways(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, esi = 0, family_version_2 = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	family_version_2 = family_version;
	file_2 = file;
	load_file = file_2;
	eax = AIEnabledAction_Load(family_version_2, load_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi == GameObjectLastHandle)
	{
		to = GameObjectLastObject + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E0EBEu, 2, file, to);
		ignored = g_edx;
		eax = esi;
		return eax;
	}
	handle = esi;
	GameObjectFromHandle(handle, &eax, &ignored_2, &ignored);
	to = eax + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E0ED9u, 2, file, to);
	ignored = g_edx;
	eax = esi;
	return eax;
}

/* Registers the AISetImmobileAction type (Action 18), named "AI Set Immobile": fills its GameObjectType
   and stores it in its family. */
void AISetImmobileAction_Register(uint32_t family)
{
	GameObjectType_size(AISetImmobileActionType_VA) = 0x54u;
	GameObjectType_startup(AISetImmobileActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AISetImmobileActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AISetImmobileActionType_VA) = 0xE0DA0u;
	GameObjectType_load(AISetImmobileActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AISetImmobileActionType_VA) = 0x39C00u;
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
	uint32_t eax = 0, ebx = 0, edi = 0, group_handle = 0, ignored = 0, object_handle = 0, state = 0, target = 0;

	if (Action_done(action) != 0u)
		return;
	target = Action_target(action);
	eax = NodeGetOwnPart(target);
	ebx = eax;
	MEM32(ebx + 0x3CCu) = 1u;
	target = Action_target(action);
	eax = NodeGetState(target);
	edi = eax;
	if (edi != 0u)
	{
		state = 1u;
		target = Action_target(action);
		GameObjectSendSetOrToggleState(target, state, &ignored, &action);
	}
	group_handle = MEM32(action + 0x48u);
	SpawnGroupNodeUpdate(group_handle);
	if (edi != 0u)
	{
		state = 2u;
		object_handle = MEM32(action + 0x48u);
		GameObjectSendSetOrToggleState(object_handle, state, &ignored, &action);
	}
	MEM32(ebx + 0x3CCu) = 0u;
	MEM32(action + 0x40u) = 1u;
}

/* The SpawnAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t action = 0, action_2 = 0, action_3 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, id = 0;

	game_object_entry = entry;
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
		if (id == 0x2328u)
		{
			action_3 = object;
			SpawnActionApply(action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	action = object;
	action_2 = action;
	MEM32(Action_name_VA(action_2)) = MEM32(SpawnActionNameText_VA);
	MEM16(Action_name_VA(action_2) + 0x4u) = MEM16(SpawnActionNameText_VA + 0x4u);
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Reads an AI action with AIEnabledAction_Load and nothing more: PlayerAction and SpawnAction carry no
   value of their own. Hands back its handle. */
uint32_t AIEnabledActionLoadNoValue(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, esi = 0, family_version_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	family_version_2 = family_version;
	eax = AIEnabledAction_Load(family_version_2, file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax = esi;
	return eax;
}

/* Registers the SpawnAction type (Action 17), named "Spawn": fills its GameObjectType and stores it in
   its family. */
void SpawnAction_Register(uint32_t family)
{
	GameObjectType_size(SpawnActionType_VA) = 0x50u;
	GameObjectType_startup(SpawnActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SpawnActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SpawnActionType_VA) = 0xE0FC0u;
	GameObjectType_load(SpawnActionType_VA) = 0xE1070u;
	GameObjectType_collect(SpawnActionType_VA) = 0x39C00u;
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
void AISetGridNavActionApply(uint32_t ebx)
{
	uint32_t eax = 0, edi = 0, enable = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mask = 0, node_handle = 0, target = 0;

	if (Action_done(ebx) != 0u)
		return;
	esi = Action_target(ebx);
	if ((esi & 0x3F800u) == 0x800u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		esi = eax;
	}
	if ((esi & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(ebx);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		node_handle = target;
		eax = NodeGetOwnPart(node_handle);
		if (eax == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		edi = 0u;
		esi = eax + 0x18u;
		do
		{
			if (MEM32(esi + 0x194u) != 0u)
			{
				eax = MEM32(esi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					entity = eax;
					entity_ai_2 = EntityGetAI(entity);
					if (entity_ai_2 == 0u)
						return;
					enable = AISetGridNavAction_enable(ebx);
					mask = 8u;
					entity_ai = entity_ai_2;
					FlagsSetMask(entity_ai, mask, enable);
				}
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 0x64);
		Action_done(ebx) = 1u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		Action_done(ebx) = 1u;
		return;
	}
	entity = eax;
	entity_ai_2 = EntityGetAI(entity);
	if (entity_ai_2 == 0u)
		return;
	enable = AISetGridNavAction_enable(ebx);
	mask = 8u;
	entity_ai = entity_ai_2;
	FlagsSetMask(entity_ai, mask, enable);
	Action_done(ebx) = 1u;
}

/* The AISetGridNavAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AISetGridNavAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_set_grid_nav_action = 0, ai_set_grid_nav_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
	if (id == 0xFFF9u)
	{
		ai_set_grid_nav_action = object;
		game_object_entry_2 = game_object_entry;
		AISetGridNavActionReset(ai_set_grid_nav_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_set_grid_nav_action_2 = object;
		AISetGridNavActionApply(ai_set_grid_nav_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Registers the AISetGridNavAction type (Action 16), named "AI Set GridNav": fills its GameObjectType
   and stores it in its family. */
void AISetGridNavAction_Register(uint32_t family)
{
	GameObjectType_size(AISetGridNavActionType_VA) = 0x54u;
	GameObjectType_startup(AISetGridNavActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AISetGridNavActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AISetGridNavActionType_VA) = 0xE1280u;
	GameObjectType_load(AISetGridNavActionType_VA) = 0xE0E80u;
	GameObjectType_collect(AISetGridNavActionType_VA) = 0x39C00u;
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
void AIAssignBFOActionApply(uint32_t edi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, object_2 = 0, target = 0;
	uint32_t stack = 0, stack_8 = 0;

	ebp = 0u;
	if (Action_done(edi) != 0u)
		return;
	target = Action_target(edi);
	if (target == ebp)
		return;
	stack_8 = target;
	if ((target & 0x3F800u) == 0x800u)
	{
		node_handle = target;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		stack_8 = eax;
	}
	esi = stack_8;
	if ((esi & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(edi);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
			return;
		node_handle = target;
		eax = NodeGetOwnPart(node_handle);
		if (eax == ebp)
		{
			Action_done(edi) = 1u;
			return;
		}
		stack = ebp;
		ebx = eax + 0x18u;
		for (;;)
		{
			if (MEM32(ebx + 0x194u) != ebp)
			{
				eax = MEM32(ebx);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != ebp)
				{
					entity = eax;
					entity_ai = EntityGetAI(entity);
					entity_ai_2 = entity_ai;
					if (entity_ai_2 == ebp)
						return;
					object = AIAssignBFOAction_object(edi);
					ObjectHandleIsAlive(object, &eax, &ignored, &ignored_2);
					if (eax == 0u)
					{
						if ((int32_t)MEM32(edi + 0x58u) < (int32_t)ebp)
						{
							EntityAI_assigned_target(entity_ai_2) = AIAssignBFOAction_object(edi);
							EntityAI_target_flags(entity_ai_2) = ebp;
							EntityAI_target_type(entity_ai_2) = MEM32(edi + 0x58u);
						}
						else
						{
							EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(edi);
							EntityAI_target_type(entity_ai_2) = MEM32(edi + 0x58u);
							EntityAI_assigned_target(entity_ai_2) = ebp;
						}
					}
					else
					{
						object_2 = AIAssignBFOAction_object(edi);
						EntityAI_assigned_target(entity_ai_2) = object_2;
						EntityAI_target_type(entity_ai_2) = MEM32(edi + 0x58u);
						EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(edi);
						eax = ((int32_t)object_2 >> 18) & 0x1Fu;
						if (eax != 1u)
						{
							if (eax == 5u)
							{
								if (object_2 != GameObjectLastHandle)
								{
									handle = object_2;
									GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
									EntityAI_assigned_target(entity_ai_2) = MEM32(eax + 0x40u);
								}
								else
									EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x40u);
							}
						}
						else if (object_2 != GameObjectLastHandle)
						{
							handle = object_2;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							EntityAI_assigned_target(entity_ai_2) = MEM32(eax + 0x44u);
						}
						else
							EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x44u);
					}
				}
			}
			ebx += 4u;
			eax = stack + 1u;
			stack = eax;
			if ((int32_t)eax >= 0x64)
				break;
		}
		Action_done(edi) = 1u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == ebp)
	{
		Action_done(edi) = 1u;
		return;
	}
	entity = eax;
	entity_ai = EntityGetAI(entity);
	entity_ai_2 = entity_ai;
	if (entity_ai_2 == ebp)
		return;
	if ((MEM8(AIAssignBFOAction_flags_VA(edi)) & 0x10u) == 0u)
	{
		object = AIAssignBFOAction_object(edi);
		ObjectHandleIsAlive(object, &eax, &ignored, &ignored_2);
		if (eax == 0u)
		{
			if ((int32_t)MEM32(edi + 0x58u) < (int32_t)ebp)
			{
				EntityAI_assigned_target(entity_ai_2) = AIAssignBFOAction_object(edi);
				eax = MEM32(edi + 0x58u);
				EntityAI_target_flags(entity_ai_2) = ebp;
				EntityAI_target_type(entity_ai_2) = eax;
				Action_done(edi) = 1u;
				return;
			}
			EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(edi);
			ecx = MEM32(edi + 0x58u);
			EntityAI_assigned_target(entity_ai_2) = ebp;
			EntityAI_target_type(entity_ai_2) = ecx;
			Action_done(edi) = 1u;
			return;
		}
		object_2 = AIAssignBFOAction_object(edi);
		EntityAI_assigned_target(entity_ai_2) = object_2;
		EntityAI_target_flags(entity_ai_2) = AIAssignBFOAction_flags(edi);
		EntityAI_target_type(entity_ai_2) = MEM32(edi + 0x58u);
		eax = ((int32_t)object_2 >> 18) & 0x1Fu;
		if (eax == 1u)
		{
			if (object_2 != GameObjectLastHandle)
			{
				handle = object_2;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				EntityAI_assigned_target(entity_ai_2) = MEM32(eax + 0x44u);
				Action_done(edi) = 1u;
				return;
			}
			EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x44u);
			Action_done(edi) = 1u;
			return;
		}
		if (eax != 5u)
		{
			Action_done(edi) = 1u;
			return;
		}
		if (object_2 != GameObjectLastHandle)
		{
			handle = object_2;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			EntityAI_assigned_target(entity_ai_2) = MEM32(eax + 0x40u);
			Action_done(edi) = 1u;
			return;
		}
		EntityAI_assigned_target(entity_ai_2) = MEM32(GameObjectLastObject + 0x40u);
		Action_done(edi) = 1u;
		return;
	}
	EntityAI_target(entity_ai_2) = ebp;
	EntityAI_assigned_target(entity_ai_2) = ebp;
	EntityAI_target_flags(entity_ai_2) = ebp;
	EntityAI_target_type(entity_ai_2) = ebp;
	Action_done(edi) = 1u;
}

/* The AIAssignBFOAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIAssignBFOAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_assign_bfo_action = 0, ai_assign_bfo_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
	if (id == 0xFFF9u)
	{
		ai_assign_bfo_action = object;
		game_object_entry_2 = game_object_entry;
		AIAssignBFOActionInit(ai_assign_bfo_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_assign_bfo_action_2 = object;
		AIAssignBFOActionApply(ai_assign_bfo_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Reads an object of the AIAssignBFOAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIAssignBFOAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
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
	file = file_2;
	GameObjectLoad(file, &eax, &ignored_2);
	to = esi + 0x54u;
	file = file_2;
	MEM32(esi + 0x50u) = eax;
	x86_call(vcFileReadU32_entry, 0x000E1828u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 > 1)
	{
		to = esi + 0x58u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E183Au, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = ebx;
	return eax;
}

/* Registers the AIAssignBFOAction type (Action 15), named "AI Assign BFO": fills its GameObjectType and
   stores it in its family. */
void AIAssignBFOAction_Register(uint32_t family)
{
	GameObjectType_size(AIAssignBFOActionType_VA) = 0x5Cu;
	GameObjectType_startup(AIAssignBFOActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AIAssignBFOActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AIAssignBFOActionType_VA) = 0xE1710u;
	GameObjectType_load(AIAssignBFOActionType_VA) = 0xE17D0u;
	GameObjectType_collect(AIAssignBFOActionType_VA) = 0x39C00u;
	GameObjectType_version(AIAssignBFOActionType_VA) = 2u;
	GameObjectType_flags(AIAssignBFOActionType_VA) = 0u;
	GameObjectFamily_types(family)[15] = AIAssignBFOActionType_VA;
}

/* Calls ActionClear, copies the state template at 0x1A5FF0..0x1A5FFC into the action, clears +0x50, and
   sets the state machine's +0x18 to -1. */
void KillAIChannelActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0, kill_ai_channel_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	kill_ai_channel_action = action;
	MEM32(Action_name_VA(kill_ai_channel_action)) = MEM32(KillAIChannelActionNameText_VA);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0x4u) = MEM32(KillAIChannelActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0x8u) = MEM32(KillAIChannelActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(kill_ai_channel_action) + 0xCu) = MEM32(KillAIChannelActionNameText_VA + 0xCu);
	KillAIChannelAction_channels(action) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Scans the 0x300-byte table entries from 0x2AEBA4 whose flags and channel mask match action+0x50, tests
   each with ObjectHandleIsAlive and applies 10000000 damage through EntityTakeDamage to the resolved
   object. */
void KillAIChannelActionApply(uint32_t action)
{
	uint32_t damage = 0, eax = 0, ecx = 0, edx = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	g_esp = g_esp - 0x28u;
	if (Action_done(action) != 0u)
	{
		g_esp = g_esp + 0x28u;
		return;
	}
	esi = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if ((int32_t)MEM32(esi + 8u) >= 0 && (MEM32(esi - 0x24u) & KillAIChannelAction_channels(action)) != 0u)
		{
			handle = MEM32(esi);
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				x86_rep_stos32(g_esp, 0u, 0xAu);
				eax = MEM32(esi);
				ecx = GameObjectLastHandle;
				edx = MEM32(g_esp) | 2u;
				MEM32(g_esp + 8u) = 0x4B189680u;
				MEM32(g_esp + 4u) = eax;
				MEM32(g_esp) = edx;
				if (eax != ecx)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				damage = g_esp;
				entity = eax;
				handle = MEM32(esi);
				EntityTakeDamage(handle, entity, damage, &ignored_3, &ignored);
			}
		}
		esi += 0x300u;
	} while ((int32_t)esi < 0x2B5DA4);
	Action_done(action) = 1u;
	g_esp = g_esp + 0x28u;
}

/* The KillAIChannelAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t KillAIChannelAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, kill_ai_channel_action = 0, kill_ai_channel_action_2 = 0, node = 0;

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
	if (id == 0xFFF9u)
	{
		kill_ai_channel_action = object;
		game_object_entry_2 = game_object_entry;
		KillAIChannelActionInit(handle, kill_ai_channel_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		kill_ai_channel_action_2 = object;
		KillAIChannelActionApply(kill_ai_channel_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Registers the KillAIChannelAction type (Action 14), named "Kill AI Channel": fills its GameObjectType
   and stores it in its family. */
void KillAIChannelAction_Register(uint32_t family)
{
	GameObjectType_version(KillAIChannelActionType_VA) = 0u;
	GameObjectType_flags(KillAIChannelActionType_VA) = 0u;
	GameObjectType_size(KillAIChannelActionType_VA) = 0x54u;
	GameObjectType_startup(KillAIChannelActionType_VA) = 0x59010u;
	GameObjectType_shutdown(KillAIChannelActionType_VA) = 0x59010u;
	GameObjectType_state_machine(KillAIChannelActionType_VA) = 0xE1990u;
	GameObjectType_load(KillAIChannelActionType_VA) = 0xE0E80u;
	GameObjectType_collect(KillAIChannelActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[14] = KillAIChannelActionType_VA;
}

/* Calls ActionClear, copies the state template at 0x1A6000..0x1A6010 into the action, sets +0x50 to 0
   and +0x54 to 1, and sets the state machine's +0x18 to -1. */
void EnableAIChannelActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0, enable_ai_channel_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	enable_ai_channel_action = action;
	MEM32(Action_name_VA(enable_ai_channel_action)) = MEM32(EnableAIChannelActionNameText_VA);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0x4u) = MEM32(EnableAIChannelActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0x8u) = MEM32(EnableAIChannelActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(enable_ai_channel_action) + 0xCu) = MEM32(EnableAIChannelActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(enable_ai_channel_action) + 0x10u) = MEM16(EnableAIChannelActionNameText_VA + 0x10u);
	EnableAIChannelAction_channels(action) = 0u;
	EnableAIChannelAction_enable(action) = 1u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The EnableAIChannelAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EnableAIChannelAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, channels = 0, eax = 0, enable = 0, enable_ai_channel_action = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0, node = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		game_object_entry_2 = game_object_entry;
		enable_ai_channel_action = object;
		EnableAIChannelActionInit(handle, enable_ai_channel_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id != 0x2328u)
	{
		if (id == 0x2329u || id == 0xFFFAu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	enable_ai_channel_action = object;
	if (Action_done(enable_ai_channel_action) != 0u)
	{
		eax = 1u;
		return eax;
	}
	enable = EnableAIChannelAction_enable(enable_ai_channel_action);
	channels = EnableAIChannelAction_channels(enable_ai_channel_action);
	AIChannelActionSetEnabled(channels, enable);
	Action_done(enable_ai_channel_action) = 1u;
	eax = 1u;
	return eax;
}

/* Reads an object of the EnableAIChannelAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EnableAIChannelAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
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
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E1C1Fu, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 <= 0)
	{
		MEM32(esi + 0x54u) = 1u;
		eax = ebx;
		return eax;
	}
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E1C30u, 2, file, to);
	ignored_2 = g_edx;
	eax = ebx;
	return eax;
}

/* Registers the EnableAIChannelAction type (Action 13), named "Enable AI Channel": fills its
   GameObjectType and stores it in its family. */
void EnableAIChannelAction_Register(uint32_t family)
{
	GameObjectType_size(EnableAIChannelActionType_VA) = 0x58u;
	GameObjectType_startup(EnableAIChannelActionType_VA) = 0x59010u;
	GameObjectType_shutdown(EnableAIChannelActionType_VA) = 0x59010u;
	GameObjectType_state_machine(EnableAIChannelActionType_VA) = 0xE1B10u;
	GameObjectType_load(EnableAIChannelActionType_VA) = 0xE1BD0u;
	GameObjectType_collect(EnableAIChannelActionType_VA) = 0x39C00u;
	GameObjectType_version(EnableAIChannelActionType_VA) = 1u;
	GameObjectType_flags(EnableAIChannelActionType_VA) = 0u;
	GameObjectFamily_types(family)[13] = EnableAIChannelActionType_VA;
}

/* Initializes a SetObjectivePosAction object: calls ActionClear on the object in ecx, copies the global
   block at 0x1A6014 (four words and a halfword) into esi, sets esi+0x50 to 1 and esi+0x54..+0x5C to 0,
   and sets the caller's +0x18 to -1. */
void SetObjectivePosActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0, set_objective_pos_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	set_objective_pos_action = action;
	MEM32(Action_name_VA(set_objective_pos_action)) = MEM32(SetObjectivePosActionNameText_VA);
	MEM32(Action_name_VA(set_objective_pos_action) + 0x4u) = MEM32(SetObjectivePosActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_objective_pos_action) + 0x8u) = MEM32(SetObjectivePosActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(set_objective_pos_action) + 0xCu) = MEM32(SetObjectivePosActionNameText_VA + 0xCu);
	MEM16(Action_name_VA(set_objective_pos_action) + 0x10u) = MEM16(SetObjectivePosActionNameText_VA + 0x10u);
	SetObjectivePosAction_objective(action) = 1;
	SetObjectivePosAction_point_BITS(action)[0] = 0u;
	SetObjectivePosAction_point_BITS(action)[1] = 0u;
	SetObjectivePosAction_point_BITS(action)[2] = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The SetObjectivePosAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetObjectivePosAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t eax = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0, objective = 0, set_objective_pos_action = 0, target = 0, target_position = 0;

	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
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
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
			{
				eax = 1u;
				return eax;
			}
			eax = 0u;
			return eax;
		}
		set_objective_pos_action = object;
		if (Action_done(set_objective_pos_action) != 0u)
		{
			eax = 1u;
			return eax;
		}
		target = Action_target(set_objective_pos_action);
		target_position = set_objective_pos_action + 0x54u;
		objective = SetObjectivePosAction_objective(set_objective_pos_action);
		ObjectiveSetTargetPosition(objective, target_position, target);
		Action_done(set_objective_pos_action) = 1u;
		eax = 1u;
		return eax;
	}
	set_objective_pos_action = object;
	game_object_entry = entry;
	game_object_entry_2 = game_object_entry;
	handle = GameObjectEntry_handle(game_object_entry);
	SetObjectivePosActionInit(handle, set_objective_pos_action, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the SetObjectivePosAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetObjectivePosAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t buffer = 0, count = 0, eax = 0, edi = 0, esi = 0, family_version_2 = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, to = 0;

	family_version_2 = family_version;
	file_2 = file;
	load_file = file_2;
	eax = AIEnabledAction_Load(family_version_2, load_file, type);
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
	to = edi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E1DFDu, 2, file, to);
	ignored_2 = g_edx;
	count = 1u;
	buffer = edi + 0x54u;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	eax = esi;
	return eax;
}

/* Registers the SetObjectivePosAction type (Action 12), named "Set Objective Pos": fills its
   GameObjectType and stores it in its family. */
void SetObjectivePosAction_Register(uint32_t family)
{
	GameObjectType_version(SetObjectivePosActionType_VA) = 0u;
	GameObjectType_flags(SetObjectivePosActionType_VA) = 0u;
	GameObjectType_size(SetObjectivePosActionType_VA) = 0x60u;
	GameObjectType_startup(SetObjectivePosActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetObjectivePosActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetObjectivePosActionType_VA) = 0xE1D10u;
	GameObjectType_load(SetObjectivePosActionType_VA) = 0xE1DB0u;
	GameObjectType_collect(SetObjectivePosActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[12] = SetObjectivePosActionType_VA;
}

/* Initializes a PlayerAction object: calls ActionClear on the object in ecx, copies the global block at
   0x1A6028 into esi, and sets the caller's +0x18 to -1. */
void PlayerActionInit(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	MEM32(Action_name_VA(action)) = MEM32(PlayerActionNameText_VA);
	MEM32(Action_name_VA(action) + 0x4u) = MEM32(PlayerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(action) + 0x8u) = MEM32(PlayerActionNameText_VA + 0x8u);
	MEM16(Action_name_VA(action) + 0xCu) = MEM16(PlayerActionNameText_VA + 0xCu);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Resolves the target object of the action from its handle at +0x4C, or from +0x48 (through
   PlayerStandInEntityNodeGetObject when the handle type is 0x40000), or from Players(0) following that
   player's +0x44 chain, sets bit 0x20 in the object's flags at +4 via GameObjectFromHandle, and marks
   the action done at +0x40. */
void PlayerActionSetTargetFlag(uint32_t edi)
{
	uint32_t eax = 0, edx = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, player = 0, player_handle = 0, player_handle_2 = 0, second_target = 0, target = 0, target_2 = 0;

	if (Action_done(edi) != 0u)
		return;
	second_target = Action_second_target(edi);
	if (second_target == 0u)
	{
		target = Action_target(edi);
		if (target == 0u)
		{
			player_handle_2 = Players(0);
			if (player_handle_2 == 0u)
			{
				Action_done(edi) = 1u;
				return;
			}
			edx = GameObjectLastHandle;
			if (player_handle_2 != edx)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				edx = GameObjectLastHandle;
				esi = GameObjectLastObject;
				player_handle_2 = Players(0);
			}
			else
			{
				esi = GameObjectLastObject;
				player = esi;
			}
			if (Player_entity_handle(player) != edx)
			{
				if (player_handle_2 != edx)
				{
					player_handle = player_handle_2;
					GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				}
				else
					player = esi;
				entity_handle = Player_entity_handle(player);
				GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
				edx = GameObjectLastHandle;
				esi = GameObjectLastObject;
				player_handle_2 = Players(0);
			}
			else
				eax = esi;
			if (eax == 0u)
			{
				Action_done(edi) = 1u;
				return;
			}
			if (player_handle_2 != edx)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &eax, &ignored, &ignored_2);
				edx = GameObjectLastHandle;
				esi = GameObjectLastObject;
				player_handle_2 = Players(0);
			}
			else
				eax = esi;
			if (MEM32(eax + 0x44u) != edx)
			{
				if (player_handle_2 != edx)
				{
					player_handle = player_handle_2;
					GameObjectFromHandle(player_handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = esi;
				handle = MEM32(eax + 0x44u);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = esi;
			if (eax == 0u)
			{
				Action_done(edi) = 1u;
				return;
			}
			MEM32(eax + 4u) = MEM32(eax + 4u) | 0x20u;
			Action_done(edi) = 1u;
			return;
		}
		if ((target & 0x7C0000u) != 0x40000u)
		{
			Action_done(edi) = 1u;
			return;
		}
		node_handle = target;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		if (eax != GameObjectLastHandle)
		{
			target_2 = Action_target(edi);
			PlayerStandInEntityNodeGetObject(target_2, &eax, &ignored);
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
		{
			MEM32(eax + 4u) = MEM32(eax + 4u) | 0x20u;
			Action_done(edi) = 1u;
			return;
		}
		Action_done(edi) = 1u;
		return;
	}
	if (second_target != GameObjectLastHandle)
	{
		handle = second_target;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		if (eax != 0u)
		{
			MEM32(eax + 4u) = MEM32(eax + 4u) | 0x20u;
			Action_done(edi) = 1u;
			return;
		}
		Action_done(edi) = 1u;
		return;
	}
	eax = GameObjectLastObject;
	if (eax != 0u)
	{
		MEM32(eax + 4u) = MEM32(eax + 4u) | 0x20u;
		Action_done(edi) = 1u;
		return;
	}
	Action_done(edi) = 1u;
}

/* The PlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action = 0, action_handle = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0, object_2 = 0;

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
	if (id == 0xFFF9u)
	{
		action = object;
		game_object_entry_2 = game_object_entry;
		PlayerActionInit(handle, action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		object_2 = object;
		PlayerActionSetTargetFlag(object_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Registers the PlayerAction type (Action 11), named "Player Action": fills its GameObjectType and
   stores it in its family. */
void PlayerAction_Register(uint32_t family)
{
	GameObjectType_version(PlayerActionType_VA) = 0u;
	GameObjectType_flags(PlayerActionType_VA) = 0u;
	GameObjectType_size(PlayerActionType_VA) = 0x50u;
	GameObjectType_startup(PlayerActionType_VA) = 0x59010u;
	GameObjectType_shutdown(PlayerActionType_VA) = 0x59010u;
	GameObjectType_state_machine(PlayerActionType_VA) = 0xE2020u;
	GameObjectType_load(PlayerActionType_VA) = 0xE1070u;
	GameObjectType_collect(PlayerActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[11] = PlayerActionType_VA;
}

/* Initializes a LoadMapAction object: copies the global block at 0x1A6038 into esi, calls ActionClear on
   handle, and clears esi+0x50 and the caller's +0x18. */
void LoadMapActionInit(uint32_t action, uint32_t entry, uint32_t handle)
{
	uint32_t action_handle = 0, load_map_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	load_map_action = action;
	MEM32(Action_name_VA(load_map_action)) = MEM32(LoadMapActionNameText_VA);
	MEM32(Action_name_VA(load_map_action) + 0x4u) = MEM32(LoadMapActionNameText_VA + 0x4u);
	MEM8(Action_name_VA(load_map_action) + 0x8u) = MEM8(LoadMapActionNameText_VA + 0x8u);
	action_handle = handle;
	ActionClear(action_handle);
	MEM8(LoadMapAction_map_VA(action)) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The LoadMapAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LoadMapAction_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t action = 0, check_failure = 0, delay_ms = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0;

	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	game_object_message = message;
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
		if (id != 0x2328u)
		{
			if (id == 0x2329u || id == 0xFFFAu)
			{
				eax = 1u;
				return eax;
			}
			eax = 0u;
			return eax;
		}
		action = object;
		if (Action_done(action) != 0u)
		{
			eax = 1u;
			return eax;
		}
		delay_ms = 0xFFFFFFFFu;
		check_failure = 0u;
		MissionEndStart(check_failure, delay_ms, &ignored, &game_object_message, &ebx, &ebp, &action);
		MEM32(action + 0x40u) = 1u;
		eax = 1u;
		return eax;
	}
	action = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_entry_2 = game_object_entry;
	LoadMapActionInit(action, game_object_entry_2, handle);
	eax = 1u;
	return eax;
}

/* Reads an object of the LoadMapAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LoadMapAction_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t bytes = 0, eax = 0, esi = 0, family_version_2 = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	family_version_2 = family_version;
	file_2 = file;
	load_file = file_2;
	eax = AIEnabledAction_Load(family_version_2, load_file, type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		bytes = 0x40u;
		to = eax + 0x50u;
		file = file_2;
		x86_call(vcFileReadBytes_entry, 0x000E227Du, 3, file, to, bytes);
		eax = esi;
		return eax;
	}
	bytes = 0x40u;
	to = GameObjectLastObject + 0x50u;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x000E2260u, 3, file, to, bytes);
	eax = esi;
	return eax;
}

/* Registers the LoadMapAction type (Action 10), named "Load Map": fills its GameObjectType and stores it
   in its family. */
void LoadMapAction_Register(uint32_t family)
{
	GameObjectType_version(LoadMapActionType_VA) = 0u;
	GameObjectType_flags(LoadMapActionType_VA) = 0u;
	GameObjectType_size(LoadMapActionType_VA) = 0x90u;
	GameObjectType_startup(LoadMapActionType_VA) = 0x59010u;
	GameObjectType_shutdown(LoadMapActionType_VA) = 0x59010u;
	GameObjectType_state_machine(LoadMapActionType_VA) = 0xE2180u;
	GameObjectType_load(LoadMapActionType_VA) = 0xE2220u;
	GameObjectType_collect(LoadMapActionType_VA) = 0x39C00u;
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
void FreezePlayerActionApplyFreeze(uint32_t ebx, uint32_t esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, edi = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, esi_2 = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, receiver = 0, second_target = 0, sender = 0, target = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if (Action_done(ebx) != 0u)
		return;
	second_target = Action_second_target(ebx);
	if (second_target == 0u || (second_target & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(ebx);
		if (target == 0u || (target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x800u)
		{
			edi = Players_VA;
			do
			{
				eax = MEM32(edi);
				if (eax != 0u)
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
						esi_2 = eax;
					}
					else
						esi_2 = GameObjectLastObject;
					if (esi_2 != 0u)
					{
						eax = MEM32(esi_2 + 0x44u);
						if (eax != GameObjectLastHandle)
						{
							handle = eax;
							GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
						}
						else
							eax = GameObjectLastObject;
						if (eax != 0u)
						{
							stack_C = 2u;
							if (FreezePlayerAction_freeze(ebx) == 0u)
							{
								handle = MEM32(esi_2 + 0x44u);
								flags = stack_C;
								GameObjectClearFlags(handle, flags);
							}
							else
							{
								handle = MEM32(esi_2 + 0x44u);
								flags = stack_C;
								GameObjectSetFlags(handle, flags);
								esi_2 = MEM32(esi_2 + 0x44u);
								data_size = 0u;
								data = 0u;
								receiver = esi_2;
								sender = esi_2;
								message_id = 0x3F3u;
								arg5 = 0u;
								GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
							}
						}
					}
				}
				edi += 4u;
			} while ((int32_t)edi < 0x1BC988);
			Action_done(ebx) = 1u;
			return;
		}
		node_handle = target;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored_2);
		esi_2 = eax;
		if (esi_2 == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		eax = ((int32_t)eax >> 18) & 0x1Fu;
		if (eax != 1u)
		{
			if (eax == 7u)
			{
				Action_done(ebx) = 1u;
				return;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				handle = esi_2;
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
			{
				Action_done(ebx) = 1u;
				return;
			}
			stack_8 = 2u;
			stack_C = esi_2;
			if (FreezePlayerAction_freeze(ebx) == 0u)
			{
				handle = stack_C;
				flags = stack_8;
				GameObjectClearFlags(handle, flags);
				Action_done(ebx) = 1u;
				return;
			}
			handle = stack_C;
			flags = stack_8;
			GameObjectSetFlags(handle, flags);
			data_size = 0u;
			data = 0u;
			receiver = esi_2;
			sender = esi_2;
			message_id = 0x3F3u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
			Action_done(ebx) = 1u;
			return;
		}
		player_handle = Players(0);
		if (player_handle == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		if (player_handle != GameObjectLastHandle)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored_2, &ignored_3);
			player_2 = player;
		}
		else
			player_2 = GameObjectLastObject;
		if (player_2 == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		entity_handle = Player_entity_handle(player_2);
		if (entity_handle != GameObjectLastHandle)
		{
			entity_handle_2 = entity_handle;
			GameObjectFromHandle(entity_handle_2, &entity, &ignored_2, &ignored_3);
		}
		else
			entity = GameObjectLastObject;
		if (entity == 0u)
		{
			Action_done(ebx) = 1u;
			return;
		}
		stack_8 = 2u;
		if (FreezePlayerAction_freeze(ebx) == 0u)
		{
			stack_C = Player_entity_handle(player_2);
			handle = stack_C;
			flags = stack_8;
			GameObjectClearFlags(handle, flags);
			Action_done(ebx) = 1u;
			return;
		}
		entity_handle_2 = Player_entity_handle(player_2);
		flags = stack_8;
		GameObjectSetFlags(entity_handle_2, flags);
		esi_2 = Player_entity_handle(player_2);
		data_size = 0u;
		data = 0u;
		receiver = esi_2;
		sender = esi_2;
		message_id = 0x3F3u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
		Action_done(ebx) = 1u;
		return;
	}
	stack = 2u;
	stack_8 = second_target;
	if (FreezePlayerAction_freeze(ebx) == 0u)
	{
		handle = stack_8;
		flags = stack;
		GameObjectClearFlags(handle, flags);
		Action_done(ebx) = 1u;
		return;
	}
	handle = stack_8;
	flags = stack;
	GameObjectSetFlags(handle, flags);
	second_target = Action_second_target(ebx);
	data_size = 0u;
	data = 0u;
	receiver = second_target;
	sender = second_target;
	message_id = 0x3F3u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	Action_done(ebx) = 1u;
}

/* The FreezePlayerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FreezePlayerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, eax = 0, freeze_player_action = 0, freeze_player_action_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0, sender = 0;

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
	if (id == 0xFFF9u)
	{
		freeze_player_action = object;
		game_object_entry_2 = game_object_entry;
		FreezePlayerActionInit(freeze_player_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		freeze_player_action_2 = object;
		FreezePlayerActionApplyFreeze(freeze_player_action_2, sender);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Reads an object of the FreezePlayerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t FreezePlayerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	file_2 = file;
	version_2 = version;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if ((int32_t)version_2 > 0)
	{
		to = eax + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E267Fu, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi;
	return eax;
}

/* Registers the FreezePlayerAction type (Action 9), named "Freeze Player": fills its GameObjectType and
   stores it in its family. */
void FreezePlayerAction_Register(uint32_t family)
{
	GameObjectType_size(FreezePlayerActionType_VA) = 0x54u;
	GameObjectType_startup(FreezePlayerActionType_VA) = 0x59010u;
	GameObjectType_shutdown(FreezePlayerActionType_VA) = 0x59010u;
	GameObjectType_state_machine(FreezePlayerActionType_VA) = 0xE2570u;
	GameObjectType_load(FreezePlayerActionType_VA) = 0xE2630u;
	GameObjectType_collect(FreezePlayerActionType_VA) = 0x39C00u;
	GameObjectType_version(FreezePlayerActionType_VA) = 1u;
	GameObjectType_flags(FreezePlayerActionType_VA) = 0u;
	GameObjectFamily_types(family)[9] = FreezePlayerActionType_VA;
}

/* Initializes the set-clear-timer action fields and calls ActionClear on the given argument. */
void SetClearTimerActionInit(uint32_t action, uint32_t entry, uint32_t handle)
{
	uint32_t action_handle = 0, set_clear_timer_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	set_clear_timer_action = action;
	MEM32(Action_name_VA(set_clear_timer_action)) = MEM32(SetClearTimerActionNameText_VA);
	MEM32(Action_name_VA(set_clear_timer_action) + 0x4u) = MEM32(SetClearTimerActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(set_clear_timer_action) + 0x8u) = MEM32(SetClearTimerActionNameText_VA + 0x8u);
	MEM32(Action_name_VA(set_clear_timer_action) + 0xCu) = MEM32(SetClearTimerActionNameText_VA + 0xCu);
	action_handle = handle;
	ActionClear(action_handle);
	SetClearTimerAction_timer(action) = 0;
	SetClearTimerAction_value(action) = 0;
	SetClearTimerAction_rate(action) = 1;
	SetClearTimerAction_shown(action) = 0u;
	SetClearTimerAction_start(action) = 1u;
	SetClearTimerAction_component_timer(action) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Clears the set-clear-timer action's timer slot on the resolved GameObject by writing -1 and calling
   ObjectGroupComponentReleaseUnusedTimers, then clears field +0x64. */
void SetClearTimerActionClearTimer(uint32_t action)
{
	uint32_t component = 0, component_2 = 0, ignored = 0, ignored_2 = 0, object_group_component = 0, object_group_component_handle = 0;

	if (SetClearTimerAction_component_timer(action) == 0u)
		return;
	component = Action_component(action);
	if (component != GameObjectLastHandle)
	{
		object_group_component_handle = component;
		GameObjectFromHandle(object_group_component_handle, &object_group_component, &ignored, &ignored_2);
	}
	else
		object_group_component = GameObjectLastObject;
	if (object_group_component != 0u)
	{
		MEM32(object_group_component + SetClearTimerAction_timer(action) * 4u + 0xA04u) = 0xFFFFFFFFu;
		component_2 = Action_component(action);
		ObjectGroupComponentReleaseUnusedTimers(component_2);
	}
	SetClearTimerAction_component_timer(action) = 0u;
}

/* Reads the set-clear-timer action's timer value and calls TimerStart with fields +0x5C/+0x58/+0x54 or
   TimerStop when +0x60 is zero, then marks the action done. */
void SetClearTimerActionApplyTimer(uint32_t ecx, uint32_t action)
{
	uint32_t component = 0, eax = 0, ignored = 0, ignored_2 = 0, object_group_component = 0, object_group_component_handle = 0, rate = 0, shown = 0, timer = 0, timer_slot = 0, value = 0;
	uint32_t saved_ecx = 0;

	saved_ecx = ecx;
	if (Action_done(action) != 0u)
		return;
	if (SetClearTimerAction_component_timer(action) == 0u)
		eax = SetClearTimerAction_timer(action);
	else
	{
		component = Action_component(action);
		if (component != GameObjectLastHandle)
		{
			object_group_component_handle = component;
			GameObjectFromHandle(object_group_component_handle, &object_group_component, &ignored, &ignored_2);
		}
		else
			object_group_component = GameObjectLastObject;
		if (object_group_component == 0u)
			eax = saved_ecx;
		else
			eax = MEM32(object_group_component + SetClearTimerAction_timer(action) * 4u + 0xA04u);
	}
	if (SetClearTimerAction_start(action) == 0u)
	{
		timer = eax;
		TimerStop(timer);
		Action_done(action) = 1u;
		return;
	}
	shown = SetClearTimerAction_shown(action);
	rate = SetClearTimerAction_rate(action);
	value = SetClearTimerAction_value(action);
	timer_slot = eax;
	TimerStart(timer_slot, value, rate, shown);
	Action_done(action) = 1u;
}

/* The SetClearTimerAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SetClearTimerAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, set_clear_timer_action = 0;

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
		if (id == 0x2328u)
		{
			set_clear_timer_action = object;
			SetClearTimerActionApplyTimer(handle, set_clear_timer_action);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		set_clear_timer_action = object;
		SetClearTimerActionClearTimer(set_clear_timer_action);
		eax = 1u;
		return eax;
	}
	set_clear_timer_action = object;
	handle_2 = handle;
	game_object_entry_2 = game_object_entry;
	SetClearTimerActionInit(set_clear_timer_action, game_object_entry_2, handle_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the SetClearTimerAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SetClearTimerAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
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
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E292Fu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x5Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2939u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x58u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2943u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E294Du, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x60u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2957u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 < 1)
	{
		MEM32(esi + 0x64u) = 0u;
		eax = ebx;
		return eax;
	}
	to = esi + 0x64u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2969u, 2, file, to);
	ignored_2 = g_edx;
	eax = ebx;
	return eax;
}

/* Registers the SetClearTimerAction type (Action 8), named "Set/Clear Timer": fills its GameObjectType
   and stores it in its family. */
void SetClearTimerAction_Register(uint32_t family)
{
	GameObjectType_size(SetClearTimerActionType_VA) = 0x68u;
	GameObjectType_startup(SetClearTimerActionType_VA) = 0x59010u;
	GameObjectType_shutdown(SetClearTimerActionType_VA) = 0x59010u;
	GameObjectType_state_machine(SetClearTimerActionType_VA) = 0xE2820u;
	GameObjectType_load(SetClearTimerActionType_VA) = 0xE28E0u;
	GameObjectType_collect(SetClearTimerActionType_VA) = 0x39C00u;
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
void CompleteObjectiveActionFinishObjective(uint32_t ebx, uint32_t ebp, uint32_t action)
{
	uint32_t zero = 0;
	uint32_t check_failure = 0, delay_ms = 0, eax = 0, ecx = 0, finished = 0, ignored = 0, level = 0, objective = 0, portrait = 0, show_time = 0, sound_handle = 0, sound_name = 0, succeeded = 0, text = 0, urgent = 0;

	if (Action_done(action) != 0u)
		return;
	succeeded = CompleteObjectiveAction_succeeded(action);
	objective = CompleteObjectiveAction_objective(action);
	ObjectiveEntrySetOnce(objective, succeeded, &eax, &ecx);
	if (eax == 0u)
	{
		MEM32(action + 0x40u) = 1u;
		return;
	}
	if (CompleteObjectiveAction_failed(action) != 0u)
	{
		eax = 0u;
		if (CompleteObjectiveAction_pause_game(action) != 0u)
			eax = 0x64u;
		sound_name = action + 0x68u;
		portrait = CompleteObjectiveAction_portrait(action);
		urgent = eax;
		show_time = 0x2EE0u;
		text = CompleteObjectiveAction_text(action);
		MissionMessageShow(text, show_time, urgent, portrait, sound_name);
		ecx = CompleteObjectiveActionSound;
		sound_handle = ecx;
		SoundSlotPlayObject(sound_handle, &ignored, &ecx);
	}
	if (CompleteObjectiveAction_pause_game(action) != 0u)
	{
		zero = CompleteObjectiveAction_succeeded(action) == 0u;
		delay_ms = 0xFFFFFFFFu;
		check_failure = zero;
		MissionEndStart(check_failure, delay_ms, &ignored, &ecx, &ebx, &ebp, &action);
	}
	eax = MEM32(action + 0x60u);
	if (eax == 0u)
	{
		MEM32(action + 0x40u) = 1u;
		return;
	}
	MissionCompleted = eax;
	MissionTime = TimedEventsTime;
	eax = LevelGetCurrent();
	level = eax;
	finished = 1u;
	LevelSetFinished(level, finished);
	eax = LevelGetCurrent();
	level = eax;
	finished = 1u;
	SavedGameSetLevelFinished(level, finished);
	MEM32(action + 0x40u) = 1u;
}

/* Builds the success/fail message for a CompleteObjectiveAction: picks SuccessText_VA or FailText_VA by
   MEM32(esi+0x58), fetches the string number at esi+0x64 via StringTableGet and vcStringManagerGetText,
   and crt_sprintf's it with the value at esi+0x50 into text. */
void CompleteObjectiveActionFormatText(uint32_t action, uint32_t text)
{
	uint32_t arg4 = 0, arg5 = 0, buffer = 0, complete_objective_action = 0, eax = 0, edi = 0, edx = 0, format = 0, ignored = 0, ignored_2 = 0, manager = 0, number = 0, objective = 0;
	uint32_t stack = 0, saved_text = 0;

	saved_text = text;
	edi = SuccessText_VA;
	if (CompleteObjectiveAction_succeeded(action) == 0u)
		edi = FailText_VA;
	stack = CompleteObjectiveAction_text(action);
	eax = StringTableGet();
	manager = eax;
	number = stack;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	edx = saved_text;
	arg5 = eax;
	arg4 = edi;
	objective = CompleteObjectiveAction_objective(action);
	complete_objective_action = action;
	format = CompleteObjectiveActionFormat_VA;
	buffer = edx;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000E2B57u, 6, buffer, format, complete_objective_action, objective, arg4, arg5);
}

/* The CompleteObjectiveAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CompleteObjectiveAction_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t complete_objective_action = 0, complete_objective_action_2 = 0, eax = 0, entry_2 = 0, game_object_message = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, portrait = 0, text = 0;

	entry_2 = entry;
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
	if (id == 0xFFF9u)
	{
		complete_objective_action = object;
		entry = entry_2;
		CompleteObjectiveActionInit(complete_objective_action, entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		complete_objective_action_2 = object;
		CompleteObjectiveActionFinishObjective(ebx, ebp, complete_objective_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x232Au)
	{
		complete_objective_action_2 = object;
		text = data;
		CompleteObjectiveActionFormatText(complete_objective_action_2, text);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	portrait = CompleteObjectiveAction_portrait(object);
	x86_call(vcObjectRelease_entry, 0x000E2C23u, 1, portrait);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = 1u;
	return eax;
}

/* Reads an object of the CompleteObjectiveAction type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t CompleteObjectiveAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, buffer = 0, bytes = 0, eax = 0, ebx = 0, edx = 0, esi = 0, file_2 = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, name = 0, object_handle = 0, text = 0, text_2 = 0, to = 0, type_2 = 0, version_2 = 0;
	uint32_t saved_ebx = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	g_esp = g_esp - 0x90u;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	ebx = eax;
	saved_ebx = ebx;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x90u;
		return eax;
	}
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2CABu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2CB5u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x58u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2CBFu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x5Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E2CC9u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 >= 1)
	{
		to = esi + 0x64u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E2D7Du, 2, file, to);
		ignored_2 = g_edx;
	}
	else
	{
		bytes = 0x80u;
		to = g_esp + 0x10u;
		file = file_2;
		x86_call(vcFileReadBytes_entry, 0x000E2CE5u, 3, file, to, bytes);
		eax = g_esp + 0x10u;
		edx = eax + 1u;
		do
		{
			ecx = MEM8(eax);
			eax++;
		} while (ecx != 0u);
		if (eax != edx)
		{
			eax = StringTableGet();
			ebx = eax;
			text = g_esp + 0x10u;
			object_handle = ebx;
			eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
			if (eax == 0xFFFFFFFFu)
			{
				do
				{
					x86_call(vcRandom_entry, 0x000E2D2Bu, 0);
					eax = g_eax;
					ignored = g_ecx;
					arg2 = x86_urem64(0u, eax, 0x186A0u);
					edx = g_esp;
					format = ActionTextIdFormat_VA;
					buffer = edx;
					g_edx = edx;
					x86_call(crt_sprintf, 0x000E2D44u, 3, buffer, format, arg2);
					name = g_esp;
					object_handle = ebx;
					eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
				} while (eax != 0xFFFFFFFFu);
				text_2 = g_esp + 0x10u;
				name = g_esp;
				object_handle = ebx;
				ObjectAddString(object_handle, name, text_2, &eax, &ignored_2);
				ebx = saved_ebx;
				MEM32(esi + 0x64u) = eax;
			}
			else
			{
				ebx = saved_ebx;
				MEM32(esi + 0x64u) = eax;
			}
		}
	}
	if ((int32_t)version_2 <= 1)
		MEM32(esi + 0x60u) = 0u;
	else
	{
		to = esi + 0x60u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E2D8Fu, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)version_2 > 2)
	{
		bytes = 0x104u;
		to = esi + 0x68u;
		file = file_2;
		x86_call(vcFileReadBytes_entry, 0x000E2DAFu, 3, file, to, bytes);
		file = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x000E2DB5u, 1, file);
		MEM32(esi + 0x16Cu) = eax;
	}
	if ((int32_t)version_2 >= 4)
	{
		to = esi + 0x170u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E2DD0u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = ebx;
	g_esp = g_esp + 0x90u;
	return eax;
}

/* The CompleteObjectiveAction type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CompleteObjectiveAction_Startup(void)
{
	uint32_t eax = 0, snd_name = 0;

	snd_name = LoadSaveCompleteSWavText_VA;
	eax = ObjectCreateFromDefinition(snd_name);
	CompleteObjectiveActionSound = eax;
	return eax;
}

/* The CompleteObjectiveAction type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CompleteObjectiveAction_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	eax = CompleteObjectiveActionSound;
	saved_eax = eax;
	handle = saved_eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E2E0Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* Registers the CompleteObjectiveAction type (Action 7), named "Complete Objective": fills its
   GameObjectType and stores it in its family. */
void CompleteObjectiveAction_Register(uint32_t family)
{
	GameObjectType_size(CompleteObjectiveActionType_VA) = 0x174u;
	GameObjectType_startup(CompleteObjectiveActionType_VA) = 0xE2DE0u;
	GameObjectType_shutdown(CompleteObjectiveActionType_VA) = 0xE2E00u;
	GameObjectType_state_machine(CompleteObjectiveActionType_VA) = 0xE2B60u;
	GameObjectType_load(CompleteObjectiveActionType_VA) = 0xE2C40u;
	GameObjectType_collect(CompleteObjectiveActionType_VA) = 0x39C00u;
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
	uint32_t announce = 0, detail_text = 0, eax = 0, flag = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, objective = 0, portrait = 0, portrait_2 = 0, post_objective_action = 0, post_objective_action_2 = 0, sound_name = 0, text = 0;

	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		post_objective_action = object;
		PostObjectiveActionInit(post_objective_action, entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		post_objective_action_2 = object;
		if (Action_done(post_objective_action_2) != 0u)
		{
			eax = 1u;
			return eax;
		}
		sound_name = post_objective_action_2 + 0x64u;
		portrait_2 = PostObjectiveAction_portrait(post_objective_action_2);
		flag = PostObjectiveAction_flag(post_objective_action_2);
		announce = PostObjectiveAction_announce(post_objective_action_2);
		detail_text = PostObjectiveAction_detail_text(post_objective_action_2);
		text = PostObjectiveAction_text(post_objective_action_2);
		objective = PostObjectiveAction_objective(post_objective_action_2);
		ObjectiveEntrySet(objective, text, detail_text, announce, flag, portrait_2, sound_name);
		Action_done(post_objective_action_2) = 1u;
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	portrait = PostObjectiveAction_portrait(object);
	x86_call(vcObjectRelease_entry, 0x000E2F9Cu, 1, portrait);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = 1u;
	return eax;
}

/* Reads an object of the PostObjectiveAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PostObjectiveAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, buffer = 0, bytes = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, name = 0, object_handle = 0, text = 0, text_2 = 0, to = 0, type_2 = 0, version_2 = 0;
	uint32_t saved_esi = 0;

	type_2 = type;
	version_2 = version;
	edi = file;
	load_type = type_2;
	load_file = edi;
	g_esp = g_esp - 0x90u;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	esi = eax;
	saved_esi = esi;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x90u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	to = ebx + 0x50u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000E301Bu, 2, file, to);
	ignored_2 = g_edx;
	to = ebx + 0x5Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000E3025u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 < 3)
	{
		eax = StringTableGet();
		bytes = 0x80u;
		to = g_esp + 0x10u;
		file = edi;
		esi = eax;
		x86_call(vcFileReadBytes_entry, 0x000E3048u, 3, file, to, bytes);
		eax = g_esp + 0x10u;
		edx = eax + 1u;
		do
		{
			ecx = MEM8(eax);
			eax++;
		} while (ecx != 0u);
		if (eax != edx)
		{
			text = g_esp + 0x10u;
			object_handle = esi;
			eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
			if (eax == 0xFFFFFFFFu)
			{
				do
				{
					x86_call(vcRandom_entry, 0x000E3079u, 0);
					eax = g_eax;
					ignored = g_ecx;
					arg2 = x86_urem64(0u, eax, 0x186A0u);
					edx = g_esp;
					format = ActionTextIdFormat_VA;
					buffer = edx;
					g_edx = edx;
					x86_call(crt_sprintf, 0x000E3092u, 3, buffer, format, arg2);
					name = g_esp;
					object_handle = esi;
					eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
				} while (eax != 0xFFFFFFFFu);
				text_2 = g_esp + 0x10u;
				name = g_esp;
				object_handle = esi;
				ObjectAddString(object_handle, name, text_2, &eax, &ignored_2);
			}
			MEM32(ebx + 0x54u) = eax;
		}
		if ((int32_t)version_2 >= 1)
		{
			bytes = 0x80u;
			to = g_esp + 0x10u;
			file = edi;
			x86_call(vcFileReadBytes_entry, 0x000E30D4u, 3, file, to, bytes);
			eax = g_esp + 0x10u;
			edx = eax + 1u;
			do
			{
				ecx = MEM8(eax);
				eax++;
			} while (ecx != 0u);
			if (eax != edx)
			{
				text = g_esp + 0x10u;
				object_handle = esi;
				eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
				if (eax == 0xFFFFFFFFu)
				{
					do
					{
						x86_call(vcRandom_entry, 0x000E3107u, 0);
						eax = g_eax;
						ignored = g_ecx;
						arg2 = x86_urem64(0u, eax, 0x186A0u);
						edx = g_esp;
						format = ActionTextIdFormat_VA;
						buffer = edx;
						g_edx = edx;
						x86_call(crt_sprintf, 0x000E3120u, 3, buffer, format, arg2);
						name = g_esp;
						object_handle = esi;
						eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
					} while (eax != 0xFFFFFFFFu);
					text_2 = g_esp + 0x10u;
					name = g_esp;
					object_handle = esi;
					ObjectAddString(object_handle, name, text_2, &eax, &ignored_2);
				}
				MEM32(ebx + 0x58u) = eax;
			}
		}
		esi = saved_esi;
	}
	if ((int32_t)version_2 >= 2)
	{
		to = ebx + 0x60u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x000E315Cu, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)version_2 >= 3)
	{
		to = ebx + 0x54u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x000E316Eu, 2, file, to);
		ignored_2 = g_edx;
		to = ebx + 0x58u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x000E3178u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)version_2 >= 4)
	{
		bytes = 0x104u;
		to = ebx + 0x64u;
		file = edi;
		x86_call(vcFileReadBytes_entry, 0x000E318Fu, 3, file, to, bytes);
		file = edi;
		eax = x86_call(vcObjectLoad_entry, 0x000E3195u, 1, file);
		MEM32(ebx + 0x168u) = eax;
	}
	if ((int32_t)version_2 >= 5)
	{
		to = ebx + 0x16Cu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x000E31B0u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi;
	g_esp = g_esp + 0x90u;
	return eax;
}

/* Registers the PostObjectiveAction type (Action 6), named "Post Objective": fills its GameObjectType
   and stores it in its family. */
void PostObjectiveAction_Register(uint32_t family)
{
	GameObjectType_size(PostObjectiveActionType_VA) = 0x170u;
	GameObjectType_startup(PostObjectiveActionType_VA) = 0x59010u;
	GameObjectType_shutdown(PostObjectiveActionType_VA) = 0x59010u;
	GameObjectType_state_machine(PostObjectiveActionType_VA) = 0xE2EE0u;
	GameObjectType_load(PostObjectiveActionType_VA) = 0xE2FB0u;
	GameObjectType_collect(PostObjectiveActionType_VA) = 0x39C00u;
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

/* sends message 0xF001 to the object from the action's handle with the action's damage value and the
   object's position via GameObjectSendMessage. */
void ApplyDamageActionSendDamage(uint32_t action, uint32_t action_handle)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0, sender = 0, target = 0, target_2 = 0;
	uint32_t saved_action_handle = 0;
	double f0 = 0;

	g_esp = g_esp - 0x28u;
	saved_action_handle = action_handle;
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
			node_handle = target;
			GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
			node_2 = node;
		}
		else
			node_2 = GameObjectLastObject;
		if (node_2 != 0u)
		{
			f0 = (double)(int32_t)ApplyDamageAction_damage(action);
			x86_rep_stos32(g_esp, 0u, 0xAu);
			MEMF(g_esp + 8u) = (float)f0;
			MEM32(g_esp) = 0u;
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x10u) = Node_position_BITS(node_2)[0];
			data_size = 0x28u;
			MEM32(g_esp + 0x14u) = Node_position_BITS(node_2)[1];
			target_2 = Action_target(action);
			data = g_esp;
			MEM32(g_esp + 0x18u) = Node_position_BITS(node_2)[2];
			node_handle_2 = target_2;
			sender = saved_action_handle;
			message_id = 0xF001u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, node_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &action);
		}
		MEM32(action + 0x40u) = 1u;
	}
	g_esp = g_esp + 0x28u;
}

/* The ApplyDamageAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ApplyDamageAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, action_handle_2 = 0, apply_damage_action = 0, apply_damage_action_2 = 0, apply_damage_action_3 = 0, arg3 = 0, buffer = 0, damage = 0, eax = 0, edx = 0, format = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, node = 0, node_handle = 0, target = 0;
	uint32_t saved_data = 0;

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
	if (id == 0xFFF9u)
	{
		apply_damage_action = object;
		game_object_entry_2 = game_object_entry;
		ApplyDamageActionInit(apply_damage_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		apply_damage_action_2 = object;
		action_handle_2 = handle;
		ApplyDamageActionSendDamage(apply_damage_action_2, action_handle_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0x232Au)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	apply_damage_action_2 = object;
	target = Action_target(apply_damage_action_2);
	if (target == 0u)
		eax = NotAssignedText_VA;
	else
	{
		node_handle = target;
		NodeFormatNameAndIndex(node_handle, &eax, &ignored);
	}
	edx = saved_data;
	damage = ApplyDamageAction_damage(apply_damage_action_2);
	arg3 = eax;
	apply_damage_action_3 = apply_damage_action_2;
	format = ApplyDamageActionFormat_VA;
	buffer = edx;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000E33ECu, 5, buffer, format, apply_damage_action_3, arg3, damage);
	eax = 1u;
	return eax;
}

/* Registers the ApplyDamageAction type (Action 5), named "Apply Damage": fills its GameObjectType and
   stores it in its family. */
void ApplyDamageAction_Register(uint32_t family)
{
	GameObjectType_version(ApplyDamageActionType_VA) = 0u;
	GameObjectType_flags(ApplyDamageActionType_VA) = 0u;
	GameObjectType_size(ApplyDamageActionType_VA) = 0x54u;
	GameObjectType_startup(ApplyDamageActionType_VA) = 0x59010u;
	GameObjectType_shutdown(ApplyDamageActionType_VA) = 0x59010u;
	GameObjectType_state_machine(ApplyDamageActionType_VA) = 0xE3310u;
	GameObjectType_load(ApplyDamageActionType_VA) = 0xE0E80u;
	GameObjectType_collect(ApplyDamageActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[5] = ApplyDamageActionType_VA;
}

/* Initializes an OrientSpawnAction: copies the vtable words from 0x1A60F0, clears its fields, sets +0x50
   to 0 and +0x54 to 2000.0f, and sets entry+0x18 to -1. */
void OrientSpawnActionInit(uint32_t action, uint32_t entry)
{
	Action_target(action) = 0u;
	Action_second_target(action) = 0u;
	Action_done(action) = 0u;
	OrientSpawnAction_heading_BITS(action) = 0u;
	OrientSpawnAction_distance_BITS(action) = 0x44FA0000u;
	GameObjectEntry_timer(entry) = -1;
	MEM32(Action_name_VA(action)) = MEM32(OrientSpawnActionNameText_VA);
	MEM32(Action_name_VA(action) + 0x4u) = MEM32(OrientSpawnActionNameText_VA + 0x4u);
	MEM32(Action_name_VA(action) + 0x8u) = MEM32(OrientSpawnActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(action) + 0xCu) = MEM8(OrientSpawnActionNameText_VA + 0xCu);
}

/* Reads an object of the OrientSpawnAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t OrientSpawnAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, load_type = 0, node_handle = 0, to = 0, type_2 = 0, version_2 = 0;

	type_2 = type;
	version_2 = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	g_esp = g_esp - 0xCu;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	ebp = eax;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (version_2 == 1u)
	{
		count = version_2;
		buffer = g_esp;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
		to = esi + 0x54u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E3526u, 2, file, to);
		ignored_2 = g_edx;
		MEM32(esi + 0x50u) = 0u;
		esi = MEM32(esi + 0x48u);
		if (esi != 0u)
		{
			node_handle = esi;
			eax = NodeGetOwnPart(node_handle);
			MEM32(eax + 0x3CCu) = 0u;
		}
		eax = ebp;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if ((int32_t)version_2 <= 1)
	{
		esi = MEM32(esi + 0x48u);
		if (esi != 0u)
		{
			node_handle = esi;
			eax = NodeGetOwnPart(node_handle);
			MEM32(eax + 0x3CCu) = 0u;
		}
		eax = ebp;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	to = esi + 0x50u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E353Eu, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x54u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000E3548u, 2, file, to);
	ignored_2 = g_edx;
	esi = MEM32(esi + 0x48u);
	if (esi != 0u)
	{
		node_handle = esi;
		eax = NodeGetOwnPart(node_handle);
		MEM32(eax + 0x3CCu) = 0u;
	}
	eax = ebp;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Spawns the object at edi+0x48 via OrientSpawnActionOffsetSpawnPositions at a position taken from the
   target of Players(0), transformed with MatrixGetHeadingPitchRoll/MatrixSetEulerAngles, raised by
   edi+0x50 and clamped to LevelBoundsMax/LevelBoundsMin, then marks edi+0x40 done. */
void OrientSpawnActionSpawn(uint32_t ebx, uint32_t edi)
{
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, new_position = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, points = 0, roll = 0, state = 0, target = 0, vector = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	if (Action_done(edi) != 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	target = Action_target(edi);
	eax = NodeGetOwnPart(target);
	MEM32(g_esp + 0x24u) = Entity_orientation_BITS(entity_2)[0];
	MEM32(g_esp + 0x28u) = Entity_orientation_BITS(entity_2)[1];
	ebp = eax;
	MEM32(g_esp + 0x2Cu) = Entity_orientation_BITS(entity_2)[2];
	MEM32(g_esp + 0x30u) = Entity_orientation_BITS(entity_2)[3];
	MEM32(g_esp + 0x34u) = Entity_orientation_BITS(entity_2)[4];
	MEM32(g_esp + 0x38u) = Entity_orientation_BITS(entity_2)[5];
	MEM32(g_esp + 0x3Cu) = Entity_orientation_BITS(entity_2)[6];
	MEM32(g_esp + 0x40u) = Entity_orientation_BITS(entity_2)[7];
	roll = g_esp + 0x20u;
	MEM32(g_esp + 0x44u) = Entity_orientation_BITS(entity_2)[8];
	pitch = g_esp + 0x1Cu;
	heading = g_esp + 0x18u;
	matrix = g_esp + 0x24u;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	roll = MEM32(g_esp + 0x20u);
	pitch = MEM32(g_esp + 0x1Cu);
	heading = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x18u) + (double)OrientSpawnAction_heading(edi)));
	out = g_esp + 0x24u;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	eax = MEM32(g_esp + 0x38u);
	ecx = MEM32(g_esp + 0x44u);
	MEM32(g_esp + 0xCu) = MEM32(g_esp + 0x2Cu);
	vector = g_esp + 0xCu;
	MEM32(g_esp + 0x10u) = eax;
	MEM32(g_esp + 0x14u) = ecx;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	stack_54 = OrientSpawnAction_distance_BITS(edi);
	stack_4C = g_esp + 0xCu;
	stack = g_esp + 0xCu;
	ebx_2 = stack_4C;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * x87_float(stack_54));
	t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * x87_float(stack_54));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * x87_float(stack_54));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp + 0xCu;
	stack_54 = entity_2 + 8u;
	stack_4C = g_esp;
	ebx_2 = stack_54;
	ecx = stack;
	eax = stack_4C;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round((double)LevelBoundsMax(0) - 1e+02);
	if (f0 < FLOAT_AT(g_esp))
		MEMF(g_esp) = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(0) + 1e+02);
	if (f0 > FLOAT_AT(g_esp))
		MEMF(g_esp) = (float)f0;
	f0 = x87_round((double)LevelBoundsMax(1) - 1e+02);
	if (f0 < FLOAT_AT(g_esp + 4u))
		MEMF(g_esp + 4u) = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(1) + 1e+02);
	if (f0 > FLOAT_AT(g_esp + 4u))
		MEMF(g_esp + 4u) = (float)f0;
	f0 = x87_round((double)LevelBoundsMax(2) - 1e+02);
	if (f0 < FLOAT_AT(g_esp + 8u))
		MEMF(g_esp + 8u) = (float)f0;
	f0 = x87_round((double)LevelBoundsMin(2) + 1e+02);
	if (f0 > FLOAT_AT(g_esp + 8u))
		MEMF(g_esp + 8u) = (float)f0;
	new_position = g_esp;
	points = ebp;
	target = Action_target(edi);
	OrientSpawnActionOffsetSpawnPositions(target, points, new_position);
	ebx_2 = 1u;
	MEM32(ebp + 0x3CCu) = 1u;
	target = Action_target(edi);
	eax = NodeGetState(target);
	esi = eax;
	if (esi != 0u)
	{
		state = ebx_2;
		target = Action_target(edi);
		GameObjectSendSetOrToggleState(target, state, &ignored_3, &esi);
	}
	target = Action_target(edi);
	SpawnGroupNodeUpdate(target);
	if (esi != 0u)
	{
		state = 2u;
		target = Action_target(edi);
		GameObjectSendSetOrToggleState(target, state, &ignored_3, &esi);
	}
	MEM32(ebp + 0x3CCu) = 0u;
	Action_done(edi) = ebx_2;
	g_esp = g_esp + 0x48u;
}

/* The OrientSpawnAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t OrientSpawnAction_StateMachine(uint32_t ebx, uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t eax = 0, entry_2 = 0, game_object_message = 0, id = 0, orient_spawn_action = 0, orient_spawn_action_2 = 0;

	entry_2 = entry;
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
	if (id == 0xFFF9u)
	{
		orient_spawn_action = object;
		entry = entry_2;
		OrientSpawnActionInit(orient_spawn_action, entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		orient_spawn_action_2 = object;
		OrientSpawnActionSpawn(ebx, orient_spawn_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Registers the OrientSpawnAction type (Action 4), named "Orient Spawn": fills its GameObjectType and
   stores it in its family. */
void OrientSpawnAction_Register(uint32_t family)
{
	GameObjectType_size(OrientSpawnActionType_VA) = 0x58u;
	GameObjectType_startup(OrientSpawnActionType_VA) = 0x59010u;
	GameObjectType_shutdown(OrientSpawnActionType_VA) = 0x59010u;
	GameObjectType_state_machine(OrientSpawnActionType_VA) = 0xE3810u;
	GameObjectType_load(OrientSpawnActionType_VA) = 0xE34C0u;
	GameObjectType_collect(OrientSpawnActionType_VA) = 0x39C00u;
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

/* Swaps a tutorial text for its Xbox version (0x531 "IDS_006B" for 0x7BB "IDS_006B_XBOX", from a table
   of 12 groups of four) and the sound it plays for 10SecSilence_mono.wav. */
void LogTextActionUseXboxText(uint32_t ebx, uint32_t voice)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, voice_2 = 0;

	esi = 0xFFFFFFFFu;
	eax = 0x531u;
	edi = MEM32(ebx);
	g_esp = g_esp - 0xD0u;
	MEM32(g_esp) = 0x531u;
	MEM32(g_esp + 4u) = 0x7B9u;
	MEM32(g_esp + 8u) = 0x7BBu;
	MEM32(g_esp + 0xCu) = 0x7BAu;
	MEM32(g_esp + 0x10u) = 0x53Du;
	MEM32(g_esp + 0x14u) = 0x7BCu;
	MEM32(g_esp + 0x18u) = 0x7BEu;
	MEM32(g_esp + 0x1Cu) = 0x7BDu;
	MEM32(g_esp + 0x20u) = 0x544u;
	MEM32(g_esp + 0x24u) = 0x7BFu;
	MEM32(g_esp + 0x28u) = 0x7C1u;
	MEM32(g_esp + 0x2Cu) = 0x7C0u;
	MEM32(g_esp + 0x30u) = 0x545u;
	MEM32(g_esp + 0x34u) = 0x7C2u;
	MEM32(g_esp + 0x38u) = 0x7C4u;
	MEM32(g_esp + 0x3Cu) = 0x7C3u;
	MEM32(g_esp + 0x40u) = 0x546u;
	MEM32(g_esp + 0x44u) = 0x7C5u;
	MEM32(g_esp + 0x48u) = 0x7C7u;
	MEM32(g_esp + 0x4Cu) = 0x7C6u;
	MEM32(g_esp + 0x50u) = 0x54Bu;
	MEM32(g_esp + 0x54u) = 0x7C8u;
	MEM32(g_esp + 0x58u) = 0x7CAu;
	MEM32(g_esp + 0x5Cu) = 0x7C9u;
	MEM32(g_esp + 0x60u) = 0x54Cu;
	MEM32(g_esp + 0x64u) = 0x7CBu;
	MEM32(g_esp + 0x68u) = 0x7CDu;
	MEM32(g_esp + 0x6Cu) = 0x7CCu;
	MEM32(g_esp + 0x70u) = 0x55Du;
	MEM32(g_esp + 0x74u) = 0x7CEu;
	MEM32(g_esp + 0x78u) = 0x7D0u;
	MEM32(g_esp + 0x7Cu) = 0x7CFu;
	MEM32(g_esp + 0x80u) = 0x562u;
	MEM32(g_esp + 0x84u) = 0x7D1u;
	MEM32(g_esp + 0x88u) = 0x7D3u;
	MEM32(g_esp + 0x8Cu) = 0x7D2u;
	MEM32(g_esp + 0x90u) = 0x563u;
	MEM32(g_esp + 0x94u) = 0x7DAu;
	MEM32(g_esp + 0x98u) = 0x7DCu;
	MEM32(g_esp + 0x9Cu) = 0x7DBu;
	MEM32(g_esp + 0xA0u) = 0x564u;
	MEM32(g_esp + 0xA4u) = 0x7D4u;
	MEM32(g_esp + 0xA8u) = 0x7D6u;
	MEM32(g_esp + 0xACu) = 0x7D5u;
	MEM32(g_esp + 0xB0u) = 0x567u;
	MEM32(g_esp + 0xB4u) = 0x7D7u;
	MEM32(g_esp + 0xB8u) = 0x7D9u;
	MEM32(g_esp + 0xBCu) = 0x7D8u;
	MEM32(g_esp + 0xC0u) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xC4u) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xC8u) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xCCu) = 0xFFFFFFFFu;
	edx = 0u;
	ecx = g_esp;
	while (eax != edi)
	{
		eax = MEM32(ecx + 0x10u);
		edx++;
		ecx += 0x10u;
		if (eax == esi)
		{
			g_esp = g_esp + 0xD0u;
			return;
		}
	}
	voice_2 = voice;
	MEM32(ebx) = MEM32(g_esp + 8u + (edx << 4));
	x86_rep_movs32(voice_2, 0x18F44Cu, 5u);
	MEM16(voice_2 + 0x14u) = MEM16(0x18F460u);
	g_esp = g_esp + 0xD0u;
}

/* The LogTextAction's act: unless it has been done, swaps the text for its Xbox version
   (LogTextActionUseXboxText) and shows it as a message of the mission (MissionMessageShow). */
void LogTextActionApply(uint32_t esi)
{
	uint32_t ebx = 0, edi = 0, portrait = 0, show_time = 0, sound_name = 0, text = 0, urgent = 0, voice = 0;

	if (Action_done(esi) == 0u)
	{
		edi = esi + 0x54u;
		ebx = esi + 0x50u;
		voice = edi;
		LogTextActionUseXboxText(ebx, voice);
		ebx = MEM32(ebx);
		if (ebx != 0xFFFFFFFFu)
		{
			sound_name = edi;
			portrait = LogTextAction_portrait(esi);
			urgent = 0u;
			show_time = MEM32(esi + 0x15Cu);
			text = ebx;
			MissionMessageShow(text, show_time, urgent, portrait, sound_name);
		}
	}
}

/* The LogTextAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LogTextAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message)
{
	uint32_t eax = 0, entry_2 = 0, game_object_message = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, log_text_action = 0, log_text_action_2 = 0, portrait = 0;

	entry_2 = entry;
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
	if (id == 0xFFF9u)
	{
		log_text_action = object;
		entry = entry_2;
		LogTextActionInit(log_text_action, entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		log_text_action_2 = object;
		LogTextActionApply(log_text_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	log_text_action_2 = object;
	portrait = LogTextAction_portrait(log_text_action_2);
	x86_call(vcObjectRelease_entry, 0x000E3C6Cu, 1, portrait);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	LogTextAction_portrait(log_text_action_2) = 0u;
	eax = 1u;
	return eax;
}

/* Reads an object of the LogTextAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LogTextAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, buffer = 0, bytes = 0, eax = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, name = 0, object_handle = 0, text = 0, text_2 = 0, to = 0, type_2 = 0, version_2 = 0;
	uint32_t saved_esi = 0;

	type_2 = type;
	file_2 = file;
	version_2 = version;
	load_type = type_2;
	load_file = file_2;
	g_esp = g_esp - 0x110u;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	esi = eax;
	saved_esi = esi;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x110u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if ((int32_t)version_2 >= 1)
	{
		to = edi + 0x50u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E3DA7u, 2, file, to);
		ignored_2 = g_edx;
		if ((int32_t)version_2 > 1)
		{
			bytes = 0x104u;
			to = edi + 0x54u;
			file = file_2;
			x86_call(vcFileReadBytes_entry, 0x000E3DBEu, 3, file, to, bytes);
			file = file_2;
			eax = x86_call(vcObjectLoad_entry, 0x000E3DC4u, 1, file);
			MEM32(edi + 0x158u) = eax;
		}
	}
	else
	{
		bytes = 0x100u;
		to = g_esp + 0x10u;
		file = file_2;
		x86_call(vcFileReadBytes_entry, 0x000E3D0Au, 3, file, to, bytes);
		eax = g_esp + 0x10u;
		edx = eax + 1u;
		do
		{
			ecx = MEM8(eax);
			eax++;
		} while (ecx != 0u);
		if (eax == edx)
		{
			if ((int32_t)version_2 >= 3)
			{
				to = edi + 0x15Cu;
				file = file_2;
				x86_call(vcFileReadU32_entry, 0x000E3DDFu, 2, file, to);
				ignored_2 = g_edx;
			}
			eax = esi;
			g_esp = g_esp + 0x110u;
			return eax;
		}
		eax = StringTableGet();
		esi = eax;
		text = g_esp + 0x10u;
		object_handle = esi;
		eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
		if (eax != 0xFFFFFFFFu)
		{
			esi = saved_esi;
			MEM32(edi + 0x50u) = eax;
			if ((int32_t)version_2 >= 3)
			{
				to = edi + 0x15Cu;
				file = file_2;
				x86_call(vcFileReadU32_entry, 0x000E3DDFu, 2, file, to);
				ignored_2 = g_edx;
			}
			eax = esi;
			g_esp = g_esp + 0x110u;
			return eax;
		}
		do
		{
			x86_call(vcRandom_entry, 0x000E3D55u, 0);
			eax = g_eax;
			ignored = g_ecx;
			arg2 = x86_urem64(0u, eax, 0x186A0u);
			edx = g_esp;
			format = ActionTextIdFormat_VA;
			buffer = edx;
			g_edx = edx;
			x86_call(crt_sprintf, 0x000E3D6Eu, 3, buffer, format, arg2);
			name = g_esp;
			object_handle = esi;
			eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
		} while (eax != 0xFFFFFFFFu);
		text_2 = g_esp + 0x10u;
		name = g_esp;
		object_handle = esi;
		ObjectAddString(object_handle, name, text_2, &eax, &ignored_2);
		esi = saved_esi;
		MEM32(edi + 0x50u) = eax;
	}
	if ((int32_t)version_2 >= 3)
	{
		to = edi + 0x15Cu;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E3DDFu, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi;
	g_esp = g_esp + 0x110u;
	return eax;
}

/* Registers the LogTextAction type (Action 3), named "Log Text": fills its GameObjectType and stores it
   in its family. */
void LogTextAction_Register(uint32_t family)
{
	GameObjectType_size(LogTextActionType_VA) = 0x160u;
	GameObjectType_startup(LogTextActionType_VA) = 0x59010u;
	GameObjectType_shutdown(LogTextActionType_VA) = 0x59010u;
	GameObjectType_state_machine(LogTextActionType_VA) = 0xE3BD0u;
	GameObjectType_load(LogTextActionType_VA) = 0xE3C90u;
	GameObjectType_collect(LogTextActionType_VA) = 0x39C00u;
	GameObjectType_version(LogTextActionType_VA) = 3u;
	GameObjectType_flags(LogTextActionType_VA) = 0u;
	GameObjectFamily_types(family)[3] = LogTextActionType_VA;
}

/* Initializes the action called from AIAssignPathAction_StateMachine: copies the constant template at
   0x1A610C into it, clears its state fields, sets field 0x58 to 0x64, and writes -1 into the second
   argument's field 0x18. */
void AIAssignPathAction_Init(uint32_t action, uint32_t entry)
{
	uint32_t ai_assign_path_action = 0, eax = 0, edx = 0, esi = 0;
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
	eax = action + 0x54u;
	esi = 5u;
	do
	{
		MEM32(eax - 4u) = edx;
		MEM32(eax) = edx;
		MEM32(eax + 4u) = edx;
		t1 = esi;
		esi = t1 - 1u;
		eax += 0xCu;
	} while (t1 != 1u);
	AIPathChoice_weight(AIAssignPathAction_choices(action, 0)) = 0x64;
	AIAssignPathAction_chosen(action) = edx;
	GameObjectEntry_timer(entry) = -1;
}

/* Picks a weighted random entry from the action's up-to-5 target table with vcRandom and assigns the
   corresponding game object as target via AIAssignPath, detaching its attachment with AILeavePath and
   entering object state 6 with AIStartActivity. */
void AIAssignPathActionAssignTarget(uint32_t esi)
{
	uint16_t flags = 0;
	uint32_t activity = 0, attach_flags = 0, chosen = 0, direction = 0, done = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, sign_out = 0, target = 0, target_node = 0;

	done = Action_done(esi);
	ebp = 0u;
	g_esp = g_esp - 0x18u;
	MEM32(g_esp) = 1u;
	if (done != 0u || Action_target(esi) == ebp)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	eax = esi + 0x58u;
	if ((uint32_t)AIPathChoice_weight(AIAssignPathAction_choices(esi, 0)) == 0x64u)
		AIAssignPathAction_chosen(esi) = ebp;
	else
	{
		ebx = 0u;
		edi = 0u;
		do
		{
			if (MEM32(eax - 8u) == ebp)
				break;
			ebx += MEM32(eax);
			MEM32(g_esp + 4u + edi * 4u) = ebx;
			eax += 0xCu;
			edi++;
		} while ((int32_t)edi < 5);
		if (edi == 1u || ebx == ebp)
			AIAssignPathAction_chosen(esi) = ebp;
		else
		{
			x86_call(vcRandom_entry, 0x000E3F15u, 0);
			eax = g_eax;
			ignored = g_ecx;
			edx = x86_urem64(0u, eax, ebx);
			eax = 0u;
			if ((int32_t)ebp < (int32_t)edi)
			{
				do
				{
					if ((int32_t)edx <= (int32_t)MEM32(g_esp + 4u + eax * 4u))
						break;
					eax++;
				} while ((int32_t)eax < (int32_t)edi);
			}
			AIAssignPathAction_chosen(esi) = eax;
		}
	}
	if (MEM32(esi + AIAssignPathAction_chosen(esi) * 3u * 4u + 0x50u) == ebp)
	{
		Action_done(esi) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	edi = Action_target(esi);
	if ((edi & 0x3F800u) == 0x800u)
	{
		node_handle = edi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		edi = eax;
	}
	if ((edi & 0x7C0000u) != 0x80000u)
	{
		target = Action_target(esi);
		if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x7800u)
		{
			g_esp = g_esp + 0x18u;
			return;
		}
		node_handle = target;
		eax = NodeGetOwnPart(node_handle);
		if (eax == ebp)
		{
			Action_done(esi) = 1u;
			g_esp = g_esp + 0x18u;
			return;
		}
		ebx = eax + 0x18u;
		do
		{
			if (MEM32(ebx + 0x194u) != 0u)
			{
				eax = MEM32(ebx);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (eax != 0u)
				{
					entity = eax;
					entity_ai = EntityGetAI(entity);
					entity_ai_2 = entity_ai;
					if (entity_ai_2 == 0u)
					{
						g_esp = g_esp + 0x18u;
						return;
					}
					sign_out = g_esp;
					flags = (uint16_t)MEM32(esi + (AIAssignPathAction_chosen(esi) + 7u) * 3u * 4u);
					AIAssignPathActionGetDirection(flags, sign_out);
					chosen = AIAssignPathAction_chosen(esi);
					ecx = MEM32(esi + chosen * 3u * 4u + 0x50u);
					if ((ecx & 0x3F800u) == 0x7000u)
					{
						attach_flags = MEM32(esi + (chosen * 3u + 0x15u) * 4u);
						direction = MEM32(g_esp);
						target_node = ecx;
						entity_ai_3 = entity_ai_2;
						AIAssignPath(entity_ai_3, target_node, direction, attach_flags);
					}
					if (MEM32(esi + AIAssignPathAction_chosen(esi) * 3u * 4u + 0x50u) == 0u && EntityAI_path(entity_ai_2) != 0u)
					{
						entity_ai_3 = entity_ai_2;
						AILeavePath(entity_ai_3);
					}
					activity = 6u;
					entity_ai_3 = entity_ai_2;
					AIStartActivity(entity_ai_3, activity);
				}
			}
			ebx += 4u;
			ebp++;
		} while ((int32_t)ebp < 0x64);
		Action_done(esi) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == ebp)
	{
		Action_done(esi) = 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	entity = eax;
	entity_ai = EntityGetAI(entity);
	entity_ai_2 = entity_ai;
	if (entity_ai_2 == ebp)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	sign_out = g_esp;
	flags = (uint16_t)MEM32(esi + (AIAssignPathAction_chosen(esi) + 7u) * 3u * 4u);
	AIAssignPathActionGetDirection(flags, sign_out);
	chosen = AIAssignPathAction_chosen(esi);
	ecx = MEM32(esi + chosen * 3u * 4u + 0x50u);
	if ((ecx & 0x3F800u) == 0x7000u)
	{
		attach_flags = MEM32(esi + (chosen * 3u + 0x15u) * 4u);
		direction = MEM32(g_esp);
		target_node = ecx;
		entity_ai_3 = entity_ai_2;
		AIAssignPath(entity_ai_3, target_node, direction, attach_flags);
	}
	if (MEM32(esi + AIAssignPathAction_chosen(esi) * 3u * 4u + 0x50u) == ebp && EntityAI_path(entity_ai_2) != ebp)
	{
		entity_ai_3 = entity_ai_2;
		AILeavePath(entity_ai_3);
	}
	activity = 6u;
	entity_ai_3 = entity_ai_2;
	AIStartActivity(entity_ai_3, activity);
	Action_done(esi) = 1u;
	g_esp = g_esp + 0x18u;
}

/* The AIAssignPathAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIAssignPathAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action_handle = 0, ai_assign_path_action = 0, ai_assign_path_action_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
	if (id == 0xFFF9u)
	{
		ai_assign_path_action = object;
		game_object_entry_2 = game_object_entry;
		AIAssignPathAction_Init(ai_assign_path_action, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		ai_assign_path_action_2 = object;
		AIAssignPathActionAssignTarget(ai_assign_path_action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u || id == 0xFFFAu)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Reads an object of the AIAssignPathAction type from a file (GameObjectLoad). Hands back its handle. */
uint32_t AIAssignPathAction_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, load_type = 0, to = 0, type_2 = 0;
	uint32_t saved_ebp = 0, saved_version = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	saved_version = version;
	type_2 = type;
	esi = version;
	file_2 = file;
	load_type = type_2;
	load_file = file_2;
	eax = AIEnabledAction_Load(type_2, load_file, load_type);
	ebp = eax;
	saved_ebp = ebp;
	if (ebp == 0u)
		return eax;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if ((int32_t)esi >= 1)
	{
		file = file_2;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(ebx + 0x50u) = eax;
		esi = ebx + 0x5Cu;
		ebp = 4u;
		do
		{
			if ((int32_t)saved_version <= 3)
				eax = 0u;
			else
			{
				file = file_2;
				GameObjectLoad(file, &eax, &ignored_2);
			}
			MEM32(esi) = eax;
			esi += 0xCu;
			t1 = ebp;
			ebp = t1 - 1u;
		} while (t1 != 1u);
		esi = saved_version;
		ebp = saved_ebp;
	}
	if ((int32_t)esi > 2)
	{
		to = ebx + 0x54u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E42B7u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)esi <= 3)
	{
		MEM32(ebx + 0x58u) = 0x64u;
		eax = ebx + 0x64u;
		ecx = 4u;
		do
		{
			MEM32(eax) = 0u;
			eax += 0xCu;
			t2 = ecx;
			ecx = t2 - 1u;
		} while (t2 != 1u);
		eax = ebp;
		return eax;
	}
	esi = ebx + 0x60u;
	ebp = 4u;
	do
	{
		to = esi;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E42CEu, 2, file, to);
		ignored_2 = g_edx;
		esi += 0xCu;
		t3 = ebp;
		ebp = t3 - 1u;
	} while (t3 != 1u);
	esi = ebx + 0x58u;
	ebx = 5u;
	do
	{
		to = esi;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x000E42E7u, 2, file, to);
		ignored_2 = g_edx;
		esi += 0xCu;
		t4 = ebx;
		ebx = t4 - 1u;
	} while (t4 != 1u);
	eax = saved_ebp;
	return eax;
}

/* Registers the AIAssignPathAction type (Action 2), named "AI Assign Path": fills its GameObjectType and
   stores it in its family. */
void AIAssignPathAction_Register(uint32_t family)
{
	GameObjectType_size(AIAssignPathActionType_VA) = 0x90u;
	GameObjectType_startup(AIAssignPathActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AIAssignPathActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AIAssignPathActionType_VA) = 0xE4170u;
	GameObjectType_load(AIAssignPathActionType_VA) = 0xE4220u;
	GameObjectType_collect(AIAssignPathActionType_VA) = 0x39C00u;
	GameObjectType_version(AIAssignPathActionType_VA) = 4u;
	GameObjectType_flags(AIAssignPathActionType_VA) = 0u;
	GameObjectFamily_types(family)[2] = AIAssignPathActionType_VA;
}

/* Resolves the game object the state references (a path or a single handle) with
   NodeGetOwnPart/GameObjectFromHandle and toggles the enabled flag of it and, for a path, each of its
   up-to-100 objects with EntitySetAIEnabled. */
uint32_t AIEnabledActionToggleObjectsEnabled(uint32_t action)
{
	uint32_t eax = 0, ebp = 0, edi = 0, enabled = 0, entity = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0;

	entity_ai = Action_done(action);
	if (entity_ai != 0u)
		return entity_ai;
	entity_ai = Action_second_target(action);
	if (entity_ai == 0u)
		return entity_ai;
	if ((entity_ai & 0x7C0000u) != 0x80000u)
	{
		entity_ai = Action_target(action);
		if ((entity_ai & 0x7C0000u) != 0x2C0000u || (entity_ai & 0x3F800u) != 0x7800u)
			return entity_ai;
		node_handle = entity_ai;
		entity_ai = NodeGetOwnPart(node_handle);
		if (entity_ai == 0u)
		{
			Action_done(action) = 1u;
			return entity_ai;
		}
		ebp = 0u;
		edi = entity_ai + 0x18u;
		do
		{
			entity_ai = MEM32(edi + 0x194u);
			if (entity_ai != 0u)
			{
				entity_ai = MEM32(edi);
				if (entity_ai != GameObjectLastHandle)
				{
					handle = entity_ai;
					GameObjectFromHandle(handle, &entity_ai, &ignored, &ignored_2);
					esi = entity_ai;
				}
				else
					esi = GameObjectLastObject;
				if (esi != 0u)
				{
					entity = esi;
					entity_ai = EntityGetAI(entity);
					if (entity_ai == 0u)
						return entity_ai;
					enabled = ~EntityAI_flags(entity_ai) & 1u;
					entity = esi;
					entity_ai = EntitySetAIEnabled(entity, enabled);
				}
			}
			ebp++;
			edi += 4u;
		} while ((int32_t)ebp < 0x64);
		Action_done(action) = 1u;
		return entity_ai;
	}
	if (entity_ai != GameObjectLastHandle)
	{
		handle = entity_ai;
		GameObjectFromHandle(handle, &entity_ai, &ignored, &ignored_2);
		esi = entity_ai;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		Action_done(action) = 1u;
		return entity_ai;
	}
	entity = esi;
	entity_ai = EntityGetAI(entity);
	if (entity_ai == 0u)
		return entity_ai;
	enabled = ~EntityAI_flags(entity_ai) & 1u;
	entity = esi;
	eax = EntitySetAIEnabled(entity, enabled);
	Action_done(action) = 1u;
	return eax;
}

/* When the action's +0x40 flag is set and +0x48 is non-zero, takes the game object from EntityGetAI(0)
   and calls EntitySetAIEnabled with the inverse of its enabled bit, then clears +0x40. */
uint32_t AIEnabledActionToggleObjectEnabled(uint32_t action)
{
	uint32_t enabled = 0, entity = 0, entity_ai = 0;

	entity_ai = Action_done(action);
	if (entity_ai != 0u)
	{
		entity_ai = Action_target(action);
		if (entity_ai != 0u)
		{
			entity = 0u;
			entity_ai = EntityGetAI(entity);
			if (entity_ai != 0u)
			{
				enabled = ~EntityAI_flags(entity_ai) & 1u;
				entity = 0u;
				entity_ai = EntitySetAIEnabled(entity, enabled);
				Action_done(action) = 0u;
			}
		}
	}
	return entity_ai;
}

/* The AIEnabledAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AIEnabledAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action = 0, action_2 = 0, action_3 = 0, action_4 = 0, action_handle = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, node = 0;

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
		if (id == 0xF009u)
		{
			node = data;
			action_handle = handle;
			ActionRetarget(action_handle, node);
			eax = 1u;
			return eax;
		}
		if (id == 0x2328u)
		{
			action_3 = object;
			AIEnabledActionToggleObjectsEnabled(action_3);
			eax = 1u;
			return eax;
		}
		if (id == 0x2329u)
		{
			action_4 = object;
			AIEnabledActionToggleObjectEnabled(action_4);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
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
	eax = 1u;
	return eax;
}

/* Registers the AIEnabledAction type (Action 1), named "AI Enabled": fills its GameObjectType and stores
   it in its family. */
void AIEnabledAction_Register(uint32_t family)
{
	GameObjectType_version(AIEnabledActionType_VA) = 0u;
	GameObjectType_flags(AIEnabledActionType_VA) = 0u;
	GameObjectType_size(AIEnabledActionType_VA) = 0x50u;
	GameObjectType_startup(AIEnabledActionType_VA) = 0x59010u;
	GameObjectType_shutdown(AIEnabledActionType_VA) = 0x59010u;
	GameObjectType_state_machine(AIEnabledActionType_VA) = 0xE4500u;
	GameObjectType_load(AIEnabledActionType_VA) = 0x39B10u;
	GameObjectType_collect(AIEnabledActionType_VA) = 0x39C00u;
	GameObjectFamily_types(family)[1] = AIEnabledActionType_VA;
}

/* Clears the node's actions with ActionClear and copies the default node-state block (globals
   0x1A6128-0x1A6132) into the state, zeroing field 0x50 and setting the caller's field 0x18 to -1. */
void NodeStateActionResetNode(uint32_t handle, uint32_t action, uint32_t entry)
{
	uint32_t action_handle = 0, node_state_action = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	action_handle = handle;
	ActionClear(action_handle);
	node_state_action = action;
	MEM32(Action_name_VA(node_state_action)) = MEM32(NodeStateActionNameText_VA);
	MEM32(Action_name_VA(node_state_action) + 0x4u) = MEM32(NodeStateActionNameText_VA + 0x4u);
	MEM16(Action_name_VA(node_state_action) + 0x8u) = MEM16(NodeStateActionNameText_VA + 0x8u);
	MEM8(Action_name_VA(node_state_action) + 0xAu) = MEM8(NodeStateActionNameText_VA + 0xAu);
	NodeStateAction_state(action) = 0;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* If the node's applied flag at offset 0x40 is clear, resolves the object handle at 0x48 with
   GameObjectFromHandle and calls GameObjectSendSetOrToggleState with state 1 or 2 (taken from the node's
   mode field 0x50, or inverted from the object's field 0xC8 when the mode is 0), then sets the flag. */
void NodeStateActionActivateObject(uint32_t esi)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, state = 0, state_2 = 0, state_3 = 0, target = 0, target_2 = 0;

	if (Action_done(esi) != 0u)
		return;
	target = Action_target(esi);
	if (target == 0u)
		return;
	if (target != GameObjectLastHandle)
	{
		node_handle = target;
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	}
	else
		node = GameObjectLastObject;
	state_2 = NodeStateAction_state(esi);
	if (state_2 != 0u)
	{
		if (state_2 == 1u)
		{
			state_3 = state_2;
			target_2 = Action_target(esi);
			GameObjectSendSetOrToggleState(target_2, state_3, &ignored_3, &esi);
			MEM32(esi + 0x40u) = 1u;
			return;
		}
		if (state_2 == 2u)
		{
			state_3 = state_2;
			target_2 = Action_target(esi);
			GameObjectSendSetOrToggleState(target_2, state_3, &ignored_3, &esi);
		}
		MEM32(esi + 0x40u) = 1u;
		return;
	}
	state = Node_state(node);
	if (state == 2u)
	{
		state_3 = 1u;
		target_2 = Action_target(esi);
		GameObjectSendSetOrToggleState(target_2, state_3, &ignored_3, &esi);
		MEM32(esi + 0x40u) = 1u;
		return;
	}
	if (state == 1u)
	{
		state_3 = 2u;
		target_2 = Action_target(esi);
		GameObjectSendSetOrToggleState(target_2, state_3, &ignored_3, &esi);
		MEM32(esi + 0x40u) = 1u;
		return;
	}
	MEM32(esi + 0x40u) = 1u;
}

/* If the node's applied flag at offset 0x40 is set, resolves the object handle at 0x48 with
   GameObjectFromHandle and calls GameObjectSendSetOrToggleState with the opposite state (1 when the
   object's field 0xC8 is 2, else 2), then clears the flag. */
void NodeStateActionDeactivateObject(uint32_t action)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, state = 0, state_2 = 0, target = 0, target_2 = 0;

	if (Action_done(action) == 0u)
		return;
	target = Action_target(action);
	if (target == 0u)
		return;
	if (target != GameObjectLastHandle)
	{
		node_handle = target;
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	}
	else
		node = GameObjectLastObject;
	state = Node_state(node);
	if (state == 2u)
	{
		state_2 = 1u;
		target_2 = Action_target(action);
		GameObjectSendSetOrToggleState(target_2, state_2, &ignored_3, &action);
		MEM32(action + 0x40u) = 0u;
		return;
	}
	if (state == 1u)
	{
		state_2 = 2u;
		target_2 = Action_target(action);
		GameObjectSendSetOrToggleState(target_2, state_2, &ignored_3, &action);
	}
	MEM32(action + 0x40u) = 0u;
}

/* Builds a label with crt_sprintf from a mode string chosen by the node's field 0x50 (an "Off"/"?"/text
   constant) and the object name at 0x48 fetched via NodeFormatNameAndIndex or NotAssignedText_VA. */
void NodeStateActionFormatText(uint32_t action, uint32_t text)
{
	uint8_t eax_2 = 0, edx = 0;
	uint16_t eax_3 = 0;
	uint32_t arg2 = 0, arg3 = 0, buffer = 0, eax = 0, edx_2 = 0, format = 0, ignored = 0, node_handle = 0, target = 0;
	uint32_t saved_text = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	saved_text = text;
	MEM32(g_esp + 1u) = 0u;
	MEM32(g_esp + 5u) = 0u;
	MEM32(g_esp + 9u) = 0u;
	MEM16(g_esp + 0xDu) = 0u;
	MEM8(g_esp + 0xFu) = 0u;
	t1 = NodeStateAction_state(action);
	eax = t1;
	if (t1 == 0u)
	{
		eax_3 = MEM16(ToggleText_VA + 0x4u);
		MEM32(g_esp) = MEM32(ToggleText_VA);
		edx = MEM8(ToggleText_VA + 0x6u);
		MEM16(g_esp + 4u) = eax_3;
		MEM8(g_esp + 6u) = edx;
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			eax_2 = MEM8(NodeStateOnText_VA + 0x2u);
			MEM16(g_esp) = MEM16(NodeStateOnText_VA);
			MEM8(g_esp + 2u) = eax_2;
		}
		else if (eax == 1u)
			MEM32(g_esp) = 0x66664Fu;
		else
			MEM16(g_esp) = 0x3Fu;
	}
	target = Action_target(action);
	if (target == 0u)
		eax = NotAssignedText_VA;
	else
	{
		node_handle = target;
		NodeFormatNameAndIndex(node_handle, &eax, &ignored);
	}
	edx_2 = saved_text;
	arg3 = g_esp;
	arg2 = eax;
	format = NodeStateActionFormat_VA;
	buffer = edx_2;
	g_edx = edx_2;
	x86_call(crt_sprintf, 0x000E486Du, 4, buffer, format, arg2, arg3);
	g_esp = g_esp + 0x10u;
}

/* The NodeStateAction type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t NodeStateAction_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t action = 0, action_2 = 0, action_handle = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, node = 0, text = 0;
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
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		action_2 = object;
		game_object_entry_2 = game_object_entry;
		NodeStateActionResetNode(handle, action_2, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xF009u)
	{
		node = data;
		action_handle = handle;
		ActionRetarget(action_handle, node);
		eax = 1u;
		return eax;
	}
	if (id == 0x2328u)
	{
		action_2 = object;
		NodeStateActionActivateObject(action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x2329u)
	{
		action_2 = object;
		NodeStateActionDeactivateObject(action_2);
		eax = 1u;
		return eax;
	}
	if (id == 0x232Au)
	{
		text = data;
		action = saved_object;
		NodeStateActionFormatText(action, text);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Registers the NodeStateAction type (Action 0), named "Node State": fills its GameObjectType and stores
   it in its family. */
void NodeStateAction_Register(uint32_t family)
{
	GameObjectType_size(NodeStateActionType_VA) = 0x54u;
	GameObjectType_startup(NodeStateActionType_VA) = 0x59010u;
	GameObjectType_shutdown(NodeStateActionType_VA) = 0x59010u;
	GameObjectType_state_machine(NodeStateActionType_VA) = 0xE4880u;
	GameObjectType_load(NodeStateActionType_VA) = 0xDF500u;
	GameObjectType_collect(NodeStateActionType_VA) = 0x39C00u;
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
	AIActivateWeaponSetAction_Apply(g_ecx, g_esi, g_edi);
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
	g_eax = QueueIMusicAction_StateMachine(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	AITakeOffAction_StartTakeOff(g_ebx, g_ebp);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITakeOffAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AITakeOffAction_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	AILandAction_StartLand(g_ebx, g_ebp);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AILandAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AILandAction_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	AISetTransformAction_SendTransform(g_ecx, g_esi, g_edi);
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
	g_eax = LoadMapAction_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	FreezePlayerActionApplyFreeze(g_ebx, g_esi);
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
	CompleteObjectiveActionFinishObjective(g_ebx, g_ebp, g_esi);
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
	g_eax = CompleteObjectiveAction_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	OrientSpawnActionSpawn(g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OrientSpawnAction_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = OrientSpawnAction_StateMachine(g_ebx, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
