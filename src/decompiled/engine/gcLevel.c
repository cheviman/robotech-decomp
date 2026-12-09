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

/* Makes the record of a level (0x1E4 bytes, a gcLevel) with the defaults a level file that lacks a part
   keeps: near_plane 3, far_plane 5000, white object_color and vertex_color, bounds_inset_b 500,
   failure_voice_set -1, and a scene box of 100000 each way (LevelCreateSceneBounds). It becomes
   gcLevelObject, and DemoPlaybackActive is cleared. Hands back the record. */
uint32_t gcLevel_Create(uint32_t edx, uint32_t level_handle)
{
	uint32_t bounds_max = 0, bounds_min = 0, color = 0, count = 0, eax = 0, esi = 0, ignored = 0, level_object = 0, size = 0;
	uint32_t saved_level_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_level_handle = level_handle;
	size = 0x1E4u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00026D73u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	MEM32(esi + 0x14u) = 0x41200000u;
	MEM32(esi + 0x8Cu) = 0x41200000u;
	eax = esi + 0x68u;
	color = eax;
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
	ColorSetObjectColor(color);
	eax = esi + 0x78u;
	color = eax;
	MEM32(eax) = 0x3F800000u;
	MEM32(esi + 0x7Cu) = 0x3F800000u;
	MEM32(esi + 0x80u) = 0x3F800000u;
	MEM32(esi + 0x84u) = 0x3F800000u;
	ColorSetVertexColor(color);
	x86_rep_stos32(esi + 0x90u, 0u, 0x20u);
	bounds_max = g_esp;
	bounds_min = g_esp + 0xCu;
	level_object = esi;
	MEM32(g_esp + 0xCu) = 0xC7C35000u;
	MEM32(g_esp + 0x10u) = 0xC7C35000u;
	MEM32(g_esp + 0x14u) = 0xC7C35000u;
	MEM32(g_esp) = 0x47C35000u;
	MEM32(g_esp + 4u) = 0x47C35000u;
	MEM32(g_esp + 8u) = 0x47C35000u;
	LevelCreateSceneBounds(level_object, bounds_min, bounds_max);
	MEM32(esi + 0x114u) = 0u;
	MEM32(esi + 0x110u) = 0u;
	gcLevelObject = saved_level_handle;
	MEM32(esi + 0x118u) = 0x43FA0000u;
	MEM32(esi + 0x11Cu) = 0x447A0000u;
	MEM32(esi + 0x120u) = 0xFFFFFFFFu;
	eax = esi;
	DemoPlaybackActive = 0u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Frees a level: destroys the objects of its level (gcLevel.root_objects), lets go of the object types
   it used (LevelReleaseObjectTypes) and of its file_object, clears gcLevelObject and frees the record. */
uint32_t gcLevel_Destroy(uint32_t edx, uint32_t level_object)
{
	uint32_t eax = 0, file_object = 0, gc_level = 0, gc_level_2 = 0, gc_level_3 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, root_objects = 0;

	gc_level = level_object;
	root_objects = gcLevel_root_objects(gc_level);
	if (root_objects != 0u)
	{
		node_handle = root_objects;
		GameObjectDestroy(node_handle, &ignored, &ignored_2, &edx);
	}
	gc_level_2 = gc_level;
	edx = LevelReleaseObjectTypes(gc_level_2, edx);
	file_object = gcLevel_file_object(gc_level);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x00026EA4u, 1, file_object);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	gc_level_3 = gc_level;
	gcLevelObject = 0u;
	g_edx = edx;
	x86_call(crt_free, 0x00026EB4u, 1, gc_level_3);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The collect callback of gcLevel: collects the level's objects (gcLevel.root_objects,
   GameObjectCollect) and its file_object, and hands back the changed bits it was given with theirs. */
