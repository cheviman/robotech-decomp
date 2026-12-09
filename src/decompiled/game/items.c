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

/* Reads an item from a file (GameObjectLoad), for every item type but Item 4. Hands back its handle. */
uint32_t Item_Load(uint32_t file, uint32_t type)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x1Cu;
	saved_type = type;
	esi = file;
	x86_rep_stos32(g_esp, 0u, 7u);
	FileReadTriples(esi, g_esp, 1u, &ignored, &ignored_2);
	FileReadTriples(esi, g_esp + 0xCu, 1u, &ignored, &ignored_2);
	MEM32(g_esp + 0x18u) = 0u;
	eax = GameObjectCreateInFile(esi, 6u, saved_type, g_esp, 0x1Cu);
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* The TrainingBeacon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TrainingBeacon_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			eax = GameObjectMessage_id(message);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
					return 0u;
				edi = data;
				SceneObjectAttach(object, edi, time);
				if (MEM32(edi) == 0u)
					return ebx;
				GameObjectEntry_flags(esi) |= ebx;
				GameObjectEntry_next_state(esi) = 0;
				return ebx;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return ebx;
		}
		eax = GameObjectMessage_id(message);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
				return 0u;
			edi = data;
			GameObjectCreateAttachedSceneObject(object, edi);
			if (MEM32(edi + 8u) == 0u)
				return ebx;
			eax = GameObjectEntry_flags(esi) | ebx;
			GameObjectEntry_next_state(esi) = ebx;
			GameObjectEntry_flags(esi) = eax;
			return ebx;
		}
		eax = object;
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(eax), 0u, 0x10u);
		return ebx;
	}
	eax = GameObjectMessage_id(message);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			edi = object;
			ItemInitialize(edi, data);
			t1 = Item_present(edi);
			eax = GameObjectEntry_flags(esi);
			if (t1 != 0u)
			{
				GameObjectEntry_next_state(esi) = ebx;
				GameObjectEntry_flags(esi) = eax | ebx;
				return ebx;
			}
			GameObjectEntry_flags(esi) = eax | ebx;
			GameObjectEntry_next_state(esi) = 0;
			return ebx;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					ItemSetTransform(ecx, data);
					return ebx;
				}
				if (eax == 0xF003u)
				{
					GameObjectGetTransformInto(ecx, data);
					return ebx;
				}
				if (eax != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			edx = Item_scene(object);
			vcSceneObjectChangeFlags(edx, 0x14u, 0u);
			return ebx;
		}
		esi = object;
		vcObjectRelease(Item_scene(esi));
		Item_scene(esi) = 0u;
		return ebx;
	}
	eax = vcObjectClone(TrainingBeaconSceneObject);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = TrainingBeaconSpec_VA;
	return ebx;
}

/* The TrainingBeacon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TrainingBeacon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGetFirstReference(TrainingBeaconText_VA);
	TrainingBeaconSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x001059CCu, 3, eax, 0x1014u, 0u);
	eax = g_eax;
	return eax;
}

/* The TrainingBeacon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TrainingBeacon_Shutdown(void)
{
	uint32_t eax = 0;

	eax = TrainingBeaconSceneObject;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	TrainingBeaconSceneObject = 0u;
	return eax;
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
	MEM32(TrainingBeaconSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(TrainingBeaconSpec_VA) = 0u;
	ItemSpec_hit_points(TrainingBeaconSpec_VA) = TrainingBeaconConstants_VA;
	ItemSpec_radius(TrainingBeaconSpec_VA) = ItemConstants_radius_VA(TrainingBeaconConstants_VA);
	MEM32(TrainingBeaconSpec_VA + 0x8u) = ItemConstants_unused_VA(TrainingBeaconConstants_VA);
}

/* copies Male01Pilot3Text into the object's +0x5C name buffer, points the object at the 0x2272EC text
   table and the PunyHumanPickupUpdate callback, and sets the +0xE flag from the object's +0x4C pointer. */
