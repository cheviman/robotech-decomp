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
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(StructureFamily_VA, 0u, 0x86u);
	family = StructureFamily_VA;
	GameObjectFamily_name(StructureFamily_VA) = StructureText_VA;
	GameObjectFamily_startup(StructureFamily_VA) = 0u;
	GameObjectFamily_shutdown(StructureFamily_VA) = 0u;
	GameObjectFamily_version(StructureFamily_VA) = 1u;
	GameObjectFamily_type_count(StructureFamily_VA) = 2u;
	Building_Register(edx, family);
	family = StructureFamily_VA;
	ObjectSwapStructure_Register(family);
	definition = StructureFamily_VA;
	family = 5u;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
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
	{
		structure_handle = structure_handle_2;
		GameObjectFromHandle(structure_handle, &structure, p_ecx, p_edx);
	}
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
	Building_position_BITS(building_2)[0] = Building_rotation_BITS(building)[6];
	Building_position_BITS(building_2)[1] = Building_rotation_BITS(building)[7];
	Building_position_BITS(building_2)[2] = Building_rotation_BITS(building)[8];
	Building_rotation_BITS(building_2)[0] = Building_position_BITS(building)[0];
	Building_rotation_BITS(building_2)[1] = Building_position_BITS(building)[1];
	Building_rotation_BITS(building_2)[2] = Building_position_BITS(building)[2];
	Building_rotation_BITS(building_2)[3] = Building_rotation_BITS(building)[0];
	Building_rotation_BITS(building_2)[4] = Building_rotation_BITS(building)[1];
	Building_rotation_BITS(building_2)[5] = Building_rotation_BITS(building)[2];
	Building_rotation_BITS(building_2)[6] = Building_rotation_BITS(building)[3];
	Building_rotation_BITS(building_2)[7] = Building_rotation_BITS(building)[4];
	Building_rotation_BITS(building_2)[8] = Building_rotation_BITS(building)[5];
}

/* Reads a structure record with FileReadTriples, FileReadMatrix and vcFileReadU32, creates its game
   object with GameObjectCreateInFile, and when the record's count is positive reads the next u32 into
   the object's field 0x44 (otherwise zeroes it). */
uint32_t StructureReadFromFile(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t buffer = 0, count = 0, data = 0, eax = 0, edi = 0, family = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, size = 0, to = 0, type_2 = 0;
	uint32_t saved_family_version = 0, saved_type = 0;

	g_esp = g_esp - 0x38u;
	saved_type = type;
	saved_family_version = family_version;
	file_2 = file;
	x86_rep_stos32(g_esp, 0u, 0xEu);
	count = 1u;
	buffer = g_esp;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	buffer = g_esp + 0xCu;
	file = file_2;
	FileReadMatrix(file, buffer);
	to = g_esp + 0x30u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000D81C9u, 2, file, to);
	ignored_2 = g_edx;
	to = g_esp + 0x34u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000D81D4u, 2, file, to);
	ignored_2 = g_edx;
	size = 0x38u;
	data = g_esp;
	type_2 = saved_type;
	family = 5u;
	file = file_2;
	eax = GameObjectCreateInFile(file, family, type_2, data, size);
	edi = eax;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if ((int32_t)saved_family_version <= 0)
	{
		MEM32(eax + 0x44u) = 0u;
		eax = edi;
		g_esp = g_esp + 0x38u;
		return eax;
	}
	to = eax + 0x44u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x000D8221u, 2, file, to);
	ignored_2 = g_edx;
	eax = edi;
	g_esp = g_esp + 0x38u;
	return eax;
}

/* Searches the named-object table at 0x2274E0 for one whose vcObjectGetName matches arg0 (crt_stricmp)
   and bumps its count at 0x227580, otherwise creates it with vcObjectGet(0xB, arg0), changes its scene
   flags with vcSceneObjectChangeFlags, runs vcSceneObjectSetCollisionGroups and
   vcParticleSystemStopEmitting, and stores it in the table. */
void NamedObjectPoolAcquire(uint32_t name)
{
	uint32_t clear = 0, eax = 0, ebx = 0, edi = 0, esi = 0, first = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_2 = 0, name_3 = 0, second = 0, set = 0, type = 0;
	uint32_t saved_name = 0;

	name_2 = name;
	edi = 0u;
	for (;;)
	{
		eax = NamedObjectRow_objects(NamedObjectPool(edi))[0];
		if (eax == 0u)
		{
			edi++;
			if ((int32_t)edi >= 0x14)
				break;
			continue;
		}
		saved_name = name_2;
		handle = eax;
		eax = x86_call(vcObjectGetName_entry, 0x00106ED2u, 1, handle);
		first = eax;
		second = saved_name;
		eax = x86_call(crt_stricmp, 0x00106EDBu, 2, first, second);
		if (eax == 0u)
		{
			NamedObjectPoolCounts(edi) = NamedObjectPoolCounts(edi) + 1u;
			ebx = 1u;
			eax = NamedObjectRow_objects_VA(NamedObjectPool(edi)) + 0x4u;
			while (MEM32(eax) != 0u)
			{
				ebx++;
				eax += 4u;
				if ((int32_t)ebx >= 2)
					return;
			}
			name_3 = name_2;
			type = 0xBu;
			eax = x86_call(vcObjectGet_entry, 0x00106F3Bu, 2, type, name_3);
			clear = 0u;
			esi = eax;
			set = 0x14u;
			handle = esi;
			x86_call(vcSceneObjectChangeFlags_entry, 0x00106F47u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			groups = 8u;
			handle = esi;
			vcSceneObjectSetCollisionGroups(handle, groups);
			handle = esi;
			vcParticleSystemStopEmitting(handle);
			MEM32((ebx + edi * 2u) * 4u + NamedObjectPool_VA) = esi;
			return;
		}
		edi++;
		if ((int32_t)edi >= 0x14)
			break;
	}
	esi = 0u;
	while (NamedObjectRow_objects(NamedObjectPool(esi))[0] != 0u)
	{
		esi++;
		if ((int32_t)esi >= 0x14)
			return;
	}
	name_3 = name_2;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x00106F6Fu, 2, type, name_3);
	clear = 0u;
	edi = eax;
	set = 0x14u;
	handle = edi;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00106F7Bu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	groups = 8u;
	handle = edi;
	vcSceneObjectSetCollisionGroups(handle, groups);
	handle = edi;
	vcParticleSystemStopEmitting(handle);
	eax = NamedObjectPoolCounts(esi);
	NamedObjectRow_objects(NamedObjectPool(esi))[0] = edi;
	NamedObjectPoolCounts(esi) = eax + 1u;
}

/* Searches the global named-object table at 0x2274E0/0x227580 for an entry whose vcObjectGetName matches
   arg0, decrements that entry's count, and once it reaches zero releases both of the entry's objects
   with vcObjectRelease. */
void NamedObjectPoolRelease(uint32_t name)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, first = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, second = 0;
	uint32_t stack = 0, saved_name = 0;
	uint32_t t1 = 0;

	saved_name = name;
	ebx = NamedObjectPool_VA;
	ebp = NamedObjectPoolCounts_VA;
	do
	{
		edi = 0u;
		esi = ebx;
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				stack = saved_name;
				handle = eax;
				eax = x86_call(vcObjectGetName_entry, 0x00106FD5u, 1, handle);
				first = eax;
				second = stack;
				eax = x86_call(crt_stricmp, 0x00106FDEu, 2, first, second);
				if (eax == 0u)
				{
					MEM32(ebp) = MEM32(ebp) - 1u;
					break;
				}
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 2);
		if ((int32_t)MEM32(ebp) <= 0)
		{
			esi = ebx;
			edi = 2u;
			do
			{
				handle = MEM32(esi);
				x86_call(vcObjectRelease_entry, 0x00107008u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(esi) = 0u;
				esi += 4u;
				t1 = edi;
				edi = t1 - 1u;
			} while (t1 != 1u);
		}
		ebp += 4u;
		ebx += 8u;
	} while ((int32_t)ebp < 0x2275D0);
}

/* Initializes a scene object (eax) from a template (ecx): copies the floats at source +0x30/+0x34 into
   +0x34/+0x38, clears the model name strings at +0x48/+0x8C and the objects at +0x88/+0xCC, sets +0x3C
   to 1 and +0x150/+0x154 to 1000, and stores -1 in entry's +0x18. */
