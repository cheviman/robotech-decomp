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
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ItemFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(ItemFamily_VA) = ItemText_VA;
	GameObjectFamily_startup(ItemFamily_VA) = 0u;
	GameObjectFamily_shutdown(ItemFamily_VA) = 0u;
	GameObjectFamily_version(ItemFamily_VA) = 0u;
	GameObjectFamily_type_count(ItemFamily_VA) = 6u;
	SpyCapsule_Register(ItemFamily_VA);
	NoseconePickup_Register(ItemFamily_VA);
	ZenCratesPickup_Register(ItemFamily_VA);
	ZenCratesMunitionsPickup_Register(ItemFamily_VA);
	PunyHumanPickup_Register(ItemFamily_VA);
	TrainingBeacon_Register(ItemFamily_VA);
	GameObjectRegisterFamily(6u, ItemFamily_VA, &ignored, &ignored_2);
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

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t at_18;
} Item_Load_Locals;

/* Reads an item from a file (GameObjectLoad), for every item type but Item 4. Hands back its handle. */
uint32_t Item_Load(uint32_t file, uint32_t type)
{
	Item_Load_Locals *local = NULL;
	uint32_t file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0;
	uint32_t type_3 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (Item_Load_Locals *)XBOX_PTR(frame);
	type_3 = type;
	file_2 = file;
	x86_rep_stos32(frame, 0u, 7u);
	FileReadTriples(file_2, frame, 1u, &ignored, &ignored_2);
	FileReadTriples(file_2, frame + 0xCu, 1u, &ignored, &ignored_2);
	local->at_18 = 0u;
	object_handle = GameObjectCreateInFile(file_2, 6u, type_3, frame, 0x1Cu);
	g_esp = g_esp + 0x1Cu;
	return object_handle;
}

/* The TrainingBeacon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TrainingBeacon_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, ebx = 0, flags = 0, game_object_entry = 0, handle = 0, id = 0, item = 0, item_2 = 0, item_3 = 0, item_4 = 0, scene = 0, scene_3 = 0, state_2 = 0;
	uint32_t t1 = 0;

	state_2 = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				if (state_2 != 2u || GameObjectMessage_id(message) != 0xFFFDu)
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			id = GameObjectMessage_id(message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_2 = data;
				SceneObjectAttach(object, data_2, time);
				if (MEM32(data_2) == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return ebx;
			}
			item = object;
			Item_flags(item) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item), 0x1010u, 0u);
			return ebx;
		}
		id = GameObjectMessage_id(message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			data_2 = data;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(data_2 + 8u) == 0u)
				return ebx;
			flags = GameObjectEntry_flags(game_object_entry) | ebx;
			GameObjectEntry_next_state(game_object_entry) = ebx;
			GameObjectEntry_flags(game_object_entry) = flags;
			return ebx;
		}
		item = object;
		Item_flags(item) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(item), 0u, 0x10u);
		return ebx;
	}
	id = GameObjectMessage_id(message);
	if (id != 0xFFFFu)
	{
		if (id == 0xFFF9u)
		{
			item_4 = object;
			ItemInitialize(item_4, data);
			t1 = Item_present(item_4);
			flags = GameObjectEntry_flags(game_object_entry);
			if (t1 != 0u)
			{
				GameObjectEntry_next_state(game_object_entry) = ebx;
				GameObjectEntry_flags(game_object_entry) = flags | ebx;
				return ebx;
			}
			GameObjectEntry_flags(game_object_entry) = flags | ebx;
			GameObjectEntry_next_state(game_object_entry) = 0;
			return ebx;
		}
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				if (id == 0xF000u)
				{
					ItemSetTransform(handle, data);
					return ebx;
				}
				if (id == 0xF003u)
				{
					GameObjectGetTransformInto(handle, data);
					return ebx;
				}
				if (id != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			scene_3 = Item_scene(object);
			vcSceneObjectChangeFlags(scene_3, 0x14u, 0u);
			return ebx;
		}
		item_2 = object;
		vcObjectRelease(Item_scene(item_2));
		Item_scene(item_2) = 0u;
		return ebx;
	}
	scene = vcObjectClone(TrainingBeaconSceneObject);
	item_3 = object;
	Item_scene(item_3) = scene;
	Item_spec(item_3) = TrainingBeaconSpec_VA;
	return ebx;
}

/* The TrainingBeacon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TrainingBeacon_Startup(void)
{
	uint32_t eax = 0, training_beacon_scene_object = 0;

	training_beacon_scene_object = vcObjectGetFirstReference(TrainingBeaconText_VA);
	TrainingBeaconSceneObject = training_beacon_scene_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x001059CCu, 3, training_beacon_scene_object, 0x1014u, 0u);
	eax = g_eax;
	return eax;
}

/* The TrainingBeacon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TrainingBeacon_Shutdown(void)
{
	uint32_t vc_scene_object_handle = 0;

	vc_scene_object_handle = TrainingBeaconSceneObject;
	g_eax = vc_scene_object_handle;
	vc_scene_object_handle = vcObjectRelease(vc_scene_object_handle);
	TrainingBeaconSceneObject = 0u;
	return vc_scene_object_handle;
}

/* Registers the TrainingBeacon type (Item 5), its asset training beacon: fills its GameObjectType and
   stores it in its family. */