void PunyHumanPickupInitialize(uint32_t data, uint32_t object, uint32_t entry)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ecx_2 = 0, edx = 0;

	ItemInitialize(object, data);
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
	GameObjectEntry_update(entry) = PunyHumanPickupUpdate_VA;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
					return 0u;
				eax = GameObjectMessage_id(eax);
				if (eax == 0xFFFDu)
				{
					Item_flags(object) |= ebx;
					GameObjectEntry_timer(edi) = ebx;
					return ebx;
				}
				if (eax != 0xFFFBu)
					return 0u;
				GameObjectDestroy(ecx, &ignored, &ignored_2, &ignored_3);
				return ebx;
			}
			eax = GameObjectMessage_id(eax);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
					return 0u;
				esi = data;
				SceneObjectAttach(object, esi, time);
				if (MEM32(esi) == 0u)
					return ebx;
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				return ebx;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return ebx;
		}
		eax = GameObjectMessage_id(eax);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
				return 0u;
			esi = data;
			GameObjectCreateAttachedSceneObject(object, esi);
			if (MEM32(esi + 8u) == 0u)
				return ebx;
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			return ebx;
		}
		eax = object;
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(eax), edx, 0x10u);
		return ebx;
	}
	eax = GameObjectMessage_id(eax);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			PunyHumanPickupInitialize(data, object, edi);
			return ebx;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					ItemSetTransform(ecx, data);
					return ebx;
				}
				if (eax == 0xF003u)
				{
					GameObjectGetTransformInto(ecx, data);
					return ebx;
				}
				if (eax != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			edx = Item_scene(object);
			vcSceneObjectChangeFlags(edx, 0x14u, 0u);
			return ebx;
		}
		esi = object;
		vcObjectRelease(Item_scene(esi));
		Item_scene(esi) = 0u;
		return ebx;
	}
	eax = vcObjectClone(PunyHumanPickupModel);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = PunyHumanPickupSpec_VA;
	return ebx;
}

/* The PunyHumanPickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PunyHumanPickup_Startup(void)
{
	uint32_t eax = 0;

	eax = vcMultiSubObjectCreateByName(Male01Pilot3Text_VA);
	PunyHumanPickupModel = eax;
	vcSceneObjectChangeFlags(eax, 0x1014u, 0u);
	PunyHumanPickupUnused(0) = 0xFFFFFFFFu;
	eax = vcObjectGet(9u, PhCheerText_VA);
	PunyHumanPickupMotions(0) = eax;
	eax = vcObjectGet(9u, PunyHumanPickupPhIdleText_VA);
	PunyHumanPickupMotions(1) = eax;
	eax = vcObjectGet(9u, PhScareText_VA);
	PunyHumanPickupMotions(2) = eax;
	return eax;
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
	uint8_t ecx = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_name = 0;

	saved_name = name;
	ebp = object_handle;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_name;
	eax = vcMultiSubObjectCreateByName(edi);
	ebx = eax;
	if (ebx == 0u)
		return;
	eax = Item_scene(esi);
	if (eax != 0u)
		vcObjectRelease(eax);
	Item_scene(esi) = ebx;
	eax = edi;
	edx = esi + 0x5Cu - edi;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	SceneObjectSetTransform(Item_scene(esi), esi + 0x18u, esi + 0xCu);
	vcSceneObjectChangeFlags(Item_scene(esi), 0u, 0x1014u);
	vcSceneObjectSetUser(Item_scene(esi), ebp);
	vcSceneObjectSetCollisionGroups(Item_scene(esi), 0x20u);
}

/* Reads an object of the PunyHumanPickup type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PunyHumanPickup_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	edi = version;
	eax = Item_Load(ebx, type);
	esi = eax;
	if (edi == 0u)
		return esi;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edi = eax + 0x5Cu;
	vcFileReadBytes(ebx, edi, 0x40u);
	PilotTextSetText(esi, edi);
	return esi;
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
	uint32_t eax = 0;

	eax = vcMultiSubObjectCreateByName(ZenCratesMunitionsPickupText_VA);
	ZenCratesMunitionsPickupModel = eax;
	vcSceneObjectChangeFlags(eax, 0x1014u, 0u);
	eax = ObjectFindEmbeddedChildIndex(ZenCratesMunitionsPickupModel, PickupNodeText_VA);
	ZenCratesMunitionsPickupPickupNode = eax;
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

/* Calls ItemInitialize, sets the pickup's visible flag at edi+0xE and edi+0x10 from MEM32(esi+0x4C),
   gives the scene object at esi+0x54 its user with vcSceneObjectSetUser, computes the pickup node offset
   through SceneObjectGetAttachedTransform with ZenCratesMunitionsPickupPickupNode into esi+0x3C, and
   installs ItemUpdate at edi+8 as the update callback. */
