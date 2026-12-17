/**
 *    Name:        game/components.c
 *    Description: the game's components, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* walks the object's 16 blocks of 0x9C at +0xB4 and, for each non-empty block, shifts the two 10-entry
   handle lists at +0x24/+0x30 and -0x28/-0x34 left to drop zero entries with x86_rep_movs32. */
void ComponentSlotCompact(uint32_t component_handle)
{
	uint32_t ebp = 0, entry_actions = 0, handle_slot = 0, i = 0, ignored = 0, ignored_2 = 0, object_group_component = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	if (component_handle != GameObjectLastHandle)
		GameObjectFromHandle(component_handle, &object_group_component, &ignored, &ignored_2);
	else
		object_group_component = GameObjectLastObject;
	ebp = 0u;
	if (object_group_component == 0u)
		return;
	entry_actions = object_group_component + 0xB4u;
	stack = 0x10u;
	do
	{
		if (MEM32(entry_actions - 0x6Cu) != ebp)
		{
			i = 0u;
			handle_slot = entry_actions;
			do
			{
				if (MEM32(handle_slot) == ebp)
				{
					if ((int32_t)i < 0xA)
						x86_rep_movs32(handle_slot, handle_slot + 4u, 0xAu - i);
					MEM32(entry_actions + 0x24u) = ebp;
				}
				handle_slot += 4u;
				i++;
			} while ((int32_t)i < 0xA);
			i = 0u;
			handle_slot = entry_actions - 0x28u;
			do
			{
				if (MEM32(handle_slot) == ebp)
				{
					if ((int32_t)i < 0xA)
						x86_rep_movs32(handle_slot, handle_slot + 4u, 0xAu - i);
					MEM32(entry_actions - 4u) = ebp;
				}
				handle_slot += 4u;
				i++;
			} while ((int32_t)i < 0xA);
		}
		t1 = stack;
		entry_actions += 0x9Cu;
		stack = t1 - 1u;
	} while (t1 != 1u);
}

/* clears ComponentFamily_VA, sets its name to ComponentText_VA with version 3 and type_count 1, calls
   ObjectGroupComponent_Register, and registers it with GameObjectRegisterFamily(7, ComponentFamily_VA). */
void ComponentFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ComponentFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(ComponentFamily_VA) = ComponentText_VA;
	GameObjectFamily_startup(ComponentFamily_VA) = 0u;
	GameObjectFamily_shutdown(ComponentFamily_VA) = 0u;
	GameObjectFamily_version(ComponentFamily_VA) = 3u;
	GameObjectFamily_type_count(ComponentFamily_VA) = 1u;
	ObjectGroupComponent_Register(ComponentFamily_VA);
	GameObjectRegisterFamily(7u, ComponentFamily_VA, &ignored, &ignored_2);
}

/* searches the object's 16 blocks of 0x9C at +0x48 for a slot equal to trigger_handle, clears it, calls
   TriggerSetOwner(handle, 0), and if destroy is set destroys that handle with GameObjectDestroy before
   calling ComponentSlotCompact. */
