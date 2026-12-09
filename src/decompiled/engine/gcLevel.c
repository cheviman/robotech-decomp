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
	uint32_t eax = 0, esi = 0;
	uint32_t saved_level_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_level_handle = level_handle;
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
	MEM32(g_esp + 0xCu) = 0xC7C35000u;
	MEM32(g_esp + 0x10u) = 0xC7C35000u;
	MEM32(g_esp + 0x14u) = 0xC7C35000u;
	MEM32(g_esp) = 0x47C35000u;
	MEM32(g_esp + 4u) = 0x47C35000u;
	MEM32(g_esp + 8u) = 0x47C35000u;
	LevelCreateSceneBounds(esi, g_esp + 0xCu, g_esp);
	MEM32(esi + 0x114u) = 0u;
	MEM32(esi + 0x110u) = 0u;
	gcLevelObject = saved_level_handle;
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
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = level_object;
	eax = gcLevel_root_objects(esi);
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &edx);
	edx = LevelReleaseObjectTypes(esi, edx);
	vcObjectRelease(gcLevel_file_object(esi));
	gcLevelObject = 0u;
	g_edx = edx;
	x86_call(crt_free, 0x00026EB4u, 1, esi);
	eax = g_eax;
	return eax;
}

/* The collect callback of gcLevel: collects the level's objects (gcLevel.root_objects,
   GameObjectCollect) and its file_object, and hands back the changed bits it was given with theirs. */
uint32_t gcLevel_Collect(uint32_t level_object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	esi = list;
	edi = level_object;
	eax = GameObjectCollect(gcLevel_root_objects(edi), esi);
	ebx = saved_changed | eax;
	eax = vcObjectCollectChanged(gcLevel_file_object(edi), esi);
	eax |= ebx;
	return eax;
}

