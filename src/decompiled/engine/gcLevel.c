/**
 *    Name:        engine/gcLevel.c
 *    Description: the engine's gcLevel class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

typedef volatile struct
{
	uint32_t bounds_max[3];
	uint32_t bounds_min[3];
} gcLevel_Create_Locals;

/* Makes the record of a level (0x1E4 bytes, a gcLevel) with the defaults a level file that lacks a part
   keeps: near_plane 3, far_plane 5000, white object_color and vertex_color, bounds_inset_b 500,
   failure_voice_set -1, and a scene box of 100000 each way (LevelCreateSceneBounds). It becomes
   gcLevelObject, and DemoPlaybackActive is cleared. Hands back the record. */
uint32_t gcLevel_Create(uint32_t level_handle)
{
	gcLevel_Create_Locals *local = NULL;
	uint32_t allocated = 0, frame = 0, gc_level = 0, object_color_ptr = 0, result_level = 0, vertex_color_ptr = 0;
	uint32_t level_handle_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (gcLevel_Create_Locals *)XBOX_PTR(frame);
	level_handle_2 = level_handle;
	x86_call(crt_calloc, 0x00026D73u, 2, 1u, 0x1E4u);
	allocated = g_eax;
	gc_level = allocated;
	gcLevel_unused_between_vectors(gc_level) = 1e+01;
	gcLevel_unused_after_gravity(gc_level) = 1e+01;
	object_color_ptr = gc_level + 0x68u;
	gcLevel_root_objects(gc_level) = 0u;
	gcLevel_unused_second_vector(gc_level)[0] = 0.0f;
	gcLevel_unused_second_vector(gc_level)[1] = 0.0f;
	gcLevel_unused_second_vector(gc_level)[2] = 0.0f;
	gcLevel_unused_first_vector(gc_level)[0] = 0.0f;
	gcLevel_unused_first_vector(gc_level)[1] = 0.0f;
	gcLevel_unused_first_vector(gc_level)[2] = 0.0f;
	gcLevel_gravity_on(gc_level) = 1u;
	gcLevel_near_plane(gc_level) = 3.0;
	gcLevel_far_plane(gc_level) = 5e+03;
	MEM32(object_color_ptr) = 0x3F800000u;
	gcLevel_object_color(gc_level)[1] = 1.0;
	gcLevel_object_color(gc_level)[2] = 1.0;
	gcLevel_object_color(gc_level)[3] = 1.0;
	ColorSetObjectColor(object_color_ptr);
	vertex_color_ptr = gc_level + 0x78u;
	MEM32(vertex_color_ptr) = 0x3F800000u;
	gcLevel_vertex_color(gc_level)[1] = 1.0;
	gcLevel_vertex_color(gc_level)[2] = 1.0;
	gcLevel_vertex_color(gc_level)[3] = 1.0;
	ColorSetVertexColor(vertex_color_ptr);
	x86_rep_stos32(gc_level + 0x90u, 0u, 0x20u);
	local->bounds_min[0] = 0xC7C35000u;
	local->bounds_min[1] = 0xC7C35000u;
	local->bounds_min[2] = 0xC7C35000u;
	local->bounds_max[0] = 0x47C35000u;
	local->bounds_max[1] = 0x47C35000u;
	local->bounds_max[2] = 0x47C35000u;
	LevelCreateSceneBounds(gc_level, frame + 0xCu, frame);
	gcLevel_bounds_inset_a(gc_level) = 0.0f;
	gcLevel_unused_after_object_types(gc_level) = 0;
	gcLevelObject = level_handle_2;
	gcLevel_bounds_inset_b(gc_level) = 5e+02;
	gcLevel_unused_after_insets(gc_level) = 1e+03;
	gcLevel_failure_voice_set(gc_level) = -1;
	result_level = gc_level;
	DemoPlaybackActive = 0u;
	g_esp = g_esp + 0x18u;
	return result_level;
}

/* Frees a level: destroys the objects of its level (gcLevel.root_objects), lets go of the object types
   it used (LevelReleaseObjectTypes) and of its file_object, clears gcLevelObject and frees the record. */
