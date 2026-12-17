/**
 *    Name:        game/effects.c
 *    Description: the game's effects, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets up the Effect family (family 4, 88 types), registers every effect type with its _Register
   function and then the family (GameObjectRegisterFamily). */
void EffectFamilyRegister(void)
{
	x86_rep_stos32(EffectFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(EffectFamily_VA) = EffectText_VA;
	GameObjectFamily_startup(EffectFamily_VA) = 0u;
	GameObjectFamily_shutdown(EffectFamily_VA) = 0u;
	GameObjectFamily_version(EffectFamily_VA) = 0u;
	GameObjectFamily_type_count(EffectFamily_VA) = 0x58u;
	Explosion01BlastEffect_Register(EffectFamily_VA);
	Explosion01MedBlastEffect_Register(EffectFamily_VA);
	Explosion01LargeBlastEffect_Register(EffectFamily_VA);
	CyclopsExplosionBlastEffect_Register(EffectFamily_VA);
	CrateExplosionBlastEffect_Register(EffectFamily_VA);
	FighterContrailEffect_Register(EffectFamily_VA);
	LightMissileContrailEffect_Register(EffectFamily_VA);
	HeavyMissileContrailEffect_Register(EffectFamily_VA);
	MotionTrailEffect_Register(EffectFamily_VA);
	ThrustBlueEffect_Register(EffectFamily_VA);
	GuardianThrustBlueEffect_Register(EffectFamily_VA);
	ThrustBPBlueEffect_Register(EffectFamily_VA);
	PlayerThrustBlueEffect_Register(EffectFamily_VA);
	ThrustRed01Effect_Register(EffectFamily_VA);
	ThrustRed01BigEffect_Register(EffectFamily_VA);
	ZenShuttleNewEffect_Register(EffectFamily_VA);
	CyclopsThrustEffect_Register(EffectFamily_VA);
	FPAThrustersEffect_Register(EffectFamily_VA);
	ZenMPABackThrustEffect_Register(EffectFamily_VA);
	ZenMPALegThrustEffect_Register(EffectFamily_VA);
	CatsEyeThrustEffect_Register(EffectFamily_VA);
	VeritechMuzzleFlashEffect_Register(EffectFamily_VA);
	RDFDestroidMuzzleFlashEffect_Register(EffectFamily_VA);
	MuzzleFlashBlueEffect_Register(EffectFamily_VA);
	ZenCruiserTurretMuzzleEffect_Register(EffectFamily_VA);
	MakkCannonEffect_Register(EffectFamily_VA);
	MakkArmLaserEffect_Register(EffectFamily_VA);
	SpartanCannonEffect_Register(EffectFamily_VA);
	FPAMuzzleFlashEffect_Register(EffectFamily_VA);
	MPASniperEffect_Register(EffectFamily_VA);
	RDFTurretMuzzleEffect_Register(EffectFamily_VA);
	CyclopsTurretMuzzleEffect_Register(EffectFamily_VA);
	ZenDestroidMuzzleEffect_Register(EffectFamily_VA);
	ZenCruiserTurret1MuzzleEffect_Register(EffectFamily_VA);
	HitSpotRedEffect_Register(EffectFamily_VA);
	HitSpotBlueEffect_Register(EffectFamily_VA);
	DustLaserHitEffect_Register(EffectFamily_VA);
	WaterSplashEffect_Register(EffectFamily_VA);
	RockChunksEffect_Register(EffectFamily_VA);
	SmokeLightEffect_Register(EffectFamily_VA);
	FootDustEffect_Register(EffectFamily_VA);
	Explosion01Effect_Register(EffectFamily_VA);
	Explosion01MedEffect_Register(EffectFamily_VA);
	Explosion01LargeEffect_Register(EffectFamily_VA);
	CyclopsExplosionEffect_Register(EffectFamily_VA);
	CrateExplosionEffect_Register(EffectFamily_VA);
	VeritechBulletsEffect_Register(EffectFamily_VA);
	DustFlybyEffect_Register(EffectFamily_VA);
	SparksEffect_Register(EffectFamily_VA);
	DamageFireEffect_Register(EffectFamily_VA);
	DamageSmokeZenSmallEffect_Register(EffectFamily_VA);
	DamageSmokeEffect_Register(EffectFamily_VA);
	DamageSmokeZenLargeEffect_Register(EffectFamily_VA);
	DamageSmokeFastSmallEffect_Register(EffectFamily_VA);
	DamageSmokeFastMediumEffect_Register(EffectFamily_VA);
	BuildingSmoke01Effect_Register(EffectFamily_VA);
	BuildingSmoke02Effect_Register(EffectFamily_VA);
	BuildingSmoke03Effect_Register(EffectFamily_VA);
	BuildingGlass01Effect_Register(EffectFamily_VA);
	BuildingGlass02Effect_Register(EffectFamily_VA);
	BuildingGlass03Effect_Register(EffectFamily_VA);
	BuildingExplosion01Effect_Register(EffectFamily_VA);
	BuildingExplosion02Effect_Register(EffectFamily_VA);
	BuildingExplosion03Effect_Register(EffectFamily_VA);
	ScoutPodRadarEffect_Register(EffectFamily_VA);
	BuildingSmoulderEffect_Register(EffectFamily_VA);
	Chunk1SmallEffect_Register(EffectFamily_VA);
	Chunk1MediumEffect_Register(EffectFamily_VA);
	Chunk1LargeEffect_Register(EffectFamily_VA);
	CharacterDamageChunksSmallEffect_Register(EffectFamily_VA);
	CharacterDamageChunksMedEffect_Register(EffectFamily_VA);
	CharacterDamageChunksLargeEffect_Register(EffectFamily_VA);
	CharacterDamageChunksSmallBEffect_Register(EffectFamily_VA);
	CharacterDamageChunksMedBEffect_Register(EffectFamily_VA);
	CharacterDamageChunksLargeBEffect_Register(EffectFamily_VA);
	CharacterDamageChunksSmallGEffect_Register(EffectFamily_VA);
	CharacterDamageChunksMedGEffect_Register(EffectFamily_VA);
	CharacterDamageChunksLargeGEffect_Register(EffectFamily_VA);
	CharacterDamageChunksSmallWEffect_Register(EffectFamily_VA);
	CharacterDamageChunksMedWEffect_Register(EffectFamily_VA);
	CharacterDamageChunksLargeWEffect_Register(EffectFamily_VA);
	CyclopsDamageChunkEffect_Register(EffectFamily_VA);
	ThrownObjectEffect_Register(EffectFamily_VA);
	SmokeLight02Effect_Register(EffectFamily_VA);
	ReconLightEffect_Register(EffectFamily_VA);
	SparksLoopEffect_Register(EffectFamily_VA);
	BuildingDebrisEffect_Register(EffectFamily_VA);
	GameObjectRegisterFamily(4u, EffectFamily_VA);
}

/* The Effect family's shutdown: one call of DoNothing for each of its types' shutdowns, all of them
   empty. */
void EffectFamilyShutdown(void)
{
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
}

typedef volatile struct
{
	union { uint32_t u; float f; } start_data[21];
} EffectCreateInstance_Locals;

/* Makes an effect of an Effect type: fills an EffectStart (position, matrix, scale, box, the parent
   scene object and the node of it; zero, identity and an empty box where none is given) and creates the
   object with it. */
void EffectCreateInstance(uint32_t type, uint32_t parent, uint32_t node, uint32_t scale, uint32_t position, uint32_t matrix, uint32_t box, uint32_t *p_eax, uint32_t *p_ecx)
{
	EffectCreateInstance_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, level_box = 0, matrix3x3 = 0, type_2 = 0, vector3 = 0;
	float max_x = 0, max_y = 0, max_z = 0, min_y = 0, min_z = 0, x = 0, xy = 0, xz = 0, y = 0, yx = 0, yy = 0, yz = 0, z = 0, zx = 0, zy = 0, zz = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (EffectCreateInstance_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x15u);
	local->start_data[19].u = parent;
	vector3 = position;
	local->start_data[20].u = node;
	local->start_data[12].u = scale;
	if (vector3 == 0u)
	{
		local->start_data[0].u = 0u;
		local->start_data[1].u = 0u;
		local->start_data[2].u = 0u;
	}
	else
	{
		x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		z = Vector3_z(vector3);
		local->start_data[0].f = x;
		local->start_data[1].f = y;
		local->start_data[2].f = z;
	}
	matrix3x3 = matrix;
	if (matrix3x3 == 0u)
	{
		local->start_data[3].u = 0x3F800000u;
		local->start_data[4].u = 0u;
		local->start_data[5].u = 0u;
		local->start_data[6].u = 0u;
		local->start_data[7].u = 0x3F800000u;
		local->start_data[8].u = 0u;
		local->start_data[9].u = 0u;
		local->start_data[10].u = 0u;
		local->start_data[11].u = 0x3F800000u;
	}
	else
	{
		xy = Matrix3x3_xy(matrix3x3);
		local->start_data[3].f = Matrix3x3_xx(matrix3x3);
		xz = Matrix3x3_xz(matrix3x3);
		local->start_data[4].f = xy;
		yx = Matrix3x3_yx(matrix3x3);
		local->start_data[5].f = xz;
		yy = Matrix3x3_yy(matrix3x3);
		local->start_data[6].f = yx;
		yz = Matrix3x3_yz(matrix3x3);
		local->start_data[7].f = yy;
		zx = Matrix3x3_zx(matrix3x3);
		local->start_data[8].f = yz;
		zy = Matrix3x3_zy(matrix3x3);
		zz = Matrix3x3_zz(matrix3x3);
		local->start_data[9].f = zx;
		local->start_data[10].f = zy;
		local->start_data[11].f = zz;
	}
	level_box = box;
	if (level_box == 0u)
	{
		local->start_data[13].u = 0x7F7FFFFFu;
		local->start_data[14].u = 0x7F7FFFFFu;
		local->start_data[15].u = 0x7F7FFFFFu;
		local->start_data[16].u = 0xFF7FFFFFu;
		local->start_data[17].u = 0xFF7FFFFFu;
		local->start_data[18].u = 0xFF7FFFFFu;
	}
	else
	{
		min_y = LevelBox_min_y(level_box);
		local->start_data[13].f = LevelBox_min_x(level_box);
		min_z = LevelBox_min_z(level_box);
		local->start_data[14].f = min_y;
		max_x = LevelBox_max_x(level_box);
		local->start_data[15].f = min_z;
		max_y = LevelBox_max_y(level_box);
		local->start_data[16].f = max_x;
		max_z = LevelBox_max_z(level_box);
		local->start_data[17].f = max_y;
		local->start_data[18].f = max_z;
	}
	type_2 = type;
	GameObjectCreate(4u, type_2, frame, 0x54u, p_eax, p_ecx, &ignored);
	g_esp = g_esp + 0x54u;
}

/* Takes a destroyed thrust or recon light effect's scenes off their parent and hides them. */
void EffectAttachSceneObjects(uint32_t effect)
{
	uint32_t i = 0, scene_slot = 0;

	if (ThrustEffect_scene_count(effect) <= 0)
		return;
	scene_slot = effect + 0x58u;
	i = 0u;
	do
	{
		vcSceneObjectAttach(MEM32(scene_slot), 0u, 0xFFFFFFFFu);
		vcSceneObjectChangeFlags(MEM32(scene_slot), 4u, 0u);
		scene_slot += 4u;
		i++;
	} while ((int32_t)i < ThrustEffect_scene_count(effect));
}

/* Sets up a new thrust effect: takes where its type keeps its scene (the type's SceneGet) into
   ThrustEffect.template and clones the scene's models into ThrustEffect.scenes, hidden. */
void ThrustEffectSelectTemplateAndCloneSceneObjects(uint32_t handle, uint32_t object)
{
	uint32_t clone_handle = 0, i = 0, object_count = 0, scene_export = 0, scene_slot = 0, template = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x1Bu;
	if (handle <= 0xBu)
	{
		switch (handle)
		{
		case 0:
			template = ThrustBlueEffectSceneGet();
			break;
		case 1:
			template = GuardianThrustBlueEffectSceneGet();
			break;
		case 2:
			template = ThrustBPBlueEffectSceneGet();
			break;
		case 3:
			template = PlayerThrustBlueEffectSceneGet();
			break;
		case 4:
			template = ThrustRed01EffectSceneGet();
			break;
		case 5:
			template = ThrustRed01BigEffectSceneGet();
			break;
		case 6:
			template = ZenShuttleNewEffectSceneGet();
			break;
		case 7:
			template = CyclopsThrustEffectSceneGet();
			break;
		case 8:
			template = FPAThrustersEffectSceneGet();
			break;
		case 9:
			template = ZenMPABackThrustEffectSceneGet();
			break;
		case 10:
			template = ZenMPALegThrustEffectSceneGet();
			break;
		case 11:
			template = CatsEyeThrustEffectSceneGet();
			break;
		}
		ThrustEffect_template(object) = template;
	}
	vc_object_cache_handle = MEM32(ThrustEffect_template(object));
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			scene_export = vc_object_cache_data;
		}
	}
	else
		scene_export = vcObjectCacheData;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	ThrustEffect_scene_count(object) = object_count;
	if ((int32_t)object_count <= 0)
		return;
	scene_slot = object + 0x58u;
	do
	{
		clone_handle = vcObjectClone(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
		MEM32(scene_slot) = clone_handle;
		vcSceneObjectChangeFlags(clone_handle, 4u, 0u);
		i++;
		scene_slot += 4u;
	} while ((int32_t)i < ThrustEffect_scene_count(object));
}

/* The state machine of the thrust effects (Effect 27 to 38): how their objects answer each message in
   each state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ThrustEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, handle = 0, handle_2 = 0, i = 0, id = 0, scene_slot = 0, thrust_effect = 0, thrust_effect_3 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		ThrustEffectSelectTemplateAndCloneSceneObjects(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
				return 0u;
			EffectAttachSceneObjects(object);
			return 1u;
		}
		thrust_effect_3 = object;
		i = 0u;
		if (ThrustEffect_scene_count(thrust_effect_3) <= 0)
			return 1u;
		scene_slot = thrust_effect_3 + 0x58u;
		do
		{
			vcObjectRelease(MEM32(scene_slot));
			MEM32(scene_slot) = 0u;
			i++;
			scene_slot += 4u;
		} while ((int32_t)i < ThrustEffect_scene_count(thrust_effect_3));
		return 1u;
	}
	thrust_effect = object;
	handle_2 = handle;
	EffectCreateSceneObjects(data, thrust_effect, handle_2, time);
	return 1u;
}

/* Hands SceneAttachmentCreate BuildingDebrisEffect's list of sounds (BuildingDebrisEffectSounds, ten
   clones of metaldebris2_m.wav). */
uint32_t SceneAttachmentGetType(void)
{
	return BuildingDebrisEffectSounds_VA;
}

/* The BuildingDebrisEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingDebrisEffect_Startup(void)
{
	return vcObjectListCreate(BuildingDebrisEffectSounds_VA, 0xAu, BuildingDebrisEffectMetaldebris2WavText_VA, SoundRange_minimum_BITS(BuildingDebrisEffectSoundRange_VA), SoundRange_maximum_BITS(BuildingDebrisEffectSoundRange_VA));
}

/* The BuildingDebrisEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingDebrisEffect_Shutdown(void)
{
	return vcObjectListRelease(BuildingDebrisEffectSounds_VA);
}

/* Registers the BuildingDebrisEffect type (Effect 87), its sound metaldebris2_m.wav: what
   BuildingStateDestroy makes as a building goes: fills its GameObjectType and stores it in its family. */
void BuildingDebrisEffect_Register(uint32_t family)
{
	GameObjectType_load(BuildingDebrisEffectType_VA) = 0u;
	GameObjectType_collect(BuildingDebrisEffectType_VA) = 0u;
	GameObjectType_version(BuildingDebrisEffectType_VA) = 0u;
	GameObjectType_flags(BuildingDebrisEffectType_VA) = 0u;
	GameObjectType_size(BuildingDebrisEffectType_VA) = 0x70u;
	GameObjectType_startup(BuildingDebrisEffectType_VA) = BuildingDebrisEffect_Startup_VA;
	GameObjectType_shutdown(BuildingDebrisEffectType_VA) = BuildingDebrisEffect_Shutdown_VA;
	GameObjectType_state_machine(BuildingDebrisEffectType_VA) = SceneAttachmentEffectStateMachine_VA;
	GameObjectFamily_types(family)[87] = BuildingDebrisEffectType_VA;
}

/* Hands SceneAttachmentCreate SparksLoopEffect's list of sounds (SparksLoopEffectSounds, ten clones of
   sparksloop_m.wav). */
uint32_t SparksLoopEffectSoundsGet(void)
{
	return SparksLoopEffectSounds_VA;
}

/* The SparksLoopEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SparksLoopEffect_Startup(void)
{
	return vcObjectListCreate(SparksLoopEffectSounds_VA, 0xAu, SparksloopMWavText_VA, SoundRange_minimum_BITS(SparksLoopEffectSoundRange_VA), SoundRange_maximum_BITS(SparksLoopEffectSoundRange_VA));
}

/* The SparksLoopEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SparksLoopEffect_Shutdown(void)
{
	return vcObjectListRelease(SparksLoopEffectSounds_VA);
}

/* Registers the SparksLoopEffect type (Effect 86), its sound sparksloop_m.wav: CatsEye's, Centipede's,
   Gladiator's, MacII's and six more entities': fills its GameObjectType and stores it in its family. */
void SparksLoopEffect_Register(uint32_t family)
{
	GameObjectType_load(SparksLoopEffectType_VA) = 0u;
	GameObjectType_collect(SparksLoopEffectType_VA) = 0u;
	GameObjectType_version(SparksLoopEffectType_VA) = 0u;
	GameObjectType_flags(SparksLoopEffectType_VA) = 0u;
	GameObjectType_size(SparksLoopEffectType_VA) = 0x70u;
	GameObjectType_startup(SparksLoopEffectType_VA) = SparksLoopEffect_Startup_VA;
	GameObjectType_shutdown(SparksLoopEffectType_VA) = SparksLoopEffect_Shutdown_VA;
	GameObjectType_state_machine(SparksLoopEffectType_VA) = SceneAttachmentEffectStateMachine_VA;
	GameObjectFamily_types(family)[86] = SparksLoopEffectType_VA;
}

/* The ReconLightEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ReconLightEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ReconLightEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ReconLightEffectScene = 0u;
	return result;
}

/* Returns the address 0x224784, where ReconLightEffect keeps the scene object it clones from;
   ReconLightEffect_Startup fills it and ReconLightEffect_Shutdown releases it. */
uint32_t ReconLightEffectSceneGet(void)
{
	return ReconLightEffectScene_VA;
}

/* The ReconLightEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ReconLightEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxLightReconText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ReconLightEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ReconLightEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ReconLightEffect type (Effect 84), its asset fx_light_recon: fills its GameObjectType
   and stores it in its family. */
void ReconLightEffect_Register(uint32_t family)
{
	GameObjectType_size(ReconLightEffectType_VA) = 0x70u;
	GameObjectType_startup(ReconLightEffectType_VA) = ReconLightEffect_Startup_VA;
	GameObjectType_shutdown(ReconLightEffectType_VA) = ReconLightEffect_Shutdown_VA;
	GameObjectType_state_machine(ReconLightEffectType_VA) = ReconLightEffect_StateMachine_VA;
	GameObjectType_load(ReconLightEffectType_VA) = 0u;
	GameObjectType_collect(ReconLightEffectType_VA) = 0u;
	GameObjectType_version(ReconLightEffectType_VA) = 0u;
	GameObjectType_flags(ReconLightEffectType_VA) = 0u;
	GameObjectFamily_types(family)[84] = ReconLightEffectType_VA;
	ReconLightEffectScene = 0u;
}

/* Starts a smoke puff: copies its EffectStart (the scale is its speed) and time, restarts its particle
   system, shows it and sets a 50 ms timer. */
void SmokeLight02EffectInitState(uint32_t data, uint32_t effect, uint32_t entry, uint32_t time)
{
	Effect_position(effect)[0] = EffectStart_position(data)[0];
	Effect_position(effect)[1] = EffectStart_position(data)[1];
	Effect_position(effect)[2] = EffectStart_position(data)[2];
	Effect_matrix(effect)[0] = EffectStart_matrix(data)[0];
	Effect_matrix(effect)[1] = EffectStart_matrix(data)[1];
	Effect_matrix(effect)[2] = EffectStart_matrix(data)[2];
	Effect_matrix(effect)[3] = EffectStart_matrix(data)[3];
	Effect_matrix(effect)[4] = EffectStart_matrix(data)[4];
	Effect_matrix(effect)[5] = EffectStart_matrix(data)[5];
	Effect_matrix(effect)[6] = EffectStart_matrix(data)[6];
	Effect_matrix(effect)[7] = EffectStart_matrix(data)[7];
	Effect_matrix(effect)[8] = EffectStart_matrix(data)[8];
	Effect_scale(effect) = EffectStart_scale(data);
	Effect_time(effect) = time;
	GameObjectEntry_timer(entry) = 0x32;
	vcParticleSystemRestart(SmokeLight02Effect_particles(effect));
	vcSceneObjectChangeFlags(SmokeLight02Effect_particles(effect), 0u, 4u);
}

/* The SmokeLight02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SmokeLight02Effect_Startup(void)
{
	uint32_t smoke_light02_effect_particles = 0;

	smoke_light02_effect_particles = vcObjectGet(0xBu, FxSmokeLight02Text_VA);
	SmokeLight02EffectParticles = smoke_light02_effect_particles;
	return smoke_light02_effect_particles;
}

/* The SmokeLight02Effect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SmokeLight02Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = SmokeLight02EffectParticles;
	g_eax = result;
	result = vcObjectRelease(result);
	SmokeLight02EffectParticles = 0u;
	return result;
}

/* Gives a new smoke puff its own clone of fx_smoke_light02 (SmokeLight02Effect.particles), set to keep
   its box and to emit nothing by itself. */
void SmokeLight02EffectCloneParticles(uint32_t effect)
{
	uint32_t clone_handle = 0, object_data = 0;

	clone_handle = vcObjectClone(SmokeLight02EffectParticles);
	SmokeLight02Effect_particles(effect) = clone_handle;
	if (clone_handle == vcObjectCacheHandle)
	{
		object_data = vcObjectCacheData;
		vcParticleSystem_flags(object_data) |= 0x11u;
		return;
	}
	if (clone_handle == 0u || (clone_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xECu) = MEM32(0xECu) | 0x11u;
		return;
	}
	vcObjectCacheHandle = clone_handle;
	object_data = MEM32((clone_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(clone_handle >> 16)));
	vcObjectCacheData = object_data;
	vcParticleSystem_flags(object_data) |= 0x11u;
}

typedef volatile struct
{
	float direction[3];
	uint32_t at_C[3];
	uint32_t velocity[3];
} SmokeLight02EffectUpdate_Locals;

/* A smoke puff's timer, every 50 ms: while its particle system still emits, leaves one particle of a
   random size where the puff has flown to (along its matrix at its speed, falling where the level has
   gravity); once the last particle's life is over it destroys itself. */