void ZenCratesMunitionsPickupUpdateState(uint32_t eax, uint32_t pickup, uint32_t edx, uint32_t entry)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f1 = 0, t1 = 0;

	esi = pickup;
	ebx = edx;
	g_esp = g_esp - 0x30u;
	ItemInitialize(esi, eax);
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
	vcSceneObjectSetUser(Item_scene(esi), ebx);
	SceneObjectGetAttachedTransform(Item_scene(esi), ZenCratesMunitionsPickupPickupNode, g_esp + 0xCu, g_esp, &ignored, &ignored_2);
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
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesMunitionsPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesMunitionsPickup_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0;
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
					return 0u;
				eax = GameObjectMessage_id(eax);
				if (eax != 0xFFFDu)
				{
					if (eax != 0xFFFBu)
						return 0u;
					GameObjectDestroy(edx, &ignored, &ignored_2, &ignored_3);
					return ebx;
				}
				eax = object;
				parent = Item_scene(eax);
				Item_flags(eax) |= ebx;
				EffectCreateInstance(4u, parent, 0xFFFFFFFFu, 0u, eax + 0xCu, eax + 0x18u, 0u, &ignored, &ignored_2);
				GameObjectEntry_timer(edi) = ebx;
				return ebx;
			}
			eax = GameObjectMessage_id(eax);
			if (eax != 0xFFFDu)
			{
				if (eax != 0x3E9u)
					return 0u;
				esi = data;
				SceneObjectAttach(object, esi, time);
				if (MEM32(esi) == 0u)
					return ebx;
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				return ebx;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return ebx;
		}
		eax = GameObjectMessage_id(eax);
		if (eax != 0xFFFDu)
		{
			if (eax != 0x3E8u)
				return 0u;
			esi = data;
			GameObjectCreateAttachedSceneObject(object, esi);
			if (MEM32(esi + 8u) == 0u)
				return ebx;
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			return ebx;
		}
		eax = object;
		handle = Item_scene(eax);
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(handle, ecx, 0x10u);
		return ebx;
	}
	eax = GameObjectMessage_id(eax);
	if (eax != 0xFFFFu)
	{
		if (eax == 0xFFF9u)
		{
			ZenCratesMunitionsPickupUpdateState(data, object, edx, edi);
			return ebx;
		}
		if (eax != 0xFFFEu)
		{
			if (eax != 0xFFFAu)
			{
				if (eax == 0xF000u)
				{
					ItemSetTransform(edx, data);
					return ebx;
				}
				if (eax == 0xF003u)
				{
					GameObjectGetTransformInto(edx, data);
					return ebx;
				}
				if (eax == 0xF006u)
				{
					MEM32(data) = Item_scene(object);
					return ebx;
				}
				if (eax != 0xF001u)
					return 0u;
				ZenCratesMunitionsPickupTakeDamage(ebp, object, data, &eax, &ebx, &edi);
				if (eax == 0u)
					return ebx;
				MEM32(edi + 0x10u) = MEM32(edi + 0x10u) | ebx;
				MEM16(edi + 0xEu) = 2u;
				return ebx;
			}
			ecx = Item_scene(object);
			vcSceneObjectChangeFlags(ecx, 0x14u, 0u);
			return ebx;
		}
		esi = object;
		vcObjectRelease(Item_scene(esi));
		Item_scene(esi) = 0u;
		return ebx;
	}
	eax = vcObjectClone(ZenCratesMunitionsPickupModel);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = ZenCratesMunitionsPickupSpec_VA;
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
	uint32_t eax = 0;

	eax = vcMultiSubObjectCreateByName(ZenCratesPickupText_VA);
	ZenCratesPickupModel = eax;
	vcSceneObjectChangeFlags(eax, 0x1014u, 0u);
	eax = ObjectFindEmbeddedChildIndex(ZenCratesPickupModel, PickupNodeText_VA);
	ZenCratesPickupPickupNode = eax;
	return eax;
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

/* Calls ItemInitialize, sets the pickup's visible flag at edi+0xE and edi+0x10 from MEM32(esi+0x4C),
   computes the pickup node offset through SceneObjectGetAttachedTransform with the node at 0x2273E0 into
   esi+0x3C, and installs ItemUpdate at edi+8 as the update callback. */