uint32_t gcLevel_Destroy(uint32_t level_object)
{
	uint32_t free_result = 0, gc_level = 0, ignored = 0, ignored_2 = 0, root_objects = 0;

	gc_level = level_object;
	root_objects = gcLevel_root_objects(gc_level);
	if (root_objects != 0u)
		GameObjectDestroy(root_objects, &ignored, &ignored_2);
	LevelReleaseObjectTypes(gc_level);
	vcObjectRelease(gcLevel_file_object(gc_level));
	gcLevelObject = 0u;
	x86_call(crt_free, 0x00026EB4u, 1, gc_level);
	free_result = g_eax;
	return free_result;
}

/* The collect callback of gcLevel: collects the level's objects (gcLevel.root_objects,
   GameObjectCollect) and its file_object, and hands back the changed bits it was given with theirs. */
uint32_t gcLevel_Collect(uint32_t level_object, uint32_t changed, uint32_t list)
{
	uint32_t all_changed_bits = 0, changed_2 = 0, changed_bits = 0, gc_level = 0, list_2 = 0;

	list_2 = list;
	gc_level = level_object;
	changed_2 = GameObjectCollect(gcLevel_root_objects(gc_level), list_2);
	changed_bits = changed | changed_2;
	all_changed_bits = vcObjectCollectChanged(gcLevel_file_object(gc_level), list_2);
	all_changed_bits |= changed_bits;
	return all_changed_bits;
}

/* Hands back the size of a gcLevel: 0x1E4 bytes. */
uint32_t gcLevel_GetSize(void)
{
	return 0x1E4u;
}

typedef volatile struct
{
	uint32_t angle_delta_x;
	uint32_t angle_delta_y;
	uint32_t angle_delta_z;
	union { uint32_t u; float f; } at_C;
	float bounds_max[3];
	float bounds_min[3];
	uint32_t at_28;
	uint8_t gap_2C[127];
	uint8_t at_AB;
} gcLevel_Load_Locals;

/* Reads a level from its file, each part by the file's version: lets go of the last level's music,
   clears the object table, the random numbers and PlayerCount, reads the level's box (the scene's trees
   are built over it) and its fog, near and far planes, colours, gravity, the object types it uses, the
   bounds insets, the failure voice set, the music names and the date; looks up the level's music
   (LevelMusic) by name, makes the level's objects (GameObjectLoad) and sets the fog and the gravity.
   Then puts the Nodes in the scene's trees, resets the stats and, outside a gameplay level
   (GameplayLevelOn 0), sets flags of the named scene object. Hands back 1. */
