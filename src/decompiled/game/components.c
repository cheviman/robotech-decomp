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
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	if (component_handle != GameObjectLastHandle)
		GameObjectFromHandle(component_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ebp = 0u;
	if (eax == 0u)
		return;
	ebx = eax + 0xB4u;
	stack = 0x10u;
	do
	{
		if (MEM32(ebx - 0x6Cu) != ebp)
		{
			eax = 0u;
			edx = ebx;
			do
			{
				if (MEM32(edx) == ebp)
				{
					if ((int32_t)eax < 0xA)
						x86_rep_movs32(edx, edx + 4u, 0xAu - eax);
					MEM32(ebx + 0x24u) = ebp;
				}
				edx += 4u;
				eax++;
			} while ((int32_t)eax < 0xA);
			eax = 0u;
			edx = ebx - 0x28u;
			do
			{
				if (MEM32(edx) == ebp)
				{
					if ((int32_t)eax < 0xA)
						x86_rep_movs32(edx, edx + 4u, 0xAu - eax);
					MEM32(ebx - 4u) = ebp;
				}
				edx += 4u;
				eax++;
			} while ((int32_t)eax < 0xA);
		}
		t1 = stack;
		ebx += 0x9Cu;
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_destroy = 0, saved_trigger_handle = 0;

	saved_trigger_handle = trigger_handle;
	saved_destroy = destroy;
	ebx = component_handle;
	if (ebx != GameObjectLastHandle)
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return;
	ebp = saved_trigger_handle;
	edi = 0u;
	for (;;)
	{
		if (ebx != GameObjectLastHandle)
			GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		ecx = edi + eax + 0x44u;
		esi = 0u;
		eax = ecx + 0x48u;
		do
		{
			if (MEM32(eax) == ebp)
			{
				MEM32(ecx + esi * 4u + 0x48u) = 0u;
				TriggerSetOwner(ebp, 0u);
				if (saved_destroy != 0u)
					GameObjectDestroy(ebp, &ignored_3, &ignored, &ignored_2);
				ComponentSlotCompact(ebx);
				return;
			}
			esi++;
			eax += 4u;
		} while ((int32_t)esi < 0xA);
		edi += 0x9Cu;
		if ((int32_t)edi >= 0x9C0)
			return;
	}
}

/* Reads an object of the ObjectGroupComponent type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectGroupComponent_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_esi = 0, saved_family_version = 0, saved_type = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x44u;
	saved_type = type;
	saved_family_version = family_version;
	ebx = file;
	x86_rep_stos32(g_esp, 0u, 0x11u);
	vcFileReadBytes(ebx, g_esp + 4u, 0x40u);
	MEM32(g_esp) = 0u;
	eax = GameObjectCreateInFile(ebx, 7u, saved_type, g_esp, 0x44u);
	esi = eax;
	saved_esi = esi;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x44u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &eax, &ignored_2, &ignored);
		edi = eax;
		GameObjectLoad(ebx, &eax, &ignored);
		MEM32(edi) = eax;
		edi = 0u;
	}
	else
	{
		edi = GameObjectLastObject;
		GameObjectLoad(ebx, &eax, &ignored);
		MEM32(edi) = eax;
		edi = 0u;
	}
	for (;;)
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored_2, &ignored);
			ebp = eax;
		}
		else
			ebp = GameObjectLastObject;
		esi = edi + ebp + 0x48u;
		vcFileReadU32(ebx, esi);
		if ((int32_t)saved_family_version >= 1)
			vcFileReadU32(ebx, edi + ebp + 0x44u);
		vcFileReadBytes(ebx, edi + ebp + 0x4Cu, 0x40u);
		if (MEM32(esi) != 0u)
		{
			esi = edi + ebp + 0x8Cu;
			stack = 0xAu;
			do
			{
				GameObjectLoad(ebx, &eax, &ignored);
				MEM32(esi) = eax;
				if (eax != 0u)
					TriggerSetOwner(eax, saved_esi);
				t1 = stack;
				esi += 4u;
				stack = t1 - 1u;
			} while (t1 != 1u);
			esi = edi + ebp + 0xB4u;
			stack = 0xAu;
			do
			{
				GameObjectLoad(ebx, &eax, &ignored);
				MEM32(esi) = eax;
				if (eax != 0u)
					TextLabelElementSetIconOverlay(eax, saved_esi);
				t2 = stack;
				esi += 4u;
				stack = t2 - 1u;
			} while (t2 != 1u);
		}
		edi += 0x9Cu;
		if ((int32_t)edi >= 0x9C0)
			break;
		esi = saved_esi;
	}
	if ((int32_t)saved_family_version < 2)
	{
		x86_rep_stos32(ebp + 0xA04u, 0xFFFFFFFFu, 0x10u);
		if ((int32_t)saved_family_version < 3)
		{
			MEM32(ebp + 0xA44u) = 1u;
			g_esp = g_esp + 0x44u;
			return saved_esi;
		}
		vcFileReadU32(ebx, ebp + 0xA44u);
		g_esp = g_esp + 0x44u;
		return saved_esi;
	}
	esi = ebp + 0xA04u;
	edi = 0x10u;
	do
	{
		vcFileReadU32(ebx, esi);
		if (MEM32(esi) != 0xFFFFFFFFu)
		{
			TimerSlotAllocate(saved_esi, &eax, &ebx);
			MEM32(esi) = eax;
		}
		t3 = edi;
		edi = t3 - 1u;
		esi += 4u;
	} while (t3 != 1u);
	if ((int32_t)saved_family_version < 3)
	{
		MEM32(ebp + 0xA44u) = 1u;
		g_esp = g_esp + 0x44u;
		return saved_esi;
	}
	vcFileReadU32(ebx, ebp + 0xA44u);
	g_esp = g_esp + 0x44u;
	return saved_esi;
}

/* Collects what an object of the ObjectGroupComponent type refers to that has to be saved
   (GameObjectCollect). */
uint32_t ObjectGroupComponent_Collect(uint32_t component_handle, uint32_t changed)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_changed = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	stack_200000 = component_handle;
	saved_changed = changed;
	eax = stack_200000;
	ebp = 0u;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ebx = saved_changed;
	esi = eax + 0x8Cu;
	stack_200000 = esi;
	stack = 0x10u;
	do
	{
		if (MEM32(esi - 0x44u) != 0u)
		{
			edi = 0xAu;
			do
			{
				eax = GameObjectCollect(MEM32(esi), ebx);
				ebp |= eax;
				esi += 4u;
				t1 = edi;
				edi = t1 - 1u;
			} while (t1 != 1u);
			esi = stack_200000 + 0x28u;
			edi = 0xAu;
			do
			{
				eax = GameObjectCollect(MEM32(esi), ebx);
				ebp |= eax;
				esi += 4u;
				t2 = edi;
				edi = t2 - 1u;
			} while (t2 != 1u);
			esi = stack_200000;
		}
		esi += 0x9Cu;
		t3 = stack;
		stack_200000 = esi;
		stack = t3 - 1u;
	} while (t3 != 1u);
	return ebp;
}