void SceneObjectModelInit(uint32_t object, uint32_t data, uint32_t entry)
{
	ObjectSwapStructure_hit_points_BITS(object) = StructureStart_hit_points_BITS(data);
	ObjectSwapStructure_part_hit_points_BITS(object) = StructureStart_part_hit_points_BITS(data);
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
void ObjectSwapStructureTakeDamage(uint32_t ecx, uint32_t edx, uint32_t data)
{
	uint32_t eax = 0;
	double f0 = 0;

	if (!((double)ObjectSwapStructure_hit_points(ecx) <= 0.0f))
	{
		f0 = x87_round((double)ObjectSwapStructure_hit_points(ecx) - FLOAT_AT(data + 8u));
		ObjectSwapStructure_hit_points(ecx) = (float)f0;
		if (f0 <= 0.0f)
		{
			eax = GameObjectEntry_flags(edx) | 1u;
			GameObjectEntry_next_state(edx) = 0;
			GameObjectEntry_flags(edx) = eax;
		}
	}
}

/* Clears the object's model state by releasing the objects at +0x88 and +0xCC with vcObjectRelease and
   the pooled name entries at +0xD0 and +0x110 via NamedObjectPoolRelease, zeroing each field. */
void SceneObjectModelClear(uint32_t eax)
{
	uint8_t eax_2 = 0;
	uint32_t ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, primary_model = 0, secondary_model = 0, vc_scene_object_handle = 0;

	esi = eax;
	primary_model = ObjectSwapStructure_primary_model(esi);
	ebx = 0u;
	if (primary_model != 0u)
	{
		vc_scene_object_handle = primary_model;
		x86_call(vcObjectRelease_entry, 0x001070E6u, 1, vc_scene_object_handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		ObjectSwapStructure_primary_model(esi) = ebx;
		MEM8(ObjectSwapStructure_primary_model_name_VA(esi)) = ebx;
	}
	secondary_model = ObjectSwapStructure_secondary_model(esi);
	if (secondary_model != ebx)
	{
		vc_scene_object_handle = secondary_model;
		x86_call(vcObjectRelease_entry, 0x00107102u, 1, vc_scene_object_handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		ObjectSwapStructure_secondary_model(esi) = ebx;
		MEM8(ObjectSwapStructure_secondary_model_name_VA(esi)) = ebx;
	}
	edi = esi + 0xD0u;
	if (MEM8(ObjectSwapStructure_effect_name_VA(esi)) != ebx)
	{
		name = edi;
		NamedObjectPoolRelease(name);
		MEM8(edi) = ebx;
	}
	eax_2 = MEM8(ObjectSwapStructure_swap_effect_name_VA(esi));
	esi += 0x110u;
	if (eax_2 != ebx)
	{
		name = esi;
		NamedObjectPoolRelease(name);
		MEM8(esi) = ebx;
	}
}

/* Calls SceneObjectCopyTransform on the object and re-attaches its +0x88 and +0xCC model objects to arg1
   via SceneObjectSetTransform. */
void SceneObjectModelsAttach(uint32_t object, uint32_t transform)
{
	uint32_t matrix = 0, object_swap_structure = 0, object_swap_structure_2 = 0, position = 0, primary_model = 0, secondary_model = 0, source = 0, vc_scene_object_handle = 0;

	object_swap_structure = object;
	source = transform;
	object_swap_structure_2 = object_swap_structure;
	SceneObjectCopyTransform(object_swap_structure_2, source);
	primary_model = ObjectSwapStructure_primary_model(object_swap_structure);
	if (primary_model != 0u)
	{
		position = transform + 0x24u;
		matrix = transform;
		vc_scene_object_handle = primary_model;
		SceneObjectSetTransform(vc_scene_object_handle, matrix, position);
	}
	secondary_model = ObjectSwapStructure_secondary_model(object_swap_structure);
	if (secondary_model != 0u)
	{
		position = transform + 0x24u;
		matrix = transform;
		vc_scene_object_handle = secondary_model;
		SceneObjectSetTransform(vc_scene_object_handle, matrix, position);
	}
}

/* Sets the primary model name at +0x48 and, when non-empty, clones the object returned by
   vcObjectGetFirstReference into +0x88, applies vcSceneObjectChangeFlags, attaches it with
   SceneObjectSetTransform and assigns the handle with vcSceneObjectSetUser. */
void ObjectSwapStructureSetPrimaryModel(uint32_t object_handle, uint32_t model_name)
{
	uint32_t clear = 0, count = 0, destination = 0, eax = 0, ebx = 0, edi = 0, first = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, name = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_3 = 0, object_swap_structure_handle = 0, object_swap_structure_handle_2 = 0, object_swap_structure_handle_3 = 0, primary_model = 0, primary_model_2 = 0, second = 0, set = 0, source = 0, vc_scene_object_handle = 0;
	uint32_t saved_model_name = 0;

	saved_model_name = model_name;
	object_swap_structure_handle = object_handle;
	if (object_swap_structure_handle != GameObjectLastHandle)
	{
		object_swap_structure_handle_2 = object_swap_structure_handle;
		GameObjectFromHandle(object_swap_structure_handle_2, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	ebx = saved_model_name;
	edi = object_swap_structure_2 + 0x48u;
	second = ebx;
	first = edi;
	eax = x86_call(crt_stricmp, 0x001071C2u, 2, first, second);
	if (eax == 0u)
		return;
	count = 0x40u;
	source = ebx;
	destination = edi;
	x86_call(crt_strncpy, 0x001071D6u, 3, destination, source, count);
	ignored_2 = g_edx;
	primary_model_2 = ObjectSwapStructure_primary_model(object_swap_structure_2);
	if (primary_model_2 != 0u)
	{
		vc_scene_object_handle = primary_model_2;
		x86_call(vcObjectRelease_entry, 0x001071E9u, 1, vc_scene_object_handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		ObjectSwapStructure_primary_model(object_swap_structure_2) = 0u;
	}
	if (MEM8(edi) != 0u)
	{
		name = edi;
		eax = vcObjectGetFirstReference(name);
		edi = eax;
		if (edi == 0u)
			return;
		handle = edi;
		eax = x86_call(vcObjectClone_entry, 0x00107210u, 1, handle);
		ObjectSwapStructure_primary_model(object_swap_structure_2) = eax;
		if (eax != 0u)
		{
			clear = 0x14u;
			set = 0u;
			handle = eax;
			x86_call(vcSceneObjectChangeFlags_entry, 0x00107227u, 3, handle, set, clear);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			groups = 8u;
			primary_model = ObjectSwapStructure_primary_model(object_swap_structure_2);
			vcSceneObjectSetCollisionGroups(primary_model, groups);
			object_swap_structure_3 = object_swap_structure_2;
			matrix = object_swap_structure_2 + 0xCu;
			primary_model = ObjectSwapStructure_primary_model(object_swap_structure_2);
			SceneObjectSetTransform(primary_model, matrix, object_swap_structure_3);
			object_swap_structure_handle_3 = object_swap_structure_handle;
			primary_model = ObjectSwapStructure_primary_model(object_swap_structure_2);
			x86_call(vcSceneObjectSetUser_entry, 0x00107253u, 2, primary_model, object_swap_structure_handle_3);
		}
		handle = edi;
		x86_call(vcObjectRelease_entry, 0x0010725Cu, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
}

/* Sets the secondary model name at +0x8C and, when non-empty, clones the object returned by
   vcObjectGetFirstReference into +0xCC, applies vcSceneObjectChangeFlags and attaches it with
   SceneObjectSetTransform. */
void ObjectSwapStructureSetSecondaryModel(uint32_t object_handle, uint32_t model_name)
{
	uint32_t clear = 0, count = 0, destination = 0, eax = 0, ebx = 0, edi = 0, first = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, name = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_3 = 0, object_swap_structure_handle = 0, object_swap_structure_handle_2 = 0, second = 0, secondary_model = 0, secondary_model_2 = 0, set = 0, source = 0, vc_scene_object_handle = 0;
	uint32_t saved_model_name = 0;

	saved_model_name = model_name;
	object_swap_structure_handle = object_handle;
	if (object_swap_structure_handle != GameObjectLastHandle)
	{
		object_swap_structure_handle_2 = object_swap_structure_handle;
		GameObjectFromHandle(object_swap_structure_handle_2, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	ebx = saved_model_name;
	edi = object_swap_structure_2 + 0x8Cu;
	second = ebx;
	first = edi;
	eax = x86_call(crt_stricmp, 0x001072A3u, 2, first, second);
	if (eax == 0u)
		return;
	count = 0x40u;
	source = ebx;
	destination = edi;
	x86_call(crt_strncpy, 0x001072B7u, 3, destination, source, count);
	ignored_2 = g_edx;
	secondary_model = ObjectSwapStructure_secondary_model(object_swap_structure_2);
	if (secondary_model != 0u)
	{
		vc_scene_object_handle = secondary_model;
		x86_call(vcObjectRelease_entry, 0x001072CAu, 1, vc_scene_object_handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		ObjectSwapStructure_secondary_model(object_swap_structure_2) = 0u;
	}
	if (MEM8(edi) != 0u)
	{
		name = edi;
		eax = vcObjectGetFirstReference(name);
		edi = eax;
		if (edi != 0u)
		{
			handle = edi;
			eax = x86_call(vcObjectClone_entry, 0x001072F1u, 1, handle);
			ObjectSwapStructure_secondary_model(object_swap_structure_2) = eax;
			if (eax != 0u)
			{
				clear = 0u;
				set = 0x14u;
				handle = eax;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00107308u, 3, handle, set, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
				groups = 8u;
				secondary_model_2 = ObjectSwapStructure_secondary_model(object_swap_structure_2);
				vcSceneObjectSetCollisionGroups(secondary_model_2, groups);
				object_swap_structure_3 = object_swap_structure_2;
				matrix = object_swap_structure_2 + 0xCu;
				secondary_model_2 = ObjectSwapStructure_secondary_model(object_swap_structure_2);
				SceneObjectSetTransform(secondary_model_2, matrix, object_swap_structure_3);
			}
			handle = edi;
			x86_call(vcObjectRelease_entry, 0x00107330u, 1, handle);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
		}
	}
}

/* Sets the pooled name at +0xD0 and, when non-empty, calls NamedObjectPoolAcquire to register that name
   in the named-object pool. */
void ObjectSwapStructureSetEffectName(uint32_t object_handle, uint32_t name)
{
	uint32_t count = 0, destination = 0, eax = 0, edi = 0, esi = 0, first = 0, handle = 0, ignored = 0, ignored_2 = 0, name_2 = 0, object_handle_2 = 0, second = 0, source = 0;
	uint32_t saved_name = 0;

	saved_name = name;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	edi = saved_name;
	esi = eax + 0xD0u;
	second = edi;
	first = esi;
	eax = x86_call(crt_stricmp, 0x0010736Fu, 2, first, second);
	if (eax != 0u)
	{
		count = 0x40u;
		source = edi;
		destination = esi;
		x86_call(crt_strncpy, 0x0010737Fu, 3, destination, source, count);
		ignored_2 = g_edx;
		if (MEM8(esi) != 0u)
		{
			name_2 = esi;
			NamedObjectPoolAcquire(name_2);
		}
	}
}

/* Looks up the game object for object_handle with GameObjectFromHandle and, if its 0x40-byte name at
   offset 0x110 differs from name by crt_stricmp, copies name in with crt_strncpy and calls
   NamedObjectPoolAcquire when the first byte is set. */
void ObjectSwapStructureSetSwapEffectName(uint32_t object_handle, uint32_t name)
{
	uint32_t count = 0, destination = 0, eax = 0, edi = 0, esi = 0, first = 0, handle = 0, ignored = 0, ignored_2 = 0, name_2 = 0, object_handle_2 = 0, second = 0, source = 0;
	uint32_t saved_name = 0;

	saved_name = name;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	edi = saved_name;
	esi = eax + 0x110u;
	second = edi;
	first = esi;
	eax = x86_call(crt_stricmp, 0x001073CFu, 2, first, second);
	if (eax != 0u)
	{
		count = 0x40u;
		source = edi;
		destination = esi;
		x86_call(crt_strncpy, 0x001073DFu, 3, destination, source, count);
		ignored_2 = g_edx;
		if (MEM8(esi) != 0u)
		{
			name_2 = esi;
			NamedObjectPoolAcquire(name_2);
		}
	}
}

/* Walks the 0x14-entry object table at 0x2274E0 comparing each object's vcObjectGetName with
   crt_stricmp, resolving entries through vcClassByType and vcObjectCacheHandle/vcObjectCacheData, and
   returns the matching handle whose 0xEC flag has bit 0x20 set. */
void NamedObjectPoolFindIdle(uint32_t *p_eax, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t eax = *p_eax;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	esi_2 = eax;
	ebp_2 = 0u;
	for (;;)
	{
		eax_2 = NamedObjectRow_objects(NamedObjectPool(ebp_2))[0];
		if (eax_2 == 0u)
		{
			ebp_2++;
			if ((int32_t)ebp_2 >= 0x14)
				break;
			continue;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		eax_2 = x86_call(vcObjectGetName_entry, 0x00107422u, 0);
		g_esp = g_esp + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		eax_2 = x86_call(crt_stricmp, 0x0010742Bu, 0);
		g_esp = g_esp + 8u;
		if (eax_2 == 0u)
		{
			edi_2 = vcObjectCacheHandle;
			ecx = vcObjectCacheData;
			edx = 0u;
			esi_2 = NamedObjectPool(ebp_2);
			do
			{
				eax_2 = MEM32(esi_2);
				if (eax_2 != 0u)
				{
					if (eax_2 == edi_2)
					{
						eax_2 = ecx;
						if (eax_2 != 0u && (MEM8(eax_2 + 0xECu) & 0x20u) != 0u)
						{
							edi_2 = MEM32(g_esp);
							eax_2 = MEM32((edx + ebp_2 * 2u) * 4u + NamedObjectPool_VA);
							g_esp = g_esp + 4u;
							esi_2 = MEM32(g_esp);
							g_esp = g_esp + 4u;
							ebp_2 = MEM32(g_esp);
							g_esp = g_esp + 4u;
							*p_eax = eax_2;
							*p_ebp = ebp_2;
							*p_esi = esi_2;
							*p_edi = edi_2;
							return;
						}
					}
					else if ((eax_2 & ~0xFFFFFFu) == 0u)
					{
						edi_2 = eax_2;
						ecx = vcClassByType(eax_2 >> 16);
						vcObjectCacheHandle = edi_2;
						ecx = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
						vcObjectCacheData = ecx;
						eax_2 = ecx;
						if (eax_2 != 0u && (MEM8(eax_2 + 0xECu) & 0x20u) != 0u)
						{
							edi_2 = MEM32(g_esp);
							eax_2 = MEM32((edx + ebp_2 * 2u) * 4u + NamedObjectPool_VA);
							g_esp = g_esp + 4u;
							esi_2 = MEM32(g_esp);
							g_esp = g_esp + 4u;
							ebp_2 = MEM32(g_esp);
							g_esp = g_esp + 4u;
							*p_eax = eax_2;
							*p_ebp = ebp_2;
							*p_esi = esi_2;
							*p_edi = edi_2;
							return;
						}
					}
				}
				edx++;
				esi_2 += 4u;
			} while ((int32_t)edx < 2);
			edi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			eax_2 = 0u;
			g_esp = g_esp + 4u;
			ebp_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			*p_eax = eax_2;
			*p_ebp = ebp_2;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
		ebp_2++;
		if ((int32_t)ebp_2 >= 0x14)
			break;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	eax_2 = 0u;
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Creates a game object with GameObjectCreate from the class bits of the source handle and copies the
   source object's fields onto it via ObjectSwapStructureSetSecondaryModel (+0x8C),
   ObjectSwapStructureSetPrimaryModel (+0x48), ObjectSwapStructureSetEffectName (+0xD0),
   ObjectSwapStructureSetSwapEffectName (+0x110), +0x154 and +0x150. */
void ObjectSwapStructureClone(uint32_t data, uint32_t source_handle, uint32_t message_data)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, esi = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, model_name = 0, name = 0, object_handle = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_handle = 0, part_hit_points = 0, start_data = 0, start_data_size = 0, type = 0;
	uint32_t saved_message_data = 0;

	g_esp = g_esp - 0x38u;
	saved_message_data = message_data;
	x86_rep_stos32(g_esp, 0u, 0xEu);
	part_hit_points = ObjectSwapStructure_part_hit_points_BITS(data);
	MEM32(g_esp + 0x30u) = ObjectSwapStructure_hit_points_BITS(data);
	eax = ObjectSwapStructure_position_BITS(data)[0];
	MEM32(g_esp + 0x34u) = part_hit_points;
	ecx = ObjectSwapStructure_position_BITS(data)[1];
	MEM32(g_esp) = eax;
	eax = ObjectSwapStructure_position_BITS(data)[2];
	MEM32(g_esp + 4u) = ecx;
	ecx = ObjectSwapStructure_rotation_BITS(data)[0];
	MEM32(g_esp + 8u) = eax;
	eax = ObjectSwapStructure_rotation_BITS(data)[1];
	MEM32(g_esp + 0xCu) = ecx;
	ecx = ObjectSwapStructure_rotation_BITS(data)[2];
	MEM32(g_esp + 0x10u) = eax;
	eax = ObjectSwapStructure_rotation_BITS(data)[3];
	MEM32(g_esp + 0x14u) = ecx;
	ecx = ObjectSwapStructure_rotation_BITS(data)[4];
	MEM32(g_esp + 0x18u) = eax;
	eax = ObjectSwapStructure_rotation_BITS(data)[5];
	MEM32(g_esp + 0x1Cu) = ecx;
	ecx = ObjectSwapStructure_rotation_BITS(data)[6];
	MEM32(g_esp + 0x20u) = eax;
	eax = ObjectSwapStructure_rotation_BITS(data)[7];
	MEM32(g_esp + 0x24u) = ecx;
	ecx = ObjectSwapStructure_rotation_BITS(data)[8];
	MEM32(g_esp + 0x28u) = eax;
	MEM32(g_esp + 0x2Cu) = ecx;
	start_data_size = 0x38u;
	start_data = g_esp;
	type = ((int32_t)source_handle >> 11) & 0x7Fu;
	family = ((int32_t)source_handle >> 18) & 0x1Fu;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
	esi = eax;
	MEM32(saved_message_data + 4u) = esi;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	if (source_handle != GameObjectLastHandle)
	{
		object_swap_structure_handle = source_handle;
		GameObjectFromHandle(object_swap_structure_handle, &object_swap_structure, &ignored, &ignored_2);
		object_swap_structure_2 = object_swap_structure;
	}
	else
		object_swap_structure_2 = GameObjectLastObject;
	model_name = object_swap_structure_2 + 0x8Cu;
	object_handle = esi;
	ObjectSwapStructureSetSecondaryModel(object_handle, model_name);
	model_name = object_swap_structure_2 + 0x48u;
	object_handle = esi;
	ObjectSwapStructureSetPrimaryModel(object_handle, model_name);
	name = object_swap_structure_2 + 0xD0u;
	object_handle = esi;
	ObjectSwapStructureSetEffectName(object_handle, name);
	name = object_swap_structure_2 + 0x110u;
	object_handle = esi;
	ObjectSwapStructureSetSwapEffectName(object_handle, name);
	MEM32(ebp + 0x154u) = ObjectSwapStructure_swap_effect_timer(object_swap_structure_2);
	MEM32(ebp + 0x150u) = ObjectSwapStructure_effect_timer(object_swap_structure_2);
	g_esp = g_esp + 0x38u;
}

/* Finds a scene object by the name at offset 0xD0 with NamedObjectPoolFindIdle, stores its handle at
   offset 0x158, and when found marks it with vcSceneObjectChangeFlags and links it through
   SceneObjectSetTransform, vcParticleSystemStartEmitting and vcParticleSystemSetCount. */
void SceneObjectAttachByName(uint32_t esi, uint32_t edi, uint32_t entry)
{
	uint32_t clear = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, position = 0, set = 0;

	ebp = entry;
	eax = edi + 0xD0u;
	NamedObjectPoolFindIdle(&eax, &ebp, &esi, &edi);
	esi_2 = eax;
	MEM32(edi + 0x158u) = esi_2;
	if (esi_2 == 0u)
	{
		MEM32(ebp + 0x18u) = MEM32(edi + 0x150u);
		return;
	}
	if (esi_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		position = edi;
		matrix = edi + 0xCu;
		handle = esi_2;
		SceneObjectSetTransform(handle, matrix, position);
		clear = 4u;
		set = 0u;
		handle = esi_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x00107668u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = esi_2;
		vcParticleSystemStartEmitting(handle, &ignored_3, &ebx, &ebp);
		edx = MEM32(ebx + 0x178u);
		count = edx;
		handle = esi_2;
		vcParticleSystemSetCount(edx, handle, count);
		MEM32(ebp + 0x18u) = MEM32(edi + 0x150u);
		return;
	}
	if ((esi_2 & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		position = edi;
		matrix = edi + 0xCu;
		handle = esi_2;
		SceneObjectSetTransform(handle, matrix, position);
		clear = 4u;
		set = 0u;
		handle = esi_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x00107668u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = esi_2;
		vcParticleSystemStartEmitting(handle, &ignored_3, &ebx, &ebp);
		edx = MEM32(ebx + 0x178u);
		count = edx;
		handle = esi_2;
		vcParticleSystemSetCount(edx, handle, count);
		MEM32(ebp + 0x18u) = MEM32(edi + 0x150u);
		return;
	}
	ecx = vcClassByType(esi_2 >> 16);
	vcObjectCacheHandle = esi_2;
	ebx = MEM32((esi_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = ebx;
	position = edi;
	matrix = edi + 0xCu;
	handle = esi_2;
	SceneObjectSetTransform(handle, matrix, position);
	clear = 4u;
	set = 0u;
	handle = esi_2;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00107668u, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = esi_2;
	vcParticleSystemStartEmitting(handle, &ignored_3, &ebx, &ebp);
	edx = MEM32(ebx + 0x178u);
	count = edx;
	handle = esi_2;
	vcParticleSystemSetCount(edx, handle, count);
	MEM32(ebp + 0x18u) = MEM32(edi + 0x150u);
}

/* The ObjectSwapStructure's answer to its 0xFFFD in state 1: clears the flags of its scene objects at
   +0x88 and +0xCC, finds the one named at +0x110 with NamedObjectPoolFindIdle and creates it
   (SceneObjectSetTransform), and activates or deactivates the object at +0x158. */
void ObjectSwapStructureSwap(uint32_t structure, uint32_t edi, uint32_t entry)
{
	uint32_t clear = 0, count = 0, eax = 0, ebp = 0, ebx = 0, edi_2 = 0, edx = 0, effect = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_swap_structure = 0, position = 0, primary_model = 0, secondary_model = 0, secondary_model_2 = 0, set = 0, vc_scene_object_handle = 0;

	primary_model = ObjectSwapStructure_primary_model(structure);
	ebp = entry;
	ebx = 0u;
	if (primary_model != 0u)
	{
		clear = ebx;
		set = 0x14u;
		vc_scene_object_handle = primary_model;
		x86_call(vcSceneObjectChangeFlags_entry, 0x001076BCu, 3, vc_scene_object_handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
	}
	secondary_model = ObjectSwapStructure_secondary_model(structure);
	if (secondary_model != ebx)
	{
		clear = 0x14u;
		set = ebx;
		vc_scene_object_handle = secondary_model;
		x86_call(vcSceneObjectChangeFlags_entry, 0x001076D2u, 3, vc_scene_object_handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		object_swap_structure = structure;
		matrix = structure + 0xCu;
		secondary_model_2 = ObjectSwapStructure_secondary_model(structure);
		SceneObjectSetTransform(secondary_model_2, matrix, object_swap_structure);
	}
	effect = ObjectSwapStructure_effect(structure);
	if (effect != ebx)
	{
		handle = effect;
		vcParticleSystemStopEmitting(handle);
		ObjectSwapStructure_effect(structure) = ebx;
	}
	eax = structure + 0x110u;
	NamedObjectPoolFindIdle(&eax, &ebp, &structure, &edi);
	edi_2 = eax;
	MEM32(structure + 0x15Cu) = edi_2;
	if (edi_2 == ebx)
	{
		MEM32(ebp + 0x18u) = MEM32(structure + 0x154u);
		return;
	}
	if (edi_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		position = structure;
		matrix = structure + 0xCu;
		handle = edi_2;
		SceneObjectSetTransform(handle, matrix, position);
		clear = 4u;
		set = 0u;
		handle = edi_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010776Cu, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = edi_2;
		vcParticleSystemStartEmitting(handle, &edx, &ebx, &ebp);
		count = MEM32(ebx + 0x178u);
		handle = edi_2;
		vcParticleSystemSetCount(edx, handle, count);
		MEM32(ebp + 0x18u) = MEM32(structure + 0x154u);
		return;
	}
	if ((edi_2 & ~0xFFFFFFu) != 0u)
	{
		position = structure;
		matrix = structure + 0xCu;
		handle = edi_2;
		SceneObjectSetTransform(handle, matrix, position);
		clear = 4u;
		set = 0u;
		handle = edi_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010776Cu, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = edi_2;
		vcParticleSystemStartEmitting(handle, &edx, &ebx, &ebp);
		count = MEM32(ebx + 0x178u);
		handle = edi_2;
		vcParticleSystemSetCount(edx, handle, count);
		MEM32(ebp + 0x18u) = MEM32(structure + 0x154u);
		return;
	}
	eax = vcClassByType(edi_2 >> 16);
	vcObjectCacheHandle = edi_2;
	ebx = MEM32((edi_2 & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
	vcObjectCacheData = ebx;
	position = structure;
	matrix = structure + 0xCu;
	handle = edi_2;
	SceneObjectSetTransform(handle, matrix, position);
	clear = 4u;
	set = 0u;
	handle = edi_2;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010776Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = edi_2;
	vcParticleSystemStartEmitting(handle, &edx, &ebx, &ebp);
	count = MEM32(ebx + 0x178u);
	handle = edi_2;
	vcParticleSystemSetCount(edx, handle, count);
	MEM32(ebp + 0x18u) = MEM32(structure + 0x154u);
}

/* The ObjectSwapStructure type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ObjectSwapStructure_StateMachine(uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, message_data = 0, object_swap_structure = 0, object_swap_structure_2 = 0, object_swap_structure_3 = 0, object_swap_structure_4 = 0, object_swap_structure_5 = 0, state_2 = 0, swap_effect = 0, transform = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	state_2 = state;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				eax = 0u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				object_swap_structure_3 = object;
				game_object_entry_2 = game_object_entry;
				ObjectSwapStructureSwap(object_swap_structure_3, edi, game_object_entry_2);
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			object_swap_structure_3 = object;
			swap_effect = ObjectSwapStructure_swap_effect(object_swap_structure_3);
			if (swap_effect != 0u)
			{
				handle_2 = swap_effect;
				vcParticleSystemStopEmitting(handle_2);
				ObjectSwapStructure_swap_effect(object_swap_structure_3) = 0u;
			}
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			object_swap_structure_5 = object;
			game_object_entry_2 = game_object_entry;
			SceneObjectAttachByName(state_2, object_swap_structure_5, game_object_entry_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFBu)
		{
			eax = 0u;
			return eax;
		}
		GameObjectEntry_flags(game_object_entry) |= 1u;
		GameObjectEntry_next_state(game_object_entry) = 1;
		eax = 1u;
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
		if (id == 0xF001u)
		{
			object_swap_structure_2 = object;
			data_3 = data;
			ObjectSwapStructureTakeDamage(object_swap_structure_2, game_object_entry, data_3);
			eax = 1u;
			return eax;
		}
		if (id == 0xF000u)
		{
			transform = data;
			object_swap_structure_4 = object;
			SceneObjectModelsAttach(object_swap_structure_4, transform);
			eax = 1u;
			return eax;
		}
		if (id == 0xFFFAu)
		{
			object_swap_structure_4 = object;
			SceneObjectModelClear(object_swap_structure_4);
			eax = 1u;
			return eax;
		}
		if (id == 0xF004u)
		{
			message_data = data;
			object_swap_structure = saved_object;
			ObjectSwapStructureClone(object_swap_structure, handle, message_data);
			eax = 1u;
			return eax;
		}
		if (id == 0xF006u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	}
	data_2 = data;
	object_swap_structure_4 = object;
	game_object_entry_2 = game_object_entry;
	SceneObjectModelInit(object_swap_structure_4, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* Reads an object of the ObjectSwapStructure type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ObjectSwapStructure_Load(uint32_t file, uint32_t type, uint32_t family_version)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, model_name = 0, name = 0, object_handle = 0, to = 0;

	file_2 = file;
	file = file_2;
	g_esp = g_esp - 0x40u;
	eax = StructureReadFromFile(file, type, family_version);
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x40u;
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
	to = ebx + 0x150u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001079C6u, 2, file, to);
	ignored_2 = g_edx;
	to = ebx + 0x154u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x001079D3u, 2, file, to);
	ignored_2 = g_edx;
	bytes = 0x40u;
	to = g_esp;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x001079E0u, 3, file, to, bytes);
	model_name = g_esp;
	object_handle = esi;
	ObjectSwapStructureSetPrimaryModel(object_handle, model_name);
	bytes = 0x40u;
	to = g_esp;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x001079F8u, 3, file, to, bytes);
	model_name = g_esp;
	object_handle = esi;
	ObjectSwapStructureSetSecondaryModel(object_handle, model_name);
	bytes = 0x40u;
	to = g_esp;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x00107A10u, 3, file, to, bytes);
	name = g_esp;
	object_handle = esi;
	ObjectSwapStructureSetEffectName(object_handle, name);
	bytes = 0x40u;
	to = g_esp;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x00107A2Bu, 3, file, to, bytes);
	name = g_esp;
	object_handle = esi;
	ObjectSwapStructureSetSwapEffectName(object_handle, name);
	eax = esi;
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Registers the ObjectSwapStructure type (Structure 1), the levels' Structure.ObjectSwap: fills its
   GameObjectType and stores it in its family. */
void ObjectSwapStructure_Register(uint32_t family)
{
	GameObjectType_size(ObjectSwapStructureType_VA) = 0x160u;
	GameObjectType_startup(ObjectSwapStructureType_VA) = 0x59010u;
	GameObjectType_shutdown(ObjectSwapStructureType_VA) = 0x59010u;
	GameObjectType_state_machine(ObjectSwapStructureType_VA) = 0x1077A0u;
	GameObjectType_load(ObjectSwapStructureType_VA) = 0x107970u;
	GameObjectType_collect(ObjectSwapStructureType_VA) = 0x147480u;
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
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0;
	uint32_t saved_type_name = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	saved_type_name = type_name;
	edi = BuildingModelCount;
	ebp = 0u;
	if ((int32_t)edi > 0)
	{
		eax = BuildingTypes;
		do
		{
			ecx = saved_type_name;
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
			{
				eax = ebp;
				return eax;
			}
			ebp++;
			eax += 0x1AC4u;
		} while ((int32_t)ebp < (int32_t)edi);
	}
	esi = edi + 1u;
	if (esi == 0x20u)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = saved_type_name;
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
	Building_position_BITS(building)[0] = StructureStart_position_BITS(data)[0];
	Building_position_BITS(building)[1] = StructureStart_position_BITS(data)[1];
	Building_position_BITS(building)[2] = StructureStart_position_BITS(data)[2];
	Building_rotation_BITS(building)[0] = StructureStart_rotation_BITS(data)[0];
	Building_rotation_BITS(building)[1] = StructureStart_rotation_BITS(data)[1];
	Building_rotation_BITS(building)[2] = StructureStart_rotation_BITS(data)[2];
	Building_rotation_BITS(building)[3] = StructureStart_rotation_BITS(data)[3];
	Building_rotation_BITS(building)[4] = StructureStart_rotation_BITS(data)[4];
	Building_rotation_BITS(building)[5] = StructureStart_rotation_BITS(data)[5];
	Building_rotation_BITS(building)[6] = StructureStart_rotation_BITS(data)[6];
	Building_rotation_BITS(building)[7] = StructureStart_rotation_BITS(data)[7];
	Building_rotation_BITS(building)[8] = StructureStart_rotation_BITS(data)[8];
	Building_start_time(building) = time;
	Building_hit_points_BITS(building) = StructureStart_hit_points_BITS(data);
	Building_part_hit_points_BITS(building) = StructureStart_part_hit_points_BITS(data);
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
	uint32_t box = 0, building_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kept_scene_group = 0, matrix = 0, node = 0, parent = 0, scale = 0, type = 0;

	if (Building_destroy_done(building) == 0u)
	{
		kept_scene_group = Building_kept_scene_group(building);
		Building_destroy_done(building) = 1u;
		if (kept_scene_group != 0u)
			vcMultiSubGroup_flags(kept_scene_group) &= ~4u;
		box = 0u;
		matrix = 0u;
		building_2 = building;
		scale = 0u;
		node = 0xFFFFFFFFu;
		parent = 0u;
		type = 0x57u;
		EffectCreateInstance(type, parent, node, scale, building_2, matrix, box, &ignored, &ignored_2);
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
	uint32_t building_2 = 0, building_3 = 0, object_transform = 0, position = 0, scene = 0, vc_multi_sub_object_handle = 0;

	building_2 = building;
	if (Building_destroy_done(building_2) != 0u)
		ObjectTransform_position(data)[1] = (float)x87_round((double)ObjectTransform_position(data)[1] - 1e+03);
	object_transform = data;
	building_3 = building_2;
	SceneObjectCopyTransform(building_3, object_transform);
	scene = Building_scene(building_2);
	if (scene != 0u)
	{
		position = data + 0x24u;
		object_transform = data;
		vc_multi_sub_object_handle = scene;
		SceneObjectSetTransform(vc_multi_sub_object_handle, object_transform, position);
	}
}

/* The Building type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Building_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	type = 0u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 1u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 2u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 7u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 8u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 9u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x49u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Au;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Bu;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Cu;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Du;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Eu;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x4Fu;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x50u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x51u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x53u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x57u;
	family = 4u;
	GameObjectTypeUse(family, type);
	range_max = 0x453B8000u;
	range_min = 0x44160000u;
	snd_name = BuildingExplosionWavText_VA;
	count = 4u;
	list = BuildingExplosionSounds_VA;
	eax = vcObjectListCreate(list, count, snd_name, range_min, range_max);
	return eax;
}

/* The Building type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Building_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	type = 0u;
	family = 4u;
	BuildingModelCount = 0u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 1u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 2u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 7u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 8u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 9u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x49u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Au;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Bu;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Cu;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Du;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Eu;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x4Fu;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x50u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x51u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x53u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x57u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	list = BuildingExplosionSounds_VA;
	eax = vcObjectListRelease(list);
	return eax;
}

/* Frees the global building type table at 0x227664 with crt_free. */
uint32_t BuildingTypeTableFree(uint32_t edx)
{
	uint32_t ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t stack = 0;

	stack = BuildingTypes;
	ptr = stack;
	g_edx = edx;
	x86_call(crt_free, 0x00107E4Bu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return edx;
}

/* Stores the last word of a building's file (Building_Load: 1 for the files before version 6) at the
   building's +0x48C and in the +0x244 of the object it carries (+0x40); +0x244 is what EntityInitialize
   copies from EntityStart.+0x50 and RadarElementDrawBlips reads, which draws no marker on an object that
   has it set. */
void BuildingSetMarkerHidden(uint32_t building_handle, uint32_t hidden)
{
	uint32_t building = 0, building_handle_2 = 0, child = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_hidden = 0;

	saved_hidden = hidden;
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		building_handle = building_handle_2;
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
	}
	else
		building = GameObjectLastObject;
	esi = saved_hidden;
	Building_marker_hidden(building) = esi;
	child = Building_child(building);
	if (child == 0u)
		return;
	if (child != GameObjectLastHandle)
	{
		handle = child;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
		MEM32(eax + 0x244u) = esi;
}

/* Resolves the building object, marks each model node's flags, reads and rewrites its transform via
   ObjectGetBoneTransform and ObjectSetBoneTransform with +1000 added, then calls
   MultiSubObjectUpdateBounds and sets +0x54 to 1 and +0x34 to -1.0f. */
void BuildingInitNodeTransforms(uint32_t building_handle)
{
	uint32_t building = 0, building_2 = 0, building_handle_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, kept_group = 0, kept_scene_group = 0, matrix = 0, position = 0, scene = 0, scene_2 = 0;

	g_esp = g_esp - 0x30u;
	if (building_handle != GameObjectLastHandle)
	{
		building_handle_2 = building_handle;
		GameObjectFromHandle(building_handle_2, &building, &ignored, &ignored_2);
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
			eax = vcObjectCacheData;
			ebx = 0u;
		}
		else
		{
			edx = scene_2;
			ecx = vcClassByType(scene_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((scene_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebx = eax;
	}
	ecx = MEM32(ebx + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			ebp = ecx;
		}
	}
	else
		ebp = eax;
	esi = 0u;
	if ((int32_t)MEM32(ebp) > 0)
	{
		edx = 0u;
		ecx = building_2 + 0x72u;
		do
		{
			if (esi != (uint32_t)Building_kept_group(building_2))
			{
				eax = MEM32(ebx + 0xCCu);
				MEM32(eax + edx + 0xCu) = MEM32(eax + edx + 0xCu) | 0x14u;
				MEM8(ecx + 1u) = 0u;
				MEM8(ecx) = 1u;
			}
			edx += 0x138u;
			ecx += 0x20u;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebp));
	}
	position = g_esp;
	matrix = g_esp + 0xCu;
	kept_group = Building_kept_group(building_2);
	esi = 1u;
	scene = Building_scene(building_2);
	Building_destroy_done(building_2) = 1u;
	ObjectGetBoneTransform(scene, kept_group, matrix, position);
	position = g_esp;
	matrix = g_esp + 0xCu;
	MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) + 1e+03);
	kept_group = Building_kept_group(building_2);
	scene = Building_scene(building_2);
	ObjectSetBoneTransform(scene, kept_group, matrix, position);
	kept_scene_group = Building_kept_scene_group(building_2);
	if (kept_scene_group != 0u)
		vcMultiSubGroup_flags(kept_scene_group) &= ~0x14u;
	scene = Building_scene(building_2);
	MultiSubObjectUpdateBounds(scene);
	Building_destroyed(building_2) = esi;
	Building_hit_points_BITS(building_2) = 0xBF800000u;
	g_esp = g_esp + 0x30u;
}

/* Clears the byte at +0x73 (stride 0x20) of the object for each of the count at the table entry indexed
   by +0x48, then sets +0x488 to 1. */
void BuildingClearNodeFlags(uint32_t eax)
{
	uint32_t building = 0, building_handle = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, scene = 0;

	if (eax != GameObjectLastHandle)
	{
		building_handle = eax;
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
	}
	else
		building = GameObjectLastObject;
	edx = Building_type_index(building) * 0x1AC4u + BuildingTypes;
	scene = Building_scene(building);
	esi = vcObjectCacheHandle;
	if (scene != esi)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			esi = scene;
			edi = vcClassByType(scene >> 16);
			vcObjectCacheHandle = esi;
			ecx = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(edi + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != esi && ecx != 0u && (ecx & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	}
	ecx = 0u;
	if ((int32_t)MEM32(edx + 0x40u) > 0)
	{
		do
		{
			MEM8(((uint32_t)(int8_t)MEM8(building + ecx + 0x68u) << 5) + building + 0x73u) = 0u;
			ecx++;
		} while ((int32_t)ecx < (int32_t)MEM32(edx + 0x40u));
	}
	Building_destroyed(building) = 1u;
}

/* Subtracts the given amount from the building's health field (0x34) and, when it drops to zero, marks
   the building destroyed, plays a sound with StatsAccumulateValue, and spawns the building's debris
   pieces via GameObjectCreate and EffectCreateInstance at the part transforms read through
   vcSceneObjectGetTransform and vcTransformPoint. */
void BuildingTakeDamage(uint32_t eax, uint32_t building, uint32_t data)
{
	uint8_t mask = 0;
	uint32_t a = 0, b = 0, box = 0, building_2 = 0, building_3 = 0, building_4 = 0, count = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, family = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, matrix_3 = 0, matrix_4 = 0, node = 0, out = 0, parent = 0, player = 0, player_handle = 0, player_handle_2 = 0, point = 0, point_2 = 0, position = 0, position_2 = 0, rotation = 0, scale = 0, scene = 0, scene_2 = 0, speaker = 0, speaker_handle = 0, start_data = 0, start_data_size = 0, stat_index = 0, sum = 0, type = 0, type_2 = 0, vector = 0;
	uint32_t stack_F8 = 0, stack_FC = 0, stack = 0, stack_104 = 0, stack_118 = 0, stack_11C = 0, stack_120 = 0, stack_124 = 0, stack_128 = 0, stack_12C = 0, stack_130 = 0, saved_data = 0, saved_building = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t17 = 0, t18 = 0, t19 = 0;
	double f0 = 0, f1 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	g_esp = g_esp - 0xF4u;
	saved_building = building;
	saved_data = data;
	building_2 = building;
	game_object_entry = eax;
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
		eax_2 = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(scene >> 16) + 0x6Cu));
		vcObjectCacheData = eax_2;
		MEM32(g_esp + 0x2Cu) = eax_2;
	}
	else
	{
		eax_2 = vcObjectCacheData;
		MEM32(g_esp + 0x2Cu) = eax_2;
	}
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	eax_2 = MEM32(eax_2 + 0xBCu);
	vcObjectCacheResolve(&eax_2, &ignored);
	ecx = saved_data;
	f0 = x87_round((double)Building_hit_points(building_2) - FLOAT_AT(ecx + 8u));
	ebp = eax_2;
	stack_104 = MEM32(ecx + 0x14u);
	Building_hit_points(building_2) = (float)f0;
	if (f0 <= 0.0f && stack_FC == 0u)
	{
		eax_2 = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = 2;
		GameObjectEntry_flags(game_object_entry) = eax_2;
		player_handle = Players(0);
		if (player_handle != 0u)
		{
			if (player_handle != GameObjectLastHandle)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player, &ignored_2, &ignored);
				ecx = saved_data;
			}
			else
				player = GameObjectLastObject;
			if (MEM32(ecx + 4u) == Player_entity_handle(player))
			{
				count = 1u;
				sum = 0u;
				stat_index = 3u;
				StatsAccumulateValue(stat_index, sum, count);
				ecx = saved_data;
			}
		}
		eax_2 = MEM32(ecx + 4u);
		if (eax_2 != GameObjectLastHandle)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored_2, &ignored);
			ecx = saved_data;
		}
		else
			eax_2 = GameObjectLastObject;
		mask = 0x40u;
		speaker = eax_2;
		speaker_handle = MEM32(ecx + 4u);
		ChatterPlayRandomLine(speaker_handle, speaker, mask);
	}
	eax_2 = MEM32(ebp);
	edx = esi + 0x44u;
	esi = 0u;
	ecx = building_2 + 0x70u;
	MEM32(g_esp + 0x18u) = ecx;
	MEM32(g_esp + 0x1Cu) = 0u;
	if ((int32_t)eax_2 <= 0)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	for (;;)
	{
		if (x87_round(FLOAT_AT(edx) + (double)Building_position(building_2)[1]) <= x87_float(stack_104) && x87_round(FLOAT_AT(edx + 4u) + (double)Building_position(building_2)[1]) > x87_float(stack_104) && MEM8(ecx + 2u) == 0u && MEM8(ecx + 3u) != 0u)
		{
			f0 = x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(saved_data + 8u));
			MEMF(ecx + 4u) = (float)f0;
			if (f0 <= 0.0f)
				break;
		}
		ecx += 0x20u;
		edx += 0xD4u;
		esi++;
		if ((int32_t)MEM32(ebp) <= (int32_t)esi)
		{
			MEM32(g_esp + 0x1Cu) = esi;
			MEM32(g_esp + 0x18u) = ecx;
			g_esp = g_esp + 0xF4u;
			return;
		}
	}
	eax_2 = MEM8(ecx);
	stack = edx;
	MEM32(g_esp + 0x18u) = ecx;
	MEM32(g_esp + 0x1Cu) = esi;
	MEM8(ecx + 3u) = 0u;
	MEM32(g_esp + 0x44u) = eax_2;
	if (eax_2 == 0xFFu)
	{
		g_esp = g_esp + 0xF4u;
		return;
	}
	position = g_esp + 0x30u;
	MEM32(g_esp + 0x74u) = (eax_2 << 5) + building_2 + 0x70u;
	rotation = g_esp + 0xD0u;
	scene_2 = Building_scene(building_2);
	x86_call(vcSceneObjectGetTransform_entry, 0x001083BAu, 3, scene_2, rotation, position);
	ignored_3 = g_eax;
	ignored_2 = g_ecx;
	esi = esi << 7;
	b = MEM32(ebp + 0x14u) + esi + 0x70u;
	a = g_esp + 0x30u;
	out = g_esp + 0x30u;
	VectorAdd(out, a, b);
	x86_rep_stos32(g_esp + 0x7Cu, 0u, 0x15u);
	b = g_esp + 0x30u;
	a = ebp + 0x1840u;
	out = g_esp + 0xB0u;
	VectorAdd(out, a, b);
	b = g_esp + 0x30u;
	a = ebp + 0x184Cu;
	out = g_esp + 0xBCu;
	VectorAdd(out, a, b);
	MEM32(g_esp + 0xCCu) = 0xFFFFFFFFu;
	edi = 0u;
	MEM32(g_esp + 0xC8u) = 0u;
	MEMF(g_esp + 0x88u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x40u);
	MEMF(g_esp + 0x8Cu) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x44u);
	MEMF(g_esp + 0x90u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x48u);
	MEMF(g_esp + 0x94u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x50u);
	MEMF(g_esp + 0x98u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x54u);
	MEMF(g_esp + 0x9Cu) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x58u);
	t1 = (int8_t)Building_variants(building_2)[0];
	eax_2 = t1 - 1u;
	MEMF(g_esp + 0xA0u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x60u);
	MEMF(g_esp + 0xA4u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x64u);
	MEMF(g_esp + 0xA8u) = (float)FLOAT_AT(MEM32(ebp + 0x14u) + esi + 0x68u);
	if (t1 == 1u)
	{
		stack_118 = 0x54u;
		stack_11C = g_esp + 0x7Cu;
		stack_120 = 7u;
		family = 4u;
		type_2 = stack_120;
		start_data = stack_11C;
		start_data_size = stack_118;
		GameObjectCreate(family, type_2, start_data, start_data_size, &ignored_3, &ignored_2, &ignored);
	}
	else
	{
		t2 = eax_2;
		eax_2 = t2 - 1u;
		if (t2 == 1u)
		{
			stack_118 = 0x54u;
			stack_11C = g_esp + 0x7Cu;
			stack_120 = 8u;
			family = 4u;
			type_2 = stack_120;
			start_data = stack_11C;
			start_data_size = stack_118;
			GameObjectCreate(family, type_2, start_data, start_data_size, &ignored_3, &ignored_2, &ignored);
		}
		else if (eax_2 == 1u)
		{
			stack_118 = 0x54u;
			stack_11C = g_esp + 0x7Cu;
			stack_120 = 9u;
			family = 4u;
			type_2 = stack_120;
			start_data = stack_11C;
			start_data_size = stack_118;
			GameObjectCreate(family, type_2, start_data, start_data_size, &ignored_3, &ignored_2, &ignored);
		}
	}
	eax_2 = stack + 8u;
	stack_104 = edi;
	stack_F8 = eax_2;
	stack = eax_2;
	do
	{
		eax_2 = GameObjectFamilies(4);
		if ((int32_t)(MEM32(MEM32(eax_2 + 0x148u) + 0x34u) + MEM32(MEM32(eax_2 + 0x144u) + 0x34u) + MEM32(MEM32(eax_2 + 0x140u) + 0x34u)) > 8)
			break;
		matrix_2 = MEM32(ebp + 0x14u) + esi + 0x40u;
		point_2 = stack + 0x60u;
		out = g_esp + 0x20u;
		MatrixTransformPoint(out, point_2, matrix_2);
		building_4 = building_2;
		point = g_esp + 0x20u;
		edi = building_2 + 0xCu;
		rotation = edi;
		out = g_esp;
		x86_call(vcTransformPoint_entry, 0x00108559u, 4, out, rotation, point, building_4);
		ignored = g_edx;
		vector = stack;
		matrix_3 = edi;
		out = g_esp + 0xCu;
		Matrix3x3MultiplyVector(out, matrix_3, vector);
		direction = g_esp + 0xCu;
		matrix = g_esp + 0x50u;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored_2, &ebp);
		t3 = (int8_t)Building_variants(building_2)[2];
		eax_2 = t3 - 1u;
		if (t3 == 1u)
		{
			stack_118 = 0u;
			stack_11C = g_esp + 0x50u;
			stack_120 = g_esp;
			stack_124 = 0u;
			stack_128 = 0xFFFFFFFFu;
			stack_12C = 0u;
			stack_130 = 0x4Cu;
			type = stack_130;
			parent = stack_12C;
			node = stack_128;
			scale = stack_124;
			position_2 = stack_120;
			matrix_4 = stack_11C;
			box = stack_118;
			EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
		}
		else
		{
			t4 = eax_2;
			eax_2 = t4 - 1u;
			if (t4 == 1u)
			{
				stack_118 = 0u;
				stack_11C = g_esp + 0x50u;
				stack_120 = g_esp;
				stack_124 = 0u;
				stack_128 = 0xFFFFFFFFu;
				stack_12C = 0u;
				stack_130 = 0x4Du;
				type = stack_130;
				parent = stack_12C;
				node = stack_128;
				scale = stack_124;
				position_2 = stack_120;
				matrix_4 = stack_11C;
				box = stack_118;
				EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
			}
			else if (eax_2 == 1u)
			{
				stack_118 = 0u;
				stack_11C = g_esp + 0x50u;
				stack_120 = g_esp;
				stack_124 = 0u;
				stack_128 = 0xFFFFFFFFu;
				stack_12C = 0u;
				stack_130 = 0x4Eu;
				type = stack_130;
				parent = stack_12C;
				node = stack_128;
				scale = stack_124;
				position_2 = stack_120;
				matrix_4 = stack_11C;
				box = stack_118;
				EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
			}
		}
		eax_2 = stack_104 + 1u;
		stack_104 = eax_2;
		stack = stack + 0xCu;
	} while ((int32_t)eax_2 < 4);
	edi = stack_F8;
	stack = building_2 + 0xCu;
	stack_104 = 4u;
	do
	{
		matrix_2 = MEM32(ebp + 0x14u) + esi + 0x40u;
		point_2 = edi + 0x90u;
		out = g_esp + 0x20u;
		MatrixTransformPoint(out, point_2, matrix_2);
		building_4 = building_2;
		point = g_esp + 0x20u;
		rotation = stack;
		out = g_esp;
		x86_call(vcTransformPoint_entry, 0x00108634u, 4, out, rotation, point, building_4);
		ignored = g_edx;
		vector = edi;
		matrix_3 = stack;
		out = g_esp + 0xCu;
		Matrix3x3MultiplyVector(out, matrix_3, vector);
		direction = g_esp + 0xCu;
		matrix = g_esp + 0x50u;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored_2, &ebp);
		t5 = (int8_t)Building_variants(building_2)[3];
		eax_2 = t5 - 1u;
		if (t5 == 1u)
		{
			stack_118 = 0u;
			stack_11C = g_esp + 0x50u;
			stack_120 = g_esp;
			stack_124 = 0u;
			stack_128 = 0xFFFFFFFFu;
			stack_12C = 0u;
			stack_130 = 0x4Fu;
			type = stack_130;
			parent = stack_12C;
			node = stack_128;
			scale = stack_124;
			position_2 = stack_120;
			matrix_4 = stack_11C;
			box = stack_118;
			EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
		}
		else
		{
			t6 = eax_2;
			eax_2 = t6 - 1u;
			if (t6 == 1u)
			{
				stack_118 = 0u;
				stack_11C = g_esp + 0x50u;
				stack_120 = g_esp;
				stack_124 = 0u;
				stack_128 = 0xFFFFFFFFu;
				stack_12C = 0u;
				stack_130 = 0x50u;
				type = stack_130;
				parent = stack_12C;
				node = stack_128;
				scale = stack_124;
				position_2 = stack_120;
				matrix_4 = stack_11C;
				box = stack_118;
				EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
			}
			else if (eax_2 == 1u)
			{
				stack_118 = 0u;
				stack_11C = g_esp + 0x50u;
				stack_120 = g_esp;
				stack_124 = 0u;
				stack_128 = 0xFFFFFFFFu;
				stack_12C = 0u;
				stack_130 = 0x51u;
				type = stack_130;
				parent = stack_12C;
				node = stack_128;
				scale = stack_124;
				position_2 = stack_120;
				matrix_4 = stack_11C;
				box = stack_118;
				EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
			}
		}
		t7 = stack_104;
		edi += 0xCu;
		stack_104 = t7 - 1u;
	} while (t7 != 1u);
	if (stack_FC == 0u)
	{
		edi = stack_F8;
		MEM32(g_esp + 0x40u) = g_esp + 0x20u;
		MEM32(g_esp + 0x4Cu) = g_esp + 0x20u;
		MEM32(g_esp + 0x78u) = g_esp + 0xCu;
		MEM32(g_esp + 0x3Cu) = stack;
		MEM32(g_esp + 0x48u) = g_esp;
		stack_F8 = 4u;
		do
		{
			stack_FC = MEM32(ebp + 0x14u) + esi + 0x40u;
			stack_104 = edi + 0x30u;
			eax_2 = MEM32(g_esp + 0x40u);
			ebx = stack_FC;
			ecx = stack_104;
			t8 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
			t9 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
			f1 = x87_round(t9 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
			t10 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
			t11 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
			MEMF(eax_2) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t11;
			stack_104 = stack;
			eax_2 = MEM32(g_esp + 0x78u);
			ebx = stack_104;
			ecx = MEM32(g_esp + 0x4Cu);
			building_3 = saved_building;
			f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[1]);
			t12 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[2]);
			MEMF(eax_2) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[0]);
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t12;
			stack_104 = edi;
			eax_2 = MEM32(g_esp + 0x48u);
			ebx = MEM32(g_esp + 0x3Cu);
			ecx = stack_104;
			t13 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			t14 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
			t15 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
			t16 = x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
			MEMF(eax_2) = (float)x87_round(t13 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t16;
			direction = g_esp;
			matrix = g_esp + 0x50u;
			OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored_2, &ebp);
			t17 = (int8_t)MEM8(saved_building + 0x491u);
			eax_2 = t17 - 1u;
			if (t17 == 1u)
			{
				stack_118 = 0u;
				stack_11C = g_esp + 0x50u;
				stack_120 = g_esp + 0xCu;
				stack_124 = 0u;
				stack_128 = 0xFFFFFFFFu;
				stack_12C = 0u;
				stack_130 = 0x49u;
				type = stack_130;
				parent = stack_12C;
				node = stack_128;
				scale = stack_124;
				position_2 = stack_120;
				matrix_4 = stack_11C;
				box = stack_118;
				EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
			}
			else
			{
				t18 = eax_2;
				eax_2 = t18 - 1u;
				if (t18 == 1u)
				{
					stack_118 = 0u;
					stack_11C = g_esp + 0x50u;
					stack_120 = g_esp + 0xCu;
					stack_124 = 0u;
					stack_128 = 0xFFFFFFFFu;
					stack_12C = 0u;
					stack_130 = 0x4Au;
					type = stack_130;
					parent = stack_12C;
					node = stack_128;
					scale = stack_124;
					position_2 = stack_120;
					matrix_4 = stack_11C;
					box = stack_118;
					EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
				}
				else if (eax_2 == 1u)
				{
					stack_118 = 0u;
					stack_11C = g_esp + 0x50u;
					stack_120 = g_esp + 0xCu;
					stack_124 = 0u;
					stack_128 = 0xFFFFFFFFu;
					stack_12C = 0u;
					stack_130 = 0x4Bu;
					type = stack_130;
					parent = stack_12C;
					node = stack_128;
					scale = stack_124;
					position_2 = stack_120;
					matrix_4 = stack_11C;
					box = stack_118;
					EffectCreateInstance(type, parent, node, scale, position_2, matrix_4, box, &ignored_3, &ignored_2);
				}
			}
			t19 = stack_F8;
			edi += 0xCu;
			stack_F8 = t19 - 1u;
		} while (t19 != 1u);
		building_2 = saved_building;
	}
	ecx = MEM32(g_esp + 0x2Cu);
	eax_2 = MEM32(g_esp + 0x1Cu) * 0x138u;
	edx = MEM32(ecx + 0xCCu);
	edi = MEM32(eax_2 + edx + 0xCu);
	eax_2 = eax_2 + edx + 0xCu;
	edx = MEM32(g_esp + 0x44u);
	MEM32(eax_2) = edi | 0x14u;
	ecx = MEM32(ecx + 0xCCu);
	eax_2 = edx * 0x138u;
	esi = MEM32(eax_2 + ecx + 0xCu);
	eax_2 = eax_2 + ecx + 0xCu;
	ecx = MEM32(g_esp + 0x18u);
	MEM32(eax_2) = esi & ~0x14u;
	eax_2 = MEM32(g_esp + 0x74u);
	MEM8(ecx + 3u) = 0u;
	MEM8(ecx + 2u) = 1u;
	MEM8(eax_2 + 3u) = 1u;
	MEM8(eax_2 + 2u) = 0u;
	MEM8(MEM8(ecx + 1u) + building_2 + 0x68u) = edx;
	if (MEM8(eax_2) == 0xFFu)
		MEM8(eax_2 + 3u) = 0u;
	esi = saved_data;
	eax_2 = MEM32(esi + 4u);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored_2, &ignored);
	}
	else
		eax_2 = GameObjectLastObject;
	mask = 8u;
	speaker = eax_2;
	speaker_handle = MEM32(esi + 4u);
	ChatterPlayRandomLine(speaker_handle, speaker, mask);
	g_esp = g_esp + 0xF4u;
}

/* Marks each model node's flags in the class array at +0xCC, then destroys the child GameObject at +0x40
   and clears the field. */
void BuildingDestroyChildObject(uint32_t building)
{
	uint32_t building_2 = 0, child = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scene = 0;

	scene = Building_scene(building);
	if (scene == 0u)
	{
		building_2 = building;
		child = Building_child(building_2);
		if (child != 0u)
		{
			handle = child;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			Building_child(building_2) = 0u;
		}
		return;
	}
	edx = vcObjectCacheHandle;
	if (scene != edx)
	{
		if ((scene & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ebp = 0u;
		}
		else
		{
			edx = scene;
			ecx = vcClassByType(scene >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebp = eax;
	}
	ecx = MEM32(ebp + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			edi = ecx;
		}
	}
	else
		edi = eax;
	esi = 0u;
	if ((int32_t)MEM32(edi) <= 0)
	{
		building_2 = building;
		child = Building_child(building_2);
		if (child != 0u)
		{
			handle = child;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			Building_child(building_2) = 0u;
		}
		return;
	}
	edx = 0u;
	ecx = building + 0x72u;
	do
	{
		if (esi != (uint32_t)Building_kept_group(building))
		{
			eax = MEM32(ebp + 0xCCu);
			MEM32(eax + edx + 0xCu) = MEM32(eax + edx + 0xCu) | 0x14u;
			MEM8(ecx + 1u) = 0u;
			MEM8(ecx) = 1u;
		}
		esi++;
		edx += 0x138u;
		ecx += 0x20u;
	} while ((int32_t)esi < (int32_t)MEM32(edi));
	building_2 = building;
	child = Building_child(building_2);
	if (child != 0u)
	{
		handle = child;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		Building_child(building_2) = 0u;
	}
}

/* Creates the scene object of the object's model (MEM32(ebp_2+0x4C)) with SceneObjectSetTransform and,
   for each of the MEM32(edi_2+0x40) sub-object nodes, builds matrices with MatrixSetEulerAngles and
   Matrix3x3Multiply from the node transforms read by ObjectGetBoneTransform, writes them back with
   ObjectSetBoneTransform, and finally calls MultiSubObjectUpdateBounds. */
uint32_t ModelUpdateSubObjectTransforms(uint32_t building, uint32_t time)
{
	uint32_t a = 0, b = 0, building_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, heading = 0, ignored = 0, ignored_2 = 0, kept_group = 0, matrix = 0, matrix_2 = 0, node = 0, out = 0, pitch = 0, position = 0, position_2 = 0, roll = 0, rotation = 0, scene = 0;
	double f0 = 0, f0_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	building_2 = building;
	eax = time - MEM32(building_2 + 0x47Cu);
	edi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	g_esp = g_esp - 0xD0u;
	MEM32(g_esp + 8u) = eax;
	MEM32(g_esp + 0x14u) = building_2;
	f0 = (double)(int32_t)MEM32(g_esp + 8u);
	MEM32(g_esp + 0xCu) = edi;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(g_esp + 4u) = (float)x87_round(f0 * 0.001f);
	f0_2 = LevelGravityGet();
	if (f0_2 != 0.0f)
	{
		f0 = x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(g_esp + 4u));
		MEM32(g_esp + 0x10u) = g_esp + 0x1Cu;
		MEMF(g_esp) = (float)f0;
		ecx = MEM32(g_esp + 0x14u);
		eax = MEM32(g_esp + 0x10u);
		t1 = x87_round((double)Vector3_z(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp));
		t2 = x87_round(x87_round((double)Vector3_x(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round((double)Vector3_y(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
	}
	position = g_esp + 0x28u;
	rotation = g_esp + 0x40u;
	scene = Building_scene(building_2);
	x86_call(vcSceneObjectGetTransform_entry, 0x00108B54u, 3, scene, rotation, position);
	ignored = g_eax;
	ignored_2 = g_ecx;
	position = g_esp + 0x1Cu;
	matrix_2 = building_2 + 0xCu;
	scene = Building_scene(building_2);
	SceneObjectSetTransform(scene, matrix_2, position);
	if ((int32_t)MEM32(edi + 0x40u) > 0)
	{
		esi = building_2 + 0x68u;
		MEM32(g_esp) = edi + 0x110u;
		MEM32(g_esp + 8u) = 0xFFFFFF98u - building_2;
		do
		{
			edx = (uint32_t)(int8_t)MEM8(esi) << 5;
			edi = edx + building_2 + 0x70u;
			roll = MEM32(edx + building_2 + 0x80u);
			ebx = edi + 8u;
			pitch = MEM32(edx + building_2 + 0x7Cu);
			heading = MEM32(edi + 8u);
			out = g_esp + 0x64u;
			MatrixSetEulerAngles(out, heading, pitch, roll);
			eax = MEM32(g_esp);
			roll = MEM32(eax + 4u);
			pitch = MEM32(eax);
			heading = MEM32(eax - 4u);
			out = g_esp + 0x88u;
			MatrixSetEulerAngles(out, heading, pitch, roll);
			b = g_esp + 0x64u;
			a = g_esp + 0x88u;
			out = g_esp + 0x40u;
			Matrix3x3Multiply(out, a, b);
			position_2 = g_esp + 0x34u;
			matrix = g_esp + 0xACu;
			node = (int8_t)MEM8(esi);
			scene = Building_scene(building_2);
			ObjectGetBoneTransform(scene, node, matrix, position_2);
			position_2 = g_esp + 0x34u;
			matrix = g_esp + 0x40u;
			node = (int8_t)MEM8(esi);
			scene = Building_scene(building_2);
			ObjectSetBoneTransform(scene, node, matrix, position_2);
			MEM32(g_esp + 0x18u) = edi + 0x14u;
			MEM32(g_esp + 0x10u) = ebx;
			MEM32(g_esp + 0x14u) = ebx;
			ebx = MEM32(g_esp + 0x18u);
			ecx = MEM32(g_esp + 0x10u);
			eax = MEM32(g_esp + 0x14u);
			t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 4u));
			t5 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 4u)) + FLOAT_AT(ecx));
			t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 4u)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t4 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t5;
			MEMF(eax + 4u) = (float)t6;
			ecx = MEM32(g_esp + 8u);
			MEM32(g_esp) = MEM32(g_esp) + 0xD4u;
			esi++;
		} while ((int32_t)(ecx + esi) < (int32_t)MEM32(MEM32(g_esp + 0xCu) + 0x40u));
	}
	f0_2 = LevelGravityGet();
	if (f0_2 != 0.0f)
	{
		f0 = x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(g_esp + 4u));
		MEM32(g_esp + 0x18u) = building_2 + 0x5Cu;
		MEM32(g_esp + 8u) = g_esp + 0x1Cu;
		MEMF(g_esp + 0xCu) = (float)-f0;
		ecx = MEM32(g_esp + 0x18u);
		eax = MEM32(g_esp + 8u);
		t7 = x87_round((double)Vector3_z(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp + 0xCu));
		t8 = x87_round(x87_round((double)Vector3_x(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp + 0xCu)) + FLOAT_AT(ecx));
		t9 = x87_round(x87_round((double)Vector3_y(ModelFallHalfGravity_VA) * FLOAT_AT(g_esp + 0xCu)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t7 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t8;
		MEMF(eax + 4u) = (float)t9;
	}
	position_2 = g_esp + 0x28u;
	matrix = g_esp + 0x40u;
	kept_group = Building_kept_group(building_2);
	scene = Building_scene(building_2);
	ObjectGetBoneTransform(scene, kept_group, matrix, position_2);
	position_2 = g_esp + 0x1Cu;
	matrix = g_esp + 0x40u;
	kept_group = Building_kept_group(building_2);
	scene = Building_scene(building_2);
	ObjectSetBoneTransform(scene, kept_group, matrix, position_2);
	scene = Building_scene(building_2);
	eax = MultiSubObjectUpdateBounds(scene);
	g_esp = g_esp + 0xD0u;
	return eax;
}

/* Initializes a building's state-machine effect data by randomizing spread entries, creating
   GameObjects, and calling OrthonormalBasisBuildFromDirection and EffectCreateInstance with effect IDs. */
void BuildingStateMachineInitialize(uint32_t ebp, uint32_t entry, uint32_t building, uint32_t time)
{
	uint32_t box = 0, box_max = 0, box_min = 0, building_2 = 0, building_3 = 0, building_4 = 0, count = 0, direction = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, family = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kept_scene_group = 0, matrix = 0, matrix_2 = 0, node = 0, parent = 0, position = 0, scale = 0, scene = 0, start_data = 0, start_data_size = 0, type = 0, type_2 = 0;
	uint32_t stack_B0 = 0, stack_B4 = 0, stack_C8 = 0, stack_CC = 0, stack_D0 = 0, stack_E4 = 0, stack_E8 = 0, stack_EC = 0, saved_time = 0, saved_building = 0, saved_entry = 0;
	uint32_t t3 = 0, t4 = 0, t5 = 0, t6 = 0, t12 = 0, t13 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xACu;
	saved_entry = entry;
	saved_building = building;
	saved_time = time;
	building_2 = building;
	scene = Building_scene(building_2);
	ebx = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	edx = vcObjectCacheHandle;
	MEM32(g_esp + 0x18u) = ebx;
	if (scene != edx)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = scene;
			ecx = vcClassByType(scene >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack_B4 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			stack_B4 = ecx;
		}
	}
	else
		stack_B4 = eax;
	if ((int32_t)MEM32(ebx + 0x40u) > 0)
	{
		edi = building_2 + 0x68u;
		ebp = 0xFFFFFF98u - building_2;
		do
		{
			g_ecx = ecx;
			x86_call(vcRandomSpread_entry, 0x00108E35u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			MEMF(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x84u) = (float)x87_round(f0 * 0.25);
			x86_call(vcRandomSpread_entry, 0x00108E4Du, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			ecx = (uint32_t)(int8_t)MEM8(edi) << 5;
			MEMF(ecx + building_2 + 0x88u) = (float)x87_round(f0 * 0.15f);
			x86_call(vcRandomSpread_entry, 0x00108E65u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			MEMF(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x8Cu) = (float)x87_round(f0 * 0.25);
			MEM32(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x78u) = 0u;
			MEM32(((uint32_t)(int8_t)MEM8(edi) << 5) + building_2 + 0x7Cu) = 0u;
			ecx = ((int8_t)MEM8(edi) + 4u) << 5;
			MEM32(ecx + building_2) = 0u;
			edi++;
		} while ((int32_t)(edi + ebp) < (int32_t)MEM32(ebx + 0x40u));
	}
	MEM32(building_2 + 0x47Cu) = saved_time;
	kept_scene_group = Building_kept_scene_group(building_2);
	if (kept_scene_group != 0u)
		vcMultiSubGroup_flags(kept_scene_group) |= 0x14u;
	edx = stack_B4;
	x86_rep_stos32(g_esp + 0x58u, 0u, 0x15u);
	stack_B0 = edx + 0x1840u;
	stack_B4 = g_esp + 0x8Cu;
	ebx = stack_B0;
	building_4 = saved_building;
	eax = stack_B4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_4)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_4)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_4)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_B4 = edx + 0x184Cu;
	stack_B0 = g_esp + 0x98u;
	ebx = stack_B4;
	building_4 = saved_building;
	eax = stack_B0;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_4)[1]);
	t2 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_4)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_4)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	eax = Building_rotation_BITS(building_2)[4];
	ecx = Building_rotation_BITS(building_2)[7];
	MEM32(g_esp) = Building_rotation_BITS(building_2)[1];
	MEM32(g_esp + 4u) = eax;
	direction = g_esp;
	matrix = g_esp + 0x64u;
	MEM32(g_esp + 0xA4u) = 0u;
	MEM32(g_esp + 0xA8u) = 0xFFFFFFFFu;
	MEM32(g_esp + 8u) = ecx;
	OrthonormalBasisBuildFromDirection(matrix, direction, &ignored, &ignored_2, &ebp);
	t3 = (int8_t)Building_variants(building_2)[0];
	eax = t3 - 1u;
	if (t3 == 1u)
	{
		stack_C8 = 0x54u;
		stack_CC = g_esp + 0x58u;
		stack_D0 = 7u;
		family = 4u;
		type = stack_D0;
		start_data = stack_CC;
		start_data_size = stack_C8;
		GameObjectCreate(family, type, start_data, start_data_size, &ignored, &ignored_2, &ignored_3);
	}
	else
	{
		t4 = eax;
		eax = t4 - 1u;
		if (t4 == 1u)
		{
			stack_C8 = 0x54u;
			stack_CC = g_esp + 0x58u;
			stack_D0 = 8u;
			family = 4u;
			type = stack_D0;
			start_data = stack_CC;
			start_data_size = stack_C8;
			GameObjectCreate(family, type, start_data, start_data_size, &ignored, &ignored_2, &ignored_3);
		}
		else if (eax == 1u)
		{
			stack_C8 = 0x54u;
			stack_CC = g_esp + 0x58u;
			stack_D0 = 9u;
			family = 4u;
			type = stack_D0;
			start_data = stack_CC;
			start_data_size = stack_C8;
			GameObjectCreate(family, type, start_data, start_data_size, &ignored, &ignored_2, &ignored_3);
		}
	}
	t5 = (int8_t)Building_variants(building_2)[3];
	eax = t5 - 1u;
	if (t5 == 1u)
	{
		stack_C8 = 3u;
		stack_CC = g_esp + 0x98u;
		stack_D0 = g_esp + 0x8Cu;
		box_min = stack_D0;
		box_max = stack_CC;
		count = stack_C8;
		BuildingCreateBlasts(box_min, box_max, count);
	}
	else
	{
		t6 = eax;
		eax = t6 - 1u;
		if (t6 == 1u)
		{
			stack_C8 = 6u;
			stack_CC = g_esp + 0x98u;
			stack_D0 = g_esp + 0x8Cu;
			box_min = stack_D0;
			box_max = stack_CC;
			count = stack_C8;
			BuildingCreateBlasts(box_min, box_max, count);
		}
		else if (eax == 1u)
		{
			stack_C8 = 9u;
			stack_CC = g_esp + 0x98u;
			stack_D0 = g_esp + 0x8Cu;
			box_min = stack_D0;
			box_max = stack_CC;
			count = stack_C8;
			BuildingCreateBlasts(box_min, box_max, count);
		}
	}
	MEM32(g_esp + 0x30u) = g_esp + 0xCu;
	MEM32(g_esp + 0x2Cu) = building_2 + 0xCu;
	MEM32(g_esp + 0x1Cu) = g_esp + 0x20u;
	ebp_2 = 0u;
	do
	{
		edi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes + 0x44u;
		stack_B0 = edi + ebp_2 + 0x38u;
		stack_B4 = building_2 + 0xCu;
		eax = MEM32(g_esp + 0x30u);
		ebx = stack_B4;
		ecx = stack_B0;
		building_3 = saved_building;
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[1]);
		t7 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[2]);
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + (double)Building_position(building_3)[0]);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
		stack_B0 = edi + ebp_2 + 8u;
		eax = MEM32(g_esp + 0x1Cu);
		ebx = MEM32(g_esp + 0x2Cu);
		ecx = stack_B0;
		t8 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t9 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t10 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t11 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t11;
		direction = g_esp + 0x20u;
		matrix = g_esp + 0x34u;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored, &ignored_2, &ebp_2);
		t12 = (int8_t)Building_variants(building_2)[1];
		eax = t12 - 1u;
		if (t12 == 1u)
		{
			box = 0u;
			matrix_2 = g_esp + 0x34u;
			position = g_esp + 0xCu;
			scale = 0u;
			node = 0xFFFFFFFFu;
			parent = 0u;
			type_2 = 0x49u;
			EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
			stack_E4 = 0u;
			stack_E8 = g_esp + 0x34u;
			stack_EC = g_esp + 0xCu;
			scale = 0u;
			node = 0xFFFFFFFFu;
			parent = 0u;
			type_2 = 0x53u;
			position = stack_EC;
			matrix_2 = stack_E8;
			box = stack_E4;
			EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
		}
		else
		{
			t13 = eax;
			eax = t13 - 1u;
			if (t13 == 1u)
			{
				box = 0u;
				matrix_2 = g_esp + 0x34u;
				position = g_esp + 0xCu;
				scale = 0u;
				node = 0xFFFFFFFFu;
				parent = 0u;
				type_2 = 0x4Au;
				EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
				stack_E4 = 0u;
				stack_E8 = g_esp + 0x34u;
				stack_EC = g_esp + 0xCu;
				scale = 0u;
				node = 0xFFFFFFFFu;
				parent = 0u;
				type_2 = 0x53u;
				position = stack_EC;
				matrix_2 = stack_E8;
				box = stack_E4;
				EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
			}
			else if (eax == 1u)
			{
				box = 0u;
				matrix_2 = g_esp + 0x34u;
				position = g_esp + 0xCu;
				scale = 0u;
				node = 0xFFFFFFFFu;
				parent = 0u;
				type_2 = 0x4Bu;
				EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
				stack_E4 = 0u;
				stack_E8 = g_esp + 0x34u;
				stack_EC = g_esp + 0xCu;
				scale = 0u;
				node = 0xFFFFFFFFu;
				parent = 0u;
				type_2 = 0x53u;
				position = stack_EC;
				matrix_2 = stack_E8;
				box = stack_E4;
				EffectCreateInstance(type_2, parent, node, scale, position, matrix_2, box, &ignored, &ignored_2);
			}
		}
		ebp_2 += 0xCu;
	} while ((int32_t)ebp_2 < 0x30);
	game_object_entry = saved_entry;
	GameObjectEntry_timer(game_object_entry) = MEM32(MEM32(g_esp + 0x18u) + 0x40u) * 0x12Cu;
	GameObjectEntry_update(game_object_entry) = 0x108A90u;
	g_esp = g_esp + 0xACu;
}