void TrainingBeacon_Register(uint32_t family)
{
	GameObjectType_size(TrainingBeaconType_VA) = 0x5Cu;
	GameObjectType_startup(TrainingBeaconType_VA) = TrainingBeacon_Startup_VA;
	GameObjectType_shutdown(TrainingBeaconType_VA) = TrainingBeacon_Shutdown_VA;
	GameObjectType_state_machine(TrainingBeaconType_VA) = TrainingBeacon_StateMachine_VA;
	GameObjectType_load(TrainingBeaconType_VA) = Item_Load_VA;
	GameObjectType_collect(TrainingBeaconType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(TrainingBeaconType_VA) = 0u;
	GameObjectType_flags(TrainingBeaconType_VA) = 1u;
	GameObjectFamily_types(family)[5] = TrainingBeaconType_VA;
	ItemSpec_hit_points(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_radius(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_unused(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_blast(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_hit_points(TrainingBeaconSpec_VA) = TrainingBeaconConstants_VA;
	ItemSpec_radius(TrainingBeaconSpec_VA) = ItemConstants_radius_VA(TrainingBeaconConstants_VA);
	ItemSpec_unused(TrainingBeaconSpec_VA) = ItemConstants_unused_VA(TrainingBeaconConstants_VA);
}

/* copies Male01Pilot3Text into the object's +0x5C name buffer, points the object at the 0x2272EC text
   table and the PunyHumanPickupUpdate callback, and sets the +0xE flag from the object's +0x4C pointer. */
void PunyHumanPickupInitialize(uint32_t data, uint32_t object, uint32_t entry)
{
	uint8_t character = 0;
	uint32_t copy_offset = 0, flags = 0, flags_2 = 0, present = 0, source = 0;

	ItemInitialize(object, data);
	source = Male01Pilot3Text_VA;
	copy_offset = object + 0x5Cu - Male01Pilot3Text_VA;
	do
	{
		character = MEM8(source);
		MEM8(copy_offset + source) = character;
		source++;
	} while (character != 0u);
	present = Item_present(object);
	Item_motions(object) = PunyHumanPickupMotions_VA;
	GameObjectEntry_update(entry) = PunyHumanPickupUpdate_VA;
	if (present != 0u)
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags_2;
		return;
	}
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

/* The PunyHumanPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PunyHumanPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_3 = 0, ebx = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, item_2 = 0, item_3 = 0, scene = 0, scene_2 = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				if (state_2 != 0x14u)
					return 0u;
				id = GameObjectMessage_id(game_object_message);
				if (id == 0xFFFDu)
				{
					Item_flags(object) |= ebx;
					GameObjectEntry_timer(game_object_entry) = ebx;
					return ebx;
				}
				if (id != 0xFFFBu)
					return 0u;
				GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
				return ebx;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_3 = data;
				SceneObjectAttach(object, data_3, time);
				if (MEM32(data_3) == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return ebx;
			}
			item = object;
			Item_flags(item) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item), 0x1010u, 0u);
			return ebx;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			data_3 = data;
			GameObjectCreateAttachedSceneObject(object, data_3);
			if (MEM32(data_3 + 8u) == 0u)
				return ebx;
			flags = GameObjectEntry_flags(game_object_entry) | ebx;
			GameObjectEntry_next_state(game_object_entry) = ebx;
			GameObjectEntry_flags(game_object_entry) = flags;
			return ebx;
		}
		item = object;
		Item_flags(item) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(item), state_2, 0x10u);
		return ebx;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id == 0xFFF9u)
		{
			PunyHumanPickupInitialize(data, object, game_object_entry);
			return ebx;
		}
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				if (id == 0xF000u)
				{
					ItemSetTransform(handle, data);
					return ebx;
				}
				if (id == 0xF003u)
				{
					GameObjectGetTransformInto(handle, data);
					return ebx;
				}
				if (id != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			scene = Item_scene(object);
			vcSceneObjectChangeFlags(scene, 0x14u, 0u);
			return ebx;
		}
		item_3 = object;
		vcObjectRelease(Item_scene(item_3));
		Item_scene(item_3) = 0u;
		return ebx;
	}
	scene_2 = vcObjectClone(PunyHumanPickupModel);
	item_2 = object;
	Item_scene(item_2) = scene_2;
	Item_spec(item_2) = PunyHumanPickupSpec_VA;
	return ebx;
}

/* The PunyHumanPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PunyHumanPickup_Startup(void)
{
	uint32_t object_handle = 0, puny_human_pickup_model = 0;

	puny_human_pickup_model = vcMultiSubObjectCreateByName(Male01Pilot3Text_VA);
	PunyHumanPickupModel = puny_human_pickup_model;
	vcSceneObjectChangeFlags(puny_human_pickup_model, 0x1014u, 0u);
	PunyHumanPickupUnused(0) = 0xFFFFFFFFu;
	object_handle = vcObjectGet(9u, PhCheerText_VA);
	PunyHumanPickupMotions(0) = object_handle;
	object_handle = vcObjectGet(9u, PunyHumanPickupPhIdleText_VA);
	PunyHumanPickupMotions(1) = object_handle;
	object_handle = vcObjectGet(9u, PhScareText_VA);
	PunyHumanPickupMotions(2) = object_handle;
	return object_handle;
}

/* The PunyHumanPickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t PunyHumanPickup_Shutdown(void)
{
	uint32_t eax = 0, handle = 0;

	vcObjectRelease(PunyHumanPickupModel);
	handle = PunyHumanPickupMotions(0);
	PunyHumanPickupModel = 0u;
	vcObjectRelease(handle);
	vcObjectRelease(PunyHumanPickupMotions(1));
	eax = PunyHumanPickupMotions(2);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	return eax;
}

/* resolves the handle, makes a text object with vcMultiSubObjectCreateByName, swaps the object's +0x54
   vcObject, copies the passed string into the +0x5C name buffer, and applies its scene flags and user. */
void PilotTextSetText(uint32_t object_handle, uint32_t name)
{
	uint8_t character = 0;
	uint32_t copy_offset = 0, ignored = 0, ignored_2 = 0, multi_sub_object_handle = 0, multi_sub_object_handle_2 = 0, name_3 = 0, puny_human_pickup = 0, puny_human_pickup_2 = 0, puny_human_pickup_handle = 0, scene_2 = 0, source = 0;

	puny_human_pickup_handle = object_handle;
	if (puny_human_pickup_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(puny_human_pickup_handle, &puny_human_pickup, &ignored, &ignored_2);
		puny_human_pickup_2 = puny_human_pickup;
	}
	else
		puny_human_pickup_2 = GameObjectLastObject;
	name_3 = name;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(name_3);
	multi_sub_object_handle_2 = multi_sub_object_handle;
	if (multi_sub_object_handle_2 == 0u)
		return;
	scene_2 = Item_scene(puny_human_pickup_2);
	if (scene_2 != 0u)
		vcObjectRelease(scene_2);
	Item_scene(puny_human_pickup_2) = multi_sub_object_handle_2;
	source = name_3;
	copy_offset = puny_human_pickup_2 + 0x5Cu - name_3;
	do
	{
		character = MEM8(source);
		MEM8(copy_offset + source) = character;
		source++;
	} while (character != 0u);
	SceneObjectSetTransform(Item_scene(puny_human_pickup_2), puny_human_pickup_2 + 0x18u, puny_human_pickup_2 + 0xCu);
	vcSceneObjectChangeFlags(Item_scene(puny_human_pickup_2), 0u, 0x1014u);
	vcSceneObjectSetUser(Item_scene(puny_human_pickup_2), puny_human_pickup_handle);
	vcSceneObjectSetCollisionGroups(Item_scene(puny_human_pickup_2), 0x20u);
}

/* Reads an object of the PunyHumanPickup type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PunyHumanPickup_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, model_name = 0, object_handle = 0, object_handle_3 = 0, puny_human_pickup = 0, version_2 = 0;

	file_2 = file;
	version_2 = version;
	object_handle = Item_Load(file_2, type);
	object_handle_3 = object_handle;
	if (version_2 == 0u)
		return object_handle_3;
	if (object_handle_3 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_3, &puny_human_pickup, &ignored, &ignored_2);
	else
		puny_human_pickup = GameObjectLastObject;
	model_name = puny_human_pickup + 0x5Cu;
	vcFileReadBytes(file_2, model_name, 0x40u);
	PilotTextSetText(object_handle_3, model_name);
	return object_handle_3;
}

/* Registers the PunyHumanPickup type (Item 4), the levels' Item.PunyHuman: a pilot, Male01Pilot3, with
   the animations ph idle, ph cheer and ph scare: fills its GameObjectType and stores it in its family. */
void PunyHumanPickup_Register(uint32_t family)
{
	GameObjectType_version(PunyHumanPickupType_VA) = 1u;
	GameObjectType_flags(PunyHumanPickupType_VA) = 1u;
	GameObjectType_size(PunyHumanPickupType_VA) = 0x9Cu;
	GameObjectType_startup(PunyHumanPickupType_VA) = PunyHumanPickup_Startup_VA;
	GameObjectType_shutdown(PunyHumanPickupType_VA) = PunyHumanPickup_Shutdown_VA;
	GameObjectType_state_machine(PunyHumanPickupType_VA) = PunyHumanPickup_StateMachine_VA;
	GameObjectType_load(PunyHumanPickupType_VA) = PunyHumanPickup_Load_VA;
	GameObjectType_collect(PunyHumanPickupType_VA) = vcDefault_ReturnZero_VA;
	GameObjectFamily_types(family)[4] = PunyHumanPickupType_VA;
	ItemSpec_hit_points(PunyHumanPickupSpec_VA) = 0u;
	ItemSpec_radius(PunyHumanPickupSpec_VA) = 0u;
	ItemSpec_unused(PunyHumanPickupSpec_VA) = 0u;
	PunyHumanPickupMotions(0) = 0u;
	PunyHumanPickupMotions(1) = 0u;
	ItemSpec_blast(PunyHumanPickupSpec_VA) = 0u;
	ItemSpec_hit_points(PunyHumanPickupSpec_VA) = PunyHumanPickupConstants_VA;
	ItemSpec_radius(PunyHumanPickupSpec_VA) = ItemConstants_radius_VA(PunyHumanPickupConstants_VA);
	ItemSpec_unused(PunyHumanPickupSpec_VA) = ItemConstants_unused_VA(PunyHumanPickupConstants_VA);
	ItemSpec_blast(PunyHumanPickupSpec_VA) = PunyHumanPickupBlast_VA;
	PunyHumanPickupMotions(2) = 0u;
}

/* The ZenCratesMunitionsPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCratesMunitionsPickup_Startup(void)
{
	uint32_t zen_crates_munitions_pickup_model = 0, zen_crates_munitions_pickup_pickup_node = 0;

	zen_crates_munitions_pickup_model = vcMultiSubObjectCreateByName(ZenCratesMunitionsPickupText_VA);
	ZenCratesMunitionsPickupModel = zen_crates_munitions_pickup_model;
	vcSceneObjectChangeFlags(zen_crates_munitions_pickup_model, 0x1014u, 0u);
	zen_crates_munitions_pickup_pickup_node = ObjectFindEmbeddedChildIndex(ZenCratesMunitionsPickupModel, PickupNodeText_VA);
	ZenCratesMunitionsPickupPickupNode = zen_crates_munitions_pickup_pickup_node;
	return GameObjectTypeUse(4u, 4u);
}

/* The ZenCratesMunitionsPickup type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenCratesMunitionsPickup_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	vcObjectRelease(ZenCratesMunitionsPickupModel);
	ZenCratesMunitionsPickupModel = 0u;
	GameObjectTypeRelease(4u, 4u, &eax, &ignored);
	return eax;
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
} ZenCratesMunitionsPickupUpdateState_Locals;

/* Calls ItemInitialize, sets the pickup's visible flag at edi+0xE and edi+0x10 from MEM32(esi+0x4C),
   gives the scene object at esi+0x54 its user with vcSceneObjectSetUser, computes the pickup node offset
   through SceneObjectGetAttachedTransform with ZenCratesMunitionsPickupPickupNode into esi+0x3C, and
   installs ItemUpdate at edi+8 as the update callback. */
void ZenCratesMunitionsPickupUpdateState(uint32_t start, uint32_t pickup, uint32_t entity_handle, uint32_t entry)
{
	ZenCratesMunitionsPickupUpdateState_Locals *local = NULL;
	uint32_t attach_offset = 0, entity_handle_2 = 0, flags = 0, flags_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, item = 0, node_position = 0, position = 0, present = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (ZenCratesMunitionsPickupUpdateState_Locals *)XBOX_PTR(frame);
	item = pickup;
	entity_handle_2 = entity_handle;
	ItemInitialize(item, start);
	present = Item_present(item);
	Item_flags(item) |= 4u;
	if (present != 0u)
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags_2;
	}
	else
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 0;
		GameObjectEntry_flags(entry) = flags;
	}
	vcSceneObjectSetUser(Item_scene(item), entity_handle_2);
	SceneObjectGetAttachedTransform(Item_scene(item), ZenCratesMunitionsPickupPickupNode, frame + 0xCu, frame, &ignored, &ignored_2);
	position = item + 0xCu;
	node_position = frame;
	attach_offset = item + 0x3Cu;
	f1 = x87_round(FLOAT_AT(position + 4u) - (double)local->position_y);
	t1 = x87_round(FLOAT_AT(position + 8u) - (double)local->position_z);
	MEMF(attach_offset) = (float)x87_round(FLOAT_AT(position) - (double)local->position_x);
	MEMF(attach_offset + 4u) = (float)f1;
	MEMF(attach_offset + 8u) = (float)t1;
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesMunitionsPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesMunitionsPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, ebx = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, item_2 = 0, item_3 = 0, scene = 0, scene_2 = 0, scene_3 = 0, scene_4 = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				if (state_2 != 2u)
					return 0u;
				id = GameObjectMessage_id(game_object_message);
				if (id != 0xFFFDu)
				{
					if (id != 0xFFFBu)
						return 0u;
					GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
					return ebx;
				}
				item_2 = object;
				scene_4 = Item_scene(item_2);
				Item_flags(item_2) |= ebx;
				EffectCreateInstance(4u, scene_4, 0xFFFFFFFFu, 0u, item_2 + 0xCu, item_2 + 0x18u, 0u, &ignored, &ignored_2);
				GameObjectEntry_timer(game_object_entry) = ebx;
				return ebx;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_2 = data;
				SceneObjectAttach(object, data_2, time);
				if (MEM32(data_2) == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return ebx;
			}
			item_2 = object;
			Item_flags(item_2) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item_2), 0x1010u, 0u);
			return ebx;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			data_2 = data;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(data_2 + 8u) == 0u)
				return ebx;
			flags = GameObjectEntry_flags(game_object_entry) | ebx;
			GameObjectEntry_next_state(game_object_entry) = ebx;
			GameObjectEntry_flags(game_object_entry) = flags;
			return ebx;
		}
		item_2 = object;
		scene_3 = Item_scene(item_2);
		Item_flags(item_2) &= ~2u;
		vcSceneObjectChangeFlags(scene_3, state_2, 0x10u);
		return ebx;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id == 0xFFF9u)
		{
			ZenCratesMunitionsPickupUpdateState(data, object, handle, game_object_entry);
			return ebx;
		}
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				if (id == 0xF000u)
				{
					ItemSetTransform(handle, data);
					return ebx;
				}
				if (id == 0xF003u)
				{
					GameObjectGetTransformInto(handle, data);
					return ebx;
				}
				if (id == 0xF006u)
				{
					MEM32(data) = Item_scene(object);
					return ebx;
				}
				if (id != 0xF001u)
					return 0u;
				eax = ZenCratesMunitionsPickupTakeDamage(object, data);
				if (eax == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 2;
				return ebx;
			}
			scene = Item_scene(object);
			vcSceneObjectChangeFlags(scene, 0x14u, 0u);
			return ebx;
		}
		item_3 = object;
		vcObjectRelease(Item_scene(item_3));
		Item_scene(item_3) = 0u;
		return ebx;
	}
	scene_2 = vcObjectClone(ZenCratesMunitionsPickupModel);
	item = object;
	Item_scene(item) = scene_2;
	Item_spec(item) = ZenCratesMunitionsPickupSpec_VA;
	return ebx;
}