/* Initializes an object group from a message: copies the leading id/string, clears the 0x10 per-slot
   arrays, sets the 0x10 0xA04 entries to -1, sets +0xA44 to 1, and stores a value derived from the
   0x22724C counter (incremented mod 0x1F4) into the message's +0x18. */
void ObjectGroupComponentInitialize(uint32_t data, uint32_t component, uint32_t entry)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, node = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;

	saved_entry = entry;
	node = ObjectGroupComponentStart_node(data);
	data += 4u;
	ObjectGroupComponent_node(component) = node;
	ebx = 0u;
	edx = component - data + 4u;
	do
	{
		ecx = MEM8(data);
		MEM8(edx + data) = ecx;
		data++;
	} while (ecx != ebx);
	edx = component + 0x8Cu;
	ebp = 0x10u;
	do
	{
		MEM32(edx - 0x44u) = ebx;
		MEM32(edx + 0x50u) = ebx;
		x86_rep_stos32(edx, 0u, 0xAu);
		edi = edx;
		t1 = ebp;
		ebp = t1 - 1u;
		edx += 0x9Cu;
		x86_rep_stos32(edi, 0u, 0xAu);
	} while (t1 != 1u);
	x86_rep_stos32(component + 0xA04u, 0xFFFFFFFFu, 0x10u);
	eax = ObjectGroupComponentTickOffset + 0x41u;
	edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, 0x1F4u);
	ObjectGroupComponent_enabled(component) = 1u;
	ObjectGroupComponentTickOffset = edx;
	MEM32(saved_entry + 0x18u) = edx;
}