uint32_t gcLevel_Load(uint32_t level_handle, uint32_t file, uint32_t version, uint32_t level_record)
{
	gcLevel_Load_Locals *local = NULL;
	uint32_t bounds_inset_a_ptr = 0, bounds_inset_b_ptr = 0, chosen_music_name = 0, corner = 0, date = 0, date_ptr = 0, entries_made = 0, entry_handle = 0, failure_voice_set_ptr = 0, file_object = 0, file_version = 0, frame = 0, gc_level = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_file = 0, level_music = 0, level_object_handle = 0, music_name = 0, node_handle = 0, node_handle_2 = 0, node_vc_object = 0, object_name = 0, object_type = 0, object_type_ptr = 0, old_music = 0, root_object = 0, root_objects = 0, root_objects_2 = 0, suffix = 0, types_left = 0, unused_after_object_types_ptr = 0;
	uint32_t stack_B4 = 0, gravity_2 = 0, world_size = 0, level_record_2 = 0, version_2 = 0, file_3 = 0, level_handle_2 = 0;
	float stack_B0 = 0;
	uint32_t t1 = 0;
	float level_bounds_inset_b = 0, level_file_bounds_max = 0, level_file_bounds_max_2 = 0, level_file_bounds_max_3 = 0, level_file_bounds_min = 0, level_file_bounds_min_2 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (gcLevel_Load_Locals *)XBOX_PTR(frame);
	level_handle_2 = level_handle;
	file_3 = file;
	version_2 = version;
	level_record_2 = level_record;
	old_music = LevelMusic;
	if (old_music != 0u)
	{
		MusicRelease(old_music);
		vcObjectRelease(LevelMusic);
		LevelMusic = 0u;
		vcObjectReleaseQueued();
	}
	DemoPlaybackActive = 0u;
	PlayerCount = 0u;
	vcRandomReset();
	LevelResetObjectTable();
	file_version = version_2;
	if (file_version <= 3u)
	{
		gc_level = level_record_2;
		gcLevel_file_object(gc_level) = 0u;
		level_file = file_3;
	}
	else
	{
		level_file = file_3;
		file_object = vcObjectLoad(level_file);
		gc_level = level_record_2;
		gcLevel_file_object(gc_level) = file_object;
	}
	level_object_handle = level_handle_2;
	object_name = vcObjectGetName(level_object_handle);
	vcObjectGetOrCreateByName(object_name);
	vcFileReadU32s(level_file, gc_level + 0x58u, 4u);
	if (file_version >= 6u)
		vcFileReadU32s(level_file, gc_level + 0x68u, 4u);
	if (file_version >= 8u)
		vcFileReadU32s(level_file, gc_level + 0x78u, 4u);
	vcFileReadU32(level_file, gc_level + 0x28u);
	vcFileReadU32(level_file, gc_level + 0x2Cu);
	vcFileReadU32(level_file, gc_level + 0x30u);
	vcFileReadU32(level_file, gc_level + 0x34u);
	vcFileReadU32(level_file, gc_level + 0x38u);
	FileReadTriples(level_file, gc_level + 8u, 1u);
	FileReadTriples(level_file, gc_level + 0x18u, 1u);
	vcFileReadU32(level_file, gc_level + 0x14u);
	if (file_version != 0u)
	{
		local->angle_delta_x = 0x47C35000u;
		local->angle_delta_y = 0x47C35000u;
		local->angle_delta_z = 0x47C35000u;
		FileReadTriples(level_file, frame + 0x1Cu, 1u);
		FileReadTriples(level_file, frame + 0x10u, 1u);
		LevelCreateSceneBoundsResolved(level_object_handle, frame + 0x1Cu, frame + 0x10u);
		level_file_bounds_min = local->bounds_min[1];
		level_file_bounds_min_2 = local->bounds_min[2];
		LevelFileBoundsMin(0) = local->bounds_min[0];
		level_file_bounds_max = local->bounds_max[0];
		LevelFileBoundsMin(1) = level_file_bounds_min;
		level_file_bounds_max_2 = local->bounds_max[1];
		LevelFileBoundsMin(2) = level_file_bounds_min_2;
		level_file_bounds_max_3 = local->bounds_max[2];
		LevelFileBoundsMax(0) = level_file_bounds_max;
		LevelFileBoundsMax(1) = level_file_bounds_max_2;
		LevelFileBoundsMax(2) = level_file_bounds_max_3;
		corner = frame + 0x1Cu;
		local->at_C.f = (float)x87_round(sqrt(x87_round(x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner)) + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner))))));
		corner = frame + 0x10u;
		stack_B4 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner)) + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner)))))));
		local->at_28 = frame;
		corner = local->at_28;
		stack_B0 = (float)x87_round(sqrt(x87_round(x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner)) + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner))))));
		if (x87_float(local->at_C.u) != stack_B0 || x87_float(stack_B4) != stack_B0)
		{
			if (!(x87_float(stack_B4) > x87_float(local->at_C.u)))
				stack_B4 = local->at_C.u;
			else
			{
			}
			if (!(x87_float(stack_B4) > 1.6e+04))
				world_size = 0x467A0000u;
			else
			{
				if (x87_float(stack_B4) > 3e+04)
					stack_B4 = 0x46EA6000u;
				world_size = stack_B4;
			}
		}
		else
			world_size = 0x467A0000u;
		SceneTreesRebuild(world_size, 6u, 7u);
		if (file_version > 1u)
			vcFileReadU32(level_file, gc_level + 0x24u);
		if (file_version > 2u)
			vcFileReadU32(level_file, gc_level + 0x88u);
		if (file_version > 4u)
		{
			object_type_ptr = gc_level + 0x90u;
			types_left = 0x20u;
			do
			{
				vcFileReadU32(level_file, object_type_ptr);
				t1 = types_left;
				types_left = t1 - 1u;
				object_type_ptr += 4u;
			} while (t1 != 1u);
			file_version = version_2;
		}
		if (file_version > 6u)
			vcFileReadU32(level_file, gc_level + 0x8Cu);
	}
	unused_after_object_types_ptr = gc_level + 0x110u;
	if (file_version < 9u)
		MEM32(unused_after_object_types_ptr) = 0u;
	else
		vcFileReadU32(level_file, unused_after_object_types_ptr);
	if ((int32_t)MEM32(unused_after_object_types_ptr) < 0)
		MEM32(unused_after_object_types_ptr) = 0u;
	if (file_version >= 0xAu)
	{
		bounds_inset_a_ptr = gc_level + 0x114u;
		vcFileReadU32(level_file, bounds_inset_a_ptr);
		bounds_inset_b_ptr = gc_level + 0x118u;
		vcFileReadU32(level_file, bounds_inset_b_ptr);
		level_bounds_inset_b = MEMF(bounds_inset_b_ptr);
		file_version = version_2;
		LevelBoundsInsetA = MEMF(bounds_inset_a_ptr);
		LevelBoundsInsetB = level_bounds_inset_b;
	}
	if (file_version >= 0xCu)
		vcFileReadU32(level_file, gc_level + 0x11Cu);
	failure_voice_set_ptr = gc_level + 0x120u;
	if (file_version < 0xFu)
		MEM32(failure_voice_set_ptr) = 0xFFFFFFFFu;
	else
		vcFileReadU32(level_file, failure_voice_set_ptr);
	music_name = gc_level + 0x124u;
	MissionFailedVoiceSet = MEM32(failure_voice_set_ptr);
	MEM8(music_name) = 0u;
	LevelMusic = 0u;
	if (file_version >= 0xBu)
		vcFileReadBytes(level_file, music_name, 0x40u);
	if (file_version < 0xDu)
	{
		date_ptr = gc_level + 0x1A4u;
		x86_rep_movs32(date_ptr, 0x18F830u, 6u);
		level_file = file_3;
		file_version = version_2;
	}
	else
	{
		date = gc_level + 0x1A4u;
		vcFileReadBytes(level_file, date, 0x40u);
		if (MEM8(date) == 0u)
		{
			date_ptr = date;
			x86_rep_movs32(date_ptr, 0x18F830u, 6u);
			level_file = file_3;
			file_version = version_2;
		}
	}
	if (file_version >= 0xEu)
		vcFileReadBytes(level_file, gc_level + 0x164u, 0x40u);
	chosen_music_name = gc_level + 0x164u;
	if ((uint32_t)LevelUsesAltMusic == 0u)
		chosen_music_name = gc_level + 0x124u;
	level_music = vcObjectGet(0x1Bu, chosen_music_name);
	LevelMusic = level_music;
	if (level_music == 0u)
	{
		object_name = vcObjectGetName(level_handle_2);
		x86_call(crt_strncpy, 0x0002781Bu, 3, frame + 0x2Cu, object_name, 0x7Fu);
		local->at_AB = 0u;
		suffix = x86_call(crt_strstr, 0x00027832u, 2, frame + 0x2Cu, LevelFileSuffix_VA);
		if (suffix != 0u)
			MEM8(suffix) = 0u;
		level_music = vcObjectGet(0x1Bu, frame + 0x2Cu);
		LevelMusic = level_music;
	}
	LevelAmbientColorSet(gc_level + 0x58u);
	ColorSetObjectColor(gc_level + 0x68u);
	ColorSetVertexColor(gc_level + 0x78u);
	LevelFogOn = gcLevel_fog_on(gc_level);
	LevelFogStart = gcLevel_fog_start(gc_level);
	LevelFogEnd = gcLevel_fog_end(gc_level);
	LevelFogColor = gcLevel_fog_color(gc_level);
	LevelNearPlane = gcLevel_near_plane(gc_level);
	LevelFarPlane = gcLevel_far_plane(gc_level);
	root_objects = GameObjectLoad(level_file);
	gcLevel_root_objects(gc_level) = root_objects;
	if (root_objects != 0u)
	{
		if (root_objects != GameObjectLastHandle)
			GameObjectFromHandle(root_objects, &root_object, &ignored_2);
		else
			root_object = GameObjectLastObject;
		root_objects_2 = gcLevel_root_objects(gc_level);
		local->angle_delta_x = 0u;
		local->angle_delta_y = 0u;
		local->angle_delta_z = 0u;
		GameObjectSetPlacement(root_objects_2, frame, root_object + 0x7Cu);
	}
	if (LevelFogOn == 0u)
		RenderDeviceClearVertexShaderConstant();
	else
		FogParametersSet(LevelFogStart_BITS, LevelFogEnd_BITS, LevelFogColor);
	if (gcLevel_gravity_on(gc_level) != 0u)
		gravity_2 = 0xC2480000u;
	else
		gravity_2 = 0u;
	LevelGravitySet(gravity_2);
	LevelUseObjectTypes(gc_level);
	object_type = GameObjectFamily_types(GameObjectFamilies(11))[2];
	entries_made = GameObjectType_entries_made(object_type);
	i = 0u;
	if ((int32_t)entries_made > 0)
	{
		do
		{
			entry_handle = MEM32((GameObjectType_size(object_type) + 0x1Cu) * i + GameObjectType_entries(object_type));
			if ((int32_t)(entry_handle & 0x7F800000u) > 0 && entry_handle != 0u)
			{
				node_vc_object = NodeGetVcObject(entry_handle);
				if (node_vc_object != 0u)
					SceneObjectInsertIntoTrees(node_vc_object);
			}
			i++;
		} while ((int32_t)i < (int32_t)entries_made);
	}
	object_type = GameObjectFamily_types(GameObjectFamilies(11))[11];
	entries_made = GameObjectType_entries_made(object_type);
	i = 0u;
	if ((int32_t)entries_made > 0)
	{
		do
		{
			entry_handle = MEM32((GameObjectType_size(object_type) + 0x1Cu) * i + GameObjectType_entries(object_type));
			if ((int32_t)(entry_handle & 0x7F800000u) > 0 && entry_handle != 0u)
			{
				node_vc_object = NodeGetVcObject(entry_handle);
				if (node_vc_object != 0u)
					vcObjectReleaseLater(node_vc_object, 1u);
			}
			i++;
		} while ((int32_t)i < (int32_t)entries_made);
	}
	LevelStatsReset();
	StatsSetValue(0x41u, 0u, 0u);
	StatsSetValue(0x42u, 0u, 0u);
	if ((uint32_t)GameplayLevelOn == 0u)
	{
		node_handle = NodeFindByName(OpeningCameraName_VA);
		node_handle_2 = node_handle;
		if (node_handle_2 != 0u)
		{
			NodeSetVisible(gc_level, node_handle_2, 0u);
			NodeSetCollidable(node_handle_2, 0u, &ignored, &ignored_3);
		}
	}
	g_esp = g_esp + 0xACu;
	return 1u;
}