/* Walks a building's model sub-object nodes (byte counter at +0x58 compared against the node count at
   model+0x40), and for each spawns debris with BuildingCreateBlasts (3, 6 or 9 pieces from the count at
   +0x493, with the spawned object's +0x18 set to 0xFA) around the node's transform position, then marks
   the building dead by setting MEM16(edi+0xEu)=1 and bit 1 of MEM32(edi+0x10u) when every node has been
   used. */
void Building_SpawnModelNodeObjects(uint32_t entry, uint32_t building)
{
	uint32_t box_max = 0, box_min = 0, building_2 = 0, building_3 = 0, count = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, scene = 0;
	uint32_t stack = 0, stack_14 = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0;
	uint32_t t2 = 0, t3 = 0;
	double f1 = 0, t1 = 0;

	building_2 = building;
	g_esp = g_esp - 0xCu;
	if ((uint32_t)Building_groups_spawned(building_2) == MEM32(Building_type_index(building_2) * 0x1AC4u + BuildingTypes + 0x40u))
	{
		ecx = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = ecx;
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
			ecx = 0u;
		}
		else
		{
			esi = scene;
			ecx = vcClassByType(scene >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != esi)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	ecx = (uint8_t)(Building_groups_spawned(building_2) + 1u);
	Building_groups_spawned(building_2) = ecx;
	ecx = (int8_t)ecx;
	esi = (int8_t)MEM8(ecx + building_2 + 0x68u);
	ecx = ecx + building_2 + 0x68u;
	MEMF(g_esp) = (float)FLOAT_AT((esi << 7) + MEM32(eax + 0x14u) + 0x70u);
	MEMF(g_esp + 4u) = (float)FLOAT_AT(((uint32_t)(int8_t)MEM8(ecx) << 7) + MEM32(eax + 0x14u) + 0x74u);
	MEMF(g_esp + 8u) = (float)FLOAT_AT(((uint32_t)(int8_t)MEM8(ecx) << 7) + MEM32(eax + 0x14u) + 0x78u);
	stack = g_esp;
	stack_14 = g_esp;
	ebx = stack;
	building_3 = building;
	eax = stack_14;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Building_position(building_3)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Building_position(building_3)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Building_position(building_3)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	t2 = (int8_t)Building_variants(building_2)[3];
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		stack_20 = 3u;
		stack_24 = g_esp;
		stack_28 = g_esp;
		box_min = stack_28;
		box_max = stack_24;
		count = stack_20;
		BuildingCreateBlasts(box_min, box_max, count);
		GameObjectEntry_timer(entry) = 0xFA;
		g_esp = g_esp + 0xCu;
		return;
	}
	t3 = eax;
	eax = t3 - 1u;
	if (t3 == 1u)
	{
		stack_20 = 6u;
		stack_24 = g_esp;
		stack_28 = g_esp;
		box_min = stack_28;
		box_max = stack_24;
		count = stack_20;
		BuildingCreateBlasts(box_min, box_max, count);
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
	stack_20 = 9u;
	stack_24 = g_esp;
	stack_28 = g_esp;
	box_min = stack_28;
	box_max = stack_24;
	count = stack_20;
	BuildingCreateBlasts(box_min, box_max, count);
	GameObjectEntry_timer(entry) = 0xFA;
	g_esp = g_esp + 0xCu;
}

/* Gets the building object from the handle and, depending on the flag at +0x478, sends message 0xF000
   with the transform via GameObjectSendMessage and calls BuildingClearNodeFlags or
   BuildingInitNodeTransforms while processing the 0x20-byte array at +0x70. */
void BuildingLoadFinalize(uint32_t building_handle)
{
	uint8_t ecx_2 = 0;
	uint32_t arg5 = 0, building = 0, building_2 = 0, building_handle_2 = 0, building_handle_3 = 0, building_handle_4 = 0, building_handle_5 = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, position = 0, rotation = 0, scene = 0, scene_2 = 0;
	uint32_t saved_building_handle = 0;

	g_esp = g_esp - 0x40u;
	saved_building_handle = building_handle;
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		building_handle = building_handle_2;
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	scene_2 = Building_scene(building_2);
	esi = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	edx = vcObjectCacheHandle;
	MEM32(g_esp + 0xCu) = esi;
	if (scene_2 != edx)
	{
		if (scene_2 == 0u || (scene_2 & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x40u;
			return;
		}
		edx = scene_2;
		ecx = vcClassByType(scene_2 >> 16);
		vcObjectCacheHandle = edx;
		eax = MEM32((scene_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	ebp = eax;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x40u;
		return;
	}
	ecx = MEM32(ebp + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			MEM32(g_esp) = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			MEM32(g_esp) = ecx;
		}
	}
	else
		MEM32(g_esp) = eax;
	if ((MEM8(Building_load_flags_VA(building_2)) & 1u) == 0u)
	{
		if (Building_destroy_done(building_2) != 0u)
		{
			position = g_esp + 0x34u;
			rotation = g_esp + 0x10u;
			scene = Building_scene(building_2);
			Building_destroy_done(building_2) = 0u;
			x86_call(vcSceneObjectGetTransform_entry, 0x001094E7u, 3, scene, rotation, position);
			ignored_3 = g_eax;
			ignored = g_ecx;
			data_size = 0x30u;
			data = g_esp + 0x10u;
			building_handle_4 = building_handle_2;
			MEMF(g_esp + 0x38u) = (float)x87_round(FLOAT_AT(g_esp + 0x38u) + 1e+03);
			building_handle_5 = building_handle_2;
			message_id = 0xF000u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, building_handle_5, building_handle_4, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
		}
		if ((int32_t)MEM32(esi + 0x40u) <= 0)
		{
			if ((MEM8(Building_load_flags_VA(building_2)) & 2u) != 0u)
			{
				building_handle_3 = building_handle_2;
				BuildingClearNodeFlags(building_handle_3);
			}
			g_esp = g_esp + 0x40u;
			return;
		}
		eax = 0xFFFFFB90u - building_2;
		ebx = building_2 + 0x470u;
		MEM32(g_esp + 8u) = eax;
		do
		{
			edx = 0u;
			esi = building_2 + 0x70u;
			if ((int32_t)MEM32(MEM32(g_esp)) > 0)
			{
				do
				{
					if (MEM8(esi + 1u) == eax + ebx && MEM8(esi + 2u) == 0u && MEM8(esi + 3u) != 0u)
					{
						ecx_2 = MEM8(ebx);
						eax = 0u;
						MEM32(g_esp + 4u) = 0u;
						if ((int8_t)ecx_2 > 0)
						{
							do
							{
								if ((int32_t)eax < 4)
								{
									MEM32(esi + 4u) = 0xBF800000u;
									MEM8(esi + 3u) = 0u;
									Building_hit_points(building_2) = (float)x87_round((double)Building_hit_points(building_2) - (double)Building_part_hit_points(building_2));
									ecx = MEM8(esi);
									if (ecx != 0xFFu)
									{
										MEM8(esi + 2u) = 1u;
										eax = ecx << 5;
										MEM8(eax + building_2 + 0x73u) = 1u;
										MEM8(eax + building_2 + 0x72u) = 0u;
										edx = edx * 0x138u + MEM32(ebp + 0xCCu) + 0xCu;
										eax = eax + building_2 + 0x70u;
										MEM32(edx) = MEM32(edx) | 0x14u;
										edx = ecx * 0x138u + MEM32(ebp + 0xCCu) + 0xCu;
										MEM32(edx) = MEM32(edx) & ~0x14u;
										MEM8(ebx - 0x408u) = ecx;
										if (MEM8(eax) == 0xFFu)
											MEM8(eax + 3u) = 0u;
										esi = eax;
										eax = MEM32(g_esp + 4u);
										edx = ecx;
									}
								}
								ecx = (int8_t)MEM8(ebx);
								eax++;
								MEM32(g_esp + 4u) = eax;
							} while ((int32_t)eax < (int32_t)ecx);
						}
						edx = MEM32(MEM32(g_esp));
					}
					eax = MEM32(g_esp + 8u);
					esi += 0x20u;
					edx++;
				} while ((int32_t)edx < (int32_t)MEM32(MEM32(g_esp)));
			}
			ebx++;
		} while ((int32_t)(eax + ebx) < (int32_t)MEM32(MEM32(g_esp + 0xCu) + 0x40u));
		building_handle_2 = saved_building_handle;
		if ((MEM8(Building_load_flags_VA(building_2)) & 2u) != 0u)
		{
			building_handle_3 = building_handle_2;
			BuildingClearNodeFlags(building_handle_3);
		}
		g_esp = g_esp + 0x40u;
		return;
	}
	building_handle_3 = building_handle_2;
	BuildingInitNodeTransforms(building_handle_3);
	position = g_esp + 0x34u;
	rotation = g_esp + 0x10u;
	scene = Building_scene(building_2);
	x86_call(vcSceneObjectGetTransform_entry, 0x001094A8u, 3, scene, rotation, position);
	ignored_3 = g_eax;
	ignored = g_ecx;
	data_size = 0x30u;
	data = g_esp + 0x10u;
	building_handle_4 = building_handle_2;
	building_handle_5 = building_handle_2;
	message_id = 0xF000u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, building_handle_5, building_handle_4, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
	g_esp = g_esp + 0x40u;
}

/* Resolves the game object from building_handle, clamps the slot at +0x484 to 3, and for the model node
   named by the byte at +0x480 builds a rotation from the 0/90/180/270-degree table with
   MatrixSetEulerAngles and applies it with ObjectGetBoneTransform and ObjectSetBoneTransform, clearing
   or setting the node's 4 flag in the object reached through vcObjectCacheResolve. */
void FormationUnitSetNodeTransform(uint32_t building_handle, uint32_t slot)
{
	uint32_t building = 0, building_2 = 0, building_handle_2 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, formation_group = 0, heading = 0, ignored = 0, ignored_2 = 0, matrix = 0, out = 0, pitch = 0, position = 0, roll = 0, scene = 0;
	uint32_t saved_slot = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x64u;
	saved_slot = slot;
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		building_handle = building_handle_2;
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0x42B40000u;
	MEM32(g_esp + 0x14u) = 0x43340000u;
	MEM32(g_esp + 0x18u) = 0x43870000u;
	if (building_2 == 0u)
	{
		g_esp = g_esp + 0x64u;
		return;
	}
	eax = 3u;
	if (Building_formation_slot(building_2) > 3)
		Building_formation_slot(building_2) = eax;
	t1 = Building_formation_group(building_2);
	ebx = saved_slot;
	Building_formation_slot(building_2) = ebx;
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
	if (ebx == 0xFFFFFFFFu)
	{
		eax = Building_formation_group(building_2) * 0x138u + MEM32(edi + 0xCCu) + 0xCu;
		MEM32(eax) = MEM32(eax) | 4u;
		g_esp = g_esp + 0x64u;
		return;
	}
	eax = MEM32(edi + 0xCCu);
	edx = Building_formation_group(building_2) * 0x138u;
	MEM32(edx + eax + 0xCu) = MEM32(edx + eax + 0xCu) & ~4u;
	roll = 0u;
	pitch = 0u;
	heading = MEM32(g_esp + 0xCu + Building_formation_slot(building_2) * 4u);
	out = g_esp + 0x1Cu;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	position = g_esp;
	matrix = g_esp + 0x40u;
	formation_group = Building_formation_group(building_2);
	scene = Building_scene(building_2);
	ObjectGetBoneTransform(scene, formation_group, matrix, position);
	position = g_esp;
	matrix = g_esp + 0x1Cu;
	formation_group = Building_formation_group(building_2);
	scene = Building_scene(building_2);
	ObjectSetBoneTransform(scene, formation_group, matrix, position);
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
uint32_t BuildingBuildStagesFromModel(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle_of_building, uint32_t building)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, ebx_3 = 0, ecx_2 = 0, edx_2 = 0;
	uint32_t building_handle = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, heading = 0, matrix = 0, matrix_2 = 0, node = 0, pitch = 0, position = 0, roll = 0, slot = 0;
	uint8_t t3 = 0, t5 = 0;
	uint32_t t1 = 0, t2 = 0, t4 = 0, t6 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, f7 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = handle_of_building;
	MEM32(g_esp + 8u) = building;
	g_esp = g_esp - 0x170u;
	edx = MEM32(g_esp + 0x178u);
	ecx = BuildingTypes;
	eax = MEM32(edx + 0x48u) * 0x1AC4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	eax += ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(eax + 0x40u) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	eax = g_esp + 0x90u;
	ecx = 8u;
	do
	{
		MEM8(eax) = 0u;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 0x1Eu;
	} while (t1 != 1u);
	x86_rep_stos32(g_esp + 0x60u, 0xFFFFFFFFu, 8u);
	eax = edx + 0x68u;
	MEM32(eax) = 0u;
	MEM32(eax + 4u) = 0u;
	eax = MEM32(edx + 0x4Cu);
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == ebx_2 || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	MEM32(g_esp + 0x2Cu) = ecx;
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == ebx_2 || (ecx & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			eax = ecx;
		}
	}
	MEM32(g_esp + 0x14u) = MEM32(eax + 0x14u);
	t2 = MEM32(eax);
	MEM32(g_esp + 0x28u) = eax;
	MEM32(g_esp + 0x1Cu) = ebx_2;
	if ((int32_t)ebx_2 < (int32_t)t2)
	{
		edx = MEM32(g_esp + 0x188u);
		MEM32(g_esp + 0x20u) = 0u;
		MEM32(g_esp + 0x10u) = edx + 0x71u;
		do
		{
			esi_2 = MEM32(g_esp + 0x14u);
			eax = (int8_t)MEM8(esi_2 + 2u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = RubNodeNameTag_VA;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			MEM32(g_esp + 0x2Cu) = eax - 0x30u;
			eax = x86_call(crt_strstr, 0x001098CAu, 0);
			g_esp = g_esp + 8u;
			if (eax == 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x1A89D0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				eax = x86_call(crt_strstr, 0x0010990Bu, 0);
				g_esp = g_esp + 8u;
				if (eax == 0u)
				{
					ebx_2 = 0xFFFFFFFFu;
					ebp_2 = 0u;
					edi_2 = g_esp + 0x90u;
					do
					{
						esi_2 = edi_2;
						eax = MEM32(g_esp + 0x14u) + 3u;
						for (;;)
						{
							edx_2 = MEM8(eax);
							ecx_2 = (uint8_t)edx_2;
							t3 = MEM8(esi_2);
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
								t5 = MEM8(esi_2 + 1u);
								carry = edx_2 < t5;
								if (edx_2 != t5)
								{
									t4 = eax - eax - carry;
									carry = x86_carry_sub32(eax, eax, carry);
									eax = t4 + 1u - carry;
									break;
								}
								esi_2 += 2u;
								eax += 2u;
								if (ecx_2 != 0u)
									continue;
							}
							eax = 0u;
							break;
						}
						if (eax == 0u)
						{
							ebx_2 = ebp_2;
							break;
						}
						if (MEM8(edi_2) == 0u && ebx_2 == 0xFFFFFFFFu)
							ebx_2 = ebp_2;
						edi_2 += 0x1Eu;
						ebp_2++;
					} while ((int32_t)ebp_2 < 8);
					edx = g_esp + ebx_2 * 0x1Eu + 0x90u;
					if (MEM8(edx) == 0u)
					{
						eax = MEM32(g_esp + 0x18u);
						MEM32(eax + 0x40u) = MEM32(eax + 0x40u) + 1u;
					}
					eax = MEM32(g_esp + 0x14u) + 3u;
					edx -= eax;
					do
					{
						ecx_2 = MEM8(eax);
						MEM8(edx + eax) = ecx_2;
						eax++;
					} while (ecx_2 != 0u);
					eax = MEM32(g_esp + 0x24u);
					ecx_2 = MEM8(g_esp + 0x1Cu);
					edx = eax + ebx_2 * 4u;
					t6 = eax;
					eax = MEM32(g_esp + 0x2Cu);
					MEM8(g_esp + edx + 0x60u) = ecx_2;
					if (t6 == 0u)
					{
						edx = MEM32(g_esp + 0x10u);
						esi_2 = MEM32(g_esp + 0x20u);
						MEM8(edx + 1u) = 0u;
						eax = MEM32(eax + 0xCCu) + esi_2 + 0xCu;
						MEM32(eax) = MEM32(eax) & ~0x14u;
						MEM8(MEM32(g_esp + 0x188u) + 0x68u + ebx_2) = ecx_2;
						MEM8(edx) = ebx_2;
					}
					else
					{
						ecx = MEM32(g_esp + 0x10u);
						MEM8(ecx + 1u) = 1u;
						eax = MEM32(eax + 0xCCu) + MEM32(g_esp + 0x20u) + 0xCu;
						MEM32(eax) = MEM32(eax) | 0x14u;
						MEM8(ecx) = ebx_2;
					}
					ebx_2 = MEM32(g_esp + 0x1Cu);
				}
				else
				{
					eax = MEM32(g_esp + 0x188u);
					edx = MEM32(eax + 0x484u);
					MEM8(eax + 0x480u) = ebx_2;
					eax = MEM32(g_esp + 0x184u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					building_handle = MEM32(g_esp);
					slot = MEM32(g_esp + 4u);
					FormationUnitSetNodeTransform(building_handle, slot);
					g_esp = g_esp + 8u;
				}
			}
			else
			{
				edx = MEM32(g_esp + 0x188u);
				ecx = MEM32(g_esp + 0x2Cu);
				eax = MEM32(g_esp + 0x20u);
				MEM8(edx + 0x59u) = ebx_2;
				MEM32(edx + 0x50u) = MEM32(ecx + 0xCCu) + eax;
				eax = eax + MEM32(ecx + 0xCCu) + 0xCu;
				MEM32(eax) = MEM32(eax) | 0x14u;
			}
			esi_2 = MEM32(g_esp + 0x20u);
			edx = MEM32(g_esp + 0x10u);
			MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x14u) + 0x80u;
			eax = MEM32(MEM32(g_esp + 0x28u));
			ebx_2++;
			MEM32(g_esp + 0x1Cu) = ebx_2;
			MEM32(g_esp + 0x20u) = esi_2 + 0x138u;
			MEM32(g_esp + 0x10u) = edx + 0x20u;
		} while ((int32_t)ebx_2 < (int32_t)eax);
	}
	ebp_2 = MEM32(g_esp + 0x188u);
	ebx_2 = MEM32(g_esp + 0x28u);
	ecx = 0u;
	MEM32(ebp_2 + 0x34u) = 0u;
	MEM32(ebp_2 + 0x3Cu) = 0u;
	if ((int32_t)MEM32(ebx_2) > 0)
	{
		esi_2 = ebp_2 + 0x74u;
		do
		{
			if (ecx != (uint32_t)(int8_t)MEM8(ebp_2 + 0x59u) && ecx != (uint32_t)(int8_t)MEM8(ebp_2 + 0x480u))
			{
				edx_2 = 0xFFu;
				eax = 0u;
				do
				{
					if (MEM8(g_esp + eax * 4u + 0x60u) == ecx)
						edx_2 = MEM8(g_esp + eax * 4u + 0x61u);
					if (MEM8(g_esp + eax * 4u + 0x61u) == ecx)
						edx_2 = MEM8(g_esp + eax * 4u + 0x62u);
					if (MEM8(g_esp + eax * 4u + 0x62u) == ecx)
						edx_2 = MEM8(g_esp + eax * 4u + 0x63u);
					if (MEM8(g_esp + eax * 4u + 0x63u) == ecx)
						edx_2 = MEM8(g_esp + eax * 4u + 0x64u);
					eax++;
				} while ((int32_t)eax < 8);
				MEM8(esi_2 - 4u) = edx_2;
				MEM32(esi_2) = MEM32(ebp_2 + 0x38u);
				MEM8(esi_2 - 1u) = 1u;
				f0 = x87_round(FLOAT_AT(ebp_2 + 0x34u) + FLOAT_AT(ebp_2 + 0x38u));
				MEM32(ebp_2 + 0x3Cu) = MEM32(ebp_2 + 0x3Cu) + 1u;
				MEMF(ebp_2 + 0x34u) = (float)f0;
			}
			esi_2 += 0x20u;
			ecx++;
		} while ((int32_t)ecx < (int32_t)MEM32(ebx_2));
	}
	edi_2 = MEM32(g_esp + 0x18u);
	eax = 0u;
	if ((int32_t)MEM32(ebx_2) > 0)
	{
		ecx = 0u;
		edx = edi_2 + 0x44u;
		do
		{
			if (eax != (uint32_t)(int8_t)MEM8(ebp_2 + 0x59u) && eax != (uint32_t)(int8_t)MEM8(ebp_2 + 0x480u))
				MEM32(edx) = MEM32(ecx + MEM32(ebx_2 + 0x14u) + 0x74u);
			ecx += 0x80u;
			edx += 0xD4u;
			eax++;
		} while ((int32_t)eax < (int32_t)MEM32(ebx_2));
	}
	esi_2 = 0u;
	if ((int32_t)MEM32(edi_2 + 0x40u) > 0)
	{
		edx = g_esp + 0x60u;
		ebx_3 = 0xFFu;
		do
		{
			eax_2 = MEM8(edx);
			if (eax_2 != ebx_3)
			{
				ecx = 0u;
				f0 = FLOAT_AT(eax_2 * 0xD4u + edi_2 + 0x44u);
				do
				{
					eax = MEM8(edx + ecx);
					MEMF(edi_2 + eax * 0xD4u + 0x44u) = (float)f0;
					ebp_2 = MEM32(g_esp + 0x188u);
					if (MEM8((eax << 5) + ebp_2 + 0x70u) == ebx_3)
						ecx = 4u;
					ecx++;
				} while ((int32_t)ecx < 4);
			}
			edx += 4u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)MEM32(edi_2 + 0x40u));
	}
	ebx_2 = MEM32(g_esp + 0x28u);
	edi_2 = 0u;
	if ((int32_t)MEM32(ebx_2) > 0)
	{
		esi_2 = MEM32(g_esp + 0x18u) + 0x48u;
		do
		{
			if (edi_2 != (uint32_t)(int8_t)MEM8(ebp_2 + 0x59u) && edi_2 != (uint32_t)(int8_t)MEM8(ebp_2 + 0x480u))
			{
				MEM32(esi_2) = 0x49742400u;
				ecx = 0u;
				if ((int32_t)MEM32(ebx_2) > 0)
				{
					edx = MEM32(g_esp + 0x18u) + 0x44u;
					do
					{
						if (ecx != (uint32_t)(int8_t)MEM8(ebp_2 + 0x59u) && ecx != (uint32_t)(int8_t)MEM8(ebp_2 + 0x480u) && FLOAT_AT(edx) > FLOAT_AT(esi_2 - 4u) && FLOAT_AT(edx) < FLOAT_AT(esi_2))
							MEM32(esi_2) = MEM32(edx);
						edx += 0xD4u;
						ecx++;
					} while ((int32_t)ecx < (int32_t)MEM32(ebx_2));
				}
			}
			esi_2 += 0xD4u;
			edi_2++;
		} while ((int32_t)edi_2 < (int32_t)MEM32(ebx_2));
	}
	ebx_2 = 0u;
	if ((int32_t)MEM32(MEM32(g_esp + 0x28u)) > 0)
	{
		esi_2 = MEM32(g_esp + 0x18u);
		MEM32(g_esp + 0x1Cu) = ebx_2;
		edi_2 = 0x41200000u;
		esi_2 += 0x110u;
		do
		{
			eax = MEM32(MEM32(g_esp + 0x1Cu) + MEM32(MEM32(g_esp + 0x2Cu) + 0xCCu));
			if (eax != vcObjectCacheHandle)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					ebp_2 = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					ebp_2 = eax;
				}
			}
			else
				ebp_2 = vcObjectCacheData;
			edx = MEM32(g_esp + 0x188u);
			eax = g_esp + 0x84u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = MEM32(edx + 0x4Cu);
			ecx = g_esp + 0x64u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			handle = MEM32(g_esp);
			node = MEM32(g_esp + 4u);
			matrix_2 = MEM32(g_esp + 8u);
			position = MEM32(g_esp + 0xCu);
			ObjectGetBoneTransform(handle, node, matrix_2, position);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 + 4u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 - 4u;
			eax = g_esp + 0x7Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			matrix = MEM32(g_esp);
			heading = MEM32(g_esp + 4u);
			pitch = MEM32(g_esp + 8u);
			roll = MEM32(g_esp + 0xCu);
			MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
			edx = (int8_t)MEM8(MEM32(g_esp + 0x1A8u) + 0x59u);
			g_esp = g_esp + 0x20u;
			if (ebx_2 == edx)
			{
				eax = MEM32(g_esp + 0x188u);
				edx = MEM32(g_esp + 0x88u);
				MEM32(eax + 0x5Cu) = MEM32(g_esp + 0x84u);
				ecx = MEM32(g_esp + 0x8Cu);
				MEM32(eax + 0x60u) = edx;
				MEM32(eax + 0x64u) = ecx;
			}
			f0 = FLOAT_AT(ebp_2 + 0x28u);
			f1 = FLOAT_AT(ebp_2 + 0x30u);
			MEM32(g_esp + 0x14u) = MEM32(ebp_2 + 0x3Cu);
			f2 = FLOAT_AT(ebp_2 + 0x34u);
			MEM32(esi_2 - 0x90u) = edi_2;
			MEM32(esi_2 - 0x84u) = edi_2;
			f3 = x87_round(f2 - f0);
			MEM32(esi_2 - 0x78u) = edi_2;
			MEM32(esi_2 - 0x6Cu) = edi_2;
			MEMF(g_esp + 0x18u) = (float)f3;
			f3 = x87_round(f3 * 0.16666667f);
			MEMF(g_esp + 0x10u) = (float)f3;
			f4 = x87_round(x87_round(FLOAT_AT(g_esp + 0x14u) + f1) * 0.5);
			f6 = x87_round(f2 - FLOAT_AT(g_esp + 0x10u));
			MEMF(g_esp + 0x44u) = (float)f4;
			MEM32(esi_2 - 0x80u) = MEM32(g_esp + 0x44u);
			MEMF(g_esp + 0x10u) = (float)x87_round(x87_round(f2 + f0) * 0.5);
			eax = MEM32(g_esp + 0x10u);
			f7 = x87_round(FLOAT_AT(g_esp + 0x14u) - f1);
			MEM32(g_esp + 0x48u) = eax;
			MEM32(g_esp + 0x54u) = eax;
			MEMF(g_esp + 0x24u) = (float)f7;
			edx = eax;
			f7 = x87_round(f7 * 0.16666667f);
			MEM32(esi_2 - 0x7Cu) = eax;
			MEM32(esi_2 - 0x70u) = edx;
			MEMF(g_esp + 0x20u) = (float)f7;
			MEMF(g_esp + 0x50u) = (float)x87_round(f7 + f1);
			f7 = FLOAT_AT(g_esp + 0x14u);
			MEM32(esi_2 - 0x74u) = MEM32(g_esp + 0x50u);
			f7 = x87_round(f7 - FLOAT_AT(g_esp + 0x20u));
			MEM32(g_esp + 0x54u) = edx;
			MEMF(g_esp + 0x5Cu) = (float)f7;
			t7 = f6;
			MEM32(esi_2 - 0x68u) = MEM32(g_esp + 0x5Cu);
			MEMF(esi_2 - 0x94u) = (float)x87_round(f3 + f0);
			MEMF(esi_2 - 0x8Cu) = (float)f4;
			t8 = f4;
			f3 = t8;
			MEMF(esi_2 - 0x88u) = (float)t7;
			MEM32(esi_2 - 0x30u) = edi_2;
			f4 = x87_round(FLOAT_AT(g_esp + 0x18u) * 0.083333336f);
			MEMF(g_esp + 0x30u) = (float)x87_round(f0 - f4);
			MEM32(esi_2 - 0x34u) = MEM32(g_esp + 0x30u);
			MEMF(g_esp + 0x38u) = (float)f3;
			eax = MEM32(g_esp + 0x38u);
			MEMF(g_esp + 0x3Cu) = (float)x87_round(f4 + f2);
			f4 = FLOAT_AT(g_esp + 0x10u);
			MEMF(g_esp + 0x48u) = (float)f4;
			MEMF(g_esp + 0x24u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) * 0.083333336f);
			f5 = x87_round(f1 - FLOAT_AT(g_esp + 0x24u));
			f6 = x87_round(FLOAT_AT(g_esp + 0x24u) + FLOAT_AT(g_esp + 0x14u));
			edx = MEM32(g_esp + 0x54u);
			MEMF(esi_2 - 0x20u) = (float)f3;
			MEM32(esi_2 - 0x28u) = MEM32(g_esp + 0x3Cu);
			t9 = f6;
			MEMF(esi_2 - 0x1Cu) = (float)f4;
			MEM32(esi_2 - 0x10u) = edx;
			MEM32(esi_2 - 0x2Cu) = eax;
			MEMF(esi_2 - 0x14u) = (float)f5;
			ecx = MEM32(g_esp + 0x48u);
			MEM32(esi_2 - 0x24u) = edi_2;
			MEMF(esi_2 - 8u) = (float)t9;
			MEM32(esi_2 - 0x18u) = edi_2;
			MEM32(esi_2 - 0xCu) = edi_2;
			t10 = f3;
			MEMF(esi_2 - 0x64u) = (float)f0;
			MEM32(esi_2 - 0x5Cu) = eax;
			eax = MEM32(g_esp + 0x14u);
			MEMF(esi_2 - 0x58u) = (float)f2;
			MEM32(esi_2 - 0x4Cu) = ecx;
			MEM32(esi_2 - 0x40u) = edx;
			t11 = f1;
			MEMF(esi_2 - 0x50u) = (float)t10;
			MEM32(esi_2 - 0x38u) = eax;
			MEM32(esi_2 - 0x60u) = edi_2;
			MEMF(esi_2 - 0x44u) = (float)t11;
			MEM32(esi_2 - 0x54u) = edi_2;
			MEM32(esi_2 - 0x48u) = edi_2;
			MEM32(esi_2 - 0x3Cu) = edi_2;
			MEM32(esi_2 - 0xC4u) = 0xBF800000u;
			MEM32(esi_2 - 0xB8u) = 0x3F800000u;
			MEM32(esi_2 - 0xA4u) = 0xBF800000u;
			ecx = MEM32(g_esp + 0x28u);
			MEM32(esi_2 - 0x98u) = 0x3F800000u;
			edx = MEM32(g_esp + 0x1Cu);
			MEM32(esi_2 - 0xC0u) = 0u;
			MEM32(esi_2 - 0xBCu) = 0u;
			MEM32(esi_2 - 0xB4u) = 0u;
			MEM32(esi_2 - 0xB0u) = 0u;
			MEM32(esi_2 - 0xACu) = 0u;
			MEM32(esi_2 - 0xA8u) = 0u;
			MEM32(esi_2 - 0xA0u) = 0u;
			MEM32(esi_2 - 0x9Cu) = 0u;
			eax = MEM32(ecx);
			esi_2 += 0xD4u;
			MEM32(g_esp + 0x1Cu) = edx + 0x138u;
			ebx_2++;
		} while ((int32_t)ebx_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x170u;
	g_esp = g_esp + 0xCu;
	return esi_2;
}