void ComponentRemoveTrigger(uint32_t component_handle, uint32_t trigger_handle, uint32_t destroy)
{
	uint32_t component = 0, component_handle_2 = 0, entry_offset = 0, group_entry = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, trigger_handle_3 = 0, trigger_slot = 0;

	component_handle_2 = component_handle;
	if (component_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(component_handle_2, &component, &ignored, &ignored_2);
	else
		component = GameObjectLastObject;
	if (component == 0u)
		return;
	trigger_handle_3 = trigger_handle;
	entry_offset = 0u;
	for (;;)
	{
		if (component_handle_2 != GameObjectLastHandle)
			GameObjectFromHandle(component_handle_2, &component, &ignored, &ignored_2);
		else
			component = GameObjectLastObject;
		group_entry = entry_offset + component + 0x44u;
		i = 0u;
		trigger_slot = group_entry + 0x48u;
		do
		{
			if (MEM32(trigger_slot) == trigger_handle_3)
			{
				MEM32(group_entry + i * 4u + 0x48u) = 0u;
				TriggerSetOwner(trigger_handle_3, 0u);
				if (destroy != 0u)
					GameObjectDestroy(trigger_handle_3, &ignored_3, &ignored, &ignored_2);
				ComponentSlotCompact(component_handle_2);
				return;
			}
			i++;
			trigger_slot += 4u;
		} while ((int32_t)i < 0xA);
		entry_offset += 0x9Cu;
		if ((int32_t)entry_offset >= 0x9C0)
			return;
	}
}

typedef volatile struct
{
	uint32_t at_0;
} ObjectGroupComponent_Load_Locals;

/* Reads an object of the ObjectGroupComponent type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectGroupComponent_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	ObjectGroupComponent_Load_Locals *local = NULL;
	uint32_t action_slot = 0, component = 0, component_2 = 0, component_handle = 0, entry_offset = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, object_handle = 0, slot_index = 0, timer_slot = 0, timers_left = 0, trigger_slot = 0, used_ptr = 0;
	uint32_t stack = 0, component_handle_2 = 0, family_version_2 = 0, type_3 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (ObjectGroupComponent_Load_Locals *)XBOX_PTR(frame);
	type_3 = type;
	family_version_2 = family_version;
	file_2 = file;
	x86_rep_stos32(frame, 0u, 0x11u);
	vcFileReadBytes(file_2, frame + 4u, 0x40u);
	local->at_0 = 0u;
	object_handle = GameObjectCreateInFile(file_2, 7u, type_3, frame, 0x44u);
	component_handle = object_handle;
	component_handle_2 = component_handle;
	if (component_handle == 0u)
	{
		g_esp = g_esp + 0x44u;
		return object_handle;
	}
	if (component_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(component_handle, &object, &ignored_2, &ignored);
		component = object;
		GameObjectLoad(file_2, &node_handle, &ignored);
		ObjectGroupComponent_node_handle(component) = node_handle;
		entry_offset = 0u;
	}
	else
	{
		component = GameObjectLastObject;
		GameObjectLoad(file_2, &node_handle, &ignored);
		ObjectGroupComponent_node_handle(component) = node_handle;
		entry_offset = 0u;
	}
	for (;;)
	{
		if (component_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(component_handle, &object, &ignored_2, &ignored);
			component_2 = object;
		}
		else
			component_2 = GameObjectLastObject;
		used_ptr = entry_offset + component_2 + 0x48u;
		vcFileReadU32(file_2, used_ptr);
		if ((int32_t)family_version_2 >= 1)
			vcFileReadU32(file_2, entry_offset + component_2 + 0x44u);
		vcFileReadBytes(file_2, entry_offset + component_2 + 0x4Cu, 0x40u);
		if (MEM32(used_ptr) != 0u)
		{
			trigger_slot = entry_offset + component_2 + 0x8Cu;
			stack = 0xAu;
			do
			{
				GameObjectLoad(file_2, &object_handle, &ignored);
				MEM32(trigger_slot) = object_handle;
				if (object_handle != 0u)
					TriggerSetOwner(object_handle, component_handle_2);
				t1 = stack;
				trigger_slot += 4u;
				stack = t1 - 1u;
			} while (t1 != 1u);
			action_slot = entry_offset + component_2 + 0xB4u;
			stack = 0xAu;
			do
			{
				GameObjectLoad(file_2, &object_handle, &ignored);
				MEM32(action_slot) = object_handle;
				if (object_handle != 0u)
					TextLabelElementSetIconOverlay(object_handle, component_handle_2);
				t2 = stack;
				action_slot += 4u;
				stack = t2 - 1u;
			} while (t2 != 1u);
		}
		entry_offset += 0x9Cu;
		if ((int32_t)entry_offset >= 0x9C0)
			break;
		component_handle = component_handle_2;
	}
	if ((int32_t)family_version_2 < 2)
	{
		x86_rep_stos32(component_2 + 0xA04u, 0xFFFFFFFFu, 0x10u);
		if ((int32_t)family_version_2 < 3)
		{
			ObjectGroupComponent_enabled(component_2) = 1u;
			g_esp = g_esp + 0x44u;
			return component_handle_2;
		}
		vcFileReadU32(file_2, component_2 + 0xA44u);
		g_esp = g_esp + 0x44u;
		return component_handle_2;
	}
	timer_slot = component_2 + 0xA04u;
	timers_left = 0x10u;
	do
	{
		vcFileReadU32(file_2, timer_slot);
		if (MEM32(timer_slot) != 0xFFFFFFFFu)
		{
			slot_index = TimerSlotAllocate(component_handle_2);
			MEM32(timer_slot) = slot_index;
		}
		t3 = timers_left;
		timers_left = t3 - 1u;
		timer_slot += 4u;
	} while (t3 != 1u);
	if ((int32_t)family_version_2 < 3)
	{
		ObjectGroupComponent_enabled(component_2) = 1u;
		g_esp = g_esp + 0x44u;
		return component_handle_2;
	}
	vcFileReadU32(file_2, component_2 + 0xA44u);
	g_esp = g_esp + 0x44u;
	return component_handle_2;
}

/* Collects what an object of the ObjectGroupComponent type refers to that has to be saved
   (GameObjectCollect). */
uint32_t ObjectGroupComponent_Collect(uint32_t component_handle, uint32_t changed)
{
	uint32_t any_changed = 0, changed_2 = 0, changed_3 = 0, handle_slot = 0, ignored = 0, ignored_2 = 0, object_group_component = 0, object_group_component_handle = 0, slots_left = 0;
	uint32_t stack = 0, handle_slot_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	object_group_component_handle = component_handle;
	any_changed = 0u;
	if (object_group_component_handle != GameObjectLastHandle)
		GameObjectFromHandle(object_group_component_handle, &object_group_component, &ignored, &ignored_2);
	else
		object_group_component = GameObjectLastObject;
	changed_3 = changed;
	handle_slot = object_group_component + 0x8Cu;
	handle_slot_2 = handle_slot;
	stack = 0x10u;
	do
	{
		if (MEM32(handle_slot - 0x44u) != 0u)
		{
			slots_left = 0xAu;
			do
			{
				changed_2 = GameObjectCollect(MEM32(handle_slot), changed_3);
				any_changed |= changed_2;
				handle_slot += 4u;
				t1 = slots_left;
				slots_left = t1 - 1u;
			} while (t1 != 1u);
			handle_slot = handle_slot_2 + 0x28u;
			slots_left = 0xAu;
			do
			{
				changed_2 = GameObjectCollect(MEM32(handle_slot), changed_3);
				any_changed |= changed_2;
				handle_slot += 4u;
				t2 = slots_left;
				slots_left = t2 - 1u;
			} while (t2 != 1u);
			handle_slot = handle_slot_2;
		}
		handle_slot += 0x9Cu;
		t3 = stack;
		handle_slot_2 = handle_slot;
		stack = t3 - 1u;
	} while (t3 != 1u);
	return any_changed;
}

/* Initializes an object group from a message: copies the leading id/string, clears the 0x10 per-slot
   arrays, sets the 0x10 0xA04 entries to -1, sets +0xA44 to 1, and stores a value derived from the
   0x22724C counter (incremented mod 0x1F4) into the message's +0x18. */
void ObjectGroupComponentInitialize(uint32_t data, uint32_t component, uint32_t entry)
{
	uint8_t character = 0;
	uint32_t advanced_offset = 0, ebx = 0, entries_left = 0, entry_triggers = 0, fill_pointer = 0, name_delta = 0, node = 0, tick_offset = 0;
	uint32_t t1 = 0;

	node = ObjectGroupComponentStart_node(data);
	data += 4u;
	ObjectGroupComponent_node_handle(component) = node;
	ebx = 0u;
	name_delta = component - data + 4u;
	do
	{
		character = MEM8(data);
		MEM8(name_delta + data) = character;
		data++;
	} while (character != ebx);
	entry_triggers = component + 0x8Cu;
	entries_left = 0x10u;
	do
	{
		MEM32(entry_triggers - 0x44u) = ebx;
		MEM32(entry_triggers + 0x50u) = ebx;
		x86_rep_stos32(entry_triggers, 0u, 0xAu);
		fill_pointer = entry_triggers;
		t1 = entries_left;
		entries_left = t1 - 1u;
		entry_triggers += 0x9Cu;
		x86_rep_stos32(fill_pointer, 0u, 0xAu);
	} while (t1 != 1u);
	x86_rep_stos32(component + 0xA04u, 0xFFFFFFFFu, 0x10u);
	advanced_offset = ObjectGroupComponentTickOffset + 0x41u;
	tick_offset = x86_srem64((uint32_t)((int32_t)advanced_offset >> 31), advanced_offset, 0x1F4u);
	ObjectGroupComponent_enabled(component) = 1u;
	ObjectGroupComponentTickOffset = tick_offset;
	GameObjectEntry_timer(entry) = tick_offset;
}

/* Destroys every game object handle in the sixteen 0x9C-stride groups (two ten-handle lists each) with
   GameObjectDestroy, then clears each of the sixteen slots at +0xA04 through TimerGet and zeroes the
   +0xA44 flag. */
void ObjectGroupComponentDestroyEntries(uint32_t component)
{
	uint32_t action_slot = 0, entries_left = 0, entry_actions = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_timer = 0, slots_left = 0, timer_index = 0, timer_slot = 0, timers_left = 0, trigger_slot = 0;
	uint32_t component_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	component_2 = component;
	entry_actions = component + 0xB4u;
	entries_left = 0x10u;
	do
	{
		trigger_slot = entry_actions - 0x28u;
		slots_left = 0xAu;
		do
		{
			handle = MEM32(trigger_slot);
			if (handle != 0u)
				GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			trigger_slot += 4u;
			t1 = slots_left;
			slots_left = t1 - 1u;
		} while (t1 != 1u);
		action_slot = entry_actions;
		slots_left = 0xAu;
		do
		{
			handle = MEM32(action_slot);
			if (handle != 0u)
				GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			action_slot += 4u;
			t2 = slots_left;
			slots_left = t2 - 1u;
		} while (t2 != 1u);
		entry_actions += 0x9Cu;
		t3 = entries_left;
		entries_left = t3 - 1u;
	} while (t3 != 1u);
	timer_slot = component_2 + 0xA04u;
	timers_left = 0x10u;
	do
	{
		timer_index = MEM32(timer_slot);
		if (timer_index != 0xFFFFFFFFu)
		{
			mission_timer = TimerGet(timer_index);
			if (mission_timer != 0u)
				MissionTimer_allocated(mission_timer) = 0u;
		}
		MEM32(timer_slot) = 0xFFFFFFFFu;
		timer_slot += 4u;
		t4 = timers_left;
		timers_left = t4 - 1u;
	} while (t4 != 1u);
	ObjectGroupComponent_enabled(component_2) = 0u;
}

/* For each group, reads the 2-bit flag at +0x20 of every object in its ten-handle list via
   GameObjectSendMessage(0x1F40) and, when all agree, sets the group's +0xA44 state and sends 0x2328 to
   each object. */
void ObjectGroupComponentRunRules(uint32_t component, uint32_t entry, uint32_t component_handle)
{
	uint8_t answer = 0;
	uint32_t action = 0, action_handle = 0, action_slot = 0, answered = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, slots_left = 0, trigger = 0, trigger_count = 0, trigger_handle = 0, true_count = 0;
	uint32_t component_handle_2 = 0, entry_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	entry_2 = entry;
	component_handle_2 = component_handle;
	if (EditorModeOn != 0u || ObjectGroupComponent_enabled(component) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	component += 0xDCu;
	MEM32(frame) = component;
	MEM32(frame + 0x10u) = 0x10u;
	do
	{
		if ((MEM32(component) == 0u || (MEM8(component - 0x98u) & 1u) != 0u) && MEM32(component - 0x94u) != 0u)
		{
			true_count = 0u;
			trigger_count = 0u;
			MEM32(frame + 8u) = component - 0x50u;
			MEM32(frame + 0xCu) = 0xAu;
			do
			{
				trigger_handle = MEM32(MEM32(frame + 8u));
				if (trigger_handle != 0u)
				{
					if (trigger_handle != GameObjectLastHandle)
					{
						GameObjectFromHandle(trigger_handle, &object, &ignored, &ignored_2);
						trigger = object;
					}
					else
						trigger = GameObjectLastObject;
					trigger_count++;
					MEM32(frame + 4u) = 0u;
					GameObjectSendMessage(0x1F40u, component_handle_2, trigger_handle, frame + 4u, 4u, 0u, &answered, &ignored, &ignored_2);
					if (answered != 0u)
					{
						t1 = Trigger_flags(trigger) & 2u;
						MEM32(frame + 0x14u) = t1;
						answer = MEM8(frame + 4u);
						if (t1 != 0u)
						{
							if ((answer & 2u) == 0u)
								true_count++;
						}
						else if ((answer & 2u) != 0u)
							true_count++;
					}
				}
				t2 = MEM32(frame + 0xCu);
				MEM32(frame + 8u) = MEM32(frame + 8u) + 4u;
				MEM32(frame + 0xCu) = t2 - 1u;
			} while (t2 != 1u);
			if (trigger_count == 0u || trigger_count != true_count)
			{
				component = MEM32(frame);
				MEM32(component) = 0u;
			}
			else
			{
				component = MEM32(frame);
				if (MEM32(component) == 0u)
				{
					MEM32(component) = 1u;
					action_slot = component - 0x28u;
					slots_left = 0xAu;
					do
					{
						action_handle = MEM32(action_slot);
						if (action_handle != 0u)
						{
							if (action_handle != GameObjectLastHandle)
								GameObjectFromHandle(action_handle, &action, &ignored, &ignored_2);
							else
								action = GameObjectLastObject;
							if (Action_component(action) == 0u)
								Action_component(action) = component_handle_2;
							if ((MEM8(MEM32(frame) - 0x98u) & 1u) != 0u)
								Action_done(action) = 0u;
							if (Action_done(action) == 0u)
								GameObjectSendMessage(0x2328u, component_handle_2, action_handle, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2);
						}
						action_slot += 4u;
						t3 = slots_left;
						slots_left = t3 - 1u;
					} while (t3 != 1u);
					component = MEM32(frame);
				}
			}
		}
		component += 0x9Cu;
		t4 = MEM32(frame + 0x10u);
		MEM32(frame) = component;
		MEM32(frame + 0x10u) = t4 - 1u;
	} while (t4 != 1u);
	GameObjectEntry_timer(entry_2) = 0xFA;
	g_esp = g_esp + 0x18u;
}

/* Sets the +0xA44 flag of the object from the message parameter (param == 1, otherwise toggles it) and,
   when set, writes 0xFA to entry+0x18 and sends 0x2AFA along the object's +0xBC handle chain. */
void ObjectGroupComponentSetEnabled(uint32_t component, uint32_t data, uint32_t entry, uint32_t component_handle)
{
	uint32_t zero = 0;
	uint32_t command = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0, object_group_component = 0, object_group_component_handle = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	object_group_component_handle = component_handle;
	object_group_component = component;
	node_handle_2 = ObjectGroupComponent_node_handle(object_group_component);
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	command = MEM32(data);
	if (command != 0u)
	{
		zero = command - 1u == 0u;
		ObjectGroupComponent_enabled(object_group_component) = zero;
	}
	else
	{
		zero = ObjectGroupComponent_enabled(object_group_component) == 0u;
		ObjectGroupComponent_enabled(object_group_component) = zero;
	}
	if (ObjectGroupComponent_enabled(object_group_component) != 0u)
		GameObjectEntry_timer(entry_2) = 0xFA;
	if (node_2 != 0u)
	{
		node_handle = Node_first_child(node_2);
		if (node_handle == 0u)
			return;
		do
		{
			if (node_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
				node_2 = node;
			}
			else
				node_2 = GameObjectLastObject;
			GameObjectSendMessage(0x2AFAu, object_group_component_handle, node_handle, data, 4u, 0u, &ignored_3, &ignored, &ignored_2);
			node_handle = Node_next_sibling(node_2);
		} while (node_handle != 0u);
	}
}

/* Sends message 0xF009 to every handle in each group's two ten-handle lists. */
void ObjectGroupComponentForwardMessage(uint32_t component, uint32_t data, uint32_t handle)
{
	uint32_t action_slot = 0, entry_cursor = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_group_component_handle = 0, slots_left = 0;
	uint32_t stack = 0, entry_cursor_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	object_group_component_handle = handle;
	if (EditorModeOn != 0u)
		return;
	entry_cursor = component + 0x44u;
	entry_cursor_2 = entry_cursor;
	stack = 0x10u;
	do
	{
		if (MEM32(entry_cursor + 0x98u) == 0u || (MEM8(entry_cursor) & 1u) != 0u)
		{
			entry_cursor += 0x48u;
			slots_left = 0xAu;
			do
			{
				handle_2 = MEM32(entry_cursor);
				if (handle_2 != 0u)
					GameObjectSendMessage(0xF009u, object_group_component_handle, handle_2, data, 0x10u, 0u, &ignored, &ignored_2, &ignored_3);
				entry_cursor += 4u;
				t1 = slots_left;
				slots_left = t1 - 1u;
			} while (t1 != 1u);
			action_slot = entry_cursor_2 + 0x70u;
			slots_left = 0xAu;
			do
			{
				handle_2 = MEM32(action_slot);
				if (handle_2 != 0u)
					GameObjectSendMessage(0xF009u, object_group_component_handle, handle_2, data, 0x10u, 0u, &ignored, &ignored_2, &ignored_3);
				action_slot += 4u;
				t2 = slots_left;
				slots_left = t2 - 1u;
			} while (t2 != 1u);
			entry_cursor = entry_cursor_2;
		}
		entry_cursor += 0x9Cu;
		t3 = stack;
		entry_cursor_2 = entry_cursor;
		stack = t3 - 1u;
	} while (t3 != 1u);
}

/* The ObjectGroupComponent type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectGroupComponent_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0;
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
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AFAu)
		{
			if (id != 0xF009u)
			{
				if (id != 0xFFFBu)
				{
					if (id != 0xFFFAu)
						return 0u;
					ObjectGroupComponentDestroyEntries(object);
					return 1u;
				}
				game_object_entry_2 = game_object_entry;
				ObjectGroupComponentRunRules(object_2, game_object_entry_2, handle);
				return 1u;
			}
			handle_2 = handle;
			ObjectGroupComponentForwardMessage(object_2, data, handle_2);
			return 1u;
		}
		game_object_entry_2 = game_object_entry;
		ObjectGroupComponentSetEnabled(object_2, data, game_object_entry_2, handle);
		return 1u;
	}
	game_object_entry_2 = game_object_entry;
	ObjectGroupComponentInitialize(data, object, game_object_entry_2);
	return 1u;
}

/* Zeroes the 0x22724C object-group counter used by ObjectGroupComponentInitialize. */
void ObjectGroupResetCounter(void)
{
	ObjectGroupComponentTickOffset = 0u;
}

/* Registers the ObjectGroupComponent type (Component 0), a group of objects: it sends them a message,
   sets a flag in all, destroys them (ObjectGroup...): fills its GameObjectType and stores it in its
   family. */
void ObjectGroupComponent_Register(uint32_t family)
{
	GameObjectType_version(ObjectGroupComponentType_VA) = 1u;
	GameObjectType_flags(ObjectGroupComponentType_VA) = 1u;
	GameObjectType_size(ObjectGroupComponentType_VA) = 0xA48u;
	GameObjectType_startup(ObjectGroupComponentType_VA) = ObjectGroupResetCounter_VA;
	GameObjectType_shutdown(ObjectGroupComponentType_VA) = ObjectGroupResetCounter_VA;
	GameObjectType_state_machine(ObjectGroupComponentType_VA) = ObjectGroupComponent_StateMachine_VA;
	GameObjectType_load(ObjectGroupComponentType_VA) = ObjectGroupComponent_Load_VA;
	GameObjectType_collect(ObjectGroupComponentType_VA) = ObjectGroupComponent_Collect_VA;
	GameObjectFamily_types(family)[0] = ObjectGroupComponentType_VA;
}

void ComponentSlotCompact_entry(void)
{
	ComponentSlotCompact(g_eax);
	g_esp += 4u;
}

void ComponentFamilyRegister_entry(void)
{
	ComponentFamilyRegister();
	g_esp += 4u;
}

void ComponentRemoveTrigger_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ComponentRemoveTrigger(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponent_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectGroupComponent_Load(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponent_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectGroupComponent_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponentInitialize_entry(void)
{
	ObjectGroupComponentInitialize(g_eax, g_esi, ARG32(0));
	g_esp += 4u;
}

void ObjectGroupComponentDestroyEntries_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectGroupComponentDestroyEntries(ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponentRunRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectGroupComponentRunRules(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponentSetEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectGroupComponentSetEnabled(g_eax, g_ebx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponentForwardMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectGroupComponentForwardMessage(g_ecx, g_ebx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponent_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectGroupComponent_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupResetCounter_entry(void)
{
	ObjectGroupResetCounter();
	g_esp += 4u;
}

void ObjectGroupComponent_Register_entry(void)
{
	ObjectGroupComponent_Register(ARG32(0));
	g_esp += 4u;
}
