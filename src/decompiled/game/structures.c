/**
 *    Name:        game/structures.c
 *    Description: the game's structures, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Registers the StructureFamily game object family (name 0x1A5C50, 2 types) via Building_Register and
   GameObjectRegisterFamily after clearing it. */
void StructureFamilyRegister(uint32_t edx)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(StructureFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(StructureFamily_VA) = StructureText_VA;
	GameObjectFamily_startup(StructureFamily_VA) = 0u;
	GameObjectFamily_shutdown(StructureFamily_VA) = 0u;
	GameObjectFamily_version(StructureFamily_VA) = 1u;
	GameObjectFamily_type_count(StructureFamily_VA) = 2u;
	Building_Register(edx, StructureFamily_VA);
	ObjectSwapStructure_Register(StructureFamily_VA);
	GameObjectRegisterFamily(5u, StructureFamily_VA, &ignored, &ignored_2);
}

/* Frees the building type table by calling BuildingTypeTableFree, then DoNothing, during
   GameSystemsShutdown. */
uint32_t BuildingTypeTableShutdown(uint32_t edx)
{
	edx = BuildingTypeTableFree(edx);
	DoNothing();
	return edx;
}

/* Whether a structure's hit points (+0x34) are over 0: ObjectHandleIsAlive's answer for a handle of the
   Structure family. */
void StructureIsAlive(uint32_t structure_handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t structure = 0, structure_handle_2 = 0;

	structure_handle_2 = structure_handle;
	if (structure_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(structure_handle_2, &structure, p_ecx, p_edx);
	else
		structure = GameObjectLastObject;
	if (structure == 0u || (double)Structure_hit_points(structure) <= 0.0f)
	{
		*p_eax = 0u;
		return;
	}
	*p_eax = 1u;
}

/* Copies twelve words from the source object's +0x24..+0x2C and +0..+0x20 fields into the destination
   object, used by SceneObjectModelsAttach. */
void SceneObjectCopyTransform(uint32_t destination, uint32_t source)
{
	uint32_t building = 0, building_2 = 0;

	building = source;
	building_2 = destination;
	Building_position(building_2)[0] = Building_rotation(building)[6];
	Building_position(building_2)[1] = Building_rotation(building)[7];
	Building_position(building_2)[2] = Building_rotation(building)[8];
	Building_rotation(building_2)[0] = Building_position(building)[0];
	Building_rotation(building_2)[1] = Building_position(building)[1];
	Building_rotation(building_2)[2] = Building_position(building)[2];
	Building_rotation(building_2)[3] = Building_rotation(building)[0];
	Building_rotation(building_2)[4] = Building_rotation(building)[1];
	Building_rotation(building_2)[5] = Building_rotation(building)[2];
	Building_rotation(building_2)[6] = Building_rotation(building)[3];
	Building_rotation(building_2)[7] = Building_rotation(building)[4];
	Building_rotation(building_2)[8] = Building_rotation(building)[5];
}

/* Reads a structure record with FileReadTriples, FileReadMatrix and vcFileReadU32, creates its game
   object with GameObjectCreateInFile, and when the record's count is positive reads the next u32 into
   the object's field 0x44 (otherwise zeroes it). */
uint32_t StructureReadFromFile(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t eax = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, object_handle_2 = 0;
	uint32_t family_version_2 = 0, type_3 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	type_3 = type;
	family_version_2 = family_version;
	file_2 = file;
	x86_rep_stos32(frame, 0u, 0xEu);
	FileReadTriples(file_2, frame, 1u, &ignored, &ignored_2);
	FileReadMatrix(file_2, frame + 0xCu);
	vcFileReadU32(file_2, frame + 0x30u);
	vcFileReadU32(file_2, frame + 0x34u);
	object_handle = GameObjectCreateInFile(file_2, 5u, type_3, frame, 0x38u);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		g_esp = g_esp + 0x38u;
		return object_handle;
	}
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored_3, &ignored_2);
	else
		eax = GameObjectLastObject;
	if ((int32_t)family_version_2 <= 0)
	{
		MEM32(eax + 0x44u) = 0u;
		g_esp = g_esp + 0x38u;
		return object_handle_2;
	}
	vcFileReadU32(file_2, eax + 0x44u);
	g_esp = g_esp + 0x38u;
	return object_handle_2;
}

/* Searches the named-object table at 0x2274E0 for one whose vcObjectGetName matches arg0 (crt_stricmp)
   and bumps its count at 0x227580, otherwise creates it with vcObjectGet(0xB, arg0), changes its scene
   flags with vcSceneObjectChangeFlags, runs vcSceneObjectSetCollisionGroups and
   vcParticleSystemStopEmitting, and stores it in the table. */
void NamedObjectPoolAcquire(uint32_t name)
{
	uint32_t eax = 0, i = 0, i_2 = 0, i_3 = 0, name_2 = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, object_name = 0;

	name_2 = name;
	i = 0u;
	for (;;)
	{
		eax = NamedObjectRow_objects(NamedObjectPool(i))[0];
		if (eax == 0u)
		{
			i++;
			if ((int32_t)i >= 0x14)
				break;
			continue;
		}
		object_name = vcObjectGetName(eax);
		eax = x86_call(crt_stricmp, 0x00106EDBu, 2, object_name, name_2);
		if (eax == 0u)
		{
			NamedObjectPoolCounts(i) = NamedObjectPoolCounts(i) + 1u;
			i_2 = 1u;
			eax = NamedObjectRow_objects_VA(NamedObjectPool(i)) + 0x4u;
			while (MEM32(eax) != 0u)
			{
				eax += 4u;
				i_2++;
				if ((int32_t)i_2 >= 2)
					return;
			}
			object_handle_2 = vcObjectGet(0xBu, name_2);
			object_handle_3 = object_handle_2;
			vcSceneObjectChangeFlags(object_handle_3, 0x14u, 0u);
			vcSceneObjectSetCollisionGroups(object_handle_3, 8u);
			vcParticleSystemStopEmitting(object_handle_3);
			MEM32((i_2 + i * 2u) * 4u + NamedObjectPool_VA) = object_handle_3;
			return;
		}
		i++;
		if ((int32_t)i >= 0x14)
			break;
	}
	i_3 = 0u;
	while (NamedObjectRow_objects(NamedObjectPool(i_3))[0] != 0u)
	{
		i_3++;
		if ((int32_t)i_3 >= 0x14)
			return;
	}
	object_handle_2 = vcObjectGet(0xBu, name_2);
	object_handle = object_handle_2;
	vcSceneObjectChangeFlags(object_handle, 0x14u, 0u);
	vcSceneObjectSetCollisionGroups(object_handle, 8u);
	vcParticleSystemStopEmitting(object_handle);
	eax = NamedObjectPoolCounts(i_3);
	NamedObjectRow_objects(NamedObjectPool(i_3))[0] = object_handle;
	NamedObjectPoolCounts(i_3) = eax + 1u;
}

/* Searches the global named-object table at 0x2274E0/0x227580 for an entry whose vcObjectGetName matches
   arg0, decrements that entry's count, and once it reaches zero releases both of the entry's objects
   with vcObjectRelease. */
void NamedObjectPoolRelease(uint32_t name)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, i = 0, named_object_pool_count_entry = 0, object_name = 0;
	uint32_t name_2 = 0;
	uint32_t t1 = 0;

	name_2 = name;
	ebx = NamedObjectPool_VA;
	named_object_pool_count_entry = NamedObjectPoolCounts_VA;
	do
	{
		i = 0u;
		esi = ebx;
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				object_name = vcObjectGetName(eax);
				eax = x86_call(crt_stricmp, 0x00106FDEu, 2, object_name, name_2);
				if (eax == 0u)
				{
					MEM32(named_object_pool_count_entry) = MEM32(named_object_pool_count_entry) - 1u;
					break;
				}
			}
			esi += 4u;
			i++;
		} while ((int32_t)i < 2);
		if ((int32_t)MEM32(named_object_pool_count_entry) <= 0)
		{
			esi = ebx;
			edi = 2u;
			do
			{
				vcObjectRelease(MEM32(esi));
				MEM32(esi) = 0u;
				t1 = edi;
				edi = t1 - 1u;
				esi += 4u;
			} while (t1 != 1u);
		}
		ebx += 8u;
		named_object_pool_count_entry += 4u;
	} while ((int32_t)named_object_pool_count_entry < 0x2275D0);
}

/* Initializes a scene object (eax) from a template (ecx): copies the floats at source +0x30/+0x34 into
   +0x34/+0x38, clears the model name strings at +0x48/+0x8C and the objects at +0x88/+0xCC, sets +0x3C
   to 1 and +0x150/+0x154 to 1000, and stores -1 in entry's +0x18. */
void SceneObjectModelInit(uint32_t object, uint32_t data, uint32_t entry)
{
	ObjectSwapStructure_hit_points(object) = StructureStart_hit_points(data);
	ObjectSwapStructure_part_hit_points(object) = StructureStart_part_hit_points(data);
	MEM32(object + 0x40u) = 0u;
	MEM8(ObjectSwapStructure_primary_model_name_VA(object)) = 0u;
	ObjectSwapStructure_primary_model(object) = 0u;
	MEM8(ObjectSwapStructure_secondary_model_name_VA(object)) = 0u;
	ObjectSwapStructure_secondary_model(object) = 0u;
	MEM8(ObjectSwapStructure_effect_name_VA(object)) = 0u;
	MEM8(ObjectSwapStructure_swap_effect_name_VA(object)) = 0u;
	MEM32(object + 0x3Cu) = 1u;
	ObjectSwapStructure_effect_timer(object) = 0x3E8;
	ObjectSwapStructure_swap_effect_timer(object) = 0x3E8;
	GameObjectEntry_timer(entry) = -1;
}

/* Takes the damage of message 0xF001 from the structure's hit points; at none left, asks for its state
   0. */
void ObjectSwapStructureTakeDamage(uint32_t object_swap_structure, uint32_t game_object_entry, uint32_t data)
{
	uint32_t flags = 0;
	double hit_points = 0;

	if (!((double)ObjectSwapStructure_hit_points(object_swap_structure) <= 0.0f))
	{
		hit_points = x87_round((double)ObjectSwapStructure_hit_points(object_swap_structure) - FLOAT_AT(data + 8u));
		ObjectSwapStructure_hit_points(object_swap_structure) = (float)hit_points;
		if (hit_points <= 0.0f)
		{
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 0;
			GameObjectEntry_flags(game_object_entry) = flags;
		}
	}
}

/* Clears the object's model state by releasing the objects at +0x88 and +0xCC with vcObjectRelease and
   the pooled name entries at +0xD0 and +0x110 via NamedObjectPoolRelease, zeroing each field. */
void SceneObjectModelClear(uint32_t object)
{
	uint8_t eax = 0;
	uint32_t ebx = 0, effect_name = 0, esi = 0, primary_model = 0, secondary_model = 0;

	esi = object;
	primary_model = ObjectSwapStructure_primary_model(esi);
	ebx = 0u;
	if (primary_model != 0u)
	{
		vcObjectRelease(primary_model);
		ObjectSwapStructure_primary_model(esi) = ebx;
		MEM8(ObjectSwapStructure_primary_model_name_VA(esi)) = ebx;
	}
	secondary_model = ObjectSwapStructure_secondary_model(esi);
	if (secondary_model != ebx)
	{
		vcObjectRelease(secondary_model);
		ObjectSwapStructure_secondary_model(esi) = ebx;
		MEM8(ObjectSwapStructure_secondary_model_name_VA(esi)) = ebx;
	}
	effect_name = esi + 0xD0u;
	if (MEM8(ObjectSwapStructure_effect_name_VA(esi)) != ebx)
	{
		NamedObjectPoolRelease(effect_name);
		MEM8(effect_name) = ebx;
	}
	eax = MEM8(ObjectSwapStructure_swap_effect_name_VA(esi));
	esi += 0x110u;
	if (eax != ebx)
	{
		NamedObjectPoolRelease(esi);
		MEM8(esi) = ebx;
	}
}

/* Calls SceneObjectCopyTransform on the object and re-attaches its +0x88 and +0xCC model objects to arg1
   via SceneObjectSetTransform. */
void SceneObjectModelsAttach(uint32_t object, uint32_t transform)
{
	uint32_t object_swap_structure = 0, primary_model = 0, secondary_model = 0;

	object_swap_structure = object;
	SceneObjectCopyTransform(object_swap_structure, transform);
	primary_model = ObjectSwapStructure_primary_model(object_swap_structure);
	if (primary_model != 0u)
		SceneObjectSetTransform(primary_model, transform, transform + 0x24u);
	secondary_model = ObjectSwapStructure_secondary_model(object_swap_structure);
	if (secondary_model != 0u)
		SceneObjectSetTransform(secondary_model, transform, transform + 0x24u);
}

/* Sets the primary model name at +0x48 and, when non-empty, clones the object returned by
   vcObjectGetFirstReference into +0x88, applies vcSceneObjectChangeFlags, attaches it with
   SceneObjectSetTransform and assigns the handle with vcSceneObjectSetUser. */
void ObjectSwapStructureSetPrimaryModel(uint32_t object_handle, uint32_t model_name)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, model_name_2 = 0, object_handle_2 = 0, object_handle_3 = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_handle = 0, primary_model = 0, primary_model_name = 0;

	object_swap_structure_handle = object_handle;
	if (object_swap_structure_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_swap_structure_handle, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	model_name_2 = model_name;
	primary_model_name = object_swap_structure_2 + 0x48u;
	eax = x86_call(crt_stricmp, 0x001071C2u, 2, primary_model_name, model_name_2);
	if (eax == 0u)
		return;
	x86_call(crt_strncpy, 0x001071D6u, 3, primary_model_name, model_name_2, 0x40u);
	primary_model = ObjectSwapStructure_primary_model(object_swap_structure_2);
	if (primary_model != 0u)
	{
		vcObjectRelease(primary_model);
		ObjectSwapStructure_primary_model(object_swap_structure_2) = 0u;
	}
	if (MEM8(primary_model_name) != 0u)
	{
		object_handle_2 = vcObjectGetFirstReference(primary_model_name);
		object_handle_3 = object_handle_2;
		if (object_handle_3 == 0u)
			return;
		primary_model = vcObjectClone(object_handle_3);
		ObjectSwapStructure_primary_model(object_swap_structure_2) = primary_model;
		if (primary_model != 0u)
		{
			vcSceneObjectChangeFlags(primary_model, 0u, 0x14u);
			vcSceneObjectSetCollisionGroups(ObjectSwapStructure_primary_model(object_swap_structure_2), 8u);
			SceneObjectSetTransform(ObjectSwapStructure_primary_model(object_swap_structure_2), object_swap_structure_2 + 0xCu, object_swap_structure_2);
			vcSceneObjectSetUser(ObjectSwapStructure_primary_model(object_swap_structure_2), object_swap_structure_handle);
		}
		vcObjectRelease(object_handle_3);
	}
}