/* Resolves the owner object from the handle, creates a new scene object from the given name with
   vcMultiSubObjectCreateByName, releases the old one, registers the building type with
   BuildingTypeFindOrAddIndex, initialises it with SceneObjectSetTransform and
   vcSceneObjectSetCollisionGroups, hides it when the name matches DummyTargetText_VA, and builds its
   formation positions with BuildingBuildStagesFromModel. */
void BuildingCreateFromName(uint32_t building_handle, uint32_t name)
{
	uint32_t building = 0, building_2 = 0, building_3 = 0, building_4 = 0, building_handle_2 = 0, building_handle_3 = 0, clear = 0, eax = 0, ebx = 0, edi = 0, first = 0, groups = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, name_2 = 0, scene = 0, scene_2 = 0, second = 0, set = 0, type_name = 0, vc_multi_sub_object_handle = 0;
	uint32_t saved_name = 0;

	saved_name = name;
	building_handle_2 = building_handle;
	if (building_handle_2 != GameObjectLastHandle)
	{
		building_handle = building_handle_2;
		GameObjectFromHandle(building_handle, &building, &ignored, &ignored_2);
		building_2 = building;
	}
	else
		building_2 = GameObjectLastObject;
	edi = saved_name;
	name_2 = edi;
	eax = vcMultiSubObjectCreateByName(name_2);
	ebx = eax;
	if (ebx == 0u)
		return;
	scene_2 = Building_scene(building_2);
	if (scene_2 != 0u)
	{
		vc_multi_sub_object_handle = scene_2;
		x86_call(vcObjectRelease_entry, 0x00109F78u, 1, vc_multi_sub_object_handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
	type_name = edi;
	Building_scene(building_2) = ebx;
	eax = BuildingTypeFindOrAddIndex(type_name);
	Building_type_index(building_2) = eax;
	if (eax == 0xFFFFFFFFu)
		return;
	building_3 = building_2;
	matrix = building_2 + 0xCu;
	scene = Building_scene(building_2);
	SceneObjectSetTransform(scene, matrix, building_3);
	clear = 0x14u;
	set = 0u;
	scene = Building_scene(building_2);
	x86_call(vcSceneObjectChangeFlags_entry, 0x00109FB1u, 3, scene, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	groups = 0x2000u;
	scene = Building_scene(building_2);
	vcSceneObjectSetCollisionGroups(scene, groups);
	building_handle_3 = building_handle_2;
	scene = Building_scene(building_2);
	x86_call(vcSceneObjectSetUser_entry, 0x00109FC9u, 2, scene, building_handle_3);
	second = DummyTargetText_VA;
	first = edi;
	eax = x86_call(crt_stricmp, 0x00109FD4u, 2, first, second);
	if (eax == 0u)
	{
		clear = eax;
		set = 0x14u;
		scene = Building_scene(building_2);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00109FE7u, 3, scene, set, clear);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
	building_4 = building_2;
	building_handle = building_handle_2;
	building_2 = BuildingBuildStagesFromModel(ebx, building_handle_2, building_2, edi, building_handle, building_4);
	MEM8(building_2 + 0x58u) = 0u;
}

/* Copies a 0x38-byte spawn descriptor from edx, calls GameObjectCreate with its packed fields, stores
   the new object at ebx+4, and assigns its model through BuildingCreateFromName with the name table
   entry indexed by the object's +0x48 field. */
void BuildingCreateFromDescriptor(uint32_t building, uint32_t data, uint32_t building_handle)
{
	uint32_t building_2 = 0, building_handle_2 = 0, eax = 0, ecx = 0, family = 0, ignored = 0, ignored_2 = 0, name = 0, part_hit_points = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 0x38u;
	x86_rep_stos32(g_esp, 0u, 0xEu);
	part_hit_points = Building_part_hit_points_BITS(building);
	MEM32(g_esp + 0x30u) = Building_hit_points_BITS(building);
	eax = Building_position_BITS(building)[0];
	MEM32(g_esp + 0x34u) = part_hit_points;
	ecx = Building_position_BITS(building)[1];
	MEM32(g_esp) = eax;
	eax = Building_position_BITS(building)[2];
	MEM32(g_esp + 4u) = ecx;
	ecx = Building_rotation_BITS(building)[0];
	MEM32(g_esp + 8u) = eax;
	eax = Building_rotation_BITS(building)[1];
	MEM32(g_esp + 0xCu) = ecx;
	ecx = Building_rotation_BITS(building)[2];
	MEM32(g_esp + 0x10u) = eax;
	eax = Building_rotation_BITS(building)[3];
	MEM32(g_esp + 0x14u) = ecx;
	ecx = Building_rotation_BITS(building)[4];
	MEM32(g_esp + 0x18u) = eax;
	eax = Building_rotation_BITS(building)[5];
	MEM32(g_esp + 0x1Cu) = ecx;
	ecx = Building_rotation_BITS(building)[6];
	MEM32(g_esp + 0x20u) = eax;
	eax = Building_rotation_BITS(building)[7];
	MEM32(g_esp + 0x24u) = ecx;
	ecx = Building_rotation_BITS(building)[8];
	MEM32(g_esp + 0x28u) = eax;
	MEM32(g_esp + 0x2Cu) = ecx;
	start_data_size = 0x38u;
	start_data = g_esp;
	type = ((int32_t)building_handle >> 11) & 0x7Fu;
	family = ((int32_t)building_handle >> 18) & 0x1Fu;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
	MEM32(data + 4u) = eax;
	if (building_handle != GameObjectLastHandle)
	{
		building_handle_2 = building_handle;
		GameObjectFromHandle(building_handle_2, &building_2, &ignored, &ignored_2);
	}
	else
		building_2 = GameObjectLastObject;
	name = Building_type_index(building_2) * 0x1AC4u + BuildingTypes;
	building_handle_2 = MEM32(data + 4u);
	BuildingCreateFromName(building_handle_2, name);
	g_esp = g_esp + 0x38u;
}

/* The Building type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t Building_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t building = 0, building_2 = 0, building_3 = 0, building_4 = 0, building_5 = 0, data_2 = 0, data_3 = 0, data_4 = 0, data_5 = 0, eax = 0, edi = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_entry_3 = 0, game_object_entry_4 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, scene = 0, sound_handle = 0, state_2 = 0, time_2 = 0, time_3 = 0, vc_multi_sub_object_handle = 0;
	uint32_t saved_building = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 2u)
		{
			if (state_2 != 1u)
			{
				eax = 0u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id != 0xFFFDu)
			{
				if (id != 0xFFFBu)
				{
					eax = 0u;
					return eax;
				}
				building_3 = object;
				handle_2 = handle;
				game_object_entry_2 = game_object_entry;
				BuildingStateDestroy(building_3, game_object_entry_2, handle_2);
				eax = 1u;
				return eax;
			}
			time_3 = time;
			building_4 = object;
			game_object_entry_4 = game_object_entry;
			BuildingStateMachineInitialize(ebp, game_object_entry_4, building_4, time_3);
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			Building_SpawnModelNodeObjects(game_object_entry, object);
			eax = 1u;
			return eax;
		}
		building_3 = object;
		saved_building = building_3;
		list = BuildingExplosionSounds_VA;
		Building_groups_spawned(building_3) = 0;
		eax = vcObjectListGetNext(list);
		sound_handle = eax;
		building_5 = saved_building;
		vcSoundPlayAtPoint(sound_handle, building_5);
		GameObjectEntry_timer(game_object_entry) = 0x1E;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id != 0xFFF9u)
		{
			if (id == 0xFFFEu)
			{
				building_2 = object;
				scene = Building_scene(building_2);
				edi = 0u;
				if (scene != 0u)
				{
					vc_multi_sub_object_handle = scene;
					x86_call(vcObjectRelease_entry, 0x0010A17Cu, 1, vc_multi_sub_object_handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
				}
				Building_scene(building_2) = edi;
				Building_kept_scene_group(building_2) = edi;
				eax = 1u;
				return eax;
			}
			if (id != 0xF001u)
			{
				if (id == 0xF000u)
				{
					building_3 = object;
					data_3 = data;
					BuildingCreateSceneObject(building_3, data_3);
					eax = 1u;
					return eax;
				}
				if (id == 0xFFFAu)
				{
					building_4 = object;
					BuildingDestroyChildObject(building_4);
					eax = 1u;
					return eax;
				}
				if (id == 0xF004u)
				{
					building = object;
					data_5 = data;
					BuildingCreateFromDescriptor(building, data_5, handle);
					eax = 1u;
					return eax;
				}
				if (id != 0xF006u)
				{
					eax = 0u;
					return eax;
				}
				MEM32(data) = Building_scene(object);
				eax = 1u;
				return eax;
			}
			data_4 = data;
			game_object_entry_3 = game_object_entry;
			BuildingTakeDamage(game_object_entry_3, object, data_4);
			eax = 1u;
			return eax;
		}
		data_2 = data;
		building_3 = object;
		time_2 = time;
		game_object_entry_4 = game_object_entry;
		BuildingInitialize(building_3, data_2, game_object_entry_4, time_2);
		eax = 1u;
		return eax;
	}
	building_3 = object;
	MEM32(Building_group_gone_VA(building_3)) = 0u;
	MEM32(Building_group_gone_VA(building_3) + 0x4u) = 0u;
	Building_load_flags(building_3) = 0u;
	eax = 1u;
	return eax;
}

/* Reads an object of the Building type from a file (GameObjectLoad). Hands back its handle. */
uint32_t Building_Load(uint32_t file, uint32_t type, uint32_t family_version, uint32_t version)
{
	uint8_t eax_2 = 0;
	uint32_t building_handle = 0, bytes = 0, eax = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, hidden = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, to = 0;
	uint32_t saved_version = 0;

	g_esp = g_esp - 0x48u;
	saved_version = version;
	file_2 = file;
	file = file_2;
	eax = StructureReadFromFile(file, type, family_version);
	ebp = eax;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x48u;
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
	bytes = 0x40u;
	to = g_esp + 8u;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x0010A377u, 3, file, to, bytes);
	bytes = 8u;
	ebx = esi + 0x470u;
	to = ebx;
	file = file_2;
	x86_call(vcFileReadIfOpen_entry, 0x0010A386u, 3, file, to, bytes);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	if (MEM8(ebx) == 0xFFu)
		MEM32(esi + 0x478u) = 1u;
	ebx = saved_version;
	if ((int32_t)ebx >= 1)
	{
		to = esi + 0x478u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010A3AFu, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx >= 2 && (int32_t)ebx < 5)
	{
		to = g_esp;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010A3C7u, 2, file, to);
		ignored_2 = g_edx;
		eax_2 = (uint8_t)(MEM8(g_esp) + 1u);
		MEM8(esi + 0x490u) = eax_2;
		MEM8(esi + 0x491u) = eax_2;
		MEM8(esi + 0x492u) = eax_2;
		MEM8(esi + 0x493u) = eax_2;
	}
	if ((int32_t)ebx >= 3)
	{
		if ((int32_t)ebx >= 4)
		{
			to = esi + 0x484u;
			file = file_2;
			x86_call(vcFileReadU32_entry, 0x0010A3FFu, 2, file, to);
			ignored_2 = g_edx;
		}
		file = file_2;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(esi + 0x40u) = eax;
	}
	if ((int32_t)ebx >= 5)
	{
		to = g_esp;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010A41Eu, 2, file, to);
		ignored_2 = g_edx;
		to = g_esp;
		file = file_2;
		MEM8(esi + 0x490u) = MEM8(g_esp);
		x86_call(vcFileReadU32_entry, 0x0010A433u, 2, file, to);
		ignored_2 = g_edx;
		to = g_esp;
		file = file_2;
		MEM8(esi + 0x491u) = MEM8(g_esp);
		x86_call(vcFileReadU32_entry, 0x0010A448u, 2, file, to);
		ignored_2 = g_edx;
		to = g_esp;
		file = file_2;
		MEM8(esi + 0x492u) = MEM8(g_esp);
		x86_call(vcFileReadU32_entry, 0x0010A45Du, 2, file, to);
		ignored_2 = g_edx;
		MEM8(esi + 0x493u) = MEM8(g_esp);
	}
	if ((int32_t)ebx < 6)
		MEM32(g_esp + 4u) = 1u;
	else
	{
		to = g_esp + 4u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0010A47Cu, 2, file, to);
		ignored_2 = g_edx;
	}
	hidden = MEM32(g_esp + 4u);
	building_handle = ebp;
	BuildingSetMarkerHidden(building_handle, hidden);
	name = g_esp + 8u;
	building_handle = ebp;
	BuildingCreateFromName(building_handle, name);
	building_handle = ebp;
	BuildingLoadFinalize(building_handle);
	eax = ebp;
	g_esp = g_esp + 0x48u;
	return eax;
}