/* Destroys every game object handle in the sixteen 0x9C-stride groups (two ten-handle lists each) with
   GameObjectDestroy, then clears each of the sixteen slots at +0xA04 through TimerGet and zeroes the
   +0xA44 flag. */
void ObjectGroupComponentDestroyEntries(uint32_t component)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_timer = 0;
	uint32_t saved_component = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	saved_component = component;
	ebx = component + 0xB4u;
	ebp = 0x10u;
	do
	{
		esi = ebx - 0x28u;
		edi = 0xAu;
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
				GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
			esi += 4u;
			t1 = edi;
			edi = t1 - 1u;
		} while (t1 != 1u);
		esi = ebx;
		edi = 0xAu;
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
				GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
			esi += 4u;
			t2 = edi;
			edi = t2 - 1u;
		} while (t2 != 1u);
		ebx += 0x9Cu;
		t3 = ebp;
		ebp = t3 - 1u;
	} while (t3 != 1u);
	esi = saved_component + 0xA04u;
	edi = 0x10u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0xFFFFFFFFu)
		{
			mission_timer = TimerGet(eax);
			if (mission_timer != 0u)
				MissionTimer_allocated(mission_timer) = 0u;
		}
		MEM32(esi) = 0xFFFFFFFFu;
		esi += 4u;
		t4 = edi;
		edi = t4 - 1u;
	} while (t4 != 1u);
	MEM32(saved_component + 0xA44u) = 0u;
}

/* For each group, reads the 2-bit flag at +0x20 of every object in its ten-handle list via
   GameObjectSendMessage(0x1F40) and, when all agree, sets the group's +0xA44 state and sends 0x2328 to
   each object. */
void ObjectGroupComponentRunRules(uint32_t component, uint32_t entry, uint32_t component_handle)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_component_handle = 0, saved_entry = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	saved_component_handle = component_handle;
	if (EditorModeOn != 0u || ObjectGroupComponent_enabled(component) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	component += 0xDCu;
	MEM32(g_esp) = component;
	MEM32(g_esp + 0x10u) = 0x10u;
	do
	{
		if ((MEM32(component) == 0u || (MEM8(component - 0x98u) & 1u) != 0u) && MEM32(component - 0x94u) != 0u)
		{
			ebx = 0u;
			ebp = 0u;
			MEM32(g_esp + 8u) = component - 0x50u;
			MEM32(g_esp + 0xCu) = 0xAu;
			do
			{
				esi = MEM32(MEM32(g_esp + 8u));
				if (esi != 0u)
				{
					if (esi != GameObjectLastHandle)
					{
						GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
						edi = eax;
					}
					else
						edi = GameObjectLastObject;
					ebp++;
					MEM32(g_esp + 4u) = 0u;
					GameObjectSendMessage(0x1F40u, saved_component_handle, esi, g_esp + 4u, 4u, 0u, &eax, &ignored, &ignored_2, &esi);
					if (eax != 0u)
					{
						t1 = MEM32(edi + 0x20u) & 2u;
						MEM32(g_esp + 0x14u) = t1;
						eax_2 = MEM8(g_esp + 4u);
						if (t1 != 0u)
						{
							if ((eax_2 & 2u) == 0u)
								ebx++;
						}
						else if ((eax_2 & 2u) != 0u)
							ebx++;
					}
				}
				t2 = MEM32(g_esp + 0xCu);
				MEM32(g_esp + 8u) = MEM32(g_esp + 8u) + 4u;
				MEM32(g_esp + 0xCu) = t2 - 1u;
			} while (t2 != 1u);
			if (ebp == 0u || ebp != ebx)
			{
				component = MEM32(g_esp);
				MEM32(component) = 0u;
			}
			else
			{
				component = MEM32(g_esp);
				if (MEM32(component) == 0u)
				{
					MEM32(component) = 1u;
					edi = component - 0x28u;
					ebx = 0xAu;
					do
					{
						esi = MEM32(edi);
						if (esi != 0u)
						{
							if (esi != GameObjectLastHandle)
								GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
							else
								eax = GameObjectLastObject;
							if (MEM32(eax + 0x44u) == 0u)
								MEM32(eax + 0x44u) = saved_component_handle;
							if ((MEM8(MEM32(g_esp) - 0x98u) & 1u) != 0u)
								MEM32(eax + 0x40u) = 0u;
							if (MEM32(eax + 0x40u) == 0u)
								GameObjectSendMessage(0x2328u, saved_component_handle, esi, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
						}
						edi += 4u;
						t3 = ebx;
						ebx = t3 - 1u;
					} while (t3 != 1u);
					component = MEM32(g_esp);
				}
			}
		}
		component += 0x9Cu;
		t4 = MEM32(g_esp + 0x10u);
		MEM32(g_esp) = component;
		MEM32(g_esp + 0x10u) = t4 - 1u;
	} while (t4 != 1u);
	MEM32(saved_entry + 0x18u) = 0xFAu;
	g_esp = g_esp + 0x18u;
}

/* Sets the +0xA44 flag of the object from the message parameter (param == 1, otherwise toggles it) and,
   when set, writes 0xFA to entry+0x18 and sends 0x2AFA along the object's +0xBC handle chain. */
void ObjectGroupComponentSetEnabled(uint32_t component, uint32_t data, uint32_t entry, uint32_t component_handle)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, object_group_component = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebp = component_handle;
	object_group_component = component;
	node = ObjectGroupComponent_node(object_group_component);
	if (node != GameObjectLastHandle)
	{
		GameObjectFromHandle(node, &eax, &ignored, &ignored_2);
		node_2 = eax;
	}
	else
		node_2 = GameObjectLastObject;
	ecx = MEM32(data);
	if (ecx != 0u)
	{
		zero = ecx - 1u == 0u;
		ObjectGroupComponent_enabled(object_group_component) = zero;
	}
	else
	{
		zero = ObjectGroupComponent_enabled(object_group_component) == 0u;
		ObjectGroupComponent_enabled(object_group_component) = zero;
	}
	if (ObjectGroupComponent_enabled(object_group_component) != 0u)
		MEM32(saved_entry + 0x18u) = 0xFAu;
	if (node_2 != 0u)
	{
		esi = Node_first_child(node_2);
		if (esi == 0u)
			return;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				node_2 = eax;
			}
			else
				node_2 = GameObjectLastObject;
			GameObjectSendMessage(0x2AFAu, ebp, esi, data, 4u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
			esi = Node_next_sibling(node_2);
		} while (esi != 0u);
	}
}