/* Sets the secondary model name at +0x8C and, when non-empty, clones the object returned by
   vcObjectGetFirstReference into +0xCC, applies vcSceneObjectChangeFlags and attaches it with
   SceneObjectSetTransform. */
void ObjectSwapStructureSetSecondaryModel(uint32_t object_handle, uint32_t model_name)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, model_name_2 = 0, object_handle_2 = 0, object_handle_3 = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_handle = 0, secondary_model = 0, secondary_model_name = 0;

	object_swap_structure_handle = object_handle;
	if (object_swap_structure_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_swap_structure_handle, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	model_name_2 = model_name;
	secondary_model_name = object_swap_structure_2 + 0x8Cu;
	eax = x86_call(crt_stricmp, 0x001072A3u, 2, secondary_model_name, model_name_2);
	if (eax == 0u)
		return;
	x86_call(crt_strncpy, 0x001072B7u, 3, secondary_model_name, model_name_2, 0x40u);
	secondary_model = ObjectSwapStructure_secondary_model(object_swap_structure_2);
	if (secondary_model != 0u)
	{
		vcObjectRelease(secondary_model);
		ObjectSwapStructure_secondary_model(object_swap_structure_2) = 0u;
	}
	if (MEM8(secondary_model_name) != 0u)
	{
		object_handle_2 = vcObjectGetFirstReference(secondary_model_name);
		object_handle_3 = object_handle_2;
		if (object_handle_3 != 0u)
		{
			secondary_model = vcObjectClone(object_handle_3);
			ObjectSwapStructure_secondary_model(object_swap_structure_2) = secondary_model;
			if (secondary_model != 0u)
			{
				vcSceneObjectChangeFlags(secondary_model, 0x14u, 0u);
				vcSceneObjectSetCollisionGroups(ObjectSwapStructure_secondary_model(object_swap_structure_2), 8u);
				SceneObjectSetTransform(ObjectSwapStructure_secondary_model(object_swap_structure_2), object_swap_structure_2 + 0xCu, object_swap_structure_2);
			}
			vcObjectRelease(object_handle_3);
		}
	}
}

/* Sets the pooled name at +0xD0 and, when non-empty, calls NamedObjectPoolAcquire to register that name
   in the named-object pool. */
void ObjectSwapStructureSetEffectName(uint32_t object_handle, uint32_t name)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, name_3 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	name_3 = name;
	esi = eax + 0xD0u;
	eax = x86_call(crt_stricmp, 0x0010736Fu, 2, esi, name_3);
	if (eax != 0u)
	{
		x86_call(crt_strncpy, 0x0010737Fu, 3, esi, name_3, 0x40u);
		if (MEM8(esi) != 0u)
			NamedObjectPoolAcquire(esi);
	}
}

/* Looks up the game object for object_handle with GameObjectFromHandle and, if its 0x40-byte name at
   offset 0x110 differs from name by crt_stricmp, copies name in with crt_strncpy and calls
   NamedObjectPoolAcquire when the first byte is set. */
void ObjectSwapStructureSetSwapEffectName(uint32_t object_handle, uint32_t name)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, name_3 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	name_3 = name;
	esi = eax + 0x110u;
	eax = x86_call(crt_stricmp, 0x001073CFu, 2, esi, name_3);
	if (eax != 0u)
	{
		x86_call(crt_strncpy, 0x001073DFu, 3, esi, name_3, 0x40u);
		if (MEM8(esi) != 0u)
			NamedObjectPoolAcquire(esi);
	}
}

/* Walks the 0x14-entry object table at 0x2274E0 comparing each object's vcObjectGetName with
   crt_stricmp, resolving entries through vcClassByType and vcObjectCacheHandle/vcObjectCacheData, and
   returns the matching handle whose 0xEC flag has bit 0x20 set. */
uint32_t NamedObjectPoolFindIdle(uint32_t eax)
{
	uint32_t eax_2 = 0, ecx = 0, edi = 0, esi = 0, i = 0, named_object_pool_index = 0, object_name = 0, vc_class = 0;

	esi = eax;
	named_object_pool_index = 0u;
	for (;;)
	{
		eax_2 = NamedObjectRow_objects(NamedObjectPool(named_object_pool_index))[0];
		if (eax_2 != 0u)
		{
			object_name = vcObjectGetName(eax_2);
			eax_2 = x86_call(crt_stricmp, 0x0010742Bu, 2, object_name, esi);
			if (eax_2 == 0u)
				break;
		}
		named_object_pool_index++;
		if ((int32_t)named_object_pool_index >= 0x14)
			return 0u;
	}
	edi = vcObjectCacheHandle;
	ecx = vcObjectCacheData;
	i = 0u;
	esi = NamedObjectPool(named_object_pool_index);
	for (;;)
	{
		eax_2 = MEM32(esi);
		if (eax_2 != 0u)
		{
			if (eax_2 == edi)
			{
				eax_2 = ecx;
				if (eax_2 != 0u && (MEM8(eax_2 + 0xECu) & 0x20u) != 0u)
					break;
			}
			else if ((eax_2 & ~0xFFFFFFu) == 0u)
			{
				edi = eax_2;
				vc_class = vcClassByType(eax_2 >> 16);
				vcObjectCacheHandle = edi;
				ecx = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
				vcObjectCacheData = ecx;
				eax_2 = ecx;
				if (eax_2 != 0u && (MEM8(eax_2 + 0xECu) & 0x20u) != 0u)
					break;
			}
		}
		esi += 4u;
		i++;
		if ((int32_t)i >= 2)
			return 0u;
	}
	return MEM32((i + named_object_pool_index * 2u) * 4u + NamedObjectPool_VA);
}

typedef volatile struct
{
	float at_0[3];
	float rotation[9];
	float hit_points;
	float part_hit_points;
} ObjectSwapStructureClone_Locals;

/* Creates a game object with GameObjectCreate from the class bits of the source handle and copies the
   source object's fields onto it via ObjectSwapStructureSetSecondaryModel (+0x8C),
   ObjectSwapStructureSetPrimaryModel (+0x48), ObjectSwapStructureSetEffectName (+0xD0),
   ObjectSwapStructureSetSwapEffectName (+0x110), +0x154 and +0x150. */
void ObjectSwapStructureClone(uint32_t data, uint32_t source_handle, uint32_t message_data)
{
	ObjectSwapStructureClone_Locals *local = NULL;
	uint32_t ebp = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, object_handle_3 = 0, object_swap_structure = 0, object_swap_structure_2 = 0;
	uint32_t message_data_2 = 0;
	float part_hit_points = 0, position = 0, position_2 = 0, rotation = 0, rotation_2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (ObjectSwapStructureClone_Locals *)XBOX_PTR(frame);
	message_data_2 = message_data;
	x86_rep_stos32(frame, 0u, 0xEu);
	part_hit_points = ObjectSwapStructure_part_hit_points(data);
	local->hit_points = ObjectSwapStructure_hit_points(data);
	position = ObjectSwapStructure_position(data)[0];
	local->part_hit_points = part_hit_points;
	position_2 = ObjectSwapStructure_position(data)[1];
	local->at_0[0] = position;
	position = ObjectSwapStructure_position(data)[2];
	local->at_0[1] = position_2;
	rotation = ObjectSwapStructure_rotation(data)[0];
	local->at_0[2] = position;
	rotation_2 = ObjectSwapStructure_rotation(data)[1];
	local->rotation[0] = rotation;
	rotation = ObjectSwapStructure_rotation(data)[2];
	local->rotation[1] = rotation_2;
	rotation_2 = ObjectSwapStructure_rotation(data)[3];
	local->rotation[2] = rotation;
	rotation = ObjectSwapStructure_rotation(data)[4];
	local->rotation[3] = rotation_2;
	rotation_2 = ObjectSwapStructure_rotation(data)[5];
	local->rotation[4] = rotation;
	rotation = ObjectSwapStructure_rotation(data)[6];
	local->rotation[5] = rotation_2;
	rotation_2 = ObjectSwapStructure_rotation(data)[7];
	local->rotation[6] = rotation;
	rotation = ObjectSwapStructure_rotation(data)[8];
	local->rotation[7] = rotation_2;
	local->rotation[8] = rotation;
	GameObjectCreate(((int32_t)source_handle >> 18) & 0x1Fu, ((int32_t)source_handle >> 11) & 0x7Fu, frame, 0x38u, &object_handle, &ignored, &ignored_2);
	object_handle_3 = object_handle;
	MEM32(message_data_2 + 4u) = object_handle_3;
	if (object_handle_3 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_3, &object, &ignored, &ignored_2);
		ebp = object;
	}
	else
		ebp = GameObjectLastObject;
	if (source_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(source_handle, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	ObjectSwapStructureSetSecondaryModel(object_handle_3, object_swap_structure_2 + 0x8Cu);
	ObjectSwapStructureSetPrimaryModel(object_handle_3, object_swap_structure_2 + 0x48u);
	ObjectSwapStructureSetEffectName(object_handle_3, object_swap_structure_2 + 0xD0u);
	ObjectSwapStructureSetSwapEffectName(object_handle_3, object_swap_structure_2 + 0x110u);
	MEM32(ebp + 0x154u) = ObjectSwapStructure_swap_effect_timer(object_swap_structure_2);
	MEM32(ebp + 0x150u) = ObjectSwapStructure_effect_timer(object_swap_structure_2);
	g_esp = g_esp + 0x38u;
}

/* Finds a scene object by the name at offset 0xD0 with NamedObjectPoolFindIdle, stores its handle at
   offset 0x158, and when found marks it with vcSceneObjectChangeFlags and links it through
   SceneObjectSetTransform, vcParticleSystemStartEmitting and vcParticleSystemSetCount. */
void SceneObjectAttachByName(uint32_t object, uint32_t entry)
{
	uint32_t eax = 0, ebx = 0, edx = 0, game_object_entry = 0, vc_class = 0, vc_object_cache_handle = 0;

	game_object_entry = entry;
	eax = object + 0xD0u;
	eax = NamedObjectPoolFindIdle(eax);
	vc_object_cache_handle = eax;
	MEM32(object + 0x158u) = vc_object_cache_handle;
	if (vc_object_cache_handle == 0u)
	{
		GameObjectEntry_timer(game_object_entry) = MEM32(object + 0x150u);
		return;
	}
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		SceneObjectSetTransform(vc_object_cache_handle, object + 0xCu, object);
		vcSceneObjectChangeFlags(vc_object_cache_handle, 0u, 4u);
		vcParticleSystemStartEmitting(vc_object_cache_handle);
		edx = MEM32(ebx + 0x178u);
		vcParticleSystemSetCount(edx, vc_object_cache_handle, edx);
		GameObjectEntry_timer(game_object_entry) = MEM32(object + 0x150u);
		return;
	}
	if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		SceneObjectSetTransform(vc_object_cache_handle, object + 0xCu, object);
		vcSceneObjectChangeFlags(vc_object_cache_handle, 0u, 4u);
		vcParticleSystemStartEmitting(vc_object_cache_handle);
		edx = MEM32(ebx + 0x178u);
		vcParticleSystemSetCount(edx, vc_object_cache_handle, edx);
		GameObjectEntry_timer(game_object_entry) = MEM32(object + 0x150u);
		return;
	}
	vc_class = vcClassByType(vc_object_cache_handle >> 16);
	vcObjectCacheHandle = vc_object_cache_handle;
	ebx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = ebx;
	SceneObjectSetTransform(vc_object_cache_handle, object + 0xCu, object);
	vcSceneObjectChangeFlags(vc_object_cache_handle, 0u, 4u);
	vcParticleSystemStartEmitting(vc_object_cache_handle);
	edx = MEM32(ebx + 0x178u);
	vcParticleSystemSetCount(edx, vc_object_cache_handle, edx);
	GameObjectEntry_timer(game_object_entry) = MEM32(object + 0x150u);
}

/* The ObjectSwapStructure's answer to its 0xFFFD in state 1: clears the flags of its scene objects at
   +0x88 and +0xCC, finds the one named at +0x110 with NamedObjectPoolFindIdle and creates it
   (SceneObjectSetTransform), and activates or deactivates the object at +0x158. */
