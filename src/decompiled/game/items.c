/**
 *    Name:        game/items.c
 *    Description: the game's items, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets up the Item game object family, naming it ItemText_VA and registering its six types (SpyCapsule,
   NoseconePickup, ZenCratesPickup, ZenCratesMunitionsPickup, PunyHumanPickup_Register, TrainingBeacon)
   with GameObjectRegisterFamily. */
void ItemFamilyRegister(void)
{
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ItemFamily_VA, 0u, 0x86u);
	family = ItemFamily_VA;
	GameObjectFamily_name(ItemFamily_VA) = ItemText_VA;
	GameObjectFamily_startup(ItemFamily_VA) = 0u;
	GameObjectFamily_shutdown(ItemFamily_VA) = 0u;
	GameObjectFamily_version(ItemFamily_VA) = 0u;
	GameObjectFamily_type_count(ItemFamily_VA) = 6u;
	SpyCapsule_Register(family);
	family = ItemFamily_VA;
	NoseconePickup_Register(family);
	family = ItemFamily_VA;
	ZenCratesPickup_Register(family);
	family = ItemFamily_VA;
	ZenCratesMunitionsPickup_Register(family);
	family = ItemFamily_VA;
	PunyHumanPickup_Register(family);
	family = ItemFamily_VA;
	TrainingBeacon_Register(family);
	definition = ItemFamily_VA;
	family = 6u;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
}

/* The Item family's shutdown: one call of DoNothing for each of its six types' shutdowns, all of them
   empty. */
void ItemFamilyShutdown(void)
{
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
}