uint32_t gcLevel_Collect(uint32_t level_object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, file_object = 0, gc_level = 0, list_2 = 0, list_3 = 0, root_objects = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	list_2 = list;
	gc_level = level_object;
	list_3 = list_2;
	root_objects = gcLevel_root_objects(gc_level);
	eax = GameObjectCollect(root_objects, list_3);
	list_3 = list_2;
	file_object = gcLevel_file_object(gc_level);
	ebx = saved_changed | eax;
	eax = x86_call(vcObjectCollectChanged_entry, 0x00026EE4u, 2, file_object, list_3);
	eax |= ebx;
	return eax;
}

/* Hands back the size of a gcLevel: 0x1E4 bytes. */
uint32_t gcLevel_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x1E4u;
	return eax;
}

/* Reads a level from its file, each part by the file's version: lets go of the last level's music,
   clears the object table, the random numbers and PlayerCount, reads the level's box (the scene's trees
   are built over it) and its fog, near and far planes, colours, gravity, the object types it uses, the
   bounds insets, the failure voice set, the music names and the date; looks up the level's music
   (LevelMusic) by name, makes the level's objects (GameObjectLoad) and sets the fog and the gravity.
   Then puts the Nodes in the scene's trees, resets the stats and, outside a gameplay level
   (GameplayLevelOn 0), sets flags of the named scene object. Hands back 1. */