void ObjectSwapStructureSwap(uint32_t structure, uint32_t entry)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, effect = 0, game_object_entry = 0, primary_model = 0, secondary_model = 0, vc_class = 0;

	primary_model = ObjectSwapStructure_primary_model(structure);
	game_object_entry = entry;
	ebx = 0u;
	if (primary_model != 0u)
		vcSceneObjectChangeFlags(primary_model, 0x14u, ebx);
	secondary_model = ObjectSwapStructure_secondary_model(structure);
	if (secondary_model != ebx)
	{
		vcSceneObjectChangeFlags(secondary_model, ebx, 0x14u);
		SceneObjectSetTransform(ObjectSwapStructure_secondary_model(structure), structure + 0xCu, structure);
	}
	effect = ObjectSwapStructure_effect(structure);
	if (effect != ebx)
	{
		vcParticleSystemStopEmitting(effect);
		ObjectSwapStructure_effect(structure) = ebx;
	}
	eax = structure + 0x110u;
	eax = NamedObjectPoolFindIdle(eax);
	edi = eax;
	ObjectSwapStructure_swap_effect(structure) = edi;
	if (edi == ebx)
	{
		GameObjectEntry_timer(game_object_entry) = ObjectSwapStructure_swap_effect_timer(structure);
		return;
	}
	if (edi == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		SceneObjectSetTransform(edi, structure + 0xCu, structure);
		vcSceneObjectChangeFlags(edi, 0u, 4u);
		edx = vcParticleSystemStartEmitting(edi);
		vcParticleSystemSetCount(edx, edi, MEM32(ebx + 0x178u));
		GameObjectEntry_timer(game_object_entry) = ObjectSwapStructure_swap_effect_timer(structure);
		return;
	}
	if ((edi & ~0xFFFFFFu) != 0u)
	{
		SceneObjectSetTransform(edi, structure + 0xCu, structure);
		vcSceneObjectChangeFlags(edi, 0u, 4u);
		edx = vcParticleSystemStartEmitting(edi);
		vcParticleSystemSetCount(edx, edi, MEM32(ebx + 0x178u));
		GameObjectEntry_timer(game_object_entry) = ObjectSwapStructure_swap_effect_timer(structure);
		return;
	}
	vc_class = vcClassByType(edi >> 16);
	vcObjectCacheHandle = edi;
	ebx = MEM32((edi & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = ebx;
	SceneObjectSetTransform(edi, structure + 0xCu, structure);
	vcSceneObjectChangeFlags(edi, 0u, 4u);
	edx = vcParticleSystemStartEmitting(edi);
	vcParticleSystemSetCount(edx, edi, MEM32(ebx + 0x178u));
	GameObjectEntry_timer(game_object_entry) = ObjectSwapStructure_swap_effect_timer(structure);
}

/* The ObjectSwapStructure type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectSwapStructure_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, object_swap_structure = 0, object_swap_structure_3 = 0, state_2 = 0, swap_effect = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	state_2 = state;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				ObjectSwapStructureSwap(object, game_object_entry);
				return 1u;
			}
			if (id != 0xFFFBu)
				return 0u;
			object_swap_structure_3 = object;
			swap_effect = ObjectSwapStructure_swap_effect(object_swap_structure_3);
			if (swap_effect != 0u)
			{
				vcParticleSystemStopEmitting(swap_effect);
				ObjectSwapStructure_swap_effect(object_swap_structure_3) = 0u;
			}
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			SceneObjectAttachByName(object, game_object_entry);
			return 1u;
		}
		if (id != 0xFFFBu)
			return 0u;
		GameObjectEntry_flags(game_object_entry) |= 1u;
		GameObjectEntry_next_state(game_object_entry) = 1;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0xF001u)
		{
			object_swap_structure = object;
			ObjectSwapStructureTakeDamage(object_swap_structure, game_object_entry, data);
			return 1u;
		}
		if (id == 0xF000u)
		{
			SceneObjectModelsAttach(object, data);
			return 1u;
		}
		if (id == 0xFFFAu)
		{
			SceneObjectModelClear(object);
			return 1u;
		}
		if (id == 0xF004u)
		{
			ObjectSwapStructureClone(object_2, handle, data);
			return 1u;
		}
		if (id == 0xF006u)
			return 1u;
		return 0u;
	}
	SceneObjectModelInit(object, data, game_object_entry);
	return 1u;
}

/* Reads an object of the ObjectSwapStructure type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectSwapStructure_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t ebx = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, structure_handle = 0, structure_handle_2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	file_2 = file;
	structure_handle = StructureReadFromFile(file_2, type, family_version);
	structure_handle_2 = structure_handle;
	if (structure_handle_2 == 0u)
	{
		g_esp = g_esp + 0x40u;
		return structure_handle;
	}
	if (structure_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(structure_handle_2, &object, &ignored, &ignored_2);
		ebx = object;
	}
	else
		ebx = GameObjectLastObject;
	vcFileReadU32(file_2, ebx + 0x150u);
	vcFileReadU32(file_2, ebx + 0x154u);
	vcFileReadBytes(file_2, frame, 0x40u);
	ObjectSwapStructureSetPrimaryModel(structure_handle_2, frame);
	vcFileReadBytes(file_2, frame, 0x40u);
	ObjectSwapStructureSetSecondaryModel(structure_handle_2, frame);
	vcFileReadBytes(file_2, frame, 0x40u);
	ObjectSwapStructureSetEffectName(structure_handle_2, frame);
	vcFileReadBytes(file_2, frame, 0x40u);
	ObjectSwapStructureSetSwapEffectName(structure_handle_2, frame);
	g_esp = g_esp + 0x40u;
	return structure_handle_2;
}

/* Registers the ObjectSwapStructure type (Structure 1), the levels' Structure.ObjectSwap: fills its
   GameObjectType and stores it in its family. */
void ObjectSwapStructure_Register(uint32_t family)
{
	GameObjectType_size(ObjectSwapStructureType_VA) = 0x160u;
	GameObjectType_startup(ObjectSwapStructureType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ObjectSwapStructureType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ObjectSwapStructureType_VA) = ObjectSwapStructure_StateMachine_VA;
	GameObjectType_load(ObjectSwapStructureType_VA) = ObjectSwapStructure_Load_VA;
	GameObjectType_collect(ObjectSwapStructureType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(ObjectSwapStructureType_VA) = 0u;
	GameObjectType_flags(ObjectSwapStructureType_VA) = 1u;
	GameObjectFamily_types(family)[1] = ObjectSwapStructureType_VA;
	x86_rep_stos32(NamedObjectPool_VA, 0u, 0x28u);
	x86_rep_stos32(NamedObjectPoolCounts_VA, 0u, 0x14u);
}

/* Looks up a building type by its name string in the global table at 0x227664 (count at 0x227660,
   0x1AC4-byte records), returning the matching index or appending the name and returning the new index,
   or 0xFFFFFFFF when the table is full. */
uint32_t BuildingTypeFindOrAddIndex(uint32_t type_name)
{
	uint32_t carry = 0;
	uint8_t ebx = 0, ecx_2 = 0, edx = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, i = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	edi = BuildingModelCount;
	i = 0u;
	if ((int32_t)edi > 0)
	{
		eax = BuildingTypes;
		do
		{
			ecx = type_name;
			esi = eax;
			for (;;)
			{
				ebx = MEM8(ecx);
				edx = (uint8_t)ebx;
				t1 = MEM8(esi);
				carry = ebx < t1;
				if (ebx != t1)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				if (edx != 0u)
				{
					ebx = MEM8(ecx + 1u);
					edx = (uint8_t)ebx;
					t3 = MEM8(esi + 1u);
					carry = ebx < t3;
					if (ebx != t3)
					{
						t2 = ecx - ecx - carry;
						carry = x86_carry_sub32(ecx, ecx, carry);
						ecx = t2 + 1u - carry;
						break;
					}
					ecx += 2u;
					esi += 2u;
					if (edx != 0u)
						continue;
				}
				ecx = 0u;
				break;
			}
			if (ecx == 0u)
				return i;
			i++;
			eax += 0x1AC4u;
		} while ((int32_t)i < (int32_t)edi);
	}
	esi = edi + 1u;
	if (esi == 0x20u)
		return 0xFFFFFFFFu;
	eax = type_name;
	edx_2 = edi * 0x1AC4u + BuildingTypes - eax;
	do
	{
		ecx_2 = MEM8(eax);
		MEM8(edx_2 + eax) = ecx_2;
		eax++;
	} while (ecx_2 != 0u);
	eax = esi;
	BuildingModelCount = eax;
	eax--;
	return eax;
}

/* Copies 0x30 bytes of a building definition from ecx into eax, stores time at +0x30, copies
   +0x30/+0x34, and resets runtime fields (+0x40, +0x44, +0x54, +0x488, +0x58, +0x59, +0x480, +0x484,
   +0x48C, +0x490..+0x493) to their initial values, setting entry+0x18 to -1. */
void BuildingInitialize(uint32_t building, uint32_t data, uint32_t entry, uint32_t time)
{
	Building_position(building)[0] = StructureStart_position(data)[0];
	Building_position(building)[1] = StructureStart_position(data)[1];
	Building_position(building)[2] = StructureStart_position(data)[2];
	Building_rotation(building)[0] = StructureStart_rotation(data)[0];
	Building_rotation(building)[1] = StructureStart_rotation(data)[1];
	Building_rotation(building)[2] = StructureStart_rotation(data)[2];
	Building_rotation(building)[3] = StructureStart_rotation(data)[3];
	Building_rotation(building)[4] = StructureStart_rotation(data)[4];
	Building_rotation(building)[5] = StructureStart_rotation(data)[5];
	Building_rotation(building)[6] = StructureStart_rotation(data)[6];
	Building_rotation(building)[7] = StructureStart_rotation(data)[7];
	Building_rotation(building)[8] = StructureStart_rotation(data)[8];
	Building_start_time(building) = time;
	Building_hit_points(building) = StructureStart_hit_points(data);
	Building_part_hit_points(building) = StructureStart_part_hit_points(data);
	Building_child(building) = 0u;
	MEM32(building + 0x44u) = 0u;
	Building_destroy_done(building) = 0u;
	Building_destroyed(building) = 0u;
	Building_groups_spawned(building) = 0;
	Building_kept_group(building) = -1;
	Building_formation_group(building) = -1;
	Building_formation_slot(building) = -1;
	Building_variants(building)[0] = 1u;
	Building_variants(building)[1] = 1u;
	Building_variants(building)[2] = 1u;
	Building_variants(building)[3] = 1u;
	Building_marker_hidden(building) = 1u;
	GameObjectEntry_timer(entry) = -1;
}

/* On the first call sets +0x54, clears bit 4 of the object at +0x50, calls EffectCreateInstance with
   0x57 and sets a 0xFA0 timer; afterwards sets +0x488 and destroys the object with GameObjectDestroy,
   clearing +0x8 and setting +0x18 to -1. */
void BuildingStateDestroy(uint32_t building, uint32_t entry, uint32_t handle)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, kept_scene_group = 0;

	if (Building_destroy_done(building) == 0u)
	{
		kept_scene_group = Building_kept_scene_group(building);
		Building_destroy_done(building) = 1u;
		if (kept_scene_group != 0u)
			vcMultiSubGroup_flags(kept_scene_group) &= ~4u;
		EffectCreateInstance(0x57u, 0u, 0xFFFFFFFFu, 0u, building, 0u, 0u, &ignored, &ignored_2);
		GameObjectEntry_timer(entry) = 0xFA0;
		return;
	}
	Building_destroyed(building) = 1u;
	GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	GameObjectEntry_update(entry) = 0u;
	GameObjectEntry_timer(entry) = -1;
}

/* When the building's flag at +0x54 is set it shifts the float at edi+0x28 down by 1000, then calls
   SceneObjectCopyTransform and creates the scene object from the node handle at +0x4C with
   SceneObjectSetTransform. */
void BuildingCreateSceneObject(uint32_t building, uint32_t data)
{
	uint32_t building_2 = 0, scene = 0;

	building_2 = building;
	if (Building_destroy_done(building_2) != 0u)
		ObjectTransform_position(data)[1] = (float)x87_round((double)ObjectTransform_position(data)[1] - 1e+03);
	SceneObjectCopyTransform(building_2, data);
	scene = Building_scene(building_2);
	if (scene != 0u)
		SceneObjectSetTransform(scene, data, data + 0x24u);
}

/* The Building type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Building_Startup(void)
{
	GameObjectTypeUse(4u, 0u);
	GameObjectTypeUse(4u, 1u);
	GameObjectTypeUse(4u, 2u);
	GameObjectTypeUse(4u, 7u);
	GameObjectTypeUse(4u, 8u);
	GameObjectTypeUse(4u, 9u);
	GameObjectTypeUse(4u, 0x49u);
	GameObjectTypeUse(4u, 0x4Au);
	GameObjectTypeUse(4u, 0x4Bu);
	GameObjectTypeUse(4u, 0x4Cu);
	GameObjectTypeUse(4u, 0x4Du);
	GameObjectTypeUse(4u, 0x4Eu);
	GameObjectTypeUse(4u, 0x4Fu);
	GameObjectTypeUse(4u, 0x50u);
	GameObjectTypeUse(4u, 0x51u);
	GameObjectTypeUse(4u, 0x53u);
	GameObjectTypeUse(4u, 0x57u);
	return vcObjectListCreate(BuildingExplosionSounds_VA, 4u, BuildingExplosionWavText_VA, 0x44160000u, 0x453B8000u);
}

/* The Building type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Building_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	BuildingModelCount = 0u;
	GameObjectTypeRelease(4u, 0u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 1u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 2u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 7u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 8u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 9u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x49u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Au, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Bu, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Cu, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Du, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Eu, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x4Fu, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x50u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x51u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x53u, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x57u, &ignored, &ignored_2);
	return vcObjectListRelease(BuildingExplosionSounds_VA);
}

/* Frees the global building type table at 0x227664 with crt_free. */
uint32_t BuildingTypeTableFree(uint32_t edx)
{
	g_edx = edx;
	x86_call(crt_free, 0x00107E4Bu, 1, BuildingTypes);
	edx = g_edx;
	return edx;
}

/* Stores the last word of a building's file (Building_Load: 1 for the files before version 6) at the
   building's +0x48C and in the +0x244 of the object it carries (+0x40); +0x244 is what EntityInitialize
   copies from EntityStart.+0x50 and RadarElementDrawBlips reads, which draws no marker on an object that
   has it set. */
void BuildingSetMarkerHidden(uint32_t building_handle, uint32_t hidden)
{
	uint32_t building = 0, building_handle_2 = 0, child = 0, eax = 0, hidden_2 = 0, ignored = 0, ignored_2 = 0;

	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(building_handle_2, &building, &ignored, &ignored_2);
	else
		building = GameObjectLastObject;
	hidden_2 = hidden;
	Building_marker_hidden(building) = hidden_2;
	child = Building_child(building);
	if (child == 0u)
		return;
	if (child != GameObjectLastHandle)
		GameObjectFromHandle(child, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
		MEM32(eax + 0x244u) = hidden_2;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} BuildingInitNodeTransforms_Locals;

/* Resolves the building object, marks each model node's flags, reads and rewrites its transform via
   ObjectGetBoneTransform and ObjectSetBoneTransform with +1000 added, then calls
   MultiSubObjectUpdateBounds and sets +0x54 to 1 and +0x34 to -1.0f. */
void BuildingInitNodeTransforms(uint32_t building_handle)
{
	BuildingInitNodeTransforms_Locals *local = NULL;
	uint32_t building = 0, building_2 = 0, destroyed = 0, ebp = 0, ecx = 0, edx = 0, frame = 0, groups = 0, i = 0, ignored = 0, ignored_2 = 0, kept_group = 0, kept_scene_group = 0, main_object = 0, scene = 0, scene_2 = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (BuildingInitNodeTransforms_Locals *)XBOX_PTR(frame);
	if (building_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	scene_2 = Building_scene(building_2);
	edx = vcObjectCacheHandle;
	if (scene_2 != edx)
	{
		if (scene_2 == 0u || (scene_2 & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			edx = scene_2;
			vc_class = vcClassByType(scene_2 >> 16);
			vcObjectCacheHandle = edx;
			vc_multi_sub_object = MEM32((scene_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != edx)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			ebp = vc_multi_sub;
		}
	}
	else
		ebp = vc_multi_sub_object;
	i = 0u;
	if ((int32_t)MEM32(ebp) > 0)
	{
		edx = 0u;
		ecx = building_2 + 0x72u;
		do
		{
			if (i != (uint32_t)Building_kept_group(building_2))
			{
				groups = vcMultiSubObject_groups(vc_multi_sub_object_2);
				MEM32(groups + edx + 0xCu) = MEM32(groups + edx + 0xCu) | 0x14u;
				MEM8(ecx + 1u) = 0u;
				MEM8(ecx) = 1u;
			}
			edx += 0x138u;
			ecx += 0x20u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(ebp));
	}
	kept_group = Building_kept_group(building_2);
	destroyed = 1u;
	scene = Building_scene(building_2);
	Building_destroy_done(building_2) = 1u;
	ObjectGetBoneTransform(scene, kept_group, frame + 0xCu, frame);
	local->at_4 = (float)x87_round((double)local->at_4 + 1e+03);
	ObjectSetBoneTransform(Building_scene(building_2), Building_kept_group(building_2), frame + 0xCu, frame);
	kept_scene_group = Building_kept_scene_group(building_2);
	if (kept_scene_group != 0u)
		vcMultiSubGroup_flags(kept_scene_group) &= ~0x14u;
	MultiSubObjectUpdateBounds(Building_scene(building_2));
	Building_destroyed(building_2) = destroyed;
	Building_hit_points(building_2) = -1.0;
	g_esp = g_esp + 0x30u;
}

/* Clears the byte at +0x73 (stride 0x20) of the object for each of the count at the table entry indexed
   by +0x48, then sets +0x488 to 1. */
void BuildingClearNodeFlags(uint32_t building_handle)
{
	uint32_t building = 0, edx = 0, esi = 0, group_node_index = 0, ignored = 0, ignored_2 = 0, main_object = 0, scene = 0, vc_class = 0, vc_multi_sub_object = 0;

	if (building_handle != GameObjectLastHandle)
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
	else
		building = GameObjectLastObject;
	edx = Building_type_index(building) * 0x1AC4u + BuildingTypes;
	scene = Building_scene(building);
	esi = vcObjectCacheHandle;
	if (scene != esi)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object = 0u;
		else
		{
			esi = scene;
			vc_class = vcClassByType(scene >> 16);
			vcObjectCacheHandle = esi;
			vc_multi_sub_object = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != esi && main_object != 0u && (main_object & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = main_object;
		vcObjectCacheData = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
	}
	group_node_index = 0u;
	if ((int32_t)MEM32(edx + 0x40u) > 0)
	{
		do
		{
			BuildingStage_current(Building_stages(building, (int32_t)((uint32_t)Building_group_nodes(building)[(int32_t)group_node_index]))) = 0u;
			group_node_index++;
		} while ((int32_t)group_node_index < (int32_t)MEM32(edx + 0x40u));
	}
	Building_destroyed(building) = 1u;
}

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t at_18[2];
	uint8_t gap_20[12];
	uint32_t at_2C;
	uint8_t gap_30[12];
	uint32_t at_3C[5];    /* into Building, at 0xC */
	uint8_t gap_50[36];
	uint32_t at_74[2];
	uint8_t gap_7C[12];
	float at_88[9];
	uint8_t gap_AC[28];
	uint32_t at_C8[2];
} BuildingTakeDamage_Locals;

/* Subtracts the given amount from the building's health field (0x34) and, when it drops to zero, marks
   the building destroyed, plays a sound with StatsAccumulateValue, and spawns the building's debris
   pieces via GameObjectCreate and EffectCreateInstance at the part transforms read through
   vcSceneObjectGetTransform and vcTransformPoint. */
void BuildingTakeDamage(uint32_t game_object_entry, uint32_t building, uint32_t data)
{
	BuildingTakeDamage_Locals *local = NULL;
	uint8_t mask = 0;
	uint32_t building_2 = 0, building_3 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, flags = 0, frame = 0, game_object_entry_2 = 0, game_object_family = 0, groups = 0, groups_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0, rotation = 0, scene = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;
	uint32_t stack_F8 = 0, stack_FC = 0, stack = 0, stack_104 = 0, stack_11C = 0, stack_120 = 0, type = 0, data_2 = 0, building_5 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t11 = 0, t12 = 0, t13 = 0;
	double f0 = 0, f1 = 0, hit_points = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0xF4u;
	frame = g_esp;
	local = (BuildingTakeDamage_Locals *)XBOX_PTR(frame);
	building_5 = building;
	data_2 = data;
	building_2 = building;
	game_object_entry_2 = game_object_entry;
	esi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	stack_FC = 0u;
	if (Building_destroyed(building_2) != 0u)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	if ((double)Building_hit_points(building_2) < 0.0f)
		stack_FC = 1u;
	scene = Building_scene(building_2);
	if (scene != vcObjectCacheHandle)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0xF4u;
			return;
		}
		vcObjectCacheHandle = scene;
		vc_multi_sub_object = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene >> 16)));
		vcObjectCacheData = vc_multi_sub_object;
		local->at_2C = vc_multi_sub_object;
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		local->at_2C = vc_multi_sub_object;
	}
	if (vc_multi_sub_object == 0u)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	eax = vcMultiSubObject_main_object(vc_multi_sub_object);
	vcObjectCacheResolve(&eax, &ignored);
	ecx = data;
	hit_points = x87_round((double)Building_hit_points(building_2) - FLOAT_AT(ecx + 8u));
	ebp = eax;
	stack_104 = MEM32(ecx + 0x14u);
	Building_hit_points(building_2) = (float)hit_points;
	if (hit_points <= 0.0f && stack_FC == 0u)
	{
		flags = GameObjectEntry_flags(game_object_entry_2) | 1u;
		GameObjectEntry_next_state(game_object_entry_2) = 2;
		GameObjectEntry_flags(game_object_entry_2) = flags;
		player_handle = Players(0);
		if (player_handle != 0u)
		{
			if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored);
				ecx = data;
			}
			else
				player = GameObjectLastObject;
			if (MEM32(ecx + 4u) == Player_entity_handle(player))
			{
				StatsAccumulateValue(3u, 0u, 1u);
				ecx = data_2;
			}
		}
		eax = MEM32(ecx + 4u);
		if (eax != GameObjectLastHandle)
		{
			GameObjectFromHandle(eax, &eax, &ignored_2, &ignored);
			ecx = data_2;
		}
		else
			eax = GameObjectLastObject;
		mask = 0x40u;
		ChatterPlayRandomLine(MEM32(ecx + 4u), eax, mask);
	}
	eax = MEM32(ebp);
	edx = esi + 0x44u;
	esi = 0u;
	ecx = building_2 + 0x70u;
	local->at_18[0] = ecx;
	local->at_18[1] = 0u;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	for (;;)
	{
		if (x87_round(FLOAT_AT(edx) + (double)Building_position(building_2)[1]) <= x87_float(stack_104) && x87_round(FLOAT_AT(edx + 4u) + (double)Building_position(building_2)[1]) > x87_float(stack_104) && MEM8(ecx + 2u) == 0u && MEM8(ecx + 3u) != 0u)
		{
			f0 = x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(data_2 + 8u));
			MEMF(ecx + 4u) = (float)f0;
			if (f0 <= 0.0f)
				break;
		}
		edx += 0xD4u;
		esi++;
		ecx += 0x20u;
		if ((int32_t)MEM32(ebp) <= (int32_t)esi)
		{
			local->at_18[1] = esi;
			local->at_18[0] = ecx;
			g_esp = g_esp + 0xF4u;
			return;
		}
	}
	eax = MEM8(ecx);
	stack = edx;
	local->at_18[0] = ecx;
	local->at_18[1] = esi;
	MEM8(ecx + 3u) = 0u;
	local->at_3C[2] = eax;
	if (eax == 0xFFu)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	local->at_74[0] = (eax << 5) + building_2 + 0x70u;
	vcSceneObjectGetTransform(Building_scene(building_2), frame + 0xD0u, frame + 0x30u);
	esi = esi << 7;
	VectorAdd(frame + 0x30u, frame + 0x30u, MEM32(ebp + 0x14u) + esi + 0x70u);
	x86_rep_stos32(frame + 0x7Cu, 0u, 0x15u);
	VectorAdd(frame + 0xB0u, ebp + 0x1840u, frame + 0x30u);
	VectorAdd(frame + 0xBCu, ebp + 0x184Cu, frame + 0x30u);
	local->at_C8[1] = 0xFFFFFFFFu;
	edi = 0u;
	local->at_C8[0] = 0u;
	local->at_88[0] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x40u);
	local->at_88[1] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x44u);
	local->at_88[2] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x48u);
	local->at_88[3] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x50u);
	local->at_88[4] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x54u);
	local->at_88[5] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x58u);
	t1 = (int8_t)Building_variants(building_2)[0];
	eax = t1 - 1u;
	local->at_88[6] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x60u);
	local->at_88[7] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x64u);
	local->at_88[8] = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x68u);
	if (t1 == 1u)
	{
		stack_11C = frame + 0x7Cu;
		stack_120 = 7u;
		GameObjectCreate(4u, stack_120, stack_11C, 0x54u, &ignored_3, &ignored_2, &ignored);
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			stack_11C = frame + 0x7Cu;
			stack_120 = 8u;
			GameObjectCreate(4u, stack_120, stack_11C, 0x54u, &ignored_3, &ignored_2, &ignored);
		}
		else if (eax == 1u)
		{
			stack_11C = frame + 0x7Cu;
			stack_120 = 9u;
			GameObjectCreate(4u, stack_120, stack_11C, 0x54u, &ignored_3, &ignored_2, &ignored);
		}
	}
	eax = stack + 8u;
	stack_104 = edi;
	stack_F8 = eax;
	stack = eax;
	do
	{
		game_object_family = GameObjectFamilies(4);
		if ((int32_t)(MEM32(GameObjectFamily_types(game_object_family)[78] + 0x34u) + MEM32(GameObjectFamily_types(game_object_family)[77] + 0x34u) + MEM32(GameObjectFamily_types(game_object_family)[76] + 0x34u)) > 8)
			break;
		MatrixTransformPoint(frame + 0x20u, stack + 0x60u, MEM32(ebp + 0x14u) + esi + 0x40u);
		rotation = building_2 + 0xCu;
		vcTransformPoint(frame, rotation, frame + 0x20u, building_2);
		Matrix3x3MultiplyVector(frame + 0xCu, rotation, stack);
		OrthonormalBasisBuildFromDirection(frame + 0x50u, frame + 0xCu, &ignored_3, &ignored_2);
		t3 = (int8_t)Building_variants(building_2)[2];
		eax = t3 - 1u;
		if (t3 == 1u)
		{
			stack_11C = frame + 0x50u;
			stack_120 = frame;
			type = 0x4Cu;
			EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
		}
		else
		{
			t4 = eax;
			eax = t4 - 1u;
			if (t4 == 1u)
			{
				stack_11C = frame + 0x50u;
				stack_120 = frame;
				type = 0x4Du;
				EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
			}
			else if (eax == 1u)
			{
				stack_11C = frame + 0x50u;
				stack_120 = frame;
				type = 0x4Eu;
				EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
			}
		}
		eax = stack_104 + 1u;
		stack_104 = eax;
		stack = stack + 0xCu;
	} while ((int32_t)eax < 4);
	edi = stack_F8;
	stack = building_2 + 0xCu;
	stack_104 = 4u;
	do
	{
		MatrixTransformPoint(frame + 0x20u, edi + 0x90u, MEM32(ebp + 0x14u) + esi + 0x40u);
		vcTransformPoint(frame, stack, frame + 0x20u, building_2);
		Matrix3x3MultiplyVector(frame + 0xCu, stack, edi);
		OrthonormalBasisBuildFromDirection(frame + 0x50u, frame + 0xCu, &ignored_3, &ignored_2);
		t5 = (int8_t)Building_variants(building_2)[3];
		eax = t5 - 1u;
		if (t5 == 1u)
		{
			stack_11C = frame + 0x50u;
			stack_120 = frame;
			type = 0x4Fu;
			EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
		}
		else
		{
			t6 = eax;
			eax = t6 - 1u;
			if (t6 == 1u)
			{
				stack_11C = frame + 0x50u;
				stack_120 = frame;
				type = 0x50u;
				EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
			}
			else if (eax == 1u)
			{
				stack_11C = frame + 0x50u;
				stack_120 = frame;
				type = 0x51u;
				EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
			}
		}
		t7 = stack_104;
		edi += 0xCu;
		stack_104 = t7 - 1u;
	} while (t7 != 1u);
	if (stack_FC == 0u)
	{
		edi = stack_F8;
		local->at_3C[1] = frame + 0x20u;
		local->at_3C[4] = frame + 0x20u;
		local->at_74[1] = frame + 0xCu;
		local->at_3C[0] = stack;
		local->at_3C[3] = frame;
		stack_F8 = 4u;
		do
		{
			eax = local->at_3C[1];
			ebx = MEM32(ebp + 0x14u) + esi + 0x40u;
			ecx = edi + 0x30u;
			f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
			t8 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
			MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t8;
			eax = local->at_74[1];
			ebx = stack;
			ecx = local->at_3C[4];
			building_3 = building_5;
			f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[1]);
			t9 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[2]);
			MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[0]);
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t9;
			eax = local->at_3C[3];
			ebx = local->at_3C[0];
			ecx = edi;
			f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
			t10 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t10;
			OrthonormalBasisBuildFromDirection(frame + 0x50u, frame, &ignored_3, &ignored_2);
			t11 = (int8_t)MEM8(building_5 + 0x491u);
			eax = t11 - 1u;
			if (t11 == 1u)
			{
				stack_11C = frame + 0x50u;
				stack_120 = frame + 0xCu;
				type = 0x49u;
				EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
			}
			else
			{
				t12 = eax;
				eax = t12 - 1u;
				if (t12 == 1u)
				{
					stack_11C = frame + 0x50u;
					stack_120 = frame + 0xCu;
					type = 0x4Au;
					EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
				}
				else if (eax == 1u)
				{
					stack_11C = frame + 0x50u;
					stack_120 = frame + 0xCu;
					type = 0x4Bu;
					EffectCreateInstance(type, 0u, 0xFFFFFFFFu, 0u, stack_120, stack_11C, 0u, &ignored_3, &ignored_2);
				}
			}
			t13 = stack_F8;
			edi += 0xCu;
			stack_F8 = t13 - 1u;
		} while (t13 != 1u);
		building_2 = building_5;
	}
	vc_multi_sub_object_2 = local->at_2C;
	eax = local->at_18[1] * 0x138u;
	groups = vcMultiSubObject_groups(vc_multi_sub_object_2);
	edi = MEM32(eax + groups + 0xCu);
	eax = eax + groups + 0xCu;
	edx = local->at_3C[2];
	MEM32(eax) = edi | 0x14u;
	groups_2 = vcMultiSubObject_groups(vc_multi_sub_object_2);
	eax = edx * 0x138u;
	esi = MEM32(eax + groups_2 + 0xCu);
	eax = eax + groups_2 + 0xCu;
	ecx = local->at_18[0];
	MEM32(eax) = esi & ~0x14u;
	eax = local->at_74[0];
	MEM8(ecx + 3u) = 0u;
	MEM8(ecx + 2u) = 1u;
	MEM8(eax + 3u) = 1u;
	MEM8(eax + 2u) = 0u;
	Building_group_nodes(building_2)[MEM8(ecx + 1u)] = edx;
	if (MEM8(eax) == 0xFFu)
		MEM8(eax + 3u) = 0u;
	esi = data_2;
	eax = MEM32(esi + 4u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored_2, &ignored);
	else
		eax = GameObjectLastObject;
	mask = 8u;
	ChatterPlayRandomLine(MEM32(esi + 4u), eax, mask);
	g_esp = g_esp + 0xF4u;
}