void ZenCratesPickupUpdateState(uint32_t eax, uint32_t pickup, uint32_t entry)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f1 = 0, t1 = 0;

	esi = pickup;
	g_esp = g_esp - 0x30u;
	ItemInitialize(esi, eax);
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
	SceneObjectGetAttachedTransform(Item_scene(esi), ZenCratesPickupPickupNode, g_esp + 0xCu, g_esp, &ignored, &ignored_2);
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
	GameObjectEntry_update(entry) = ItemUpdate_VA;
	g_esp = g_esp + 0x30u;
}

/* The ZenCratesPickup type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ZenCratesPickup_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
					return 0u;
				esi = data;
				SceneObjectAttach(object, esi, time);
				if (MEM32(esi) == 0u)
					return ebx;
				GameObjectEntry_flags(edi) |= ebx;
				GameObjectEntry_next_state(edi) = 0;
				return ebx;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return ebx;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
				return 0u;
			esi = data;
			GameObjectCreateAttachedSceneObject(object, esi);
			if (MEM32(esi + 8u) == 0u)
				return ebx;
			eax = GameObjectEntry_flags(edi) | ebx;
			GameObjectEntry_next_state(edi) = ebx;
			GameObjectEntry_flags(edi) = eax;
			return ebx;
		}
		eax = object;
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(eax), 0u, 0x10u);
		return ebx;
	}
	edx = GameObjectMessage_id(edx);
	if (edx != 0xFFFFu)
	{
		if (edx == 0xFFF9u)
		{
			ZenCratesPickupUpdateState(data, object, edi);
			return ebx;
		}
		if (edx != 0xFFFEu)
		{
			if (edx != 0xFFFAu)
			{
				if (edx == 0xF000u)
				{
					ItemSetTransform(ecx, data);
					return ebx;
				}
				if (edx == 0xF003u)
				{
					GameObjectGetTransformInto(ecx, data);
					return ebx;
				}
				if (edx != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			edx = Item_scene(object);
			vcSceneObjectChangeFlags(edx, 0x14u, 0u);
			return ebx;
		}
		esi = object;
		vcObjectRelease(Item_scene(esi));
		Item_scene(esi) = 0u;
		return ebx;
	}
	eax = vcObjectClone(ZenCratesPickupModel);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = ZenCratesPickupSpec_VA;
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
	MEM32(ZenCratesPickupSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(ZenCratesPickupSpec_VA) = 0u;
	ItemSpec_hit_points(ZenCratesPickupSpec_VA) = ZenCratesPickupConstants_VA;
	ItemSpec_radius(ZenCratesPickupSpec_VA) = ItemConstants_radius_VA(ZenCratesPickupConstants_VA);
	MEM32(ZenCratesPickupSpec_VA + 0x8u) = ItemConstants_unused_VA(ZenCratesPickupConstants_VA);
}

/* Calls ItemInitialize, installs ItemUpdate as the update callback at esi+8, and sets the pickup's
   visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void NoseconePickupUpdateState(uint32_t data, uint32_t entry, uint32_t pickup)
{
	uint32_t eax = 0, ecx = 0;

	ItemInitialize(pickup, data);
	eax = Item_present(pickup);
	GameObjectEntry_update(entry) = ItemUpdate_VA;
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
	uint32_t ecx = 0;

	g_esp = g_esp - 0x18u;
	vcSceneObjectGetBounds(Item_scene(pickup), g_esp);
	Item_attach_offset(pickup)[1] = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(g_esp + 0x10u));
	Item_attach_offset_BITS(pickup)[0] = 0u;
	Item_attach_offset_BITS(pickup)[2] = 0u;
	GameObjectCreateAttachedSceneObject(pickup, data);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0;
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
					return 0u;
				Item_flags(object) |= 1u;
				return 1u;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
					return 0u;
				esi = data;
				SceneObjectAttach(object, esi, time);
				if (MEM32(esi) == 0u)
					return 1u;
				GameObjectEntry_flags(ebx) |= 1u;
				GameObjectEntry_next_state(ebx) = 0;
				return 1u;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return 1u;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
				return 0u;
			NoseconePickupSetOffsetFromBounds(ebx, object, data);
			return 1u;
		}
		eax = object;
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(eax), 0u, 0x10u);
		return 1u;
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
						ItemSetTransform(ecx, data);
						return 1u;
					}
					if (edx == 0xF003u)
					{
						GameObjectGetTransformInto(ecx, data);
						return 1u;
					}
					if (edx != 0xF006u)
						return 0u;
					MEM32(data) = Item_scene(object);
					return 1u;
				}
				edx = Item_scene(object);
				vcSceneObjectChangeFlags(edx, 0x14u, 0u);
				return 1u;
			}
			esi = object;
			vcObjectRelease(Item_scene(esi));
			Item_scene(esi) = 0u;
			return 1u;
		}
		NoseconePickupUpdateState(data, ebx, object);
		return 1u;
	}
	eax = vcObjectClone(NoseconePickupSceneObject);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = NoseconePickupSpec_VA;
	return 1u;
}

/* The NoseconePickup type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t NoseconePickup_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGetFirstReference(NoseconePickupText_VA);
	NoseconePickupSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106ABCu, 3, eax, 0x1014u, 0u);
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
	MEM32(NoseconePickupSpec_VA + 0x8u) = 0u;
	ItemSpec_blast(NoseconePickupSpec_VA) = 0u;
	ItemSpec_hit_points(NoseconePickupSpec_VA) = NoseconePickupConstants_VA;
	ItemSpec_radius(NoseconePickupSpec_VA) = ItemConstants_radius_VA(NoseconePickupConstants_VA);
	MEM32(NoseconePickupSpec_VA + 0x8u) = ItemConstants_unused_VA(NoseconePickupConstants_VA);
}

/* Calls ItemInitialize, installs ItemUpdate as the update callback at esi+8, and sets the capsule's
   visible flag at esi+0xE and esi+0x10 from MEM32(edi+0x4C). */
