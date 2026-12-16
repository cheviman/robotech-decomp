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
	uint32_t eax = 0, esi = 0, frame = 0;
	uint32_t level_handle_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (gcLevel_Create_Locals *)XBOX_PTR(frame);
	level_handle_2 = level_handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00026D73u, 2, 1u, 0x1E4u);
	eax = g_eax;
	esi = eax;
	MEM32(esi + 0x14u) = 0x41200000u;
	MEM32(esi + 0x8Cu) = 0x41200000u;
	eax = esi + 0x68u;
	MEM32(esi) = 0u;
	MEM32(esi + 0x18u) = 0u;
	MEM32(esi + 0x1Cu) = 0u;
	MEM32(esi + 0x20u) = 0u;
	MEM32(esi + 8u) = 0u;
	MEM32(esi + 0xCu) = 0u;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x88u) = 1u;
	MEM32(esi + 0x34u) = 0x40400000u;
	MEM32(esi + 0x38u) = 0x459C4000u;
	MEM32(eax) = 0x3F800000u;
	MEM32(esi + 0x6Cu) = 0x3F800000u;
	MEM32(esi + 0x70u) = 0x3F800000u;
	MEM32(esi + 0x74u) = 0x3F800000u;
	ColorSetObjectColor(eax);
	eax = esi + 0x78u;
	MEM32(eax) = 0x3F800000u;
	MEM32(esi + 0x7Cu) = 0x3F800000u;
	MEM32(esi + 0x80u) = 0x3F800000u;
	MEM32(esi + 0x84u) = 0x3F800000u;
	ColorSetVertexColor(eax);
	x86_rep_stos32(esi + 0x90u, 0u, 0x20u);
	local->at_C[0] = 0xC7C35000u;
	local->at_C[1] = 0xC7C35000u;
	local->at_C[2] = 0xC7C35000u;
	local->at_0[0] = 0x47C35000u;
	local->at_0[1] = 0x47C35000u;
	local->at_0[2] = 0x47C35000u;
	LevelCreateSceneBounds(esi, frame + 0xCu, frame);
	MEM32(esi + 0x114u) = 0u;
	MEM32(esi + 0x110u) = 0u;
	gcLevelObject = level_handle_2;
	MEM32(esi + 0x118u) = 0x43FA0000u;
	MEM32(esi + 0x11Cu) = 0x447A0000u;
	MEM32(esi + 0x120u) = 0xFFFFFFFFu;
	DemoPlaybackActive = 0u;
	g_esp = g_esp + 0x18u;
	return esi;
}

/* Frees a level: destroys the objects of its level (gcLevel.root_objects), lets go of the object types
   it used (LevelReleaseObjectTypes) and of its file_object, clears gcLevelObject and frees the record. */
uint32_t gcLevel_Destroy(uint32_t edx, uint32_t level_object)
{
	uint32_t eax = 0, gc_level = 0, ignored = 0, ignored_2 = 0, root_objects = 0;

	gc_level = level_object;
	root_objects = gcLevel_root_objects(gc_level);
	if (root_objects != 0u)
		GameObjectDestroy(root_objects, &ignored, &ignored_2, &edx);
	edx = LevelReleaseObjectTypes(gc_level, edx);
	vcObjectRelease(gcLevel_file_object(gc_level));
	gcLevelObject = 0u;
	g_edx = edx;
	x86_call(crt_free, 0x00026EB4u, 1, gc_level);
	eax = g_eax;
	return eax;
}

/* The collect callback of gcLevel: collects the level's objects (gcLevel.root_objects,
   GameObjectCollect) and its file_object, and hands back the changed bits it was given with theirs. */