/* Marks each model node's flags in the class array at +0xCC, then destroys the child GameObject at +0x40
   and clears the field. */
void BuildingDestroyChildObject(uint32_t building)
{
	uint32_t building_2 = 0, child = 0, ecx = 0, edi = 0, edx = 0, groups = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, main_object = 0, scene = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;

	scene = Building_scene(building);
	if (scene == 0u)
	{
		building_2 = building;
		child = Building_child(building_2);
		if (child != 0u)
		{
			GameObjectDestroy(child, &ignored, &ignored_2, &ignored_3);
			Building_child(building_2) = 0u;
		}
		return;
	}
	edx = vcObjectCacheHandle;
	if (scene != edx)
	{
		if ((scene & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			edx = scene;
			vc_class = vcClassByType(scene >> 16);
			vcObjectCacheHandle = edx;
			vc_multi_sub_object = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != edx)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			edi = vc_multi_sub;
		}
	}
	else
		edi = vc_multi_sub_object;
	i = 0u;
	if ((int32_t)MEM32(edi) <= 0)
	{
		building_2 = building;
		child = Building_child(building_2);
		if (child != 0u)
		{
			GameObjectDestroy(child, &ignored, &ignored_2, &ignored_3);
			Building_child(building_2) = 0u;
		}
		return;
	}
	edx = 0u;
	ecx = building + 0x72u;
	do
	{
		if (i != (uint32_t)Building_kept_group(building))
		{
			groups = vcMultiSubObject_groups(vc_multi_sub_object_2);
			MEM32(groups + edx + 0xCu) = MEM32(groups + edx + 0xCu) | 0x14u;
			MEM8(ecx + 1u) = 0u;
			MEM8(ecx) = 1u;
		}
		i++;
		edx += 0x138u;
		ecx += 0x20u;
	} while ((int32_t)i < (int32_t)MEM32(edi));
	building_2 = building;
	child = Building_child(building_2);
	if (child != 0u)
	{
		GameObjectDestroy(child, &ignored, &ignored_2, &ignored_3);
		Building_child(building_2) = 0u;
	}
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	float at_4;
	uint32_t at_8;
	union { uint32_t u; float f; } at_C;
	uint32_t at_10[3];
} ModelUpdateSubObjectTransforms_Locals;