void SpyCapsulePickupUpdateState(uint32_t data, uint32_t entry, uint32_t capsule)
{
	uint32_t eax = 0, ecx = 0;

	ItemInitialize(capsule, data);
	eax = Item_present(capsule);
	GameObjectEntry_update(entry) = ItemUpdate_VA;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
					return 0u;
				Item_flags(object) |= ebx;
				return ebx;
			}
			edx = GameObjectMessage_id(edx);
			if (edx != 0xFFFDu)
			{
				if (edx != 0x3E9u)
					return 0u;
				edi = data;
				SceneObjectAttach(object, edi, time);
				if (MEM32(edi) == 0u)
					return ebx;
				GameObjectEntry_flags(esi) |= ebx;
				GameObjectEntry_next_state(esi) = 0;
				return ebx;
			}
			eax = object;
			Item_flags(eax) |= 2u;
			vcSceneObjectChangeFlags(Item_scene(eax), 0x1010u, 0u);
			return ebx;
		}
		edx = GameObjectMessage_id(edx);
		if (edx != 0xFFFDu)
		{
			if (edx != 0x3E8u)
				return 0u;
			edi = data;
			GameObjectCreateAttachedSceneObject(object, edi);
			if (MEM32(edi + 8u) == 0u)
				return ebx;
			eax = GameObjectEntry_flags(esi) | ebx;
			GameObjectEntry_next_state(esi) = ebx;
			GameObjectEntry_flags(esi) = eax;
			return ebx;
		}
		eax = object;
		Item_flags(eax) &= ~2u;
		vcSceneObjectChangeFlags(Item_scene(eax), 0u, 0x10u);
		return ebx;
	}
	edx = GameObjectMessage_id(edx);
	if (edx != 0xFFFFu)
	{
		if (edx == 0xFFF9u)
		{
			SpyCapsulePickupUpdateState(data, esi, object);
			return ebx;
		}
		if (edx != 0xFFFEu)
		{
			if (edx != 0xFFFAu)
			{
				if (edx == 0xF000u)
				{
					ItemSetTransform(ecx, data);
					return ebx;
				}
				if (edx == 0xF003u)
				{
					GameObjectGetTransformInto(ecx, data);
					return ebx;
				}
				if (edx != 0xF006u)
					return 0u;
				MEM32(data) = Item_scene(object);
				return ebx;
			}
			edx = Item_scene(object);
			vcSceneObjectChangeFlags(edx, 0x14u, 0u);
			return ebx;
		}
		esi = object;
		vcObjectRelease(Item_scene(esi));
		Item_scene(esi) = 0u;
		return ebx;
	}
	eax = vcObjectClone(SpyCapsuleSceneObject);
	ecx = saved_object;
	Item_scene(ecx) = eax;
	Item_spec(ecx) = SpyCapsuleSpec_VA;
	return ebx;
}

/* The SpyCapsule type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SpyCapsule_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGetFirstReference(SpyCapsuleText_VA);
	SpyCapsuleSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106DECu, 3, eax, 0x1014u, 0u);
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