typedef volatile struct
{
	uint32_t class_desc_type;
	uint8_t gap_4[32];
	uint32_t class_desc_file_tag;
	uint32_t class_desc_version;
	uint8_t gap_2C[4];
	uint32_t class_desc_flags;
	uint32_t class_desc_create;
	uint32_t class_desc_destroy;
	uint32_t class_desc_collect;
	uint32_t class_desc_load;
	uint8_t gap_44[8];
	uint32_t class_desc_copy;
	uint32_t class_desc_in_use;
	uint32_t class_desc_get_size;
} gcLevel_Register_Locals;

/* Registers the gcLevel class (class 0x20, files "lvl", newest version 15) with its callbacks, and makes
   the six volume objects (vcObject class 0x1A) that LevelBoundsFaces keeps for the faces of a level's
   box. */
void gcLevel_Register(void)
{
	gcLevel_Register_Locals *local = NULL;
	uint32_t class_desc = 0, frame = 0, level_bounds_face_entry = 0, object_handle = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (gcLevel_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x17u);
	class_desc = frame;
	local->class_desc_flags = 9u;
	local->class_desc_collect = gcLevel_Collect_VA;
	local->class_desc_get_size = gcLevel_GetSize_VA;
	local->class_desc_create = gcLevel_Create_VA;
	local->class_desc_copy = vcDefault_ReturnZero_VA;
	local->class_desc_destroy = gcLevel_Destroy_VA;
	local->class_desc_load = gcLevel_Load_VA;
	local->class_desc_in_use = vcDefault_ReturnZero_VA;
	local->class_desc_type = 0x20u;
	x86_rep_movs8(frame + 4u, gcLevelClassName_VA, 8u);
	local->class_desc_file_tag = 0x6C766Cu;
	local->class_desc_version = 0xFu;
	vcRegisterClass(class_desc, 4u);
	level_bounds_face_entry = LevelBoundsFaces_VA;
	do
	{
		object_handle = vcObjectCreate(0x1Au);
		MEM32(level_bounds_face_entry) = object_handle;
		level_bounds_face_entry += 4u;
	} while ((int32_t)level_bounds_face_entry < 0x1E64E8);
	g_esp = g_esp + 0x5Cu;
}

void gcLevel_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcLevel_Create(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcLevel_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcLevel_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcLevel_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcLevel_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcLevel_GetSize_entry(void)
{
	g_eax = gcLevel_GetSize();
	g_esp += 4u;
}

void gcLevel_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcLevel_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcLevel_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	gcLevel_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