uint32_t gcLevel_Collect(uint32_t level_object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebx = 0, gc_level = 0, list_2 = 0;

	list_2 = list;
	gc_level = level_object;
	changed_2 = GameObjectCollect(gcLevel_root_objects(gc_level), list_2);
	ebx = changed | changed_2;
	eax = vcObjectCollectChanged(gcLevel_file_object(gc_level), list_2);
	eax |= ebx;
	return eax;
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
	uint32_t bounds_inset_a_ptr = 0, bounds_inset_b_ptr = 0, date = 0, eax = 0, ebx = 0, edi = 0, esi = 0, failure_voice_set_ptr = 0, file_object = 0, frame = 0, gc_level = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, level_music = 0, music_name = 0, node_handle = 0, node_handle_2 = 0, node_vc_object = 0, object_name = 0, root_objects = 0, root_objects_2 = 0, unused_after_object_types_ptr = 0;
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
	eax = LevelMusic;
	esi = 0u;
	if (eax != 0u)
	{
		MusicRelease(eax, &ignored, &edx);
		vcObjectRelease(LevelMusic);
		LevelMusic = esi;
		vcObjectReleaseQueued();
	}
	DemoPlaybackActive = esi;
	PlayerCount = esi;
	vcRandomReset();
	LevelResetObjectTable();
	edi = version_2;
	if (edi <= 3u)
	{
		gc_level = level_record_2;
		gcLevel_file_object(gc_level) = esi;
		esi = file_3;
	}
	else
	{
		esi = file_3;
		file_object = vcObjectLoad(esi);
		gc_level = level_record_2;
		gcLevel_file_object(gc_level) = file_object;
	}
	ebx = level_handle_2;
	object_name = vcObjectGetName(ebx);
	vcObjectGetOrCreateByName(object_name);
	vcFileReadU32s(esi, gc_level + 0x58u, 4u);
	if (edi >= 6u)
		vcFileReadU32s(esi, gc_level + 0x68u, 4u);
	if (edi >= 8u)
		vcFileReadU32s(esi, gc_level + 0x78u, 4u);
	vcFileReadU32(esi, gc_level + 0x28u);
	vcFileReadU32(esi, gc_level + 0x2Cu);
	vcFileReadU32(esi, gc_level + 0x30u);
	vcFileReadU32(esi, gc_level + 0x34u);
	vcFileReadU32(esi, gc_level + 0x38u);
	FileReadTriples(esi, gc_level + 8u, 1u, &ignored, &ignored_3);
	FileReadTriples(esi, gc_level + 0x18u, 1u, &ignored, &ignored_3);
	vcFileReadU32(esi, gc_level + 0x14u);
	if (edi != 0u)
	{
		local->at_0[0] = 0x47C35000u;
		local->at_0[1] = 0x47C35000u;
		local->at_0[2] = 0x47C35000u;
		FileReadTriples(esi, frame + 0x1Cu, 1u, &ignored, &ignored_3);
		FileReadTriples(esi, frame + 0x10u, 1u, &ignored, &ignored_3);
		LevelCreateSceneBoundsResolved(ebx, frame + 0x1Cu, frame + 0x10u);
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
		ebx = frame + 0x1Cu;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		local->at_C.f = (float)x87_round(sqrt(x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
		ebx = frame + 0x10u;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		stack_B4 = float_to_bits((float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
		local->at_28 = frame;
		ebx = local->at_28;
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		stack_B0 = (float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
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
		if (edi > 1u)
			vcFileReadU32(esi, gc_level + 0x24u);
		if (edi > 2u)
			vcFileReadU32(esi, gc_level + 0x88u);
		if (edi > 4u)
		{
			ebx = gc_level + 0x90u;
			edi = 0x20u;
			do
			{
				vcFileReadU32(esi, ebx);
				t4 = edi;
				edi = t4 - 1u;
				ebx += 4u;
			} while (t4 != 1u);
			edi = version_2;
		}
		if (edi > 6u)
			vcFileReadU32(esi, gc_level + 0x8Cu);
	}
	unused_after_object_types_ptr = gc_level + 0x110u;
	if (edi < 9u)
		MEM32(unused_after_object_types_ptr) = 0u;
	else
		vcFileReadU32(esi, unused_after_object_types_ptr);
	if ((int32_t)MEM32(unused_after_object_types_ptr) < 0)
		MEM32(unused_after_object_types_ptr) = 0u;
	if (edi >= 0xAu)
	{
		bounds_inset_a_ptr = gc_level + 0x114u;
		vcFileReadU32(esi, bounds_inset_a_ptr);
		bounds_inset_b_ptr = gc_level + 0x118u;
		vcFileReadU32(esi, bounds_inset_b_ptr);
		level = MEMF(bounds_inset_b_ptr);
		edi = version_2;
		LevelBoundsInsetA = MEMF(bounds_inset_a_ptr);
		LevelBoundsInsetB = level;
	}
	if (edi >= 0xCu)
		vcFileReadU32(esi, gc_level + 0x11Cu);
	failure_voice_set_ptr = gc_level + 0x120u;
	if (edi < 0xFu)
		MEM32(failure_voice_set_ptr) = 0xFFFFFFFFu;
	else
		vcFileReadU32(esi, failure_voice_set_ptr);
	music_name = gc_level + 0x124u;
	MissionFailedVoiceSet = MEM32(failure_voice_set_ptr);
	MEM8(music_name) = 0u;
	LevelMusic = 0u;
	if (edi >= 0xBu)
		vcFileReadBytes(esi, music_name, 0x40u);
	if (edi < 0xDu)
	{
		edi = gc_level + 0x1A4u;
		x86_rep_movs32(edi, 0x18F830u, 6u);
		esi = file_3;
		edi = version_2;
	}
	else
	{
		date = gc_level + 0x1A4u;
		vcFileReadBytes(esi, date, 0x40u);
		if (MEM8(date) == 0u)
		{
			edi = date;
			x86_rep_movs32(edi, 0x18F830u, 6u);
			esi = file_3;
			edi = version_2;
		}
	}
	if (edi >= 0xEu)
		vcFileReadBytes(esi, gc_level + 0x164u, 0x40u);
	t5 = LevelUsesAltMusic;
	eax = gc_level + 0x164u;
	if (t5 == 0u)
		eax = gc_level + 0x124u;
	level_music = vcObjectGet(0x1Bu, eax);
	LevelMusic = level_music;
	if (level_music == 0u)
	{
		object_name = vcObjectGetName(level_handle_2);
		x86_call(crt_strncpy, 0x0002781Bu, 3, frame + 0x2Cu, object_name, 0x7Fu);
		local->at_AB = 0u;
		eax = x86_call(crt_strstr, 0x00027832u, 2, frame + 0x2Cu, LevelFileSuffix_VA);
		if (eax != 0u)
			MEM8(eax) = 0u;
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
	GameObjectLoad(esi, &root_objects, &ignored_3);
	gcLevel_root_objects(gc_level) = root_objects;
	if (root_objects != 0u)
	{
		if (root_objects != GameObjectLastHandle)
			GameObjectFromHandle(root_objects, &eax, &ignored_2, &ignored_3);
		else
			eax = GameObjectLastObject;
		root_objects_2 = gcLevel_root_objects(gc_level);
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
		GameObjectSetPlacement(root_objects_2, frame, eax + 0x7Cu);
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
	esi = GameObjectFamily_types(GameObjectFamilies(11))[2];
	ebx = MEM32(esi + 0x28u);
	i = 0u;
	if ((int32_t)ebx > 0)
	{
		do
		{
			eax = MEM32((MEM32(esi) + 0x1Cu) * i + MEM32(esi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0 && eax != 0u)
			{
				node_vc_object = NodeGetVcObject(eax);
				if (node_vc_object != 0u)
					SceneObjectInsertIntoTrees(node_vc_object);
			}
			i++;
		} while ((int32_t)i < (int32_t)ebx);
	}
	esi = GameObjectFamily_types(GameObjectFamilies(11))[11];
	ebx = MEM32(esi + 0x28u);
	i = 0u;
	if ((int32_t)ebx > 0)
	{
		do
		{
			eax = MEM32((MEM32(esi) + 0x1Cu) * i + MEM32(esi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0 && eax != 0u)
			{
				node_vc_object = NodeGetVcObject(eax);
				if (node_vc_object != 0u)
					vcObjectReleaseLater(node_vc_object, 1u);
			}
			i++;
		} while ((int32_t)i < (int32_t)ebx);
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
	uint32_t at_0[3];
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
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, level_bounds_face_entry = 0, object_handle = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (gcLevel_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(gcLevelClassName_VA);
	ecx = MEM32(gcLevelClassName_VA + 0x4u);
	edx = frame;
	local->at_30[0] = 9u;
	local->at_30[3] = gcLevel_Collect_VA;
	local->at_4C[2] = gcLevel_GetSize_VA;
	local->at_30[1] = gcLevel_Create_VA;
	local->at_4C[0] = vcDefault_ReturnZero_VA;
	local->at_30[2] = gcLevel_Destroy_VA;
	local->at_30[4] = gcLevel_Load_VA;
	local->at_4C[1] = vcDefault_ReturnZero_VA;
	local->at_0[0] = 0x20u;
	local->at_0[1] = eax;
	local->at_0[2] = ecx;
	local->at_24[0] = 0x6C766Cu;
	local->at_24[1] = 0xFu;
	vcRegisterClass(edx, 4u);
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
