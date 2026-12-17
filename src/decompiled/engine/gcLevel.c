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
	uint32_t at_0[3];
	uint32_t at_C[3];
} gcLevel_Create_Locals;

/* Makes the record of a level (0x1E4 bytes, a gcLevel) with the defaults a level file that lacks a part
   keeps: near_plane 3, far_plane 5000, white object_color and vertex_color, bounds_inset_b 500,
   failure_voice_set -1, and a scene box of 100000 each way (LevelCreateSceneBounds). It becomes
   gcLevelObject, and DemoPlaybackActive is cleared. Hands back the record. */
uint32_t gcLevel_Create(uint32_t edx, uint32_t level_handle)
{
	gcLevel_Create_Locals *local = NULL;
	uint32_t allocated = 0, frame = 0, gc_level = 0, object_color_ptr = 0, result_level = 0, vertex_color_ptr = 0;
	uint32_t level_handle_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (gcLevel_Create_Locals *)XBOX_PTR(frame);
	level_handle_2 = level_handle;
	g_edx = edx;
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
	local->at_C[0] = 0xC7C35000u;
	local->at_C[1] = 0xC7C35000u;
	local->at_C[2] = 0xC7C35000u;
	local->at_0[0] = 0x47C35000u;
	local->at_0[1] = 0x47C35000u;
	local->at_0[2] = 0x47C35000u;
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
uint32_t gcLevel_Destroy(uint32_t edx, uint32_t level_object)
{
	uint32_t free_result = 0, gc_level = 0, ignored = 0, ignored_2 = 0, root_objects = 0;

	gc_level = level_object;
	root_objects = gcLevel_root_objects(gc_level);
	if (root_objects != 0u)
		GameObjectDestroy(root_objects, &ignored, &ignored_2, &edx);
	edx = LevelReleaseObjectTypes(gc_level, edx);
	vcObjectRelease(gcLevel_file_object(gc_level));
	gcLevelObject = 0u;
	g_edx = edx;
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
	uint32_t at_0[3];
	union { uint32_t u; float f; } at_C;
	float at_10[3];
	float at_1C[3];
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
uint32_t gcLevel_Load(uint32_t edx, uint32_t level_handle, uint32_t file, uint32_t version, uint32_t level_record)
{
	gcLevel_Load_Locals *local = NULL;
	uint32_t bounds_inset_a_ptr = 0, bounds_inset_b_ptr = 0, chosen_music_name = 0, corner = 0, date = 0, date_ptr = 0, entries_made = 0, entry_handle = 0, esi = 0, failure_voice_set_ptr = 0, file_object = 0, file_version = 0, frame = 0, gc_level = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, level_file = 0, level_music = 0, level_object_handle = 0, music_name = 0, node_handle = 0, node_handle_2 = 0, node_vc_object = 0, object_name = 0, object_type = 0, object_type_ptr = 0, old_music = 0, root_object = 0, root_objects = 0, root_objects_2 = 0, suffix = 0, types_left = 0, unused_after_object_types_ptr = 0;
	uint32_t stack_B4 = 0, gravity_2 = 0, world_size = 0, level_record_2 = 0, version_2 = 0, file_3 = 0, level_handle_2 = 0;
	float stack_B0 = 0;
	uint32_t t4 = 0, t5 = 0;
	float level = 0, level_file_bounds_max = 0, level_file_bounds_max_2 = 0, level_file_bounds_min = 0, level_file_bounds_min_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (gcLevel_Load_Locals *)XBOX_PTR(frame);
	level_handle_2 = level_handle;
	file_3 = file;
	version_2 = version;
	level_record_2 = level_record;
	old_music = LevelMusic;
	esi = 0u;
	if (old_music != 0u)
	{
		MusicRelease(old_music, &ignored, &edx);
		vcObjectRelease(LevelMusic);
		LevelMusic = esi;
		vcObjectReleaseQueued();
	}
	DemoPlaybackActive = esi;
	PlayerCount = esi;
	vcRandomReset();
	LevelResetObjectTable();
	file_version = version_2;
	if (file_version <= 3u)
	{
		gc_level = level_record_2;
		gcLevel_file_object(gc_level) = esi;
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
	FileReadTriples(level_file, gc_level + 8u, 1u, &ignored, &ignored_3);
	FileReadTriples(level_file, gc_level + 0x18u, 1u, &ignored, &ignored_3);
	vcFileReadU32(level_file, gc_level + 0x14u);
	if (file_version != 0u)
	{
		local->at_0[0] = 0x47C35000u;
		local->at_0[1] = 0x47C35000u;
		local->at_0[2] = 0x47C35000u;
		FileReadTriples(level_file, frame + 0x1Cu, 1u, &ignored, &ignored_3);
		FileReadTriples(level_file, frame + 0x10u, 1u, &ignored, &ignored_3);
		LevelCreateSceneBoundsResolved(level_object_handle, frame + 0x1Cu, frame + 0x10u);
		level_file_bounds_min = local->at_1C[1];
		level_file_bounds_min_2 = local->at_1C[2];
		LevelFileBoundsMin(0) = local->at_1C[0];
		level_file_bounds_max = local->at_10[0];
		LevelFileBoundsMin(1) = level_file_bounds_min;
		level = local->at_10[1];
		LevelFileBoundsMin(2) = level_file_bounds_min_2;
		level_file_bounds_max_2 = local->at_10[2];
		LevelFileBoundsMax(0) = level_file_bounds_max;
		LevelFileBoundsMax(1) = level;
		LevelFileBoundsMax(2) = level_file_bounds_max_2;
		corner = frame + 0x1Cu;
		t1 = x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner));
		local->at_C.f = (float)x87_round(sqrt(x87_round(t1 + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner))))));
		corner = frame + 0x10u;
		t2 = x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner));
		stack_B4 = float_to_bits((float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner)))))));
		local->at_28 = frame;
		corner = local->at_28;
		t3 = x87_round((double)Vector3_z(corner) * (double)Vector3_z(corner));
		stack_B0 = (float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round((double)Vector3_y(corner) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(corner) * (double)Vector3_x(corner))))));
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
				t4 = types_left;
				types_left = t4 - 1u;
				object_type_ptr += 4u;
			} while (t4 != 1u);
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
		level = MEMF(bounds_inset_b_ptr);
		file_version = version_2;
		LevelBoundsInsetA = MEMF(bounds_inset_a_ptr);
		LevelBoundsInsetB = level;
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
	t5 = LevelUsesAltMusic;
	chosen_music_name = gc_level + 0x164u;
	if (t5 == 0u)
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
	GameObjectLoad(level_file, &root_objects, &ignored_3);
	gcLevel_root_objects(gc_level) = root_objects;
	if (root_objects != 0u)
	{
		if (root_objects != GameObjectLastHandle)
			GameObjectFromHandle(root_objects, &root_object, &ignored_2, &ignored_3);
		else
			root_object = GameObjectLastObject;
		root_objects_2 = gcLevel_root_objects(gc_level);
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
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
			NodeSetCollidable(node_handle_2, 0u, &ignored, &ignored_4);
		}
	}
	g_esp = g_esp + 0xACu;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_chars;
	uint32_t name_chars_4;
	uint8_t gap_C[24];
	uint32_t at_24[2];
	uint8_t gap_2C[4];
	uint32_t at_30[5];
	uint8_t gap_44[8];
	uint32_t at_4C[3];
} gcLevel_Register_Locals;