/* Registers the Building type (Structure 0), its asset building_explosion.wav: fills its GameObjectType
   and stores it in its family. */
void Building_Register(uint32_t edx, uint32_t family)
{
	uint32_t eax = 0, edi = 0, game_object_family = 0, size = 0;

	game_object_family = family;
	GameObjectType_size(BuildingType_VA) = 0x494u;
	GameObjectType_startup(BuildingType_VA) = 0x107CC0u;
	GameObjectType_shutdown(BuildingType_VA) = 0x107D80u;
	GameObjectType_state_machine(BuildingType_VA) = 0x10A0F0u;
	GameObjectType_load(BuildingType_VA) = 0x10A320u;
	GameObjectType_collect(BuildingType_VA) = 0x147480u;
	GameObjectType_version(BuildingType_VA) = 6u;
	GameObjectType_flags(BuildingType_VA) = 1u;
	size = 0x35880u;
	GameObjectFamily_types(game_object_family)[0] = BuildingType_VA;
	g_edx = edx;
	x86_call(crt_malloc, 0x0010A526u, 1, size);
	eax = g_eax;
	edx = g_edx;
	edi = eax;
	BuildingTypes = edi;
	x86_rep_stos32(edi, 0u, 0xD620u);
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
	uint32_t ebx_kept = g_ebx;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	NamedObjectPoolFindIdle(&eax_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	SceneObjectAttachByName(g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructureSwap_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSwapStructureSwap(g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSwapStructure_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectSwapStructure_StateMachine(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	BuildingStateMachineInitialize(g_ebp, ARG32(0), ARG32(2), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = BuildingBuildStagesFromModel(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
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
	g_eax = Building_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