/* Creates the scene object of the object's model (MEM32(ebp_2+0x4C)) with SceneObjectSetTransform and,
   for each of the MEM32(edi_2+0x40) sub-object nodes, builds matrices with MatrixSetEulerAngles and
   Matrix3x3Multiply from the node transforms read by ObjectGetBoneTransform, writes them back with
   ObjectSetBoneTransform, and finally calls MultiSubObjectUpdateBounds. */
uint32_t ModelUpdateSubObjectTransforms(uint32_t building, uint32_t time)
{
	ModelUpdateSubObjectTransforms_Locals *local = NULL;
	uint32_t building_2 = 0, building_3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	double f0 = 0, gravity = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0xD0u;
	frame = g_esp;
	local = (ModelUpdateSubObjectTransforms_Locals *)XBOX_PTR(frame);
	building_2 = building;
	eax = time - MEM32(building_2 + 0x47Cu);
	edi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	local->at_8 = eax;
	local->at_10[1] = building_2;
	f0 = (double)(int32_t)local->at_8;
	local->at_C.u = edi;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	local->at_4 = (float)x87_round(f0 * 0.001f);
	gravity = LevelGravityGet();
	if (gravity != 0.0f)
	{
		f0 = x87_round((double)local->at_4 * (double)local->at_4);
		local->at_10[0] = frame + 0x1Cu;
		local->at_0.f = (float)f0;
		building_3 = local->at_10[1];
		eax = local->at_10[0];
		t1 = x87_round((double)Vector3_z(ModelFallHalfGravity_VA) * x87_float(local->at_0.u));
		t2 = x87_round(x87_round((double)Vector3_x(ModelFallHalfGravity_VA) * x87_float(local->at_0.u)) + (double)Building_position(building_3)[0]);
		t3 = x87_round(x87_round((double)Vector3_y(ModelFallHalfGravity_VA) * x87_float(local->at_0.u)) + (double)Building_position(building_3)[1]);
		MEMF(eax + 8u) = (float)x87_round(t1 + (double)Building_position(building_3)[2]);
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
	}
	vcSceneObjectGetTransform(Building_scene(building_2), frame + 0x40u, frame + 0x28u);
	SceneObjectSetTransform(Building_scene(building_2), building_2 + 0xCu, frame + 0x1Cu);
	if ((int32_t)MEM32(edi + 0x40u) > 0)
	{
		esi = building_2 + 0x68u;
		local->at_0.u = edi + 0x110u;
		local->at_8 = 0xFFFFFF98u - building_2;
		do
		{
			edx = (uint32_t)(int8_t)MEM8(esi) << 5;
			edi = edx + building_2 + 0x70u;
			ebx = edi + 8u;
			MatrixSetEulerAngles(frame + 0x64u, MEM32(edi + 8u), MEM32(edx + building_2 + 0x7Cu), MEM32(edx + building_2 + 0x80u));
			eax = local->at_0.u;
			MatrixSetEulerAngles(frame + 0x88u, MEM32(eax - 4u), MEM32(eax), MEM32(eax + 4u));
			Matrix3x3Multiply(frame + 0x40u, frame + 0x88u, frame + 0x64u);
			ObjectGetBoneTransform(Building_scene(building_2), (int8_t)MEM8(esi), frame + 0xACu, frame + 0x34u);
			ObjectSetBoneTransform(Building_scene(building_2), (int8_t)MEM8(esi), frame + 0x40u, frame + 0x34u);
			local->at_10[2] = edi + 0x14u;
			local->at_10[0] = ebx;
			local->at_10[1] = ebx;
			ebx = local->at_10[2];
			ecx = local->at_10[0];
			eax = local->at_10[1];
			t4 = x87_round(FLOAT_AT(ebx + 8u) * (double)local->at_4);
			t5 = x87_round(x87_round(FLOAT_AT(ebx) * (double)local->at_4) + FLOAT_AT(ecx));
			t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)local->at_4) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t4 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t5;
			MEMF(eax + 4u) = (float)t6;
			ecx = local->at_8;
			local->at_0.u = local->at_0.u + 0xD4u;
			esi++;
		} while ((int32_t)(ecx + esi) < (int32_t)MEM32(local->at_C.u + 0x40u));
	}
	gravity = LevelGravityGet();
	if (gravity != 0.0f)
	{
		f0 = x87_round((double)local->at_4 * (double)local->at_4);
		local->at_10[2] = building_2 + 0x5Cu;
		local->at_8 = frame + 0x1Cu;
		local->at_C.f = (float)-f0;
		ecx = local->at_10[2];
		eax = local->at_8;
		t7 = x87_round((double)Vector3_z(ModelFallHalfGravity_VA) * x87_float(local->at_C.u));
		t8 = x87_round(x87_round((double)Vector3_x(ModelFallHalfGravity_VA) * x87_float(local->at_C.u)) + FLOAT_AT(ecx));
		t9 = x87_round(x87_round((double)Vector3_y(ModelFallHalfGravity_VA) * x87_float(local->at_C.u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t7 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t8;
		MEMF(eax + 4u) = (float)t9;
	}
	ObjectGetBoneTransform(Building_scene(building_2), Building_kept_group(building_2), frame + 0x40u, frame + 0x28u);
	ObjectSetBoneTransform(Building_scene(building_2), Building_kept_group(building_2), frame + 0x40u, frame + 0x1Cu);
	eax = MultiSubObjectUpdateBounds(Building_scene(building_2));
	g_esp = g_esp + 0xD0u;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	uint8_t gap_C[12];
	uint32_t at_18[2];
	uint8_t gap_20[12];
	uint32_t at_2C[2];    /* into Building, at 0xC */
	uint8_t gap_34[112];
	uint32_t at_A4[2];
} BuildingStateMachineInitialize_Locals;

/* Initializes a building's state-machine effect data by randomizing spread entries, creating
   GameObjects, and calling OrthonormalBasisBuildFromDirection and EffectCreateInstance with effect IDs. */
void BuildingStateMachineInitialize(uint32_t entry, uint32_t building, uint32_t time)
{
	BuildingStateMachineInitialize_Locals *local = NULL;
	uint32_t building_2 = 0, building_3 = 0, building_4 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kept_scene_group = 0, rotation = 0, scene = 0, vc_class = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;
	uint32_t stack_B4 = 0, count = 0, stack_CC = 0, stack_D0 = 0, stack_E8 = 0, stack_EC = 0, building_5 = 0, entry_2 = 0;
	uint32_t t3 = 0, t4 = 0, t5 = 0, t6 = 0, t9 = 0, t10 = 0;
	float rotation_2 = 0, rotation_3 = 0;
	double f1 = 0, random_spread = 0, t1 = 0, t2 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (BuildingStateMachineInitialize_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	building_5 = building;
	building_2 = building;
	scene = Building_scene(building_2);
	ebx = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	edx = vcObjectCacheHandle;
	local->at_18[0] = ebx;
	if (scene != edx)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			edx = scene;
			vc_class = vcClassByType(scene >> 16);
			vcObjectCacheHandle = edx;
			vc_multi_sub_object = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	ecx = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack_B4 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(ecx >> 16)));
			vcObjectCacheData = ecx;
			stack_B4 = ecx;
		}
	}
	else
		stack_B4 = vc_multi_sub_object;
	if ((int32_t)MEM32(ebx + 0x40u) > 0)
	{
		edi = building_2 + 0x68u;
		ebp = 0xFFFFFF98u - building_2;
		do
		{
			random_spread = vcRandomSpread();
			MEMF(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x84u) = (float)x87_round(random_spread * 0.25);
			random_spread = vcRandomSpread();
			ecx = (uint32_t)(int8_t)MEM8(edi) << 5;
			MEMF(ecx + building_2 + 0x88u) = (float)x87_round(random_spread * 0.15f);
			random_spread = vcRandomSpread();
			MEMF(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x8Cu) = (float)x87_round(random_spread * 0.25);
			MEM32(Building_stages(building_2, (int32_t)((uint32_t)(int8_t)MEM8(edi))) + 0x8u) = 0u;
			MEM32(Building_stages(building_2, (int32_t)((uint32_t)(int8_t)MEM8(edi))) + 0xCu) = 0u;
			ecx = ((int8_t)MEM8(edi) + 4u) << 5;
			MEM32(ecx + building_2) = 0u;
			edi++;
		} while ((int32_t)(edi + ebp) < (int32_t)MEM32(ebx + 0x40u));
	}
	MEM32(building_2 + 0x47Cu) = time;
	kept_scene_group = Building_kept_scene_group(building_2);
	if (kept_scene_group != 0u)
		vcMultiSubGroup_flags(kept_scene_group) |= 0x14u;
	edx = stack_B4;
	x86_rep_stos32(frame + 0x58u, 0u, 0x15u);
	ebx = edx + 0x1840u;
	building_4 = building;
	eax = frame + 0x8Cu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_4)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_4)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_4)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = edx + 0x184Cu;
	building_4 = building;
	eax = frame + 0x98u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_4)[1]);
	t2 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_4)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_4)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	rotation_2 = Building_rotation(building_2)[4];
	rotation_3 = Building_rotation(building_2)[7];
	local->at_0[0] = Building_rotation(building_2)[1];
	local->at_0[1] = rotation_2;
	local->at_A4[0] = 0u;
	local->at_A4[1] = 0xFFFFFFFFu;
	local->at_0[2] = rotation_3;
	OrthonormalBasisBuildFromDirection(frame + 0x64u, frame, &ignored, &ignored_2);
	t3 = (int8_t)Building_variants(building_2)[0];
	eax = t3 - 1u;
	if (t3 == 1u)
	{
		stack_CC = frame + 0x58u;
		stack_D0 = 7u;
		GameObjectCreate(4u, stack_D0, stack_CC, 0x54u, &ignored, &ignored_2, &ignored_3);
	}
	else
	{
		t4 = eax;
		eax = t4 - 1u;
		if (t4 == 1u)
		{
			stack_CC = frame + 0x58u;
			stack_D0 = 8u;
			GameObjectCreate(4u, stack_D0, stack_CC, 0x54u, &ignored, &ignored_2, &ignored_3);
		}
		else if (eax == 1u)
		{
			stack_CC = frame + 0x58u;
			stack_D0 = 9u;
			GameObjectCreate(4u, stack_D0, stack_CC, 0x54u, &ignored, &ignored_2, &ignored_3);
		}
	}
	t5 = (int8_t)Building_variants(building_2)[3];
	eax = t5 - 1u;
	if (t5 == 1u)
	{
		count = 3u;
		stack_CC = frame + 0x98u;
		stack_D0 = frame + 0x8Cu;
		BuildingCreateBlasts(stack_D0, stack_CC, count);
	}
	else
	{
		t6 = eax;
		eax = t6 - 1u;
		if (t6 == 1u)
		{
			count = 6u;
			stack_CC = frame + 0x98u;
			stack_D0 = frame + 0x8Cu;
			BuildingCreateBlasts(stack_D0, stack_CC, count);
		}
		else if (eax == 1u)
		{
			count = 9u;
			stack_CC = frame + 0x98u;
			stack_D0 = frame + 0x8Cu;
			BuildingCreateBlasts(stack_D0, stack_CC, count);
		}
	}
	local->at_2C[1] = frame + 0xCu;
	local->at_2C[0] = building_2 + 0xCu;
	local->at_18[1] = frame + 0x20u;
	ebp = 0u;
	do
	{
		edi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes + 0x44u;
		eax = local->at_2C[1];
		rotation = building_2 + 0xCu;
		ecx = edi + ebp + 0x38u;
		building_3 = building_5;
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(rotation + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(rotation + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(rotation + 0x14u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[1]);
		t7 = x87_round(x87_round(x87_round(FLOAT_AT(rotation + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(rotation + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(rotation + 0x20u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[2]);
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(rotation) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(rotation + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(rotation + 8u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[0]);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
		eax = local->at_18[1];
		ebx = local->at_2C[0];
		ecx = edi + ebp + 8u;
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t8 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
		OrthonormalBasisBuildFromDirection(frame + 0x34u, frame + 0x20u, &ignored, &ignored_2);
		t9 = (int8_t)Building_variants(building_2)[1];
		eax = t9 - 1u;
		if (t9 == 1u)
		{
			EffectCreateInstance(0x49u, 0u, 0xFFFFFFFFu, 0u, frame + 0xCu, frame + 0x34u, 0u, &ignored, &ignored_2);
			stack_E8 = frame + 0x34u;
			stack_EC = frame + 0xCu;
			EffectCreateInstance(0x53u, 0u, 0xFFFFFFFFu, 0u, stack_EC, stack_E8, 0u, &ignored, &ignored_2);
		}
		else
		{
			t10 = eax;
			eax = t10 - 1u;
			if (t10 == 1u)
			{
				EffectCreateInstance(0x4Au, 0u, 0xFFFFFFFFu, 0u, frame + 0xCu, frame + 0x34u, 0u, &ignored, &ignored_2);
				stack_E8 = frame + 0x34u;
				stack_EC = frame + 0xCu;
				EffectCreateInstance(0x53u, 0u, 0xFFFFFFFFu, 0u, stack_EC, stack_E8, 0u, &ignored, &ignored_2);
			}
			else if (eax == 1u)
			{
				EffectCreateInstance(0x4Bu, 0u, 0xFFFFFFFFu, 0u, frame + 0xCu, frame + 0x34u, 0u, &ignored, &ignored_2);
				stack_E8 = frame + 0x34u;
				stack_EC = frame + 0xCu;
				EffectCreateInstance(0x53u, 0u, 0xFFFFFFFFu, 0u, stack_EC, stack_E8, 0u, &ignored, &ignored_2);
			}
		}
		ebp += 0xCu;
	} while ((int32_t)ebp < 0x30);
	game_object_entry = entry_2;
	GameObjectEntry_timer(game_object_entry) = MEM32(local->at_18[0] + 0x40u) * 0x12Cu;
	GameObjectEntry_update(game_object_entry) = ModelUpdateSubObjectTransforms_VA;
	g_esp = g_esp + 0xACu;
}

typedef volatile struct
{
	float at_0[3];
} Building_SpawnModelNodeObjects_Locals;

/* Walks a building's model sub-object nodes (byte counter at +0x58 compared against the node count at
   model+0x40), and for each spawns debris with BuildingCreateBlasts (3, 6 or 9 pieces from the count at
   +0x493, with the spawned object's +0x18 set to 0xFA) around the node's transform position, then marks
   the building dead by setting MEM16(edi+0xEu)=1 and bit 1 of MEM32(edi+0x10u) when every node has been
   used. */
void Building_SpawnModelNodeObjects(uint32_t entry, uint32_t building)
{
	Building_SpawnModelNodeObjects_Locals *local = NULL;
	uint32_t building_2 = 0, building_3 = 0, eax = 0, ebx = 0, esi = 0, flags = 0, frame = 0, group_node_index = 0, main_object = 0, scene = 0, vc_class = 0, vc_multi_sub_object = 0;
	uint32_t count_2 = 0, stack = 0, stack_28 = 0;
	uint32_t t2 = 0, t3 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (Building_SpawnModelNodeObjects_Locals *)XBOX_PTR(frame);
	building_2 = building;
	if ((uint32_t)Building_groups_spawned(building_2) == MEM32(Building_type_index(building_2) * 0x1AC4u + BuildingTypes + 0x40u))
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags;
		g_esp = g_esp + 0xCu;
		return;
	}
	scene = Building_scene(building_2);
	esi = vcObjectCacheHandle;
	if (scene != esi)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			esi = scene;
			vc_class = vcClassByType(scene >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			vc_multi_sub_object = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		vc_multi_sub_object = eax;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != esi)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			eax = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = eax;
		}
	}
	group_node_index = (uint8_t)(Building_groups_spawned(building_2) + 1u);
	Building_groups_spawned(building_2) = group_node_index;
	group_node_index = (int8_t)group_node_index;
	esi = Building_group_nodes(building_2)[(int32_t)group_node_index];
	group_node_index = group_node_index + building_2 + 0x68u;
	local->at_0[0] = (float)FLOAT_AT((esi << 7) + MEM32(eax + 0x14u) + 0x70u);
	local->at_0[1] = (float)FLOAT_AT(((uint32_t)(int8_t)MEM8(group_node_index) << 7) + MEM32(eax + 0x14u) + 0x74u);
	local->at_0[2] = (float)FLOAT_AT(((uint32_t)(int8_t)MEM8(group_node_index) << 7) + MEM32(eax + 0x14u) + 0x78u);
	ebx = frame;
	building_3 = building;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_3)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_3)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_3)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	t2 = (int8_t)Building_variants(building_2)[3];
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		count_2 = 3u;
		stack = frame;
		stack_28 = frame;
		BuildingCreateBlasts(stack_28, stack, count_2);
		GameObjectEntry_timer(entry) = 0xFA;
		g_esp = g_esp + 0xCu;
		return;
	}
	t3 = eax;
	eax = t3 - 1u;
	if (t3 == 1u)
	{
		count_2 = 6u;
		stack = frame;
		stack_28 = frame;
		BuildingCreateBlasts(stack_28, stack, count_2);
		GameObjectEntry_timer(entry) = 0xFA;
		g_esp = g_esp + 0xCu;
		return;
	}
	if (eax != 1u)
	{
		GameObjectEntry_timer(entry) = 0xFA;
		g_esp = g_esp + 0xCu;
		return;
	}
	count_2 = 9u;
	stack = frame;
	stack_28 = frame;
	BuildingCreateBlasts(stack_28, stack, count_2);
	GameObjectEntry_timer(entry) = 0xFA;
	g_esp = g_esp + 0xCu;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t i;
	uint32_t at_8[2];
	uint8_t gap_10[40];
	float at_38;
} BuildingLoadFinalize_Locals;