/* Sends message 0xF009 to every handle in each group's two ten-handle lists. */
void ObjectGroupComponentForwardMessage(uint32_t component, uint32_t data, uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, saved_esi = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	ebp = handle;
	if (EditorModeOn != 0u)
		return;
	esi = component + 0x44u;
	saved_esi = esi;
	stack = 0x10u;
	do
	{
		if (MEM32(esi + 0x98u) == 0u || (MEM8(esi) & 1u) != 0u)
		{
			esi += 0x48u;
			edi = 0xAu;
			do
			{
				eax = MEM32(esi);
				if (eax != 0u)
					GameObjectSendMessage(0xF009u, ebp, eax, data, 0x10u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
				esi += 4u;
				t1 = edi;
				edi = t1 - 1u;
			} while (t1 != 1u);
			esi = saved_esi + 0x70u;
			edi = 0xAu;
			do
			{
				eax = MEM32(esi);
				if (eax != 0u)
					GameObjectSendMessage(0xF009u, ebp, eax, data, 0x10u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
				esi += 4u;
				t2 = edi;
				edi = t2 - 1u;
			} while (t2 != 1u);
			esi = saved_esi;
		}
		esi += 0x9Cu;
		t3 = stack;
		saved_esi = esi;
		stack = t3 - 1u;
	} while (t3 != 1u);
}

/* The ObjectGroupComponent type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectGroupComponent_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0;
	uint32_t saved_object = 0;

	saved_object = object;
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
				entry = game_object_entry;
				ObjectGroupComponentRunRules(saved_object, entry, handle);
				return 1u;
			}
			handle_2 = handle;
			ObjectGroupComponentForwardMessage(saved_object, data, handle_2);
			return 1u;
		}
		entry = game_object_entry;
		ObjectGroupComponentSetEnabled(saved_object, data, entry, handle);
		return 1u;
	}
	entry = game_object_entry;
	ObjectGroupComponentInitialize(data, object, entry);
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