/* Reads an item from a file (GameObjectLoad), for every item type but Item 4. Hands back its handle. */
uint32_t Item_Load(uint32_t file, uint32_t type)
{
	uint32_t buffer = 0, count = 0, data = 0, eax = 0, esi = 0, family = 0, ignored = 0, ignored_2 = 0, size = 0, type_2 = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x1Cu;
	saved_type = type;
	esi = file;
	x86_rep_stos32(g_esp, 0u, 7u);
	count = 1u;
	buffer = g_esp;
	file = esi;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	count = 1u;
	buffer = g_esp + 0xCu;
	file = esi;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	size = 0x1Cu;
	data = g_esp;
	type_2 = saved_type;
	family = 6u;
	file = esi;
	MEM32(g_esp + 0x18u) = 0u;
	eax = GameObjectCreateInFile(file, family, type_2, data, size);
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* The TrainingBeacon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TrainingBeacon_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t clear = 0, data_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, time_2 = 0, transform = 0;
	uint32_t saved_object = 0;
	uint32_t t1 = 0;

	saved_object = object;
	eax = state;
	esi = entry;
	ecx = GameObjectEntry_handle(esi);
	ebx = 1u;
	if (eax != 0x7FFFu)
	{
		if (eax != 0u)
		{
			if (eax != ebx)
			{
				if (eax != 2u || GameObjectMessage_id(message) != 0xFFFDu)
				{
					eax = 0u;
					return eax;
				}
				Item_flags(object) |= ebx;
				eax = ebx;
				return eax;
			}
			eax = GameObjectMessage_id(message);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				edi = data;
				time_2 = time;
				data_2 = edi;
				SceneObjectAttach(object, data_2, time_2);
				if (MEM32(edi) == 0u)
				{
					eax = ebx;
					return eax;
				}
				GameObjectEntry_flags(esi) |= ebx;
				GameObjectEntry_next_state(esi) = 0;
				eax = ebx;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00105946u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		eax = GameObjectMessage_id(message);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			edi = data;
			data_2 = edi;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(edi + 8u) == 0u)
			{
				eax = ebx;
				return eax;
			}
			eax = GameObjectEntry_flags(esi) | ebx;
			GameObjectEntry_next_state(esi) = ebx;
			GameObjectEntry_flags(esi) = eax;
			eax = ebx;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		Item_flags(eax) &= ~2u;
		set = 0u;
		handle = Item_scene(eax);
		x86_call(vcSceneObjectChangeFlags_entry, 0x001058D4u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = ebx;
		return eax;
	}
	eax = GameObjectMessage_id(message);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			edi = object;
			data_2 = data;
			object = edi;
			GameObjectInitTransform(object, data_2);
			t1 = Item_present(edi);
			eax = GameObjectEntry_flags(esi);
			if (t1 != 0u)
			{
				GameObjectEntry_next_state(esi) = ebx;
				GameObjectEntry_flags(esi) = eax | ebx;
				eax = ebx;
				return eax;
			}
			GameObjectEntry_flags(esi) = eax | ebx;
			GameObjectEntry_next_state(esi) = 0;
			eax = ebx;
			return eax;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectSetTransformFrom(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax == 0xF003u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectGetTransformInto(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax != 0xF006u)
				{
					eax = 0u;
					return eax;
				}
				eax = ebx;
				MEM32(data) = Item_scene(object);
				return eax;
			}
			edx = Item_scene(object);
			clear = 0u;
			set = 0x14u;
			handle = edx;
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010584Cu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		esi = object;
		handle = Item_scene(esi);
		x86_call(vcObjectRelease_entry, 0x00105824u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		Item_scene(esi) = 0u;
		eax = ebx;
		return eax;
	}
	handle = TrainingBeaconSceneObject;
	eax = x86_call(vcObjectClone_entry, 0x001057B6u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	eax = ebx;
	Item_spec(ecx) = TrainingBeaconSpec_VA;
	return eax;
}

/* The TrainingBeacon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TrainingBeacon_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0;

	name = TrainingBeaconText_VA;
	eax = vcObjectGetFirstReference(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	TrainingBeaconSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x001059CCu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* The TrainingBeacon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TrainingBeacon_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = TrainingBeaconSceneObject;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x001059DBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	TrainingBeaconSceneObject = 0u;
	return eax;
}

/* Registers the TrainingBeacon type (Item 5), its asset training beacon: fills its GameObjectType and
   stores it in its family. */
void TrainingBeacon_Register(uint32_t family)
{
	GameObjectType_size(TrainingBeaconType_VA) = 0x5Cu;
	GameObjectType_startup(TrainingBeaconType_VA) = 0x1059B0u;
	GameObjectType_shutdown(TrainingBeaconType_VA) = 0x1059D0u;
	GameObjectType_state_machine(TrainingBeaconType_VA) = 0x105780u;
	GameObjectType_load(TrainingBeaconType_VA) = 0xD7910u;
	GameObjectType_collect(TrainingBeaconType_VA) = 0x147480u;
	GameObjectType_version(TrainingBeaconType_VA) = 0u;
	GameObjectType_flags(TrainingBeaconType_VA) = 1u;
	GameObjectFamily_types(family)[5] = TrainingBeaconType_VA;
	ItemSpec_hit_points(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_radius(TrainingBeaconSpec_VA) = 0u;
	MEM32(TrainingBeaconSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_hit_points(TrainingBeaconSpec_VA) = TrainingBeaconConstants_VA;
	ItemSpec_radius(TrainingBeaconSpec_VA) = ItemConstants_radius_VA(TrainingBeaconConstants_VA);
	MEM32(TrainingBeaconSpec_VA + 0x8u) = ItemConstants_unused_VA(TrainingBeaconConstants_VA);
}

/* copies Male01Pilot3Text into the object's +0x5C name buffer, points the object at the 0x2272EC text
   table and the GameObjectPlaceOnLocalGridStartMotion callback, and sets the +0xE flag from the object's
   +0x4C pointer. */
void PunyHumanPickupInitialize(uint32_t data, uint32_t object, uint32_t entry)
{
	uint8_t ecx = 0;
	uint32_t data_2 = 0, eax = 0, ecx_2 = 0, edx = 0, object_2 = 0;

	data_2 = data;
	object_2 = object;
	GameObjectInitTransform(object_2, data_2);
	eax = Male01Pilot3Text_VA;
	edx = object + 0x5Cu - Male01Pilot3Text_VA;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	eax = Item_present(object);
	Item_motions(object) = PunyHumanPickupMotions_VA;
	GameObjectEntry_update(entry) = 0x105A90u;
	if (eax != 0u)
	{
		ecx_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx_2;
		return;
	}
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* The PunyHumanPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PunyHumanPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t clear = 0, data_2 = 0, data_3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, object_handle = 0, set = 0, time_2 = 0, transform = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = state;
	eax = message;
	edi = entry;
	ecx = GameObjectEntry_handle(edi);
	ebx = 1u;
	if (edx != 0x7FFFu)
	{
		if (edx != 0u)
		{
			if (edx != ebx)
			{
				if (edx != 0x14u)
				{
					eax = 0u;
					return eax;
				}
				eax = GameObjectMessage_id(eax);
				if (eax == 0xFFFDu)
				{
					Item_flags(object) |= ebx;
					GameObjectEntry_timer(edi) = ebx;
					eax = ebx;
					return eax;
				}
				if (eax != 0xFFFBu)
				{
					eax = 0u;
					return eax;
				}
				handle = ecx;
				GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
				eax = ebx;
				return eax;
			}
			eax = GameObjectMessage_id(eax);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				esi = data;
				time_2 = time;
				data_3 = esi;
				SceneObjectAttach(object, data_3, time_2);
				if (MEM32(esi) == 0u)
				{
					eax = ebx;
					return eax;
				}
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				eax = ebx;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00105CBFu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		eax = GameObjectMessage_id(eax);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			esi = data;
			data_3 = esi;
			GameObjectCreateAttachedSceneObject(object, data_3);
			if (MEM32(esi + 8u) == 0u)
			{
				eax = ebx;
				return eax;
			}
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			eax = ebx;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		Item_flags(eax) &= ~2u;
		set = edx;
		handle = Item_scene(eax);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00105C51u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = ebx;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			data_2 = data;
			object_2 = object;
			PunyHumanPickupInitialize(data_2, object_2, edi);
			eax = ebx;
			return eax;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectSetTransformFrom(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax == 0xF003u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectGetTransformInto(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax != 0xF006u)
				{
					eax = 0u;
					return eax;
				}
				eax = ebx;
				MEM32(data) = Item_scene(object);
				return eax;
			}
			edx = Item_scene(object);
			clear = 0u;
			set = 0x14u;
			handle = edx;
			x86_call(vcSceneObjectChangeFlags_entry, 0x00105BCEu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		esi = object;
		handle = Item_scene(esi);
		x86_call(vcObjectRelease_entry, 0x00105BA6u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		Item_scene(esi) = 0u;
		eax = ebx;
		return eax;
	}
	handle = PunyHumanPickupModel;
	eax = x86_call(vcObjectClone_entry, 0x00105B59u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	eax = ebx;
	Item_spec(ecx) = PunyHumanPickupSpec_VA;
	return eax;
}

/* The PunyHumanPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PunyHumanPickup_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, name_2 = 0, set = 0, type = 0;

	name = Male01Pilot3Text_VA;
	eax = vcMultiSubObjectCreateByName(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	PunyHumanPickupModel = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00105D5Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	name_2 = PhCheerText_VA;
	type = 9u;
	PunyHumanPickupUnused(0) = 0xFFFFFFFFu;
	eax = x86_call(vcObjectGet_entry, 0x00105D72u, 2, type, name_2);
	name_2 = PunyHumanPickupPhIdleText_VA;
	type = 9u;
	PunyHumanPickupMotions(0) = eax;
	eax = x86_call(vcObjectGet_entry, 0x00105D83u, 2, type, name_2);
	name_2 = PhScareText_VA;
	type = 9u;
	PunyHumanPickupMotions(1) = eax;
	eax = x86_call(vcObjectGet_entry, 0x00105D94u, 2, type, name_2);
	PunyHumanPickupMotions(2) = eax;
	return eax;
}

/* The PunyHumanPickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t PunyHumanPickup_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = PunyHumanPickupModel;
	x86_call(vcObjectRelease_entry, 0x00105DABu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = PunyHumanPickupMotions(0);
	PunyHumanPickupModel = 0u;
	x86_call(vcObjectRelease_entry, 0x00105DC1u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = PunyHumanPickupMotions(1);
	x86_call(vcObjectRelease_entry, 0x00105DCDu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = PunyHumanPickupMotions(2);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00105DD8u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	return eax;
}

/* resolves the handle, makes a text object with vcMultiSubObjectCreateByName, swaps the object's +0x54
   vcObject, copies the passed string into the +0x5C name buffer, and applies its scene flags and user. */
void PilotTextSetText(uint32_t object_handle, uint32_t name)
{
	uint8_t ecx = 0;
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, name_2 = 0, position = 0, set = 0, user = 0;
	uint32_t saved_name = 0;

	saved_name = name;
	ebp = object_handle;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_name;
	name_2 = edi;
	eax = vcMultiSubObjectCreateByName(name_2);
	ebx = eax;
	if (ebx == 0u)
		return;
	eax = Item_scene(esi);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00105E24u, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
	Item_scene(esi) = ebx;
	eax = edi;
	edx = esi + 0x5Cu - edi;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	position = esi + 0xCu;
	matrix = esi + 0x18u;
	handle = Item_scene(esi);
	SceneObjectSetTransform(handle, matrix, position);
	clear = 0x1014u;
	set = 0u;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x00105E5Cu, 3, handle, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	user = ebp;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectSetUser_entry, 0x00105E66u, 2, handle, user);
	groups = 0x20u;
	handle = Item_scene(esi);
	vcSceneObjectSetCollisionGroups(handle, groups);
}

/* Reads an object of the PunyHumanPickup type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PunyHumanPickup_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, object_handle = 0, to = 0;

	ebx = file;
	edi = version;
	file = ebx;
	eax = Item_Load(file, type);
	esi = eax;
	if (edi == 0u)
	{
		eax = esi;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	edi = eax + 0x5Cu;
	bytes = 0x40u;
	to = edi;
	file = ebx;
	x86_call(vcFileReadBytes_entry, 0x00105EC9u, 3, file, to, bytes);
	name = edi;
	object_handle = esi;
	PilotTextSetText(object_handle, name);
	eax = esi;
	return eax;
}

/* Registers the PunyHumanPickup type (Item 4), the levels' Item.PunyHuman: a pilot, Male01Pilot3, with
   the animations ph idle, ph cheer and ph scare: fills its GameObjectType and stores it in its family. */
void PunyHumanPickup_Register(uint32_t family)
{
	GameObjectType_version(PunyHumanPickupType_VA) = 1u;
	GameObjectType_flags(PunyHumanPickupType_VA) = 1u;
	GameObjectType_size(PunyHumanPickupType_VA) = 0x9Cu;
	GameObjectType_startup(PunyHumanPickupType_VA) = 0x105D40u;
	GameObjectType_shutdown(PunyHumanPickupType_VA) = 0x105DA0u;
	GameObjectType_state_machine(PunyHumanPickupType_VA) = 0x105B20u;
	GameObjectType_load(PunyHumanPickupType_VA) = 0x105E80u;
	GameObjectType_collect(PunyHumanPickupType_VA) = 0x147480u;
	GameObjectFamily_types(family)[4] = PunyHumanPickupType_VA;
	ItemSpec_hit_points(PunyHumanPickupSpec_VA) = 0u;
	ItemSpec_radius(PunyHumanPickupSpec_VA) = 0u;
	MEM32(PunyHumanPickupSpec_VA + 0x8u) = 0u;
	PunyHumanPickupMotions(0) = 0u;
	PunyHumanPickupMotions(1) = 0u;
	ItemSpec_blast(PunyHumanPickupSpec_VA) = 0u;
	ItemSpec_hit_points(PunyHumanPickupSpec_VA) = PunyHumanPickupConstants_VA;
	ItemSpec_radius(PunyHumanPickupSpec_VA) = ItemConstants_radius_VA(PunyHumanPickupConstants_VA);
	MEM32(PunyHumanPickupSpec_VA + 0x8u) = ItemConstants_unused_VA(PunyHumanPickupConstants_VA);
	ItemSpec_blast(PunyHumanPickupSpec_VA) = PunyHumanPickupBlast_VA;
	PunyHumanPickupMotions(2) = 0u;
}

/* The ZenCratesMunitionsPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCratesMunitionsPickup_Startup(void)
{
	uint32_t clear = 0, eax = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, name_2 = 0, set = 0, type = 0;

	name = ZenCratesMunitionsPickupText_VA;
	eax = vcMultiSubObjectCreateByName(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	ZenCratesMunitionsPickupModel = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00105FACu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	name_2 = PickupNodeText_VA;
	handle = ZenCratesMunitionsPickupModel;
	eax = ObjectFindEmbeddedChildIndex(handle, name_2);
	type = 4u;
	family = 4u;
	ZenCratesMunitionsPickupPickupNode = eax;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The ZenCratesMunitionsPickup type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenCratesMunitionsPickup_Shutdown(void)
{
	uint32_t eax = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, type = 0;

	handle = ZenCratesMunitionsPickupModel;
	x86_call(vcObjectRelease_entry, 0x00105FDBu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	type = 4u;
	family = 4u;
	ZenCratesMunitionsPickupModel = 0u;
	x86_call(GameObjectTypeRelease, 0x00105FEEu, 2, family, type);
	eax = g_eax;
	ignored_3 = g_edx;
	return eax;
}

/* Calls GameObjectInitTransform, sets the pickup's visible flag at edi+0xE and edi+0x10 from
   MEM32(esi+0x4C), gives the scene object at esi+0x54 its user with vcSceneObjectSetUser, computes the
   pickup node offset through SceneObjectGetAttachedTransform with ZenCratesMunitionsPickupPickupNode
   into esi+0x3C, and installs GameObjectPlaceOnLocalGridFromRef at edi+8 as the update callback. */
void ZenCratesMunitionsPickupUpdateState(uint32_t eax, uint32_t pickup, uint32_t edx, uint32_t entry)
{
	uint32_t data = 0, eax_2 = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, object = 0, position = 0, slot = 0, user = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f1 = 0, t1 = 0;

	data = eax;
	esi = pickup;
	ebx = edx;
	object = esi;
	g_esp = g_esp - 0x30u;
	GameObjectInitTransform(object, data);
	eax_2 = Item_present(esi);
	Item_flags(esi) |= 4u;
	if (eax_2 != 0u)
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
	}
	else
	{
		eax_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 0;
		GameObjectEntry_flags(entry) = eax_2;
	}
	user = ebx;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectSetUser_entry, 0x00106050u, 2, handle, user);
	position = g_esp;
	matrix = g_esp + 0xCu;
	slot = ZenCratesMunitionsPickupPickupNode;
	handle = Item_scene(esi);
	SceneObjectGetAttachedTransform(handle, slot, matrix, position, &ignored, &ignored_2);
	stack_38 = g_esp;
	stack = esi + 0xCu;
	stack_3C = esi + 0x3Cu;
	ebx = stack;
	ecx = stack_38;
	eax_2 = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	GameObjectEntry_update(entry) = 0x1067C0u;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesMunitionsPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesMunitionsPickup_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t box = 0, clear = 0, data_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, object_handle = 0, parent = 0, pickup = 0, position = 0, scale = 0, set = 0, time_2 = 0, time_3 = 0, transform = 0, type = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	ecx = state;
	eax = message;
	edi = entry;
	edx = GameObjectEntry_handle(edi);
	ebx = 1u;
	if (ecx != 0x7FFFu)
	{
		if (ecx != 0u)
		{
			if (ecx != ebx)
			{
				if (ecx != 2u)
				{
					eax = 0u;
					return eax;
				}
				eax = GameObjectMessage_id(eax);
				if (eax != 0xFFFDu)
				{
					if (eax != 0xFFFBu)
					{
						eax = 0u;
						return eax;
					}
					handle = edx;
					GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
					eax = ebx;
					return eax;
				}
				eax = object;
				box = 0u;
				matrix = eax + 0x18u;
				position = eax + 0xCu;
				scale = 0u;
				node = 0xFFFFFFFFu;
				parent = Item_scene(eax);
				type = 4u;
				Item_flags(eax) |= ebx;
				EffectCreateInstance(type, parent, node, scale, position, matrix, box, &ignored, &ignored_2);
				GameObjectEntry_timer(edi) = ebx;
				eax = ebx;
				return eax;
			}
			eax = GameObjectMessage_id(eax);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				esi = data;
				time_3 = time;
				data_2 = esi;
				SceneObjectAttach(object, data_2, time_3);
				if (MEM32(esi) == 0u)
				{
					eax = ebx;
					return eax;
				}
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				eax = ebx;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00106290u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		eax = GameObjectMessage_id(eax);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			esi = data;
			data_2 = esi;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(esi + 8u) == 0u)
			{
				eax = ebx;
				return eax;
			}
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			eax = ebx;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		set = ecx;
		handle = Item_scene(eax);
		Item_flags(eax) &= ~2u;
		x86_call(vcSceneObjectChangeFlags_entry, 0x00106222u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = ebx;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			eax = data;
			pickup = object;
			ZenCratesMunitionsPickupUpdateState(eax, pickup, edx, edi);
			eax = ebx;
			return eax;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					transform = data;
					object_handle = edx;
					GameObjectSetTransformFrom(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax == 0xF003u)
				{
					transform = data;
					object_handle = edx;
					GameObjectGetTransformInto(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (eax == 0xF006u)
				{
					MEM32(data) = Item_scene(object);
					eax = ebx;
					return eax;
				}
				if (eax != 0xF001u)
				{
					eax = 0u;
					return eax;
				}
				time_2 = data;
				GameObjectTickLifetimeTimer(ebp, object, time_2, &eax, &ebx, &edi);
				if (eax == 0u)
				{
					eax = ebx;
					return eax;
				}
				MEM32(edi + 0x10u) = MEM32(edi + 0x10u) | ebx;
				MEM16(edi + 0xEu) = 2u;
				eax = ebx;
				return eax;
			}
			ecx = Item_scene(object);
			clear = 0u;
			set = 0x14u;
			handle = ecx;
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010616Eu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		esi = object;
		handle = Item_scene(esi);
		x86_call(vcObjectRelease_entry, 0x00106146u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		Item_scene(esi) = 0u;
		eax = ebx;
		return eax;
	}
	handle = ZenCratesMunitionsPickupModel;
	eax = x86_call(vcObjectClone_entry, 0x001060F9u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	eax = ebx;
	Item_spec(ecx) = ZenCratesMunitionsPickupSpec_VA;
	return eax;
}

/* Registers the ZenCratesMunitionsPickup type (Item 3), its asset zen_crates_munitions_pickup: fills its
   GameObjectType and stores it in its family. */
void ZenCratesMunitionsPickup_Register(uint32_t family)
{
	GameObjectType_size(ZenCratesMunitionsPickupType_VA) = 0x5Cu;
	GameObjectType_startup(ZenCratesMunitionsPickupType_VA) = 0x105F90u;
	GameObjectType_shutdown(ZenCratesMunitionsPickupType_VA) = 0x105FD0u;
	GameObjectType_state_machine(ZenCratesMunitionsPickupType_VA) = 0x1060C0u;
	GameObjectType_load(ZenCratesMunitionsPickupType_VA) = 0xD7910u;
	GameObjectType_collect(ZenCratesMunitionsPickupType_VA) = 0x147480u;
	GameObjectType_version(ZenCratesMunitionsPickupType_VA) = 0u;
	GameObjectType_flags(ZenCratesMunitionsPickupType_VA) = 1u;
	GameObjectFamily_types(family)[3] = ZenCratesMunitionsPickupType_VA;
	ItemSpec_hit_points(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ItemSpec_radius(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ZenCratesMunitionsPickupBlast(0) = 0u;
	MEM32(ZenCratesMunitionsPickupSpec_VA + 0x8u) = 0u;
	ZenCratesMunitionsPickupBlast(1) = 0u;
	ItemSpec_blast(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ZenCratesMunitionsPickupBlast(2) = 0u;
	ItemSpec_hit_points(ZenCratesMunitionsPickupSpec_VA) = ZenCratesMunitionsPickupConstants_VA;
	ItemSpec_radius(ZenCratesMunitionsPickupSpec_VA) = ItemConstants_radius_VA(ZenCratesMunitionsPickupConstants_VA);
	MEM32(ZenCratesMunitionsPickupSpec_VA + 0x8u) = ItemConstants_unused_VA(ZenCratesMunitionsPickupConstants_VA);
	ZenCratesMunitionsPickupBlast(0) = ZenCratesMunitionsPickupBlastConstants_VA;
	ZenCratesMunitionsPickupBlast(1) = ZenCratesMunitionsPickupBlastConstants_VA + 0x4u;
	ZenCratesMunitionsPickupBlast(2) = ZenCratesMunitionsPickupBlastConstants_VA + 0x8u;
	ItemSpec_blast(ZenCratesMunitionsPickupSpec_VA) = ZenCratesMunitionsPickupBlast_VA;
}

/* The ZenCratesPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCratesPickup_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, name_2 = 0, set = 0;

	name = ZenCratesPickupText_VA;
	eax = vcMultiSubObjectCreateByName(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	ZenCratesPickupModel = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010641Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	name_2 = PickupNodeText_VA;
	handle = ZenCratesPickupModel;
	eax = ObjectFindEmbeddedChildIndex(handle, name_2);
	ZenCratesPickupPickupNode = eax;
	return eax;
}

/* The ZenCratesPickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ZenCratesPickup_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ZenCratesPickupModel;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x0010644Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ZenCratesPickupModel = 0u;
	return eax;
}

/* Calls GameObjectInitTransform, sets the pickup's visible flag at edi+0xE and edi+0x10 from
   MEM32(esi+0x4C), computes the pickup node offset through SceneObjectGetAttachedTransform with the node
   at 0x2273E0 into esi+0x3C, and installs GameObjectPlaceOnLocalGridFromRef at edi+8 as the update
   callback. */
void ZenCratesPickupUpdateState(uint32_t eax, uint32_t pickup, uint32_t entry)
{
	uint32_t data = 0, eax_2 = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, object = 0, position = 0, slot = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f1 = 0, t1 = 0;

	data = eax;
	esi = pickup;
	object = esi;
	g_esp = g_esp - 0x30u;
	GameObjectInitTransform(object, data);
	if (Item_present(esi) != 0u)
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
	}
	else
	{
		eax_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 0;
		GameObjectEntry_flags(entry) = eax_2;
	}
	position = g_esp;
	matrix = g_esp + 0xCu;
	slot = ZenCratesPickupPickupNode;
	handle = Item_scene(esi);
	SceneObjectGetAttachedTransform(handle, slot, matrix, position, &ignored, &ignored_2);
	stack_38 = g_esp;
	stack = esi + 0xCu;
	stack_3C = esi + 0x3Cu;
	ebx = stack;
	ecx = stack_38;
	eax_2 = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	GameObjectEntry_update(entry) = 0x1067C0u;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t clear = 0, data_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, pickup = 0, set = 0, time_2 = 0, transform = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = state;
	edx = message;
	edi = entry;
	ecx = GameObjectEntry_handle(edi);
	ebx = 1u;
	if (eax != 0x7FFFu)
	{
		if (eax != 0u)
		{
			if (eax != ebx)
			{
				if (eax != 2u || GameObjectMessage_id(edx) != 0xFFFDu)
				{
					eax = 0u;
					return eax;
				}
				Item_flags(object) |= ebx;
				eax = ebx;
				return eax;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				esi = data;
				time_2 = time;
				data_2 = esi;
				SceneObjectAttach(object, data_2, time_2);
				if (MEM32(esi) == 0u)
				{
					eax = ebx;
					return eax;
				}
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				eax = ebx;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x001066B9u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			esi = data;
			data_2 = esi;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(esi + 8u) == 0u)
			{
				eax = ebx;
				return eax;
			}
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			eax = ebx;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		Item_flags(eax) &= ~2u;
		set = 0u;
		handle = Item_scene(eax);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00106649u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = ebx;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx != 0xFFFFu)
	{
		if (edx == 0xFFF9u)
		{
			eax = data;
			pickup = object;
			ZenCratesPickupUpdateState(eax, pickup, edi);
			eax = ebx;
			return eax;
		}
		if (edx != 0xFFFEu)
		{
			if (edx != 0xFFFAu)
			{
				if (edx == 0xF000u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectSetTransformFrom(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (edx == 0xF003u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectGetTransformInto(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (edx != 0xF006u)
				{
					eax = 0u;
					return eax;
				}
				eax = ebx;
				MEM32(data) = Item_scene(object);
				return eax;
			}
			edx = Item_scene(object);
			clear = 0u;
			set = 0x14u;
			handle = edx;
			x86_call(vcSceneObjectChangeFlags_entry, 0x001065C1u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		esi = object;
		handle = Item_scene(esi);
		x86_call(vcObjectRelease_entry, 0x00106598u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		Item_scene(esi) = 0u;
		eax = ebx;
		return eax;
	}
	handle = ZenCratesPickupModel;
	eax = x86_call(vcObjectClone_entry, 0x00106549u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	eax = ebx;
	Item_spec(ecx) = ZenCratesPickupSpec_VA;
	return eax;
}

/* Registers the ZenCratesPickup type (Item 2), its asset zen_crates_pickup: fills its GameObjectType and
   stores it in its family. */
void ZenCratesPickup_Register(uint32_t family)
{
	GameObjectType_size(ZenCratesPickupType_VA) = 0x5Cu;
	GameObjectType_startup(ZenCratesPickupType_VA) = 0x106400u;
	GameObjectType_shutdown(ZenCratesPickupType_VA) = 0x106440u;
	GameObjectType_state_machine(ZenCratesPickupType_VA) = 0x106510u;
	GameObjectType_load(ZenCratesPickupType_VA) = 0xD7910u;
	GameObjectType_collect(ZenCratesPickupType_VA) = 0x147480u;
	GameObjectType_version(ZenCratesPickupType_VA) = 0u;
	GameObjectType_flags(ZenCratesPickupType_VA) = 1u;
	GameObjectFamily_types(family)[2] = ZenCratesPickupType_VA;
	ItemSpec_hit_points(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_radius(ZenCratesPickupSpec_VA) = 0u;
	MEM32(ZenCratesPickupSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_hit_points(ZenCratesPickupSpec_VA) = ZenCratesPickupConstants_VA;
	ItemSpec_radius(ZenCratesPickupSpec_VA) = ItemConstants_radius_VA(ZenCratesPickupConstants_VA);
	MEM32(ZenCratesPickupSpec_VA + 0x8u) = ItemConstants_unused_VA(ZenCratesPickupConstants_VA);
}

/* Calls GameObjectInitTransform, installs GameObjectPlaceOnLocalGridFromRef as the update callback at
   esi+8, and sets the pickup's visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void NoseconePickupUpdateState(uint32_t data, uint32_t entry, uint32_t pickup)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, object = 0;

	data_2 = data;
	object = pickup;
	GameObjectInitTransform(object, data_2);
	eax = Item_present(pickup);
	GameObjectEntry_update(entry) = 0x1067C0u;
	if (eax != 0u)
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
		return;
	}
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Reads the scene object's bounds with vcSceneObjectGetBounds, stores the bounds' vertical size at
   esi+0x40 with zero X/Z at esi+0x3C and esi+0x44, calls GameObjectCreateAttachedSceneObject, and sets
   the flag at ebx+0xE when MEM32(edi+8) is non-zero. */
void NoseconePickupSetOffsetFromBounds(uint32_t entry, uint32_t pickup, uint32_t data)
{
	uint32_t corners = 0, data_2 = 0, ecx = 0, handle = 0, object = 0;

	g_esp = g_esp - 0x18u;
	corners = g_esp;
	handle = Item_scene(pickup);
	x86_call(vcSceneObjectGetBounds_entry, 0x00106831u, 2, handle, corners);
	data_2 = data;
	object = pickup;
	Item_attach_offset(pickup)[1] = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(g_esp + 0x10u));
	Item_attach_offset_BITS(pickup)[0] = 0u;
	Item_attach_offset_BITS(pickup)[2] = 0u;
	GameObjectCreateAttachedSceneObject(object, data_2);
	if (MEM32(data + 8u) != 0u)
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
	}
	g_esp = g_esp + 0x18u;
}

/* The NoseconePickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t NoseconePickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t clear = 0, data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, entry_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, pickup = 0, pickup_2 = 0, set = 0, time_2 = 0, transform = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = state;
	edx = message;
	ebx = entry;
	ecx = GameObjectEntry_handle(ebx);
	if (eax != 0x7FFFu)
	{
		if (eax != 0u)
		{
			if (eax != 1u)
			{
				if (eax != 2u || GameObjectMessage_id(edx) != 0xFFFDu)
				{
					eax = 0u;
					return eax;
				}
				Item_flags(object) |= 1u;
				eax = 1u;
				return eax;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				esi = data;
				time_2 = time;
				data_4 = esi;
				SceneObjectAttach(object, data_4, time_2);
				if (MEM32(esi) == 0u)
				{
					eax = 1u;
					return eax;
				}
				GameObjectEntry_flags(ebx) |= 1u;
				GameObjectEntry_next_state(ebx) = 0;
				eax = 1u;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00106A2Fu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			data_3 = data;
			pickup_2 = object;
			NoseconePickupSetOffsetFromBounds(ebx, pickup_2, data_3);
			eax = 1u;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		Item_flags(eax) &= ~2u;
		set = 0u;
		handle = Item_scene(eax);
		x86_call(vcSceneObjectChangeFlags_entry, 0x001069CBu, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = 1u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx != 0xFFFFu)
	{
		if (edx != 0xFFF9u)
		{
			if (edx != 0xFFFEu)
			{
				if (edx != 0xFFFAu)
				{
					if (edx == 0xF000u)
					{
						transform = data;
						object_handle = ecx;
						GameObjectSetTransformFrom(object_handle, transform);
						eax = 1u;
						return eax;
					}
					if (edx == 0xF003u)
					{
						transform = data;
						object_handle = ecx;
						GameObjectGetTransformInto(object_handle, transform);
						eax = 1u;
						return eax;
					}
					if (edx != 0xF006u)
					{
						eax = 0u;
						return eax;
					}
					MEM32(data) = Item_scene(object);
					eax = 1u;
					return eax;
				}
				edx = Item_scene(object);
				clear = 0u;
				set = 0x14u;
				handle = edx;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00106937u, 3, handle, set, clear);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				eax = 1u;
				return eax;
			}
			esi = object;
			handle = Item_scene(esi);
			x86_call(vcObjectRelease_entry, 0x0010690Bu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			Item_scene(esi) = 0u;
			eax = 1u;
			return eax;
		}
		data_2 = data;
		pickup = object;
		entry_2 = ebx;
		NoseconePickupUpdateState(data_2, entry_2, pickup);
		eax = 1u;
		return eax;
	}
	handle = NoseconePickupSceneObject;
	eax = x86_call(vcObjectClone_entry, 0x001068B4u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = NoseconePickupSpec_VA;
	eax = 1u;
	return eax;
}

/* The NoseconePickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t NoseconePickup_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0;

	name = NoseconePickupText_VA;
	eax = vcObjectGetFirstReference(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	NoseconePickupSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106ABCu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* The NoseconePickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t NoseconePickup_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = NoseconePickupSceneObject;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00106ACBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	NoseconePickupSceneObject = 0u;
	return eax;
}

/* Registers the NoseconePickup type (Item 1), its asset nosecone_pickup: fills its GameObjectType and
   stores it in its family. */
void NoseconePickup_Register(uint32_t family)
{
	GameObjectType_size(NoseconePickupType_VA) = 0x5Cu;
	GameObjectType_startup(NoseconePickupType_VA) = 0x106AA0u;
	GameObjectType_shutdown(NoseconePickupType_VA) = 0x106AC0u;
	GameObjectType_state_machine(NoseconePickupType_VA) = 0x106880u;
	GameObjectType_load(NoseconePickupType_VA) = 0xD7910u;
	GameObjectType_collect(NoseconePickupType_VA) = 0x147480u;
	GameObjectType_version(NoseconePickupType_VA) = 0u;
	GameObjectType_flags(NoseconePickupType_VA) = 1u;
	GameObjectFamily_types(family)[1] = NoseconePickupType_VA;
	ItemSpec_hit_points(NoseconePickupSpec_VA) = 0u;
	ItemSpec_radius(NoseconePickupSpec_VA) = 0u;
	MEM32(NoseconePickupSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(NoseconePickupSpec_VA) = 0u;
	ItemSpec_hit_points(NoseconePickupSpec_VA) = NoseconePickupConstants_VA;
	ItemSpec_radius(NoseconePickupSpec_VA) = ItemConstants_radius_VA(NoseconePickupConstants_VA);
	MEM32(NoseconePickupSpec_VA + 0x8u) = ItemConstants_unused_VA(NoseconePickupConstants_VA);
}

/* Calls GameObjectInitTransform, installs GameObjectPlaceOnLocalGridFromRef as the update callback at
   esi+8, and sets the capsule's visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void SpyCapsulePickupUpdateState(uint32_t data, uint32_t entry, uint32_t capsule)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, object = 0;

	data_2 = data;
	object = capsule;
	GameObjectInitTransform(object, data_2);
	eax = Item_present(capsule);
	GameObjectEntry_update(entry) = 0x1067C0u;
	if (eax != 0u)
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
		return;
	}
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* The SpyCapsule type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpyCapsule_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t capsule = 0, clear = 0, data_2 = 0, data_3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, time_2 = 0, transform = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = state;
	edx = message;
	esi = entry;
	ecx = GameObjectEntry_handle(esi);
	ebx = 1u;
	if (eax != 0x7FFFu)
	{
		if (eax != 0u)
		{
			if (eax != ebx)
			{
				if (eax != 2u || GameObjectMessage_id(edx) != 0xFFFDu)
				{
					eax = 0u;
					return eax;
				}
				Item_flags(object) |= ebx;
				eax = ebx;
				return eax;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
				{
					eax = 0u;
					return eax;
				}
				edi = data;
				time_2 = time;
				data_3 = edi;
				SceneObjectAttach(object, data_3, time_2);
				if (MEM32(edi) == 0u)
				{
					eax = ebx;
					return eax;
				}
				GameObjectEntry_flags(esi) |= ebx;
				GameObjectEntry_next_state(esi) = 0;
				eax = ebx;
				return eax;
			}
			eax = object;
			clear = 0u;
			Item_flags(eax) |= 2u;
			set = 0x1010u;
			handle = Item_scene(eax);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00106D69u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
			{
				eax = 0u;
				return eax;
			}
			edi = data;
			data_3 = edi;
			GameObjectCreateAttachedSceneObject(object, data_3);
			if (MEM32(edi + 8u) == 0u)
			{
				eax = ebx;
				return eax;
			}
			eax = GameObjectEntry_flags(esi) | ebx;
			GameObjectEntry_next_state(esi) = ebx;
			GameObjectEntry_flags(esi) = eax;
			eax = ebx;
			return eax;
		}
		eax = object;
		clear = 0x10u;
		Item_flags(eax) &= ~2u;
		set = 0u;
		handle = Item_scene(eax);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00106CF9u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = ebx;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx != 0xFFFFu)
	{
		if (edx == 0xFFF9u)
		{
			data_2 = data;
			capsule = object;
			SpyCapsulePickupUpdateState(data_2, esi, capsule);
			eax = ebx;
			return eax;
		}
		if (edx != 0xFFFEu)
		{
			if (edx != 0xFFFAu)
			{
				if (edx == 0xF000u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectSetTransformFrom(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (edx == 0xF003u)
				{
					transform = data;
					object_handle = ecx;
					GameObjectGetTransformInto(object_handle, transform);
					eax = ebx;
					return eax;
				}
				if (edx != 0xF006u)
				{
					eax = 0u;
					return eax;
				}
				eax = ebx;
				MEM32(data) = Item_scene(object);
				return eax;
			}
			edx = Item_scene(object);
			clear = 0u;
			set = 0x14u;
			handle = edx;
			x86_call(vcSceneObjectChangeFlags_entry, 0x00106C71u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = ebx;
			return eax;
		}
		esi = object;
		handle = Item_scene(esi);
		x86_call(vcObjectRelease_entry, 0x00106C48u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		Item_scene(esi) = 0u;
		eax = ebx;
		return eax;
	}
	handle = SpyCapsuleSceneObject;
	eax = x86_call(vcObjectClone_entry, 0x00106BF9u, 1, handle);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	eax = ebx;
	Item_spec(ecx) = SpyCapsuleSpec_VA;
	return eax;
}

/* The SpyCapsule type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SpyCapsule_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0;

	name = SpyCapsuleText_VA;
	eax = vcObjectGetFirstReference(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	SpyCapsuleSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106DECu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* The SpyCapsule type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SpyCapsule_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = SpyCapsuleSceneObject;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00106DFBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	SpyCapsuleSceneObject = 0u;
	return eax;
}

/* Registers the SpyCapsule type (Item 0), its asset spy_capsule: fills its GameObjectType and stores it
   in its family. */
void SpyCapsule_Register(uint32_t family)
{
	GameObjectType_size(SpyCapsuleType_VA) = 0x5Cu;
	GameObjectType_startup(SpyCapsuleType_VA) = 0x106DD0u;
	GameObjectType_shutdown(SpyCapsuleType_VA) = 0x106DF0u;
	GameObjectType_state_machine(SpyCapsuleType_VA) = 0x106BC0u;
	GameObjectType_load(SpyCapsuleType_VA) = 0xD7910u;
	GameObjectType_collect(SpyCapsuleType_VA) = 0x147480u;
	GameObjectType_version(SpyCapsuleType_VA) = 0u;
	GameObjectType_flags(SpyCapsuleType_VA) = 1u;
	GameObjectFamily_types(family)[0] = SpyCapsuleType_VA;
	ItemSpec_hit_points(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_radius(SpyCapsuleSpec_VA) = 0u;
	MEM32(SpyCapsuleSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_hit_points(SpyCapsuleSpec_VA) = SpyCapsuleConstants_VA;
	ItemSpec_radius(SpyCapsuleSpec_VA) = ItemConstants_radius_VA(SpyCapsuleConstants_VA);
	MEM32(SpyCapsuleSpec_VA + 0x8u) = ItemConstants_unused_VA(SpyCapsuleConstants_VA);
}

void ItemFamilyRegister_entry(void)
{
	ItemFamilyRegister();
	g_esp += 4u;
}

void ItemFamilyShutdown_entry(void)
{
	ItemFamilyShutdown();
	g_esp += 4u;
}

void Item_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Item_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrainingBeacon_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TrainingBeacon_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrainingBeacon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TrainingBeacon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrainingBeacon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TrainingBeacon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrainingBeacon_Register_entry(void)
{
	TrainingBeacon_Register(ARG32(0));
	g_esp += 4u;
}

void PunyHumanPickupInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PunyHumanPickupInitialize(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PunyHumanPickup_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PunyHumanPickup_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PunyHumanPickup_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PunyHumanPickup_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PunyHumanPickup_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PunyHumanPickup_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PilotTextSetText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PilotTextSetText(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PunyHumanPickup_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PunyHumanPickup_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PunyHumanPickup_Register_entry(void)
{
	PunyHumanPickup_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCratesMunitionsPickup_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesMunitionsPickup_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesMunitionsPickup_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesMunitionsPickup_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesMunitionsPickupUpdateState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ZenCratesMunitionsPickupUpdateState(g_eax, g_ecx, g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesMunitionsPickup_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesMunitionsPickup_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesMunitionsPickup_Register_entry(void)
{
	ZenCratesMunitionsPickup_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCratesPickup_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesPickup_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesPickup_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesPickup_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesPickupUpdateState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ZenCratesPickupUpdateState(g_eax, g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesPickup_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesPickup_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesPickup_Register_entry(void)
{
	ZenCratesPickup_Register(ARG32(0));
	g_esp += 4u;
}

void NoseconePickupUpdateState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NoseconePickupUpdateState(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NoseconePickupSetOffsetFromBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NoseconePickupSetOffsetFromBounds(g_ebx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NoseconePickup_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NoseconePickup_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NoseconePickup_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NoseconePickup_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NoseconePickup_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NoseconePickup_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NoseconePickup_Register_entry(void)
{
	NoseconePickup_Register(ARG32(0));
	g_esp += 4u;
}

void SpyCapsulePickupUpdateState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpyCapsulePickupUpdateState(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpyCapsule_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpyCapsule_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpyCapsule_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpyCapsule_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpyCapsule_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpyCapsule_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpyCapsule_Register_entry(void)
{
	SpyCapsule_Register(ARG32(0));
	g_esp += 4u;
}