/* Registers the ZenCratesMunitionsPickup type (Item 3), its asset zen_crates_munitions_pickup: fills its
   GameObjectType and stores it in its family. */
void ZenCratesMunitionsPickup_Register(uint32_t family)
{
	GameObjectType_size(ZenCratesMunitionsPickupType_VA) = 0x5Cu;
	GameObjectType_startup(ZenCratesMunitionsPickupType_VA) = ZenCratesMunitionsPickup_Startup_VA;
	GameObjectType_shutdown(ZenCratesMunitionsPickupType_VA) = ZenCratesMunitionsPickup_Shutdown_VA;
	GameObjectType_state_machine(ZenCratesMunitionsPickupType_VA) = ZenCratesMunitionsPickup_StateMachine_VA;
	GameObjectType_load(ZenCratesMunitionsPickupType_VA) = Item_Load_VA;
	GameObjectType_collect(ZenCratesMunitionsPickupType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(ZenCratesMunitionsPickupType_VA) = 0u;
	GameObjectType_flags(ZenCratesMunitionsPickupType_VA) = 1u;
	GameObjectFamily_types(family)[3] = ZenCratesMunitionsPickupType_VA;
	ItemSpec_hit_points(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ItemSpec_radius(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ZenCratesMunitionsPickupBlast(0) = 0u;
	ItemSpec_unused(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ZenCratesMunitionsPickupBlast(1) = 0u;
	ItemSpec_blast(ZenCratesMunitionsPickupSpec_VA) = 0u;
	ZenCratesMunitionsPickupBlast(2) = 0u;
	ItemSpec_hit_points(ZenCratesMunitionsPickupSpec_VA) = ZenCratesMunitionsPickupConstants_VA;
	ItemSpec_radius(ZenCratesMunitionsPickupSpec_VA) = ItemConstants_radius_VA(ZenCratesMunitionsPickupConstants_VA);
	ItemSpec_unused(ZenCratesMunitionsPickupSpec_VA) = ItemConstants_unused_VA(ZenCratesMunitionsPickupConstants_VA);
	ZenCratesMunitionsPickupBlast(0) = ZenCratesMunitionsPickupBlastConstants_VA;
	ZenCratesMunitionsPickupBlast(1) = ZenCratesMunitionsPickupBlastConstants_VA + 0x4u;
	ZenCratesMunitionsPickupBlast(2) = ZenCratesMunitionsPickupBlastConstants_VA + 0x8u;
	ItemSpec_blast(ZenCratesMunitionsPickupSpec_VA) = ZenCratesMunitionsPickupBlast_VA;
}

/* The ZenCratesPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCratesPickup_Startup(void)
{
	uint32_t zen_crates_pickup_model = 0, zen_crates_pickup_pickup_node = 0;

	zen_crates_pickup_model = vcMultiSubObjectCreateByName(ZenCratesPickupText_VA);
	ZenCratesPickupModel = zen_crates_pickup_model;
	vcSceneObjectChangeFlags(zen_crates_pickup_model, 0x1014u, 0u);
	zen_crates_pickup_pickup_node = ObjectFindEmbeddedChildIndex(ZenCratesPickupModel, PickupNodeText_VA);
	ZenCratesPickupPickupNode = zen_crates_pickup_pickup_node;
	return zen_crates_pickup_pickup_node;
}

/* The ZenCratesPickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ZenCratesPickup_Shutdown(void)
{
	uint32_t eax = 0;

	eax = ZenCratesPickupModel;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	ZenCratesPickupModel = 0u;
	return eax;
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
} ZenCratesPickupUpdateState_Locals;

/* Calls ItemInitialize, sets the pickup's visible flag at edi+0xE and edi+0x10 from MEM32(esi+0x4C),
   computes the pickup node offset through SceneObjectGetAttachedTransform with the node at 0x2273E0 into
   esi+0x3C, and installs ItemUpdate at edi+8 as the update callback. */
void ZenCratesPickupUpdateState(uint32_t start, uint32_t pickup, uint32_t entry)
{
	ZenCratesPickupUpdateState_Locals *local = NULL;
	uint32_t attach_offset = 0, flags = 0, flags_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, item = 0, node_position = 0, position = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (ZenCratesPickupUpdateState_Locals *)XBOX_PTR(frame);
	item = pickup;
	ItemInitialize(item, start);
	if (Item_present(item) != 0u)
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags;
	}
	else
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 0;
		GameObjectEntry_flags(entry) = flags_2;
	}
	SceneObjectGetAttachedTransform(Item_scene(item), ZenCratesPickupPickupNode, frame + 0xCu, frame, &ignored, &ignored_2);
	position = item + 0xCu;
	node_position = frame;
	attach_offset = item + 0x3Cu;
	f1 = x87_round(FLOAT_AT(position + 4u) - (double)local->position_y);
	t1 = x87_round(FLOAT_AT(position + 8u) - (double)local->position_z);
	MEMF(attach_offset) = (float)x87_round(FLOAT_AT(position) - (double)local->position_x);
	MEMF(attach_offset + 4u) = (float)f1;
	MEMF(attach_offset + 8u) = (float)t1;
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, ebx = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, item = 0, item_3 = 0, item_4 = 0, scene = 0, scene_2 = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				if (state_2 != 2u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_2 = data;
				SceneObjectAttach(object, data_2, time);
				if (MEM32(data_2) == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return ebx;
			}
			item = object;
			Item_flags(item) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item), 0x1010u, 0u);
			return ebx;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			data_2 = data;
			GameObjectCreateAttachedSceneObject(object, data_2);
			if (MEM32(data_2 + 8u) == 0u)
				return ebx;
			flags = GameObjectEntry_flags(game_object_entry) | ebx;
			GameObjectEntry_next_state(game_object_entry) = ebx;
			GameObjectEntry_flags(game_object_entry) = flags;
			return ebx;
		}
		item = object;
		Item_flags(item) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(item), 0u, 0x10u);
		return ebx;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id == 0xFFF9u)
		{
			ZenCratesPickupUpdateState(data, object, game_object_entry);
			return ebx;
		}
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				if (id == 0xF000u)
				{
					ItemSetTransform(handle, data);
					return ebx;
				}
				if (id == 0xF003u)
				{
					GameObjectGetTransformInto(handle, data);
					return ebx;
				}
				if (id != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			scene_2 = Item_scene(object);
			vcSceneObjectChangeFlags(scene_2, 0x14u, 0u);
			return ebx;
		}
		item_4 = object;
		vcObjectRelease(Item_scene(item_4));
		Item_scene(item_4) = 0u;
		return ebx;
	}
	scene = vcObjectClone(ZenCratesPickupModel);
	item_3 = object;
	Item_scene(item_3) = scene;
	Item_spec(item_3) = ZenCratesPickupSpec_VA;
	return ebx;
}