void SmokeLight02EffectUpdate(uint32_t time, uint32_t effect, uint32_t entry, uint32_t effect_handle)
{
	SmokeLight02EffectUpdate_Locals *local = NULL;
	uint32_t direction = 0, direction_2 = 0, ebx = 0, edi = 0, elapsed = 0, emit_duration_ms = 0, frame = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, object_data = 0, particles = 0, position = 0, scale = 0, smoke_light02_effect = 0, vc_object_cache_data = 0;
	uint32_t scale_2 = 0;
	float stack = 0, stack_40 = 0;
	float direction_y = 0, direction_z = 0;
	double f0 = 0, gravity = 0, random_spread = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (SmokeLight02EffectUpdate_Locals *)XBOX_PTR(frame);
	game_object_entry = entry;
	edi = time;
	particles = SmokeLight02Effect_particles(effect);
	if (particles != vcObjectCacheHandle)
	{
		if (particles == 0u || (particles & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = particles;
			vc_object_cache_data = MEM32((particles & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(particles >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			object_data = vc_object_cache_data;
		}
	}
	else
		object_data = vcObjectCacheData;
	elapsed = edi - Effect_time(effect);
	local->at_C[0] = 0u;
	local->at_C[1] = 0xC0F00000u;
	local->at_C[2] = 0u;
	local->velocity[0] = 0u;
	local->velocity[1] = 0u;
	local->velocity[2] = 0u;
	emit_duration_ms = vcParticleSystem_emit_duration_ms(object_data);
	if (emit_duration_ms <= elapsed)
	{
		if (elapsed <= vcParticleSystem_life_ms(object_data) + emit_duration_ms)
		{
			GameObjectEntry_timer(game_object_entry) = 0x32;
			g_esp = g_esp + 0x30u;
			return;
		}
		GameObjectDestroy(effect_handle, &ignored, &ignored_2);
		GameObjectEntry_timer(game_object_entry) = 0x32;
		g_esp = g_esp + 0x30u;
		return;
	}
	direction_y = Effect_matrix(effect)[5];
	direction_z = Effect_matrix(effect)[8];
	local->direction[0] = Effect_matrix(effect)[2];
	scale = Effect_scale_BITS(effect);
	local->direction[1] = direction_y;
	local->direction[2] = direction_z;
	scale_2 = scale;
	direction_2 = frame;
	direction = frame;
	y = x87_round((double)Vector3_y(direction_2) * x87_float(scale_2));
	t1 = x87_round((double)Vector3_z(direction_2) * x87_float(scale_2));
	Vector3_x(direction) = (float)x87_round((double)Vector3_x(direction_2) * x87_float(scale_2));
	Vector3_y(direction) = (float)y;
	Vector3_z(direction) = (float)t1;
	edi -= Effect_time(effect);
	f0 = (double)(int32_t)edi;
	if ((int32_t)edi < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack_40 = (float)x87_round(f0 * 0.001f);
	direction_2 = frame;
	smoke_light02_effect = effect;
	position = frame + 0x24u;
	t2 = x87_round(x87_round((double)Vector3_x(direction_2) * stack_40) + (double)Effect_position(smoke_light02_effect)[0]);
	t3 = x87_round(x87_round((double)Vector3_y(direction_2) * stack_40) + (double)Effect_position(smoke_light02_effect)[1]);
	Vector3_z(position) = (float)x87_round(x87_round((double)Vector3_z(direction_2) * stack_40) + (double)Effect_position(smoke_light02_effect)[2]);
	Vector3_x(position) = (float)t2;
	Vector3_y(position) = (float)t3;
	gravity = LevelGravityGet();
	if (gravity != 0.0f)
	{
		stack = (float)x87_round((double)stack_40 * stack_40);
		ebx = frame + 0xCu;
		smoke_light02_effect = frame + 0x24u;
		position = frame + 0x24u;
		t4 = x87_round(x87_round(FLOAT_AT(ebx) * stack) + FLOAT_AT(smoke_light02_effect));
		t5 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack) + FLOAT_AT(smoke_light02_effect + 4u));
		Vector3_z(position) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * stack) + FLOAT_AT(smoke_light02_effect + 8u));
		Vector3_x(position) = (float)t4;
		Vector3_y(position) = (float)t5;
	}
	random_spread = vcRandomSpread();
	vcParticleSystemEmitParticle(SmokeLight02Effect_particles(effect), frame + 0x24u, frame + 0x18u, float_to_bits((float)x87_round(x87_round(x87_round(random_spread * 0.1f) + 1.0) * 4.0)));
	GameObjectEntry_timer(game_object_entry) = 0x32;
	g_esp = g_esp + 0x30u;
}

/* The SmokeLight02Effect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SmokeLight02Effect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, smoke_light02_effect = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		SmokeLight02EffectCloneParticles(object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			vcObjectRelease(SmokeLight02Effect_particles(object));
			return 1u;
		}
		if (id != 0xFFFAu)
		{
			if (id != 0xFFFBu)
				return 0u;
			smoke_light02_effect = object;
			game_object_entry_2 = game_object_entry;
			SmokeLight02EffectUpdate(time, smoke_light02_effect, game_object_entry_2, handle);
			return 1u;
		}
		smoke_light02_effect = object;
		vcParticleSystemStopEmitting(SmokeLight02Effect_particles(smoke_light02_effect));
		vcSceneObjectChangeFlags(SmokeLight02Effect_particles(smoke_light02_effect), 4u, 0u);
		return 1u;
	}
	game_object_entry_2 = game_object_entry;
	SmokeLight02EffectInitState(data, object, game_object_entry_2, time);
	return 1u;
}

/* Registers the SmokeLight02Effect type (Effect 6), its asset fx_smoke_light02: fills its GameObjectType
   and stores it in its family. */
void SmokeLight02Effect_Register(uint32_t family)
{
	GameObjectType_load(SmokeLight02EffectType_VA) = 0u;
	GameObjectType_collect(SmokeLight02EffectType_VA) = 0u;
	GameObjectType_version(SmokeLight02EffectType_VA) = 0u;
	GameObjectType_flags(SmokeLight02EffectType_VA) = 0u;
	GameObjectType_size(SmokeLight02EffectType_VA) = 0x5Cu;
	GameObjectType_startup(SmokeLight02EffectType_VA) = SmokeLight02Effect_Startup_VA;
	GameObjectType_shutdown(SmokeLight02EffectType_VA) = SmokeLight02Effect_Shutdown_VA;
	GameObjectType_state_machine(SmokeLight02EffectType_VA) = SmokeLight02Effect_StateMachine_VA;
	GameObjectFamily_types(family)[6] = SmokeLight02EffectType_VA;
}

typedef volatile struct
{
	float start_data[3];
	uint8_t gap_C[36];
	float at_30;
	uint8_t gap_34[32];
	float direction_x;
	float direction_y;
	float random_spread;
	float at_60;
} SmokeLight02EffectCreateBurst_Locals;

/* Throws a number of smoke puffs (SmokeLight02Effect) from a point, each in a random upward direction at
   a speed of 25 to 45. */
void SmokeLight02EffectCreateBurst(uint32_t count, uint32_t position)
{
	SmokeLight02EffectCreateBurst_Locals *local = NULL;
	uint32_t ebx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, remaining = 0, vector3 = 0;
	uint32_t stack = 0;
	uint32_t t5 = 0;
	float x = 0, y = 0, z = 0;
	double f0 = 0, f1 = 0, f3 = 0, random_spread = 0, random_unit = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (SmokeLight02EffectCreateBurst_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x15u);
	remaining = count;
	if ((int32_t)remaining <= 0)
	{
		g_esp = g_esp + 0x68u;
		return;
	}
	vector3 = position;
	stack = frame + 0x54u;
	do
	{
		x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		z = Vector3_z(vector3);
		local->start_data[0] = x;
		local->start_data[1] = y;
		local->start_data[2] = z;
		random_spread = vcRandomSpread();
		local->direction_x = (float)random_spread;
		random_unit = vcRandomUnit();
		local->direction_y = (float)x87_round(random_unit + random_unit);
		random_spread = vcRandomSpread();
		local->random_spread = (float)random_spread;
		ebx = stack;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		f0 = x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
		if (!(0.0f >= f0))
		{
			f0 = x87_round(sqrt(f0));
			f1 = x87_round(1.0 / f0);
			f3 = f1;
			t2 = x87_round(FLOAT_AT(ebx + 8u) * f3);
			t3 = x87_round(FLOAT_AT(ebx + 4u) * f1);
			t4 = x87_round(f3 * FLOAT_AT(ebx));
			MEMF(ebx + 8u) = (float)t2;
			MEMF(ebx + 4u) = (float)t3;
			MEMF(ebx) = (float)t4;
			local->at_60 = (float)f0;
		}
		else
			local->at_60 = (float)f0;
		OrthonormalBasisBuildFromDirection(frame + 0xCu, frame + 0x54u, &ignored, &ignored_2);
		random_spread = vcRandomSpread();
		local->at_30 = (float)x87_round(x87_round(random_spread * 1e+01) + 35.0);
		GameObjectCreate(4u, 6u, frame, 0x54u, &ignored, &ignored_2, &ignored_3);
		t5 = remaining;
		remaining = t5 - 1u;
	} while (t5 != 1u);
	g_esp = g_esp + 0x68u;
}

/* Starts a thrown object: takes its place and rotation from the EffectStart, the scene object it is
   handed (EffectStart.parent) and the time, with a speed of 150 upwards and a timer of 20 ms. */
void ThrownObjectEffectInit(uint32_t effect, uint32_t data, uint32_t entry, uint32_t time)
{
	Effect_position(effect)[0] = EffectStart_position(data)[0];
	Effect_position(effect)[1] = EffectStart_position(data)[1];
	Effect_position(effect)[2] = EffectStart_position(data)[2];
	Effect_matrix(effect)[0] = EffectStart_matrix(data)[0];
	Effect_matrix(effect)[1] = EffectStart_matrix(data)[1];
	Effect_matrix(effect)[2] = EffectStart_matrix(data)[2];
	Effect_matrix(effect)[3] = EffectStart_matrix(data)[3];
	Effect_matrix(effect)[4] = EffectStart_matrix(data)[4];
	Effect_matrix(effect)[5] = EffectStart_matrix(data)[5];
	Effect_matrix(effect)[6] = EffectStart_matrix(data)[6];
	Effect_matrix(effect)[7] = EffectStart_matrix(data)[7];
	Effect_matrix(effect)[8] = EffectStart_matrix(data)[8];
	Effect_parent(effect) = EffectStart_parent(data);
	Effect_time(effect) = time;
	Effect_scale(effect) = 1.5e+02;
	Vector3_x(ThrownObjectEffect_direction_VA(effect)) = 0.0f;
	Vector3_y(ThrownObjectEffect_direction_VA(effect)) = 1.0;
	Vector3_z(ThrownObjectEffect_direction_VA(effect)) = 0.0f;
	ThrownObjectEffect_angles(effect)[0] = 0.0f;
	ThrownObjectEffect_angles(effect)[1] = 0.0f;
	ThrownObjectEffect_angles(effect)[2] = 15.0;
	Vector3_x(ThrownObjectEffect_gravity_direction_VA(effect)) = 0.0f;
	Vector3_y(ThrownObjectEffect_gravity_direction_VA(effect)) = -1.0;
	Vector3_z(ThrownObjectEffect_gravity_direction_VA(effect)) = 0.0f;
	GameObjectEntry_timer(entry) = 0x14;
}

/* The ThrownObjectEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrownObjectEffect_Startup(void)
{
	return GameObjectTypeUse(4u, 6u);
}

/* The ThrownObjectEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ThrownObjectEffect_Shutdown(void)
{
	return GameObjectTypeRelease(4u, 6u);
}

typedef volatile struct
{
	float direction[3];
} ThrownObjectEffectMove_Locals;

/* Moves a thrown object (its state machine's answer to the timer): puts its scene object at its start
   plus 150 a second upwards, less the square of the seconds where the level has gravity, with its fixed
   angles; after 1000 ms destroys the effect. */
void ThrownObjectEffectMove(uint32_t entry, uint32_t effect_handle, uint32_t effect, uint32_t time)
{
	ThrownObjectEffectMove_Locals *local = NULL;
	uint32_t direction = 0, direction_2 = 0, ecx = 0, frame = 0, gravity_direction = 0, ignored = 0, ignored_2 = 0, matrix = 0, position = 0, position_2 = 0, scale = 0, thrown_object_effect = 0, thrown_object_effect_2 = 0;
	uint32_t scale_2 = 0, entry_2 = 0;
	float stack_1FFFF8 = 0;
	float direction_y = 0, direction_z = 0;
	double f0 = 0, gravity = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (ThrownObjectEffectMove_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	ecx = time;
	thrown_object_effect_2 = effect;
	if (ecx - Effect_time(thrown_object_effect_2) >= 0x3E8u)
	{
		GameObjectDestroy(effect_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x18u;
		return;
	}
	direction_y = Vector3_y(ThrownObjectEffect_direction_VA(thrown_object_effect_2));
	local->direction[0] = Vector3_x(ThrownObjectEffect_direction_VA(thrown_object_effect_2));
	direction_z = Vector3_z(ThrownObjectEffect_direction_VA(thrown_object_effect_2));
	local->direction[1] = direction_y;
	scale = Effect_scale_BITS(thrown_object_effect_2);
	local->direction[2] = direction_z;
	scale_2 = scale;
	direction_2 = frame;
	direction = frame;
	y = x87_round((double)Vector3_y(direction_2) * x87_float(scale_2));
	t1 = x87_round((double)Vector3_z(direction_2) * x87_float(scale_2));
	Vector3_x(direction) = (float)x87_round((double)Vector3_x(direction_2) * x87_float(scale_2));
	Vector3_y(direction) = (float)y;
	Vector3_z(direction) = (float)t1;
	ecx -= Effect_time(thrown_object_effect_2);
	f0 = (double)(int32_t)ecx;
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack_1FFFF8 = (float)x87_round(f0 * 0.001f);
	direction_2 = frame;
	thrown_object_effect = thrown_object_effect_2;
	position_2 = frame + 0xCu;
	t2 = x87_round((double)Vector3_z(direction_2) * stack_1FFFF8);
	t3 = x87_round(x87_round((double)Vector3_x(direction_2) * stack_1FFFF8) + (double)Effect_position(thrown_object_effect)[0]);
	t4 = x87_round(x87_round((double)Vector3_y(direction_2) * stack_1FFFF8) + (double)Effect_position(thrown_object_effect)[1]);
	Vector3_z(position_2) = (float)x87_round(t2 + (double)Effect_position(thrown_object_effect)[2]);
	Vector3_x(position_2) = (float)t3;
	Vector3_y(position_2) = (float)t4;
	gravity = LevelGravityGet();
	if (gravity != 0.0f)
	{
		stack_1FFFF8 = (float)x87_round((double)stack_1FFFF8 * stack_1FFFF8);
		gravity_direction = thrown_object_effect_2 + 0x70u;
		position = frame + 0xCu;
		position_2 = frame + 0xCu;
		t5 = x87_round((double)Vector3_z(gravity_direction) * stack_1FFFF8);
		t6 = x87_round(x87_round((double)Vector3_x(gravity_direction) * stack_1FFFF8) + (double)Vector3_x(position));
		t7 = x87_round(x87_round((double)Vector3_y(gravity_direction) * stack_1FFFF8) + (double)Vector3_y(position));
		Vector3_z(position_2) = (float)x87_round(t5 + (double)Vector3_z(position));
		Vector3_x(position_2) = (float)t6;
		Vector3_y(position_2) = (float)t7;
	}
	if (Effect_parent(thrown_object_effect_2) != 0u)
	{
		matrix = thrown_object_effect_2 + 0xCu;
		MatrixSetEulerAngles(matrix, ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[0], ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[1], ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[2]);
		SceneObjectSetTransform(Effect_parent(thrown_object_effect_2), matrix, frame + 0xCu);
	}
	GameObjectEntry_timer(entry_2) = 0x14;
	g_esp = g_esp + 0x18u;
}

/* The ThrownObjectEffect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ThrownObjectEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t effect = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFBu)
		{
			if (id != 0xFFFAu)
				return 0u;
			return 1u;
		}
		effect = object;
		ThrownObjectEffectMove(game_object_entry, handle, effect, time);
		return 1u;
	}
	game_object_entry_2 = game_object_entry;
	ThrownObjectEffectInit(object, data, game_object_entry_2, time);
	return 1u;
}

/* Registers the ThrownObjectEffect type (Effect 5), no asset: moves the scene object it is handed
   straight up at 150 a second for one second, less the level's gravity, then goes; nothing in the game
   makes one (no call hands 5, no type takes a use of it): fills its GameObjectType and stores it in its
   family. */
void ThrownObjectEffect_Register(uint32_t family)
{
	GameObjectType_load(ThrownObjectEffectType_VA) = 0u;
	GameObjectType_collect(ThrownObjectEffectType_VA) = 0u;
	GameObjectType_version(ThrownObjectEffectType_VA) = 0u;
	GameObjectType_flags(ThrownObjectEffectType_VA) = 0u;
	GameObjectType_size(ThrownObjectEffectType_VA) = 0x80u;
	GameObjectType_startup(ThrownObjectEffectType_VA) = ThrownObjectEffect_Startup_VA;
	GameObjectType_shutdown(ThrownObjectEffectType_VA) = ThrownObjectEffect_Shutdown_VA;
	GameObjectType_state_machine(ThrownObjectEffectType_VA) = ThrownObjectEffect_StateMachine_VA;
	GameObjectFamily_types(family)[5] = ThrownObjectEffectType_VA;
}

/* The CyclopsDamageChunkEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsDamageChunkEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CyclopsDamageChunkEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CyclopsDamageChunkEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CyclopsDamageChunkEffect's ChunksRecord: its 8 pieces, their
   models' scene and its ChunksSpec. */
uint32_t CyclopsDamageChunkEffectGetPieces(void)
{
	return CyclopsDamageChunkEffectPieces_VA;
}

/* The CyclopsDamageChunkEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsDamageChunkEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CyclopsDamageChunkEffectPieces = 8u;
	object_handle = vcObjectGet(8u, CyclopsDamageChunkEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CyclopsDamageChunkEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CyclopsDamageChunkEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CyclopsDamageChunkEffect type (Effect 22), its asset fx_cyclops_damage_chunk: fills its
   GameObjectType and stores it in its family. */
void CyclopsDamageChunkEffect_Register(uint32_t family)
{
	GameObjectType_size(CyclopsDamageChunkEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CyclopsDamageChunkEffectType_VA) = CyclopsDamageChunkEffect_Startup_VA;
	GameObjectType_shutdown(CyclopsDamageChunkEffectType_VA) = CyclopsDamageChunkEffect_Shutdown_VA;
	GameObjectType_state_machine(CyclopsDamageChunkEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CyclopsDamageChunkEffectType_VA) = 0u;
	GameObjectType_collect(CyclopsDamageChunkEffectType_VA) = 0u;
	GameObjectType_version(CyclopsDamageChunkEffectType_VA) = 0u;
	GameObjectType_flags(CyclopsDamageChunkEffectType_VA) = 0u;
	GameObjectFamily_types(family)[22] = CyclopsDamageChunkEffectType_VA;
	x86_rep_stos32(CyclopsDamageChunkEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CyclopsDamageChunkEffectChunksSpec_VA) = CyclopsDamageChunkEffectConstants_VA;
	ChunksSpec_throw_time(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_throw_gap(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_end_wait(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_throw_count(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_life(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_life_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_spin(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_spin_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_spin_random(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_gravity(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_speed(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_speed_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_speed_random(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_unused(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_unused_VA(CyclopsDamageChunkEffectConstants_VA);
	ChunksSpec_throw_angle(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CyclopsDamageChunkEffectConstants_VA);
	CyclopsDamageChunkEffectScene = 0u;
}

/* The CharacterDamageChunksLargeWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeWEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksLargeWEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksLargeWEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeWGetEffectPieces(void)
{
	return CharacterDamageChunksLargeWEffectPieces_VA;
}

/* The CharacterDamageChunksLargeWEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeWEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksLargeWEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksLargeWEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksLargeWEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksLargeWEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksLargeWEffect type (Effect 21), its asset fx_character damage
   chunks_large_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeWEffectType_VA) = CharacterDamageChunksLargeWEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksLargeWEffectType_VA) = CharacterDamageChunksLargeWEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksLargeWEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksLargeWEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksLargeWEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksLargeWEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksLargeWEffectType_VA) = 0u;
	GameObjectFamily_types(family)[21] = CharacterDamageChunksLargeWEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksLargeWEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksLargeWEffectChunksSpec_VA) = CharacterDamageChunksLargeWEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	CharacterDamageChunksLargeWEffectScene = 0u;
}

/* The CharacterDamageChunksMedWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedWEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksMedWEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksMedWEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedWGetEffectPieces(void)
{
	return CharacterDamageChunksMedWEffectPieces_VA;
}

/* The CharacterDamageChunksMedWEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedWEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksMedWEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksMedWEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksMedWEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksMedWEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksMedWEffect type (Effect 20), its asset fx_character damage
   chunks_med_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedWEffectType_VA) = CharacterDamageChunksMedWEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksMedWEffectType_VA) = CharacterDamageChunksMedWEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksMedWEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksMedWEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksMedWEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksMedWEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksMedWEffectType_VA) = 0u;
	GameObjectFamily_types(family)[20] = CharacterDamageChunksMedWEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksMedWEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksMedWEffectChunksSpec_VA) = CharacterDamageChunksMedWEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksMedWEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedWEffectConstants_VA);
	CharacterDamageChunksMedWEffectScene = 0u;
}

/* The CharacterDamageChunksSmallWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallWEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksSmallWEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksSmallWEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallWGetEffectPieces(void)
{
	return CharacterDamageChunksSmallWEffectPieces_VA;
}

/* The CharacterDamageChunksSmallWEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallWEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksSmallWEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksSmallWEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksSmallWEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksSmallWEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksSmallWEffect type (Effect 19), its asset fx_character damage
   chunks_small_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallWEffectType_VA) = CharacterDamageChunksSmallWEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksSmallWEffectType_VA) = CharacterDamageChunksSmallWEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksSmallWEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksSmallWEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksSmallWEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksSmallWEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksSmallWEffectType_VA) = 0u;
	GameObjectFamily_types(family)[19] = CharacterDamageChunksSmallWEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksSmallWEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksSmallWEffectChunksSpec_VA) = CharacterDamageChunksSmallWEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	CharacterDamageChunksSmallWEffectScene = 0u;
}

/* The CharacterDamageChunksLargeGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeGEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksLargeGEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksLargeGEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeGGetEffectPieces(void)
{
	return CharacterDamageChunksLargeGEffectPieces_VA;
}

/* The CharacterDamageChunksLargeGEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeGEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksLargeGEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksLargeGEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksLargeGEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksLargeGEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksLargeGEffect type (Effect 18), its asset fx_character damage
   chunks_large_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeGEffectType_VA) = CharacterDamageChunksLargeGEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksLargeGEffectType_VA) = CharacterDamageChunksLargeGEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksLargeGEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksLargeGEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksLargeGEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksLargeGEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksLargeGEffectType_VA) = 0u;
	GameObjectFamily_types(family)[18] = CharacterDamageChunksLargeGEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksLargeGEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksLargeGEffectChunksSpec_VA) = CharacterDamageChunksLargeGEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	CharacterDamageChunksLargeGEffectScene = 0u;
}

/* The CharacterDamageChunksMedGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedGEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksMedGEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksMedGEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedGGetEffectPieces(void)
{
	return CharacterDamageChunksMedGEffectPieces_VA;
}

/* The CharacterDamageChunksMedGEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedGEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksMedGEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksMedGEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksMedGEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksMedGEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksMedGEffect type (Effect 17), its asset fx_character damage
   chunks_med_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedGEffectType_VA) = CharacterDamageChunksMedGEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksMedGEffectType_VA) = CharacterDamageChunksMedGEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksMedGEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksMedGEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksMedGEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksMedGEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksMedGEffectType_VA) = 0u;
	GameObjectFamily_types(family)[17] = CharacterDamageChunksMedGEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksMedGEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksMedGEffectChunksSpec_VA) = CharacterDamageChunksMedGEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksMedGEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedGEffectConstants_VA);
	CharacterDamageChunksMedGEffectScene = 0u;
}

/* The CharacterDamageChunksSmallGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallGEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksSmallGEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksSmallGEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallGGetEffectPieces(void)
{
	return CharacterDamageChunksSmallGEffectPieces_VA;
}

/* The CharacterDamageChunksSmallGEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallGEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksSmallGEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksSmallGEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksSmallGEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksSmallGEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksSmallGEffect type (Effect 16), its asset fx_character damage
   chunks_small_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallGEffectType_VA) = CharacterDamageChunksSmallGEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksSmallGEffectType_VA) = CharacterDamageChunksSmallGEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksSmallGEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksSmallGEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksSmallGEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksSmallGEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksSmallGEffectType_VA) = 0u;
	GameObjectFamily_types(family)[16] = CharacterDamageChunksSmallGEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksSmallGEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksSmallGEffectChunksSpec_VA) = CharacterDamageChunksSmallGEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	CharacterDamageChunksSmallGEffectScene = 0u;
}

/* The CharacterDamageChunksLargeBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeBEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksLargeBEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksLargeBEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeBGetEffectPieces(void)
{
	return CharacterDamageChunksLargeBEffectPieces_VA;
}

/* The CharacterDamageChunksLargeBEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeBEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksLargeBEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksLargeBEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksLargeBEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksLargeBEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksLargeBEffect type (Effect 15), its asset fx_character damage
   chunks_large_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeBEffectType_VA) = CharacterDamageChunksLargeBEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksLargeBEffectType_VA) = CharacterDamageChunksLargeBEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksLargeBEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksLargeBEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksLargeBEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksLargeBEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksLargeBEffectType_VA) = 0u;
	GameObjectFamily_types(family)[15] = CharacterDamageChunksLargeBEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksLargeBEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksLargeBEffectChunksSpec_VA) = CharacterDamageChunksLargeBEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	CharacterDamageChunksLargeBEffectScene = 0u;
}

/* The CharacterDamageChunksMedBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedBEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksMedBEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksMedBEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedBGetEffectPieces(void)
{
	return CharacterDamageChunksMedBEffectPieces_VA;
}

/* The CharacterDamageChunksMedBEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedBEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksMedBEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksMedBEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksMedBEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksMedBEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksMedBEffect type (Effect 14), its asset fx_character damage
   chunks_med_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedBEffectType_VA) = CharacterDamageChunksMedBEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksMedBEffectType_VA) = CharacterDamageChunksMedBEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksMedBEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksMedBEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksMedBEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksMedBEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksMedBEffectType_VA) = 0u;
	GameObjectFamily_types(family)[14] = CharacterDamageChunksMedBEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksMedBEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksMedBEffectChunksSpec_VA) = CharacterDamageChunksMedBEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksMedBEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedBEffectConstants_VA);
	CharacterDamageChunksMedBEffectScene = 0u;
}

/* The CharacterDamageChunksSmallBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallBEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksSmallBEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksSmallBEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallBGetEffectPieces(void)
{
	return CharacterDamageChunksSmallBEffectPieces_VA;
}

/* The CharacterDamageChunksSmallBEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallBEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksSmallBEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksSmallBEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksSmallBEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksSmallBEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksSmallBEffect type (Effect 13), its asset fx_character damage
   chunks_small_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallBEffectType_VA) = CharacterDamageChunksSmallBEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksSmallBEffectType_VA) = CharacterDamageChunksSmallBEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksSmallBEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksSmallBEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksSmallBEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksSmallBEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksSmallBEffectType_VA) = 0u;
	GameObjectFamily_types(family)[13] = CharacterDamageChunksSmallBEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksSmallBEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksSmallBEffectChunksSpec_VA) = CharacterDamageChunksSmallBEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	CharacterDamageChunksSmallBEffectScene = 0u;
}

/* The CharacterDamageChunksLargeEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksLargeEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksLargeEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeGetEffectPieces(void)
{
	return CharacterDamageChunksLargeEffectPieces_VA;
}

/* The CharacterDamageChunksLargeEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksLargeEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksLargeEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksLargeEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksLargeEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksLargeEffect type (Effect 12), its asset fx_character damage
   chunks_large: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeEffectType_VA) = CharacterDamageChunksLargeEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksLargeEffectType_VA) = CharacterDamageChunksLargeEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksLargeEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksLargeEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksLargeEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksLargeEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksLargeEffectType_VA) = 0u;
	GameObjectFamily_types(family)[12] = CharacterDamageChunksLargeEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksLargeEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksLargeEffectChunksSpec_VA) = CharacterDamageChunksLargeEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksLargeEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeEffectConstants_VA);
	CharacterDamageChunksLargeEffectScene = 0u;
}

/* The CharacterDamageChunksMedEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksMedEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksMedEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedEffect's ChunksRecord: its 16 pieces, their
   models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedEffectPiecesGet(void)
{
	return CharacterDamageChunksMedEffectPieces_VA;
}

/* The CharacterDamageChunksMedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksMedEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksMedEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksMedEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksMedEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksMedEffect type (Effect 11), its asset fx_character damage
   chunks_med: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedEffectType_VA) = CharacterDamageChunksMedEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksMedEffectType_VA) = CharacterDamageChunksMedEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksMedEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksMedEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksMedEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksMedEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksMedEffectType_VA) = 0u;
	GameObjectFamily_types(family)[11] = CharacterDamageChunksMedEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksMedEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksMedEffectChunksSpec_VA) = CharacterDamageChunksMedEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksMedEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedEffectConstants_VA);
	CharacterDamageChunksMedEffectScene = 0u;
}

/* The CharacterDamageChunksSmallEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CharacterDamageChunksSmallEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CharacterDamageChunksSmallEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallEffectPiecesGet(void)
{
	return CharacterDamageChunksSmallEffectPieces_VA;
}

/* The CharacterDamageChunksSmallEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	CharacterDamageChunksSmallEffectPieces = 0x10u;
	object_handle = vcObjectGet(8u, CharacterDamageChunksSmallEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CharacterDamageChunksSmallEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CharacterDamageChunksSmallEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CharacterDamageChunksSmallEffect type (Effect 10), its asset fx_character damage
   chunks_small: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallEffectType_VA) = CharacterDamageChunksSmallEffect_Startup_VA;
	GameObjectType_shutdown(CharacterDamageChunksSmallEffectType_VA) = CharacterDamageChunksSmallEffect_Shutdown_VA;
	GameObjectType_state_machine(CharacterDamageChunksSmallEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(CharacterDamageChunksSmallEffectType_VA) = 0u;
	GameObjectType_collect(CharacterDamageChunksSmallEffectType_VA) = 0u;
	GameObjectType_version(CharacterDamageChunksSmallEffectType_VA) = 0u;
	GameObjectType_flags(CharacterDamageChunksSmallEffectType_VA) = 0u;
	GameObjectFamily_types(family)[10] = CharacterDamageChunksSmallEffectType_VA;
	x86_rep_stos32(CharacterDamageChunksSmallEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(CharacterDamageChunksSmallEffectChunksSpec_VA) = CharacterDamageChunksSmallEffectConstants_VA;
	ChunksSpec_throw_time(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_throw_gap(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_end_wait(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_throw_count(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_life(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_life_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_spin(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_spin_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_spin_random(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_gravity(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_gravity_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_speed(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_speed_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_speed_random(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_unused(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_unused_VA(CharacterDamageChunksSmallEffectConstants_VA);
	ChunksSpec_throw_angle(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallEffectConstants_VA);
	CharacterDamageChunksSmallEffectScene = 0u;
}

/* The Chunk1LargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1LargeEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = Chunk1LargeEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	Chunk1LargeEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the Chunk1LargeEffect's ChunksRecord: its 6 pieces, their models' scene
   and its ChunksSpec. */
uint32_t Chunk1LargeEffectPiecesGet(void)
{
	return Chunk1LargeEffectPieces_VA;
}

/* The Chunk1LargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1LargeEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	Chunk1LargeEffectPieces = 6u;
	object_handle = vcObjectGet(8u, Chunk1LargeEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	Chunk1LargeEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = Chunk1LargeEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the Chunk1LargeEffect type (Effect 9), its asset Chunk1_lg: fills its GameObjectType and
   stores it in its family. */
void Chunk1LargeEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1LargeEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1LargeEffectType_VA) = Chunk1LargeEffect_Startup_VA;
	GameObjectType_shutdown(Chunk1LargeEffectType_VA) = Chunk1LargeEffect_Shutdown_VA;
	GameObjectType_state_machine(Chunk1LargeEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(Chunk1LargeEffectType_VA) = 0u;
	GameObjectType_collect(Chunk1LargeEffectType_VA) = 0u;
	GameObjectType_version(Chunk1LargeEffectType_VA) = 0u;
	GameObjectType_flags(Chunk1LargeEffectType_VA) = 0u;
	GameObjectFamily_types(family)[9] = Chunk1LargeEffectType_VA;
	x86_rep_stos32(Chunk1LargeEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(Chunk1LargeEffectChunksSpec_VA) = Chunk1LargeEffectConstants_VA;
	ChunksSpec_throw_time(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_throw_gap(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_end_wait(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_throw_count(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_life(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_life_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_spin(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_spin_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_spin_random(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_gravity(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_gravity_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_speed(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_speed_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_speed_random(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_unused(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_unused_VA(Chunk1LargeEffectConstants_VA);
	ChunksSpec_throw_angle(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1LargeEffectConstants_VA);
	Chunk1LargeEffectScene = 0u;
}

/* The Chunk1MediumEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1MediumEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = Chunk1MediumEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	Chunk1MediumEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the Chunk1MediumEffect's ChunksRecord: its 6 pieces, their models'
   scene and its ChunksSpec. */
uint32_t Chunk1MediumEffectPiecesGet(void)
{
	return Chunk1MediumEffectPieces_VA;
}

/* The Chunk1MediumEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1MediumEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	Chunk1MediumEffectPieces = 6u;
	object_handle = vcObjectGet(8u, Chunk1MediumEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	Chunk1MediumEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = Chunk1MediumEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the Chunk1MediumEffect type (Effect 8), its asset Chunk1_md: fills its GameObjectType and
   stores it in its family. */
void Chunk1MediumEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1MediumEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1MediumEffectType_VA) = Chunk1MediumEffect_Startup_VA;
	GameObjectType_shutdown(Chunk1MediumEffectType_VA) = Chunk1MediumEffect_Shutdown_VA;
	GameObjectType_state_machine(Chunk1MediumEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(Chunk1MediumEffectType_VA) = 0u;
	GameObjectType_collect(Chunk1MediumEffectType_VA) = 0u;
	GameObjectType_version(Chunk1MediumEffectType_VA) = 0u;
	GameObjectType_flags(Chunk1MediumEffectType_VA) = 0u;
	GameObjectFamily_types(family)[8] = Chunk1MediumEffectType_VA;
	x86_rep_stos32(Chunk1MediumEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(Chunk1MediumEffectChunksSpec_VA) = Chunk1MediumEffectConstants_VA;
	ChunksSpec_throw_time(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_throw_gap(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_end_wait(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_throw_count(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_life(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_life_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_spin(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_spin_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_spin_random(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_gravity(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_gravity_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_speed(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_speed_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_speed_random(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_unused(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_unused_VA(Chunk1MediumEffectConstants_VA);
	ChunksSpec_throw_angle(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1MediumEffectConstants_VA);
	Chunk1MediumEffectScene = 0u;
}

/* The Chunk1SmallEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1SmallEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = Chunk1SmallEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	Chunk1SmallEffectScene = 0u;
	return result;
}

/* Hands ChunksEffectChildrenInit the Chunk1SmallEffect's ChunksRecord: its 6 pieces, their models' scene
   and its ChunksSpec. */
uint32_t Chunk1SmallEffectPiecesGet(void)
{
	return Chunk1SmallEffectPieces_VA;
}

/* The Chunk1SmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1SmallEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	Chunk1SmallEffectPieces = 6u;
	object_handle = vcObjectGet(8u, Chunk1SmallEffectAssetText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	Chunk1SmallEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = Chunk1SmallEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the Chunk1SmallEffect type (Effect 7), its asset Chunk1_sm: fills its GameObjectType and
   stores it in its family. */
void Chunk1SmallEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1SmallEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1SmallEffectType_VA) = Chunk1SmallEffect_Startup_VA;
	GameObjectType_shutdown(Chunk1SmallEffectType_VA) = Chunk1SmallEffect_Shutdown_VA;
	GameObjectType_state_machine(Chunk1SmallEffectType_VA) = ChunksEffect_StateMachine_VA;
	GameObjectType_load(Chunk1SmallEffectType_VA) = 0u;
	GameObjectType_collect(Chunk1SmallEffectType_VA) = 0u;
	GameObjectType_version(Chunk1SmallEffectType_VA) = 0u;
	GameObjectType_flags(Chunk1SmallEffectType_VA) = 0u;
	GameObjectFamily_types(family)[7] = Chunk1SmallEffectType_VA;
	x86_rep_stos32(Chunk1SmallEffectChunksSpec_VA, 0u, 0xDu);
	ChunksSpec_delay(Chunk1SmallEffectChunksSpec_VA) = Chunk1SmallEffectConstants_VA;
	ChunksSpec_throw_time(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_throw_time_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_throw_gap(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_throw_gap_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_end_wait(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_end_wait_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_throw_count(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_throw_count_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_life(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_life_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_spin(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_spin_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_spin_random(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_spin_random_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_gravity(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_gravity_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_speed(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_speed_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_speed_random(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_speed_random_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_unused(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_unused_VA(Chunk1SmallEffectConstants_VA);
	ChunksSpec_throw_angle(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1SmallEffectConstants_VA);
	Chunk1SmallEffectScene = 0u;
}

/* Returns the address 0x22505C, where BuildingSmoulderEffect keeps the scene object it clones from;
   BuildingSmoulderEffect_Startup fills it and BuildingSmoulderEffect_Shutdown releases it. */
uint32_t BuildingSmoulderEffectSceneGet(void)
{
	return BuildingSmoulderEffectRecord_VA;
}

/* The BuildingSmoulderEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoulderEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingSmoulderEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) = 0u;
	return result;
}

/* The BuildingSmoulderEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoulderEffect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingSmoulderEffectAssetText_VA);
	AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingSmoulderEffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingSmoulderEffect type (Effect 83), its asset building_smoulder01: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoulderEffect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoulderEffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoulderEffectType_VA) = BuildingSmoulderEffect_Startup_VA;
	GameObjectType_shutdown(BuildingSmoulderEffectType_VA) = BuildingSmoulderEffect_Shutdown_VA;
	GameObjectType_state_machine(BuildingSmoulderEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingSmoulderEffectType_VA) = 0u;
	GameObjectType_collect(BuildingSmoulderEffectType_VA) = 0u;
	GameObjectType_version(BuildingSmoulderEffectType_VA) = 0u;
	GameObjectType_flags(BuildingSmoulderEffectType_VA) = 0u;
	GameObjectFamily_types(family)[83] = BuildingSmoulderEffectType_VA;
	AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) = 0u;
}

/* Returns the address 0x2250AC, where ScoutPodRadarEffect keeps the scene object it clones from;
   ScoutPodRadarEffect_Startup fills it and ScoutPodRadarEffect_Shutdown releases it. */
uint32_t ScoutPodRadarEffectSceneGet(void)
{
	return ScoutPodRadarEffectRecord_VA;
}

/* The ScoutPodRadarEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ScoutPodRadarEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, FxScoutpodRadarText_VA);
	AttachedRecord_scene(ScoutPodRadarEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F906Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(ScoutPodRadarEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The ScoutPodRadarEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ScoutPodRadarEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(ScoutPodRadarEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(ScoutPodRadarEffectRecord_VA) = 0u;
	return result;
}

/* Registers the ScoutPodRadarEffect type (Effect 82), its asset fx_scoutpod_radar: fills its
   GameObjectType and stores it in its family. */
void ScoutPodRadarEffect_Register(uint32_t family)
{
	GameObjectType_size(ScoutPodRadarEffectType_VA) = 0x60u;
	GameObjectType_startup(ScoutPodRadarEffectType_VA) = ScoutPodRadarEffect_Startup_VA;
	GameObjectType_shutdown(ScoutPodRadarEffectType_VA) = ScoutPodRadarEffect_Shutdown_VA;
	GameObjectType_state_machine(ScoutPodRadarEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(ScoutPodRadarEffectType_VA) = 0u;
	GameObjectType_collect(ScoutPodRadarEffectType_VA) = 0u;
	GameObjectType_version(ScoutPodRadarEffectType_VA) = 0u;
	GameObjectType_flags(ScoutPodRadarEffectType_VA) = 0u;
	GameObjectFamily_types(family)[82] = ScoutPodRadarEffectType_VA;
	AttachedRecord_scene(ScoutPodRadarEffectRecord_VA) = 0u;
}

/* Returns the address 0x2250FC, where BuildingExplosion03Effect keeps the scene object it clones from;
   BuildingExplosion03Effect_Startup fills it and BuildingExplosion03Effect_Shutdown releases it. */
uint32_t BuildingExplosion03EffectSceneGet(void)
{
	return BuildingExplosion03EffectRecord_VA;
}

/* The BuildingExplosion03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion03Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingExplosion03EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingExplosion03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion03Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingExplosion03Text_VA);
	AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingExplosion03EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingExplosion03Effect type (Effect 81), its asset building_explosion03: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion03EffectType_VA) = BuildingExplosion03Effect_Startup_VA;
	GameObjectType_shutdown(BuildingExplosion03EffectType_VA) = BuildingExplosion03Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingExplosion03EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingExplosion03EffectType_VA) = 0u;
	GameObjectType_collect(BuildingExplosion03EffectType_VA) = 0u;
	GameObjectType_version(BuildingExplosion03EffectType_VA) = 0u;
	GameObjectType_flags(BuildingExplosion03EffectType_VA) = 0u;
	GameObjectFamily_types(family)[81] = BuildingExplosion03EffectType_VA;
	AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) = 0u;
}

/* Returns the address 0x22514C, where BuildingExplosion02Effect keeps the scene object it clones from;
   BuildingExplosion02Effect_Startup fills it and BuildingExplosion02Effect_Shutdown releases it. */
uint32_t BuildingExplosion02EffectSceneGet(void)
{
	return BuildingExplosion02EffectRecord_VA;
}

/* The BuildingExplosion02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion02Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingExplosion02EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingExplosion02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion02Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingExplosion02Text_VA);
	AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingExplosion02EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingExplosion02Effect type (Effect 80), its asset building_explosion02: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion02EffectType_VA) = BuildingExplosion02Effect_Startup_VA;
	GameObjectType_shutdown(BuildingExplosion02EffectType_VA) = BuildingExplosion02Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingExplosion02EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingExplosion02EffectType_VA) = 0u;
	GameObjectType_collect(BuildingExplosion02EffectType_VA) = 0u;
	GameObjectType_version(BuildingExplosion02EffectType_VA) = 0u;
	GameObjectType_flags(BuildingExplosion02EffectType_VA) = 0u;
	GameObjectFamily_types(family)[80] = BuildingExplosion02EffectType_VA;
	AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) = 0u;
}

/* Returns the address 0x22519C, where BuildingExplosion01Effect keeps the scene object it clones from;
   BuildingExplosion01Effect_Startup fills it and BuildingExplosion01Effect_Shutdown releases it. */
uint32_t BuildingExplosion01EffectSceneGet(void)
{
	return BuildingExplosion01EffectRecord_VA;
}

/* The BuildingExplosion01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion01Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingExplosion01EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingExplosion01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion01Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingExplosion01Text_VA);
	AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingExplosion01EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingExplosion01Effect type (Effect 79), its asset building_explosion01: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion01EffectType_VA) = BuildingExplosion01Effect_Startup_VA;
	GameObjectType_shutdown(BuildingExplosion01EffectType_VA) = BuildingExplosion01Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingExplosion01EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingExplosion01EffectType_VA) = 0u;
	GameObjectType_collect(BuildingExplosion01EffectType_VA) = 0u;
	GameObjectType_version(BuildingExplosion01EffectType_VA) = 0u;
	GameObjectType_flags(BuildingExplosion01EffectType_VA) = 0u;
	GameObjectFamily_types(family)[79] = BuildingExplosion01EffectType_VA;
	AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) = 0u;
}

/* Returns the address 0x2251EC, where BuildingGlass03Effect keeps the scene object it clones from;
   BuildingGlass03Effect_Startup fills it and BuildingGlass03Effect_Shutdown releases it. */
uint32_t BuildingGlass03EffectSceneGet(void)
{
	return BuildingGlass03EffectRecord_VA;
}

/* The BuildingGlass03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass03Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingGlass03EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingGlass03EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingGlass03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass03Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingGlass03Text_VA);
	AttachedRecord_scene(BuildingGlass03EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingGlass03EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass03EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass03EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingGlass03EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingGlass03EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingGlass03Effect type (Effect 78), its asset building_glass03: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass03EffectType_VA) = BuildingGlass03Effect_Startup_VA;
	GameObjectType_shutdown(BuildingGlass03EffectType_VA) = BuildingGlass03Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingGlass03EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingGlass03EffectType_VA) = 0u;
	GameObjectType_collect(BuildingGlass03EffectType_VA) = 0u;
	GameObjectType_version(BuildingGlass03EffectType_VA) = 0u;
	GameObjectType_flags(BuildingGlass03EffectType_VA) = 0u;
	GameObjectFamily_types(family)[78] = BuildingGlass03EffectType_VA;
	AttachedRecord_scene(BuildingGlass03EffectRecord_VA) = 0u;
}

/* Returns the address 0x22523C, where BuildingGlass02Effect keeps the scene object it clones from;
   BuildingGlass02Effect_Startup fills it and BuildingGlass02Effect_Shutdown releases it. */
uint32_t BuildingGlass02EffectSceneGet(void)
{
	return BuildingGlass02EffectRecord_VA;
}

/* The BuildingGlass02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass02Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingGlass02EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingGlass02EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingGlass02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass02Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingGlass02Text_VA);
	AttachedRecord_scene(BuildingGlass02EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingGlass02EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass02EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass02EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingGlass02EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingGlass02EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingGlass02Effect type (Effect 77), its asset building_glass02: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass02EffectType_VA) = BuildingGlass02Effect_Startup_VA;
	GameObjectType_shutdown(BuildingGlass02EffectType_VA) = BuildingGlass02Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingGlass02EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingGlass02EffectType_VA) = 0u;
	GameObjectType_collect(BuildingGlass02EffectType_VA) = 0u;
	GameObjectType_version(BuildingGlass02EffectType_VA) = 0u;
	GameObjectType_flags(BuildingGlass02EffectType_VA) = 0u;
	GameObjectFamily_types(family)[77] = BuildingGlass02EffectType_VA;
	AttachedRecord_scene(BuildingGlass02EffectRecord_VA) = 0u;
}

/* Returns the address 0x22528C, where BuildingGlass01Effect keeps the scene object it clones from;
   BuildingGlass01Effect_Startup fills it and BuildingGlass01Effect_Shutdown releases it. */
uint32_t BuildingGlass01EffectSceneGet(void)
{
	return BuildingGlass01EffectRecord_VA;
}

/* The BuildingGlass01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass01Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingGlass01EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingGlass01EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingGlass01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass01Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingGlass01Text_VA);
	AttachedRecord_scene(BuildingGlass01EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingGlass01EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass01EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass01EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingGlass01EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingGlass01EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingGlass01Effect type (Effect 76), its asset building_glass01: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass01EffectType_VA) = BuildingGlass01Effect_Startup_VA;
	GameObjectType_shutdown(BuildingGlass01EffectType_VA) = BuildingGlass01Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingGlass01EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingGlass01EffectType_VA) = 0u;
	GameObjectType_collect(BuildingGlass01EffectType_VA) = 0u;
	GameObjectType_version(BuildingGlass01EffectType_VA) = 0u;
	GameObjectType_flags(BuildingGlass01EffectType_VA) = 0u;
	GameObjectFamily_types(family)[76] = BuildingGlass01EffectType_VA;
	AttachedRecord_scene(BuildingGlass01EffectRecord_VA) = 0u;
}

/* Returns the address 0x2252DC, where BuildingSmoke03Effect keeps the scene object it clones from;
   BuildingSmoke03Effect_Startup fills it and BuildingSmoke03Effect_Shutdown releases it. */
uint32_t BuildingSmoke03EffectSceneGet(void)
{
	return BuildingSmoke03EffectRecord_VA;
}

/* The BuildingSmoke03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke03Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingSmoke03EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingSmoke03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke03Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingSmoke03Text_VA);
	AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingSmoke03EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingSmoke03Effect type (Effect 75), its asset building_smoke03: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke03EffectType_VA) = BuildingSmoke03Effect_Startup_VA;
	GameObjectType_shutdown(BuildingSmoke03EffectType_VA) = BuildingSmoke03Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingSmoke03EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingSmoke03EffectType_VA) = 0u;
	GameObjectType_collect(BuildingSmoke03EffectType_VA) = 0u;
	GameObjectType_version(BuildingSmoke03EffectType_VA) = 0u;
	GameObjectType_flags(BuildingSmoke03EffectType_VA) = 0u;
	GameObjectFamily_types(family)[75] = BuildingSmoke03EffectType_VA;
	AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) = 0u;
}

/* Returns the address 0x22532C, where BuildingSmoke02Effect keeps the scene object it clones from;
   BuildingSmoke02Effect_Startup fills it and BuildingSmoke02Effect_Shutdown releases it. */
uint32_t BuildingSmoke02EffectSceneGet(void)
{
	return BuildingSmoke02EffectRecord_VA;
}

/* The BuildingSmoke02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke02Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingSmoke02EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingSmoke02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke02Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingSmoke02Text_VA);
	AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingSmoke02EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingSmoke02Effect type (Effect 74), its asset building_smoke02: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke02EffectType_VA) = BuildingSmoke02Effect_Startup_VA;
	GameObjectType_shutdown(BuildingSmoke02EffectType_VA) = BuildingSmoke02Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingSmoke02EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingSmoke02EffectType_VA) = 0u;
	GameObjectType_collect(BuildingSmoke02EffectType_VA) = 0u;
	GameObjectType_version(BuildingSmoke02EffectType_VA) = 0u;
	GameObjectType_flags(BuildingSmoke02EffectType_VA) = 0u;
	GameObjectFamily_types(family)[74] = BuildingSmoke02EffectType_VA;
	AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) = 0u;
}

/* Returns the address 0x22537C, where BuildingSmoke01Effect keeps the scene object it clones from;
   BuildingSmoke01Effect_Startup fills it and BuildingSmoke01Effect_Shutdown releases it. */
uint32_t BuildingSmoke01EffectSceneGet(void)
{
	return BuildingSmoke01EffectRecord_VA;
}

/* The BuildingSmoke01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke01Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(BuildingSmoke01EffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) = 0u;
	return result;
}

/* The BuildingSmoke01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke01Effect_Startup(void)
{
	uint32_t life = 0, particle_system = 0, scene = 0, vc_class = 0, vc_object_cache_handle = 0;

	scene = vcObjectGet(0xBu, BuildingSmoke01Text_VA);
	AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0x2004u, 0u);
	vc_object_cache_handle = AttachedRecord_scene(BuildingSmoke01EffectRecord_VA);
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		life = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = life;
		return life;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		life = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = life;
		return life;
	}
	vc_class = vcClassByType(((uint16_t)(AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	particle_system = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = particle_system;
	AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = vcParticleSystem_emit_duration_ms(particle_system);
	return particle_system;
}

/* Registers the BuildingSmoke01Effect type (Effect 73), its asset building_smoke01: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke01EffectType_VA) = BuildingSmoke01Effect_Startup_VA;
	GameObjectType_shutdown(BuildingSmoke01EffectType_VA) = BuildingSmoke01Effect_Shutdown_VA;
	GameObjectType_state_machine(BuildingSmoke01EffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(BuildingSmoke01EffectType_VA) = 0u;
	GameObjectType_collect(BuildingSmoke01EffectType_VA) = 0u;
	GameObjectType_version(BuildingSmoke01EffectType_VA) = 0u;
	GameObjectType_flags(BuildingSmoke01EffectType_VA) = 0u;
	GameObjectFamily_types(family)[73] = BuildingSmoke01EffectType_VA;
	AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) = 0u;
}

/* Returns the address 0x2253CC, where DamageSmokeFastMediumEffect keeps the scene object it clones from;
   DamageSmokeFastMediumEffect_Startup fills it and DamageSmokeFastMediumEffect_Shutdown releases it. */
uint32_t DamageSmokeFastMediumEffectSceneGet(void)
{
	return DamageSmokeFastMediumEffectRecord_VA;
}

/* The DamageSmokeFastMediumEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeFastMediumEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, DamagesmokeFastMediumText_VA);
	AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9B4Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageSmokeFastMediumEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageSmokeFastMediumEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t DamageSmokeFastMediumEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageSmokeFastMediumEffect type (Effect 72), its asset damagesmoke_fast_medium: fills
   its GameObjectType and stores it in its family. */
void DamageSmokeFastMediumEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeFastMediumEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeFastMediumEffectType_VA) = DamageSmokeFastMediumEffect_Startup_VA;
	GameObjectType_shutdown(DamageSmokeFastMediumEffectType_VA) = DamageSmokeFastMediumEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageSmokeFastMediumEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageSmokeFastMediumEffectType_VA) = 0u;
	GameObjectType_collect(DamageSmokeFastMediumEffectType_VA) = 0u;
	GameObjectType_version(DamageSmokeFastMediumEffectType_VA) = 0u;
	GameObjectType_flags(DamageSmokeFastMediumEffectType_VA) = 0u;
	GameObjectFamily_types(family)[72] = DamageSmokeFastMediumEffectType_VA;
	AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA) = 0u;
}

/* Returns the address 0x22541C, where DamageSmokeFastSmallEffect keeps the scene object it clones from;
   DamageSmokeFastSmallEffect_Startup fills it and DamageSmokeFastSmallEffect_Shutdown releases it. */
uint32_t DamageSmokeFastSmallEffectSceneGet(void)
{
	return DamageSmokeFastSmallEffectRecord_VA;
}

/* The DamageSmokeFastSmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeFastSmallEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, DamagesmokeFastSmallText_VA);
	AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9C0Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageSmokeFastSmallEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageSmokeFastSmallEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t DamageSmokeFastSmallEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageSmokeFastSmallEffect type (Effect 71), its asset damagesmoke_fast_small: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeFastSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeFastSmallEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeFastSmallEffectType_VA) = DamageSmokeFastSmallEffect_Startup_VA;
	GameObjectType_shutdown(DamageSmokeFastSmallEffectType_VA) = DamageSmokeFastSmallEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageSmokeFastSmallEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageSmokeFastSmallEffectType_VA) = 0u;
	GameObjectType_collect(DamageSmokeFastSmallEffectType_VA) = 0u;
	GameObjectType_version(DamageSmokeFastSmallEffectType_VA) = 0u;
	GameObjectType_flags(DamageSmokeFastSmallEffectType_VA) = 0u;
	GameObjectFamily_types(family)[71] = DamageSmokeFastSmallEffectType_VA;
	AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA) = 0u;
}

/* Returns the address 0x22546C, where DamageSmokeZenLargeEffect keeps the scene object it clones from;
   DamageSmokeZenLargeEffect_Startup fills it and DamageSmokeZenLargeEffect_Shutdown releases it. */
uint32_t DamageSmokeZenLargeEffectSceneGet(void)
{
	return DamageSmokeZenLargeEffectRecord_VA;
}

/* The DamageSmokeZenLargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeZenLargeEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, DamagesmokeZenLargeText_VA);
	AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9CCEu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageSmokeZenLargeEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageSmokeZenLargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t DamageSmokeZenLargeEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageSmokeZenLargeEffect type (Effect 70), its asset damagesmoke_zen_large: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeZenLargeEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeZenLargeEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeZenLargeEffectType_VA) = DamageSmokeZenLargeEffect_Startup_VA;
	GameObjectType_shutdown(DamageSmokeZenLargeEffectType_VA) = DamageSmokeZenLargeEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageSmokeZenLargeEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageSmokeZenLargeEffectType_VA) = 0u;
	GameObjectType_collect(DamageSmokeZenLargeEffectType_VA) = 0u;
	GameObjectType_version(DamageSmokeZenLargeEffectType_VA) = 0u;
	GameObjectType_flags(DamageSmokeZenLargeEffectType_VA) = 0u;
	GameObjectFamily_types(family)[70] = DamageSmokeZenLargeEffectType_VA;
	AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA) = 0u;
}

/* Returns the address 0x2254BC, where DamageSmokeEffect keeps the scene object it clones from;
   DamageSmokeEffect_Startup fills it and DamageSmokeEffect_Shutdown releases it. */
uint32_t DamageSmokeEffectSceneGet(void)
{
	return DamageSmokeEffectRecord_VA;
}

/* The DamageSmokeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, DamagesmokeText_VA);
	AttachedRecord_scene(DamageSmokeEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9D8Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageSmokeEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageSmokeEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DamageSmokeEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageSmokeEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageSmokeEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageSmokeEffect type (Effect 69), its asset damagesmoke: fills its GameObjectType and
   stores it in its family. */
void DamageSmokeEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeEffectType_VA) = DamageSmokeEffect_Startup_VA;
	GameObjectType_shutdown(DamageSmokeEffectType_VA) = DamageSmokeEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageSmokeEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageSmokeEffectType_VA) = 0u;
	GameObjectType_collect(DamageSmokeEffectType_VA) = 0u;
	GameObjectType_version(DamageSmokeEffectType_VA) = 0u;
	GameObjectType_flags(DamageSmokeEffectType_VA) = 0u;
	GameObjectFamily_types(family)[69] = DamageSmokeEffectType_VA;
	AttachedRecord_scene(DamageSmokeEffectRecord_VA) = 0u;
}

/* Returns the address 0x22550C, where DamageSmokeZenSmallEffect keeps the scene object it clones from;
   DamageSmokeZenSmallEffect_Startup fills it and DamageSmokeZenSmallEffect_Shutdown releases it. */
uint32_t DamageSmokeZenSmallEffectSceneGet(void)
{
	return DamageSmokeZenSmallEffectRecord_VA;
}

/* The DamageSmokeZenSmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeZenSmallEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, DamagesmokeZenSmallText_VA);
	AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9E4Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageSmokeZenSmallEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageSmokeZenSmallEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t DamageSmokeZenSmallEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageSmokeZenSmallEffect type (Effect 68), its asset damagesmoke_zen_small: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeZenSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeZenSmallEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeZenSmallEffectType_VA) = DamageSmokeZenSmallEffect_Startup_VA;
	GameObjectType_shutdown(DamageSmokeZenSmallEffectType_VA) = DamageSmokeZenSmallEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageSmokeZenSmallEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageSmokeZenSmallEffectType_VA) = 0u;
	GameObjectType_collect(DamageSmokeZenSmallEffectType_VA) = 0u;
	GameObjectType_version(DamageSmokeZenSmallEffectType_VA) = 0u;
	GameObjectType_flags(DamageSmokeZenSmallEffectType_VA) = 0u;
	GameObjectFamily_types(family)[68] = DamageSmokeZenSmallEffectType_VA;
	AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA) = 0u;
}

/* Returns the address 0x22555C, where DamageFireEffect keeps the scene object it clones from;
   DamageFireEffect_Startup fills it and DamageFireEffect_Shutdown releases it. */
uint32_t DamageFireEffectSceneGet(void)
{
	return DamageFireEffectRecord_VA;
}

/* The DamageFireEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageFireEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, FXDamagefireText_VA);
	AttachedRecord_scene(DamageFireEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9F0Eu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(DamageFireEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The DamageFireEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DamageFireEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(DamageFireEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(DamageFireEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DamageFireEffect type (Effect 67), its asset FX_damagefire: fills its GameObjectType and
   stores it in its family. */
void DamageFireEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageFireEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageFireEffectType_VA) = DamageFireEffect_Startup_VA;
	GameObjectType_shutdown(DamageFireEffectType_VA) = DamageFireEffect_Shutdown_VA;
	GameObjectType_state_machine(DamageFireEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(DamageFireEffectType_VA) = 0u;
	GameObjectType_collect(DamageFireEffectType_VA) = 0u;
	GameObjectType_version(DamageFireEffectType_VA) = 0u;
	GameObjectType_flags(DamageFireEffectType_VA) = 0u;
	GameObjectFamily_types(family)[67] = DamageFireEffectType_VA;
	AttachedRecord_scene(DamageFireEffectRecord_VA) = 0u;
}

/* Returns the address 0x2255AC, where SparksEffect keeps the scene object it clones from;
   SparksEffect_Startup fills it and SparksEffect_Shutdown releases it. */
uint32_t SparksEffectSceneGet(void)
{
	return SparksEffectRecord_VA;
}

/* The SparksEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SparksEffect_Startup(void)
{
	uint32_t result = 0, scene = 0;

	scene = vcObjectGet(0xBu, FXSparksText_VA);
	AttachedRecord_scene(SparksEffectRecord_VA) = scene;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9FCEu, 3, scene, 0x2004u, 0u);
	result = g_eax;
	AttachedRecord_life(SparksEffectRecord_VA) = 0xFFFFFFFFu;
	return result;
}

/* The SparksEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SparksEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = AttachedRecord_scene(SparksEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	AttachedRecord_scene(SparksEffectRecord_VA) = 0u;
	return result;
}

/* Registers the SparksEffect type (Effect 66), its asset FX_sparks: fills its GameObjectType and stores
   it in its family. */
void SparksEffect_Register(uint32_t family)
{
	GameObjectType_size(SparksEffectType_VA) = 0x60u;
	GameObjectType_startup(SparksEffectType_VA) = SparksEffect_Startup_VA;
	GameObjectType_shutdown(SparksEffectType_VA) = SparksEffect_Shutdown_VA;
	GameObjectType_state_machine(SparksEffectType_VA) = AttachedEffectStateMachine_VA;
	GameObjectType_load(SparksEffectType_VA) = 0u;
	GameObjectType_collect(SparksEffectType_VA) = 0u;
	GameObjectType_version(SparksEffectType_VA) = 0u;
	GameObjectType_flags(SparksEffectType_VA) = 0u;
	GameObjectFamily_types(family)[66] = SparksEffectType_VA;
	AttachedRecord_scene(SparksEffectRecord_VA) = 0u;
}

/* Returns the address 0x225600, where DustFlybyEffect keeps the scene object it clones from;
   DustFlybyEffect_Startup fills it and DustFlybyEffect_Shutdown releases it. */
uint32_t DustFlybyEffectSceneGet(void)
{
	return DustFlybyEffectRecord_VA;
}

/* The DustFlybyEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DustFlybyEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = BurstRecord_scene(DustFlybyEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	BurstRecord_scene(DustFlybyEffectRecord_VA) = 0u;
	return result;
}

/* The DustFlybyEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DustFlybyEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxDustFlybyText_VA);
	BurstRecord_scene(DustFlybyEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	result = BurstRecord_scene(DustFlybyEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(DustFlybyEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (!(rate < t1))
	{
		result = x87_ftol((double)vcParticleSystem_rate(particle_system));
		BurstRecord_burst_count(DustFlybyEffectRecord_VA) = result;
	}
	else
		BurstRecord_burst_count(DustFlybyEffectRecord_VA) = 1u;
	vcParticleSystem_rate(particle_system) = 0.0f;
	BurstRecord_sound_count(DustFlybyEffectRecord_VA) = 0u;
	return result;
}

/* Registers the DustFlybyEffect type (Effect 65), its asset fx_dust_flyby: fills its GameObjectType and
   stores it in its family. */
void DustFlybyEffect_Register(uint32_t family)
{
	GameObjectType_size(DustFlybyEffectType_VA) = 0x5Cu;
	GameObjectType_startup(DustFlybyEffectType_VA) = DustFlybyEffect_Startup_VA;
	GameObjectType_shutdown(DustFlybyEffectType_VA) = DustFlybyEffect_Shutdown_VA;
	GameObjectType_state_machine(DustFlybyEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(DustFlybyEffectType_VA) = 0u;
	GameObjectType_collect(DustFlybyEffectType_VA) = 0u;
	GameObjectType_version(DustFlybyEffectType_VA) = 0u;
	GameObjectType_flags(DustFlybyEffectType_VA) = 0u;
	GameObjectFamily_types(family)[65] = DustFlybyEffectType_VA;
	BurstRecord_scene(DustFlybyEffectRecord_VA) = 0u;
}

/* Returns the address 0x225698, where VeritechBulletsEffect keeps the scene object it clones from;
   VeritechBulletsEffect_Startup fills it and VeritechBulletsEffect_Shutdown releases it. */
uint32_t VeritechBulletsEffectSceneGet(void)
{
	return VeritechBulletsEffectRecord_VA;
}

/* The VeritechBulletsEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t VeritechBulletsEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = BurstRecord_scene(VeritechBulletsEffectRecord_VA);
	if (result != 0u)
	{
		g_eax = result;
		result = vcObjectRelease(result);
		BurstRecord_scene(VeritechBulletsEffectRecord_VA) = 0u;
	}
	return result;
}

/* The VeritechBulletsEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t VeritechBulletsEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, VeritechBulletsText_VA);
	BurstRecord_scene(VeritechBulletsEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	result = BurstRecord_scene(VeritechBulletsEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(VeritechBulletsEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (!(rate < t1))
	{
		result = x87_ftol((double)vcParticleSystem_rate(particle_system));
		BurstRecord_burst_count(VeritechBulletsEffectRecord_VA) = result;
	}
	else
		BurstRecord_burst_count(VeritechBulletsEffectRecord_VA) = 1u;
	vcParticleSystem_rate(particle_system) = 0.0f;
	BurstRecord_sound_count(VeritechBulletsEffectRecord_VA) = 0u;
	return result;
}

/* Registers the VeritechBulletsEffect type (Effect 64), its asset veritech_bullets: fills its
   GameObjectType and stores it in its family. */
void VeritechBulletsEffect_Register(uint32_t family)
{
	GameObjectType_size(VeritechBulletsEffectType_VA) = 0x5Cu;
	GameObjectType_startup(VeritechBulletsEffectType_VA) = VeritechBulletsEffect_Startup_VA;
	GameObjectType_shutdown(VeritechBulletsEffectType_VA) = VeritechBulletsEffect_Shutdown_VA;
	GameObjectType_state_machine(VeritechBulletsEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(VeritechBulletsEffectType_VA) = 0u;
	GameObjectType_collect(VeritechBulletsEffectType_VA) = 0u;
	GameObjectType_version(VeritechBulletsEffectType_VA) = 0u;
	GameObjectType_flags(VeritechBulletsEffectType_VA) = 0u;
	GameObjectFamily_types(family)[64] = VeritechBulletsEffectType_VA;
	BurstRecord_scene(VeritechBulletsEffectRecord_VA) = 0u;
}

/* Returns the address 0x225730, where CrateExplosionEffect keeps the scene object it clones from;
   CrateExplosionEffect_Startup fills it and CrateExplosionEffect_Shutdown releases it. */
uint32_t CrateExplosionEffectSceneGet(void)
{
	return CrateExplosionEffectRecord_VA;
}

/* The CrateExplosionEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CrateExplosionEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(CrateExplosionEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(CrateExplosionEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(CrateExplosionEffectRecord_VA));
}

/* The CrateExplosionEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CrateExplosionEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, CrateExplosionText_VA);
	BurstRecord_scene(CrateExplosionEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(CrateExplosionEffectRecord_VA), 4u, CrateExplosionEffectExplosion4WavText_VA, 0x437A0000u, 0x43C80000u);
	result = BurstRecord_scene(CrateExplosionEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(CrateExplosionEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(CrateExplosionEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(CrateExplosionEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the CrateExplosionEffect type (Effect 63), its asset crate_explosion: fills its
   GameObjectType and stores it in its family. */
void CrateExplosionEffect_Register(uint32_t family)
{
	GameObjectType_size(CrateExplosionEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CrateExplosionEffectType_VA) = CrateExplosionEffect_Startup_VA;
	GameObjectType_shutdown(CrateExplosionEffectType_VA) = CrateExplosionEffect_Shutdown_VA;
	GameObjectType_state_machine(CrateExplosionEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(CrateExplosionEffectType_VA) = 0u;
	GameObjectType_collect(CrateExplosionEffectType_VA) = 0u;
	GameObjectType_version(CrateExplosionEffectType_VA) = 0u;
	GameObjectType_flags(CrateExplosionEffectType_VA) = 0u;
	GameObjectFamily_types(family)[63] = CrateExplosionEffectType_VA;
	BurstRecord_scene(CrateExplosionEffectRecord_VA) = 0u;
}

/* Returns the address 0x2257C8, where CyclopsExplosionEffect keeps the scene object it clones from;
   CyclopsExplosionEffect_Startup fills it and CyclopsExplosionEffect_Shutdown releases it. */
uint32_t CyclopsExplosionEffectSceneGet(void)
{
	return CyclopsExplosionEffectRecord_VA;
}

/* The CyclopsExplosionEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsExplosionEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(CyclopsExplosionEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(CyclopsExplosionEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(CyclopsExplosionEffectRecord_VA));
}

/* The CyclopsExplosionEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsExplosionEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxExplosionCyclopsText_VA);
	BurstRecord_scene(CyclopsExplosionEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(CyclopsExplosionEffectRecord_VA), 4u, CyclopsExplosionEffectExplosion4WavText_VA, 0x437A0000u, 0x43C80000u);
	result = BurstRecord_scene(CyclopsExplosionEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(CyclopsExplosionEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(CyclopsExplosionEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(CyclopsExplosionEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the CyclopsExplosionEffect type (Effect 62), its asset fx_explosion_cyclops: fills its
   GameObjectType and stores it in its family. */
void CyclopsExplosionEffect_Register(uint32_t family)
{
	GameObjectType_size(CyclopsExplosionEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CyclopsExplosionEffectType_VA) = CyclopsExplosionEffect_Startup_VA;
	GameObjectType_shutdown(CyclopsExplosionEffectType_VA) = CyclopsExplosionEffect_Shutdown_VA;
	GameObjectType_state_machine(CyclopsExplosionEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(CyclopsExplosionEffectType_VA) = 0u;
	GameObjectType_collect(CyclopsExplosionEffectType_VA) = 0u;
	GameObjectType_version(CyclopsExplosionEffectType_VA) = 0u;
	GameObjectType_flags(CyclopsExplosionEffectType_VA) = 0u;
	GameObjectFamily_types(family)[62] = CyclopsExplosionEffectType_VA;
	BurstRecord_scene(CyclopsExplosionEffectRecord_VA) = 0u;
}

/* Returns the address 0x225860, where Explosion01LargeEffect keeps the scene object it clones from;
   Explosion01LargeEffect_Startup fills it and Explosion01LargeEffect_Shutdown releases it. */
uint32_t Explosion01LargeEffectSceneGet(void)
{
	return Explosion01LargeEffectRecord_VA;
}

/* The Explosion01LargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01LargeEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(Explosion01LargeEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(Explosion01LargeEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(Explosion01LargeEffectRecord_VA));
}

/* The Explosion01LargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01LargeEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXExplosion01LargeText_VA);
	BurstRecord_scene(Explosion01LargeEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(Explosion01LargeEffectRecord_VA), 4u, Explosion01LargeEffectExplosion4WavText_VA, 0x437A0000u, 0x43C80000u);
	result = BurstRecord_scene(Explosion01LargeEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(Explosion01LargeEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(Explosion01LargeEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(Explosion01LargeEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the Explosion01LargeEffect type (Effect 61), its asset FX_explosion_01_large: fills its
   GameObjectType and stores it in its family. */
void Explosion01LargeEffect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01LargeEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01LargeEffectType_VA) = Explosion01LargeEffect_Startup_VA;
	GameObjectType_shutdown(Explosion01LargeEffectType_VA) = Explosion01LargeEffect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01LargeEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(Explosion01LargeEffectType_VA) = 0u;
	GameObjectType_collect(Explosion01LargeEffectType_VA) = 0u;
	GameObjectType_version(Explosion01LargeEffectType_VA) = 0u;
	GameObjectType_flags(Explosion01LargeEffectType_VA) = 0u;
	GameObjectFamily_types(family)[61] = Explosion01LargeEffectType_VA;
	BurstRecord_scene(Explosion01LargeEffectRecord_VA) = 0u;
}

/* Returns the address 0x2258F8, where Explosion01MedEffect keeps the scene object it clones from;
   Explosion01MedEffect_Startup fills it and Explosion01MedEffect_Shutdown releases it. */
uint32_t Explosion01MedEffectSceneGet(void)
{
	return Explosion01MedEffectRecord_VA;
}

/* The Explosion01MedEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01MedEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(Explosion01MedEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(Explosion01MedEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(Explosion01MedEffectRecord_VA));
}

/* The Explosion01MedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01MedEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXExplosion01MedText_VA);
	BurstRecord_scene(Explosion01MedEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(Explosion01MedEffectRecord_VA), 4u, Explosion01MedEffectExplosion4WavText_VA, 0x437A0000u, 0x43C80000u);
	result = BurstRecord_scene(Explosion01MedEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(Explosion01MedEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(Explosion01MedEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(Explosion01MedEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the Explosion01MedEffect type (Effect 60), its asset FX_explosion_01_med: fills its
   GameObjectType and stores it in its family. */
void Explosion01MedEffect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01MedEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01MedEffectType_VA) = Explosion01MedEffect_Startup_VA;
	GameObjectType_shutdown(Explosion01MedEffectType_VA) = Explosion01MedEffect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01MedEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(Explosion01MedEffectType_VA) = 0u;
	GameObjectType_collect(Explosion01MedEffectType_VA) = 0u;
	GameObjectType_version(Explosion01MedEffectType_VA) = 0u;
	GameObjectType_flags(Explosion01MedEffectType_VA) = 0u;
	GameObjectFamily_types(family)[60] = Explosion01MedEffectType_VA;
	BurstRecord_scene(Explosion01MedEffectRecord_VA) = 0u;
}

/* Returns the address 0x225990, where Explosion01Effect keeps the scene object it clones from;
   Explosion01Effect_Startup fills it and Explosion01Effect_Shutdown releases it. */
uint32_t Explosion01EffectSceneGet(void)
{
	return Explosion01EffectRecord_VA;
}

/* The Explosion01Effect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Explosion01Effect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(Explosion01EffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(Explosion01EffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(Explosion01EffectRecord_VA));
}

/* The Explosion01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01Effect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXExplosion01Text_VA);
	BurstRecord_scene(Explosion01EffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(Explosion01EffectRecord_VA), 4u, Explosion01EffectExplosion4WavText_VA, 0x437A0000u, 0x43C80000u);
	result = BurstRecord_scene(Explosion01EffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(Explosion01EffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(Explosion01EffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(Explosion01EffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the Explosion01Effect type (Effect 59), its asset FX_explosion_01: fills its GameObjectType
   and stores it in its family. */
void Explosion01Effect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01EffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01EffectType_VA) = Explosion01Effect_Startup_VA;
	GameObjectType_shutdown(Explosion01EffectType_VA) = Explosion01Effect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01EffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(Explosion01EffectType_VA) = 0u;
	GameObjectType_collect(Explosion01EffectType_VA) = 0u;
	GameObjectType_version(Explosion01EffectType_VA) = 0u;
	GameObjectType_flags(Explosion01EffectType_VA) = 0u;
	GameObjectFamily_types(family)[59] = Explosion01EffectType_VA;
	BurstRecord_scene(Explosion01EffectRecord_VA) = 0u;
}

/* Returns the address 0x225A28, where FootDustEffect keeps the scene object it clones from;
   FootDustEffect_Startup fills it and FootDustEffect_Shutdown releases it. */
uint32_t FootDustEffectSceneGet(void)
{
	return FootDustEffectRecord_VA;
}

/* The FootDustEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t FootDustEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = BurstRecord_scene(FootDustEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	BurstRecord_scene(FootDustEffectRecord_VA) = 0u;
	return result;
}

/* The FootDustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FootDustEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxFootDustText_VA);
	BurstRecord_scene(FootDustEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	result = BurstRecord_scene(FootDustEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(FootDustEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (!(rate < t1))
	{
		result = x87_ftol((double)vcParticleSystem_rate(particle_system));
		BurstRecord_burst_count(FootDustEffectRecord_VA) = result;
	}
	else
		BurstRecord_burst_count(FootDustEffectRecord_VA) = 1u;
	vcParticleSystem_rate(particle_system) = 0.0f;
	BurstRecord_sound_count(FootDustEffectRecord_VA) = 0u;
	return result;
}

/* Registers the FootDustEffect type (Effect 58), its asset fx_foot_dust: fills its GameObjectType and
   stores it in its family. */
void FootDustEffect_Register(uint32_t family)
{
	GameObjectType_size(FootDustEffectType_VA) = 0x5Cu;
	GameObjectType_startup(FootDustEffectType_VA) = FootDustEffect_Startup_VA;
	GameObjectType_shutdown(FootDustEffectType_VA) = FootDustEffect_Shutdown_VA;
	GameObjectType_state_machine(FootDustEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(FootDustEffectType_VA) = 0u;
	GameObjectType_collect(FootDustEffectType_VA) = 0u;
	GameObjectType_version(FootDustEffectType_VA) = 0u;
	GameObjectType_flags(FootDustEffectType_VA) = 0u;
	GameObjectFamily_types(family)[58] = FootDustEffectType_VA;
	BurstRecord_scene(FootDustEffectRecord_VA) = 0u;
}

/* Returns the address 0x225AC0, where SmokeLightEffect keeps the scene object it clones from;
   SmokeLightEffect_Startup fills it and SmokeLightEffect_Shutdown releases it. */
uint32_t SmokeLightEffectSceneGet(void)
{
	return SmokeLightEffectRecord_VA;
}

/* The SmokeLightEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SmokeLightEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = BurstRecord_scene(SmokeLightEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	BurstRecord_scene(SmokeLightEffectRecord_VA) = 0u;
	return result;
}

/* The SmokeLightEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SmokeLightEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXSmokeLightText_VA);
	BurstRecord_scene(SmokeLightEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	result = BurstRecord_scene(SmokeLightEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(SmokeLightEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (!(rate < t1))
	{
		result = x87_ftol((double)vcParticleSystem_rate(particle_system));
		BurstRecord_burst_count(SmokeLightEffectRecord_VA) = result;
	}
	else
		BurstRecord_burst_count(SmokeLightEffectRecord_VA) = 1u;
	vcParticleSystem_rate(particle_system) = 0.0f;
	BurstRecord_sound_count(SmokeLightEffectRecord_VA) = 0u;
	return result;
}

/* Registers the SmokeLightEffect type (Effect 57), its asset FX_Smoke light: fills its GameObjectType
   and stores it in its family. */
void SmokeLightEffect_Register(uint32_t family)
{
	GameObjectType_size(SmokeLightEffectType_VA) = 0x5Cu;
	GameObjectType_startup(SmokeLightEffectType_VA) = SmokeLightEffect_Startup_VA;
	GameObjectType_shutdown(SmokeLightEffectType_VA) = SmokeLightEffect_Shutdown_VA;
	GameObjectType_state_machine(SmokeLightEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(SmokeLightEffectType_VA) = 0u;
	GameObjectType_collect(SmokeLightEffectType_VA) = 0u;
	GameObjectType_version(SmokeLightEffectType_VA) = 0u;
	GameObjectType_flags(SmokeLightEffectType_VA) = 0u;
	GameObjectFamily_types(family)[57] = SmokeLightEffectType_VA;
	BurstRecord_scene(SmokeLightEffectRecord_VA) = 0u;
}

/* Returns the address 0x225B58, where RockChunksEffect keeps the scene object it clones from;
   RockChunksEffect_Startup fills it and RockChunksEffect_Shutdown releases it. */
uint32_t RockChunksEffectSceneGet(void)
{
	return RockChunksEffectRecord_VA;
}

/* The RockChunksEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t RockChunksEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(RockChunksEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(RockChunksEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(RockChunksEffectRecord_VA));
}

/* The RockChunksEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RockChunksEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxRockChunksText_VA);
	BurstRecord_scene(RockChunksEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(RockChunksEffectRecord_VA), 4u, RockChunksEffectLaserhitWavText_VA, 0x42480000u, 0x43960000u);
	result = BurstRecord_scene(RockChunksEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(RockChunksEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(RockChunksEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(RockChunksEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the RockChunksEffect type (Effect 56), its asset fx_rock_chunks: fills its GameObjectType
   and stores it in its family. */
void RockChunksEffect_Register(uint32_t family)
{
	GameObjectType_size(RockChunksEffectType_VA) = 0x5Cu;
	GameObjectType_startup(RockChunksEffectType_VA) = RockChunksEffect_Startup_VA;
	GameObjectType_shutdown(RockChunksEffectType_VA) = RockChunksEffect_Shutdown_VA;
	GameObjectType_state_machine(RockChunksEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(RockChunksEffectType_VA) = 0u;
	GameObjectType_collect(RockChunksEffectType_VA) = 0u;
	GameObjectType_version(RockChunksEffectType_VA) = 0u;
	GameObjectType_flags(RockChunksEffectType_VA) = 0u;
	GameObjectFamily_types(family)[56] = RockChunksEffectType_VA;
	BurstRecord_scene(RockChunksEffectRecord_VA) = 0u;
}

/* Returns the address 0x225BF0, where WaterSplashEffect keeps the scene object it clones from;
   WaterSplashEffect_Startup fills it and WaterSplashEffect_Shutdown releases it. */
uint32_t WaterSplashEffectSceneGet(void)
{
	return WaterSplashEffectRecord_VA;
}

/* The WaterSplashEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t WaterSplashEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(WaterSplashEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(WaterSplashEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(WaterSplashEffectRecord_VA));
}

/* The WaterSplashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t WaterSplashEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxWaterSplash01Text_VA);
	BurstRecord_scene(WaterSplashEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(WaterSplashEffectRecord_VA), 4u, WaterSplashEffectLaserhitWavText_VA, 0x42480000u, 0x43960000u);
	result = BurstRecord_scene(WaterSplashEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(WaterSplashEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(WaterSplashEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(WaterSplashEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the WaterSplashEffect type (Effect 55), its asset fx_water_splash01: fills its
   GameObjectType and stores it in its family. */
void WaterSplashEffect_Register(uint32_t family)
{
	GameObjectType_size(WaterSplashEffectType_VA) = 0x5Cu;
	GameObjectType_startup(WaterSplashEffectType_VA) = WaterSplashEffect_Startup_VA;
	GameObjectType_shutdown(WaterSplashEffectType_VA) = WaterSplashEffect_Shutdown_VA;
	GameObjectType_state_machine(WaterSplashEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(WaterSplashEffectType_VA) = 0u;
	GameObjectType_collect(WaterSplashEffectType_VA) = 0u;
	GameObjectType_version(WaterSplashEffectType_VA) = 0u;
	GameObjectType_flags(WaterSplashEffectType_VA) = 0u;
	GameObjectFamily_types(family)[55] = WaterSplashEffectType_VA;
	BurstRecord_scene(WaterSplashEffectRecord_VA) = 0u;
}

/* Returns the address 0x225C88, where DustLaserHitEffect keeps the scene object it clones from;
   DustLaserHitEffect_Startup fills it and DustLaserHitEffect_Shutdown releases it. */
uint32_t DustLaserHitEffectSceneGet(void)
{
	return DustLaserHitEffectRecord_VA;
}

/* The DustLaserHitEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DustLaserHitEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(DustLaserHitEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(DustLaserHitEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(DustLaserHitEffectRecord_VA));
}

/* The DustLaserHitEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DustLaserHitEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FxDustLaserHitText_VA);
	BurstRecord_scene(DustLaserHitEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(DustLaserHitEffectRecord_VA), 4u, DustLaserHitEffectLaserhitWavText_VA, 0x42480000u, 0x43960000u);
	result = BurstRecord_scene(DustLaserHitEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(DustLaserHitEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(DustLaserHitEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(DustLaserHitEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the DustLaserHitEffect type (Effect 54), its asset fx_dust_laser_hit: fills its
   GameObjectType and stores it in its family. */
void DustLaserHitEffect_Register(uint32_t family)
{
	GameObjectType_size(DustLaserHitEffectType_VA) = 0x5Cu;
	GameObjectType_startup(DustLaserHitEffectType_VA) = DustLaserHitEffect_Startup_VA;
	GameObjectType_shutdown(DustLaserHitEffectType_VA) = DustLaserHitEffect_Shutdown_VA;
	GameObjectType_state_machine(DustLaserHitEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(DustLaserHitEffectType_VA) = 0u;
	GameObjectType_collect(DustLaserHitEffectType_VA) = 0u;
	GameObjectType_version(DustLaserHitEffectType_VA) = 0u;
	GameObjectType_flags(DustLaserHitEffectType_VA) = 0u;
	GameObjectFamily_types(family)[54] = DustLaserHitEffectType_VA;
	BurstRecord_scene(DustLaserHitEffectRecord_VA) = 0u;
}

/* Returns the address 0x225D20, where HitSpotBlueEffect keeps the scene object it clones from;
   HitSpotBlueEffect_Startup fills it and HitSpotBlueEffect_Shutdown releases it. */
uint32_t HitSpotBlueEffectSceneGet(void)
{
	return HitSpotBlueEffectRecord_VA;
}

/* The HitSpotBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HitSpotBlueEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(HitSpotBlueEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(HitSpotBlueEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(HitSpotBlueEffectRecord_VA));
}

/* The HitSpotBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HitSpotBlueEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXHitSpotBlueText_VA);
	BurstRecord_scene(HitSpotBlueEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(HitSpotBlueEffectRecord_VA), 4u, HitSpotBlueEffectLaserhitWavText_VA, 0x42C80000u, 0x43480000u);
	result = BurstRecord_scene(HitSpotBlueEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(HitSpotBlueEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(HitSpotBlueEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(HitSpotBlueEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the HitSpotBlueEffect type (Effect 53), its asset FX_HitSpot_blue: fills its GameObjectType
   and stores it in its family. */
void HitSpotBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(HitSpotBlueEffectType_VA) = 0x5Cu;
	GameObjectType_startup(HitSpotBlueEffectType_VA) = HitSpotBlueEffect_Startup_VA;
	GameObjectType_shutdown(HitSpotBlueEffectType_VA) = HitSpotBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(HitSpotBlueEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(HitSpotBlueEffectType_VA) = 0u;
	GameObjectType_collect(HitSpotBlueEffectType_VA) = 0u;
	GameObjectType_version(HitSpotBlueEffectType_VA) = 0u;
	GameObjectType_flags(HitSpotBlueEffectType_VA) = 0u;
	GameObjectFamily_types(family)[53] = HitSpotBlueEffectType_VA;
	BurstRecord_scene(HitSpotBlueEffectRecord_VA) = 0u;
}

/* Returns the address 0x225DB8, where HitSpotRedEffect keeps the scene object it clones from;
   HitSpotRedEffect_Startup fills it and HitSpotRedEffect_Shutdown releases it. */
uint32_t HitSpotRedEffectSceneGet(void)
{
	return HitSpotRedEffectRecord_VA;
}

/* The HitSpotRedEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HitSpotRedEffect_Shutdown(void)
{
	uint32_t scene = 0;

	scene = BurstRecord_scene(HitSpotRedEffectRecord_VA);
	if (scene != 0u)
	{
		vcObjectRelease(scene);
		BurstRecord_scene(HitSpotRedEffectRecord_VA) = 0u;
	}
	return vcObjectListRelease(BurstRecord_sounds_VA(HitSpotRedEffectRecord_VA));
}

/* The HitSpotRedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HitSpotRedEffect_Startup(void)
{
	uint32_t particle_system = 0, result = 0, scene = 0, vc_class = 0;
	double rate = 0, t1 = 0;

	scene = vcObjectGet(0xBu, FXHitSpotRedText_VA);
	BurstRecord_scene(HitSpotRedEffectRecord_VA) = scene;
	vcSceneObjectChangeFlags(scene, 0u, 4u);
	vcObjectListCreate(BurstRecord_sounds_VA(HitSpotRedEffectRecord_VA), 4u, HitSpotRedEffectLaserhitWavText_VA, 0x42C80000u, 0x43480000u);
	result = BurstRecord_scene(HitSpotRedEffectRecord_VA);
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vc_class = vcClassByType(((uint16_t)(BurstRecord_scene(HitSpotRedEffectRecord_VA) >> 16)));
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
		particle_system = result;
	}
	else
		particle_system = vcObjectCacheData;
	if (particle_system == 0u)
		return result;
	rate = (double)vcParticleSystem_rate(particle_system);
	t1 = 1.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(rate, t1, 0u);
	if (rate < t1)
	{
		BurstRecord_burst_count(HitSpotRedEffectRecord_VA) = 1u;
		vcParticleSystem_rate(particle_system) = 0.0f;
		return result;
	}
	result = x87_ftol((double)vcParticleSystem_rate(particle_system));
	BurstRecord_burst_count(HitSpotRedEffectRecord_VA) = result;
	vcParticleSystem_rate(particle_system) = 0.0f;
	return result;
}

/* Registers the HitSpotRedEffect type (Effect 52), its asset FX_HitSpot_red: fills its GameObjectType
   and stores it in its family. */
void HitSpotRedEffect_Register(uint32_t family)
{
	GameObjectType_size(HitSpotRedEffectType_VA) = 0x5Cu;
	GameObjectType_startup(HitSpotRedEffectType_VA) = HitSpotRedEffect_Startup_VA;
	GameObjectType_shutdown(HitSpotRedEffectType_VA) = HitSpotRedEffect_Shutdown_VA;
	GameObjectType_state_machine(HitSpotRedEffectType_VA) = BurstEffectStateMachine_VA;
	GameObjectType_load(HitSpotRedEffectType_VA) = 0u;
	GameObjectType_collect(HitSpotRedEffectType_VA) = 0u;
	GameObjectType_version(HitSpotRedEffectType_VA) = 0u;
	GameObjectType_flags(HitSpotRedEffectType_VA) = 0u;
	GameObjectFamily_types(family)[52] = HitSpotRedEffectType_VA;
	BurstRecord_scene(HitSpotRedEffectRecord_VA) = 0u;
}

/* Returns the address 0x225E4C, where ZenCruiserTurret1MuzzleEffect keeps the list of scene objects it
   clones from; ZenCruiserTurret1MuzzleEffect_Startup fills it and ZenCruiserTurret1MuzzleEffect_Shutdown
   releases it. */
uint32_t ZenCruiserTurret1MuzzleEffectSceneObjectsGet(void)
{
	return ZenCruiserTurret1MuzzleEffectRecord_VA;
}

/* The ZenCruiserTurret1MuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurret1MuzzleEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenCruiserTurret1MuzzleEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + ZenCruiserTurret1MuzzleEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The ZenCruiserTurret1MuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurret1MuzzleEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, ZenCruiserTurret1MuzzleEffectFXZenturretmuzzle01Text_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + ZenCruiserTurret1MuzzleEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(ZenCruiserTurret1MuzzleEffectRecord_VA) = count;
	MuzzleFlashRecord_life(ZenCruiserTurret1MuzzleEffectRecord_VA) = ZenCruiserTurret1MuzzleEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenCruiserTurret1MuzzleEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FB502u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the ZenCruiserTurret1MuzzleEffect type (Effect 51), its asset FX_zenturretmuzzle01:
   ZenCruiserTurret1CannonWeapon's: fills its GameObjectType and stores it in its family. */
void ZenCruiserTurret1MuzzleEffect_Register(uint32_t family)
{
	GameObjectType_load(ZenCruiserTurret1MuzzleEffectType_VA) = 0u;
	GameObjectType_collect(ZenCruiserTurret1MuzzleEffectType_VA) = 0u;
	GameObjectType_version(ZenCruiserTurret1MuzzleEffectType_VA) = 0u;
	GameObjectType_flags(ZenCruiserTurret1MuzzleEffectType_VA) = 0u;
	GameObjectType_size(ZenCruiserTurret1MuzzleEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenCruiserTurret1MuzzleEffectType_VA) = ZenCruiserTurret1MuzzleEffect_Startup_VA;
	GameObjectType_shutdown(ZenCruiserTurret1MuzzleEffectType_VA) = ZenCruiserTurret1MuzzleEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenCruiserTurret1MuzzleEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[51] = ZenCruiserTurret1MuzzleEffectType_VA;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurret1MuzzleEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurret1MuzzleEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurret1MuzzleEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurret1MuzzleEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurret1MuzzleEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x225EAC, where ZenDestroidMuzzleEffect keeps the list of scene objects it clones
   from; ZenDestroidMuzzleEffect_Startup fills it and ZenDestroidMuzzleEffect_Shutdown releases it. */
uint32_t ZenDestroidMuzzleEffectSceneObjectsGet(void)
{
	return ZenDestroidMuzzleEffectRecord_VA;
}

/* The ZenDestroidMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenDestroidMuzzleEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenDestroidMuzzleEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + ZenDestroidMuzzleEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The ZenDestroidMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenDestroidMuzzleEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FxZenDestriodMuzzleText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + ZenDestroidMuzzleEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(ZenDestroidMuzzleEffectRecord_VA) = count;
	MuzzleFlashRecord_life(ZenDestroidMuzzleEffectRecord_VA) = ZenDestroidMuzzleEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenDestroidMuzzleEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FB692u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the ZenDestroidMuzzleEffect type (Effect 50), its asset fx_zen_destriod_muzzle: fills its
   GameObjectType and stores it in its family. */
void ZenDestroidMuzzleEffect_Register(uint32_t family)
{
	GameObjectType_load(ZenDestroidMuzzleEffectType_VA) = 0u;
	GameObjectType_collect(ZenDestroidMuzzleEffectType_VA) = 0u;
	GameObjectType_version(ZenDestroidMuzzleEffectType_VA) = 0u;
	GameObjectType_flags(ZenDestroidMuzzleEffectType_VA) = 0u;
	GameObjectType_size(ZenDestroidMuzzleEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenDestroidMuzzleEffectType_VA) = ZenDestroidMuzzleEffect_Startup_VA;
	GameObjectType_shutdown(ZenDestroidMuzzleEffectType_VA) = ZenDestroidMuzzleEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenDestroidMuzzleEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[50] = ZenDestroidMuzzleEffectType_VA;
	MuzzleFlashRecord_scene_objects(ZenDestroidMuzzleEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(ZenDestroidMuzzleEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(ZenDestroidMuzzleEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(ZenDestroidMuzzleEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(ZenDestroidMuzzleEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x225F0C, where CyclopsTurretMuzzleEffect keeps the list of scene objects it
   clones from; CyclopsTurretMuzzleEffect_Startup fills it and CyclopsTurretMuzzleEffect_Shutdown
   releases it. */
uint32_t CyclopsTurretMuzzleEffectSceneObjectsGet(void)
{
	return CyclopsTurretMuzzleEffectRecord_VA;
}

/* The CyclopsTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsTurretMuzzleEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + CyclopsTurretMuzzleEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + CyclopsTurretMuzzleEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The CyclopsTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsTurretMuzzleEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FxCyclopsturretmuzzleText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + CyclopsTurretMuzzleEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(CyclopsTurretMuzzleEffectRecord_VA) = count;
	MuzzleFlashRecord_life(CyclopsTurretMuzzleEffectRecord_VA) = CyclopsTurretMuzzleEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + CyclopsTurretMuzzleEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FB822u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the CyclopsTurretMuzzleEffect type (Effect 49), its asset fx_cyclopsturretmuzzle: fills its
   GameObjectType and stores it in its family. */
void CyclopsTurretMuzzleEffect_Register(uint32_t family)
{
	GameObjectType_load(CyclopsTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_collect(CyclopsTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_version(CyclopsTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_flags(CyclopsTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_size(CyclopsTurretMuzzleEffectType_VA) = 0x70u;
	GameObjectType_startup(CyclopsTurretMuzzleEffectType_VA) = CyclopsTurretMuzzleEffect_Startup_VA;
	GameObjectType_shutdown(CyclopsTurretMuzzleEffectType_VA) = CyclopsTurretMuzzleEffect_Shutdown_VA;
	GameObjectType_state_machine(CyclopsTurretMuzzleEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[49] = CyclopsTurretMuzzleEffectType_VA;
	MuzzleFlashRecord_scene_objects(CyclopsTurretMuzzleEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(CyclopsTurretMuzzleEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(CyclopsTurretMuzzleEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(CyclopsTurretMuzzleEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(CyclopsTurretMuzzleEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x225F6C, where RDFTurretMuzzleEffect keeps the list of scene objects it clones
   from; RDFTurretMuzzleEffect_Startup fills it and RDFTurretMuzzleEffect_Shutdown releases it. */
uint32_t RDFTurretMuzzleEffectSceneObjectsGet(void)
{
	return RDFTurretMuzzleEffectRecord_VA;
}

/* The RDFTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t RDFTurretMuzzleEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + RDFTurretMuzzleEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + RDFTurretMuzzleEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The RDFTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFTurretMuzzleEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FxRdfturretmuzzleText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + RDFTurretMuzzleEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(RDFTurretMuzzleEffectRecord_VA) = count;
	MuzzleFlashRecord_life(RDFTurretMuzzleEffectRecord_VA) = RDFTurretMuzzleEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + RDFTurretMuzzleEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FB9B2u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the RDFTurretMuzzleEffect type (Effect 48), its asset fx_rdfturretmuzzle: fills its
   GameObjectType and stores it in its family. */
void RDFTurretMuzzleEffect_Register(uint32_t family)
{
	GameObjectType_load(RDFTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_collect(RDFTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_version(RDFTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_flags(RDFTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_size(RDFTurretMuzzleEffectType_VA) = 0x70u;
	GameObjectType_startup(RDFTurretMuzzleEffectType_VA) = RDFTurretMuzzleEffect_Startup_VA;
	GameObjectType_shutdown(RDFTurretMuzzleEffectType_VA) = RDFTurretMuzzleEffect_Shutdown_VA;
	GameObjectType_state_machine(RDFTurretMuzzleEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[48] = RDFTurretMuzzleEffectType_VA;
	MuzzleFlashRecord_scene_objects(RDFTurretMuzzleEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(RDFTurretMuzzleEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(RDFTurretMuzzleEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(RDFTurretMuzzleEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(RDFTurretMuzzleEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x225FCC, where MPASniperEffect keeps the list of scene objects it clones from;
   MPASniperEffect_Startup fills it and MPASniperEffect_Shutdown releases it. */
uint32_t MPASniperEffectSceneObjectsGet(void)
{
	return MPASniperEffectRecord_VA;
}

/* The MPASniperEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MPASniperEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MPASniperEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + MPASniperEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The MPASniperEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MPASniperEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FxMpaSniperText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + MPASniperEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(MPASniperEffectRecord_VA) = count;
	MuzzleFlashRecord_life(MPASniperEffectRecord_VA) = MPASniperEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MPASniperEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FBB42u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the MPASniperEffect type (Effect 47), its asset fx_mpa_sniper: fills its GameObjectType and
   stores it in its family. */
void MPASniperEffect_Register(uint32_t family)
{
	GameObjectType_load(MPASniperEffectType_VA) = 0u;
	GameObjectType_collect(MPASniperEffectType_VA) = 0u;
	GameObjectType_version(MPASniperEffectType_VA) = 0u;
	GameObjectType_flags(MPASniperEffectType_VA) = 0u;
	GameObjectType_size(MPASniperEffectType_VA) = 0x70u;
	GameObjectType_startup(MPASniperEffectType_VA) = MPASniperEffect_Startup_VA;
	GameObjectType_shutdown(MPASniperEffectType_VA) = MPASniperEffect_Shutdown_VA;
	GameObjectType_state_machine(MPASniperEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[47] = MPASniperEffectType_VA;
	MuzzleFlashRecord_scene_objects(MPASniperEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(MPASniperEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(MPASniperEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(MPASniperEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(MPASniperEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x22602C, where FPAMuzzleFlashEffect keeps the list of scene objects it clones
   from; FPAMuzzleFlashEffect_Startup fills it and FPAMuzzleFlashEffect_Shutdown releases it. */
uint32_t FPAMuzzleFlashEffectSceneObjectsGet(void)
{
	return FPAMuzzleFlashEffectRecord_VA;
}

/* The FPAMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPAMuzzleFlashEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + FPAMuzzleFlashEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + FPAMuzzleFlashEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The FPAMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAMuzzleFlashEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXFpaMuzzleFlashText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + FPAMuzzleFlashEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(FPAMuzzleFlashEffectRecord_VA) = count;
	MuzzleFlashRecord_life(FPAMuzzleFlashEffectRecord_VA) = FPAMuzzleFlashEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + FPAMuzzleFlashEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FBCD2u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the FPAMuzzleFlashEffect type (Effect 46), its asset FX_fpa_muzzle flash: fills its
   GameObjectType and stores it in its family. */
void FPAMuzzleFlashEffect_Register(uint32_t family)
{
	GameObjectType_load(FPAMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_collect(FPAMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_version(FPAMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_flags(FPAMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_size(FPAMuzzleFlashEffectType_VA) = 0x70u;
	GameObjectType_startup(FPAMuzzleFlashEffectType_VA) = FPAMuzzleFlashEffect_Startup_VA;
	GameObjectType_shutdown(FPAMuzzleFlashEffectType_VA) = FPAMuzzleFlashEffect_Shutdown_VA;
	GameObjectType_state_machine(FPAMuzzleFlashEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[46] = FPAMuzzleFlashEffectType_VA;
	MuzzleFlashRecord_scene_objects(FPAMuzzleFlashEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(FPAMuzzleFlashEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(FPAMuzzleFlashEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(FPAMuzzleFlashEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(FPAMuzzleFlashEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x22608C, where SpartanCannonEffect keeps the list of scene objects it clones
   from; SpartanCannonEffect_Startup fills it and SpartanCannonEffect_Shutdown releases it. */
uint32_t SpartanCannonEffectSceneObjectsGet(void)
{
	return SpartanCannonEffectRecord_VA;
}

/* The SpartanCannonEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SpartanCannonEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + SpartanCannonEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + SpartanCannonEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The SpartanCannonEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SpartanCannonEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXSpartanCannonText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + SpartanCannonEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(SpartanCannonEffectRecord_VA) = count;
	MuzzleFlashRecord_life(SpartanCannonEffectRecord_VA) = SpartanCannonEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + SpartanCannonEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FBE62u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the SpartanCannonEffect type (Effect 45), its asset FX_Spartan_Cannon: fills its
   GameObjectType and stores it in its family. */
void SpartanCannonEffect_Register(uint32_t family)
{
	GameObjectType_load(SpartanCannonEffectType_VA) = 0u;
	GameObjectType_collect(SpartanCannonEffectType_VA) = 0u;
	GameObjectType_version(SpartanCannonEffectType_VA) = 0u;
	GameObjectType_flags(SpartanCannonEffectType_VA) = 0u;
	GameObjectType_size(SpartanCannonEffectType_VA) = 0x70u;
	GameObjectType_startup(SpartanCannonEffectType_VA) = SpartanCannonEffect_Startup_VA;
	GameObjectType_shutdown(SpartanCannonEffectType_VA) = SpartanCannonEffect_Shutdown_VA;
	GameObjectType_state_machine(SpartanCannonEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[45] = SpartanCannonEffectType_VA;
	MuzzleFlashRecord_scene_objects(SpartanCannonEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(SpartanCannonEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(SpartanCannonEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(SpartanCannonEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(SpartanCannonEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x2260EC, where MakkArmLaserEffect keeps the list of scene objects it clones from;
   MakkArmLaserEffect_Startup fills it and MakkArmLaserEffect_Shutdown releases it. */
uint32_t MakkArmLaserEffectSceneObjectsGet(void)
{
	return MakkArmLaserEffectRecord_VA;
}

/* The MakkArmLaserEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MakkArmLaserEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MakkArmLaserEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + MakkArmLaserEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The MakkArmLaserEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MakkArmLaserEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXMakkArmLaserText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + MakkArmLaserEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(MakkArmLaserEffectRecord_VA) = count;
	MuzzleFlashRecord_life(MakkArmLaserEffectRecord_VA) = MakkArmLaserEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MakkArmLaserEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FBFF2u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the MakkArmLaserEffect type (Effect 44), its asset FX_makk_arm_laser: fills its
   GameObjectType and stores it in its family. */
void MakkArmLaserEffect_Register(uint32_t family)
{
	GameObjectType_load(MakkArmLaserEffectType_VA) = 0u;
	GameObjectType_collect(MakkArmLaserEffectType_VA) = 0u;
	GameObjectType_version(MakkArmLaserEffectType_VA) = 0u;
	GameObjectType_flags(MakkArmLaserEffectType_VA) = 0u;
	GameObjectType_size(MakkArmLaserEffectType_VA) = 0x70u;
	GameObjectType_startup(MakkArmLaserEffectType_VA) = MakkArmLaserEffect_Startup_VA;
	GameObjectType_shutdown(MakkArmLaserEffectType_VA) = MakkArmLaserEffect_Shutdown_VA;
	GameObjectType_state_machine(MakkArmLaserEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[44] = MakkArmLaserEffectType_VA;
	MuzzleFlashRecord_scene_objects(MakkArmLaserEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(MakkArmLaserEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(MakkArmLaserEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(MakkArmLaserEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(MakkArmLaserEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x22614C, where MakkCannonEffect keeps the list of scene objects it clones from;
   MakkCannonEffect_Startup fills it and MakkCannonEffect_Shutdown releases it. */
uint32_t MakkCannonEffectSceneObjectsGet(void)
{
	return MakkCannonEffectRecord_VA;
}

/* The MakkCannonEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MakkCannonEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MakkCannonEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + MakkCannonEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The MakkCannonEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MakkCannonEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXMakkCannonText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + MakkCannonEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(MakkCannonEffectRecord_VA) = count;
	MuzzleFlashRecord_life(MakkCannonEffectRecord_VA) = MakkCannonEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MakkCannonEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FC182u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the MakkCannonEffect type (Effect 43), its asset FX_Makk_Cannon: fills its GameObjectType
   and stores it in its family. */
void MakkCannonEffect_Register(uint32_t family)
{
	GameObjectType_load(MakkCannonEffectType_VA) = 0u;
	GameObjectType_collect(MakkCannonEffectType_VA) = 0u;
	GameObjectType_version(MakkCannonEffectType_VA) = 0u;
	GameObjectType_flags(MakkCannonEffectType_VA) = 0u;
	GameObjectType_size(MakkCannonEffectType_VA) = 0x70u;
	GameObjectType_startup(MakkCannonEffectType_VA) = MakkCannonEffect_Startup_VA;
	GameObjectType_shutdown(MakkCannonEffectType_VA) = MakkCannonEffect_Shutdown_VA;
	GameObjectType_state_machine(MakkCannonEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[43] = MakkCannonEffectType_VA;
	MuzzleFlashRecord_scene_objects(MakkCannonEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(MakkCannonEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(MakkCannonEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(MakkCannonEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(MakkCannonEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x2261AC, where ZenCruiserTurretMuzzleEffect keeps the list of scene objects it
   clones from; ZenCruiserTurretMuzzleEffect_Startup fills it and ZenCruiserTurretMuzzleEffect_Shutdown
   releases it. */
uint32_t ZenCruiserTurretMuzzleEffectSceneObjectsGet(void)
{
	return ZenCruiserTurretMuzzleEffectRecord_VA;
}

/* The ZenCruiserTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurretMuzzleEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenCruiserTurretMuzzleEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + ZenCruiserTurretMuzzleEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The ZenCruiserTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurretMuzzleEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, ZenCruiserTurretMuzzleEffectFXZenturretmuzzle01Text_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + ZenCruiserTurretMuzzleEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(ZenCruiserTurretMuzzleEffectRecord_VA) = count;
	MuzzleFlashRecord_life(ZenCruiserTurretMuzzleEffectRecord_VA) = ZenCruiserTurretMuzzleEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + ZenCruiserTurretMuzzleEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FC312u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the ZenCruiserTurretMuzzleEffect type (Effect 42), its asset FX_zenturretmuzzle01:
   ZenCruiserTurretCannonWeapon's: fills its GameObjectType and stores it in its family. */
void ZenCruiserTurretMuzzleEffect_Register(uint32_t family)
{
	GameObjectType_load(ZenCruiserTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_collect(ZenCruiserTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_version(ZenCruiserTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_flags(ZenCruiserTurretMuzzleEffectType_VA) = 0u;
	GameObjectType_size(ZenCruiserTurretMuzzleEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenCruiserTurretMuzzleEffectType_VA) = ZenCruiserTurretMuzzleEffect_Startup_VA;
	GameObjectType_shutdown(ZenCruiserTurretMuzzleEffectType_VA) = ZenCruiserTurretMuzzleEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenCruiserTurretMuzzleEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[42] = ZenCruiserTurretMuzzleEffectType_VA;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurretMuzzleEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurretMuzzleEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurretMuzzleEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurretMuzzleEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(ZenCruiserTurretMuzzleEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x22620C, where MuzzleFlashBlueEffect keeps the list of scene objects it clones
   from; MuzzleFlashBlueEffect_Startup fills it and MuzzleFlashBlueEffect_Shutdown releases it. */
uint32_t MuzzleFlashBlueEffectSceneObjectsGet(void)
{
	return MuzzleFlashBlueEffectRecord_VA;
}

/* The MuzzleFlashBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MuzzleFlashBlueEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MuzzleFlashBlueEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + MuzzleFlashBlueEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The MuzzleFlashBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MuzzleFlashBlueEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXMuzzleFlashBlue01Text_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + MuzzleFlashBlueEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(MuzzleFlashBlueEffectRecord_VA) = count;
	MuzzleFlashRecord_life(MuzzleFlashBlueEffectRecord_VA) = MuzzleFlashBlueEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + MuzzleFlashBlueEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FC4A2u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the MuzzleFlashBlueEffect type (Effect 41), its asset FX_muzzle_flash_blue01: fills its
   GameObjectType and stores it in its family. */
void MuzzleFlashBlueEffect_Register(uint32_t family)
{
	GameObjectType_load(MuzzleFlashBlueEffectType_VA) = 0u;
	GameObjectType_collect(MuzzleFlashBlueEffectType_VA) = 0u;
	GameObjectType_version(MuzzleFlashBlueEffectType_VA) = 0u;
	GameObjectType_flags(MuzzleFlashBlueEffectType_VA) = 0u;
	GameObjectType_size(MuzzleFlashBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(MuzzleFlashBlueEffectType_VA) = MuzzleFlashBlueEffect_Startup_VA;
	GameObjectType_shutdown(MuzzleFlashBlueEffectType_VA) = MuzzleFlashBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(MuzzleFlashBlueEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[41] = MuzzleFlashBlueEffectType_VA;
	MuzzleFlashRecord_scene_objects(MuzzleFlashBlueEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(MuzzleFlashBlueEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(MuzzleFlashBlueEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(MuzzleFlashBlueEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(MuzzleFlashBlueEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x22626C, where RDFDestroidMuzzleFlashEffect keeps the list of scene objects it
   clones from; RDFDestroidMuzzleFlashEffect_Startup fills it and RDFDestroidMuzzleFlashEffect_Shutdown
   releases it. */
uint32_t RDFDestroidMuzzleFlashEffectSceneObjectsGet(void)
{
	return RDFDestroidMuzzleFlashEffectRecord_VA;
}

/* The RDFDestroidMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t RDFDestroidMuzzleFlashEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + RDFDestroidMuzzleFlashEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + RDFDestroidMuzzleFlashEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The RDFDestroidMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFDestroidMuzzleFlashEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FxRdfDestriodMFlashText_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + RDFDestroidMuzzleFlashEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(RDFDestroidMuzzleFlashEffectRecord_VA) = count;
	MuzzleFlashRecord_life(RDFDestroidMuzzleFlashEffectRecord_VA) = RDFDestroidMuzzleFlashEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + RDFDestroidMuzzleFlashEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FC632u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the RDFDestroidMuzzleFlashEffect type (Effect 40), its asset fx_rdf_destriod_m_flash: fills
   its GameObjectType and stores it in its family. */
void RDFDestroidMuzzleFlashEffect_Register(uint32_t family)
{
	GameObjectType_load(RDFDestroidMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_collect(RDFDestroidMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_version(RDFDestroidMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_flags(RDFDestroidMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_size(RDFDestroidMuzzleFlashEffectType_VA) = 0x70u;
	GameObjectType_startup(RDFDestroidMuzzleFlashEffectType_VA) = RDFDestroidMuzzleFlashEffect_Startup_VA;
	GameObjectType_shutdown(RDFDestroidMuzzleFlashEffectType_VA) = RDFDestroidMuzzleFlashEffect_Shutdown_VA;
	GameObjectType_state_machine(RDFDestroidMuzzleFlashEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[40] = RDFDestroidMuzzleFlashEffectType_VA;
	MuzzleFlashRecord_scene_objects(RDFDestroidMuzzleFlashEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(RDFDestroidMuzzleFlashEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(RDFDestroidMuzzleFlashEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(RDFDestroidMuzzleFlashEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(RDFDestroidMuzzleFlashEffectRecord_VA)[4] = 0u;
}

/* Returns the address 0x2262CC, where VeritechMuzzleFlashEffect keeps the list of scene objects it
   clones from; VeritechMuzzleFlashEffect_Startup fills it and VeritechMuzzleFlashEffect_Shutdown
   releases it. */
uint32_t VeritechMuzzleFlashEffectSceneObjectsGet(void)
{
	return VeritechMuzzleFlashEffectRecord_VA;
}

/* The VeritechMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t VeritechMuzzleFlashEffect_Shutdown(void)
{
	uint32_t result = 0, slot_offset = 0;

	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + VeritechMuzzleFlashEffectRecord_VA);
		if (result != 0u)
		{
			g_eax = result;
			result = vcObjectRelease(result);
			MEM32(slot_offset + VeritechMuzzleFlashEffectRecord_VA) = 0u;
		}
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* The VeritechMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t VeritechMuzzleFlashEffect_Startup(void)
{
	uint32_t count = 0, i = 0, object_handle = 0, object_handle_2 = 0, result = 0, scene_export = 0, slot_offset = 0, vc_class = 0;

	object_handle = vcObjectGet(8u, FXVeritechMuzzleFlash00Text_VA);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			scene_export = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = scene_export;
		}
	}
	else
		scene_export = vcObjectCacheData;
	count = vcSceneExport_object_count(scene_export);
	if ((int32_t)count >= 5)
		count = 5u;
	i = 0u;
	if (count != 0u)
	{
		do
		{
			object_handle = vcObjectAddRef(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
			MEM32(i * 4u + VeritechMuzzleFlashEffectRecord_VA) = object_handle;
			i++;
		} while (i < count);
	}
	MuzzleFlashRecord_count(VeritechMuzzleFlashEffectRecord_VA) = count;
	MuzzleFlashRecord_life(VeritechMuzzleFlashEffectRecord_VA) = VeritechMuzzleFlashEffectLife_VA;
	vcObjectRelease(object_handle_2);
	slot_offset = 0u;
	do
	{
		result = MEM32(slot_offset + VeritechMuzzleFlashEffectRecord_VA);
		if (result != 0u)
			result = x86_call(vcSceneObjectSetFlags_entry, 0x000FC7C2u, 2, result, 0x16u);
		slot_offset += 4u;
	} while (slot_offset < 0x14u);
	return result;
}

/* Registers the VeritechMuzzleFlashEffect type (Effect 39), its asset FX_Veritech Muzzle Flash 00: fills
   its GameObjectType and stores it in its family. */
void VeritechMuzzleFlashEffect_Register(uint32_t family)
{
	GameObjectType_load(VeritechMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_collect(VeritechMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_version(VeritechMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_flags(VeritechMuzzleFlashEffectType_VA) = 0u;
	GameObjectType_size(VeritechMuzzleFlashEffectType_VA) = 0x70u;
	GameObjectType_startup(VeritechMuzzleFlashEffectType_VA) = VeritechMuzzleFlashEffect_Startup_VA;
	GameObjectType_shutdown(VeritechMuzzleFlashEffectType_VA) = VeritechMuzzleFlashEffect_Shutdown_VA;
	GameObjectType_state_machine(VeritechMuzzleFlashEffectType_VA) = MuzzleFlashEffect_StateMachine_VA;
	GameObjectFamily_types(family)[39] = VeritechMuzzleFlashEffectType_VA;
	MuzzleFlashRecord_scene_objects(VeritechMuzzleFlashEffectRecord_VA)[0] = 0u;
	MuzzleFlashRecord_scene_objects(VeritechMuzzleFlashEffectRecord_VA)[1] = 0u;
	MuzzleFlashRecord_scene_objects(VeritechMuzzleFlashEffectRecord_VA)[2] = 0u;
	MuzzleFlashRecord_scene_objects(VeritechMuzzleFlashEffectRecord_VA)[3] = 0u;
	MuzzleFlashRecord_scene_objects(VeritechMuzzleFlashEffectRecord_VA)[4] = 0u;
}

/* The CatsEyeThrustEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CatsEyeThrustEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CatsEyeThrustEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CatsEyeThrustEffectScene = 0u;
	return result;
}

/* Returns the address 0x22632C, where CatsEyeThrustEffect keeps the scene object it clones from;
   CatsEyeThrustEffect_Startup fills it and CatsEyeThrustEffect_Shutdown releases it. */
uint32_t CatsEyeThrustEffectSceneGet(void)
{
	return CatsEyeThrustEffectScene_VA;
}

/* The CatsEyeThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CatsEyeThrustEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxCatseyeThrustText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CatsEyeThrustEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CatsEyeThrustEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CatsEyeThrustEffect type (Effect 38), its asset fx_catseye_thrust: fills its
   GameObjectType and stores it in its family. */
void CatsEyeThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(CatsEyeThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(CatsEyeThrustEffectType_VA) = CatsEyeThrustEffect_Startup_VA;
	GameObjectType_shutdown(CatsEyeThrustEffectType_VA) = CatsEyeThrustEffect_Shutdown_VA;
	GameObjectType_state_machine(CatsEyeThrustEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(CatsEyeThrustEffectType_VA) = 0u;
	GameObjectType_collect(CatsEyeThrustEffectType_VA) = 0u;
	GameObjectType_version(CatsEyeThrustEffectType_VA) = 0u;
	GameObjectType_flags(CatsEyeThrustEffectType_VA) = 0u;
	GameObjectFamily_types(family)[38] = CatsEyeThrustEffectType_VA;
	CatsEyeThrustEffectScene = 0u;
}

/* The ZenMPALegThrustEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenMPALegThrustEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ZenMPALegThrustEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ZenMPALegThrustEffectScene = 0u;
	return result;
}

/* Returns the address 0x226374, where ZenMPALegThrustEffect keeps the scene object it clones from;
   ZenMPALegThrustEffect_Startup fills it and ZenMPALegThrustEffect_Shutdown releases it. */
uint32_t ZenMPALegThrustEffectSceneGet(void)
{
	return ZenMPALegThrustEffectScene_VA;
}

/* The ZenMPALegThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenMPALegThrustEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxZenMpaLegthrust01Text_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ZenMPALegThrustEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ZenMPALegThrustEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ZenMPALegThrustEffect type (Effect 37), its asset fx_zen_mpa_legthrust01: fills its
   GameObjectType and stores it in its family. */
void ZenMPALegThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenMPALegThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenMPALegThrustEffectType_VA) = ZenMPALegThrustEffect_Startup_VA;
	GameObjectType_shutdown(ZenMPALegThrustEffectType_VA) = ZenMPALegThrustEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenMPALegThrustEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ZenMPALegThrustEffectType_VA) = 0u;
	GameObjectType_collect(ZenMPALegThrustEffectType_VA) = 0u;
	GameObjectType_version(ZenMPALegThrustEffectType_VA) = 0u;
	GameObjectType_flags(ZenMPALegThrustEffectType_VA) = 0u;
	GameObjectFamily_types(family)[37] = ZenMPALegThrustEffectType_VA;
	ZenMPALegThrustEffectScene = 0u;
}

/* The ZenMPABackThrustEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenMPABackThrustEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ZenMPABackThrustEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ZenMPABackThrustEffectScene = 0u;
	return result;
}

/* Returns the address 0x2263BC, where ZenMPABackThrustEffect keeps the scene object it clones from;
   ZenMPABackThrustEffect_Startup fills it and ZenMPABackThrustEffect_Shutdown releases it. */
uint32_t ZenMPABackThrustEffectSceneGet(void)
{
	return ZenMPABackThrustEffectScene_VA;
}

/* The ZenMPABackThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenMPABackThrustEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxZenMpaBackthrust01Text_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ZenMPABackThrustEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ZenMPABackThrustEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ZenMPABackThrustEffect type (Effect 36), its asset fx_zen_mpa_backthrust01: fills its
   GameObjectType and stores it in its family. */
void ZenMPABackThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenMPABackThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenMPABackThrustEffectType_VA) = ZenMPABackThrustEffect_Startup_VA;
	GameObjectType_shutdown(ZenMPABackThrustEffectType_VA) = ZenMPABackThrustEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenMPABackThrustEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ZenMPABackThrustEffectType_VA) = 0u;
	GameObjectType_collect(ZenMPABackThrustEffectType_VA) = 0u;
	GameObjectType_version(ZenMPABackThrustEffectType_VA) = 0u;
	GameObjectType_flags(ZenMPABackThrustEffectType_VA) = 0u;
	GameObjectFamily_types(family)[36] = ZenMPABackThrustEffectType_VA;
	ZenMPABackThrustEffectScene = 0u;
}

/* The FPAThrustersEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t FPAThrustersEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = FPAThrustersEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	FPAThrustersEffectScene = 0u;
	return result;
}

/* Returns the address 0x226404, where FPAThrustersEffect keeps the scene object it clones from;
   FPAThrustersEffect_Startup fills it and FPAThrustersEffect_Shutdown releases it. */
uint32_t FPAThrustersEffectSceneGet(void)
{
	return FPAThrustersEffectScene_VA;
}

/* The FPAThrustersEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAThrustersEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxFpaThrusters02Text_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	FPAThrustersEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = FPAThrustersEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the FPAThrustersEffect type (Effect 35), its asset fx_fpa_thrusters02: fills its
   GameObjectType and stores it in its family. */
void FPAThrustersEffect_Register(uint32_t family)
{
	GameObjectType_size(FPAThrustersEffectType_VA) = 0x70u;
	GameObjectType_startup(FPAThrustersEffectType_VA) = FPAThrustersEffect_Startup_VA;
	GameObjectType_shutdown(FPAThrustersEffectType_VA) = FPAThrustersEffect_Shutdown_VA;
	GameObjectType_state_machine(FPAThrustersEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(FPAThrustersEffectType_VA) = 0u;
	GameObjectType_collect(FPAThrustersEffectType_VA) = 0u;
	GameObjectType_version(FPAThrustersEffectType_VA) = 0u;
	GameObjectType_flags(FPAThrustersEffectType_VA) = 0u;
	GameObjectFamily_types(family)[35] = FPAThrustersEffectType_VA;
	FPAThrustersEffectScene = 0u;
}

/* The CyclopsThrustEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsThrustEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = CyclopsThrustEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	CyclopsThrustEffectScene = 0u;
	return result;
}

/* Returns the address 0x22644C, where CyclopsThrustEffect keeps the scene object it clones from;
   CyclopsThrustEffect_Startup fills it and CyclopsThrustEffect_Shutdown releases it. */
uint32_t CyclopsThrustEffectSceneGet(void)
{
	return CyclopsThrustEffectScene_VA;
}

/* The CyclopsThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsThrustEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxCyclopsThrustText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	CyclopsThrustEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = CyclopsThrustEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the CyclopsThrustEffect type (Effect 34), its asset fx_cyclops_thrust: fills its
   GameObjectType and stores it in its family. */
void CyclopsThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(CyclopsThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(CyclopsThrustEffectType_VA) = CyclopsThrustEffect_Startup_VA;
	GameObjectType_shutdown(CyclopsThrustEffectType_VA) = CyclopsThrustEffect_Shutdown_VA;
	GameObjectType_state_machine(CyclopsThrustEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(CyclopsThrustEffectType_VA) = 0u;
	GameObjectType_collect(CyclopsThrustEffectType_VA) = 0u;
	GameObjectType_version(CyclopsThrustEffectType_VA) = 0u;
	GameObjectType_flags(CyclopsThrustEffectType_VA) = 0u;
	GameObjectFamily_types(family)[34] = CyclopsThrustEffectType_VA;
	CyclopsThrustEffectScene = 0u;
}

/* The ZenShuttleNewEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenShuttleNewEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ZenShuttleNewEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ZenShuttleNewEffectScene = 0u;
	return result;
}

/* Returns the address 0x226494, where ZenShuttleNewEffect keeps the scene object it clones from;
   ZenShuttleNewEffect_Startup fills it and ZenShuttleNewEffect_Shutdown releases it. */
uint32_t ZenShuttleNewEffectSceneGet(void)
{
	return ZenShuttleNewEffectScene_VA;
}

/* The ZenShuttleNewEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenShuttleNewEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FXZenShuttleNewText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ZenShuttleNewEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ZenShuttleNewEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ZenShuttleNewEffect type (Effect 33), its asset FX_zen_shuttle_new: fills its
   GameObjectType and stores it in its family. */
void ZenShuttleNewEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenShuttleNewEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenShuttleNewEffectType_VA) = ZenShuttleNewEffect_Startup_VA;
	GameObjectType_shutdown(ZenShuttleNewEffectType_VA) = ZenShuttleNewEffect_Shutdown_VA;
	GameObjectType_state_machine(ZenShuttleNewEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ZenShuttleNewEffectType_VA) = 0u;
	GameObjectType_collect(ZenShuttleNewEffectType_VA) = 0u;
	GameObjectType_version(ZenShuttleNewEffectType_VA) = 0u;
	GameObjectType_flags(ZenShuttleNewEffectType_VA) = 0u;
	GameObjectFamily_types(family)[33] = ZenShuttleNewEffectType_VA;
	ZenShuttleNewEffectScene = 0u;
}

/* The ThrustRed01BigEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ThrustRed01BigEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ThrustRed01BigEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ThrustRed01BigEffectScene = 0u;
	return result;
}

/* Returns the address 0x2264DC, where ThrustRed01BigEffect keeps the scene object it clones from;
   ThrustRed01BigEffect_Startup fills it and ThrustRed01BigEffect_Shutdown releases it. */
uint32_t ThrustRed01BigEffectSceneGet(void)
{
	return ThrustRed01BigEffectScene_VA;
}

/* The ThrustRed01BigEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustRed01BigEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxThrustRed01BigText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ThrustRed01BigEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ThrustRed01BigEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ThrustRed01BigEffect type (Effect 32), its asset fx_thrust_red01_big: fills its
   GameObjectType and stores it in its family. */
void ThrustRed01BigEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustRed01BigEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustRed01BigEffectType_VA) = ThrustRed01BigEffect_Startup_VA;
	GameObjectType_shutdown(ThrustRed01BigEffectType_VA) = ThrustRed01BigEffect_Shutdown_VA;
	GameObjectType_state_machine(ThrustRed01BigEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ThrustRed01BigEffectType_VA) = 0u;
	GameObjectType_collect(ThrustRed01BigEffectType_VA) = 0u;
	GameObjectType_version(ThrustRed01BigEffectType_VA) = 0u;
	GameObjectType_flags(ThrustRed01BigEffectType_VA) = 0u;
	GameObjectFamily_types(family)[32] = ThrustRed01BigEffectType_VA;
	ThrustRed01BigEffectScene = 0u;
}

/* The ThrustRed01Effect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ThrustRed01Effect_Shutdown(void)
{
	uint32_t result = 0;

	result = ThrustRed01EffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ThrustRed01EffectScene = 0u;
	return result;
}

/* Returns the address 0x226524, where ThrustRed01Effect keeps the scene object it clones from;
   ThrustRed01Effect_Startup fills it and ThrustRed01Effect_Shutdown releases it. */
uint32_t ThrustRed01EffectSceneGet(void)
{
	return ThrustRed01EffectScene_VA;
}

/* The ThrustRed01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustRed01Effect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FxThrustRed01Text_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ThrustRed01EffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ThrustRed01EffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ThrustRed01Effect type (Effect 31), its asset fx_thrust_red01: fills its GameObjectType
   and stores it in its family. */
void ThrustRed01Effect_Register(uint32_t family)
{
	GameObjectType_size(ThrustRed01EffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustRed01EffectType_VA) = ThrustRed01Effect_Startup_VA;
	GameObjectType_shutdown(ThrustRed01EffectType_VA) = ThrustRed01Effect_Shutdown_VA;
	GameObjectType_state_machine(ThrustRed01EffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ThrustRed01EffectType_VA) = 0u;
	GameObjectType_collect(ThrustRed01EffectType_VA) = 0u;
	GameObjectType_version(ThrustRed01EffectType_VA) = 0u;
	GameObjectType_flags(ThrustRed01EffectType_VA) = 0u;
	GameObjectFamily_types(family)[31] = ThrustRed01EffectType_VA;
	ThrustRed01EffectScene = 0u;
}

/* The PlayerThrustBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PlayerThrustBlueEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = PlayerThrustBlueEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	PlayerThrustBlueEffectScene = 0u;
	return result;
}

/* Hands out where PlayerThrustBlueEffect keeps the scene its effects clone
   (PlayerThrustBlueEffectScene). */
uint32_t PlayerThrustBlueEffectSceneGet(void)
{
	return PlayerThrustBlueEffectScene_VA;
}

/* The PlayerThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PlayerThrustBlueEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, PlayerThrustBlueEffectFXThrustBlueAnimText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	PlayerThrustBlueEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = PlayerThrustBlueEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the PlayerThrustBlueEffect type (Effect 30), its asset FX_thrust_blue_anim: the one
   VeritechVictoryDanceStart makes: fills its GameObjectType and stores it in its family. */
void PlayerThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(PlayerThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(PlayerThrustBlueEffectType_VA) = PlayerThrustBlueEffect_Startup_VA;
	GameObjectType_shutdown(PlayerThrustBlueEffectType_VA) = PlayerThrustBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(PlayerThrustBlueEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(PlayerThrustBlueEffectType_VA) = 0u;
	GameObjectType_collect(PlayerThrustBlueEffectType_VA) = 0u;
	GameObjectType_version(PlayerThrustBlueEffectType_VA) = 0u;
	GameObjectType_flags(PlayerThrustBlueEffectType_VA) = 0u;
	GameObjectFamily_types(family)[30] = PlayerThrustBlueEffectType_VA;
	PlayerThrustBlueEffectScene = 0u;
}

/* The ThrustBPBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ThrustBPBlueEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ThrustBPBlueEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ThrustBPBlueEffectScene = 0u;
	return result;
}

/* Returns the address 0x2265B4, where ThrustBPBlueEffect keeps the scene object it clones from;
   ThrustBPBlueEffect_Startup fills it and ThrustBPBlueEffect_Shutdown releases it. */
uint32_t ThrustBPBlueEffectSceneGet(void)
{
	return ThrustBPBlueEffectScene_VA;
}

/* The ThrustBPBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustBPBlueEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, FXThrustBpblueAnim01Text_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ThrustBPBlueEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ThrustBPBlueEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ThrustBPBlueEffect type (Effect 29), its asset FX_thrust_bpblue_anim01: fills its
   GameObjectType and stores it in its family. */
void ThrustBPBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustBPBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustBPBlueEffectType_VA) = ThrustBPBlueEffect_Startup_VA;
	GameObjectType_shutdown(ThrustBPBlueEffectType_VA) = ThrustBPBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(ThrustBPBlueEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ThrustBPBlueEffectType_VA) = 0u;
	GameObjectType_collect(ThrustBPBlueEffectType_VA) = 0u;
	GameObjectType_version(ThrustBPBlueEffectType_VA) = 0u;
	GameObjectType_flags(ThrustBPBlueEffectType_VA) = 0u;
	GameObjectFamily_types(family)[29] = ThrustBPBlueEffectType_VA;
	ThrustBPBlueEffectScene = 0u;
}

/* The GuardianThrustBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GuardianThrustBlueEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = GuardianThrustBlueEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	GuardianThrustBlueEffectScene = 0u;
	return result;
}

/* Hands out where GuardianThrustBlueEffect keeps the scene its effects clone
   (GuardianThrustBlueEffectScene). */
uint32_t GuardianThrustBlueEffectSceneGet(void)
{
	return GuardianThrustBlueEffectScene_VA;
}

/* The GuardianThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GuardianThrustBlueEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, GuardianThrustBlueEffectFXThrustBlueAnimText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	GuardianThrustBlueEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = GuardianThrustBlueEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the GuardianThrustBlueEffect type (Effect 28), its asset FX_thrust_blue_anim: the two a
   veritech makes at its exhaust nodes as a guardian (VeritechEnterGuardian; the menu's veritech in that
   mode, VeritechRemakeThrusts); the same code and data as ThrustBlueEffect (the fighter's) and
   PlayerThrustBlueEffect (the battloid's): fills its GameObjectType and stores it in its family. */
void GuardianThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(GuardianThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(GuardianThrustBlueEffectType_VA) = GuardianThrustBlueEffect_Startup_VA;
	GameObjectType_shutdown(GuardianThrustBlueEffectType_VA) = GuardianThrustBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(GuardianThrustBlueEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(GuardianThrustBlueEffectType_VA) = 0u;
	GameObjectType_collect(GuardianThrustBlueEffectType_VA) = 0u;
	GameObjectType_version(GuardianThrustBlueEffectType_VA) = 0u;
	GameObjectType_flags(GuardianThrustBlueEffectType_VA) = 0u;
	GameObjectFamily_types(family)[28] = GuardianThrustBlueEffectType_VA;
	GuardianThrustBlueEffectScene = 0u;
}

/* The ThrustBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ThrustBlueEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = ThrustBlueEffectScene;
	g_eax = result;
	result = vcObjectRelease(result);
	ThrustBlueEffectScene = 0u;
	return result;
}

/* Hands out where ThrustBlueEffect keeps the scene its effects clone (ThrustBlueEffectScene). */
uint32_t ThrustBlueEffectSceneGet(void)
{
	return ThrustBlueEffectScene_VA;
}

/* The ThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustBlueEffect_Startup(void)
{
	uint32_t i = 0, object_count = 0, object_handle = 0, scene_export = 0, scene_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	object_handle = vcObjectGet(8u, ThrustBlueEffectFXThrustBlueAnimText_VA);
	vc_object_cache_handle = vcObjectCacheHandle;
	ThrustBlueEffectScene = object_handle;
	if (object_handle == vc_object_cache_handle)
	{
		scene_export = vcObjectCacheData;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		scene_export = 0u;
		object_count = vcSceneExport_object_count(scene_export);
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
				object_count = vcSceneExport_object_count(scene_export);
				i++;
			} while ((int32_t)i < (int32_t)object_count);
		}
		return object_count;
	}
	scene_handle = ThrustBlueEffectScene;
	vcObjectCacheHandle = object_handle;
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	scene_export = vc_object_cache_data;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcSceneObjectSetFlags(MEM32(vcSceneExport_objects(scene_export) + i * 8u), 0x10016u);
			object_count = vcSceneExport_object_count(scene_export);
			i++;
		} while ((int32_t)i < (int32_t)object_count);
	}
	return object_count;
}

/* Registers the ThrustBlueEffect type (Effect 27), its asset FX_thrust_blue_anim: the two an object
   makes at its attachment nodes (ArmourPackWeaponCreateThrusts), VF1AXFighter's and VF1SXFighter's
   exhausts: fills its GameObjectType and stores it in its family. */
void ThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustBlueEffectType_VA) = ThrustBlueEffect_Startup_VA;
	GameObjectType_shutdown(ThrustBlueEffectType_VA) = ThrustBlueEffect_Shutdown_VA;
	GameObjectType_state_machine(ThrustBlueEffectType_VA) = ThrustEffect_StateMachine_VA;
	GameObjectType_load(ThrustBlueEffectType_VA) = 0u;
	GameObjectType_collect(ThrustBlueEffectType_VA) = 0u;
	GameObjectType_version(ThrustBlueEffectType_VA) = 0u;
	GameObjectType_flags(ThrustBlueEffectType_VA) = 0u;
	GameObjectFamily_types(family)[27] = ThrustBlueEffectType_VA;
	ThrustBlueEffectScene = 0u;
}

/* Returns the address 0x22668C of the record MotionTrailEffect_Register fills and the effect's state
   machine reads its constants and scene from. */
uint32_t MotionTrailEffectRecordGet(void)
{
	return MotionTrailEffectRecord_VA;
}

/* The MotionTrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MotionTrailEffect_Startup(void)
{
	uint32_t scene = 0;

	scene = vcObjectGet(2u, FxMotionTrailText_VA);
	TrailRecord_scene(MotionTrailEffectRecord_VA) = scene;
	return scene;
}

/* The MotionTrailEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MotionTrailEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = TrailRecord_scene(MotionTrailEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	TrailRecord_scene(MotionTrailEffectRecord_VA) = 0u;
	return result;
}

/* Registers the MotionTrailEffect type (Effect 26), its asset fx_motion_trail: fills its GameObjectType
   and stores it in its family. */
void MotionTrailEffect_Register(uint32_t family)
{
	GameObjectType_size(MotionTrailEffectType_VA) = 0x60u;
	GameObjectType_startup(MotionTrailEffectType_VA) = MotionTrailEffect_Startup_VA;
	GameObjectType_shutdown(MotionTrailEffectType_VA) = MotionTrailEffect_Shutdown_VA;
	GameObjectType_state_machine(MotionTrailEffectType_VA) = TrailEffect_StateMachine_VA;
	GameObjectType_load(MotionTrailEffectType_VA) = 0u;
	GameObjectType_collect(MotionTrailEffectType_VA) = 0u;
	GameObjectType_version(MotionTrailEffectType_VA) = 0u;
	GameObjectType_flags(MotionTrailEffectType_VA) = 0u;
	GameObjectFamily_types(family)[26] = MotionTrailEffectType_VA;
	x86_rep_stos32(MotionTrailEffectRecord_VA, 0u, 9u);
	TrailRecord_gap(MotionTrailEffectRecord_VA) = MotionTrailEffectConstants_VA;
	TrailRecord_life(MotionTrailEffectRecord_VA) = TrailConstants_life_VA(MotionTrailEffectConstants_VA);
	TrailRecord_fade(MotionTrailEffectRecord_VA) = TrailConstants_fade_VA(MotionTrailEffectConstants_VA);
	TrailRecord_width(MotionTrailEffectRecord_VA) = TrailConstants_width_VA(MotionTrailEffectConstants_VA);
	TrailRecord_min_distance(MotionTrailEffectRecord_VA) = TrailConstants_min_distance_VA(MotionTrailEffectConstants_VA);
	TrailRecord_point_count(MotionTrailEffectRecord_VA) = TrailConstants_point_count_VA(MotionTrailEffectConstants_VA);
	TrailRecord_distance_fade(MotionTrailEffectRecord_VA) = TrailConstants_distance_fade_VA(MotionTrailEffectConstants_VA);
	TrailRecord_fade_near(MotionTrailEffectRecord_VA) = TrailConstants_fade_near_VA(MotionTrailEffectConstants_VA);
	TrailRecord_fade_far(MotionTrailEffectRecord_VA) = TrailConstants_fade_far_VA(MotionTrailEffectConstants_VA);
	TrailRecord_scene(MotionTrailEffectRecord_VA) = 0u;
}

/* Hands TrailEffectCreateSceneObject the HeavyMissileContrailEffect's TrailRecord: where its constants
   and its trail's material are. */
uint32_t HeavyMissileContrailEffectRecordGet(void)
{
	return HeavyMissileContrailEffectRecord_VA;
}

/* The HeavyMissileContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HeavyMissileContrailEffect_Startup(void)
{
	uint32_t scene = 0;

	scene = vcObjectGet(2u, HeavyMissileContrailEffectFXMissileContrailAnimText_VA);
	TrailRecord_scene(HeavyMissileContrailEffectRecord_VA) = scene;
	return scene;
}

/* The HeavyMissileContrailEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t HeavyMissileContrailEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = TrailRecord_scene(HeavyMissileContrailEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	TrailRecord_scene(HeavyMissileContrailEffectRecord_VA) = 0u;
	return result;
}

/* Registers the HeavyMissileContrailEffect type (Effect 23), its asset FX_Missile_contrail_anim:
   RDFHeavyMissile's, PlayerRDFHeavyMissile's and ZenHeavyMissile's: fills its GameObjectType and stores
   it in its family. */
void HeavyMissileContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(HeavyMissileContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(HeavyMissileContrailEffectType_VA) = HeavyMissileContrailEffect_Startup_VA;
	GameObjectType_shutdown(HeavyMissileContrailEffectType_VA) = HeavyMissileContrailEffect_Shutdown_VA;
	GameObjectType_state_machine(HeavyMissileContrailEffectType_VA) = TrailEffect_StateMachine_VA;
	GameObjectType_load(HeavyMissileContrailEffectType_VA) = 0u;
	GameObjectType_collect(HeavyMissileContrailEffectType_VA) = 0u;
	GameObjectType_version(HeavyMissileContrailEffectType_VA) = 0u;
	GameObjectType_flags(HeavyMissileContrailEffectType_VA) = 0u;
	GameObjectFamily_types(family)[23] = HeavyMissileContrailEffectType_VA;
	x86_rep_stos32(HeavyMissileContrailEffectRecord_VA, 0u, 9u);
	TrailRecord_gap(HeavyMissileContrailEffectRecord_VA) = HeavyMissileContrailEffectConstants_VA;
	TrailRecord_life(HeavyMissileContrailEffectRecord_VA) = TrailConstants_life_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_fade(HeavyMissileContrailEffectRecord_VA) = TrailConstants_fade_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_width(HeavyMissileContrailEffectRecord_VA) = TrailConstants_width_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_min_distance(HeavyMissileContrailEffectRecord_VA) = TrailConstants_min_distance_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_point_count(HeavyMissileContrailEffectRecord_VA) = TrailConstants_point_count_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_distance_fade(HeavyMissileContrailEffectRecord_VA) = TrailConstants_distance_fade_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_fade_near(HeavyMissileContrailEffectRecord_VA) = TrailConstants_fade_near_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_fade_far(HeavyMissileContrailEffectRecord_VA) = TrailConstants_fade_far_VA(HeavyMissileContrailEffectConstants_VA);
	TrailRecord_scene(HeavyMissileContrailEffectRecord_VA) = 0u;
}

/* Hands TrailEffectCreateSceneObject the LightMissileContrailEffect's TrailRecord: where its constants
   and its trail's material are. */
uint32_t LightMissileContrailEffectRecordGet(void)
{
	return LightMissileContrailEffectRecord_VA;
}

/* The LightMissileContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t LightMissileContrailEffect_Startup(void)
{
	uint32_t scene = 0;

	scene = vcObjectGet(2u, LightMissileContrailEffectFXMissileContrailAnimText_VA);
	TrailRecord_scene(LightMissileContrailEffectRecord_VA) = scene;
	return scene;
}

/* The LightMissileContrailEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t LightMissileContrailEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = TrailRecord_scene(LightMissileContrailEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	TrailRecord_scene(LightMissileContrailEffectRecord_VA) = 0u;
	return result;
}

/* Registers the LightMissileContrailEffect type (Effect 25), its asset FX_Missile_contrail_anim: the
   light missiles' (RDF, the player's, Zen, FPA, PodOfficerSled): fills its GameObjectType and stores it
   in its family. */
void LightMissileContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(LightMissileContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(LightMissileContrailEffectType_VA) = LightMissileContrailEffect_Startup_VA;
	GameObjectType_shutdown(LightMissileContrailEffectType_VA) = LightMissileContrailEffect_Shutdown_VA;
	GameObjectType_state_machine(LightMissileContrailEffectType_VA) = TrailEffect_StateMachine_VA;
	GameObjectType_load(LightMissileContrailEffectType_VA) = 0u;
	GameObjectType_collect(LightMissileContrailEffectType_VA) = 0u;
	GameObjectType_version(LightMissileContrailEffectType_VA) = 0u;
	GameObjectType_flags(LightMissileContrailEffectType_VA) = 0u;
	GameObjectFamily_types(family)[25] = LightMissileContrailEffectType_VA;
	x86_rep_stos32(LightMissileContrailEffectRecord_VA, 0u, 9u);
	TrailRecord_gap(LightMissileContrailEffectRecord_VA) = LightMissileContrailEffectConstants_VA;
	TrailRecord_life(LightMissileContrailEffectRecord_VA) = TrailConstants_life_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_fade(LightMissileContrailEffectRecord_VA) = TrailConstants_fade_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_width(LightMissileContrailEffectRecord_VA) = TrailConstants_width_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_min_distance(LightMissileContrailEffectRecord_VA) = TrailConstants_min_distance_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_point_count(LightMissileContrailEffectRecord_VA) = TrailConstants_point_count_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_distance_fade(LightMissileContrailEffectRecord_VA) = TrailConstants_distance_fade_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_fade_near(LightMissileContrailEffectRecord_VA) = TrailConstants_fade_near_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_fade_far(LightMissileContrailEffectRecord_VA) = TrailConstants_fade_far_VA(LightMissileContrailEffectConstants_VA);
	TrailRecord_scene(LightMissileContrailEffectRecord_VA) = 0u;
}

/* Hands TrailEffectCreateSceneObject the FighterContrailEffect's TrailRecord: where its constants and
   its trail's material are. */
uint32_t FighterContrailEffectRecordGet(void)
{
	return FighterContrailEffectRecord_VA;
}

/* The FighterContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FighterContrailEffect_Startup(void)
{
	uint32_t scene = 0;

	scene = vcObjectGet(2u, FighterContrailEffectFXMissileContrailAnimText_VA);
	TrailRecord_scene(FighterContrailEffectRecord_VA) = scene;
	return scene;
}

/* The FighterContrailEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FighterContrailEffect_Shutdown(void)
{
	uint32_t result = 0;

	result = TrailRecord_scene(FighterContrailEffectRecord_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	TrailRecord_scene(FighterContrailEffectRecord_VA) = 0u;
	return result;
}

/* Registers the FighterContrailEffect type (Effect 24), its asset FX_Missile_contrail_anim:
   VF1AXFighter's and VF1SXFighter's: fills its GameObjectType and stores it in its family. */
void FighterContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(FighterContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(FighterContrailEffectType_VA) = FighterContrailEffect_Startup_VA;
	GameObjectType_shutdown(FighterContrailEffectType_VA) = FighterContrailEffect_Shutdown_VA;
	GameObjectType_state_machine(FighterContrailEffectType_VA) = TrailEffect_StateMachine_VA;
	GameObjectType_load(FighterContrailEffectType_VA) = 0u;
	GameObjectType_collect(FighterContrailEffectType_VA) = 0u;
	GameObjectType_version(FighterContrailEffectType_VA) = 0u;
	GameObjectType_flags(FighterContrailEffectType_VA) = 0u;
	GameObjectFamily_types(family)[24] = FighterContrailEffectType_VA;
	x86_rep_stos32(FighterContrailEffectRecord_VA, 0u, 9u);
	TrailRecord_gap(FighterContrailEffectRecord_VA) = FighterContrailEffectConstants_VA;
	TrailRecord_life(FighterContrailEffectRecord_VA) = TrailConstants_life_VA(FighterContrailEffectConstants_VA);
	TrailRecord_fade(FighterContrailEffectRecord_VA) = TrailConstants_fade_VA(FighterContrailEffectConstants_VA);
	TrailRecord_width(FighterContrailEffectRecord_VA) = TrailConstants_width_VA(FighterContrailEffectConstants_VA);
	TrailRecord_min_distance(FighterContrailEffectRecord_VA) = TrailConstants_min_distance_VA(FighterContrailEffectConstants_VA);
	TrailRecord_point_count(FighterContrailEffectRecord_VA) = TrailConstants_point_count_VA(FighterContrailEffectConstants_VA);
	TrailRecord_distance_fade(FighterContrailEffectRecord_VA) = TrailConstants_distance_fade_VA(FighterContrailEffectConstants_VA);
	TrailRecord_fade_near(FighterContrailEffectRecord_VA) = TrailConstants_fade_near_VA(FighterContrailEffectConstants_VA);
	TrailRecord_fade_far(FighterContrailEffectRecord_VA) = TrailConstants_fade_far_VA(FighterContrailEffectConstants_VA);
	TrailRecord_scene(FighterContrailEffectRecord_VA) = 0u;
}

/* Hands BlastEffectSetRecord the CrateExplosionBlastEffect's BlastRecord: the explosion it makes, its
   smoke puffs and its two lists of sounds. */
uint32_t CrateExplosionBlastEffectRecordGet(void)
{
	return CrateExplosionBlastEffectRecord_VA;
}

/* The CrateExplosionBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CrateExplosionBlastEffect_Startup(void)
{
	uint32_t range_max = 0, range_min = 0;

	range_max = BlastConstants_explosion4_max_BITS(CrateExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(CrateExplosionBlastEffectConstants_VA);
	BlastRecord_effect(CrateExplosionBlastEffectRecord_VA) = 0x3Fu;
	BlastRecord_smoke_puffs(CrateExplosionBlastEffectRecord_VA) = 2u;
	vcObjectListCreate(BlastRecord_explosion4_sounds_VA(CrateExplosionBlastEffectRecord_VA), 4u, CrateExplosionBlastEffectConstants_VA, range_min, range_max);
	vcObjectListCreate(BlastRecord_explosion13_sounds_VA(CrateExplosionBlastEffectRecord_VA), 4u, BlastConstants_explosion13_name_VA(CrateExplosionBlastEffectConstants_VA), BlastConstants_explosion13_min_BITS(CrateExplosionBlastEffectConstants_VA), BlastConstants_explosion13_max_BITS(CrateExplosionBlastEffectConstants_VA));
	GameObjectTypeUse(4u, 6u);
	return GameObjectTypeUse(4u, 0x3Fu);
}

/* The CrateExplosionBlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CrateExplosionBlastEffect_Shutdown(void)
{
	vcObjectListRelease(BlastRecord_explosion4_sounds_VA(CrateExplosionBlastEffectRecord_VA));
	vcObjectListRelease(BlastRecord_explosion13_sounds_VA(CrateExplosionBlastEffectRecord_VA));
	GameObjectTypeRelease(4u, 6u);
	return GameObjectTypeRelease(4u, 0x3Fu);
}

/* Registers the CrateExplosionBlastEffect type (Effect 4), CrateExplosionEffect with SmokeLight02Effect
   and the sounds explosion4.wav and explosion13.wav: ZenCratesMunitionsPickup's: fills its
   GameObjectType and stores it in its family. */
void CrateExplosionBlastEffect_Register(uint32_t family)
{
	GameObjectType_load(CrateExplosionBlastEffectType_VA) = 0u;
	GameObjectType_collect(CrateExplosionBlastEffectType_VA) = 0u;
	GameObjectType_version(CrateExplosionBlastEffectType_VA) = 0u;
	GameObjectType_flags(CrateExplosionBlastEffectType_VA) = 0u;
	GameObjectType_size(CrateExplosionBlastEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CrateExplosionBlastEffectType_VA) = CrateExplosionBlastEffect_Startup_VA;
	GameObjectType_shutdown(CrateExplosionBlastEffectType_VA) = CrateExplosionBlastEffect_Shutdown_VA;
	GameObjectType_state_machine(CrateExplosionBlastEffectType_VA) = BlastEffect_StateMachine_VA;
	GameObjectFamily_types(family)[4] = CrateExplosionBlastEffectType_VA;
}

/* Hands BlastEffectSetRecord the CyclopsExplosionBlastEffect's BlastRecord: the explosion it makes, its
   smoke puffs and its two lists of sounds. */
uint32_t CyclopsExplosionBlastEffectRecordGet(void)
{
	return CyclopsExplosionBlastEffectRecord_VA;
}

/* The CyclopsExplosionBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsExplosionBlastEffect_Startup(void)
{
	uint32_t range_max = 0, range_min = 0;

	range_max = BlastConstants_explosion4_max_BITS(CyclopsExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(CyclopsExplosionBlastEffectConstants_VA);
	BlastRecord_effect(CyclopsExplosionBlastEffectRecord_VA) = 0x3Eu;
	BlastRecord_smoke_puffs(CyclopsExplosionBlastEffectRecord_VA) = 8u;
	vcObjectListCreate(BlastRecord_explosion4_sounds_VA(CyclopsExplosionBlastEffectRecord_VA), 4u, CyclopsExplosionBlastEffectConstants_VA, range_min, range_max);
	vcObjectListCreate(BlastRecord_explosion13_sounds_VA(CyclopsExplosionBlastEffectRecord_VA), 4u, BlastConstants_explosion13_name_VA(CyclopsExplosionBlastEffectConstants_VA), BlastConstants_explosion13_min_BITS(CyclopsExplosionBlastEffectConstants_VA), BlastConstants_explosion13_max_BITS(CyclopsExplosionBlastEffectConstants_VA));
	GameObjectTypeUse(4u, 6u);
	return GameObjectTypeUse(4u, 0x3Eu);
}

/* The CyclopsExplosionBlastEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CyclopsExplosionBlastEffect_Shutdown(void)
{
	vcObjectListRelease(BlastRecord_explosion4_sounds_VA(CyclopsExplosionBlastEffectRecord_VA));
	vcObjectListRelease(BlastRecord_explosion13_sounds_VA(CyclopsExplosionBlastEffectRecord_VA));
	GameObjectTypeRelease(4u, 6u);
	return GameObjectTypeRelease(4u, 0x3Eu);
}

/* Registers the CyclopsExplosionBlastEffect type (Effect 3), CyclopsExplosionEffect with
   SmokeLight02Effect and the sounds explosion4.wav and explosion13.wav: fills its GameObjectType and
   stores it in its family. */
void CyclopsExplosionBlastEffect_Register(uint32_t family)
{
	GameObjectType_load(CyclopsExplosionBlastEffectType_VA) = 0u;
	GameObjectType_collect(CyclopsExplosionBlastEffectType_VA) = 0u;
	GameObjectType_version(CyclopsExplosionBlastEffectType_VA) = 0u;
	GameObjectType_flags(CyclopsExplosionBlastEffectType_VA) = 0u;
	GameObjectType_size(CyclopsExplosionBlastEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CyclopsExplosionBlastEffectType_VA) = CyclopsExplosionBlastEffect_Startup_VA;
	GameObjectType_shutdown(CyclopsExplosionBlastEffectType_VA) = CyclopsExplosionBlastEffect_Shutdown_VA;
	GameObjectType_state_machine(CyclopsExplosionBlastEffectType_VA) = BlastEffect_StateMachine_VA;
	GameObjectFamily_types(family)[3] = CyclopsExplosionBlastEffectType_VA;
}

/* Returns the address 0x226A10 of the record Explosion01LargeBlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01LargeBlastEffectRecordGet(void)
{
	return Explosion01LargeBlastEffectRecord_VA;
}

/* The Explosion01LargeBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01LargeBlastEffect_Startup(void)
{
	uint32_t range_max = 0, range_min = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01LargeBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01LargeBlastEffectConstants_VA);
	BlastRecord_effect(Explosion01LargeBlastEffectRecord_VA) = 0x3Du;
	BlastRecord_smoke_puffs(Explosion01LargeBlastEffectRecord_VA) = 6u;
	vcObjectListCreate(BlastRecord_explosion4_sounds_VA(Explosion01LargeBlastEffectRecord_VA), 4u, Explosion01LargeBlastEffectConstants_VA, range_min, range_max);
	vcObjectListCreate(BlastRecord_explosion13_sounds_VA(Explosion01LargeBlastEffectRecord_VA), 4u, BlastConstants_explosion13_name_VA(Explosion01LargeBlastEffectConstants_VA), BlastConstants_explosion13_min_BITS(Explosion01LargeBlastEffectConstants_VA), BlastConstants_explosion13_max_BITS(Explosion01LargeBlastEffectConstants_VA));
	GameObjectTypeUse(4u, 6u);
	return GameObjectTypeUse(4u, 0x3Du);
}

/* The Explosion01LargeBlastEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t Explosion01LargeBlastEffect_Shutdown(void)
{
	vcObjectListRelease(BlastRecord_explosion4_sounds_VA(Explosion01LargeBlastEffectRecord_VA));
	vcObjectListRelease(BlastRecord_explosion13_sounds_VA(Explosion01LargeBlastEffectRecord_VA));
	GameObjectTypeRelease(4u, 6u);
	return GameObjectTypeRelease(4u, 0x3Du);
}

/* Registers the Explosion01LargeBlastEffect type (Effect 2), Explosion01LargeEffect with
   SmokeLight02Effect and the sounds explosion4.wav and explosion13.wav: Building's, the recon ship's
   (ZenReconShipExplode): fills its GameObjectType and stores it in its family. */
void Explosion01LargeBlastEffect_Register(uint32_t family)
{
	GameObjectType_load(Explosion01LargeBlastEffectType_VA) = 0u;
	GameObjectType_collect(Explosion01LargeBlastEffectType_VA) = 0u;
	GameObjectType_version(Explosion01LargeBlastEffectType_VA) = 0u;
	GameObjectType_flags(Explosion01LargeBlastEffectType_VA) = 0u;
	GameObjectType_size(Explosion01LargeBlastEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01LargeBlastEffectType_VA) = Explosion01LargeBlastEffect_Startup_VA;
	GameObjectType_shutdown(Explosion01LargeBlastEffectType_VA) = Explosion01LargeBlastEffect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01LargeBlastEffectType_VA) = BlastEffect_StateMachine_VA;
	GameObjectFamily_types(family)[2] = Explosion01LargeBlastEffectType_VA;
}

/* Returns the address 0x226AF0 of the record Explosion01MedBlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01MedBlastEffectRecordGet(void)
{
	return Explosion01MedBlastEffectRecord_VA;
}

/* The Explosion01MedBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01MedBlastEffect_Startup(void)
{
	uint32_t range_max = 0, range_min = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01MedBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01MedBlastEffectConstants_VA);
	BlastRecord_effect(Explosion01MedBlastEffectRecord_VA) = 0x3Cu;
	BlastRecord_smoke_puffs(Explosion01MedBlastEffectRecord_VA) = 4u;
	vcObjectListCreate(BlastRecord_explosion4_sounds_VA(Explosion01MedBlastEffectRecord_VA), 4u, Explosion01MedBlastEffectConstants_VA, range_min, range_max);
	vcObjectListCreate(BlastRecord_explosion13_sounds_VA(Explosion01MedBlastEffectRecord_VA), 4u, BlastConstants_explosion13_name_VA(Explosion01MedBlastEffectConstants_VA), BlastConstants_explosion13_min_BITS(Explosion01MedBlastEffectConstants_VA), BlastConstants_explosion13_max_BITS(Explosion01MedBlastEffectConstants_VA));
	GameObjectTypeUse(4u, 6u);
	return GameObjectTypeUse(4u, 0x3Cu);
}

/* The Explosion01MedBlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01MedBlastEffect_Shutdown(void)
{
	vcObjectListRelease(BlastRecord_explosion4_sounds_VA(Explosion01MedBlastEffectRecord_VA));
	vcObjectListRelease(BlastRecord_explosion13_sounds_VA(Explosion01MedBlastEffectRecord_VA));
	GameObjectTypeRelease(4u, 6u);
	return GameObjectTypeRelease(4u, 0x3Cu);
}

/* Registers the Explosion01MedBlastEffect type (Effect 1), Explosion01MedEffect with SmokeLight02Effect
   and the sounds explosion4.wav and explosion13.wav: ARMDTurret's, Building's, MacIICannonWeapon's:
   fills its GameObjectType and stores it in its family. */
void Explosion01MedBlastEffect_Register(uint32_t family)
{
	GameObjectType_load(Explosion01MedBlastEffectType_VA) = 0u;
	GameObjectType_collect(Explosion01MedBlastEffectType_VA) = 0u;
	GameObjectType_version(Explosion01MedBlastEffectType_VA) = 0u;
	GameObjectType_flags(Explosion01MedBlastEffectType_VA) = 0u;
	GameObjectType_size(Explosion01MedBlastEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01MedBlastEffectType_VA) = Explosion01MedBlastEffect_Startup_VA;
	GameObjectType_shutdown(Explosion01MedBlastEffectType_VA) = Explosion01MedBlastEffect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01MedBlastEffectType_VA) = BlastEffect_StateMachine_VA;
	GameObjectFamily_types(family)[1] = Explosion01MedBlastEffectType_VA;
}

/* Returns the address 0x226BD0 of the record Explosion01BlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01BlastEffectRecordGet(void)
{
	return Explosion01BlastEffectRecord_VA;
}

/* The Explosion01BlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01BlastEffect_Startup(void)
{
	uint32_t range_max = 0, range_min = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01BlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01BlastEffectConstants_VA);
	BlastRecord_effect(Explosion01BlastEffectRecord_VA) = 0x3Bu;
	BlastRecord_smoke_puffs(Explosion01BlastEffectRecord_VA) = 2u;
	vcObjectListCreate(BlastRecord_explosion4_sounds_VA(Explosion01BlastEffectRecord_VA), 4u, Explosion01BlastEffectConstants_VA, range_min, range_max);
	vcObjectListCreate(BlastRecord_explosion13_sounds_VA(Explosion01BlastEffectRecord_VA), 4u, BlastConstants_explosion13_name_VA(Explosion01BlastEffectConstants_VA), BlastConstants_explosion13_min_BITS(Explosion01BlastEffectConstants_VA), BlastConstants_explosion13_max_BITS(Explosion01BlastEffectConstants_VA));
	GameObjectTypeUse(4u, 6u);
	return GameObjectTypeUse(4u, 0x3Bu);
}

/* The Explosion01BlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01BlastEffect_Shutdown(void)
{
	vcObjectListRelease(BlastRecord_explosion4_sounds_VA(Explosion01BlastEffectRecord_VA));
	vcObjectListRelease(BlastRecord_explosion13_sounds_VA(Explosion01BlastEffectRecord_VA));
	GameObjectTypeRelease(4u, 6u);
	return GameObjectTypeRelease(4u, 0x3Bu);
}

/* Registers the Explosion01BlastEffect type (Effect 0), Explosion01Effect with SmokeLight02Effect and
   the sounds explosion4.wav and explosion13.wav: a missile's (Missile_ExplodeOnTarget), a projectile's,
   a vehicle's: fills its GameObjectType and stores it in its family. */
void Explosion01BlastEffect_Register(uint32_t family)
{
	GameObjectType_load(Explosion01BlastEffectType_VA) = 0u;
	GameObjectType_collect(Explosion01BlastEffectType_VA) = 0u;
	GameObjectType_version(Explosion01BlastEffectType_VA) = 0u;
	GameObjectType_flags(Explosion01BlastEffectType_VA) = 0u;
	GameObjectType_size(Explosion01BlastEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01BlastEffectType_VA) = Explosion01BlastEffect_Startup_VA;
	GameObjectType_shutdown(Explosion01BlastEffectType_VA) = Explosion01BlastEffect_Shutdown_VA;
	GameObjectType_state_machine(Explosion01BlastEffectType_VA) = BlastEffect_StateMachine_VA;
	GameObjectFamily_types(family)[0] = Explosion01BlastEffectType_VA;
}

typedef volatile struct
{
	float position_x;
	uint32_t position_y;
	float position_z;
} SceneObjectSyncCachedTransform_Locals;

/* The update of a held sound effect on a parent: when its volume has moved from last_position, moves the
   sound there (ObjectSetPosition). */
uint32_t SceneObjectSyncCachedTransform(uint32_t object)
{
	SceneObjectSyncCachedTransform_Locals *local = NULL;
	uint32_t frame = 0, result = 0, scene_attachment_effect = 0;
	float position_z = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (SceneObjectSyncCachedTransform_Locals *)XBOX_PTR(frame);
	scene_attachment_effect = object;
	x86_call(vcSceneObjectGetTransform_entry, 0x0010A55Bu, 3, SceneAttachmentEffect_attachment(scene_attachment_effect), frame + 0xCu, frame);
	result = g_eax;
	if ((double)SceneAttachmentEffect_last_position(scene_attachment_effect)[0] == (double)local->position_x && (double)SceneAttachmentEffect_last_position(scene_attachment_effect)[1] == x87_float(local->position_y))
	{
		f0 = (double)SceneAttachmentEffect_last_position(scene_attachment_effect)[2];
		t1 = (double)local->position_z;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 != t1)
		{
			ObjectSetPosition(SceneAttachmentEffect_quadtree_object(scene_attachment_effect), frame);
			result = local->position_y;
			position_z = local->position_z;
			SceneAttachmentEffect_last_position(scene_attachment_effect)[0] = local->position_x;
			SceneAttachmentEffect_last_position_BITS(scene_attachment_effect)[1] = result;
			SceneAttachmentEffect_last_position(scene_attachment_effect)[2] = position_z;
		}
		g_esp = g_esp + 0x30u;
		return result;
	}
	ObjectSetPosition(SceneAttachmentEffect_quadtree_object(scene_attachment_effect), frame);
	result = local->position_y;
	position_z = local->position_z;
	SceneAttachmentEffect_last_position(scene_attachment_effect)[0] = local->position_x;
	SceneAttachmentEffect_last_position_BITS(scene_attachment_effect)[1] = result;
	SceneAttachmentEffect_last_position(scene_attachment_effect)[2] = position_z;
	g_esp = g_esp + 0x30u;
	return result;
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
} SceneObjectAttachToSceneObject_Locals;

/* Starts a sound effect: puts its volume on the parent's node and plays the next of its type's sounds
   there. With a scale other than 0 the sound is held and follows the parent
   (SceneObjectSyncCachedTransform); with 0 it plays once and the effect destroys itself. */
void SceneObjectAttachToSceneObject(uint32_t scene_attachment_effect, uint32_t data, uint32_t entry, uint32_t entry_handle)
{
	SceneObjectAttachToSceneObject_Locals *local = NULL;
	uint32_t attach_bone = 0, ebp = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, object_handle = 0, object_handle_2 = 0, parent_2 = 0;
	uint32_t entry_handle_2 = 0, entry_2 = 0;
	float position_y = 0, position_y_2 = 0, position_z = 0, position_z_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (SceneObjectAttachToSceneObject_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	entry_handle_2 = entry_handle;
	if ((double)EffectStart_scale(data) == 0.0f)
		ebp = 0u;
	else
		ebp = 1u;
	if ((int32_t)MEM32(SceneAttachmentEffect_template(scene_attachment_effect) + 0x40u) <= 0)
		GameObjectDestroy(entry_handle, &ignored, &ignored_2);
	object_handle = vcObjectListGetNext(SceneAttachmentEffect_template(scene_attachment_effect));
	object_handle_2 = object_handle;
	parent_2 = EffectStart_parent(data);
	if (parent_2 == 0u)
	{
		position_y_2 = EffectStart_position(data)[1];
		position_z_2 = EffectStart_position(data)[2];
		local->position_x = EffectStart_position(data)[0];
		local->position_y = position_y_2;
		local->position_z = position_z_2;
		if (ebp == 0u)
		{
			vcSoundPlayAtPoint(object_handle_2, frame);
			GameObjectDestroy(entry_handle_2, &ignored, &ignored_2);
			g_esp = g_esp + 0x30u;
			return;
		}
		vcSoundPlayAtPointHeld(object_handle_2, frame);
		SceneAttachmentEffect_quadtree_object(scene_attachment_effect) = object_handle_2;
		g_esp = g_esp + 0x30u;
		return;
	}
	node = EffectStart_node(data);
	if (node == 0xFFFFFFFFu)
	{
		vcSceneObjectGetTransform(parent_2, frame + 0xCu, frame);
		SceneObjectSetTransform(SceneAttachmentEffect_attachment(scene_attachment_effect), frame + 0xCu, frame);
		vcSceneObjectAttach(SceneAttachmentEffect_attachment(scene_attachment_effect), EffectStart_parent(data), 0u);
	}
	else
	{
		SceneObjectGetAttachedTransform(parent_2, node, frame + 0xCu, frame, &ignored, &ignored_2);
		SceneObjectSetTransform(SceneAttachmentEffect_attachment(scene_attachment_effect), frame + 0xCu, frame);
		attach_bone = ObjectGetAttachPointBone(EffectStart_parent(data), EffectStart_node(data));
		vcSceneObjectAttach(SceneAttachmentEffect_attachment(scene_attachment_effect), EffectStart_parent(data), attach_bone);
	}
	position_y = local->position_y;
	position_z = local->position_z;
	SceneAttachmentEffect_last_position(scene_attachment_effect)[0] = local->position_x;
	SceneAttachmentEffect_last_position(scene_attachment_effect)[1] = position_y;
	SceneAttachmentEffect_last_position(scene_attachment_effect)[2] = position_z;
	if (ebp == 0u)
	{
		vcSoundPlayAtPoint(object_handle_2, frame);
		GameObjectDestroy(entry_handle_2, &ignored, &ignored_2);
		g_esp = g_esp + 0x30u;
		return;
	}
	GameObjectEntry_update(entry_2) = SceneObjectSyncCachedTransform_VA;
	if (ebp == 0u)
	{
		vcSoundPlayAtPoint(object_handle_2, frame);
		GameObjectDestroy(entry_handle_2, &ignored, &ignored_2);
		g_esp = g_esp + 0x30u;
		return;
	}
	vcSoundPlayAtPointHeld(object_handle_2, frame);
	SceneAttachmentEffect_quadtree_object(scene_attachment_effect) = object_handle_2;
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	uint32_t bounds_min_x;
	uint32_t bounds_min_y;
	uint32_t bounds_min_z;
	uint32_t bounds_max_x;
	uint32_t bounds_max_y;
	uint32_t bounds_max_z;
} SceneAttachmentCreate_Locals;

/* Sets up a new sound effect: takes its type's list of sounds and makes the vcVolumeObject (box -1 to 1,
   the effect as its user) that stands for it in the scene. */
void SceneAttachmentCreate(uint32_t object, uint32_t handle)
{
	SceneAttachmentCreate_Locals *local = NULL;
	uint32_t attachment = 0, eax = 0, frame = 0, template = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (SceneAttachmentCreate_Locals *)XBOX_PTR(frame);
	t1 = ((int32_t)handle >> 11) & 0x7Fu;
	eax = t1 - 0x55u;
	if (t1 == 0x55u)
	{
		template = SceneAttachmentGetTemplate();
		SceneAttachmentEffect_template(object) = template;
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			template = SparksLoopEffectSoundsGet();
			SceneAttachmentEffect_template(object) = template;
		}
		else if (eax == 1u)
		{
			template = SceneAttachmentGetType();
			SceneAttachmentEffect_template(object) = template;
		}
	}
	attachment = vcObjectCreate(0x1Au);
	SceneAttachmentEffect_attachment(object) = attachment;
	local->bounds_min_x = 0xBF800000u;
	local->bounds_min_y = 0xBF800000u;
	local->bounds_min_z = 0xBF800000u;
	local->bounds_max_x = 0x3F800000u;
	local->bounds_max_y = 0x3F800000u;
	local->bounds_max_z = 0x3F800000u;
	vcVolumeObjectSetHitBounds(attachment, frame);
	vcSceneObjectChangeFlags(SceneAttachmentEffect_attachment(object), 0x1F016u, 0u);
	vcSceneObjectSetCollisionGroups(SceneAttachmentEffect_attachment(object), 8u);
	vcSceneObjectSetUser(SceneAttachmentEffect_attachment(object), handle);
	SceneAttachmentEffect_quadtree_object(object) = 0u;
	g_esp = g_esp + 0x18u;
}

/* The state machine of the effects that are only a sound (SparksLoopEffect, BuildingDebrisEffect): makes
   their point in the scene (SceneAttachmentCreate), plays on being started
   (SceneObjectAttachToSceneObject), stops a held sound and leaves the parent when destroyed, and
   releases the point when freed. */
uint32_t SceneAttachmentEffectStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t attachment = 0, entry_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, quadtree_object = 0, scene_attachment_effect = 0;

	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		SceneAttachmentCreate(object, handle);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
		{
			if (id != 0xFFFEu)
				return 0u;
			scene_attachment_effect = object;
			attachment = SceneAttachmentEffect_attachment(scene_attachment_effect);
			if (attachment != 0u)
			{
				vcObjectRelease(attachment);
				SceneAttachmentEffect_attachment(scene_attachment_effect) = 0u;
			}
			return 1u;
		}
		scene_attachment_effect = object;
		attachment = SceneAttachmentEffect_attachment(scene_attachment_effect);
		if (attachment != 0u)
			vcSceneObjectAttach(attachment, 0u, 0xFFFFFFFFu);
		quadtree_object = SceneAttachmentEffect_quadtree_object(scene_attachment_effect);
		if (quadtree_object != 0u)
		{
			ObjectRemoveFromQuadtree(quadtree_object);
			SceneAttachmentEffect_quadtree_object(scene_attachment_effect) = 0u;
		}
		GameObjectEntry_update(game_object_entry) = 0u;
		return 1u;
	}
	scene_attachment_effect = object;
	entry_handle = handle;
	SceneObjectAttachToSceneObject(scene_attachment_effect, data, game_object_entry, entry_handle);
	return 1u;
}

/* Tells a thrust effect how hard it burns: sets each of its scene objects' blend (+0x200 to 8, +0x204 to
   0, +0x208 to 5, +0x20C to the value) to the fraction of the boost range the entity is at; the veritech
   passes how far over its top speed it flies, 0 to 1 (VeritechUpdate); EffectCreateSceneObjects starts
   them at 0. */
uint32_t ThrustEffectSetBoost(uint32_t effect_handle, uint32_t boost)
{
	uint32_t boost_2 = 0, i = 0, ignored = 0, result = 0, scene_slot = 0, thrust_effect = 0;

	result = effect_handle;
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored);
		thrust_effect = result;
	}
	else
		thrust_effect = GameObjectLastObject;
	if (thrust_effect != 0u)
	{
		result = ThrustEffect_scene_count(thrust_effect);
		i = 0u;
		if ((int32_t)result > 0)
		{
			boost_2 = boost;
			scene_slot = thrust_effect + 0x58u;
			do
			{
				vcObjectSetMorphMode(MEM32(scene_slot), 8u);
				vcObjectSetMorphBlend(MEM32(scene_slot), 0u, 5u, boost_2);
				result = ThrustEffect_scene_count(thrust_effect);
				i++;
				scene_slot += 4u;
			} while ((int32_t)i < (int32_t)result);
		}
	}
	return result;
}

/* Starts a thrust or recon light effect: copies its EffectStart and time, puts its scenes on the
   parent's node, shows them with their morph started at that time and sets the boost to none
   (ThrustEffectSetBoost). */
void EffectCreateSceneObjects(uint32_t data, uint32_t effect, uint32_t handle, uint32_t time)
{
	uint32_t attach_bone = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, matrix = 0, node = 0, parent = 0, scene_slot = 0;
	uint32_t time_2 = 0, handle_3 = 0;

	handle_3 = handle;
	time_2 = time;
	Effect_position(effect)[0] = EffectStart_position(data)[0];
	Effect_position(effect)[1] = EffectStart_position(data)[1];
	Effect_position(effect)[2] = EffectStart_position(data)[2];
	Effect_matrix(effect)[0] = EffectStart_matrix(data)[0];
	Effect_matrix(effect)[1] = EffectStart_matrix(data)[1];
	Effect_matrix(effect)[2] = EffectStart_matrix(data)[2];
	Effect_matrix(effect)[3] = EffectStart_matrix(data)[3];
	Effect_matrix(effect)[4] = EffectStart_matrix(data)[4];
	matrix = effect + 0xCu;
	Effect_matrix(effect)[5] = EffectStart_matrix(data)[5];
	Effect_matrix(effect)[6] = EffectStart_matrix(data)[6];
	Effect_matrix(effect)[7] = EffectStart_matrix(data)[7];
	Effect_matrix(effect)[8] = EffectStart_matrix(data)[8];
	Effect_scale(effect) = EffectStart_scale(data);
	Effect_time(effect) = time;
	Effect_box(effect)[0] = EffectStart_box(data)[0];
	Effect_box(effect)[1] = EffectStart_box(data)[1];
	Effect_box(effect)[2] = EffectStart_box(data)[2];
	Effect_box(effect)[3] = EffectStart_box(data)[3];
	Effect_box(effect)[4] = EffectStart_box(data)[4];
	Effect_box(effect)[5] = EffectStart_box(data)[5];
	parent = EffectStart_parent(data);
	Effect_parent(effect) = parent;
	node = EffectStart_node(data);
	Effect_node(effect) = node;
	if (parent != 0u)
	{
		SceneObjectGetAttachedTransform(parent, node, matrix, effect, &ignored, &ignored_2);
		i_2 = 0u;
		if (ThrustEffect_scene_count(effect) <= 0)
		{
			i = 0u;
			if (ThrustEffect_scene_count(effect) <= 0)
			{
				ThrustEffectSetBoost(handle_3, 0u);
				return;
			}
			scene_slot = effect + 0x58u;
			do
			{
				vcSceneObjectChangeFlags(MEM32(scene_slot), 0u, 4u);
				vcObjectSetMorphStartTime(MEM32(scene_slot), time_2);
				i++;
				scene_slot += 4u;
			} while ((int32_t)i < ThrustEffect_scene_count(effect));
			ThrustEffectSetBoost(handle_3, 0u);
			return;
		}
		scene_slot = effect + 0x58u;
		do
		{
			SceneObjectSetTransform(MEM32(scene_slot), matrix, effect);
			attach_bone = ObjectGetAttachPointBone(Effect_parent(effect), Effect_node(effect));
			vcSceneObjectAttach(MEM32(scene_slot), Effect_parent(effect), attach_bone);
			i_2++;
			scene_slot += 4u;
		} while ((int32_t)i_2 < ThrustEffect_scene_count(effect));
	}
	i = 0u;
	if (ThrustEffect_scene_count(effect) <= 0)
	{
		ThrustEffectSetBoost(handle_3, 0u);
		return;
	}
	scene_slot = effect + 0x58u;
	do
	{
		vcSceneObjectChangeFlags(MEM32(scene_slot), 0u, 4u);
		vcObjectSetMorphStartTime(MEM32(scene_slot), time_2);
		i++;
		scene_slot += 4u;
	} while ((int32_t)i < ThrustEffect_scene_count(effect));
	ThrustEffectSetBoost(handle_3, 0u);
}

/* Sets up a new ReconLightEffect: takes its scene (ReconLightEffectSceneGet) into ThrustEffect.template
   and clones the scene's models into ThrustEffect.scenes, hidden. */
void EffectSceneObjectsCloneFromTemplate(uint32_t handle, uint32_t effect)
{
	uint32_t clone_handle = 0, i = 0, object_count = 0, scene_export = 0, scene_slot = 0, template = 0, thrust_effect = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	thrust_effect = effect;
	if ((handle & 0x3F800u) == 0x2A000u)
	{
		template = ReconLightEffectSceneGet();
		ThrustEffect_template(thrust_effect) = template;
	}
	vc_object_cache_handle = MEM32(ThrustEffect_template(thrust_effect));
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			scene_export = vc_object_cache_data;
		}
	}
	else
		scene_export = vcObjectCacheData;
	object_count = vcSceneExport_object_count(scene_export);
	i = 0u;
	ThrustEffect_scene_count(thrust_effect) = object_count;
	if ((int32_t)object_count <= 0)
		return;
	scene_slot = thrust_effect + 0x58u;
	do
	{
		clone_handle = vcObjectClone(MEM32(vcSceneExport_objects(scene_export) + i * 8u));
		MEM32(scene_slot) = clone_handle;
		vcSceneObjectChangeFlags(clone_handle, 4u, 0u);
		i++;
		scene_slot += 4u;
	} while ((int32_t)i < ThrustEffect_scene_count(thrust_effect));
}

/* The ReconLightEffect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ReconLightEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, handle = 0, handle_2 = 0, i = 0, id = 0, scene_slot = 0, thrust_effect = 0, thrust_effect_2 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		EffectSceneObjectsCloneFromTemplate(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
				return 0u;
			EffectAttachSceneObjects(object);
			return 1u;
		}
		thrust_effect_2 = object;
		i = 0u;
		if (ThrustEffect_scene_count(thrust_effect_2) <= 0)
			return 1u;
		scene_slot = thrust_effect_2 + 0x58u;
		do
		{
			vcObjectRelease(MEM32(scene_slot));
			MEM32(scene_slot) = 0u;
			i++;
			scene_slot += 4u;
		} while ((int32_t)i < ThrustEffect_scene_count(thrust_effect_2));
		return 1u;
	}
	thrust_effect = object;
	handle_2 = handle;
	EffectCreateSceneObjects(data, thrust_effect, handle_2, time);
	return 1u;
}

/* Hides every piece of a chunks effect and marks it free, with none in the air. */
void ChunksEffectResetPieces(uint32_t effect)
{
	uint32_t i = 0, piece = 0, piece_count = 0, scene_object = 0;

	i = 0u;
	if (ChunksEffect_piece_count(effect) <= 0)
	{
		piece_count = ChunksEffect_piece_count(effect);
		ChunksEffect_pieces_thrown(effect) = 0;
		ChunksEffect_pieces_free(effect) = piece_count;
		return;
	}
	piece = effect + 0x58u;
	do
	{
		scene_object = ChunkPiece_object(piece);
		if (scene_object != 0u)
			vcSceneObjectChangeFlags(scene_object, 4u, 0u);
		ChunkPiece_is_free(piece) = 1u;
		i++;
		piece += 0x68u;
	} while ((int32_t)i < ChunksEffect_piece_count(effect));
	piece_count = ChunksEffect_piece_count(effect);
	ChunksEffect_pieces_thrown(effect) = 0;
	ChunksEffect_pieces_free(effect) = piece_count;
}

/* Releases the scene object of every piece of a freed chunks effect. */
void ChunksEffectReleasePieces(uint32_t effect)
{
	uint32_t i = 0, piece = 0, scene_object = 0;

	i = 0u;
	if (ChunksEffect_piece_count(effect) <= 0)
		return;
	piece = effect + 0x58u;
	do
	{
		scene_object = ChunkPiece_object(piece);
		if (scene_object != 0u)
		{
			vcObjectRelease(scene_object);
			ChunkPiece_object(piece) = 0u;
		}
		i++;
		piece += 0x68u;
	} while ((int32_t)i < ChunksEffect_piece_count(effect));
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[2];
	union { uint32_t u; float f; } at_14;
	uint8_t gap_18[12];
	uint32_t at_24[4];
	float speed;
	uint32_t at_38;
} ChunksEffectUpdate_Locals;

/* The update of a chunks effect with pieces in the air: moves each along its throw (and with the level's
   gravity), turns it by its spin, and after its life hides it and frees it; takes itself off when none
   is left. */
uint32_t ChunksEffectUpdate(uint32_t entry, uint32_t effect, uint32_t time)
{
	ChunksEffectUpdate_Locals *local = NULL;
	uint32_t angles = 0, chunks_effect = 0, eax = 0, ebx = 0, ecx = 0, elapsed = 0, frame = 0, gravity = 0, i = 0, i_2 = 0, piece = 0, piece_offset = 0, pieces_thrown = 0, pieces_thrown_2 = 0, pieces_thrown_3 = 0, scene_object = 0, vector3 = 0;
	uint32_t angles_2 = 0, time_2 = 0, entry_2 = 0;
	float stack_8C = 0;
	double f0 = 0, f1 = 0, gravity_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (ChunksEffectUpdate_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	time_2 = time;
	chunks_effect = effect;
	pieces_thrown = ChunksEffect_pieces_thrown(chunks_effect);
	eax = 0u;
	local->at_24[0] = 0u;
	if ((int32_t)pieces_thrown <= 0)
	{
		pieces_thrown_2 = ChunksEffect_pieces_thrown(chunks_effect);
		if (pieces_thrown_2 == 0u)
			GameObjectEntry_update(entry_2) = 0u;
		g_esp = g_esp + 0x84u;
		return pieces_thrown_2;
	}
	local->at_24[3] = frame;
	local->at_24[2] = frame;
	local->at_24[1] = frame;
	local->at_38 = frame + 0x18u;
	do
	{
		i = eax;
		if (ChunksEffect_piece_count(chunks_effect) <= (int32_t)eax)
			i_2 = 0xFFFFFFFFu;
		else
		{
			eax = eax * 0x68u + chunks_effect + 0x8Cu;
			for (;;)
			{
				if (MEM32(eax) == 0u)
				{
					i_2 = i;
					break;
				}
				eax += 0x68u;
				i++;
				if (ChunksEffect_piece_count(chunks_effect) <= (int32_t)i)
				{
					i_2 = 0xFFFFFFFFu;
					break;
				}
			}
		}
		piece_offset = i_2 * 0x68u;
		piece = piece_offset + chunks_effect + 0x58u;
		local->at_0[0] = ChunkPiece_basis(chunks_effect + 0x58u + piece_offset)[2];
		local->at_0[1] = ChunkPiece_basis(piece)[5];
		local->at_0[2] = ChunkPiece_basis(piece)[8];
		local->speed = ChunkPiece_speed(piece);
		ebx = local->at_24[3];
		eax = local->at_24[2];
		f1 = x87_round(FLOAT_AT(ebx + 4u) * (double)local->speed);
		t1 = x87_round(FLOAT_AT(ebx + 8u) * (double)local->speed);
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * (double)local->speed);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		elapsed = time_2 - ChunkPiece_thrown_time(piece);
		f0 = (double)(int32_t)elapsed;
		if ((int32_t)elapsed < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_14.u = piece + 4u;
		stack_8C = (float)x87_round(f0 * 0.001f);
		ebx = local->at_24[1];
		vector3 = local->at_14.u;
		eax = local->at_38;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * stack_8C);
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * stack_8C) + (double)Vector3_x(vector3));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack_8C) + (double)Vector3_y(vector3));
		MEMF(eax + 8u) = (float)x87_round(t2 + (double)Vector3_z(vector3));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		gravity_2 = LevelGravityGet();
		if (gravity_2 != 0.0f)
		{
			local->at_14.f = (float)x87_round((double)stack_8C * stack_8C);
			local->at_C[1] = frame + 0x18u;
			local->at_C[0] = frame + 0x18u;
			gravity = piece + 0x50u;
			ecx = local->at_C[1];
			eax = local->at_C[0];
			t5 = x87_round((double)Vector3_z(gravity) * x87_float(local->at_14.u));
			t6 = x87_round(x87_round((double)Vector3_x(gravity) * x87_float(local->at_14.u)) + FLOAT_AT(ecx));
			t7 = x87_round(x87_round((double)Vector3_y(gravity) * x87_float(local->at_14.u)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t6;
			MEMF(eax + 4u) = (float)t7;
		}
		if (ChunkPiece_object(piece) != 0u)
		{
			angles = piece + 0x38u;
			MatrixSetEulerAngles(frame + 0x3Cu, ChunkPiece_angles_BITS(piece)[0], ChunkPiece_angles_BITS(piece)[1], ChunkPiece_angles_BITS(piece)[2]);
			Matrix3x3Multiply(frame + 0x60u, frame + 0x3Cu, piece + 0x10u);
			SceneObjectSetTransform(ChunkPiece_object(piece), frame + 0x60u, frame + 0x18u);
			local->at_C[0] = piece + 0x44u;
			local->at_C[1] = angles;
			angles_2 = angles;
			ebx = local->at_C[0];
			ecx = local->at_C[1];
			eax = angles_2;
			t8 = x87_round(FLOAT_AT(ebx + 8u) * stack_8C);
			t9 = x87_round(x87_round(FLOAT_AT(ebx) * stack_8C) + FLOAT_AT(ecx));
			t10 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack_8C) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t8 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t9;
			MEMF(eax + 4u) = (float)t10;
		}
		if (ChunkPiece_life_ms(piece) <= time_2 - ChunkPiece_thrown_time(piece))
		{
			scene_object = ChunkPiece_object(piece);
			if (scene_object != 0u)
			{
				vcSceneObjectChangeFlags(scene_object, 4u, 0u);
				ChunkPiece_is_free(piece) = 1u;
				pieces_thrown_2 = ChunksEffect_pieces_thrown(chunks_effect) - 1u;
				ChunksEffect_pieces_free(chunks_effect)++;
				ChunksEffect_pieces_thrown(chunks_effect) = pieces_thrown_2;
			}
		}
		pieces_thrown_3 = ChunksEffect_pieces_thrown(chunks_effect);
		eax = i_2 + 1u;
		ecx = local->at_24[0] + 1u;
		local->at_24[0] = ecx;
	} while ((int32_t)ecx < (int32_t)pieces_thrown_3);
	pieces_thrown_2 = ChunksEffect_pieces_thrown(chunks_effect);
	if (pieces_thrown_2 == 0u)
		GameObjectEntry_update(entry_2) = 0u;
	g_esp = g_esp + 0x84u;
	return pieces_thrown_2;
}

/* Starts a chunks effect: copies its EffectStart and time and asks for state 0, whose timer throws the
   pieces. */
void ChunksEffectStart(uint32_t effect, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t flags = 0;

	Effect_parent(effect) = EffectStart_parent(data);
	Effect_node(effect) = EffectStart_node(data);
	Effect_time(effect) = time;
	Effect_position(effect)[0] = EffectStart_position(data)[0];
	Effect_position(effect)[1] = EffectStart_position(data)[1];
	Effect_position(effect)[2] = EffectStart_position(data)[2];
	Effect_matrix(effect)[0] = EffectStart_matrix(data)[0];
	Effect_matrix(effect)[1] = EffectStart_matrix(data)[1];
	Effect_matrix(effect)[2] = EffectStart_matrix(data)[2];
	Effect_matrix(effect)[3] = EffectStart_matrix(data)[3];
	Effect_matrix(effect)[4] = EffectStart_matrix(data)[4];
	Effect_matrix(effect)[5] = EffectStart_matrix(data)[5];
	Effect_matrix(effect)[6] = EffectStart_matrix(data)[6];
	Effect_matrix(effect)[7] = EffectStart_matrix(data)[7];
	Effect_matrix(effect)[8] = EffectStart_matrix(data)[8];
	Effect_scale(effect) = EffectStart_scale(data);
	Effect_box(effect)[0] = EffectStart_box(data)[0];
	Effect_box(effect)[1] = EffectStart_box(data)[1];
	Effect_box(effect)[2] = EffectStart_box(data)[2];
	Effect_box(effect)[3] = EffectStart_box(data)[3];
	Effect_box(effect)[4] = EffectStart_box(data)[4];
	Effect_box(effect)[5] = EffectStart_box(data)[5];
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

/* Sets up a new chunks effect: takes its type's ChunksRecord, gives each of its piece_count pieces a
   clone of one of the scene's models picked at random, and resets them (ChunksEffectResetPieces). */
void ChunksEffectChildrenInit(uint32_t handle, uint32_t object)
{
	uint32_t chunks_effect = 0, i = 0, object_2 = 0, piece = 0, random_number = 0, record = 0, scene = 0, scene_export = 0, vc_object_cache_data = 0;
	uint32_t object_count = 0;

	chunks_effect = object;
	handle = (((int32_t)handle >> 11) & 0x7Fu) - 7u;
	if (handle <= 0xFu)
	{
		switch (handle)
		{
		case 0:
			record = Chunk1SmallEffectPiecesGet();
			break;
		case 1:
			record = Chunk1MediumEffectPiecesGet();
			break;
		case 2:
			record = Chunk1LargeEffectPiecesGet();
			break;
		case 3:
			record = CharacterDamageChunksSmallEffectPiecesGet();
			break;
		case 4:
			record = CharacterDamageChunksMedEffectPiecesGet();
			break;
		case 5:
			record = CharacterDamageChunksLargeGetEffectPieces();
			break;
		case 6:
			record = CharacterDamageChunksSmallBGetEffectPieces();
			break;
		case 7:
			record = CharacterDamageChunksMedBGetEffectPieces();
			break;
		case 8:
			record = CharacterDamageChunksLargeBGetEffectPieces();
			break;
		case 9:
			record = CharacterDamageChunksSmallGGetEffectPieces();
			break;
		case 10:
			record = CharacterDamageChunksMedGGetEffectPieces();
			break;
		case 11:
			record = CharacterDamageChunksLargeGGetEffectPieces();
			break;
		case 12:
			record = CharacterDamageChunksSmallWGetEffectPieces();
			break;
		case 13:
			record = CharacterDamageChunksMedWGetEffectPieces();
			break;
		case 14:
			record = CharacterDamageChunksLargeWGetEffectPieces();
			break;
		case 15:
			record = CyclopsDamageChunkEffectGetPieces();
			break;
		}
		ChunksEffect_record(chunks_effect) = record;
	}
	record = ChunksEffect_record(chunks_effect);
	ChunksEffect_spec(chunks_effect) = record + 8u;
	ChunksEffect_piece_count(chunks_effect) = ChunksRecord_piece_count(record);
	scene = ChunksRecord_scene(record);
	if (scene != vcObjectCacheHandle)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
			scene_export = 0u;
		else
		{
			vcObjectCacheHandle = scene;
			vc_object_cache_data = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			scene_export = vc_object_cache_data;
		}
	}
	else
		scene_export = vcObjectCacheData;
	i = 0u;
	object_count = vcSceneExport_object_count(scene_export);
	if (ChunksEffect_piece_count(chunks_effect) <= 0)
	{
		ChunksEffectResetPieces(chunks_effect);
		return;
	}
	piece = chunks_effect + 0x58u;
	do
	{
		random_number = vcRandom();
		object_2 = vcObjectClone(MEM32(vcSceneExport_objects(scene_export) + x86_urem64(0u, random_number, object_count) * 8u));
		ChunkPiece_object(piece) = object_2;
		piece += 0x68u;
		i++;
	} while ((int32_t)i < ChunksEffect_piece_count(chunks_effect));
	ChunksEffectResetPieces(chunks_effect);
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
	float at_C[3];
	uint32_t at_18;
	float centre[3];
	uint8_t gap_28[12];
	uint32_t at_34[8];
} ChunksEffectPiecesSpawn_Locals;

/* A chunks effect's throw: until ChunksSpec's throw_time is over, throws throw_count of its free pieces
   from the parent's node (or a random point of its box), each at a random speed and spin within
   throw_angle of the effect's direction, and waits throw_gap; after that it asks for state 1. */
void ChunksEffectPiecesSpawn(uint32_t effect, uint32_t entry, uint32_t time)
{
	ChunksEffectPiecesSpawn_Locals *local = NULL;
	uint32_t box = 0, box_2 = 0, center = 0, chunks_spec = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, flags = 0, frame = 0, game_object_entry = 0, i = 0, ignored = 0, ignored_2 = 0, parent = 0, piece = 0, piece_matrix = 0, piece_position = 0, piece_state = 0, pieces_thrown = 0, spec = 0, spin = 0, spin_random = 0, throw_angle = 0, throw_count = 0;
	uint32_t spec_2 = 0, time_2 = 0, entry_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, gravity = 0, ignored64 = 0, random_unit = 0, random_value = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x9Cu;
	frame = g_esp;
	local = (ChunksEffectPiecesSpawn_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	time_2 = time;
	spec = ChunksEffect_spec(effect);
	if (time - Effect_time(effect) <= MEM32(ChunksSpec_throw_time(spec)))
	{
		spin = ChunksSpec_spin(spec);
		local->at_34[3] = MEM32(spin);
		edx = MEM32(spin + 4u);
		local->at_34[5] = MEM32(spin + 8u);
		spin_random = ChunksSpec_spin_random(spec);
		local->at_34[4] = edx;
		local->at_34[0] = MEM32(spin_random);
		edx = MEM32(spin_random + 4u);
		ecx = MEM32(spin_random + 8u);
		local->at_34[1] = edx;
		t1 = MEM32(ChunksSpec_throw_count(spec));
		local->at_34[2] = ecx;
		local->at_18 = 0u;
		if (t1 <= 0u)
		{
			if (ChunksEffect_pieces_thrown(effect) > 0)
				GameObjectEntry_update(entry_2) = ChunksEffectUpdate_VA;
			GameObjectEntry_timer(entry_2) = MEM32(ChunksSpec_throw_gap(ChunksEffect_spec(effect)));
			g_esp = g_esp + 0x9Cu;
			return;
		}
		do
		{
			if (ChunksEffect_pieces_free(effect) > 0)
			{
				parent = Effect_parent(effect);
				if (parent == 0u)
				{
					box_2 = effect + 0x34u;
					local->at_34[7] = frame + 0xCu;
					ebx = effect + 0x40u;
					box = box_2;
					eax = local->at_34[7];
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(box + 4u));
					t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(box + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(box));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t2;
					ecx = frame + 0xCu;
					local->at_34[6] = 0x3F000000u;
					ebx = frame + 0xCu;
					eax = ecx;
					f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_34[6]));
					t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_34[6]));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_34[6]));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t3;
					vcBoxCenter(box_2, frame + 0x1Cu);
					random_unit = vcRandomUnit();
					local->position_x = (float)x87_round(x87_round(random_unit * (double)local->at_C[0]) + (double)local->centre[0]);
					random_unit = vcRandomUnit();
					local->position_y = (float)x87_round(x87_round(random_unit * (double)local->at_C[1]) + (double)local->centre[1]);
					random_unit = vcRandomUnit();
					local->position_z = (float)x87_round(x87_round(random_unit * (double)local->at_C[2]) + (double)local->centre[2]);
				}
				else
					SceneObjectGetAttachedTransform(parent, Effect_node(effect), frame + 0x78u, frame, &ignored, &ignored_2);
				i = 0u;
				if (ChunksEffect_piece_count(effect) <= 0)
					i = 0xFFFFFFFFu;
				else
				{
					piece_state = effect + 0x8Cu;
					while (MEM32(piece_state) != 1u)
					{
						piece_state += 0x68u;
						i++;
						if (ChunksEffect_piece_count(effect) <= (int32_t)i)
						{
							i = 0xFFFFFFFFu;
							break;
						}
					}
				}
				piece = i * 0x68u + effect + 0x58u;
				if (ChunkPiece_object(piece) != 0u)
				{
					Vector3_x(ChunkPiece_start_VA(piece)) = local->position_x;
					piece_position = piece + 4u;
					Vector3_y(ChunkPiece_start_VA(piece)) = local->position_y;
					Vector3_z(ChunkPiece_start_VA(piece)) = local->position_z;
					OrthonormalBasisBuildFromDirection(frame + 0x54u, effect + 0x18u, &ignored, &ignored_2);
					throw_angle = ChunksSpec_throw_angle(ChunksEffect_spec(effect));
					DirectionBuildRandomSpread(throw_angle, frame + 0x28u, frame + 0x54u, float_to_bits((float)FLOAT_AT(throw_angle)));
					VectorNormalize(frame + 0x28u, &ignored, &ignored64);
					piece_matrix = piece + 0x10u;
					OrthonormalBasisBuildFromDirection(piece_matrix, frame + 0x28u, &ignored, &ignored_2);
					spec_2 = ChunksEffect_spec(effect);
					f0 = vcRandomSpread();
					chunks_spec = spec_2;
					f0 = x87_round(x87_round(f0 * FLOAT_AT(ChunksSpec_speed_random(chunks_spec))) + FLOAT_AT(ChunksSpec_speed(chunks_spec)));
					ChunkPiece_thrown_time(piece) = time_2;
					ChunkPiece_speed(piece) = (float)f0;
					ChunkPiece_life_ms(piece) = MEM32(ChunksSpec_life(ChunksEffect_spec(effect)));
					gravity = LevelGravityGet();
					if (gravity != 0.0f)
					{
						Vector3_x(ChunkPiece_gravity_VA(piece)) = MEMF(ChunksSpec_gravity(ChunksEffect_spec(effect)));
						Vector3_y(ChunkPiece_gravity_VA(piece)) = MEMF(ChunksSpec_gravity(ChunksEffect_spec(effect)) + 4u);
						Vector3_z(ChunkPiece_gravity_VA(piece)) = MEMF(ChunksSpec_gravity(ChunksEffect_spec(effect)) + 8u);
					}
					ecx = local->at_34[0];
					center = local->at_34[3];
					ChunkPiece_angles(piece)[0] = 0.0f;
					ChunkPiece_angles(piece)[1] = 0.0f;
					ChunkPiece_angles(piece)[2] = 0.0f;
					RandomSpreadRange(center, ecx, &ecx, &random_value);
					ChunkPiece_spin(piece)[0] = (float)random_value;
					ecx = local->at_34[4];
					RandomSpreadRange(ecx, local->at_34[1], &ecx, &random_value);
					ChunkPiece_spin(piece)[1] = (float)random_value;
					RandomSpreadRange(local->at_34[5], local->at_34[2], &ecx, &random_value);
					ChunkPiece_spin(piece)[2] = (float)random_value;
					SceneObjectSetTransform(ChunkPiece_object(piece), piece_matrix, piece_position);
					vcSceneObjectChangeFlags(ChunkPiece_object(piece), 0u, 4u);
					EffectPiecesDeactivate(ChunkPiece_object(piece));
					EffectPiecesActivate(ChunkPiece_object(piece), MEM32(ChunksSpec_life(ChunksEffect_spec(effect))));
					ChunkPiece_is_free(piece) = 0u;
					pieces_thrown = ChunksEffect_pieces_thrown(effect) + 1u;
					ChunksEffect_pieces_free(effect)--;
					ChunksEffect_pieces_thrown(effect) = pieces_thrown;
				}
			}
			throw_count = MEM32(ChunksSpec_throw_count(ChunksEffect_spec(effect)));
			eax = local->at_18 + 1u;
			local->at_18 = eax;
		} while (eax < throw_count);
		if (ChunksEffect_pieces_thrown(effect) > 0)
			GameObjectEntry_update(entry_2) = ChunksEffectUpdate_VA;
		GameObjectEntry_timer(entry_2) = MEM32(ChunksSpec_throw_gap(ChunksEffect_spec(effect)));
		g_esp = g_esp + 0x9Cu;
		return;
	}
	game_object_entry = entry;
	flags = GameObjectEntry_flags(game_object_entry) | 1u;
	GameObjectEntry_next_state(game_object_entry) = 1;
	GameObjectEntry_flags(game_object_entry) = flags;
	g_esp = g_esp + 0x9Cu;
}

/* The state machine of the chunk effects (Effect 7 to 22, the chunks and the character damage chunks):
   how their objects answer each message in each state (GameObjectDeliver). Hands back whether one was
   answered. */
uint32_t ChunksEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, state_3 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	state_3 = state;
	game_object_message = message;
	if (state_3 != 0x7FFFu)
	{
		if (state_3 != 0u)
		{
			if (state_3 != 1u)
			{
				if (state_3 != 2u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				GameObjectDestroy(handle, &ignored, &ignored_2);
				return 1u;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				GameObjectEntry_timer(game_object_entry) = MEM32(ChunksSpec_end_wait(ChunksEffect_spec(object)));
				return state_3;
			}
			if (id == 0xFFFBu)
			{
				GameObjectEntry_flags(game_object_entry) |= 1u;
				GameObjectEntry_next_state(game_object_entry) = 2;
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			MEM32(data) = 0u;
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_timer(game_object_entry) = MEM32(ChunksSpec_delay(ChunksEffect_spec(object)));
			return 1u;
		}
		if (id != 0xFFFBu)
		{
			if (id != 0xFFFAu)
				return 0u;
			MEM32(data) = 0u;
			return 1u;
		}
		ChunksEffectPiecesSpawn(object, game_object_entry, time);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		ChunksEffectChildrenInit(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			ChunksEffectResetPieces(object);
			return 1u;
		}
		if (id != 0xFFFEu)
			return 0u;
		ChunksEffectReleasePieces(object);
		return 1u;
	}
	ChunksEffectStart(object_2, data, game_object_entry, time);
	return 1u;
}

/* Starts an attached effect: puts its particle system on the parent's node (at the start's place when
   there is no parent), shows it, restarts and unpauses it and asks for state 1. */
void SceneObjectAttachChild(uint32_t data, uint32_t time, uint32_t entry, uint32_t effect)
{
	uint32_t attach_bone = 0, flags = 0, ignored = 0, ignored_2 = 0, matrix = 0, node = 0, parent = 0;
	uint32_t effect_2 = 0, matrix_4 = 0;

	Effect_scale(effect) = EffectStart_scale(data);
	Effect_time(effect) = time;
	parent = EffectStart_parent(data);
	Effect_parent(effect) = parent;
	node = EffectStart_node(data);
	Effect_node(effect) = node;
	if (parent == 0u)
	{
		SceneObjectSetTransform(AttachedEffect_scene(effect), data + 0xCu, data);
		vcSceneObjectChangeFlags(AttachedEffect_scene(effect), 0u, 4u);
		vcParticleSystemRestart(AttachedEffect_scene(effect));
		vcParticleSystemSetPaused(AttachedEffect_scene(effect), 0u);
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	effect_2 = effect;
	matrix = effect + 0xCu;
	matrix_4 = matrix;
	if (node == 0xFFFFFFFFu)
	{
		vcSceneObjectGetTransform(parent, matrix_4, effect_2);
		SceneObjectSetTransform(AttachedEffect_scene(effect), matrix, effect);
		vcSceneObjectAttach(AttachedEffect_scene(effect), Effect_parent(effect), 0u);
		vcSceneObjectChangeFlags(AttachedEffect_scene(effect), 0u, 4u);
		vcParticleSystemRestart(AttachedEffect_scene(effect));
		vcParticleSystemSetPaused(AttachedEffect_scene(effect), 0u);
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	SceneObjectGetAttachedTransform(parent, node, matrix_4, effect_2, &ignored, &ignored_2);
	SceneObjectSetTransform(AttachedEffect_scene(effect), matrix, effect);
	attach_bone = ObjectGetAttachPointBone(Effect_parent(effect), Effect_node(effect));
	vcSceneObjectAttach(AttachedEffect_scene(effect), Effect_parent(effect), attach_bone);
	vcSceneObjectChangeFlags(AttachedEffect_scene(effect), 0u, 4u);
	vcParticleSystemRestart(AttachedEffect_scene(effect));
	vcParticleSystemSetPaused(AttachedEffect_scene(effect), 0u);
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 1;
	GameObjectEntry_flags(entry) = flags;
}

/* Sets up a new attached effect: takes its type's AttachedRecord into AttachedEffect.template and clones
   the record's particle system into AttachedEffect.scene. */
void EffectCloneSceneByType(uint32_t handle, uint32_t effect)
{
	uint32_t scene = 0, template = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x42u;
	if (handle > 0x11u)
	{
		scene = vcObjectClone(AttachedRecord_scene(AttachedEffect_template(effect)));
		AttachedEffect_scene(effect) = scene;
		return;
	}
	switch (handle)
	{
	case 0:
		template = SparksEffectSceneGet();
		break;
	case 2:
		template = DamageSmokeZenSmallEffectSceneGet();
		break;
	case 3:
		template = DamageSmokeEffectSceneGet();
		break;
	case 4:
		template = DamageSmokeZenLargeEffectSceneGet();
		break;
	case 5:
		template = DamageSmokeFastSmallEffectSceneGet();
		break;
	case 6:
		template = DamageSmokeFastMediumEffectSceneGet();
		break;
	case 1:
		template = DamageFireEffectSceneGet();
		break;
	case 7:
		template = BuildingSmoke01EffectSceneGet();
		break;
	case 8:
		template = BuildingSmoke02EffectSceneGet();
		break;
	case 9:
		template = BuildingSmoke03EffectSceneGet();
		break;
	case 10:
		template = BuildingGlass01EffectSceneGet();
		break;
	case 11:
		template = BuildingGlass02EffectSceneGet();
		break;
	case 12:
		template = BuildingGlass03EffectSceneGet();
		break;
	case 13:
		template = BuildingExplosion01EffectSceneGet();
		break;
	case 14:
		template = BuildingExplosion02EffectSceneGet();
		break;
	case 15:
		template = BuildingExplosion03EffectSceneGet();
		break;
	case 16:
		template = ScoutPodRadarEffectSceneGet();
		break;
	case 17:
		template = BuildingSmoulderEffectSceneGet();
		break;
	}
	AttachedEffect_template(effect) = template;
	scene = vcObjectClone(AttachedRecord_scene(AttachedEffect_template(effect)));
	AttachedEffect_scene(effect) = scene;
}

/* Winds an attached effect down: takes its particle system off the parent, stops it emitting and sets
   the timer to the longest one of its particles lives, after which the effect goes; with no particle
   system it goes at once. */
void GameObjectActivateSceneObject(uint32_t entry, uint32_t object)
{
	uint32_t flags = 0, object_data = 0, scene = 0, vc_object_cache_data = 0;

	scene = AttachedEffect_scene(object);
	if (scene == vcObjectCacheHandle)
	{
		object_data = vcObjectCacheData;
		if (object_data == 0u)
		{
			flags = GameObjectEntry_flags(entry) | 1u;
			GameObjectEntry_next_state(entry) = 3;
			GameObjectEntry_flags(entry) = flags;
			return;
		}
		vcSceneObjectAttach(AttachedEffect_scene(object), 0u, 0xFFFFFFFFu);
		vcParticleSystemStopEmitting(AttachedEffect_scene(object));
		GameObjectEntry_timer(entry) = vcParticleSystem_life_spread_ms(object_data) + vcParticleSystem_life_ms(object_data);
		return;
	}
	if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 3;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	vcObjectCacheHandle = scene;
	vc_object_cache_data = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	object_data = vc_object_cache_data;
	if (object_data == 0u)
	{
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 3;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	vcSceneObjectAttach(AttachedEffect_scene(object), 0u, 0xFFFFFFFFu);
	vcParticleSystemStopEmitting(AttachedEffect_scene(object));
	GameObjectEntry_timer(entry) = vcParticleSystem_life_spread_ms(object_data) + vcParticleSystem_life_ms(object_data);
}

/* The state machine of the attached effects (sparks, damage and building smoke, glass, explosions):
   clones its particle system and puts it on the parent for the record's life (-1: until destroyed).
   Destroyed or timed out, it stays until its last particles are gone (GameObjectActivateSceneObject). */
uint32_t AttachedEffectStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t attached_effect = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, life = 0, scene = 0, state_3 = 0;

	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	state_3 = state;
	if (state_3 != 0x7FFFu)
	{
		if (state_3 != 1u)
		{
			if (state_3 != 2u)
			{
				if (state_3 != 3u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				GameObjectDestroy(handle, &ignored, &ignored_2);
				return 1u;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				GameObjectActivateSceneObject(game_object_entry, object);
				return 1u;
			}
			if (id == 0xFFFBu)
			{
				GameObjectEntry_flags(game_object_entry) |= 1u;
				GameObjectEntry_next_state(game_object_entry) = 3;
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			MEM32(data) = 0u;
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			life = AttachedRecord_life(AttachedEffect_template(object));
			if (life == 0xFFFFFFFFu)
				return 1u;
			GameObjectEntry_timer(game_object_entry) = life;
			return state_3;
		}
		if (id == 0xFFFBu)
		{
			GameObjectDestroy(handle, &ignored, &ignored_2);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		MEM32(data) = 0u;
		GameObjectEntry_flags(game_object_entry) |= 1u;
		GameObjectEntry_next_state(game_object_entry) = 2;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		EffectCloneSceneByType(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
				return 0u;
			scene = AttachedEffect_scene(object);
			vcSceneObjectChangeFlags(scene, 4u, 0u);
			return 1u;
		}
		attached_effect = object;
		vcObjectRelease(AttachedEffect_scene(attached_effect));
		AttachedEffect_scene(attached_effect) = 0u;
		return 1u;
	}
	SceneObjectAttachChild(data, time, game_object_entry, object);
	return 1u;
}

/* Sets up a new burst effect: takes where its type keeps its BurstRecord (particle system, sounds and
   how many particles) into BurstEffect.template. */
void EffectCreateSceneByType(uint32_t handle, uint32_t effect)
{
	uint32_t template = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x34u;
	if (handle > 0xDu)
		return;
	switch (handle)
	{
	case 0:
		template = HitSpotRedEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 1:
		template = HitSpotBlueEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 2:
		template = DustLaserHitEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 3:
		template = WaterSplashEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 4:
		template = RockChunksEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 5:
		template = SmokeLightEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 6:
		template = FootDustEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 7:
		template = Explosion01EffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 8:
		template = Explosion01MedEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 9:
		template = Explosion01LargeEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 10:
		template = CyclopsExplosionEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 11:
		template = CrateExplosionEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 12:
		template = VeritechBulletsEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	case 13:
		template = DustFlybyEffectSceneGet();
		BurstEffect_template(effect) = template;
		return;
	}
}

/* The state machine of the 14 burst effects (hit spots, splashes, dust, explosions): a new one takes its
   type's record (EffectCreateSceneByType); started, it throws its particles, plays its sound and goes
   (BurstEffectStart). */
uint32_t BurstEffectStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t effect = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		EffectCreateSceneByType(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFBu)
			return 0u;
		GameObjectDestroy(handle, &ignored, &ignored_2);
		return 1u;
	}
	effect = object;
	BurstEffectStart(handle, effect, data);
	return 1u;
}

/* Sets up a new muzzle flash: takes its type's MuzzleFlashRecord into MuzzleFlashEffect.template and
   clones each of its scene objects into MuzzleFlashEffect.scenes. */
void GameObjectCloneTemplateSceneObjects(uint32_t object_handle, uint32_t object)
{
	uint32_t clone_handle = 0, i = 0, scene_slot = 0, template = 0, template_scene = 0;

	object_handle = (((int32_t)object_handle >> 11) & 0x7Fu) - 0x27u;
	if (object_handle <= 0xCu)
	{
		switch (object_handle)
		{
		case 0:
			template = VeritechMuzzleFlashEffectSceneObjectsGet();
			break;
		case 1:
			template = RDFDestroidMuzzleFlashEffectSceneObjectsGet();
			break;
		case 2:
			template = MuzzleFlashBlueEffectSceneObjectsGet();
			break;
		case 3:
			template = ZenCruiserTurretMuzzleEffectSceneObjectsGet();
			break;
		case 4:
			template = MakkCannonEffectSceneObjectsGet();
			break;
		case 5:
			template = MakkArmLaserEffectSceneObjectsGet();
			break;
		case 6:
			template = SpartanCannonEffectSceneObjectsGet();
			break;
		case 7:
			template = FPAMuzzleFlashEffectSceneObjectsGet();
			break;
		case 8:
			template = MPASniperEffectSceneObjectsGet();
			break;
		case 9:
			template = RDFTurretMuzzleEffectSceneObjectsGet();
			break;
		case 10:
			template = CyclopsTurretMuzzleEffectSceneObjectsGet();
			break;
		case 11:
			template = ZenDestroidMuzzleEffectSceneObjectsGet();
			break;
		case 12:
			template = ZenCruiserTurret1MuzzleEffectSceneObjectsGet();
			break;
		}
		MuzzleFlashEffect_template(object) = template;
	}
	i = 0u;
	if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)) <= 0)
		return;
	scene_slot = object + 0x5Cu;
	do
	{
		template_scene = MEM32(MuzzleFlashEffect_template(object) + i * 4u);
		if (template_scene == 0u)
			MEM32(scene_slot) = 0u;
		else
		{
			clone_handle = vcObjectClone(template_scene);
			MEM32(scene_slot) = clone_handle;
		}
		i++;
		scene_slot += 4u;
	} while ((int32_t)i < MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)));
}

/* Takes a destroyed muzzle flash's scenes off their parent and hides them. */
void MuzzleFlashEffectDetach(uint32_t object)
{
	uint32_t i = 0, scene = 0, scene_slot = 0;

	i = 0u;
	if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)) <= 0)
		return;
	scene_slot = object + 0x5Cu;
	do
	{
		scene = MEM32(scene_slot);
		if (scene != 0u)
		{
			vcSceneObjectAttach(scene, 0u, 0xFFFFFFFFu);
			vcSceneObjectChangeFlags(MEM32(scene_slot), 4u, 0u);
		}
		i++;
		scene_slot += 4u;
	} while ((int32_t)i < MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)));
}

/* Starts a muzzle flash: copies its EffectStart and time, puts each of its scenes on the parent's node
   with its animation begun, shows it and sets the timer to the record's life. */
void SceneAttachmentCreateFromTemplate(uint32_t data, uint32_t object, uint32_t entry, uint32_t time)
{
	uint32_t attach_bone = 0, eax = 0, game_object_entry = 0, matrix = 0, scene = 0, scene_slot = 0, template = 0, time_2 = 0;
	uint32_t stack_1FFFF8 = 0, entry_2 = 0;

	entry_2 = entry;
	Effect_position(object)[0] = EffectStart_position(data)[0];
	Effect_position(object)[1] = EffectStart_position(data)[1];
	Effect_position(object)[2] = EffectStart_position(data)[2];
	Effect_matrix(object)[0] = EffectStart_matrix(data)[0];
	Effect_matrix(object)[1] = EffectStart_matrix(data)[1];
	Effect_matrix(object)[2] = EffectStart_matrix(data)[2];
	Effect_matrix(object)[3] = EffectStart_matrix(data)[3];
	Effect_matrix(object)[4] = EffectStart_matrix(data)[4];
	Effect_matrix(object)[5] = EffectStart_matrix(data)[5];
	matrix = object + 0xCu;
	Effect_matrix(object)[6] = EffectStart_matrix(data)[6];
	Effect_matrix(object)[7] = EffectStart_matrix(data)[7];
	Effect_matrix(object)[8] = EffectStart_matrix(data)[8];
	Effect_scale(object) = EffectStart_scale(data);
	time_2 = time;
	Effect_time(object) = time_2;
	Effect_box(object)[0] = EffectStart_box(data)[0];
	Effect_box(object)[1] = EffectStart_box(data)[1];
	Effect_box(object)[2] = EffectStart_box(data)[2];
	Effect_box(object)[3] = EffectStart_box(data)[3];
	Effect_box(object)[4] = EffectStart_box(data)[4];
	Effect_box(object)[5] = EffectStart_box(data)[5];
	template = MuzzleFlashEffect_template(object);
	Effect_parent(object) = EffectStart_parent(data);
	Effect_node(object) = EffectStart_node(data);
	stack_1FFFF8 = 0u;
	if (MuzzleFlashRecord_count(template) <= 0)
	{
		game_object_entry = entry_2;
		GameObjectEntry_timer(game_object_entry) = MEM32(MuzzleFlashRecord_life(MuzzleFlashEffect_template(object)));
		GameObjectEntry_update(game_object_entry) = 0u;
		return;
	}
	scene_slot = object + 0x5Cu;
	do
	{
		scene = MEM32(scene_slot);
		if (scene != 0u)
		{
			SceneObjectSetTransform(scene, matrix, object);
			attach_bone = ObjectGetAttachPointBone(Effect_parent(object), Effect_node(object));
			vcSceneObjectAttach(MEM32(scene_slot), Effect_parent(object), attach_bone);
			vcObjectSetMorphStartTime(MEM32(scene_slot), time_2);
			EffectPieceReset(MEM32(scene_slot), 0u);
			vcSceneObjectChangeFlags(MEM32(scene_slot), 0u, 4u);
		}
		eax = stack_1FFFF8 + 1u;
		scene_slot += 4u;
		stack_1FFFF8 = eax;
	} while ((int32_t)eax < MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)));
	game_object_entry = entry_2;
	GameObjectEntry_timer(game_object_entry) = MEM32(MuzzleFlashRecord_life(MuzzleFlashEffect_template(object)));
	GameObjectEntry_update(game_object_entry) = 0u;
}

/* The state machine of the muzzle flash effects (Effect 39 to 51): how their objects answer each message
   in each state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MuzzleFlashEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, i = 0, id = 0, ignored = 0, ignored_2 = 0, muzzle_flash_effect = 0, scene_slot = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		GameObjectCloneTemplateSceneObjects(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id == 0xFFFAu)
			{
				MuzzleFlashEffectDetach(object);
				return 1u;
			}
			if (id != 0xFFFBu)
				return 0u;
			GameObjectDestroy(handle, &ignored, &ignored_2);
			return 1u;
		}
		muzzle_flash_effect = object;
		i = 0u;
		if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(muzzle_flash_effect)) <= 0)
			return 1u;
		scene_slot = muzzle_flash_effect + 0x5Cu;
		do
		{
			vcObjectRelease(MEM32(scene_slot));
			i++;
			scene_slot += 4u;
		} while ((int32_t)i < MuzzleFlashRecord_count(MuzzleFlashEffect_template(muzzle_flash_effect)));
		return 1u;
	}
	SceneAttachmentCreateFromTemplate(data, object, game_object_entry, time);
	return 1u;
}

/* Starts a trail effect: puts its trail on the parent's node (at the start's place when there is no
   parent), starts it empty (SceneObjectResetPointList), shows it and asks for state 1. */
void TrailEffectAttachSceneObject(uint32_t data, uint32_t game_object_entry, uint32_t object)
{
	uint32_t attach_bone = 0, flags = 0, frame = 0, ignored = 0, ignored_2 = 0, parent_2 = 0, time = 0, trail_effect = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	trail_effect = data;
	TrailEffect_parent(object) = TrailEffect_time(trail_effect);
	TrailEffect_node(object) = TrailEffect_parent(trail_effect);
	time = TrailEffect_time(trail_effect);
	if (time == 0u)
	{
		SceneObjectSetTransform(TrailEffect_scene(object), trail_effect + 0xCu, trail_effect);
		SceneObjectResetPointList(TrailEffect_scene(object));
		vcSceneObjectChangeFlags(TrailEffect_scene(object), 0u, 4u);
		flags = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = 1;
		GameObjectEntry_flags(game_object_entry) = flags;
		g_esp = g_esp + 0x30u;
		return;
	}
	parent_2 = TrailEffect_parent(trail_effect);
	if (parent_2 == 0xFFFFFFFFu)
	{
		vcSceneObjectGetTransform(time, frame + 0xCu, frame);
		SceneObjectSetTransform(TrailEffect_scene(object), frame + 0xCu, frame);
		vcSceneObjectAttach(TrailEffect_scene(object), TrailEffect_time(trail_effect), 0u);
		SceneObjectResetPointList(TrailEffect_scene(object));
		vcSceneObjectChangeFlags(TrailEffect_scene(object), 0u, 4u);
		flags = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = 1;
		GameObjectEntry_flags(game_object_entry) = flags;
		g_esp = g_esp + 0x30u;
		return;
	}
	SceneObjectGetAttachedTransform(time, parent_2, frame + 0xCu, frame, &ignored, &ignored_2);
	SceneObjectSetTransform(TrailEffect_scene(object), frame + 0xCu, frame);
	attach_bone = ObjectGetAttachPointBone(TrailEffect_time(trail_effect), TrailEffect_parent(trail_effect));
	vcSceneObjectAttach(TrailEffect_scene(object), TrailEffect_time(trail_effect), attach_bone);
	SceneObjectResetPointList(TrailEffect_scene(object));
	vcSceneObjectChangeFlags(TrailEffect_scene(object), 0u, 4u);
	flags = GameObjectEntry_flags(game_object_entry) | 1u;
	GameObjectEntry_next_state(game_object_entry) = 1;
	GameObjectEntry_flags(game_object_entry) = flags;
	g_esp = g_esp + 0x30u;
}

/* Sets up a new trail effect: takes its type's TrailRecord and makes its vcGeometryTrail with the
   record's material, constants and point count, hidden. */
void TrailEffectCreateSceneObject(uint32_t handle, uint32_t object)
{
	uint32_t record = 0, record_2 = 0, scene = 0, trail_data = 0, trail_scene = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x17u;
	if (handle <= 3u)
	{
		switch (handle)
		{
		case 1:
			record = FighterContrailEffectRecordGet();
			break;
		case 2:
			record = LightMissileContrailEffectRecordGet();
			break;
		case 3:
			record = MotionTrailEffectRecordGet();
			break;
		case 0:
			record = HeavyMissileContrailEffectRecordGet();
			break;
		}
		TrailEffect_record(object) = record;
	}
	scene = vcObjectCreate(0xDu);
	record_2 = TrailEffect_record(object);
	TrailEffect_scene(object) = scene;
	trail_scene = TrailRecord_scene(record_2);
	if (trail_scene != 0u)
		vcGeometryTrailSetMaterial(trail_scene, scene, trail_scene);
	scene = TrailEffect_scene(object);
	if (scene == vcObjectCacheHandle)
	{
		trail_data = vcObjectCacheData;
		vcGeometryTrail_life_ms(trail_data) = MEM32(TrailRecord_life(TrailEffect_record(object)));
		vcGeometryTrail_fade_ms(trail_data) = MEM32(TrailRecord_fade(TrailEffect_record(object)));
		vcGeometryTrail_gap_ms(trail_data) = MEM32(TrailRecord_gap(TrailEffect_record(object)));
		vcGeometryTrail_width(trail_data) = MEMF(TrailRecord_width(TrailEffect_record(object)));
		vcGeometryTrail_min_distance(trail_data) = MEMF(TrailRecord_min_distance(TrailEffect_record(object)));
		vcGeometryTrail_distance_fade(trail_data) = MEM32(TrailRecord_distance_fade(TrailEffect_record(object)));
		vcGeometryTrail_fade_start_distance(trail_data) = MEMF(TrailRecord_fade_near(TrailEffect_record(object)));
		vcGeometryTrail_fade_end_distance(trail_data) = MEMF(TrailRecord_fade_far(TrailEffect_record(object)));
		vcSceneObjectChangeFlags(TrailEffect_scene(object), 0x12006u, 0u);
		vcGeometryTrailSetPointCount(TrailEffect_scene(object), MEM32(TrailRecord_point_count(TrailEffect_record(object))));
		return;
	}
	if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
	{
		trail_data = 0u;
		vcGeometryTrail_life_ms(trail_data) = MEM32(TrailRecord_life(TrailEffect_record(object)));
		vcGeometryTrail_fade_ms(trail_data) = MEM32(TrailRecord_fade(TrailEffect_record(object)));
		vcGeometryTrail_gap_ms(trail_data) = MEM32(TrailRecord_gap(TrailEffect_record(object)));
		vcGeometryTrail_width(trail_data) = MEMF(TrailRecord_width(TrailEffect_record(object)));
		vcGeometryTrail_min_distance(trail_data) = MEMF(TrailRecord_min_distance(TrailEffect_record(object)));
		vcGeometryTrail_distance_fade(trail_data) = MEM32(TrailRecord_distance_fade(TrailEffect_record(object)));
		vcGeometryTrail_fade_start_distance(trail_data) = MEMF(TrailRecord_fade_near(TrailEffect_record(object)));
		vcGeometryTrail_fade_end_distance(trail_data) = MEMF(TrailRecord_fade_far(TrailEffect_record(object)));
		vcSceneObjectChangeFlags(TrailEffect_scene(object), 0x12006u, 0u);
		vcGeometryTrailSetPointCount(TrailEffect_scene(object), MEM32(TrailRecord_point_count(TrailEffect_record(object))));
		return;
	}
	vcObjectCacheHandle = scene;
	trail_data = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene >> 16)));
	vcObjectCacheData = trail_data;
	vcGeometryTrail_life_ms(trail_data) = MEM32(TrailRecord_life(TrailEffect_record(object)));
	vcGeometryTrail_fade_ms(trail_data) = MEM32(TrailRecord_fade(TrailEffect_record(object)));
	vcGeometryTrail_gap_ms(trail_data) = MEM32(TrailRecord_gap(TrailEffect_record(object)));
	vcGeometryTrail_width(trail_data) = MEMF(TrailRecord_width(TrailEffect_record(object)));
	vcGeometryTrail_min_distance(trail_data) = MEMF(TrailRecord_min_distance(TrailEffect_record(object)));
	vcGeometryTrail_distance_fade(trail_data) = MEM32(TrailRecord_distance_fade(TrailEffect_record(object)));
	vcGeometryTrail_fade_start_distance(trail_data) = MEMF(TrailRecord_fade_near(TrailEffect_record(object)));
	vcGeometryTrail_fade_end_distance(trail_data) = MEMF(TrailRecord_fade_far(TrailEffect_record(object)));
	vcSceneObjectChangeFlags(TrailEffect_scene(object), 0x12006u, 0u);
	vcGeometryTrailSetPointCount(TrailEffect_scene(object), MEM32(TrailRecord_point_count(TrailEffect_record(object))));
}

/* Unused: an entry in the middle of TrailEffectCreateSceneObject, from where the record's constants, the
   flags and the point count go to the trail. */
uint32_t TrailEffectUpdateSceneObjectTransform(uint32_t trail_effect)
{
	uint32_t trail_data = 0;

	trail_data = vcObjectCacheData;
	vcGeometryTrail_life_ms(trail_data) = MEM32(TrailRecord_life(TrailEffect_record(trail_effect)));
	vcGeometryTrail_fade_ms(trail_data) = MEM32(TrailRecord_fade(TrailEffect_record(trail_effect)));
	vcGeometryTrail_gap_ms(trail_data) = MEM32(TrailRecord_gap(TrailEffect_record(trail_effect)));
	vcGeometryTrail_width(trail_data) = MEMF(TrailRecord_width(TrailEffect_record(trail_effect)));
	vcGeometryTrail_min_distance(trail_data) = MEMF(TrailRecord_min_distance(TrailEffect_record(trail_effect)));
	vcGeometryTrail_distance_fade(trail_data) = MEM32(TrailRecord_distance_fade(TrailEffect_record(trail_effect)));
	vcGeometryTrail_fade_start_distance(trail_data) = MEMF(TrailRecord_fade_near(TrailEffect_record(trail_effect)));
	vcGeometryTrail_fade_end_distance(trail_data) = MEMF(TrailRecord_fade_far(TrailEffect_record(trail_effect)));
	vcSceneObjectChangeFlags(TrailEffect_scene(trail_effect), 0x12006u, 0u);
	return vcGeometryTrailSetPointCount(TrailEffect_scene(trail_effect), MEM32(TrailRecord_point_count(TrailEffect_record(trail_effect))));
}

/* The state machine of the trail effects, the missiles' contrails (Effect 23 to 25) and
   MotionTrailEffect: how their objects answer each message in each state (GameObjectDeliver). Hands back
   whether one was answered. */
uint32_t TrailEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, scene = 0, state_3 = 0, trail_effect = 0;

	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	state_3 = state;
	if (state_3 != 0x7FFFu)
	{
		if (state_3 == 1u)
		{
			if (GameObjectMessage_id(game_object_message) != 0xFFFAu)
				return 0u;
			MEM32(data) = 0u;
			scene = TrailEffect_scene(object);
			vcSceneObjectAttach(scene, 0u, 0xFFFFFFFFu);
			GameObjectEntry_flags(game_object_entry) |= state_3;
			GameObjectEntry_next_state(game_object_entry) = 2;
			return state_3;
		}
		if (state_3 != 2u)
		{
			if (state_3 != 3u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
				return 0u;
			GameObjectDestroy(handle, &ignored, &ignored_2);
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_timer(game_object_entry) = MEM32(TrailRecord_life(TrailEffect_record(object)));
			return 1u;
		}
		if (id == 0xFFFBu)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 3;
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		MEM32(data) = 0u;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		TrailEffectCreateSceneObject(handle, object);
		return 1u;
	}
	if (id == 0xFFF9u)
	{
		TrailEffectAttachSceneObject(data, game_object_entry, object);
		return 1u;
	}
	if (id != 0xFFFEu)
	{
		if (id != 0xFFFAu)
			return 0u;
		scene = TrailEffect_scene(object);
		vcSceneObjectChangeFlags(scene, 4u, 0u);
		return 1u;
	}
	trail_effect = object;
	vcObjectRelease(TrailEffect_scene(trail_effect));
	TrailEffect_scene(trail_effect) = 0u;
	return 1u;
}

/* Starts a blast: makes its record's smoke_puffs smoke puffs (SmokeLight02EffectCreateBurst) and its
   explosion effect, plays the next sound of one of its two explosion lists, picked at random, and
   destroys itself. */
void BlastEffectStart(uint32_t data, uint32_t object, uint32_t object_handle, uint32_t time)
{
	uint32_t ignored = 0, ignored_2 = 0, object_handle_2 = 0, record = 0;
	uint32_t object_2 = 0, vc_object_list = 0, object_handle_3 = 0;
	double random_unit = 0;

	object_handle_3 = object_handle;
	BlastEffect_position(object)[0] = EffectStart_position(data)[0];
	BlastEffect_position(object)[1] = EffectStart_position(data)[1];
	BlastEffect_position(object)[2] = EffectStart_position(data)[2];
	BlastEffect_matrix(object)[0] = EffectStart_matrix(data)[0];
	BlastEffect_matrix(object)[1] = EffectStart_matrix(data)[1];
	BlastEffect_matrix(object)[2] = EffectStart_matrix(data)[2];
	BlastEffect_matrix(object)[3] = EffectStart_matrix(data)[3];
	BlastEffect_matrix(object)[4] = EffectStart_matrix(data)[4];
	BlastEffect_matrix(object)[5] = EffectStart_matrix(data)[5];
	BlastEffect_matrix(object)[6] = EffectStart_matrix(data)[6];
	BlastEffect_matrix(object)[7] = EffectStart_matrix(data)[7];
	BlastEffect_matrix(object)[8] = EffectStart_matrix(data)[8];
	record = BlastEffect_record(object);
	BlastEffect_scale(object) = EffectStart_scale(data);
	BlastEffect_time(object) = time;
	SmokeLight02EffectCreateBurst(BlastRecord_smoke_puffs(record), object);
	EffectCreateInstance(BlastRecord_effect(BlastEffect_record(object)), 0u, 0xFFFFFFFFu, 0u, object, object + 0xCu, 0u, &ignored, &ignored_2);
	random_unit = vcRandomUnit();
	object_2 = object;
	if (!(random_unit < 0.5))
		vc_object_list = BlastEffect_record(object) + 0x50u;
	else
		vc_object_list = BlastEffect_record(object) + 8u;
	object_handle_2 = vcObjectListGetNext(vc_object_list);
	vcSoundPlayAtPoint(object_handle_2, object_2);
	GameObjectDestroy(object_handle_3, &ignored, &ignored_2);
}

/* Sets up a new blast effect: takes its type's BlastRecord into BlastEffect.record. */
void BlastEffectSetRecord(uint32_t object_handle, uint32_t object)
{
	uint32_t record = 0;

	object_handle = ((int32_t)object_handle >> 11) & 0x7Fu;
	if (object_handle > 4u)
		return;
	switch (object_handle)
	{
	case 0:
		record = Explosion01BlastEffectRecordGet();
		BlastEffect_record(object) = record;
		return;
	case 1:
		record = Explosion01MedBlastEffectRecordGet();
		BlastEffect_record(object) = record;
		return;
	case 2:
		record = Explosion01LargeBlastEffectRecordGet();
		BlastEffect_record(object) = record;
		return;
	case 3:
		record = CyclopsExplosionBlastEffectRecordGet();
		BlastEffect_record(object) = record;
		return;
	case 4:
		record = CrateExplosionBlastEffectRecordGet();
		BlastEffect_record(object) = record;
		return;
	}
}

/* The blast effects' state machine (Effect 0 to 4): on 0xFFFF picks its type's record
   (BlastEffectSetRecord), on 0xFFF9 starts the blast (BlastEffectStart): the explosion effect of the
   record, its smoke puffs and one of its two sounds. */
uint32_t BlastEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t blast_effect = 0, game_object_message = 0, handle = 0, id = 0, object_handle = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		BlastEffectSetRecord(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
			return 0u;
		return 1u;
	}
	blast_effect = object;
	object_handle = handle;
	BlastEffectStart(data, blast_effect, object_handle, time);
	return 1u;
}

/* Hands SceneAttachmentCreate the sound list of Effect 85, a type nothing registers: the list is never
   filled. */
uint32_t SceneAttachmentGetTemplate(void)
{
	return SceneAttachmentTemplateSounds_VA;
}

void EffectFamilyRegister_entry(void)
{
	EffectFamilyRegister();
	g_esp += 4u;
}

void EffectFamilyShutdown_entry(void)
{
	EffectFamilyShutdown();
	g_esp += 4u;
}

void EffectCreateInstance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	EffectCreateInstance(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void EffectAttachSceneObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectAttachSceneObjects(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustEffectSelectTemplateAndCloneSceneObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ThrustEffectSelectTemplateAndCloneSceneObjects(g_eax, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneAttachmentGetType_entry(void)
{
	g_eax = SceneAttachmentGetType();
	g_esp += 4u;
}

void BuildingDebrisEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingDebrisEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingDebrisEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingDebrisEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingDebrisEffect_Register_entry(void)
{
	BuildingDebrisEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SparksLoopEffectSoundsGet_entry(void)
{
	g_eax = SparksLoopEffectSoundsGet();
	g_esp += 4u;
}

void SparksLoopEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SparksLoopEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SparksLoopEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SparksLoopEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SparksLoopEffect_Register_entry(void)
{
	SparksLoopEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ReconLightEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ReconLightEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ReconLightEffectSceneGet_entry(void)
{
	g_eax = ReconLightEffectSceneGet();
	g_esp += 4u;
}

void ReconLightEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ReconLightEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ReconLightEffect_Register_entry(void)
{
	ReconLightEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SmokeLight02EffectInitState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SmokeLight02EffectInitState(g_eax, g_esi, ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SmokeLight02Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SmokeLight02Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02EffectCloneParticles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SmokeLight02EffectCloneParticles(ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02EffectUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SmokeLight02EffectUpdate(g_eax, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02Effect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SmokeLight02Effect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLight02Effect_Register_entry(void)
{
	SmokeLight02Effect_Register(ARG32(0));
	g_esp += 4u;
}

void SmokeLight02EffectCreateBurst_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SmokeLight02EffectCreateBurst(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrownObjectEffectInit_entry(void)
{
	ThrownObjectEffectInit(g_eax, g_ecx, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void ThrownObjectEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrownObjectEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrownObjectEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrownObjectEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrownObjectEffectMove_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ThrownObjectEffectMove(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrownObjectEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrownObjectEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrownObjectEffect_Register_entry(void)
{
	ThrownObjectEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CyclopsDamageChunkEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsDamageChunkEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDamageChunkEffectGetPieces_entry(void)
{
	g_eax = CyclopsDamageChunkEffectGetPieces();
	g_esp += 4u;
}

void CyclopsDamageChunkEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsDamageChunkEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDamageChunkEffect_Register_entry(void)
{
	CyclopsDamageChunkEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksLargeWEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeWEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeWGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksLargeWGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksLargeWEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeWEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeWEffect_Register_entry(void)
{
	CharacterDamageChunksLargeWEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksMedWEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedWEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedWGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksMedWGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksMedWEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedWEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedWEffect_Register_entry(void)
{
	CharacterDamageChunksMedWEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksSmallWEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallWEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallWGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksSmallWGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksSmallWEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallWEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallWEffect_Register_entry(void)
{
	CharacterDamageChunksSmallWEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksLargeGEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeGEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeGGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksLargeGGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksLargeGEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeGEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeGEffect_Register_entry(void)
{
	CharacterDamageChunksLargeGEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksMedGEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedGEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedGGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksMedGGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksMedGEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedGEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedGEffect_Register_entry(void)
{
	CharacterDamageChunksMedGEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksSmallGEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallGEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallGGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksSmallGGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksSmallGEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallGEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallGEffect_Register_entry(void)
{
	CharacterDamageChunksSmallGEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksLargeBEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeBEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeBGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksLargeBGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksLargeBEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeBEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeBEffect_Register_entry(void)
{
	CharacterDamageChunksLargeBEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksMedBEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedBEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedBGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksMedBGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksMedBEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedBEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedBEffect_Register_entry(void)
{
	CharacterDamageChunksMedBEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksSmallBEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallBEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallBGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksSmallBGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksSmallBEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallBEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallBEffect_Register_entry(void)
{
	CharacterDamageChunksSmallBEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksLargeEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeGetEffectPieces_entry(void)
{
	g_eax = CharacterDamageChunksLargeGetEffectPieces();
	g_esp += 4u;
}

void CharacterDamageChunksLargeEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksLargeEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksLargeEffect_Register_entry(void)
{
	CharacterDamageChunksLargeEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksMedEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedEffectPiecesGet_entry(void)
{
	g_eax = CharacterDamageChunksMedEffectPiecesGet();
	g_esp += 4u;
}

void CharacterDamageChunksMedEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksMedEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksMedEffect_Register_entry(void)
{
	CharacterDamageChunksMedEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CharacterDamageChunksSmallEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallEffectPiecesGet_entry(void)
{
	g_eax = CharacterDamageChunksSmallEffectPiecesGet();
	g_esp += 4u;
}

void CharacterDamageChunksSmallEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CharacterDamageChunksSmallEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CharacterDamageChunksSmallEffect_Register_entry(void)
{
	CharacterDamageChunksSmallEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Chunk1LargeEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1LargeEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1LargeEffectPiecesGet_entry(void)
{
	g_eax = Chunk1LargeEffectPiecesGet();
	g_esp += 4u;
}

void Chunk1LargeEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1LargeEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1LargeEffect_Register_entry(void)
{
	Chunk1LargeEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Chunk1MediumEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1MediumEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1MediumEffectPiecesGet_entry(void)
{
	g_eax = Chunk1MediumEffectPiecesGet();
	g_esp += 4u;
}

void Chunk1MediumEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1MediumEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1MediumEffect_Register_entry(void)
{
	Chunk1MediumEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Chunk1SmallEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1SmallEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1SmallEffectPiecesGet_entry(void)
{
	g_eax = Chunk1SmallEffectPiecesGet();
	g_esp += 4u;
}

void Chunk1SmallEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Chunk1SmallEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Chunk1SmallEffect_Register_entry(void)
{
	Chunk1SmallEffect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingSmoulderEffectSceneGet_entry(void)
{
	g_eax = BuildingSmoulderEffectSceneGet();
	g_esp += 4u;
}

void BuildingSmoulderEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoulderEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoulderEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoulderEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoulderEffect_Register_entry(void)
{
	BuildingSmoulderEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ScoutPodRadarEffectSceneGet_entry(void)
{
	g_eax = ScoutPodRadarEffectSceneGet();
	g_esp += 4u;
}

void ScoutPodRadarEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScoutPodRadarEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScoutPodRadarEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScoutPodRadarEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScoutPodRadarEffect_Register_entry(void)
{
	ScoutPodRadarEffect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingExplosion03EffectSceneGet_entry(void)
{
	g_eax = BuildingExplosion03EffectSceneGet();
	g_esp += 4u;
}

void BuildingExplosion03Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion03Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion03Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion03Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion03Effect_Register_entry(void)
{
	BuildingExplosion03Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingExplosion02EffectSceneGet_entry(void)
{
	g_eax = BuildingExplosion02EffectSceneGet();
	g_esp += 4u;
}

void BuildingExplosion02Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion02Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion02Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion02Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion02Effect_Register_entry(void)
{
	BuildingExplosion02Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingExplosion01EffectSceneGet_entry(void)
{
	g_eax = BuildingExplosion01EffectSceneGet();
	g_esp += 4u;
}

void BuildingExplosion01Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion01Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion01Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingExplosion01Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingExplosion01Effect_Register_entry(void)
{
	BuildingExplosion01Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingGlass03EffectSceneGet_entry(void)
{
	g_eax = BuildingGlass03EffectSceneGet();
	g_esp += 4u;
}

void BuildingGlass03Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass03Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass03Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass03Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass03Effect_Register_entry(void)
{
	BuildingGlass03Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingGlass02EffectSceneGet_entry(void)
{
	g_eax = BuildingGlass02EffectSceneGet();
	g_esp += 4u;
}

void BuildingGlass02Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass02Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass02Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass02Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass02Effect_Register_entry(void)
{
	BuildingGlass02Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingGlass01EffectSceneGet_entry(void)
{
	g_eax = BuildingGlass01EffectSceneGet();
	g_esp += 4u;
}

void BuildingGlass01Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass01Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass01Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingGlass01Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingGlass01Effect_Register_entry(void)
{
	BuildingGlass01Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingSmoke03EffectSceneGet_entry(void)
{
	g_eax = BuildingSmoke03EffectSceneGet();
	g_esp += 4u;
}

void BuildingSmoke03Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke03Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke03Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke03Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke03Effect_Register_entry(void)
{
	BuildingSmoke03Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingSmoke02EffectSceneGet_entry(void)
{
	g_eax = BuildingSmoke02EffectSceneGet();
	g_esp += 4u;
}

void BuildingSmoke02Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke02Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke02Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke02Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke02Effect_Register_entry(void)
{
	BuildingSmoke02Effect_Register(ARG32(0));
	g_esp += 4u;
}

void BuildingSmoke01EffectSceneGet_entry(void)
{
	g_eax = BuildingSmoke01EffectSceneGet();
	g_esp += 4u;
}

void BuildingSmoke01Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke01Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke01Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BuildingSmoke01Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BuildingSmoke01Effect_Register_entry(void)
{
	BuildingSmoke01Effect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageSmokeFastMediumEffectSceneGet_entry(void)
{
	g_eax = DamageSmokeFastMediumEffectSceneGet();
	g_esp += 4u;
}

void DamageSmokeFastMediumEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeFastMediumEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeFastMediumEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeFastMediumEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeFastMediumEffect_Register_entry(void)
{
	DamageSmokeFastMediumEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageSmokeFastSmallEffectSceneGet_entry(void)
{
	g_eax = DamageSmokeFastSmallEffectSceneGet();
	g_esp += 4u;
}

void DamageSmokeFastSmallEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeFastSmallEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeFastSmallEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeFastSmallEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeFastSmallEffect_Register_entry(void)
{
	DamageSmokeFastSmallEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageSmokeZenLargeEffectSceneGet_entry(void)
{
	g_eax = DamageSmokeZenLargeEffectSceneGet();
	g_esp += 4u;
}

void DamageSmokeZenLargeEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeZenLargeEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeZenLargeEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeZenLargeEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeZenLargeEffect_Register_entry(void)
{
	DamageSmokeZenLargeEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageSmokeEffectSceneGet_entry(void)
{
	g_eax = DamageSmokeEffectSceneGet();
	g_esp += 4u;
}

void DamageSmokeEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeEffect_Register_entry(void)
{
	DamageSmokeEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageSmokeZenSmallEffectSceneGet_entry(void)
{
	g_eax = DamageSmokeZenSmallEffectSceneGet();
	g_esp += 4u;
}

void DamageSmokeZenSmallEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeZenSmallEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeZenSmallEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageSmokeZenSmallEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageSmokeZenSmallEffect_Register_entry(void)
{
	DamageSmokeZenSmallEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DamageFireEffectSceneGet_entry(void)
{
	g_eax = DamageFireEffectSceneGet();
	g_esp += 4u;
}

void DamageFireEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageFireEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageFireEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DamageFireEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DamageFireEffect_Register_entry(void)
{
	DamageFireEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SparksEffectSceneGet_entry(void)
{
	g_eax = SparksEffectSceneGet();
	g_esp += 4u;
}

void SparksEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SparksEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SparksEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SparksEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SparksEffect_Register_entry(void)
{
	SparksEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DustFlybyEffectSceneGet_entry(void)
{
	g_eax = DustFlybyEffectSceneGet();
	g_esp += 4u;
}

void DustFlybyEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustFlybyEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustFlybyEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustFlybyEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustFlybyEffect_Register_entry(void)
{
	DustFlybyEffect_Register(ARG32(0));
	g_esp += 4u;
}

void VeritechBulletsEffectSceneGet_entry(void)
{
	g_eax = VeritechBulletsEffectSceneGet();
	g_esp += 4u;
}

void VeritechBulletsEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VeritechBulletsEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VeritechBulletsEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VeritechBulletsEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VeritechBulletsEffect_Register_entry(void)
{
	VeritechBulletsEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CrateExplosionEffectSceneGet_entry(void)
{
	g_eax = CrateExplosionEffectSceneGet();
	g_esp += 4u;
}

void CrateExplosionEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CrateExplosionEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CrateExplosionEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CrateExplosionEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CrateExplosionEffect_Register_entry(void)
{
	CrateExplosionEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CyclopsExplosionEffectSceneGet_entry(void)
{
	g_eax = CyclopsExplosionEffectSceneGet();
	g_esp += 4u;
}

void CyclopsExplosionEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsExplosionEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsExplosionEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsExplosionEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsExplosionEffect_Register_entry(void)
{
	CyclopsExplosionEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01LargeEffectSceneGet_entry(void)
{
	g_eax = Explosion01LargeEffectSceneGet();
	g_esp += 4u;
}

void Explosion01LargeEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01LargeEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01LargeEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01LargeEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01LargeEffect_Register_entry(void)
{
	Explosion01LargeEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01MedEffectSceneGet_entry(void)
{
	g_eax = Explosion01MedEffectSceneGet();
	g_esp += 4u;
}

void Explosion01MedEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01MedEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01MedEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01MedEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01MedEffect_Register_entry(void)
{
	Explosion01MedEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01EffectSceneGet_entry(void)
{
	g_eax = Explosion01EffectSceneGet();
	g_esp += 4u;
}

void Explosion01Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01Effect_Register_entry(void)
{
	Explosion01Effect_Register(ARG32(0));
	g_esp += 4u;
}

void FootDustEffectSceneGet_entry(void)
{
	g_eax = FootDustEffectSceneGet();
	g_esp += 4u;
}

void FootDustEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FootDustEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FootDustEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FootDustEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FootDustEffect_Register_entry(void)
{
	FootDustEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SmokeLightEffectSceneGet_entry(void)
{
	g_eax = SmokeLightEffectSceneGet();
	g_esp += 4u;
}

void SmokeLightEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SmokeLightEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLightEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SmokeLightEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SmokeLightEffect_Register_entry(void)
{
	SmokeLightEffect_Register(ARG32(0));
	g_esp += 4u;
}

void RockChunksEffectSceneGet_entry(void)
{
	g_eax = RockChunksEffectSceneGet();
	g_esp += 4u;
}

void RockChunksEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RockChunksEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RockChunksEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RockChunksEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RockChunksEffect_Register_entry(void)
{
	RockChunksEffect_Register(ARG32(0));
	g_esp += 4u;
}

void WaterSplashEffectSceneGet_entry(void)
{
	g_eax = WaterSplashEffectSceneGet();
	g_esp += 4u;
}

void WaterSplashEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterSplashEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSplashEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterSplashEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSplashEffect_Register_entry(void)
{
	WaterSplashEffect_Register(ARG32(0));
	g_esp += 4u;
}

void DustLaserHitEffectSceneGet_entry(void)
{
	g_eax = DustLaserHitEffectSceneGet();
	g_esp += 4u;
}

void DustLaserHitEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustLaserHitEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustLaserHitEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustLaserHitEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustLaserHitEffect_Register_entry(void)
{
	DustLaserHitEffect_Register(ARG32(0));
	g_esp += 4u;
}

void HitSpotBlueEffectSceneGet_entry(void)
{
	g_eax = HitSpotBlueEffectSceneGet();
	g_esp += 4u;
}

void HitSpotBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HitSpotBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HitSpotBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HitSpotBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HitSpotBlueEffect_Register_entry(void)
{
	HitSpotBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void HitSpotRedEffectSceneGet_entry(void)
{
	g_eax = HitSpotRedEffectSceneGet();
	g_esp += 4u;
}

void HitSpotRedEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HitSpotRedEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HitSpotRedEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HitSpotRedEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HitSpotRedEffect_Register_entry(void)
{
	HitSpotRedEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCruiserTurret1MuzzleEffectSceneObjectsGet_entry(void)
{
	g_eax = ZenCruiserTurret1MuzzleEffectSceneObjectsGet();
	g_esp += 4u;
}

void ZenCruiserTurret1MuzzleEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurret1MuzzleEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurret1MuzzleEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurret1MuzzleEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurret1MuzzleEffect_Register_entry(void)
{
	ZenCruiserTurret1MuzzleEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenDestroidMuzzleEffectSceneObjectsGet_entry(void)
{
	g_eax = ZenDestroidMuzzleEffectSceneObjectsGet();
	g_esp += 4u;
}

void ZenDestroidMuzzleEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenDestroidMuzzleEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenDestroidMuzzleEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenDestroidMuzzleEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenDestroidMuzzleEffect_Register_entry(void)
{
	ZenDestroidMuzzleEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CyclopsTurretMuzzleEffectSceneObjectsGet_entry(void)
{
	g_eax = CyclopsTurretMuzzleEffectSceneObjectsGet();
	g_esp += 4u;
}

void CyclopsTurretMuzzleEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsTurretMuzzleEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsTurretMuzzleEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsTurretMuzzleEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsTurretMuzzleEffect_Register_entry(void)
{
	CyclopsTurretMuzzleEffect_Register(ARG32(0));
	g_esp += 4u;
}

void RDFTurretMuzzleEffectSceneObjectsGet_entry(void)
{
	g_eax = RDFTurretMuzzleEffectSceneObjectsGet();
	g_esp += 4u;
}

void RDFTurretMuzzleEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFTurretMuzzleEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFTurretMuzzleEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFTurretMuzzleEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFTurretMuzzleEffect_Register_entry(void)
{
	RDFTurretMuzzleEffect_Register(ARG32(0));
	g_esp += 4u;
}

void MPASniperEffectSceneObjectsGet_entry(void)
{
	g_eax = MPASniperEffectSceneObjectsGet();
	g_esp += 4u;
}

void MPASniperEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MPASniperEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MPASniperEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MPASniperEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MPASniperEffect_Register_entry(void)
{
	MPASniperEffect_Register(ARG32(0));
	g_esp += 4u;
}

void FPAMuzzleFlashEffectSceneObjectsGet_entry(void)
{
	g_eax = FPAMuzzleFlashEffectSceneObjectsGet();
	g_esp += 4u;
}

void FPAMuzzleFlashEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAMuzzleFlashEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAMuzzleFlashEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAMuzzleFlashEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAMuzzleFlashEffect_Register_entry(void)
{
	FPAMuzzleFlashEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SpartanCannonEffectSceneObjectsGet_entry(void)
{
	g_eax = SpartanCannonEffectSceneObjectsGet();
	g_esp += 4u;
}

void SpartanCannonEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpartanCannonEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpartanCannonEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpartanCannonEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpartanCannonEffect_Register_entry(void)
{
	SpartanCannonEffect_Register(ARG32(0));
	g_esp += 4u;
}

void MakkArmLaserEffectSceneObjectsGet_entry(void)
{
	g_eax = MakkArmLaserEffectSceneObjectsGet();
	g_esp += 4u;
}

void MakkArmLaserEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MakkArmLaserEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MakkArmLaserEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MakkArmLaserEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MakkArmLaserEffect_Register_entry(void)
{
	MakkArmLaserEffect_Register(ARG32(0));
	g_esp += 4u;
}

void MakkCannonEffectSceneObjectsGet_entry(void)
{
	g_eax = MakkCannonEffectSceneObjectsGet();
	g_esp += 4u;
}

void MakkCannonEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MakkCannonEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MakkCannonEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MakkCannonEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MakkCannonEffect_Register_entry(void)
{
	MakkCannonEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCruiserTurretMuzzleEffectSceneObjectsGet_entry(void)
{
	g_eax = ZenCruiserTurretMuzzleEffectSceneObjectsGet();
	g_esp += 4u;
}

void ZenCruiserTurretMuzzleEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurretMuzzleEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurretMuzzleEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurretMuzzleEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurretMuzzleEffect_Register_entry(void)
{
	ZenCruiserTurretMuzzleEffect_Register(ARG32(0));
	g_esp += 4u;
}

void MuzzleFlashBlueEffectSceneObjectsGet_entry(void)
{
	g_eax = MuzzleFlashBlueEffectSceneObjectsGet();
	g_esp += 4u;
}

void MuzzleFlashBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MuzzleFlashBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MuzzleFlashBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MuzzleFlashBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MuzzleFlashBlueEffect_Register_entry(void)
{
	MuzzleFlashBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void RDFDestroidMuzzleFlashEffectSceneObjectsGet_entry(void)
{
	g_eax = RDFDestroidMuzzleFlashEffectSceneObjectsGet();
	g_esp += 4u;
}

void RDFDestroidMuzzleFlashEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFDestroidMuzzleFlashEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFDestroidMuzzleFlashEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFDestroidMuzzleFlashEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFDestroidMuzzleFlashEffect_Register_entry(void)
{
	RDFDestroidMuzzleFlashEffect_Register(ARG32(0));
	g_esp += 4u;
}

void VeritechMuzzleFlashEffectSceneObjectsGet_entry(void)
{
	g_eax = VeritechMuzzleFlashEffectSceneObjectsGet();
	g_esp += 4u;
}

void VeritechMuzzleFlashEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VeritechMuzzleFlashEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VeritechMuzzleFlashEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VeritechMuzzleFlashEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VeritechMuzzleFlashEffect_Register_entry(void)
{
	VeritechMuzzleFlashEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CatsEyeThrustEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CatsEyeThrustEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CatsEyeThrustEffectSceneGet_entry(void)
{
	g_eax = CatsEyeThrustEffectSceneGet();
	g_esp += 4u;
}

void CatsEyeThrustEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CatsEyeThrustEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CatsEyeThrustEffect_Register_entry(void)
{
	CatsEyeThrustEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenMPALegThrustEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenMPALegThrustEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenMPALegThrustEffectSceneGet_entry(void)
{
	g_eax = ZenMPALegThrustEffectSceneGet();
	g_esp += 4u;
}

void ZenMPALegThrustEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenMPALegThrustEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenMPALegThrustEffect_Register_entry(void)
{
	ZenMPALegThrustEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenMPABackThrustEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenMPABackThrustEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenMPABackThrustEffectSceneGet_entry(void)
{
	g_eax = ZenMPABackThrustEffectSceneGet();
	g_esp += 4u;
}

void ZenMPABackThrustEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenMPABackThrustEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenMPABackThrustEffect_Register_entry(void)
{
	ZenMPABackThrustEffect_Register(ARG32(0));
	g_esp += 4u;
}

void FPAThrustersEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAThrustersEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAThrustersEffectSceneGet_entry(void)
{
	g_eax = FPAThrustersEffectSceneGet();
	g_esp += 4u;
}

void FPAThrustersEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAThrustersEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAThrustersEffect_Register_entry(void)
{
	FPAThrustersEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CyclopsThrustEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsThrustEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsThrustEffectSceneGet_entry(void)
{
	g_eax = CyclopsThrustEffectSceneGet();
	g_esp += 4u;
}

void CyclopsThrustEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsThrustEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsThrustEffect_Register_entry(void)
{
	CyclopsThrustEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ZenShuttleNewEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenShuttleNewEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenShuttleNewEffectSceneGet_entry(void)
{
	g_eax = ZenShuttleNewEffectSceneGet();
	g_esp += 4u;
}

void ZenShuttleNewEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenShuttleNewEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenShuttleNewEffect_Register_entry(void)
{
	ZenShuttleNewEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ThrustRed01BigEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustRed01BigEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustRed01BigEffectSceneGet_entry(void)
{
	g_eax = ThrustRed01BigEffectSceneGet();
	g_esp += 4u;
}

void ThrustRed01BigEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustRed01BigEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustRed01BigEffect_Register_entry(void)
{
	ThrustRed01BigEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ThrustRed01Effect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustRed01Effect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustRed01EffectSceneGet_entry(void)
{
	g_eax = ThrustRed01EffectSceneGet();
	g_esp += 4u;
}

void ThrustRed01Effect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustRed01Effect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustRed01Effect_Register_entry(void)
{
	ThrustRed01Effect_Register(ARG32(0));
	g_esp += 4u;
}

void PlayerThrustBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerThrustBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerThrustBlueEffectSceneGet_entry(void)
{
	g_eax = PlayerThrustBlueEffectSceneGet();
	g_esp += 4u;
}

void PlayerThrustBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerThrustBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerThrustBlueEffect_Register_entry(void)
{
	PlayerThrustBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ThrustBPBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustBPBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustBPBlueEffectSceneGet_entry(void)
{
	g_eax = ThrustBPBlueEffectSceneGet();
	g_esp += 4u;
}

void ThrustBPBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustBPBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustBPBlueEffect_Register_entry(void)
{
	ThrustBPBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void GuardianThrustBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GuardianThrustBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GuardianThrustBlueEffectSceneGet_entry(void)
{
	g_eax = GuardianThrustBlueEffectSceneGet();
	g_esp += 4u;
}

void GuardianThrustBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GuardianThrustBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GuardianThrustBlueEffect_Register_entry(void)
{
	GuardianThrustBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void ThrustBlueEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustBlueEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustBlueEffectSceneGet_entry(void)
{
	g_eax = ThrustBlueEffectSceneGet();
	g_esp += 4u;
}

void ThrustBlueEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ThrustBlueEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustBlueEffect_Register_entry(void)
{
	ThrustBlueEffect_Register(ARG32(0));
	g_esp += 4u;
}

void MotionTrailEffectRecordGet_entry(void)
{
	g_eax = MotionTrailEffectRecordGet();
	g_esp += 4u;
}

void MotionTrailEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionTrailEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionTrailEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionTrailEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionTrailEffect_Register_entry(void)
{
	MotionTrailEffect_Register(ARG32(0));
	g_esp += 4u;
}

void HeavyMissileContrailEffectRecordGet_entry(void)
{
	g_eax = HeavyMissileContrailEffectRecordGet();
	g_esp += 4u;
}

void HeavyMissileContrailEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HeavyMissileContrailEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyMissileContrailEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HeavyMissileContrailEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyMissileContrailEffect_Register_entry(void)
{
	HeavyMissileContrailEffect_Register(ARG32(0));
	g_esp += 4u;
}

void LightMissileContrailEffectRecordGet_entry(void)
{
	g_eax = LightMissileContrailEffectRecordGet();
	g_esp += 4u;
}

void LightMissileContrailEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LightMissileContrailEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightMissileContrailEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LightMissileContrailEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightMissileContrailEffect_Register_entry(void)
{
	LightMissileContrailEffect_Register(ARG32(0));
	g_esp += 4u;
}

void FighterContrailEffectRecordGet_entry(void)
{
	g_eax = FighterContrailEffectRecordGet();
	g_esp += 4u;
}

void FighterContrailEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FighterContrailEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FighterContrailEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FighterContrailEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FighterContrailEffect_Register_entry(void)
{
	FighterContrailEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CrateExplosionBlastEffectRecordGet_entry(void)
{
	g_eax = CrateExplosionBlastEffectRecordGet();
	g_esp += 4u;
}

void CrateExplosionBlastEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CrateExplosionBlastEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CrateExplosionBlastEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CrateExplosionBlastEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CrateExplosionBlastEffect_Register_entry(void)
{
	CrateExplosionBlastEffect_Register(ARG32(0));
	g_esp += 4u;
}

void CyclopsExplosionBlastEffectRecordGet_entry(void)
{
	g_eax = CyclopsExplosionBlastEffectRecordGet();
	g_esp += 4u;
}

void CyclopsExplosionBlastEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsExplosionBlastEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsExplosionBlastEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CyclopsExplosionBlastEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsExplosionBlastEffect_Register_entry(void)
{
	CyclopsExplosionBlastEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01LargeBlastEffectRecordGet_entry(void)
{
	g_eax = Explosion01LargeBlastEffectRecordGet();
	g_esp += 4u;
}

void Explosion01LargeBlastEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01LargeBlastEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01LargeBlastEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01LargeBlastEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01LargeBlastEffect_Register_entry(void)
{
	Explosion01LargeBlastEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01MedBlastEffectRecordGet_entry(void)
{
	g_eax = Explosion01MedBlastEffectRecordGet();
	g_esp += 4u;
}

void Explosion01MedBlastEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01MedBlastEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01MedBlastEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01MedBlastEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01MedBlastEffect_Register_entry(void)
{
	Explosion01MedBlastEffect_Register(ARG32(0));
	g_esp += 4u;
}

void Explosion01BlastEffectRecordGet_entry(void)
{
	g_eax = Explosion01BlastEffectRecordGet();
	g_esp += 4u;
}

void Explosion01BlastEffect_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01BlastEffect_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01BlastEffect_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Explosion01BlastEffect_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Explosion01BlastEffect_Register_entry(void)
{
	Explosion01BlastEffect_Register(ARG32(0));
	g_esp += 4u;
}

void SceneObjectSyncCachedTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectSyncCachedTransform(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectAttachToSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectAttachToSceneObject(g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneAttachmentCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneAttachmentCreate(g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneAttachmentEffectStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneAttachmentEffectStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ThrustEffectSetBoost_entry(void)
{
	g_eax = ThrustEffectSetBoost(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EffectCreateSceneObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectCreateSceneObjects(g_eax, g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectSceneObjectsCloneFromTemplate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectSceneObjectsCloneFromTemplate(g_eax, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ReconLightEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ReconLightEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffectResetPieces_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ChunksEffectResetPieces(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffectReleasePieces_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ChunksEffectReleasePieces(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffectUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ChunksEffectUpdate(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffectStart_entry(void)
{
	ChunksEffectStart(g_eax, g_ecx, g_edx, ARG32(1));
	g_esp += 4u;
}

void ChunksEffectChildrenInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ChunksEffectChildrenInit(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffectPiecesSpawn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ChunksEffectPiecesSpawn(g_edi, ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ChunksEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectAttachChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectAttachChild(g_eax, g_edx, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectCloneSceneByType_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectCloneSceneByType(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectActivateSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectActivateSceneObject(g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AttachedEffectStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AttachedEffectStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectCreateSceneByType_entry(void)
{
	EffectCreateSceneByType(g_eax, g_esi);
	g_esp += 4u;
}

void BurstEffectStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BurstEffectStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCloneTemplateSceneObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCloneTemplateSceneObjects(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MuzzleFlashEffectDetach_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MuzzleFlashEffectDetach(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneAttachmentCreateFromTemplate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneAttachmentCreateFromTemplate(g_eax, g_esi, ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MuzzleFlashEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MuzzleFlashEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrailEffectAttachSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TrailEffectAttachSceneObject(g_eax, g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrailEffectCreateSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TrailEffectCreateSceneObject(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrailEffectUpdateSceneObjectTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TrailEffectUpdateSceneObjectTransform(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TrailEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TrailEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BlastEffectStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BlastEffectStart(g_eax, g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BlastEffectSetRecord_entry(void)
{
	BlastEffectSetRecord(g_eax, g_esi);
	g_esp += 4u;
}

void BlastEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BlastEffect_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneAttachmentGetTemplate_entry(void)
{
	g_eax = SceneAttachmentGetTemplate();
	g_esp += 4u;
}