/* Gets the building object from the handle and, depending on the flag at +0x478, sends message 0xF000
   with the transform via GameObjectSendMessage and calls BuildingClearNodeFlags or
   BuildingInitNodeTransforms while processing the 0x20-byte array at +0x70. */
void BuildingLoadFinalize(uint32_t building_handle)
{
	BuildingLoadFinalize_Locals *local = NULL;
	uint8_t ecx = 0;
	uint32_t building = 0, building_2 = 0, building_handle_2 = 0, eax = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, main_object = 0, scene = 0, scene_2 = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;
	uint32_t building_handle_6 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (BuildingLoadFinalize_Locals *)XBOX_PTR(frame);
	building_handle_6 = building_handle;
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(building_handle_2, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	scene_2 = Building_scene(building_2);
	esi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	edx = vcObjectCacheHandle;
	local->at_8[1] = esi;
	if (scene_2 != edx)
	{
		if (scene_2 == 0u || (scene_2 & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x40u;
			return;
		}
		edx = scene_2;
		vc_class = vcClassByType(scene_2 >> 16);
		vcObjectCacheHandle = edx;
		vc_multi_sub_object = MEM32((scene_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = vc_multi_sub_object;
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	vc_multi_sub_object_2 = vc_multi_sub_object;
	if (vc_multi_sub_object_2 == 0u)
	{
		g_esp = g_esp + 0x40u;
		return;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != edx)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			local->at_0 = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			local->at_0 = vc_multi_sub;
		}
	}
	else
		local->at_0 = vc_multi_sub_object;
	if ((MEM8(Building_load_flags_VA(building_2)) & 1u) == 0u)
	{
		if (Building_destroy_done(building_2) != 0u)
		{
			scene = Building_scene(building_2);
			Building_destroy_done(building_2) = 0u;
			vcSceneObjectGetTransform(scene, frame + 0x10u, frame + 0x34u);
			local->at_38 = (float)x87_round((double)local->at_38 + 1e+03);
			GameObjectSendMessage(0xF000u, building_handle_2, building_handle_2, frame + 0x10u, 0x30u, 0u, &ignored_3, &ignored, &ignored_2);
		}
		if ((int32_t)MEM32(esi + 0x40u) <= 0)
		{
			if ((MEM8(Building_load_flags_VA(building_2)) & 2u) != 0u)
				BuildingClearNodeFlags(building_handle_2);
			g_esp = g_esp + 0x40u;
			return;
		}
		eax = 0xFFFFFB90u - building_2;
		ebx = building_2 + 0x470u;
		local->at_8[0] = eax;
		do
		{
			edx = 0u;
			esi = building_2 + 0x70u;
			if ((int32_t)MEM32(local->at_0) > 0)
			{
				do
				{
					if (MEM8(esi + 1u) == eax + ebx && MEM8(esi + 2u) == 0u && MEM8(esi + 3u) != 0u)
					{
						ecx = MEM8(ebx);
						i = 0u;
						local->i = 0u;
						if ((int8_t)ecx > 0)
						{
							do
							{
								if ((int32_t)i < 4)
								{
									MEM32(esi + 4u) = 0xBF800000u;
									MEM8(esi + 3u) = 0u;
									Building_hit_points(building_2) = (float)x87_round((double)Building_hit_points(building_2) - (double)Building_part_hit_points(building_2));
									ecx_2 = MEM8(esi);
									if (ecx_2 != 0xFFu)
									{
										MEM8(esi + 2u) = 1u;
										eax = ecx_2 << 5;
										MEM8(eax + building_2 + 0x73u) = 1u;
										MEM8(eax + building_2 + 0x72u) = 0u;
										edx = edx * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object_2) + 0xCu;
										eax = eax + building_2 + 0x70u;
										MEM32(edx) = MEM32(edx) | 0x14u;
										edx = ecx_2 * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object_2) + 0xCu;
										MEM32(edx) = MEM32(edx) & ~0x14u;
										MEM8(ebx - 0x408u) = ecx_2;
										if (MEM8(eax) == 0xFFu)
											MEM8(eax + 3u) = 0u;
										esi = eax;
										i = local->i;
										edx = ecx_2;
									}
								}
								ecx_2 = (int8_t)MEM8(ebx);
								i++;
								local->i = i;
							} while ((int32_t)i < (int32_t)ecx_2);
						}
						edx = MEM32(local->at_0);
					}
					eax = local->at_8[0];
					esi += 0x20u;
					edx++;
				} while ((int32_t)edx < (int32_t)MEM32(local->at_0));
			}
			ebx++;
		} while ((int32_t)(eax + ebx) < (int32_t)MEM32(local->at_8[1] + 0x40u));
		building_handle_2 = building_handle_6;
		if ((MEM8(Building_load_flags_VA(building_2)) & 2u) != 0u)
			BuildingClearNodeFlags(building_handle_2);
		g_esp = g_esp + 0x40u;
		return;
	}
	BuildingInitNodeTransforms(building_handle_2);
	vcSceneObjectGetTransform(Building_scene(building_2), frame + 0x10u, frame + 0x34u);
	GameObjectSendMessage(0xF000u, building_handle_2, building_handle_2, frame + 0x10u, 0x30u, 0u, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x40u;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[4];
} FormationUnitSetNodeTransform_Locals;

/* Resolves the game object from building_handle, clamps the slot at +0x484 to 3, and for the model node
   named by the byte at +0x480 builds a rotation from the 0/90/180/270-degree table with
   MatrixSetEulerAngles and applies it with ObjectGetBoneTransform and ObjectSetBoneTransform, clearing
   or setting the node's 4 flag in the object reached through vcObjectCacheResolve. */
void FormationUnitSetNodeTransform(uint32_t building_handle, uint32_t slot)
{
	FormationUnitSetNodeTransform_Locals *local = NULL;
	uint32_t building = 0, building_2 = 0, building_handle_2 = 0, eax = 0, edi = 0, edx = 0, formation_slot = 0, frame = 0, ignored = 0, ignored_2 = 0, slot_2 = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x64u;
	frame = g_esp;
	local = (FormationUnitSetNodeTransform_Locals *)XBOX_PTR(frame);
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(building_handle_2, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	local->at_C[0] = 0u;
	local->at_C[1] = 0x42B40000u;
	local->at_C[2] = 0x43340000u;
	local->at_C[3] = 0x43870000u;
	if (building_2 == 0u)
	{
		g_esp = g_esp + 0x64u;
		return;
	}
	formation_slot = 3u;
	if (Building_formation_slot(building_2) > 3)
		Building_formation_slot(building_2) = formation_slot;
	t1 = Building_formation_group(building_2);
	slot_2 = slot;
	Building_formation_slot(building_2) = slot_2;
	if (t1 == 0xFFu)
	{
		g_esp = g_esp + 0x64u;
		return;
	}
	eax = Building_scene(building_2);
	vcObjectCacheResolve(&eax, &ignored_2);
	edi = eax;
	eax = MEM32(edi + 0xBCu);
	vcObjectCacheResolve(&eax, &ignored_2);
	if (slot_2 == 0xFFFFFFFFu)
	{
		eax = Building_formation_group(building_2) * 0x138u + MEM32(edi + 0xCCu) + 0xCu;
		MEM32(eax) = MEM32(eax) | 4u;
		g_esp = g_esp + 0x64u;
		return;
	}
	eax = MEM32(edi + 0xCCu);
	edx = Building_formation_group(building_2) * 0x138u;
	MEM32(edx + eax + 0xCu) = MEM32(edx + eax + 0xCu) & ~4u;
	MatrixSetEulerAngles(frame + 0x1Cu, MEM32(frame + 0xCu + Building_formation_slot(building_2) * 4u), 0u, 0u);
	ObjectGetBoneTransform(Building_scene(building_2), Building_formation_group(building_2), frame + 0x40u, frame);
	ObjectSetBoneTransform(Building_scene(building_2), Building_formation_group(building_2), frame + 0x1Cu, frame);
	g_esp = g_esp + 0x64u;
}

/* Not a function: the return of FormationUnitSetNodeTransform, which the disassembler cut off as a
   function of its own: a lone ret. Nothing calls it. */
void FormationUnitSetNodeTransformReturn(void)
{
}

/* Builds a Building's stages from the node names of its model (BuildingCreateFromName): the node named
   with "RUB" is its rubble (+0x50, +0x59), hidden (node flags 0x14) like the later stages, and the one
   with "shadow" its shadow (+0x480, placed with FormationUnitSetNodeTransform); every other node is a
   stage of the group named from its fourth letter on (eight groups at most, counted in the
   BuildingModel's +0x40), at the step its third letter's digit says: step 0 is shown and is its group's
   node (group_nodes), the later ones are hidden (node flags 0x14), and each stage's next is its group's
   following step. Each stage starts with part_hit_points, added into hit_points; then the
   BuildingModel's per-node records get their lowest heights, heading, pitch and roll
   (ObjectGetBoneTransform, MatrixGetHeadingPitchRoll) and the points around each node's bounds. */
void BuildingBuildStagesFromModel(uint32_t handle_of_building, uint32_t building)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, ebx_2 = 0, ecx_2 = 0, edx_2 = 0;
	uint32_t building_2 = 0, building_3 = 0, building_4 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, formation_slot = 0, frame = 0, group_node_index = 0, group_nodes = 0, i = 0, i_2 = 0, i_3 = 0, i_4 = 0, i_5 = 0, j = 0, j_2 = 0, j_3 = 0, main_object = 0, scene = 0, stage_index = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t building_5 = 0, handle_of_building_2 = 0;
	uint8_t t3 = 0, t5 = 0;
	uint32_t t1 = 0, t2 = 0, t4 = 0, t6 = 0;
	float kept_group_angles = 0, kept_group_angles_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, f7 = 0, hit_points = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0x170u;
	frame = g_esp;
	handle_of_building_2 = handle_of_building;
	building_5 = building;
	building_2 = building;
	eax = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	i_2 = 0u;
	MEM32(frame + 8u) = eax;
	MEM32(eax + 0x40u) = 0u;
	eax = frame + 0x80u;
	ecx = 8u;
	do
	{
		MEM8(eax) = 0u;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 0x1Eu;
	} while (t1 != 1u);
	x86_rep_stos32(frame + 0x50u, 0xFFFFFFFFu, 8u);
	group_nodes = building_2 + 0x68u;
	MEM32(group_nodes) = 0u;
	MEM32(group_nodes + 4u) = 0u;
	scene = Building_scene(building_2);
	edx = vcObjectCacheHandle;
	if (scene != edx)
	{
		if (scene == i_2 || (scene & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			edx = scene;
			vc_class = vcClassByType(scene >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			vc_multi_sub_object = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		vc_multi_sub_object = eax;
	}
	MEM32(frame + 0x1Cu) = vc_multi_sub_object;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != edx)
	{
		if (main_object == i_2 || (main_object & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			eax = vc_multi_sub;
		}
	}
	MEM32(frame + 4u) = MEM32(eax + 0x14u);
	t2 = MEM32(eax);
	MEM32(frame + 0x18u) = eax;
	MEM32(frame + 0xCu) = i_2;
	if ((int32_t)i_2 < (int32_t)t2)
	{
		MEM32(frame + 0x10u) = 0u;
		MEM32(frame) = building + 0x71u;
		do
		{
			esi = MEM32(frame + 4u);
			MEM32(frame + 0x14u) = (int8_t)MEM8(esi + 2u) - 0x30u;
			eax = x86_call(crt_strstr, 0x001098CAu, 2, esi, RubNodeNameTag_VA);
			if (eax == 0u)
			{
				eax = x86_call(crt_strstr, 0x0010990Bu, 2, esi, 0x1A89D0u);
				if (eax == 0u)
				{
					group_node_index = 0xFFFFFFFFu;
					j_3 = 0u;
					edi = frame + 0x80u;
					do
					{
						esi = edi;
						eax = MEM32(frame + 4u) + 3u;
						for (;;)
						{
							edx_2 = MEM8(eax);
							ecx_2 = (uint8_t)edx_2;
							t3 = MEM8(esi);
							carry = edx_2 < t3;
							if (edx_2 != t3)
							{
								t4 = eax - eax - carry;
								carry = x86_carry_sub32(eax, eax, carry);
								eax = t4 + 1u - carry;
								break;
							}
							if (ecx_2 != 0u)
							{
								edx_2 = MEM8(eax + 1u);
								ecx_2 = (uint8_t)edx_2;
								t5 = MEM8(esi + 1u);
								carry = edx_2 < t5;
								if (edx_2 != t5)
								{
									t4 = eax - eax - carry;
									carry = x86_carry_sub32(eax, eax, carry);
									eax = t4 + 1u - carry;
									break;
								}
								esi += 2u;
								eax += 2u;
								if (ecx_2 != 0u)
									continue;
							}
							eax = 0u;
							break;
						}
						if (eax == 0u)
						{
							group_node_index = j_3;
							break;
						}
						if (MEM8(edi) == 0u && group_node_index == 0xFFFFFFFFu)
							group_node_index = j_3;
						edi += 0x1Eu;
						j_3++;
					} while ((int32_t)j_3 < 8);
					edx = frame + 0x80u + group_node_index * 0x1Eu;
					if (MEM8(edx) == 0u)
					{
						eax = MEM32(frame + 8u);
						MEM32(eax + 0x40u) = MEM32(eax + 0x40u) + 1u;
					}
					eax = MEM32(frame + 4u) + 3u;
					edx -= eax;
					do
					{
						ecx_2 = MEM8(eax);
						MEM8(edx + eax) = ecx_2;
						eax++;
					} while (ecx_2 != 0u);
					eax = MEM32(frame + 0x14u);
					ecx_2 = MEM8(frame + 0xCu);
					edx = eax + group_node_index * 4u;
					t6 = eax;
					eax = MEM32(frame + 0x1Cu);
					MEM8(frame + 0x50u + edx) = ecx_2;
					if (t6 == 0u)
					{
						edx = MEM32(frame);
						esi = MEM32(frame + 0x10u);
						MEM8(edx + 1u) = 0u;
						eax = MEM32(eax + 0xCCu) + esi + 0xCu;
						MEM32(eax) = MEM32(eax) & ~0x14u;
						Building_group_nodes(building_5)[(int32_t)group_node_index] = ecx_2;
						MEM8(edx) = group_node_index;
					}
					else
					{
						ecx = MEM32(frame);
						MEM8(ecx + 1u) = 1u;
						eax = MEM32(eax + 0xCCu) + MEM32(frame + 0x10u) + 0xCu;
						MEM32(eax) = MEM32(eax) | 0x14u;
						MEM8(ecx) = group_node_index;
					}
					i_2 = MEM32(frame + 0xCu);
				}
				else
				{
					building_3 = building_5;
					formation_slot = Building_formation_slot(building_3);
					Building_formation_group(building_3) = i_2;
					FormationUnitSetNodeTransform(handle_of_building_2, formation_slot);
				}
			}
			else
			{
				building_2 = building_5;
				ecx = MEM32(frame + 0x1Cu);
				eax = MEM32(frame + 0x10u);
				Building_kept_group(building_2) = i_2;
				Building_kept_scene_group(building_2) = MEM32(ecx + 0xCCu) + eax;
				eax = eax + MEM32(ecx + 0xCCu) + 0xCu;
				MEM32(eax) = MEM32(eax) | 0x14u;
			}
			esi = MEM32(frame + 0x10u);
			edx = MEM32(frame);
			MEM32(frame + 4u) = MEM32(frame + 4u) + 0x80u;
			eax = MEM32(MEM32(frame + 0x18u));
			i_2++;
			MEM32(frame + 0xCu) = i_2;
			MEM32(frame + 0x10u) = esi + 0x138u;
			MEM32(frame) = edx + 0x20u;
		} while ((int32_t)i_2 < (int32_t)eax);
	}
	building_4 = building_5;
	ebx = MEM32(frame + 0x18u);
	i_3 = 0u;
	Building_hit_points(building_4) = 0.0f;
	MEM32(building_4 + 0x3Cu) = 0u;
	if ((int32_t)MEM32(ebx) > 0)
	{
		esi = building_4 + 0x74u;
		do
		{
			if (i_3 != (uint32_t)Building_kept_group(building_4) && i_3 != (uint32_t)Building_formation_group(building_4))
			{
				edx_2 = 0xFFu;
				j = 0u;
				do
				{
					if (MEM8(frame + 0x50u + j * 4u) == i_3)
						edx_2 = MEM8(frame + 0x51u + j * 4u);
					if (MEM8(frame + 0x51u + j * 4u) == i_3)
						edx_2 = MEM8(frame + 0x52u + j * 4u);
					if (MEM8(frame + 0x52u + j * 4u) == i_3)
						edx_2 = MEM8(frame + 0x53u + j * 4u);
					if (MEM8(frame + 0x53u + j * 4u) == i_3)
						edx_2 = MEM8(frame + 0x54u + j * 4u);
					j++;
				} while ((int32_t)j < 8);
				MEM8(esi - 4u) = edx_2;
				MEMF(esi) = Building_part_hit_points(building_4);
				MEM8(esi - 1u) = 1u;
				hit_points = x87_round((double)Building_hit_points(building_4) + (double)Building_part_hit_points(building_4));
				MEM32(building_4 + 0x3Cu)++;
				Building_hit_points(building_4) = (float)hit_points;
			}
			esi += 0x20u;
			i_3++;
		} while ((int32_t)i_3 < (int32_t)MEM32(ebx));
	}
	edi = MEM32(frame + 8u);
	i = 0u;
	if ((int32_t)MEM32(ebx) > 0)
	{
		ecx = 0u;
		edx = edi + 0x44u;
		do
		{
			if (i != (uint32_t)Building_kept_group(building_4) && i != (uint32_t)Building_formation_group(building_4))
				MEM32(edx) = MEM32(ecx + MEM32(ebx + 0x14u) + 0x74u);
			ecx += 0x80u;
			edx += 0xD4u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(ebx));
	}
	i_4 = 0u;
	if ((int32_t)MEM32(edi + 0x40u) > 0)
	{
		edx = frame + 0x50u;
		ebx_2 = 0xFFu;
		do
		{
			eax_2 = MEM8(edx);
			if (eax_2 != ebx_2)
			{
				ecx = 0u;
				f0 = FLOAT_AT(eax_2 * 0xD4u + edi + 0x44u);
				do
				{
					stage_index = MEM8(edx + ecx);
					MEMF(edi + stage_index * 0xD4u + 0x44u) = (float)f0;
					building_4 = building_5;
					if (BuildingStage_next(Building_stages(building_4, (int32_t)stage_index)) == ebx_2)
						ecx = 4u;
					ecx++;
				} while ((int32_t)ecx < 4);
			}
			edx += 4u;
			i_4++;
		} while ((int32_t)i_4 < (int32_t)MEM32(edi + 0x40u));
	}
	ebx = MEM32(frame + 0x18u);
	i_5 = 0u;
	if ((int32_t)MEM32(ebx) > 0)
	{
		esi = MEM32(frame + 8u) + 0x48u;
		do
		{
			if (i_5 != (uint32_t)Building_kept_group(building_4) && i_5 != (uint32_t)Building_formation_group(building_4))
			{
				MEM32(esi) = 0x49742400u;
				j_2 = 0u;
				if ((int32_t)MEM32(ebx) > 0)
				{
					edx = MEM32(frame + 8u) + 0x44u;
					do
					{
						if (j_2 != (uint32_t)Building_kept_group(building_4) && j_2 != (uint32_t)Building_formation_group(building_4) && FLOAT_AT(edx) > FLOAT_AT(esi - 4u) && FLOAT_AT(edx) < FLOAT_AT(esi))
							MEM32(esi) = MEM32(edx);
						edx += 0xD4u;
						j_2++;
					} while ((int32_t)j_2 < (int32_t)MEM32(ebx));
				}
			}
			esi += 0xD4u;
			i_5++;
		} while ((int32_t)i_5 < (int32_t)MEM32(ebx));
	}
	i_2 = 0u;
	if ((int32_t)MEM32(MEM32(frame + 0x18u)) <= 0)
	{
		g_esp = g_esp + 0x170u;
		return;
	}
	esi = MEM32(frame + 8u);
	MEM32(frame + 0xCu) = i_2;
	edi = 0x41200000u;
	esi += 0x110u;
	do
	{
		vc_object_cache_handle = MEM32(MEM32(frame + 0xCu) + MEM32(MEM32(frame + 0x1Cu) + 0xCCu));
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
				ebp = 0u;
			else
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = vc_object_cache_data;
				ebp = vc_object_cache_data;
			}
		}
		else
			ebp = vcObjectCacheData;
		ObjectGetBoneTransform(MEM32(building_5 + 0x4Cu), i_2, frame + 0x50u, frame + 0x74u);
		MatrixGetHeadingPitchRoll(frame + 0x50u, esi - 4u, esi, esi + 4u);
		if (i_2 == (uint32_t)(int8_t)MEM8(building_5 + 0x59u))
		{
			building_3 = building_5;
			kept_group_angles = MEMF(frame + 0x78u);
			Building_kept_group_angles(building_3)[0] = MEMF(frame + 0x74u);
			kept_group_angles_2 = MEMF(frame + 0x7Cu);
			Building_kept_group_angles(building_3)[1] = kept_group_angles;
			Building_kept_group_angles(building_3)[2] = kept_group_angles_2;
		}
		f0 = FLOAT_AT(ebp + 0x28u);
		f1 = FLOAT_AT(ebp + 0x30u);
		MEM32(frame + 4u) = MEM32(ebp + 0x3Cu);
		f2 = FLOAT_AT(ebp + 0x34u);
		MEM32(esi - 0x90u) = edi;
		MEM32(esi - 0x84u) = edi;
		f3 = x87_round(f2 - f0);
		MEM32(esi - 0x78u) = edi;
		MEM32(esi - 0x6Cu) = edi;
		MEMF(frame + 8u) = (float)f3;
		f3 = x87_round(f3 * 0.16666667f);
		MEMF(frame) = (float)f3;
		f4 = x87_round(x87_round(FLOAT_AT(frame + 4u) + f1) * 0.5);
		f6 = x87_round(f2 - FLOAT_AT(frame));
		MEMF(frame + 0x34u) = (float)f4;
		MEM32(esi - 0x80u) = MEM32(frame + 0x34u);
		MEMF(frame) = (float)x87_round(x87_round(f2 + f0) * 0.5);
		eax = MEM32(frame);
		f7 = x87_round(FLOAT_AT(frame + 4u) - f1);
		MEM32(frame + 0x38u) = eax;
		MEM32(frame + 0x44u) = eax;
		MEMF(frame + 0x14u) = (float)f7;
		edx = eax;
		f7 = x87_round(f7 * 0.16666667f);
		MEM32(esi - 0x7Cu) = eax;
		MEM32(esi - 0x70u) = edx;
		MEMF(frame + 0x10u) = (float)f7;
		MEMF(frame + 0x40u) = (float)x87_round(f7 + f1);
		f7 = FLOAT_AT(frame + 4u);
		MEM32(esi - 0x74u) = MEM32(frame + 0x40u);
		f7 = x87_round(f7 - FLOAT_AT(frame + 0x10u));
		MEM32(frame + 0x44u) = edx;
		MEMF(frame + 0x4Cu) = (float)f7;
		t7 = f6;
		MEM32(esi - 0x68u) = MEM32(frame + 0x4Cu);
		MEMF(esi - 0x94u) = (float)x87_round(f3 + f0);
		MEMF(esi - 0x8Cu) = (float)f4;
		t8 = f4;
		f3 = t8;
		MEMF(esi - 0x88u) = (float)t7;
		MEM32(esi - 0x30u) = edi;
		f4 = x87_round(FLOAT_AT(frame + 8u) * 0.083333336f);
		MEMF(frame + 0x20u) = (float)x87_round(f0 - f4);
		MEM32(esi - 0x34u) = MEM32(frame + 0x20u);
		MEMF(frame + 0x28u) = (float)f3;
		eax = MEM32(frame + 0x28u);
		MEMF(frame + 0x2Cu) = (float)x87_round(f4 + f2);
		f4 = FLOAT_AT(frame);
		MEMF(frame + 0x38u) = (float)f4;
		MEMF(frame + 0x14u) = (float)x87_round(FLOAT_AT(frame + 0x14u) * 0.083333336f);
		f5 = x87_round(f1 - FLOAT_AT(frame + 0x14u));
		f6 = x87_round(FLOAT_AT(frame + 0x14u) + FLOAT_AT(frame + 4u));
		edx = MEM32(frame + 0x44u);
		MEMF(esi - 0x20u) = (float)f3;
		MEM32(esi - 0x28u) = MEM32(frame + 0x2Cu);
		t9 = f6;
		MEMF(esi - 0x1Cu) = (float)f4;
		MEM32(esi - 0x10u) = edx;
		MEM32(esi - 0x2Cu) = eax;
		MEMF(esi - 0x14u) = (float)f5;
		ecx = MEM32(frame + 0x38u);
		MEM32(esi - 0x24u) = edi;
		MEMF(esi - 8u) = (float)t9;
		MEM32(esi - 0x18u) = edi;
		MEM32(esi - 0xCu) = edi;
		t10 = f3;
		MEMF(esi - 0x64u) = (float)f0;
		MEM32(esi - 0x5Cu) = eax;
		eax = MEM32(frame + 4u);
		MEMF(esi - 0x58u) = (float)f2;
		MEM32(esi - 0x4Cu) = ecx;
		MEM32(esi - 0x40u) = edx;
		t11 = f1;
		MEMF(esi - 0x50u) = (float)t10;
		MEM32(esi - 0x38u) = eax;
		MEM32(esi - 0x60u) = edi;
		MEMF(esi - 0x44u) = (float)t11;
		MEM32(esi - 0x54u) = edi;
		MEM32(esi - 0x48u) = edi;
		MEM32(esi - 0x3Cu) = edi;
		MEM32(esi - 0xC4u) = 0xBF800000u;
		MEM32(esi - 0xB8u) = 0x3F800000u;
		MEM32(esi - 0xA4u) = 0xBF800000u;
		ecx = MEM32(frame + 0x18u);
		MEM32(esi - 0x98u) = 0x3F800000u;
		edx = MEM32(frame + 0xCu);
		MEM32(esi - 0xC0u) = 0u;
		MEM32(esi - 0xBCu) = 0u;
		MEM32(esi - 0xB4u) = 0u;
		MEM32(esi - 0xB0u) = 0u;
		MEM32(esi - 0xACu) = 0u;
		MEM32(esi - 0xA8u) = 0u;
		MEM32(esi - 0xA0u) = 0u;
		MEM32(esi - 0x9Cu) = 0u;
		eax = MEM32(ecx);
		esi += 0xD4u;
		MEM32(frame + 0xCu) = edx + 0x138u;
		i_2++;
	} while ((int32_t)i_2 < (int32_t)eax);
	g_esp = g_esp + 0x170u;
}

/* Resolves the owner object from the handle, creates a new scene object from the given name with
   vcMultiSubObjectCreateByName, releases the old one, registers the building type with
   BuildingTypeFindOrAddIndex, initialises it with SceneObjectSetTransform and
   vcSceneObjectSetCollisionGroups, hides it when the name matches DummyTargetText_VA, and builds its
   formation positions with BuildingBuildStagesFromModel. */
void BuildingCreateFromName(uint32_t building_handle, uint32_t name)
{
	uint32_t building = 0, building_2 = 0, building_handle_2 = 0, eax = 0, ignored = 0, ignored_2 = 0, multi_sub_object_handle = 0, multi_sub_object_handle_2 = 0, name_3 = 0, scene_2 = 0, type_index = 0;

	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(building_handle_2, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	name_3 = name;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(name_3);
	multi_sub_object_handle_2 = multi_sub_object_handle;
	if (multi_sub_object_handle_2 == 0u)
		return;
	scene_2 = Building_scene(building_2);
	if (scene_2 != 0u)
		vcObjectRelease(scene_2);
	Building_scene(building_2) = multi_sub_object_handle_2;
	type_index = BuildingTypeFindOrAddIndex(name_3);
	Building_type_index(building_2) = type_index;
	if (type_index == 0xFFFFFFFFu)
		return;
	SceneObjectSetTransform(Building_scene(building_2), building_2 + 0xCu, building_2);
	vcSceneObjectChangeFlags(Building_scene(building_2), 0u, 0x14u);
	vcSceneObjectSetCollisionGroups(Building_scene(building_2), 0x2000u);
	vcSceneObjectSetUser(Building_scene(building_2), building_handle_2);
	eax = x86_call(crt_stricmp, 0x00109FD4u, 2, name_3, DummyTargetText_VA);
	if (eax == 0u)
		vcSceneObjectChangeFlags(Building_scene(building_2), 0x14u, eax);
	BuildingBuildStagesFromModel(building_handle_2, building_2);
	Building_groups_spawned(building_2) = 0;
}

typedef volatile struct
{
	float at_0[3];
	float rotation[9];
	float hit_points;
	float part_hit_points;
} BuildingCreateFromDescriptor_Locals;

/* Copies a 0x38-byte spawn descriptor from edx, calls GameObjectCreate with its packed fields, stores
   the new object at ebx+4, and assigns its model through BuildingCreateFromName with the name table
   entry indexed by the object's +0x48 field. */
void BuildingCreateFromDescriptor(uint32_t building, uint32_t data, uint32_t building_handle)
{
	BuildingCreateFromDescriptor_Locals *local = NULL;
	uint32_t building_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0;
	float part_hit_points = 0, position = 0, position_2 = 0, rotation = 0, rotation_2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (BuildingCreateFromDescriptor_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0xEu);
	part_hit_points = Building_part_hit_points(building);
	local->hit_points = Building_hit_points(building);
	position = Building_position(building)[0];
	local->part_hit_points = part_hit_points;
	position_2 = Building_position(building)[1];
	local->at_0[0] = position;
	position = Building_position(building)[2];
	local->at_0[1] = position_2;
	rotation = Building_rotation(building)[0];
	local->at_0[2] = position;
	rotation_2 = Building_rotation(building)[1];
	local->rotation[0] = rotation;
	rotation = Building_rotation(building)[2];
	local->rotation[1] = rotation_2;
	rotation_2 = Building_rotation(building)[3];
	local->rotation[2] = rotation;
	rotation = Building_rotation(building)[4];
	local->rotation[3] = rotation_2;
	rotation_2 = Building_rotation(building)[5];
	local->rotation[4] = rotation;
	rotation = Building_rotation(building)[6];
	local->rotation[5] = rotation_2;
	rotation_2 = Building_rotation(building)[7];
	local->rotation[6] = rotation;
	rotation = Building_rotation(building)[8];
	local->rotation[7] = rotation_2;
	local->rotation[8] = rotation;
	GameObjectCreate(((int32_t)building_handle >> 18) & 0x1Fu, ((int32_t)building_handle >> 11) & 0x7Fu, frame, 0x38u, &object_handle, &ignored, &ignored_2);
	MEM32(data + 4u) = object_handle;
	if (building_handle != GameObjectLastHandle)
		GameObjectFromHandle(building_handle, &building_2, &ignored, &ignored_2);
	else
		building_2 = GameObjectLastObject;
	BuildingCreateFromName(MEM32(data + 4u), Building_type_index(building_2) * 0x1AC4u + BuildingTypes);
	g_esp = g_esp + 0x38u;
}

/* The Building type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t Building_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t building = 0, building_3 = 0, edi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, object_handle = 0, scene = 0, state_2 = 0;
	uint32_t building_6 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 2u)
		{
			if (state_2 != 1u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0xFFFBu)
					return 0u;
				handle_2 = handle;
				BuildingStateDestroy(object, game_object_entry, handle_2);
				return 1u;
			}
			BuildingStateMachineInitialize(game_object_entry, object, time);
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
				return 0u;
			Building_SpawnModelNodeObjects(game_object_entry, object);
			return 1u;
		}
		building_3 = object;
		building_6 = building_3;
		Building_groups_spawned(building_3) = 0;
		object_handle = vcObjectListGetNext(BuildingExplosionSounds_VA);
		vcSoundPlayAtPoint(object_handle, building_6);
		GameObjectEntry_timer(game_object_entry) = 0x1E;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id != 0xFFF9u)
		{
			if (id == 0xFFFEu)
			{
				building = object;
				scene = Building_scene(building);
				edi = 0u;
				if (scene != 0u)
					vcObjectRelease(scene);
				Building_scene(building) = edi;
				Building_kept_scene_group(building) = edi;
				return 1u;
			}
			if (id != 0xF001u)
			{
				if (id == 0xF000u)
				{
					BuildingCreateSceneObject(object, data);
					return 1u;
				}
				if (id == 0xFFFAu)
				{
					BuildingDestroyChildObject(object);
					return 1u;
				}
				if (id == 0xF004u)
				{
					BuildingCreateFromDescriptor(object, data, handle);
					return 1u;
				}
				if (id != 0xF006u)
					return 0u;
				MEM32(data) = Building_scene(object);
				return 1u;
			}
			BuildingTakeDamage(game_object_entry, object, data);
			return 1u;
		}
		BuildingInitialize(object, data, game_object_entry, time);
		return 1u;
	}
	building_3 = object;
	MEM32(Building_group_gone_VA(building_3)) = 0u;
	MEM32(Building_group_gone_VA(building_3) + 0x4u) = 0u;
	Building_load_flags(building_3) = 0u;
	return 1u;
}

typedef volatile struct
{
	uint8_t at_0;
	uint8_t gap_1[3];
	uint32_t at_4;
} Building_Load_Locals;

/* Reads an object of the Building type from a file (GameObjectLoad). Hands back its handle. */
uint32_t Building_Load(uint32_t file, uint32_t type, uint32_t family_version, uint32_t version)
{
	Building_Load_Locals *local = NULL;
	uint8_t eax = 0;
	uint32_t ebx = 0, esi = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, structure_handle = 0, structure_handle_2 = 0;
	uint32_t version_2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (Building_Load_Locals *)XBOX_PTR(frame);
	version_2 = version;
	file_2 = file;
	structure_handle = StructureReadFromFile(file_2, type, family_version);
	structure_handle_2 = structure_handle;
	if (structure_handle_2 == 0u)
	{
		g_esp = g_esp + 0x48u;
		return structure_handle;
	}
	if (structure_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(structure_handle_2, &object, &ignored, &ignored_2);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	vcFileReadBytes(file_2, frame + 8u, 0x40u);
	ebx = esi + 0x470u;
	vcFileReadIfOpen(file_2, ebx, 8u);
	if (MEM8(ebx) == 0xFFu)
		MEM32(esi + 0x478u) = 1u;
	ebx = version_2;
	if ((int32_t)ebx >= 1)
		vcFileReadU32(file_2, esi + 0x478u);
	if ((int32_t)ebx >= 2 && (int32_t)ebx < 5)
	{
		vcFileReadU32(file_2, frame);
		eax = (uint8_t)(local->at_0 + 1u);
		MEM8(esi + 0x490u) = eax;
		MEM8(esi + 0x491u) = eax;
		MEM8(esi + 0x492u) = eax;
		MEM8(esi + 0x493u) = eax;
	}
	if ((int32_t)ebx >= 3)
	{
		if ((int32_t)ebx >= 4)
			vcFileReadU32(file_2, esi + 0x484u);
		GameObjectLoad(file_2, &object_handle, &ignored_2);
		MEM32(esi + 0x40u) = object_handle;
	}
	if ((int32_t)ebx >= 5)
	{
		vcFileReadU32(file_2, frame);
		MEM8(esi + 0x490u) = local->at_0;
		vcFileReadU32(file_2, frame);
		MEM8(esi + 0x491u) = local->at_0;
		vcFileReadU32(file_2, frame);
		MEM8(esi + 0x492u) = local->at_0;
		vcFileReadU32(file_2, frame);
		MEM8(esi + 0x493u) = local->at_0;
	}
	if ((int32_t)ebx < 6)
		local->at_4 = 1u;
	else
		vcFileReadU32(file_2, frame + 4u);
	BuildingSetMarkerHidden(structure_handle_2, local->at_4);
	BuildingCreateFromName(structure_handle_2, frame + 8u);
	BuildingLoadFinalize(structure_handle_2);
	g_esp = g_esp + 0x48u;
	return structure_handle_2;
}

/* Registers the Building type (Structure 0), its asset building_explosion.wav: fills its GameObjectType
   and stores it in its family. */
void Building_Register(uint32_t edx, uint32_t family)
{
	uint32_t building_types = 0, eax = 0, game_object_family = 0;

	game_object_family = family;
	GameObjectType_size(BuildingType_VA) = 0x494u;
	GameObjectType_startup(BuildingType_VA) = Building_Startup_VA;
	GameObjectType_shutdown(BuildingType_VA) = Building_Shutdown_VA;
	GameObjectType_state_machine(BuildingType_VA) = Building_StateMachine_VA;
	GameObjectType_load(BuildingType_VA) = Building_Load_VA;
	GameObjectType_collect(BuildingType_VA) = vcDefault_ReturnZero_VA;
	GameObjectType_version(BuildingType_VA) = 6u;
	GameObjectType_flags(BuildingType_VA) = 1u;
	GameObjectFamily_types(game_object_family)[0] = BuildingType_VA;
	g_edx = edx;
	x86_call(crt_malloc, 0x0010A526u, 1, 0x35880u);
	eax = g_eax;
	building_types = eax;
	BuildingTypes = building_types;
	x86_rep_stos32(building_types, 0u, 0xD620u);
}

void StructureFamilyRegister_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StructureFamilyRegister(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingTypeTableShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = BuildingTypeTableShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StructureIsAlive_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	StructureIsAlive(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SceneObjectCopyTransform_entry(void)
{
	SceneObjectCopyTransform(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void StructureReadFromFile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StructureReadFromFile(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NamedObjectPoolAcquire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NamedObjectPoolAcquire(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NamedObjectPoolRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NamedObjectPoolRelease(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectModelInit_entry(void)
{
	SceneObjectModelInit(g_eax, g_ecx, ARG32(0));
	g_esp += 4u;
}

void ObjectSwapStructureTakeDamage_entry(void)
{
	ObjectSwapStructureTakeDamage(g_ecx, g_edx, ARG32(1));
	g_esp += 4u;
}

void SceneObjectModelClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectModelClear(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectModelsAttach_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectModelsAttach(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSetPrimaryModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSetPrimaryModel(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSetSecondaryModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSetSecondaryModel(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSetEffectName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSetEffectName(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSetSwapEffectName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSetSwapEffectName(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NamedObjectPoolFindIdle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NamedObjectPoolFindIdle(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureClone_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureClone(g_edx, g_ebx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectAttachByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectAttachByName(g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSwap_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSwap(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructure_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectSwapStructure_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructure_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectSwapStructure_Load(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructure_Register_entry(void)
{
	ObjectSwapStructure_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingTypeFindOrAddIndex_entry(void)
{
	g_eax = BuildingTypeFindOrAddIndex(ARG32(0));
	g_esp += 4u;
}

void BuildingInitialize_entry(void)
{
	BuildingInitialize(g_eax, g_ecx, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void BuildingStateDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingStateDestroy(g_eax, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingCreateSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingCreateSceneObject(g_eax, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Building_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Building_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingTypeTableFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = BuildingTypeTableFree(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSetMarkerHidden_entry(void)
{
	BuildingSetMarkerHidden(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void BuildingInitNodeTransforms_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingInitNodeTransforms(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingClearNodeFlags_entry(void)
{
	BuildingClearNodeFlags(g_eax);
	g_esp += 4u;
}

void BuildingTakeDamage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingTakeDamage(g_eax, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingDestroyChildObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingDestroyChildObject(ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelUpdateSubObjectTransforms_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelUpdateSubObjectTransforms(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingStateMachineInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingStateMachineInitialize(ARG32(0), ARG32(2), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_SpawnModelNodeObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	Building_SpawnModelNodeObjects(g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingLoadFinalize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingLoadFinalize(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FormationUnitSetNodeTransform_entry(void)
{
	FormationUnitSetNodeTransform(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FormationUnitSetNodeTransformReturn_entry(void)
{
	FormationUnitSetNodeTransformReturn();
	g_esp += 4u;
}

void BuildingBuildStagesFromModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingBuildStagesFromModel(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingCreateFromName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingCreateFromName(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingCreateFromDescriptor_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingCreateFromDescriptor(g_edx, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Building_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Building_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Building_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	Building_Register(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