/* Registers the gcLevel class (class 0x20, files "lvl", newest version 15) with its callbacks, and makes
   the six volume objects (vcObject class 0x1A) that LevelBoundsFaces keeps for the faces of a level's
   box. */
void gcLevel_Register(void)
{
	gcLevel_Register_Locals *local = NULL;
	uint32_t class_desc = 0, frame = 0, level_bounds_face_entry = 0, name_chars = 0, name_chars_4 = 0, object_handle = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (gcLevel_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_chars = MEM32(gcLevelClassName_VA);
	name_chars_4 = MEM32(gcLevelClassName_VA + 0x4u);
	class_desc = frame;
	local->at_30[0] = 9u;
	local->at_30[3] = gcLevel_Collect_VA;
	local->at_4C[2] = gcLevel_GetSize_VA;
	local->at_30[1] = gcLevel_Create_VA;
	local->at_4C[0] = vcDefault_ReturnZero_VA;
	local->at_30[2] = gcLevel_Destroy_VA;
	local->at_30[4] = gcLevel_Load_VA;
	local->at_4C[1] = vcDefault_ReturnZero_VA;
	local->at_0 = 0x20u;
	local->name_chars = name_chars;
	local->name_chars_4 = name_chars_4;
	local->at_24[0] = 0x6C766Cu;
	local->at_24[1] = 0xFu;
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
	g_eax = gcLevel_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcLevel_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcLevel_Destroy(g_edx, ARG32(1));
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
	g_eax = gcLevel_Load(g_edx, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