/* Registers the ZenCratesPickup type (Item 2), its asset zen_crates_pickup: fills its GameObjectType and
   stores it in its family. */
void ZenCratesPickup_Register(uint32_t family)
{
	GameObjectType_size(ZenCratesPickupType_VA) = 0x5Cu;
	GameObjectType_startup(ZenCratesPickupType_VA) = ZenCratesPickup_Startup_VA;
	GameObjectType_shutdown(ZenCratesPickupType_VA) = ZenCratesPickup_Shutdown_VA;
	GameObjectType_state_machine(ZenCratesPickupType_VA) = ZenCratesPickup_StateMachine_VA;
	GameObjectType_load(ZenCratesPickupType_VA) = Item_Load_VA;
	GameObjectType_collect(ZenCratesPickupType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(ZenCratesPickupType_VA) = 0u;
	GameObjectType_flags(ZenCratesPickupType_VA) = 1u;
	GameObjectFamily_types(family)[2] = ZenCratesPickupType_VA;
	ItemSpec_hit_points(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_radius(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_unused(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_blast(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_hit_points(ZenCratesPickupSpec_VA) = ZenCratesPickupConstants_VA;
	ItemSpec_radius(ZenCratesPickupSpec_VA) = ItemConstants_radius_VA(ZenCratesPickupConstants_VA);
	ItemSpec_unused(ZenCratesPickupSpec_VA) = ItemConstants_unused_VA(ZenCratesPickupConstants_VA);
}

/* Calls ItemInitialize, installs ItemUpdate as the update callback at esi+8, and sets the pickup's
   visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void NoseconePickupUpdateState(uint32_t data, uint32_t entry, uint32_t pickup)
{
	uint32_t flags = 0, flags_2 = 0, present = 0;

	ItemInitialize(pickup, data);
	present = Item_present(pickup);
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	if (present != 0u)
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags_2;
		return;
	}
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
	uint8_t gap_8[8];
	float at_10;
} NoseconePickupSetOffsetFromBounds_Locals;

/* Reads the scene object's bounds with vcSceneObjectGetBounds, stores the bounds' vertical size at
   esi+0x40 with zero X/Z at esi+0x3C and esi+0x44, calls GameObjectCreateAttachedSceneObject, and sets
   the flag at ebx+0xE when MEM32(edi+8) is non-zero. */
void NoseconePickupSetOffsetFromBounds(uint32_t entry, uint32_t pickup, uint32_t data)
{
	NoseconePickupSetOffsetFromBounds_Locals *local = NULL;
	uint32_t flags = 0, frame = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (NoseconePickupSetOffsetFromBounds_Locals *)XBOX_PTR(frame);
	vcSceneObjectGetBounds(Item_scene(pickup), frame);
	Item_attach_offset(pickup)[1] = (float)x87_round((double)local->at_4 - (double)local->at_10);
	Item_attach_offset(pickup)[0] = 0.0f;
	Item_attach_offset(pickup)[2] = 0.0f;
	GameObjectCreateAttachedSceneObject(pickup, data);
	if (MEM32(data + 8u) != 0u)
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags;
	}
	g_esp = g_esp + 0x18u;
}

/* The NoseconePickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t NoseconePickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_4 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, item = 0, item_2 = 0, item_4 = 0, scene = 0, scene_2 = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				if (state_2 != 2u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				Item_flags(object) |= 1u;
				return 1u;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_4 = data;
				SceneObjectAttach(object, data_4, time);
				if (MEM32(data_4) == 0u)
					return 1u;
				GameObjectEntry_flags(game_object_entry) |= 1u;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return 1u;
			}
			item = object;
			Item_flags(item) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item), 0x1010u, 0u);
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			NoseconePickupSetOffsetFromBounds(game_object_entry, object, data);
			return 1u;
		}
		item = object;
		Item_flags(item) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(item), 0u, 0x10u);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id != 0xFFF9u)
		{
			if (id != 0xFFFEu)
			{
				if (id != 0xFFFAu)
				{
					if (id == 0xF000u)
					{
						ItemSetTransform(handle, data);
						return 1u;
					}
					if (id == 0xF003u)
					{
						GameObjectGetTransformInto(handle, data);
						return 1u;
					}
					if (id != 0xF006u)
						return 0u;
					MEM32(data) = Item_scene(object);
					return 1u;
				}
				scene_2 = Item_scene(object);
				vcSceneObjectChangeFlags(scene_2, 0x14u, 0u);
				return 1u;
			}
			item_4 = object;
			vcObjectRelease(Item_scene(item_4));
			Item_scene(item_4) = 0u;
			return 1u;
		}
		NoseconePickupUpdateState(data, game_object_entry, object);
		return 1u;
	}
	scene = vcObjectClone(NoseconePickupSceneObject);
	item_2 = object;
	Item_scene(item_2) = scene;
	Item_spec(item_2) = NoseconePickupSpec_VA;
	return 1u;
}

/* The NoseconePickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t NoseconePickup_Startup(void)
{
	uint32_t eax = 0, nosecone_pickup_scene_object = 0;

	nosecone_pickup_scene_object = vcObjectGetFirstReference(NoseconePickupText_VA);
	NoseconePickupSceneObject = nosecone_pickup_scene_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106ABCu, 3, nosecone_pickup_scene_object, 0x1014u, 0u);
	eax = g_eax;
	return eax;
}

/* The NoseconePickup type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t NoseconePickup_Shutdown(void)
{
	uint32_t eax = 0;

	eax = NoseconePickupSceneObject;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	NoseconePickupSceneObject = 0u;
	return eax;
}

/* Registers the NoseconePickup type (Item 1), its asset nosecone_pickup: fills its GameObjectType and
   stores it in its family. */
void NoseconePickup_Register(uint32_t family)
{
	GameObjectType_size(NoseconePickupType_VA) = 0x5Cu;
	GameObjectType_startup(NoseconePickupType_VA) = NoseconePickup_Startup_VA;
	GameObjectType_shutdown(NoseconePickupType_VA) = NoseconePickup_Shutdown_VA;
	GameObjectType_state_machine(NoseconePickupType_VA) = NoseconePickup_StateMachine_VA;
	GameObjectType_load(NoseconePickupType_VA) = Item_Load_VA;
	GameObjectType_collect(NoseconePickupType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(NoseconePickupType_VA) = 0u;
	GameObjectType_flags(NoseconePickupType_VA) = 1u;
	GameObjectFamily_types(family)[1] = NoseconePickupType_VA;
	ItemSpec_hit_points(NoseconePickupSpec_VA) = 0u;
	ItemSpec_radius(NoseconePickupSpec_VA) = 0u;
	ItemSpec_unused(NoseconePickupSpec_VA) = 0u;
	ItemSpec_blast(NoseconePickupSpec_VA) = 0u;
	ItemSpec_hit_points(NoseconePickupSpec_VA) = NoseconePickupConstants_VA;
	ItemSpec_radius(NoseconePickupSpec_VA) = ItemConstants_radius_VA(NoseconePickupConstants_VA);
	ItemSpec_unused(NoseconePickupSpec_VA) = ItemConstants_unused_VA(NoseconePickupConstants_VA);
}

/* Calls ItemInitialize, installs ItemUpdate as the update callback at esi+8, and sets the capsule's
   visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void SpyCapsulePickupUpdateState(uint32_t data, uint32_t entry, uint32_t capsule)
{
	uint32_t flags = 0, flags_2 = 0, present = 0;

	ItemInitialize(capsule, data);
	present = Item_present(capsule);
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	if (present != 0u)
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags_2;
		return;
	}
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

/* The SpyCapsule type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpyCapsule_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_3 = 0, ebx = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, item = 0, item_2 = 0, item_3 = 0, scene = 0, scene_2 = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				if (state_2 != 2u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0x3E9u)
					return 0u;
				data_3 = data;
				SceneObjectAttach(object, data_3, time);
				if (MEM32(data_3) == 0u)
					return ebx;
				GameObjectEntry_flags(game_object_entry) |= ebx;
				GameObjectEntry_next_state(game_object_entry) = 0;
				return ebx;
			}
			item = object;
			Item_flags(item) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(item), 0x1010u, 0u);
			return ebx;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0x3E8u)
				return 0u;
			data_3 = data;
			GameObjectCreateAttachedSceneObject(object, data_3);
			if (MEM32(data_3 + 8u) == 0u)
				return ebx;
			flags = GameObjectEntry_flags(game_object_entry) | ebx;
			GameObjectEntry_next_state(game_object_entry) = ebx;
			GameObjectEntry_flags(game_object_entry) = flags;
			return ebx;
		}
		item = object;
		Item_flags(item) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(item), 0u, 0x10u);
		return ebx;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id == 0xFFF9u)
		{
			SpyCapsulePickupUpdateState(data, game_object_entry, object);
			return ebx;
		}
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				if (id == 0xF000u)
				{
					ItemSetTransform(handle, data);
					return ebx;
				}
				if (id == 0xF003u)
				{
					GameObjectGetTransformInto(handle, data);
					return ebx;
				}
				if (id != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			scene_2 = Item_scene(object);
			vcSceneObjectChangeFlags(scene_2, 0x14u, 0u);
			return ebx;
		}
		item_2 = object;
		vcObjectRelease(Item_scene(item_2));
		Item_scene(item_2) = 0u;
		return ebx;
	}
	scene = vcObjectClone(SpyCapsuleSceneObject);
	item_3 = object;
	Item_scene(item_3) = scene;
	Item_spec(item_3) = SpyCapsuleSpec_VA;
	return ebx;
}

/* The SpyCapsule type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SpyCapsule_Startup(void)
{
	uint32_t eax = 0, spy_capsule_scene_object = 0;

	spy_capsule_scene_object = vcObjectGetFirstReference(SpyCapsuleText_VA);
	SpyCapsuleSceneObject = spy_capsule_scene_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106DECu, 3, spy_capsule_scene_object, 0x1014u, 0u);
	eax = g_eax;
	return eax;
}

/* The SpyCapsule type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SpyCapsule_Shutdown(void)
{
	uint32_t eax = 0;

	eax = SpyCapsuleSceneObject;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	SpyCapsuleSceneObject = 0u;
	return eax;
}

/* Registers the SpyCapsule type (Item 0), its asset spy_capsule: fills its GameObjectType and stores it
   in its family. */
void SpyCapsule_Register(uint32_t family)
{
	GameObjectType_size(SpyCapsuleType_VA) = 0x5Cu;
	GameObjectType_startup(SpyCapsuleType_VA) = SpyCapsule_Startup_VA;
	GameObjectType_shutdown(SpyCapsuleType_VA) = SpyCapsule_Shutdown_VA;
	GameObjectType_state_machine(SpyCapsuleType_VA) = SpyCapsule_StateMachine_VA;
	GameObjectType_load(SpyCapsuleType_VA) = Item_Load_VA;
	GameObjectType_collect(SpyCapsuleType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(SpyCapsuleType_VA) = 0u;
	GameObjectType_flags(SpyCapsuleType_VA) = 1u;
	GameObjectFamily_types(family)[0] = SpyCapsuleType_VA;
	ItemSpec_hit_points(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_radius(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_unused(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_blast(SpyCapsuleSpec_VA) = 0u;
	ItemSpec_hit_points(SpyCapsuleSpec_VA) = SpyCapsuleConstants_VA;
	ItemSpec_radius(SpyCapsuleSpec_VA) = ItemConstants_radius_VA(SpyCapsuleConstants_VA);
	ItemSpec_unused(SpyCapsuleSpec_VA) = ItemConstants_unused_VA(SpyCapsuleConstants_VA);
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
	g_eax = ZenCratesMunitionsPickup_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