/* Hands back the size of a gcLevel: 0x1E4 bytes. */
uint32_t gcLevel_GetSize(void)
{
	return 0x1E4u;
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, placed_handle = 0;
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
		MusicRelease(eax, &ignored, &edx, &edi);
		vcObjectRelease(LevelMusic);
		LevelMusic = esi;
		vcObjectReleaseQueued();
	}
	DemoPlaybackActive = esi;
	PlayerCount = esi;
	vcRandomReset();
	LevelResetObjectTable();
	edi_2 = saved_version;
	if (edi_2 <= 3u)
	{
		ebp = saved_level_record;
		MEM32(ebp + 4u) = esi;
		esi = saved_file;
	}
	else
	{
		esi = saved_file;
		eax = vcObjectLoad(esi);
		ebp = saved_level_record;
		MEM32(ebp + 4u) = eax;
	}
	ebx = saved_level_handle;
	eax = vcObjectGetName(ebx);
	vcObjectGetOrCreateByName(eax);
	vcFileReadU32s(esi, ebp + 0x58u, 4u);
	if (edi_2 >= 6u)
		vcFileReadU32s(esi, ebp + 0x68u, 4u);
	if (edi_2 >= 8u)
		vcFileReadU32s(esi, ebp + 0x78u, 4u);
	vcFileReadU32(esi, ebp + 0x28u);
	vcFileReadU32(esi, ebp + 0x2Cu);
	vcFileReadU32(esi, ebp + 0x30u);
	vcFileReadU32(esi, ebp + 0x34u);
	vcFileReadU32(esi, ebp + 0x38u);
	FileReadTriples(esi, ebp + 8u, 1u, &ignored, &ignored_3);
	FileReadTriples(esi, ebp + 0x18u, 1u, &ignored, &ignored_3);
	vcFileReadU32(esi, ebp + 0x14u);
	if (edi_2 != 0u)
	{
		MEM32(g_esp) = 0x47C35000u;
		MEM32(g_esp + 4u) = 0x47C35000u;
		MEM32(g_esp + 8u) = 0x47C35000u;
		FileReadTriples(esi, g_esp + 0x1Cu, 1u, &ignored, &ignored_3);
		FileReadTriples(esi, g_esp + 0x10u, 1u, &ignored, &ignored_3);
		LevelCreateSceneBoundsResolved(ebx, g_esp + 0x1Cu, g_esp + 0x10u);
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
		SceneTreesRebuild(stack_D0, stack_CC, stack_C8);
		if (edi_2 > 1u)
			vcFileReadU32(esi, ebp + 0x24u);
		if (edi_2 > 2u)
			vcFileReadU32(esi, ebp + 0x88u);
		if (edi_2 > 4u)
		{
			ebx = ebp + 0x90u;
			edi_2 = 0x20u;
			do
			{
				vcFileReadU32(esi, ebx);
				t4 = edi_2;
				edi_2 = t4 - 1u;
				ebx += 4u;
			} while (t4 != 1u);
			edi_2 = saved_version;
		}
		if (edi_2 > 6u)
			vcFileReadU32(esi, ebp + 0x8Cu);
	}
	ebx = ebp + 0x110u;
	if (edi_2 < 9u)
		MEM32(ebx) = 0u;
	else
		vcFileReadU32(esi, ebx);
	if ((int32_t)MEM32(ebx) < 0)
		MEM32(ebx) = 0u;
	if (edi_2 >= 0xAu)
	{
		ebx = ebp + 0x114u;
		vcFileReadU32(esi, ebx);
		edi_2 = ebp + 0x118u;
		vcFileReadU32(esi, edi_2);
		edx_2 = MEM32(edi_2);
		edi_2 = saved_version;
		LevelBoundsInsetA_BITS = MEM32(ebx);
		LevelBoundsInsetB_BITS = edx_2;
	}
	if (edi_2 >= 0xCu)
		vcFileReadU32(esi, ebp + 0x11Cu);
	ebx = ebp + 0x120u;
	if (edi_2 < 0xFu)
		MEM32(ebx) = 0xFFFFFFFFu;
	else
		vcFileReadU32(esi, ebx);
	eax = ebp + 0x124u;
	MissionFailedVoiceSet = MEM32(ebx);
	MEM8(eax) = 0u;
	LevelMusic = 0u;
	if (edi_2 >= 0xBu)
		vcFileReadBytes(esi, eax, 0x40u);
	if (edi_2 < 0xDu)
	{
		edi_2 = ebp + 0x1A4u;
		x86_rep_movs32(edi_2, 0x18F830u, 6u);
		esi = saved_file;
		edi_2 = saved_version;
	}
	else
	{
		ebx = ebp + 0x1A4u;
		vcFileReadBytes(esi, ebx, 0x40u);
		if (MEM8(ebx) == 0u)
		{
			edi_2 = ebx;
			x86_rep_movs32(edi_2, 0x18F830u, 6u);
			esi = saved_file;
			edi_2 = saved_version;
		}
	}
	if (edi_2 >= 0xEu)
		vcFileReadBytes(esi, ebp + 0x164u, 0x40u);
	t5 = LevelUsesAltMusic;
	eax = ebp + 0x164u;
	if (t5 == 0u)
		eax = ebp + 0x124u;
	eax = vcObjectGet(0x1Bu, eax);
	LevelMusic = eax;
	if (eax == 0u)
	{
		eax = vcObjectGetName(saved_level_handle);
		x86_call(crt_strncpy, 0x0002781Bu, 3, g_esp + 0x2Cu, eax, 0x7Fu);
		MEM8(g_esp + 0xABu) = 0u;
		eax = x86_call(crt_strstr, 0x00027832u, 2, g_esp + 0x2Cu, LevelFileSuffix_VA);
		if (eax != 0u)
			MEM8(eax) = 0u;
		eax = vcObjectGet(0x1Bu, g_esp + 0x2Cu);
		LevelMusic = eax;
	}
	LevelAmbientColorSet(ebp + 0x58u);
	ColorSetObjectColor(ebp + 0x68u);
	ColorSetVertexColor(ebp + 0x78u);
	LevelFogOn = MEM32(ebp + 0x24u);
	LevelFogStart_BITS = MEM32(ebp + 0x28u);
	LevelFogEnd_BITS = MEM32(ebp + 0x2Cu);
	LevelFogColor = MEM32(ebp + 0x30u);
	LevelNearPlane_BITS = MEM32(ebp + 0x34u);
	LevelFarPlane_BITS = MEM32(ebp + 0x38u);
	GameObjectLoad(esi, &eax, &ignored_3);
	MEM32(ebp) = eax;
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored_2, &ignored_3);
		else
			eax = GameObjectLastObject;
		placed_handle = MEM32(ebp);
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		GameObjectSetPlacement(placed_handle, g_esp, eax + 0x7Cu);
	}
	if (LevelFogOn == 0u)
		RenderDeviceClearVertexShaderConstant();
	else
		FogParametersSet(LevelFogStart_BITS, LevelFogEnd_BITS, LevelFogColor);
	if (MEM32(ebp + 0x88u) != 0u)
		stack_C8 = 0xC2480000u;
	else
		stack_C8 = 0u;
	LevelGravitySet(stack_C8);
	LevelUseObjectTypes(ebp);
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
				eax = GameObjectGetType(eax);
				if (eax != 0u)
					SceneObjectInsertIntoTrees(eax, &ebx, &ebp);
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
				eax = GameObjectGetType(eax);
				if (eax != 0u)
					vcObjectReleaseLater(eax, 1u);
			}
			edi_2++;
		} while ((int32_t)edi_2 < (int32_t)ebx);
	}
	LevelStatsReset();
	StatsSetValue(0x41u, 0u, 0u);
	StatsSetValue(0x42u, 0u, 0u);
	if ((uint32_t)GameplayLevelOn == 0u)
	{
		eax = NodeFindByName(OpeningCameraName_VA);
		esi = eax;
		if (esi != 0u)
		{
			NodeSetVisible(ebp, esi, 0u);
			NodeSetCollidable(esi, 0u, &ignored, &ignored_4);
		}
	}
	g_esp = g_esp + 0xACu;
	return 1u;
}

/* Registers the gcLevel class (class 0x20, files "lvl", newest version 15) with its callbacks, and makes
   the six volume objects (vcObject class 0x1A) that LevelBoundsFaces keeps for the faces of a level's
   box. */
void gcLevel_Register(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	g_esp = g_esp - 0x5Cu;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(gcLevelClassName_VA);
	ecx = MEM32(gcLevelClassName_VA + 0x4u);
	edx = g_esp;
	MEM32(g_esp + 0x30u) = 9u;
	MEM32(g_esp + 0x3Cu) = gcLevel_Collect_VA;
	MEM32(g_esp + 0x54u) = gcLevel_GetSize_VA;
	MEM32(g_esp + 0x34u) = gcLevel_Create_VA;
	MEM32(g_esp + 0x4Cu) = vcDefault_ReturnZero_VA;
	MEM32(g_esp + 0x38u) = gcLevel_Destroy_VA;
	MEM32(g_esp + 0x40u) = gcLevel_Load_VA;
	MEM32(g_esp + 0x50u) = vcDefault_ReturnZero_VA;
	MEM32(g_esp) = 0x20u;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 0x24u) = 0x6C766Cu;
	MEM32(g_esp + 0x28u) = 0xFu;
	vcRegisterClass(edx, 4u);
	esi = LevelBoundsFaces_VA;
	do
	{
		eax = vcObjectCreate(0x1Au);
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