uint32_t gcLevel_Load(uint32_t edx, uint32_t edi, uint32_t level_handle, uint32_t file, uint32_t version, uint32_t level_record)
{
	uint32_t angle_delta = 0, bounds_levels = 0, bounds_max = 0, bounds_min = 0, buffer = 0, bytes = 0, check = 0, collidable = 0, color = 0, color_2 = 0, count = 0, destination = 0, eax = 0, ebx = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi = 0, file_2 = 0, fog_end = 0, fog_start = 0, gc_level = 0, gc_level_2 = 0, gravity = 0, handle = 0, hit_levels = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, name = 0, name_2 = 0, object_handle = 0, position = 0, root_handle = 0, root_objects = 0, source = 0, stat_index = 0, string = 0, substring = 0, sum = 0, to = 0, type = 0, visible = 0, world_size = 0;
	uint32_t stack_B0 = 0, stack_B4 = 0, stack_C8 = 0, stack_CC = 0, stack_D0 = 0, saved_level_record = 0, saved_version = 0, saved_file = 0, saved_level_handle = 0;
	uint32_t t4 = 0, t5 = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xACu;
	saved_level_handle = level_handle;
	saved_file = file;
	saved_version = version;
	saved_level_record = level_record;
	eax = LevelMusic;
	esi = 0u;
	if (eax != 0u)
	{
		handle = eax;
		MusicRelease(handle, &ignored, &edx, &edi);
		handle = LevelMusic;
		x86_call(vcObjectRelease_entry, 0x000273D3u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		LevelMusic = esi;
		x86_call(vcObjectReleaseQueued_entry, 0x000273E1u, 0);
		ignored_3 = g_edx;
	}
	DemoPlaybackActive = esi;
	PlayerCount = esi;
	x86_call(vcRandomReset_entry, 0x000273F5u, 0);
	LevelResetObjectTable();
	edi_2 = saved_version;
	if (edi_2 <= 3u)
	{
		gc_level_2 = saved_level_record;
		gcLevel_file_object(gc_level_2) = esi;
		esi = saved_file;
	}
	else
	{
		esi = saved_file;
		file_2 = esi;
		eax = x86_call(vcObjectLoad_entry, 0x00027413u, 1, file_2);
		gc_level_2 = saved_level_record;
		gcLevel_file_object(gc_level_2) = eax;
	}
	ebx = saved_level_handle;
	handle = ebx;
	eax = x86_call(vcObjectGetName_entry, 0x00027440u, 1, handle);
	name = eax;
	vcObjectGetOrCreateByName(name);
	count = 4u;
	to = gc_level_2 + 0x58u;
	file_2 = esi;
	x86_call(vcFileReadU32s_entry, 0x00027452u, 3, file_2, to, count);
	ignored = g_eax;
	ignored_3 = g_edx;
	if (edi_2 >= 6u)
	{
		count = 4u;
		to = gc_level_2 + 0x68u;
		file_2 = esi;
		x86_call(vcFileReadU32s_entry, 0x00027466u, 3, file_2, to, count);
		ignored = g_eax;
		ignored_3 = g_edx;
	}
	if (edi_2 >= 8u)
	{
		count = 4u;
		to = gc_level_2 + 0x78u;
		file_2 = esi;
		x86_call(vcFileReadU32s_entry, 0x0002747Au, 3, file_2, to, count);
		ignored = g_eax;
		ignored_3 = g_edx;
	}
	to = gc_level_2 + 0x28u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x00027487u, 2, file_2, to);
	ignored_3 = g_edx;
	to = gc_level_2 + 0x2Cu;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x00027491u, 2, file_2, to);
	ignored_3 = g_edx;
	to = gc_level_2 + 0x30u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0002749Bu, 2, file_2, to);
	ignored_3 = g_edx;
	to = gc_level_2 + 0x34u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x000274A5u, 2, file_2, to);
	ignored_3 = g_edx;
	to = gc_level_2 + 0x38u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x000274AFu, 2, file_2, to);
	ignored_3 = g_edx;
	count = 1u;
	buffer = gc_level_2 + 8u;
	file_2 = esi;
	FileReadTriples(file_2, buffer, count, &ignored, &ignored_3);
	count = 1u;
	buffer = gc_level_2 + 0x18u;
	file_2 = esi;
	FileReadTriples(file_2, buffer, count, &ignored, &ignored_3);
	to = gc_level_2 + 0x14u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x000274D4u, 2, file_2, to);
	edx_2 = g_edx;
	if (edi_2 != 0u)
	{
		count = 1u;
		buffer = g_esp + 0x1Cu;
		file_2 = esi;
		MEM32(g_esp) = 0x47C35000u;
		MEM32(g_esp + 4u) = 0x47C35000u;
		MEM32(g_esp + 8u) = 0x47C35000u;
		FileReadTriples(file_2, buffer, count, &ignored, &ignored_3);
		count = 1u;
		buffer = g_esp + 0x10u;
		file_2 = esi;
		FileReadTriples(file_2, buffer, count, &ignored, &ignored_3);
		bounds_max = g_esp + 0x10u;
		bounds_min = g_esp + 0x1Cu;
		level_handle = ebx;
		LevelCreateSceneBoundsResolved(level_handle, bounds_min, bounds_max);
		edx_2 = MEM32(g_esp + 0x20u);
		eax = MEM32(g_esp + 0x24u);
		LevelFileBoundsMin_BITS(0) = MEM32(g_esp + 0x1Cu);
		ecx = MEM32(g_esp + 0x10u);
		LevelFileBoundsMin_BITS(1) = edx_2;
		edx_2 = MEM32(g_esp + 0x14u);
		LevelFileBoundsMin_BITS(2) = eax;
		eax = MEM32(g_esp + 0x18u);
		LevelFileBoundsMax_BITS(0) = ecx;
		LevelFileBoundsMax_BITS(1) = edx_2;
		LevelFileBoundsMax_BITS(2) = eax;
		stack_B0 = g_esp + 0x1Cu;
		ebx = stack_B0;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		MEMF(g_esp + 0xCu) = (float)x87_round(sqrt(x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
		stack_B0 = g_esp + 0x10u;
		ebx = stack_B0;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		stack_B4 = float_to_bits((float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
		MEM32(g_esp + 0x28u) = g_esp;
		ebx = MEM32(g_esp + 0x28u);
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		stack_B0 = float_to_bits((float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
		if (FLOAT_AT(g_esp + 0xCu) != x87_float(stack_B0) || x87_float(stack_B4) != x87_float(stack_B0))
		{
			if (!(x87_float(stack_B4) > FLOAT_AT(g_esp + 0xCu)))
				stack_B4 = MEM32(g_esp + 0xCu);
			else
			{
			}
			if (!(x87_float(stack_B4) > 1.6e+04))
			{
				stack_C8 = 7u;
				stack_CC = 6u;
				stack_D0 = 0x467A0000u;
			}
			else
			{
				if (x87_float(stack_B4) > 3e+04)
					stack_B4 = 0x46EA6000u;
				stack_C8 = 7u;
				stack_CC = 6u;
				stack_D0 = stack_B4;
			}
		}
		else
		{
			stack_C8 = 7u;
			stack_CC = 6u;
			stack_D0 = 0x467A0000u;
		}
		world_size = stack_D0;
		bounds_levels = stack_CC;
		hit_levels = stack_C8;
		SceneTreesRebuild(world_size, bounds_levels, hit_levels);
		if (edi_2 > 1u)
		{
			to = gc_level_2 + 0x24u;
			file_2 = esi;
			x86_call(vcFileReadU32_entry, 0x0002766Au, 2, file_2, to);
			edx_2 = g_edx;
		}
		if (edi_2 > 2u)
		{
			to = gc_level_2 + 0x88u;
			file_2 = esi;
			x86_call(vcFileReadU32_entry, 0x0002767Fu, 2, file_2, to);
			edx_2 = g_edx;
		}
		if (edi_2 > 4u)
		{
			ebx = gc_level_2 + 0x90u;
			edi_2 = 0x20u;
			do
			{
				to = ebx;
				file_2 = esi;
				x86_call(vcFileReadU32_entry, 0x00027699u, 2, file_2, to);
				edx_2 = g_edx;
				t4 = edi_2;
				edi_2 = t4 - 1u;
				ebx += 4u;
			} while (t4 != 1u);
			edi_2 = saved_version;
		}
		if (edi_2 > 6u)
		{
			to = gc_level_2 + 0x8Cu;
			file_2 = esi;
			x86_call(vcFileReadU32_entry, 0x000276BBu, 2, file_2, to);
			edx_2 = g_edx;
		}
	}
	ebx = gc_level_2 + 0x110u;
	if (edi_2 < 9u)
		MEM32(ebx) = 0u;
	else
	{
		to = ebx;
		file_2 = esi;
		x86_call(vcFileReadU32_entry, 0x000276D0u, 2, file_2, to);
		edx_2 = g_edx;
	}
	if ((int32_t)MEM32(ebx) < 0)
		MEM32(ebx) = 0u;
	if (edi_2 >= 0xAu)
	{
		ebx = gc_level_2 + 0x114u;
		to = ebx;
		file_2 = esi;
		x86_call(vcFileReadU32_entry, 0x000276F8u, 2, file_2, to);
		ignored_3 = g_edx;
		edi_2 = gc_level_2 + 0x118u;
		to = edi_2;
		file_2 = esi;
		x86_call(vcFileReadU32_entry, 0x00027705u, 2, file_2, to);
		ignored_3 = g_edx;
		edx_2 = MEM32(edi_2);
		edi_2 = saved_version;
		LevelBoundsInsetA_BITS = MEM32(ebx);
		LevelBoundsInsetB_BITS = edx_2;
	}
	if (edi_2 >= 0xCu)
	{
		to = gc_level_2 + 0x11Cu;
		file_2 = esi;
		x86_call(vcFileReadU32_entry, 0x00027731u, 2, file_2, to);
		edx_2 = g_edx;
	}
	ebx = gc_level_2 + 0x120u;
	if (edi_2 < 0xFu)
		MEM32(ebx) = 0xFFFFFFFFu;
	else
	{
		to = ebx;
		file_2 = esi;
		x86_call(vcFileReadU32_entry, 0x00027746u, 2, file_2, to);
		edx_2 = g_edx;
	}
	eax = gc_level_2 + 0x124u;
	MissionFailedVoiceSet = MEM32(ebx);
	MEM8(eax) = 0u;
	LevelMusic = 0u;
	if (edi_2 >= 0xBu)
	{
		bytes = 0x40u;
		to = eax;
		file_2 = esi;
		x86_call(vcFileReadBytes_entry, 0x0002777Au, 3, file_2, to, bytes);
	}
	if (edi_2 < 0xDu)
	{
		edi_2 = gc_level_2 + 0x1A4u;
		x86_rep_movs32(edi_2, 0x18F830u, 6u);
		esi = saved_file;
		edi_2 = saved_version;
	}
	else
	{
		bytes = 0x40u;
		ebx = gc_level_2 + 0x1A4u;
		to = ebx;
		file_2 = esi;
		x86_call(vcFileReadBytes_entry, 0x00027791u, 3, file_2, to, bytes);
		if (MEM8(ebx) == 0u)
		{
			edi_2 = ebx;
			x86_rep_movs32(edi_2, 0x18F830u, 6u);
			esi = saved_file;
			edi_2 = saved_version;
		}
	}
	if (edi_2 >= 0xEu)
	{
		bytes = 0x40u;
		to = gc_level_2 + 0x164u;
		file_2 = esi;
		x86_call(vcFileReadBytes_entry, 0x000277D2u, 3, file_2, to, bytes);
	}
	t5 = LevelUsesAltMusic;
	eax = gc_level_2 + 0x164u;
	if (t5 == 0u)
		eax = gc_level_2 + 0x124u;
	name_2 = eax;
	type = 0x1Bu;
	eax = x86_call(vcObjectGet_entry, 0x000277F2u, 2, type, name_2);
	LevelMusic = eax;
	if (eax == 0u)
	{
		handle = saved_level_handle;
		eax = x86_call(vcObjectGetName_entry, 0x0002780Du, 1, handle);
		source = eax;
		destination = g_esp + 0x2Cu;
		count = 0x7Fu;
		x86_call(crt_strncpy, 0x0002781Bu, 3, destination, source, count);
		edx_2 = g_edx;
		substring = LevelFileSuffix_VA;
		string = g_esp + 0x2Cu;
		MEM8(g_esp + 0xABu) = 0u;
		eax = x86_call(crt_strstr, 0x00027832u, 2, string, substring);
		if (eax != 0u)
			MEM8(eax) = 0u;
		name_2 = g_esp + 0x2Cu;
		type = 0x1Bu;
		eax = x86_call(vcObjectGet_entry, 0x00027848u, 2, type, name_2);
		LevelMusic = eax;
	}
	color = gc_level_2 + 0x58u;
	LevelAmbientColorSet(color);
	color = gc_level_2 + 0x68u;
	ColorSetObjectColor(color);
	color = gc_level_2 + 0x78u;
	ColorSetVertexColor(color);
	LevelFogOn = gcLevel_fog_on(gc_level_2);
	LevelFogStart_BITS = gcLevel_fog_start_BITS(gc_level_2);
	LevelFogEnd_BITS = gcLevel_fog_end_BITS(gc_level_2);
	LevelFogColor = gcLevel_fog_color(gc_level_2);
	LevelNearPlane_BITS = gcLevel_near_plane_BITS(gc_level_2);
	file_2 = esi;
	LevelFarPlane_BITS = gcLevel_far_plane_BITS(gc_level_2);
	GameObjectLoad(file_2, &eax, &ignored_3);
	gcLevel_root_objects(gc_level_2) = eax;
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		position = eax + 0x7Cu;
		angle_delta = g_esp;
		root_objects = gcLevel_root_objects(gc_level_2);
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		GameObjectSetPlacement(root_objects, angle_delta, position);
	}
	if (LevelFogOn == 0u)
		RenderDeviceClearVertexShaderConstant();
	else
	{
		color_2 = LevelFogColor;
		fog_end = LevelFogEnd_BITS;
		fog_start = LevelFogStart_BITS;
		FogParametersSet(fog_start, fog_end, color_2);
	}
	if (gcLevel_gravity_on(gc_level_2) != 0u)
		stack_C8 = 0xC2480000u;
	else
		stack_C8 = 0u;
	gravity = stack_C8;
	LevelGravitySet(gravity);
	gc_level = gc_level_2;
	LevelUseObjectTypes(gc_level);
	esi = MEM32(GameObjectFamilies(11) + 0x18u);
	ebx = MEM32(esi + 0x28u);
	edi_2 = 0u;
	if ((int32_t)ebx > 0)
	{
		do
		{
			eax = MEM32((MEM32(esi) + 0x1Cu) * edi_2 + MEM32(esi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0 && eax != 0u)
			{
				object_handle = eax;
				eax = NodeGetVcObject(object_handle);
				if (eax != 0u)
				{
					handle = eax;
					SceneObjectInsertIntoTrees(handle, &ebx, &gc_level_2);
				}
			}
			edi_2++;
		} while ((int32_t)edi_2 < (int32_t)ebx);
	}
	esi = MEM32(GameObjectFamilies(11) + 0x3Cu);
	ebx = MEM32(esi + 0x28u);
	edi_2 = 0u;
	if ((int32_t)ebx > 0)
	{
		do
		{
			eax = MEM32((MEM32(esi) + 0x1Cu) * edi_2 + MEM32(esi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0 && eax != 0u)
			{
				object_handle = eax;
				eax = NodeGetVcObject(object_handle);
				if (eax != 0u)
				{
					check = 1u;
					handle = eax;
					x86_call(vcObjectReleaseLater_entry, 0x000279CFu, 2, handle, check);
					ignored = g_eax;
					ignored_3 = g_edx;
				}
			}
			edi_2++;
		} while ((int32_t)edi_2 < (int32_t)ebx);
	}
	LevelStatsReset();
	count = 0u;
	sum = 0u;
	stat_index = 0x41u;
	StatsSetValue(stat_index, sum, count);
	count = 0u;
	sum = 0u;
	stat_index = 0x42u;
	StatsSetValue(stat_index, sum, count);
	if ((uint32_t)GameplayLevelOn == 0u)
	{
		name = OpeningCameraName_VA;
		eax = NodeFindByName(name);
		esi = eax;
		if (esi != 0u)
		{
			visible = 0u;
			root_handle = esi;
			NodeSetVisible(gc_level_2, root_handle, visible);
			collidable = 0u;
			root_handle = esi;
			NodeSetCollidable(root_handle, collidable, &ignored, &ignored_4);
		}
	}
	eax = 1u;
	g_esp = g_esp + 0xACu;
	return eax;
}

/* Registers the gcLevel class (class 0x20, files "lvl", newest version 15) with its callbacks, and makes
   the six volume objects (vcObject class 0x1A) that LevelBoundsFaces keeps for the faces of a level's
   box. */
void gcLevel_Register(void)
{
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, type = 0;

	g_esp = g_esp - 0x5Cu;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(gcLevelClassName_VA);
	ecx = MEM32(gcLevelClassName_VA + 0x4u);
	edx = g_esp;
	capacity = 4u;
	desc = edx;
	MEM32(g_esp + 0x30u) = 9u;
	MEM32(g_esp + 0x3Cu) = 0x26EC0u;
	MEM32(g_esp + 0x54u) = 0x26EF0u;
	MEM32(g_esp + 0x34u) = 0x26D60u;
	MEM32(g_esp + 0x4Cu) = 0x147480u;
	MEM32(g_esp + 0x38u) = 0x26E80u;
	MEM32(g_esp + 0x40u) = 0x273B0u;
	MEM32(g_esp + 0x50u) = 0x147480u;
	MEM32(g_esp) = 0x20u;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 0x24u) = 0x6C766Cu;
	MEM32(g_esp + 0x28u) = 0xFu;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00027AC9u, 2, desc, capacity);
	edx = g_edx;
	esi = LevelBoundsFaces_VA;
	do
	{
		type = 0x1Au;
		x86_call(vcObjectCreate_entry, 0x00027AD8u, 1, type);
		eax = g_eax;
		ignored = g_edx;
		MEM32(esi) = eax;
		esi += 4u;
	} while ((int32_t)esi < 0x1E64E8);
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
	g_eax = gcLevel_Load(g_edx, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
