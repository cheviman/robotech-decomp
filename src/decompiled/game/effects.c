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
uint32_t EffectFamilyRegister(void)
{
	uint32_t definition = 0, edx = 0, family = 0, ignored = 0;

	x86_rep_stos32(EffectFamily_VA, 0u, 0x86u);
	family = EffectFamily_VA;
	GameObjectFamily_name(EffectFamily_VA) = EffectText_VA;
	GameObjectFamily_startup(EffectFamily_VA) = 0u;
	GameObjectFamily_shutdown(EffectFamily_VA) = 0u;
	GameObjectFamily_version(EffectFamily_VA) = 0u;
	GameObjectFamily_type_count(EffectFamily_VA) = 0x58u;
	Explosion01BlastEffect_Register(family);
	family = EffectFamily_VA;
	Explosion01MedBlastEffect_Register(family);
	family = EffectFamily_VA;
	Explosion01LargeBlastEffect_Register(family);
	family = EffectFamily_VA;
	CyclopsExplosionBlastEffect_Register(family);
	family = EffectFamily_VA;
	CrateExplosionBlastEffect_Register(family);
	family = EffectFamily_VA;
	FighterContrailEffect_Register(family);
	family = EffectFamily_VA;
	LightMissileContrailEffect_Register(family);
	family = EffectFamily_VA;
	HeavyMissileContrailEffect_Register(family);
	family = EffectFamily_VA;
	MotionTrailEffect_Register(family);
	family = EffectFamily_VA;
	ThrustBlueEffect_Register(family);
	family = EffectFamily_VA;
	GuardianThrustBlueEffect_Register(family);
	family = EffectFamily_VA;
	ThrustBPBlueEffect_Register(family);
	family = EffectFamily_VA;
	PlayerThrustBlueEffect_Register(family);
	family = EffectFamily_VA;
	ThrustRed01Effect_Register(family);
	family = EffectFamily_VA;
	ThrustRed01BigEffect_Register(family);
	family = EffectFamily_VA;
	ZenShuttleNewEffect_Register(family);
	family = EffectFamily_VA;
	CyclopsThrustEffect_Register(family);
	family = EffectFamily_VA;
	FPAThrustersEffect_Register(family);
	family = EffectFamily_VA;
	ZenMPABackThrustEffect_Register(family);
	family = EffectFamily_VA;
	ZenMPALegThrustEffect_Register(family);
	family = EffectFamily_VA;
	CatsEyeThrustEffect_Register(family);
	family = EffectFamily_VA;
	VeritechMuzzleFlashEffect_Register(family);
	family = EffectFamily_VA;
	RDFDestroidMuzzleFlashEffect_Register(family);
	family = EffectFamily_VA;
	MuzzleFlashBlueEffect_Register(family);
	family = EffectFamily_VA;
	ZenCruiserTurretMuzzleEffect_Register(family);
	family = EffectFamily_VA;
	MakkCannonEffect_Register(family);
	family = EffectFamily_VA;
	MakkArmLaserEffect_Register(family);
	family = EffectFamily_VA;
	SpartanCannonEffect_Register(family);
	family = EffectFamily_VA;
	FPAMuzzleFlashEffect_Register(family);
	family = EffectFamily_VA;
	MPASniperEffect_Register(family);
	family = EffectFamily_VA;
	RDFTurretMuzzleEffect_Register(family);
	family = EffectFamily_VA;
	CyclopsTurretMuzzleEffect_Register(family);
	family = EffectFamily_VA;
	ZenDestroidMuzzleEffect_Register(family);
	family = EffectFamily_VA;
	ZenCruiserTurret1MuzzleEffect_Register(family);
	family = EffectFamily_VA;
	HitSpotRedEffect_Register(family);
	family = EffectFamily_VA;
	HitSpotBlueEffect_Register(family);
	family = EffectFamily_VA;
	DustLaserHitEffect_Register(family);
	family = EffectFamily_VA;
	WaterSplashEffect_Register(family);
	family = EffectFamily_VA;
	RockChunksEffect_Register(family);
	family = EffectFamily_VA;
	SmokeLightEffect_Register(family);
	family = EffectFamily_VA;
	FootDustEffect_Register(family);
	family = EffectFamily_VA;
	Explosion01Effect_Register(family);
	family = EffectFamily_VA;
	Explosion01MedEffect_Register(family);
	family = EffectFamily_VA;
	Explosion01LargeEffect_Register(family);
	family = EffectFamily_VA;
	CyclopsExplosionEffect_Register(family);
	family = EffectFamily_VA;
	CrateExplosionEffect_Register(family);
	family = EffectFamily_VA;
	VeritechBulletsEffect_Register(family);
	family = EffectFamily_VA;
	DustFlybyEffect_Register(family);
	family = EffectFamily_VA;
	SparksEffect_Register(family);
	family = EffectFamily_VA;
	DamageFireEffect_Register(family);
	family = EffectFamily_VA;
	DamageSmokeZenSmallEffect_Register(family);
	family = EffectFamily_VA;
	DamageSmokeEffect_Register(family);
	family = EffectFamily_VA;
	DamageSmokeZenLargeEffect_Register(family);
	family = EffectFamily_VA;
	DamageSmokeFastSmallEffect_Register(family);
	family = EffectFamily_VA;
	DamageSmokeFastMediumEffect_Register(family);
	family = EffectFamily_VA;
	BuildingSmoke01Effect_Register(family);
	family = EffectFamily_VA;
	BuildingSmoke02Effect_Register(family);
	family = EffectFamily_VA;
	BuildingSmoke03Effect_Register(family);
	family = EffectFamily_VA;
	BuildingGlass01Effect_Register(family);
	family = EffectFamily_VA;
	BuildingGlass02Effect_Register(family);
	family = EffectFamily_VA;
	BuildingGlass03Effect_Register(family);
	family = EffectFamily_VA;
	BuildingExplosion01Effect_Register(family);
	family = EffectFamily_VA;
	BuildingExplosion02Effect_Register(family);
	family = EffectFamily_VA;
	BuildingExplosion03Effect_Register(family);
	family = EffectFamily_VA;
	ScoutPodRadarEffect_Register(family);
	family = EffectFamily_VA;
	BuildingSmoulderEffect_Register(family);
	family = EffectFamily_VA;
	Chunk1SmallEffect_Register(family);
	family = EffectFamily_VA;
	Chunk1MediumEffect_Register(family);
	family = EffectFamily_VA;
	Chunk1LargeEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksSmallEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksMedEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksLargeEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksSmallBEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksMedBEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksLargeBEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksSmallGEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksMedGEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksLargeGEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksSmallWEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksMedWEffect_Register(family);
	family = EffectFamily_VA;
	CharacterDamageChunksLargeWEffect_Register(family);
	family = EffectFamily_VA;
	edx = CyclopsDamageChunkEffect_Register(family);
	family = EffectFamily_VA;
	ThrownObjectEffect_Register(family);
	family = EffectFamily_VA;
	SmokeLight02Effect_Register(family);
	family = EffectFamily_VA;
	ReconLightEffect_Register(family);
	family = EffectFamily_VA;
	SparksLoopEffect_Register(family);
	family = EffectFamily_VA;
	BuildingDebrisEffect_Register(family);
	definition = EffectFamily_VA;
	family = 4u;
	GameObjectRegisterFamily(family, definition, &ignored, &edx);
	return edx;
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

/* Makes an effect of an Effect type: fills an EffectStart (position, matrix, scale, box, the parent
   scene object and the node of it; zero, identity and an empty box where none is given) and creates the
   object with it. */
void EffectCreateInstance(uint32_t type, uint32_t parent, uint32_t node, uint32_t scale, uint32_t position, uint32_t matrix, uint32_t box, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, family = 0, ignored = 0, matrix3x3 = 0, start_data = 0, start_data_size = 0, type_2 = 0, vector3 = 0, x = 0, xy = 0, xz = 0, y = 0, yx = 0, yy = 0, yz = 0, z = 0, zx = 0, zy = 0, zz = 0;
	uint32_t saved_box = 0, saved_matrix = 0, saved_position = 0, saved_node = 0, saved_parent = 0, saved_type = 0;

	g_esp = g_esp - 0x54u;
	saved_type = type;
	saved_parent = parent;
	saved_node = node;
	saved_position = position;
	saved_matrix = matrix;
	saved_box = box;
	x86_rep_stos32(g_esp, 0u, 0x15u);
	MEM32(g_esp + 0x4Cu) = saved_parent;
	vector3 = saved_position;
	MEM32(g_esp + 0x50u) = saved_node;
	MEM32(g_esp + 0x30u) = scale;
	if (vector3 == 0u)
	{
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
	}
	else
	{
		x = Vector3_x_BITS(vector3);
		y = Vector3_y_BITS(vector3);
		z = Vector3_z_BITS(vector3);
		MEM32(g_esp) = x;
		MEM32(g_esp + 4u) = y;
		MEM32(g_esp + 8u) = z;
	}
	matrix3x3 = saved_matrix;
	if (matrix3x3 == 0u)
	{
		MEM32(g_esp + 0xCu) = 0x3F800000u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		MEM32(g_esp + 0x1Cu) = 0x3F800000u;
		MEM32(g_esp + 0x20u) = 0u;
		MEM32(g_esp + 0x24u) = 0u;
		MEM32(g_esp + 0x28u) = 0u;
		MEM32(g_esp + 0x2Cu) = 0x3F800000u;
	}
	else
	{
		xy = Matrix3x3_xy_BITS(matrix3x3);
		MEM32(g_esp + 0xCu) = Matrix3x3_xx_BITS(matrix3x3);
		xz = Matrix3x3_xz_BITS(matrix3x3);
		MEM32(g_esp + 0x10u) = xy;
		yx = Matrix3x3_yx_BITS(matrix3x3);
		MEM32(g_esp + 0x14u) = xz;
		yy = Matrix3x3_yy_BITS(matrix3x3);
		MEM32(g_esp + 0x18u) = yx;
		yz = Matrix3x3_yz_BITS(matrix3x3);
		MEM32(g_esp + 0x1Cu) = yy;
		zx = Matrix3x3_zx_BITS(matrix3x3);
		MEM32(g_esp + 0x20u) = yz;
		zy = Matrix3x3_zy_BITS(matrix3x3);
		zz = Matrix3x3_zz_BITS(matrix3x3);
		MEM32(g_esp + 0x24u) = zx;
		MEM32(g_esp + 0x28u) = zy;
		MEM32(g_esp + 0x2Cu) = zz;
	}
	eax = saved_box;
	if (eax == 0u)
	{
		MEM32(g_esp + 0x34u) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x38u) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x3Cu) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x40u) = 0xFF7FFFFFu;
		MEM32(g_esp + 0x44u) = 0xFF7FFFFFu;
		MEM32(g_esp + 0x48u) = 0xFF7FFFFFu;
	}
	else
	{
		edx = MEM32(eax + 4u);
		MEM32(g_esp + 0x34u) = MEM32(eax);
		ecx = MEM32(eax + 8u);
		MEM32(g_esp + 0x38u) = edx;
		edx = MEM32(eax + 0xCu);
		MEM32(g_esp + 0x3Cu) = ecx;
		ecx = MEM32(eax + 0x10u);
		MEM32(g_esp + 0x40u) = edx;
		edx = MEM32(eax + 0x14u);
		MEM32(g_esp + 0x44u) = ecx;
		MEM32(g_esp + 0x48u) = edx;
	}
	start_data_size = 0x54u;
	start_data = g_esp;
	type_2 = saved_type;
	family = 4u;
	GameObjectCreate(family, type_2, start_data, start_data_size, &eax, &ecx, &ignored);
	g_esp = g_esp + 0x54u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Takes a destroyed thrust or recon light effect's scenes off their parent and hides them. */
void EffectAttachSceneObjects(uint32_t effect)
{
	uint32_t clear = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0, set = 0, slot = 0;

	edi = 0u;
	if (ThrustEffect_scene_count(effect) <= 0)
		return;
	esi = effect + 0x58u;
	do
	{
		slot = 0xFFFFFFFFu;
		parent = 0u;
		handle = MEM32(esi);
		x86_call(vcSceneObjectAttach_entry, 0x000EF0CCu, 3, handle, parent, slot);
		clear = 0u;
		set = 4u;
		handle = MEM32(esi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000EF0D8u, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edi++;
		esi += 4u;
	} while ((int32_t)edi < ThrustEffect_scene_count(effect));
}

/* Sets up a new thrust effect: takes where its type keeps its scene (the type's SceneGet) into
   ThrustEffect.template and clones the scene's models into ThrustEffect.scenes, hidden. */
void ThrustEffectSelectTemplateAndCloneSceneObjects(uint32_t eax, uint32_t edi)
{
	uint32_t clear = 0, eax_2 = 0, ebp = 0, ebx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0;

	eax = (((int32_t)eax >> 11) & 0x7Fu) - 0x1Bu;
	if (eax <= 0xBu)
	{
		switch (eax)
		{
		case 0:
			eax_2 = ThrustBlueEffectSceneGet();
			break;
		case 1:
			eax_2 = GuardianThrustBlueEffectSceneGet();
			break;
		case 2:
			eax_2 = ThrustBPBlueEffectSceneGet();
			break;
		case 3:
			eax_2 = PlayerThrustBlueEffectSceneGet();
			break;
		case 4:
			eax_2 = ThrustRed01EffectSceneGet();
			break;
		case 5:
			eax_2 = ThrustRed01BigEffectSceneGet();
			break;
		case 6:
			eax_2 = ZenShuttleNewEffectSceneGet();
			break;
		case 7:
			eax_2 = CyclopsThrustEffectSceneGet();
			break;
		case 8:
			eax_2 = FPAThrustersEffectSceneGet();
			break;
		case 9:
			eax_2 = ZenMPABackThrustEffectSceneGet();
			break;
		case 10:
			eax_2 = ZenMPALegThrustEffectSceneGet();
			break;
		case 11:
			eax_2 = CatsEyeThrustEffectSceneGet();
			break;
		}
		ThrustEffect_template(edi) = eax_2;
	}
	eax_2 = MEM32(ThrustEffect_template(edi));
	if (eax_2 != vcObjectCacheHandle)
	{
		if (eax_2 == 0u || (eax_2 & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = eax_2;
			eax_2 = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			ebp = eax_2;
		}
	}
	else
		ebp = vcObjectCacheData;
	eax_2 = MEM32(ebp + 0x104u);
	esi = 0u;
	ThrustEffect_scene_count(edi) = eax_2;
	if ((int32_t)eax_2 <= 0)
		return;
	ebx = edi + 0x58u;
	do
	{
		handle = MEM32(MEM32(ebp + 0x108u) + esi * 8u);
		eax_2 = x86_call(vcObjectClone_entry, 0x000EF1CFu, 1, handle);
		clear = 0u;
		set = 4u;
		handle = eax_2;
		MEM32(ebx) = eax_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000EF1DBu, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		esi++;
		ebx += 4u;
	} while ((int32_t)esi < ThrustEffect_scene_count(edi));
}

/* The state machine of the thrust effects (Effect 27 to 38): how their objects answer each message in
   each state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ThrustEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, edi = 0, esi = 0, game_object_message = 0, handle = 0, handle_2 = 0, handle_3 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, thrust_effect = 0, thrust_effect_2 = 0, thrust_effect_3 = 0, time_2 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		thrust_effect_2 = object;
		ThrustEffectSelectTemplateAndCloneSceneObjects(handle, thrust_effect_2);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			thrust_effect_3 = object;
			EffectAttachSceneObjects(thrust_effect_3);
			eax = 1u;
			return eax;
		}
		thrust_effect_3 = object;
		edi = 0u;
		if (ThrustEffect_scene_count(thrust_effect_3) <= 0)
		{
			eax = 1u;
			return eax;
		}
		esi = thrust_effect_3 + 0x58u;
		do
		{
			handle_3 = MEM32(esi);
			x86_call(vcObjectRelease_entry, 0x000EF2B8u, 1, handle_3);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = 0u;
			edi++;
			esi += 4u;
		} while ((int32_t)edi < ThrustEffect_scene_count(thrust_effect_3));
		eax = 1u;
		return eax;
	}
	thrust_effect = object;
	time_2 = time;
	handle_2 = handle;
	data_2 = data;
	EffectCreateSceneObjects(data_2, thrust_effect, handle_2, time_2);
	eax = 1u;
	return eax;
}

/* Hands SceneAttachmentCreate BuildingDebrisEffect's list of sounds (BuildingDebrisEffectSounds, ten
   clones of metaldebris2_m.wav). */
uint32_t SceneAttachmentGetType(void)
{
	uint32_t eax = 0;

	eax = BuildingDebrisEffectSounds_VA;
	return eax;
}

/* The BuildingDebrisEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingDebrisEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0;

	range_max = SoundRange_maximum_BITS(BuildingDebrisEffectSoundRange_VA);
	range_min = SoundRange_minimum_BITS(BuildingDebrisEffectSoundRange_VA);
	snd_name = BuildingDebrisEffectMetaldebris2WavText_VA;
	count = 0xAu;
	list = BuildingDebrisEffectSounds_VA;
	eax = vcObjectListCreate(list, count, snd_name, range_min, range_max);
	return eax;
}

/* The BuildingDebrisEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingDebrisEffect_Shutdown(void)
{
	uint32_t eax = 0, list = 0;

	list = BuildingDebrisEffectSounds_VA;
	eax = vcObjectListRelease(list);
	return eax;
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
	GameObjectType_startup(BuildingDebrisEffectType_VA) = 0xF6710u;
	GameObjectType_shutdown(BuildingDebrisEffectType_VA) = 0xF6740u;
	GameObjectType_state_machine(BuildingDebrisEffectType_VA) = 0x10A7C0u;
	GameObjectFamily_types(family)[87] = BuildingDebrisEffectType_VA;
}

/* Hands SceneAttachmentCreate SparksLoopEffect's list of sounds (SparksLoopEffectSounds, ten clones of
   sparksloop_m.wav). */
uint32_t SparksLoopEffectSoundsGet(void)
{
	uint32_t eax = 0;

	eax = SparksLoopEffectSounds_VA;
	return eax;
}

/* The SparksLoopEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SparksLoopEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0;

	range_max = SoundRange_maximum_BITS(SparksLoopEffectSoundRange_VA);
	range_min = SoundRange_minimum_BITS(SparksLoopEffectSoundRange_VA);
	snd_name = SparksloopMWavText_VA;
	count = 0xAu;
	list = SparksLoopEffectSounds_VA;
	eax = vcObjectListCreate(list, count, snd_name, range_min, range_max);
	return eax;
}

/* The SparksLoopEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SparksLoopEffect_Shutdown(void)
{
	uint32_t eax = 0, list = 0;

	list = SparksLoopEffectSounds_VA;
	eax = vcObjectListRelease(list);
	return eax;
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
	GameObjectType_startup(SparksLoopEffectType_VA) = 0xF67B0u;
	GameObjectType_shutdown(SparksLoopEffectType_VA) = 0xF67E0u;
	GameObjectType_state_machine(SparksLoopEffectType_VA) = 0x10A7C0u;
	GameObjectFamily_types(family)[86] = SparksLoopEffectType_VA;
}

/* The ReconLightEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ReconLightEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ReconLightEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F684Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ReconLightEffectScene = 0u;
	return eax;
}

/* Returns the address 0x224784, where ReconLightEffect keeps the scene object it clones from;
   ReconLightEffect_Startup fills it and ReconLightEffect_Shutdown releases it. */
uint32_t ReconLightEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ReconLightEffectScene_VA;
	return eax;
}

/* The ReconLightEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ReconLightEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxLightReconText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000F687Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ReconLightEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000F68F4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000F68F4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ReconLightEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000F68F4u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ReconLightEffect type (Effect 84), its asset fx_light_recon: fills its GameObjectType
   and stores it in its family. */
void ReconLightEffect_Register(uint32_t family)
{
	GameObjectType_size(ReconLightEffectType_VA) = 0x70u;
	GameObjectType_startup(ReconLightEffectType_VA) = 0xF6870u;
	GameObjectType_shutdown(ReconLightEffectType_VA) = 0xF6840u;
	GameObjectType_state_machine(ReconLightEffectType_VA) = 0x10AAF0u;
	GameObjectType_load(ReconLightEffectType_VA) = 0u;
	GameObjectType_collect(ReconLightEffectType_VA) = 0u;
	GameObjectType_version(ReconLightEffectType_VA) = 0u;
	GameObjectType_flags(ReconLightEffectType_VA) = 0u;
	GameObjectFamily_types(family)[84] = ReconLightEffectType_VA;
	ReconLightEffectScene = 0u;
}

/* Starts a smoke puff: copies its EffectStart (the scale is its speed) and time, restarts its particle
   system, shows it and sets a 50 ms timer. */
void SmokeLight02EffectInitState(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t effect, uint32_t entry, uint32_t time)
{
	uint32_t clear = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particles = 0, set = 0;

	Effect_position_BITS(effect)[0] = EffectStart_position_BITS(data)[0];
	Effect_position_BITS(effect)[1] = EffectStart_position_BITS(data)[1];
	Effect_position_BITS(effect)[2] = EffectStart_position_BITS(data)[2];
	Effect_matrix_BITS(effect)[0] = EffectStart_matrix_BITS(data)[0];
	Effect_matrix_BITS(effect)[1] = EffectStart_matrix_BITS(data)[1];
	Effect_matrix_BITS(effect)[2] = EffectStart_matrix_BITS(data)[2];
	Effect_matrix_BITS(effect)[3] = EffectStart_matrix_BITS(data)[3];
	Effect_matrix_BITS(effect)[4] = EffectStart_matrix_BITS(data)[4];
	Effect_matrix_BITS(effect)[5] = EffectStart_matrix_BITS(data)[5];
	Effect_matrix_BITS(effect)[6] = EffectStart_matrix_BITS(data)[6];
	Effect_matrix_BITS(effect)[7] = EffectStart_matrix_BITS(data)[7];
	Effect_matrix_BITS(effect)[8] = EffectStart_matrix_BITS(data)[8];
	game_object_entry = entry;
	Effect_scale_BITS(effect) = EffectStart_scale_BITS(data);
	Effect_time(effect) = time;
	GameObjectEntry_timer(game_object_entry) = 0x32;
	particles = SmokeLight02Effect_particles(effect);
	vcParticleSystemRestart(game_object_entry, ebx, ebp, particles);
	clear = 4u;
	set = 0u;
	particles = SmokeLight02Effect_particles(effect);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F69E4u, 3, particles, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
}

/* The SmokeLight02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SmokeLight02Effect_Startup(void)
{
	uint32_t eax = 0, name = 0, type = 0;

	name = FxSmokeLight02Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F69FCu, 2, type, name);
	SmokeLight02EffectParticles = eax;
	return eax;
}

/* The SmokeLight02Effect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SmokeLight02Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = SmokeLight02EffectParticles;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F6A1Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	SmokeLight02EffectParticles = 0u;
	return eax;
}

/* Gives a new smoke puff its own clone of fx_smoke_light02 (SmokeLight02Effect.particles), set to keep
   its box and to emit nothing by itself. */
void SmokeLight02EffectCloneParticles(uint32_t effect)
{
	uint32_t eax = 0, handle = 0;
	uint32_t saved_effect = 0;

	saved_effect = effect;
	handle = SmokeLight02EffectParticles;
	eax = x86_call(vcObjectClone_entry, 0x000F6A3Bu, 1, handle);
	MEM32(saved_effect + 0x58u) = eax;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x11u;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xECu) = MEM32(0xECu) | 0x11u;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x11u;
}

/* A smoke puff's timer, every 50 ms: while its particle system still emits, leaves one particle of a
   random size where the puff has flown to (along its matrix at its speed, falling where the level has
   gravity); once the last particle's life is over it destroys itself. */
void SmokeLight02EffectUpdate(uint32_t time, uint32_t effect, uint32_t entry, uint32_t effect_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entry_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particles = 0, particles_2 = 0, position = 0, scale = 0, size = 0, smoke_light02_effect = 0, smoke_light02_effect_handle = 0, velocity = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	entry_2 = entry;
	edi = time;
	particles = SmokeLight02Effect_particles(effect);
	g_esp = g_esp - 0x30u;
	stack = effect;
	if (particles != vcObjectCacheHandle)
	{
		if (particles == 0u || (particles & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = particles;
			eax = MEM32((particles & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(particles >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
		ecx = vcObjectCacheData;
	eax = edi - Effect_time(effect);
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0xC0F00000u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	edx = MEM32(ecx + 0x100u);
	if (edx <= eax)
	{
		if (eax <= MEM32(ecx + 0x110u) + edx)
		{
			MEM32(entry_2 + 0x18u) = 0x32u;
			g_esp = g_esp + 0x30u;
			return;
		}
		smoke_light02_effect_handle = effect_handle;
		GameObjectDestroy(smoke_light02_effect_handle, &ignored, &ignored_2, &ignored_3);
		MEM32(entry_2 + 0x18u) = 0x32u;
		g_esp = g_esp + 0x30u;
		return;
	}
	ecx = Effect_matrix_BITS(effect)[5];
	edx = Effect_matrix_BITS(effect)[8];
	MEM32(g_esp) = Effect_matrix_BITS(effect)[2];
	scale = Effect_scale_BITS(effect);
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = edx;
	stack_40 = scale;
	stack_38 = g_esp;
	stack_3C = g_esp;
	ebx = stack_38;
	eax = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_40));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_40));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_40));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	edi -= Effect_time(effect);
	stack_38 = edi;
	f0 = (double)(int32_t)stack_38;
	if ((int32_t)edi < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack_3C = g_esp;
	stack_40 = float_to_bits((float)x87_round(f0 * 0.001f));
	stack_38 = g_esp + 0x24u;
	ebx = stack_3C;
	smoke_light02_effect = stack;
	eax = stack_38;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_40));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_40)) + (double)Effect_position(smoke_light02_effect)[0]);
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_40)) + (double)Effect_position(smoke_light02_effect)[1]);
	MEMF(eax + 8u) = (float)x87_round(t2 + (double)Effect_position(smoke_light02_effect)[2]);
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	f0_2 = LevelGravityGet();
	if (f0_2 != 0.0f)
	{
		f0 = x87_round(x87_float(stack_40) * x87_float(stack_40));
		stack_40 = g_esp + 0xCu;
		stack = float_to_bits((float)f0);
		stack_3C = g_esp + 0x24u;
		stack_38 = g_esp + 0x24u;
		ebx = stack_40;
		smoke_light02_effect = stack_3C;
		eax = stack_38;
		t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
		t6 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack)) + FLOAT_AT(smoke_light02_effect));
		t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack)) + FLOAT_AT(smoke_light02_effect + 4u));
		MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(smoke_light02_effect + 8u));
		MEMF(eax) = (float)t6;
		MEMF(eax + 4u) = (float)t7;
	}
	x86_call(vcRandomSpread_entry, 0x000F6C8Du, 0);
	smoke_light02_effect = g_ecx;
	f0_2 = x87_pop();
	stack = float_to_bits((float)x87_round(x87_round(x87_round(f0_2 * 0.1f) + 1.0) * 4.0));
	size = stack;
	velocity = g_esp + 0x18u;
	position = g_esp + 0x24u;
	particles_2 = SmokeLight02Effect_particles(effect);
	vcParticleSystemEmitParticle(particles_2, position, velocity, size);
	MEM32(entry_2 + 0x18u) = 0x32u;
	g_esp = g_esp + 0x30u;
}

/* The SmokeLight02Effect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SmokeLight02Effect_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t clear = 0, data_2 = 0, eax = 0, effect_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particles = 0, set = 0, smoke_light02_effect = 0, smoke_light02_effect_2 = 0, time_2 = 0, time_3 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		smoke_light02_effect_2 = object;
		SmokeLight02EffectCloneParticles(smoke_light02_effect_2);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			particles = SmokeLight02Effect_particles(object);
			x86_call(vcObjectRelease_entry, 0x000F6D53u, 1, particles);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			smoke_light02_effect = object;
			effect_handle = handle;
			game_object_entry_2 = game_object_entry;
			time_2 = time;
			SmokeLight02EffectUpdate(time_2, smoke_light02_effect, game_object_entry_2, effect_handle);
			eax = 1u;
			return eax;
		}
		smoke_light02_effect = object;
		particles = SmokeLight02Effect_particles(smoke_light02_effect);
		vcParticleSystemStopEmitting(particles);
		clear = 0u;
		set = 4u;
		particles = SmokeLight02Effect_particles(smoke_light02_effect);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000F6D7Fu, 3, particles, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = 1u;
		return eax;
	}
	smoke_light02_effect = object;
	time_3 = time;
	game_object_entry_2 = game_object_entry;
	data_2 = data;
	SmokeLight02EffectInitState(data_2, ebx, ebp, smoke_light02_effect, game_object_entry_2, time_3);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(SmokeLight02EffectType_VA) = 0xF69F0u;
	GameObjectType_shutdown(SmokeLight02EffectType_VA) = 0xF6A10u;
	GameObjectType_state_machine(SmokeLight02EffectType_VA) = 0xF6CD0u;
	GameObjectFamily_types(family)[6] = SmokeLight02EffectType_VA;
}

/* Throws a number of smoke puffs (SmokeLight02Effect) from a point, each in a random upward direction at
   a speed of 25 to 45. */
void SmokeLight02EffectCreateBurst(uint32_t ebx, uint32_t ebp, uint32_t count, uint32_t position, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	uint32_t direction = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, family = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, start_data = 0, start_data_size = 0, type = 0;
	uint32_t t5 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = count;
	MEM32(g_esp + 8u) = position;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x64u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	x86_rep_stos32(ebp_2 - 0x64u, 0u, 0x15u);
	edi_2 = MEM32(ebp_2 + 8u);
	if ((int32_t)edi_2 <= 0)
	{
		edi_2 = MEM32(g_esp);
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_edi = edi_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_esi;
	esi = MEM32(ebp_2 + 0xCu);
	MEM32(ebp_2 + 8u) = ebp_2 - 0x10u;
	do
	{
		ecx = MEM32(esi);
		edx = MEM32(esi + 4u);
		eax = MEM32(esi + 8u);
		MEM32(ebp_2 - 0x64u) = ecx;
		MEM32(ebp_2 - 0x60u) = edx;
		MEM32(ebp_2 - 0x5Cu) = eax;
		g_ecx = ecx;
		x86_call(vcRandomSpread_entry, 0x000F6E56u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		MEMF(ebp_2 - 0x10u) = (float)f0;
		g_ecx = ecx;
		x86_call(vcRandomUnit_entry, 0x000F6E5Eu, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		MEMF(ebp_2 - 0xCu) = (float)x87_round(f0 + f0);
		x86_call(vcRandomSpread_entry, 0x000F6E68u, 0);
		f0 = x87_pop();
		MEMF(ebp_2 - 8u) = (float)f0;
		ebx_2 = MEM32(ebp_2 + 8u);
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
		f0_2 = x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
		if (!(0.0f >= f0_2))
		{
			f0_2 = x87_round(sqrt(f0_2));
			f1 = x87_round(1.0 / f0_2);
			f3 = f1;
			t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
			t3 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
			t4 = x87_round(f3 * FLOAT_AT(ebx_2));
			MEMF(ebx_2 + 8u) = (float)t2;
			MEMF(ebx_2 + 4u) = (float)t3;
			MEMF(ebx_2) = (float)t4;
			MEMF(ebp_2 - 4u) = (float)f0_2;
		}
		else
			MEMF(ebp_2 - 4u) = (float)f0_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x58u;
		matrix = MEM32(g_esp);
		direction = MEM32(g_esp + 4u);
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored, &ignored_2, &ebp_2);
		x86_call(vcRandomSpread_entry, 0x000F6ED1u, 0);
		f0 = x87_pop();
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x54u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x64u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 6u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		MEMF(ebp_2 - 0x34u) = (float)x87_round(x87_round(f0 * 1e+01) + 35.0);
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &ignored, &ignored_2, &ignored_3);
		t5 = edi_2;
		edi_2 = t5 - 1u;
		g_esp = g_esp + 0x18u;
	} while (t5 != 1u);
	*p_esi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	edi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_edi = edi_2;
}

/* Starts a thrown object: takes its place and rotation from the EffectStart, the scene object it is
   handed (EffectStart.parent) and the time, with a speed of 150 upwards and a timer of 20 ms. */
void ThrownObjectEffectInit(uint32_t effect, uint32_t data, uint32_t entry, uint32_t time)
{
	Effect_position_BITS(effect)[0] = EffectStart_position_BITS(data)[0];
	Effect_position_BITS(effect)[1] = EffectStart_position_BITS(data)[1];
	Effect_position_BITS(effect)[2] = EffectStart_position_BITS(data)[2];
	Effect_matrix_BITS(effect)[0] = EffectStart_matrix_BITS(data)[0];
	Effect_matrix_BITS(effect)[1] = EffectStart_matrix_BITS(data)[1];
	Effect_matrix_BITS(effect)[2] = EffectStart_matrix_BITS(data)[2];
	Effect_matrix_BITS(effect)[3] = EffectStart_matrix_BITS(data)[3];
	Effect_matrix_BITS(effect)[4] = EffectStart_matrix_BITS(data)[4];
	Effect_matrix_BITS(effect)[5] = EffectStart_matrix_BITS(data)[5];
	Effect_matrix_BITS(effect)[6] = EffectStart_matrix_BITS(data)[6];
	Effect_matrix_BITS(effect)[7] = EffectStart_matrix_BITS(data)[7];
	Effect_matrix_BITS(effect)[8] = EffectStart_matrix_BITS(data)[8];
	Effect_parent(effect) = EffectStart_parent(data);
	Effect_time(effect) = time;
	Effect_scale_BITS(effect) = 0x43160000u;
	ThrownObjectEffect_direction_BITS(effect)[0] = 0u;
	ThrownObjectEffect_direction_BITS(effect)[1] = 0x3F800000u;
	ThrownObjectEffect_direction_BITS(effect)[2] = 0u;
	ThrownObjectEffect_angles_BITS(effect)[0] = 0u;
	ThrownObjectEffect_angles_BITS(effect)[1] = 0u;
	ThrownObjectEffect_angles_BITS(effect)[2] = 0x41700000u;
	ThrownObjectEffect_gravity_direction_BITS(effect)[0] = 0u;
	ThrownObjectEffect_gravity_direction_BITS(effect)[1] = 0xBF800000u;
	ThrownObjectEffect_gravity_direction_BITS(effect)[2] = 0u;
	GameObjectEntry_timer(entry) = 0x14;
}

/* The ThrownObjectEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrownObjectEffect_Startup(void)
{
	uint32_t eax = 0, family = 0, type = 0;

	type = 6u;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The ThrownObjectEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ThrownObjectEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, type = 0;

	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored);
	return eax;
}

/* Moves a thrown object (its state machine's answer to the timer): puts its scene object at its start
   plus 150 a second upwards, less the square of the seconds where the level has gravity, with its fixed
   angles; after 1000 ms destroys the effect. */
void ThrownObjectEffectMove(uint32_t entry, uint32_t effect_handle, uint32_t effect, uint32_t time)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, parent = 0, pitch = 0, position = 0, roll = 0, scale = 0, thrown_object_effect = 0, thrown_object_effect_2 = 0, thrown_object_effect_handle = 0;
	uint32_t stack_1C = 0, stack = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0, saved_entry = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	stack_1FFFF8 = effect;
	stack_1FFFF4 = time;
	ecx = stack_1FFFF4;
	thrown_object_effect_2 = stack_1FFFF8;
	stack_1C = thrown_object_effect_2;
	if (ecx - Effect_time(thrown_object_effect_2) >= 0x3E8u)
	{
		thrown_object_effect_handle = effect_handle;
		GameObjectDestroy(thrown_object_effect_handle, &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x18u;
		return;
	}
	eax = ThrownObjectEffect_direction_BITS(thrown_object_effect_2)[1];
	MEM32(g_esp) = ThrownObjectEffect_direction_BITS(thrown_object_effect_2)[0];
	edx = ThrownObjectEffect_direction_BITS(thrown_object_effect_2)[2];
	MEM32(g_esp + 4u) = eax;
	scale = Effect_scale_BITS(thrown_object_effect_2);
	MEM32(g_esp + 8u) = edx;
	stack_1FFFF8 = scale;
	stack = g_esp;
	stack_1FFFF4 = g_esp;
	ebx = stack;
	eax = stack_1FFFF4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx -= Effect_time(thrown_object_effect_2);
	stack_1FFFF8 = ecx;
	f0 = (double)(int32_t)stack_1FFFF8;
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack = g_esp;
	stack_1FFFF8 = float_to_bits((float)x87_round(f0 * 0.001f));
	stack_1FFFF4 = g_esp + 0xCu;
	ebx = stack;
	thrown_object_effect = stack_1C;
	eax = stack_1FFFF4;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + (double)Effect_position(thrown_object_effect)[0]);
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + (double)Effect_position(thrown_object_effect)[1]);
	MEMF(eax + 8u) = (float)x87_round(t2 + (double)Effect_position(thrown_object_effect)[2]);
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	f0_2 = LevelGravityGet();
	if (f0_2 != 0.0f)
	{
		stack = thrown_object_effect_2 + 0x70u;
		stack_1FFFF8 = float_to_bits((float)x87_round(x87_float(stack_1FFFF8) * x87_float(stack_1FFFF8)));
		stack_1C = g_esp + 0xCu;
		stack_1FFFF4 = g_esp + 0xCu;
		ebx = stack;
		ecx = stack_1C;
		eax = stack_1FFFF4;
		t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
		t6 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
		t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t6;
		MEMF(eax + 4u) = (float)t7;
	}
	if (Effect_parent(thrown_object_effect_2) != 0u)
	{
		roll = ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[2];
		pitch = ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[1];
		heading = ThrownObjectEffect_angles_BITS(thrown_object_effect_2)[0];
		edi = thrown_object_effect_2 + 0xCu;
		out = edi;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		position = g_esp + 0xCu;
		matrix = edi;
		parent = Effect_parent(thrown_object_effect_2);
		SceneObjectSetTransform(parent, matrix, position);
	}
	MEM32(saved_entry + 0x18u) = 0x14u;
	g_esp = g_esp + 0x18u;
}

/* The ThrownObjectEffect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ThrownObjectEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, effect = 0, effect_2 = 0, effect_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, id = 0, time_2 = 0, time_3 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFBu)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		time_3 = time;
		effect_2 = object;
		effect_handle = handle;
		game_object_entry_2 = game_object_entry;
		ThrownObjectEffectMove(game_object_entry_2, effect_handle, effect_2, time_3);
		eax = 1u;
		return eax;
	}
	time_2 = time;
	effect = object;
	game_object_entry_2 = game_object_entry;
	data_2 = data;
	ThrownObjectEffectInit(effect, data_2, game_object_entry_2, time_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(ThrownObjectEffectType_VA) = 0xF6F90u;
	GameObjectType_shutdown(ThrownObjectEffectType_VA) = 0xF6FA0u;
	GameObjectType_state_machine(ThrownObjectEffectType_VA) = 0xF7150u;
	GameObjectFamily_types(family)[5] = ThrownObjectEffectType_VA;
}

/* The CyclopsDamageChunkEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsDamageChunkEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CyclopsDamageChunkEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F722Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CyclopsDamageChunkEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CyclopsDamageChunkEffect's ChunksRecord: its 8 pieces, their
   models' scene and its ChunksSpec. */
uint32_t CyclopsDamageChunkEffectGetPieces(void)
{
	uint32_t eax = 0;

	eax = CyclopsDamageChunkEffectPieces_VA;
	return eax;
}

/* The CyclopsDamageChunkEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsDamageChunkEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CyclopsDamageChunkEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CyclopsDamageChunkEffectPieces = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000F7268u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CyclopsDamageChunkEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F72E4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F72E4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CyclopsDamageChunkEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F72E4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CyclopsDamageChunkEffect type (Effect 22), its asset fx_cyclops_damage_chunk: fills its
   GameObjectType and stores it in its family. */
uint32_t CyclopsDamageChunkEffect_Register(uint32_t family)
{
	uint32_t edx = 0;

	edx = 0u;
	GameObjectType_size(CyclopsDamageChunkEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CyclopsDamageChunkEffectType_VA) = 0xF7250u;
	GameObjectType_shutdown(CyclopsDamageChunkEffectType_VA) = 0xF7220u;
	GameObjectType_state_machine(CyclopsDamageChunkEffectType_VA) = 0x10B4E0u;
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
	MEM32(CyclopsDamageChunkEffectChunksSpec_VA + 0x2Cu) = CyclopsDamageChunkEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CyclopsDamageChunkEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CyclopsDamageChunkEffectConstants_VA);
	CyclopsDamageChunkEffectScene = 0u;
	return edx;
}

/* The CharacterDamageChunksLargeWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeWEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksLargeWEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F73FBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksLargeWEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeWGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksLargeWEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksLargeWEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeWEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksLargeWEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksLargeWEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F7438u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksLargeWEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F74B4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F74B4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksLargeWEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F74B4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksLargeWEffect type (Effect 21), its asset fx_character damage
   chunks_large_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeWEffectType_VA) = 0xF7420u;
	GameObjectType_shutdown(CharacterDamageChunksLargeWEffectType_VA) = 0xF73F0u;
	GameObjectType_state_machine(CharacterDamageChunksLargeWEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksLargeWEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksLargeWEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksLargeWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeWEffectConstants_VA);
	CharacterDamageChunksLargeWEffectScene = 0u;
}

/* The CharacterDamageChunksMedWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedWEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksMedWEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F75CBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksMedWEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedWGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksMedWEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksMedWEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedWEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksMedWEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksMedWEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F7608u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksMedWEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7684u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7684u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksMedWEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7684u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksMedWEffect type (Effect 20), its asset fx_character damage
   chunks_med_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedWEffectType_VA) = 0xF75F0u;
	GameObjectType_shutdown(CharacterDamageChunksMedWEffectType_VA) = 0xF75C0u;
	GameObjectType_state_machine(CharacterDamageChunksMedWEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksMedWEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksMedWEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksMedWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedWEffectConstants_VA);
	CharacterDamageChunksMedWEffectScene = 0u;
}

/* The CharacterDamageChunksSmallWEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallWEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksSmallWEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F779Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksSmallWEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallWEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallWGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksSmallWEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksSmallWEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallWEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksSmallWEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksSmallWEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F77D8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksSmallWEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7854u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7854u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksSmallWEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7854u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksSmallWEffect type (Effect 19), its asset fx_character damage
   chunks_small_w: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallWEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallWEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallWEffectType_VA) = 0xF77C0u;
	GameObjectType_shutdown(CharacterDamageChunksSmallWEffectType_VA) = 0xF7790u;
	GameObjectType_state_machine(CharacterDamageChunksSmallWEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksSmallWEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksSmallWEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksSmallWEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallWEffectConstants_VA);
	CharacterDamageChunksSmallWEffectScene = 0u;
}

/* The CharacterDamageChunksLargeGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeGEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksLargeGEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F796Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksLargeGEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeGGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksLargeGEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksLargeGEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeGEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksLargeGEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksLargeGEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F79A8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksLargeGEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7A24u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7A24u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksLargeGEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7A24u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksLargeGEffect type (Effect 18), its asset fx_character damage
   chunks_large_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeGEffectType_VA) = 0xF7990u;
	GameObjectType_shutdown(CharacterDamageChunksLargeGEffectType_VA) = 0xF7960u;
	GameObjectType_state_machine(CharacterDamageChunksLargeGEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksLargeGEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksLargeGEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksLargeGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeGEffectConstants_VA);
	CharacterDamageChunksLargeGEffectScene = 0u;
}

/* The CharacterDamageChunksMedGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedGEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksMedGEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F7B3Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksMedGEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedGGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksMedGEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksMedGEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedGEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksMedGEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksMedGEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F7B78u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksMedGEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7BF4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7BF4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksMedGEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7BF4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksMedGEffect type (Effect 17), its asset fx_character damage
   chunks_med_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedGEffectType_VA) = 0xF7B60u;
	GameObjectType_shutdown(CharacterDamageChunksMedGEffectType_VA) = 0xF7B30u;
	GameObjectType_state_machine(CharacterDamageChunksMedGEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksMedGEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksMedGEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksMedGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedGEffectConstants_VA);
	CharacterDamageChunksMedGEffectScene = 0u;
}

/* The CharacterDamageChunksSmallGEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallGEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksSmallGEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F7D0Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksSmallGEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallGEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallGGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksSmallGEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksSmallGEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallGEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksSmallGEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksSmallGEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F7D48u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksSmallGEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7DC4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7DC4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksSmallGEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7DC4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksSmallGEffect type (Effect 16), its asset fx_character damage
   chunks_small_g: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallGEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallGEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallGEffectType_VA) = 0xF7D30u;
	GameObjectType_shutdown(CharacterDamageChunksSmallGEffectType_VA) = 0xF7D00u;
	GameObjectType_state_machine(CharacterDamageChunksSmallGEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksSmallGEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksSmallGEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksSmallGEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallGEffectConstants_VA);
	CharacterDamageChunksSmallGEffectScene = 0u;
}

/* The CharacterDamageChunksLargeBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeBEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksLargeBEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F7EDBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksLargeBEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeBGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksLargeBEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksLargeBEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeBEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksLargeBEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksLargeBEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F7F18u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksLargeBEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7F94u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F7F94u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksLargeBEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F7F94u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksLargeBEffect type (Effect 15), its asset fx_character damage
   chunks_large_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeBEffectType_VA) = 0xF7F00u;
	GameObjectType_shutdown(CharacterDamageChunksLargeBEffectType_VA) = 0xF7ED0u;
	GameObjectType_state_machine(CharacterDamageChunksLargeBEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksLargeBEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksLargeBEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksLargeBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeBEffectConstants_VA);
	CharacterDamageChunksLargeBEffectScene = 0u;
}

/* The CharacterDamageChunksMedBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedBEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksMedBEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F80ABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksMedBEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedBGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksMedBEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksMedBEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedBEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksMedBEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksMedBEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F80E8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksMedBEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8164u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8164u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksMedBEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8164u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksMedBEffect type (Effect 14), its asset fx_character damage
   chunks_med_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedBEffectType_VA) = 0xF80D0u;
	GameObjectType_shutdown(CharacterDamageChunksMedBEffectType_VA) = 0xF80A0u;
	GameObjectType_state_machine(CharacterDamageChunksMedBEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksMedBEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksMedBEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksMedBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedBEffectConstants_VA);
	CharacterDamageChunksMedBEffectScene = 0u;
}

/* The CharacterDamageChunksSmallBEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallBEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksSmallBEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F827Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksSmallBEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallBEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallBGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksSmallBEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksSmallBEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallBEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksSmallBEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksSmallBEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F82B8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksSmallBEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8334u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8334u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksSmallBEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8334u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksSmallBEffect type (Effect 13), its asset fx_character damage
   chunks_small_b: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallBEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallBEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallBEffectType_VA) = 0xF82A0u;
	GameObjectType_shutdown(CharacterDamageChunksSmallBEffectType_VA) = 0xF8270u;
	GameObjectType_state_machine(CharacterDamageChunksSmallBEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksSmallBEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksSmallBEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksSmallBEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallBEffectConstants_VA);
	CharacterDamageChunksSmallBEffectScene = 0u;
}

/* The CharacterDamageChunksLargeEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksLargeEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksLargeEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F844Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksLargeEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksLargeEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksLargeGetEffectPieces(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksLargeEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksLargeEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksLargeEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksLargeEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksLargeEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F8488u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksLargeEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8504u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8504u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksLargeEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8504u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksLargeEffect type (Effect 12), its asset fx_character damage
   chunks_large: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksLargeEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksLargeEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksLargeEffectType_VA) = 0xF8470u;
	GameObjectType_shutdown(CharacterDamageChunksLargeEffectType_VA) = 0xF8440u;
	GameObjectType_state_machine(CharacterDamageChunksLargeEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksLargeEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksLargeEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksLargeEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksLargeEffectConstants_VA);
	CharacterDamageChunksLargeEffectScene = 0u;
}

/* The CharacterDamageChunksMedEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksMedEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksMedEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F861Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksMedEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksMedEffect's ChunksRecord: its 16 pieces, their
   models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksMedEffectPiecesGet(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksMedEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksMedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CharacterDamageChunksMedEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksMedEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksMedEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F8658u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksMedEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F86D4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F86D4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksMedEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F86D4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksMedEffect type (Effect 11), its asset fx_character damage
   chunks_med: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksMedEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksMedEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksMedEffectType_VA) = 0xF8640u;
	GameObjectType_shutdown(CharacterDamageChunksMedEffectType_VA) = 0xF8610u;
	GameObjectType_state_machine(CharacterDamageChunksMedEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksMedEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksMedEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksMedEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksMedEffectConstants_VA);
	CharacterDamageChunksMedEffectScene = 0u;
}

/* The CharacterDamageChunksSmallEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CharacterDamageChunksSmallEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CharacterDamageChunksSmallEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F87EBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CharacterDamageChunksSmallEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the CharacterDamageChunksSmallEffect's ChunksRecord: its 16 pieces,
   their models' scene and its ChunksSpec. */
uint32_t CharacterDamageChunksSmallEffectPiecesGet(void)
{
	uint32_t eax = 0;

	eax = CharacterDamageChunksSmallEffectPieces_VA;
	return eax;
}

/* The CharacterDamageChunksSmallEffect type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t CharacterDamageChunksSmallEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = CharacterDamageChunksSmallEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	CharacterDamageChunksSmallEffectPieces = 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000F8828u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	CharacterDamageChunksSmallEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F88A4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F88A4u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = CharacterDamageChunksSmallEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F88A4u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the CharacterDamageChunksSmallEffect type (Effect 10), its asset fx_character damage
   chunks_small: fills its GameObjectType and stores it in its family. */
void CharacterDamageChunksSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(CharacterDamageChunksSmallEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(CharacterDamageChunksSmallEffectType_VA) = 0xF8810u;
	GameObjectType_shutdown(CharacterDamageChunksSmallEffectType_VA) = 0xF87E0u;
	GameObjectType_state_machine(CharacterDamageChunksSmallEffectType_VA) = 0x10B4E0u;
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
	MEM32(CharacterDamageChunksSmallEffectChunksSpec_VA + 0x2Cu) = CharacterDamageChunksSmallEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(CharacterDamageChunksSmallEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(CharacterDamageChunksSmallEffectConstants_VA);
	CharacterDamageChunksSmallEffectScene = 0u;
}

/* The Chunk1LargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1LargeEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = Chunk1LargeEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F89BBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	Chunk1LargeEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the Chunk1LargeEffect's ChunksRecord: its 6 pieces, their models' scene
   and its ChunksSpec. */
uint32_t Chunk1LargeEffectPiecesGet(void)
{
	uint32_t eax = 0;

	eax = Chunk1LargeEffectPieces_VA;
	return eax;
}

/* The Chunk1LargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1LargeEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = Chunk1LargeEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	Chunk1LargeEffectPieces = 6u;
	eax = x86_call(vcObjectGet_entry, 0x000F89F8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	Chunk1LargeEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8A74u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8A74u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = Chunk1LargeEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8A74u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the Chunk1LargeEffect type (Effect 9), its asset Chunk1_lg: fills its GameObjectType and
   stores it in its family. */
void Chunk1LargeEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1LargeEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1LargeEffectType_VA) = 0xF89E0u;
	GameObjectType_shutdown(Chunk1LargeEffectType_VA) = 0xF89B0u;
	GameObjectType_state_machine(Chunk1LargeEffectType_VA) = 0x10B4E0u;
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
	MEM32(Chunk1LargeEffectChunksSpec_VA + 0x2Cu) = Chunk1LargeEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(Chunk1LargeEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1LargeEffectConstants_VA);
	Chunk1LargeEffectScene = 0u;
}

/* The Chunk1MediumEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1MediumEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = Chunk1MediumEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F8B8Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	Chunk1MediumEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the Chunk1MediumEffect's ChunksRecord: its 6 pieces, their models'
   scene and its ChunksSpec. */
uint32_t Chunk1MediumEffectPiecesGet(void)
{
	uint32_t eax = 0;

	eax = Chunk1MediumEffectPieces_VA;
	return eax;
}

/* The Chunk1MediumEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1MediumEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = Chunk1MediumEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	Chunk1MediumEffectPieces = 6u;
	eax = x86_call(vcObjectGet_entry, 0x000F8BC8u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	Chunk1MediumEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8C44u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8C44u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = Chunk1MediumEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8C44u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the Chunk1MediumEffect type (Effect 8), its asset Chunk1_md: fills its GameObjectType and
   stores it in its family. */
void Chunk1MediumEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1MediumEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1MediumEffectType_VA) = 0xF8BB0u;
	GameObjectType_shutdown(Chunk1MediumEffectType_VA) = 0xF8B80u;
	GameObjectType_state_machine(Chunk1MediumEffectType_VA) = 0x10B4E0u;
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
	MEM32(Chunk1MediumEffectChunksSpec_VA + 0x2Cu) = Chunk1MediumEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(Chunk1MediumEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1MediumEffectConstants_VA);
	Chunk1MediumEffectScene = 0u;
}

/* The Chunk1SmallEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Chunk1SmallEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = Chunk1SmallEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F8D5Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	Chunk1SmallEffectScene = 0u;
	return eax;
}

/* Hands ChunksEffectChildrenInit the Chunk1SmallEffect's ChunksRecord: its 6 pieces, their models' scene
   and its ChunksSpec. */
uint32_t Chunk1SmallEffectPiecesGet(void)
{
	uint32_t eax = 0;

	eax = Chunk1SmallEffectPieces_VA;
	return eax;
}

/* The Chunk1SmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Chunk1SmallEffect_Startup(uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = Chunk1SmallEffectAssetText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	Chunk1SmallEffectPieces = 6u;
	eax = x86_call(vcObjectGet_entry, 0x000F8D98u, 0);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp + 8u;
	Chunk1SmallEffectScene = eax;
	if (eax == ecx)
	{
		edi_2 = vcObjectCacheData;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8E14u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi_2 = 0u;
		eax = MEM32(edi_2 + 0x104u);
		esi_2 = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10016u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetFlags_entry, 0x000F8E14u, 0);
				eax = MEM32(edi_2 + 0x104u);
				g_esp = g_esp + 8u;
				esi_2++;
			} while ((int32_t)esi_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		return eax;
	}
	ecx = Chunk1SmallEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi_2 = eax;
	eax = MEM32(edi_2 + 0x104u);
	esi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			eax = MEM32(MEM32(edi_2 + 0x108u) + esi_2 * 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x10016u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetFlags_entry, 0x000F8E14u, 0);
			eax = MEM32(edi_2 + 0x104u);
			g_esp = g_esp + 8u;
			esi_2++;
		} while ((int32_t)esi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Registers the Chunk1SmallEffect type (Effect 7), its asset Chunk1_sm: fills its GameObjectType and
   stores it in its family. */
void Chunk1SmallEffect_Register(uint32_t family)
{
	GameObjectType_size(Chunk1SmallEffectType_VA) = 0xD6Cu;
	GameObjectType_startup(Chunk1SmallEffectType_VA) = 0xF8D80u;
	GameObjectType_shutdown(Chunk1SmallEffectType_VA) = 0xF8D50u;
	GameObjectType_state_machine(Chunk1SmallEffectType_VA) = 0x10B4E0u;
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
	MEM32(Chunk1SmallEffectChunksSpec_VA + 0x2Cu) = Chunk1SmallEffectConstants_VA + 0x44u;
	ChunksSpec_throw_angle(Chunk1SmallEffectChunksSpec_VA) = ChunksConstants_throw_angle_VA(Chunk1SmallEffectConstants_VA);
	Chunk1SmallEffectScene = 0u;
}

/* Returns the address 0x22505C, where BuildingSmoulderEffect keeps the scene object it clones from;
   BuildingSmoulderEffect_Startup fills it and BuildingSmoulderEffect_Shutdown releases it. */
uint32_t BuildingSmoulderEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = BuildingSmoulderEffectRecord_VA;
	return eax;
}

/* The BuildingSmoulderEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoulderEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingSmoulderEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F8F3Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingSmoulderEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoulderEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingSmoulderEffectAssetText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F8F5Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingSmoulderEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F8F6Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingSmoulderEffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingSmoulderEffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingSmoulderEffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingSmoulderEffect type (Effect 83), its asset building_smoulder01: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoulderEffect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoulderEffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoulderEffectType_VA) = 0xF8F50u;
	GameObjectType_shutdown(BuildingSmoulderEffectType_VA) = 0xF8F30u;
	GameObjectType_state_machine(BuildingSmoulderEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = ScoutPodRadarEffectRecord_VA;
	return eax;
}

/* The ScoutPodRadarEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ScoutPodRadarEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = FxScoutpodRadarText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F905Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(ScoutPodRadarEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F906Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(ScoutPodRadarEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The ScoutPodRadarEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ScoutPodRadarEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(ScoutPodRadarEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F908Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(ScoutPodRadarEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the ScoutPodRadarEffect type (Effect 82), its asset fx_scoutpod_radar: fills its
   GameObjectType and stores it in its family. */
void ScoutPodRadarEffect_Register(uint32_t family)
{
	GameObjectType_size(ScoutPodRadarEffectType_VA) = 0x60u;
	GameObjectType_startup(ScoutPodRadarEffectType_VA) = 0xF9050u;
	GameObjectType_shutdown(ScoutPodRadarEffectType_VA) = 0xF9080u;
	GameObjectType_state_machine(ScoutPodRadarEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingExplosion03EffectRecord_VA;
	return eax;
}

/* The BuildingExplosion03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion03Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingExplosion03EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F911Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingExplosion03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion03Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingExplosion03Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F913Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingExplosion03EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F914Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingExplosion03EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingExplosion03EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingExplosion03EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingExplosion03Effect type (Effect 81), its asset building_explosion03: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion03EffectType_VA) = 0xF9130u;
	GameObjectType_shutdown(BuildingExplosion03EffectType_VA) = 0xF9110u;
	GameObjectType_state_machine(BuildingExplosion03EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingExplosion02EffectRecord_VA;
	return eax;
}

/* The BuildingExplosion02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion02Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingExplosion02EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F923Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingExplosion02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion02Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingExplosion02Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F925Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingExplosion02EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F926Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingExplosion02EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingExplosion02EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingExplosion02EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingExplosion02Effect type (Effect 80), its asset building_explosion02: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion02EffectType_VA) = 0xF9250u;
	GameObjectType_shutdown(BuildingExplosion02EffectType_VA) = 0xF9230u;
	GameObjectType_state_machine(BuildingExplosion02EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingExplosion01EffectRecord_VA;
	return eax;
}

/* The BuildingExplosion01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingExplosion01Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingExplosion01EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F935Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingExplosion01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingExplosion01Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingExplosion01Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F937Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingExplosion01EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F938Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingExplosion01EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingExplosion01EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingExplosion01EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingExplosion01Effect type (Effect 79), its asset building_explosion01: fills its
   GameObjectType and stores it in its family. */
void BuildingExplosion01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingExplosion01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingExplosion01EffectType_VA) = 0xF9370u;
	GameObjectType_shutdown(BuildingExplosion01EffectType_VA) = 0xF9350u;
	GameObjectType_state_machine(BuildingExplosion01EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingGlass03EffectRecord_VA;
	return eax;
}

/* The BuildingGlass03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass03Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingGlass03EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F947Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingGlass03EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingGlass03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass03Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingGlass03Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F949Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingGlass03EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F94AEu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingGlass03EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass03EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass03EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingGlass03EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingGlass03EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingGlass03Effect type (Effect 78), its asset building_glass03: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass03EffectType_VA) = 0xF9490u;
	GameObjectType_shutdown(BuildingGlass03EffectType_VA) = 0xF9470u;
	GameObjectType_state_machine(BuildingGlass03EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingGlass02EffectRecord_VA;
	return eax;
}

/* The BuildingGlass02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass02Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingGlass02EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F959Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingGlass02EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingGlass02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass02Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingGlass02Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F95BCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingGlass02EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F95CEu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingGlass02EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass02EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass02EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingGlass02EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingGlass02EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingGlass02Effect type (Effect 77), its asset building_glass02: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass02EffectType_VA) = 0xF95B0u;
	GameObjectType_shutdown(BuildingGlass02EffectType_VA) = 0xF9590u;
	GameObjectType_state_machine(BuildingGlass02EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingGlass01EffectRecord_VA;
	return eax;
}

/* The BuildingGlass01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingGlass01Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingGlass01EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F96BBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingGlass01EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingGlass01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingGlass01Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingGlass01Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F96DCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingGlass01EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F96EEu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingGlass01EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingGlass01EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingGlass01EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingGlass01EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingGlass01EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingGlass01Effect type (Effect 76), its asset building_glass01: fills its
   GameObjectType and stores it in its family. */
void BuildingGlass01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingGlass01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingGlass01EffectType_VA) = 0xF96D0u;
	GameObjectType_shutdown(BuildingGlass01EffectType_VA) = 0xF96B0u;
	GameObjectType_state_machine(BuildingGlass01EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingSmoke03EffectRecord_VA;
	return eax;
}

/* The BuildingSmoke03Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke03Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingSmoke03EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F97DBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingSmoke03Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke03Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingSmoke03Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F97FCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingSmoke03EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F980Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingSmoke03EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingSmoke03EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingSmoke03EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingSmoke03Effect type (Effect 75), its asset building_smoke03: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke03Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke03EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke03EffectType_VA) = 0xF97F0u;
	GameObjectType_shutdown(BuildingSmoke03EffectType_VA) = 0xF97D0u;
	GameObjectType_state_machine(BuildingSmoke03EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingSmoke02EffectRecord_VA;
	return eax;
}

/* The BuildingSmoke02Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke02Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingSmoke02EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F98FBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingSmoke02Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke02Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingSmoke02Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F991Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingSmoke02EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F992Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingSmoke02EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingSmoke02EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingSmoke02EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingSmoke02Effect type (Effect 74), its asset building_smoke02: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke02Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke02EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke02EffectType_VA) = 0xF9910u;
	GameObjectType_shutdown(BuildingSmoke02EffectType_VA) = 0xF98F0u;
	GameObjectType_state_machine(BuildingSmoke02EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = BuildingSmoke01EffectRecord_VA;
	return eax;
}

/* The BuildingSmoke01Effect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t BuildingSmoke01Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(BuildingSmoke01EffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9A1Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) = 0u;
	return eax;
}

/* The BuildingSmoke01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t BuildingSmoke01Effect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;

	name = BuildingSmoke01Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9A3Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(BuildingSmoke01EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9A4Eu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = AttachedRecord_scene(BuildingSmoke01EffectRecord_VA);
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x100u);
		AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = eax;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x100u);
		AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = eax;
		return eax;
	}
	edx = vcClassByType(MEM16(AttachedRecord_scene_VA(BuildingSmoke01EffectRecord_VA) + 0x2u));
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	AttachedRecord_life(BuildingSmoke01EffectRecord_VA) = MEM32(eax + 0x100u);
	return eax;
}

/* Registers the BuildingSmoke01Effect type (Effect 73), its asset building_smoke01: fills its
   GameObjectType and stores it in its family. */
void BuildingSmoke01Effect_Register(uint32_t family)
{
	GameObjectType_size(BuildingSmoke01EffectType_VA) = 0x60u;
	GameObjectType_startup(BuildingSmoke01EffectType_VA) = 0xF9A30u;
	GameObjectType_shutdown(BuildingSmoke01EffectType_VA) = 0xF9A10u;
	GameObjectType_state_machine(BuildingSmoke01EffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageSmokeFastMediumEffectRecord_VA;
	return eax;
}

/* The DamageSmokeFastMediumEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeFastMediumEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = DamagesmokeFastMediumText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9B3Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9B4Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageSmokeFastMediumEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageSmokeFastMediumEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t DamageSmokeFastMediumEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9B6Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageSmokeFastMediumEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageSmokeFastMediumEffect type (Effect 72), its asset damagesmoke_fast_medium: fills
   its GameObjectType and stores it in its family. */
void DamageSmokeFastMediumEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeFastMediumEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeFastMediumEffectType_VA) = 0xF9B30u;
	GameObjectType_shutdown(DamageSmokeFastMediumEffectType_VA) = 0xF9B60u;
	GameObjectType_state_machine(DamageSmokeFastMediumEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageSmokeFastSmallEffectRecord_VA;
	return eax;
}

/* The DamageSmokeFastSmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeFastSmallEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = DamagesmokeFastSmallText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9BFCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9C0Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageSmokeFastSmallEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageSmokeFastSmallEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t DamageSmokeFastSmallEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9C2Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageSmokeFastSmallEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageSmokeFastSmallEffect type (Effect 71), its asset damagesmoke_fast_small: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeFastSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeFastSmallEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeFastSmallEffectType_VA) = 0xF9BF0u;
	GameObjectType_shutdown(DamageSmokeFastSmallEffectType_VA) = 0xF9C20u;
	GameObjectType_state_machine(DamageSmokeFastSmallEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageSmokeZenLargeEffectRecord_VA;
	return eax;
}

/* The DamageSmokeZenLargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeZenLargeEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = DamagesmokeZenLargeText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9CBCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9CCEu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageSmokeZenLargeEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageSmokeZenLargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t DamageSmokeZenLargeEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9CEBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageSmokeZenLargeEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageSmokeZenLargeEffect type (Effect 70), its asset damagesmoke_zen_large: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeZenLargeEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeZenLargeEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeZenLargeEffectType_VA) = 0xF9CB0u;
	GameObjectType_shutdown(DamageSmokeZenLargeEffectType_VA) = 0xF9CE0u;
	GameObjectType_state_machine(DamageSmokeZenLargeEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageSmokeEffectRecord_VA;
	return eax;
}

/* The DamageSmokeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = DamagesmokeText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9D7Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageSmokeEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9D8Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageSmokeEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageSmokeEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DamageSmokeEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageSmokeEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9DABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageSmokeEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageSmokeEffect type (Effect 69), its asset damagesmoke: fills its GameObjectType and
   stores it in its family. */
void DamageSmokeEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeEffectType_VA) = 0xF9D70u;
	GameObjectType_shutdown(DamageSmokeEffectType_VA) = 0xF9DA0u;
	GameObjectType_state_machine(DamageSmokeEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageSmokeZenSmallEffectRecord_VA;
	return eax;
}

/* The DamageSmokeZenSmallEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageSmokeZenSmallEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = DamagesmokeZenSmallText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9E3Cu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9E4Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageSmokeZenSmallEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageSmokeZenSmallEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t DamageSmokeZenSmallEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9E6Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageSmokeZenSmallEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageSmokeZenSmallEffect type (Effect 68), its asset damagesmoke_zen_small: fills its
   GameObjectType and stores it in its family. */
void DamageSmokeZenSmallEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageSmokeZenSmallEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageSmokeZenSmallEffectType_VA) = 0xF9E30u;
	GameObjectType_shutdown(DamageSmokeZenSmallEffectType_VA) = 0xF9E60u;
	GameObjectType_state_machine(DamageSmokeZenSmallEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DamageFireEffectRecord_VA;
	return eax;
}

/* The DamageFireEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DamageFireEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = FXDamagefireText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9EFCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(DamageFireEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9F0Eu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(DamageFireEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The DamageFireEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DamageFireEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(DamageFireEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9F2Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(DamageFireEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DamageFireEffect type (Effect 67), its asset FX_damagefire: fills its GameObjectType and
   stores it in its family. */
void DamageFireEffect_Register(uint32_t family)
{
	GameObjectType_size(DamageFireEffectType_VA) = 0x60u;
	GameObjectType_startup(DamageFireEffectType_VA) = 0xF9EF0u;
	GameObjectType_shutdown(DamageFireEffectType_VA) = 0xF9F20u;
	GameObjectType_state_machine(DamageFireEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = SparksEffectRecord_VA;
	return eax;
}

/* The SparksEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SparksEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, set = 0, type = 0;

	name = FXSparksText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000F9FBCu, 2, type, name);
	clear = 0u;
	set = 0x2004u;
	handle = eax;
	AttachedRecord_scene(SparksEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000F9FCEu, 3, handle, set, clear);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_life(SparksEffectRecord_VA) = 0xFFFFFFFFu;
	return eax;
}

/* The SparksEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SparksEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AttachedRecord_scene(SparksEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000F9FEBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	AttachedRecord_scene(SparksEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the SparksEffect type (Effect 66), its asset FX_sparks: fills its GameObjectType and stores
   it in its family. */
void SparksEffect_Register(uint32_t family)
{
	GameObjectType_size(SparksEffectType_VA) = 0x60u;
	GameObjectType_startup(SparksEffectType_VA) = 0xF9FB0u;
	GameObjectType_shutdown(SparksEffectType_VA) = 0xF9FE0u;
	GameObjectType_state_machine(SparksEffectType_VA) = 0x10B8E0u;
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
	uint32_t eax = 0;

	eax = DustFlybyEffectRecord_VA;
	return eax;
}

/* The DustFlybyEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DustFlybyEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = BurstRecord_scene(DustFlybyEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FA07Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	BurstRecord_scene(DustFlybyEffectRecord_VA) = 0u;
	return eax;
}

/* The DustFlybyEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DustFlybyEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxDustFlybyText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA09Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(DustFlybyEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA0ACu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = BurstRecord_scene(DustFlybyEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(DustFlybyEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		eax = x87_ftol(FLOAT_AT(esi + 0x104u));
		BurstRecord_burst_count(DustFlybyEffectRecord_VA) = eax;
	}
	else
		BurstRecord_burst_count(DustFlybyEffectRecord_VA) = 1u;
	MEM32(esi + 0x104u) = 0u;
	BurstRecord_sound_count(DustFlybyEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the DustFlybyEffect type (Effect 65), its asset fx_dust_flyby: fills its GameObjectType and
   stores it in its family. */
void DustFlybyEffect_Register(uint32_t family)
{
	GameObjectType_size(DustFlybyEffectType_VA) = 0x5Cu;
	GameObjectType_startup(DustFlybyEffectType_VA) = 0xFA090u;
	GameObjectType_shutdown(DustFlybyEffectType_VA) = 0xFA070u;
	GameObjectType_state_machine(DustFlybyEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = VeritechBulletsEffectRecord_VA;
	return eax;
}

/* The VeritechBulletsEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t VeritechBulletsEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = BurstRecord_scene(VeritechBulletsEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000FA1CFu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		BurstRecord_scene(VeritechBulletsEffectRecord_VA) = 0u;
	}
	return eax;
}

/* The VeritechBulletsEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t VeritechBulletsEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = VeritechBulletsText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA1EDu, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(VeritechBulletsEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA1FCu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = BurstRecord_scene(VeritechBulletsEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(VeritechBulletsEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		eax = x87_ftol(FLOAT_AT(esi + 0x104u));
		BurstRecord_burst_count(VeritechBulletsEffectRecord_VA) = eax;
	}
	else
		BurstRecord_burst_count(VeritechBulletsEffectRecord_VA) = 1u;
	MEM32(esi + 0x104u) = 0u;
	BurstRecord_sound_count(VeritechBulletsEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the VeritechBulletsEffect type (Effect 64), its asset veritech_bullets: fills its
   GameObjectType and stores it in its family. */
void VeritechBulletsEffect_Register(uint32_t family)
{
	GameObjectType_size(VeritechBulletsEffectType_VA) = 0x5Cu;
	GameObjectType_startup(VeritechBulletsEffectType_VA) = 0xFA1E0u;
	GameObjectType_shutdown(VeritechBulletsEffectType_VA) = 0xFA1C0u;
	GameObjectType_state_machine(VeritechBulletsEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = CrateExplosionEffectRecord_VA;
	return eax;
}

/* The CrateExplosionEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CrateExplosionEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(CrateExplosionEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FA31Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(CrateExplosionEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(CrateExplosionEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The CrateExplosionEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CrateExplosionEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = CrateExplosionText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA34Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(CrateExplosionEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA35Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43C80000u;
	range_min = 0x437A0000u;
	snd_name = CrateExplosionEffectExplosion4WavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(CrateExplosionEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(CrateExplosionEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(CrateExplosionEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(CrateExplosionEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(CrateExplosionEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the CrateExplosionEffect type (Effect 63), its asset crate_explosion: fills its
   GameObjectType and stores it in its family. */
void CrateExplosionEffect_Register(uint32_t family)
{
	GameObjectType_size(CrateExplosionEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CrateExplosionEffectType_VA) = 0xFA340u;
	GameObjectType_shutdown(CrateExplosionEffectType_VA) = 0xFA310u;
	GameObjectType_state_machine(CrateExplosionEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = CyclopsExplosionEffectRecord_VA;
	return eax;
}

/* The CyclopsExplosionEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsExplosionEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(CyclopsExplosionEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FA48Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(CyclopsExplosionEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(CyclopsExplosionEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The CyclopsExplosionEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsExplosionEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxExplosionCyclopsText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA4BDu, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(CyclopsExplosionEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA4CCu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43C80000u;
	range_min = 0x437A0000u;
	snd_name = CyclopsExplosionEffectExplosion4WavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(CyclopsExplosionEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(CyclopsExplosionEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(CyclopsExplosionEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(CyclopsExplosionEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(CyclopsExplosionEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the CyclopsExplosionEffect type (Effect 62), its asset fx_explosion_cyclops: fills its
   GameObjectType and stores it in its family. */
void CyclopsExplosionEffect_Register(uint32_t family)
{
	GameObjectType_size(CyclopsExplosionEffectType_VA) = 0x5Cu;
	GameObjectType_startup(CyclopsExplosionEffectType_VA) = 0xFA4B0u;
	GameObjectType_shutdown(CyclopsExplosionEffectType_VA) = 0xFA480u;
	GameObjectType_state_machine(CyclopsExplosionEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = Explosion01LargeEffectRecord_VA;
	return eax;
}

/* The Explosion01LargeEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01LargeEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(Explosion01LargeEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FA5FFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(Explosion01LargeEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(Explosion01LargeEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The Explosion01LargeEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01LargeEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXExplosion01LargeText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA62Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(Explosion01LargeEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA63Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43C80000u;
	range_min = 0x437A0000u;
	snd_name = Explosion01LargeEffectExplosion4WavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(Explosion01LargeEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(Explosion01LargeEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(Explosion01LargeEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(Explosion01LargeEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(Explosion01LargeEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the Explosion01LargeEffect type (Effect 61), its asset FX_explosion_01_large: fills its
   GameObjectType and stores it in its family. */
void Explosion01LargeEffect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01LargeEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01LargeEffectType_VA) = 0xFA620u;
	GameObjectType_shutdown(Explosion01LargeEffectType_VA) = 0xFA5F0u;
	GameObjectType_state_machine(Explosion01LargeEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = Explosion01MedEffectRecord_VA;
	return eax;
}

/* The Explosion01MedEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01MedEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(Explosion01MedEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FA76Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(Explosion01MedEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(Explosion01MedEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The Explosion01MedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01MedEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXExplosion01MedText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA79Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(Explosion01MedEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA7ACu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43C80000u;
	range_min = 0x437A0000u;
	snd_name = Explosion01MedEffectExplosion4WavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(Explosion01MedEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(Explosion01MedEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(Explosion01MedEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(Explosion01MedEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(Explosion01MedEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the Explosion01MedEffect type (Effect 60), its asset FX_explosion_01_med: fills its
   GameObjectType and stores it in its family. */
void Explosion01MedEffect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01MedEffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01MedEffectType_VA) = 0xFA790u;
	GameObjectType_shutdown(Explosion01MedEffectType_VA) = 0xFA760u;
	GameObjectType_state_machine(Explosion01MedEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = Explosion01EffectRecord_VA;
	return eax;
}

/* The Explosion01Effect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Explosion01Effect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(Explosion01EffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FA8DFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(Explosion01EffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(Explosion01EffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The Explosion01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01Effect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXExplosion01Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FA90Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(Explosion01EffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FA91Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43C80000u;
	range_min = 0x437A0000u;
	snd_name = Explosion01EffectExplosion4WavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(Explosion01EffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(Explosion01EffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(Explosion01EffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(Explosion01EffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(Explosion01EffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the Explosion01Effect type (Effect 59), its asset FX_explosion_01: fills its GameObjectType
   and stores it in its family. */
void Explosion01Effect_Register(uint32_t family)
{
	GameObjectType_size(Explosion01EffectType_VA) = 0x5Cu;
	GameObjectType_startup(Explosion01EffectType_VA) = 0xFA900u;
	GameObjectType_shutdown(Explosion01EffectType_VA) = 0xFA8D0u;
	GameObjectType_state_machine(Explosion01EffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = FootDustEffectRecord_VA;
	return eax;
}

/* The FootDustEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t FootDustEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = BurstRecord_scene(FootDustEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FAA4Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	BurstRecord_scene(FootDustEffectRecord_VA) = 0u;
	return eax;
}

/* The FootDustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FootDustEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxFootDustText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FAA6Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(FootDustEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FAA7Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = BurstRecord_scene(FootDustEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(FootDustEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		eax = x87_ftol(FLOAT_AT(esi + 0x104u));
		BurstRecord_burst_count(FootDustEffectRecord_VA) = eax;
	}
	else
		BurstRecord_burst_count(FootDustEffectRecord_VA) = 1u;
	MEM32(esi + 0x104u) = 0u;
	BurstRecord_sound_count(FootDustEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the FootDustEffect type (Effect 58), its asset fx_foot_dust: fills its GameObjectType and
   stores it in its family. */
void FootDustEffect_Register(uint32_t family)
{
	GameObjectType_size(FootDustEffectType_VA) = 0x5Cu;
	GameObjectType_startup(FootDustEffectType_VA) = 0xFAA60u;
	GameObjectType_shutdown(FootDustEffectType_VA) = 0xFAA40u;
	GameObjectType_state_machine(FootDustEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = SmokeLightEffectRecord_VA;
	return eax;
}

/* The SmokeLightEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SmokeLightEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = BurstRecord_scene(SmokeLightEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FAB9Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	BurstRecord_scene(SmokeLightEffectRecord_VA) = 0u;
	return eax;
}

/* The SmokeLightEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SmokeLightEffect_Startup(void)
{
	uint32_t clear = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, set = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXSmokeLightText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FABBDu, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(SmokeLightEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FABCCu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = BurstRecord_scene(SmokeLightEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(SmokeLightEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		eax = x87_ftol(FLOAT_AT(esi + 0x104u));
		BurstRecord_burst_count(SmokeLightEffectRecord_VA) = eax;
	}
	else
		BurstRecord_burst_count(SmokeLightEffectRecord_VA) = 1u;
	MEM32(esi + 0x104u) = 0u;
	BurstRecord_sound_count(SmokeLightEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the SmokeLightEffect type (Effect 57), its asset FX_Smoke light: fills its GameObjectType
   and stores it in its family. */
void SmokeLightEffect_Register(uint32_t family)
{
	GameObjectType_size(SmokeLightEffectType_VA) = 0x5Cu;
	GameObjectType_startup(SmokeLightEffectType_VA) = 0xFABB0u;
	GameObjectType_shutdown(SmokeLightEffectType_VA) = 0xFAB90u;
	GameObjectType_state_machine(SmokeLightEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = RockChunksEffectRecord_VA;
	return eax;
}

/* The RockChunksEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t RockChunksEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(RockChunksEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FACEFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(RockChunksEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(RockChunksEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The RockChunksEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RockChunksEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxRockChunksText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FAD1Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(RockChunksEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FAD2Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43960000u;
	range_min = 0x42480000u;
	snd_name = RockChunksEffectLaserhitWavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(RockChunksEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(RockChunksEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(RockChunksEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(RockChunksEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(RockChunksEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the RockChunksEffect type (Effect 56), its asset fx_rock_chunks: fills its GameObjectType
   and stores it in its family. */
void RockChunksEffect_Register(uint32_t family)
{
	GameObjectType_size(RockChunksEffectType_VA) = 0x5Cu;
	GameObjectType_startup(RockChunksEffectType_VA) = 0xFAD10u;
	GameObjectType_shutdown(RockChunksEffectType_VA) = 0xFACE0u;
	GameObjectType_state_machine(RockChunksEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = WaterSplashEffectRecord_VA;
	return eax;
}

/* The WaterSplashEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t WaterSplashEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(WaterSplashEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FAE5Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(WaterSplashEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(WaterSplashEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The WaterSplashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t WaterSplashEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxWaterSplash01Text_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FAE8Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(WaterSplashEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FAE9Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43960000u;
	range_min = 0x42480000u;
	snd_name = WaterSplashEffectLaserhitWavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(WaterSplashEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(WaterSplashEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(WaterSplashEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(WaterSplashEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(WaterSplashEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the WaterSplashEffect type (Effect 55), its asset fx_water_splash01: fills its
   GameObjectType and stores it in its family. */
void WaterSplashEffect_Register(uint32_t family)
{
	GameObjectType_size(WaterSplashEffectType_VA) = 0x5Cu;
	GameObjectType_startup(WaterSplashEffectType_VA) = 0xFAE80u;
	GameObjectType_shutdown(WaterSplashEffectType_VA) = 0xFAE50u;
	GameObjectType_state_machine(WaterSplashEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = DustLaserHitEffectRecord_VA;
	return eax;
}

/* The DustLaserHitEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t DustLaserHitEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(DustLaserHitEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FAFCFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(DustLaserHitEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(DustLaserHitEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The DustLaserHitEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t DustLaserHitEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FxDustLaserHitText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FAFFDu, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(DustLaserHitEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FB00Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43960000u;
	range_min = 0x42480000u;
	snd_name = DustLaserHitEffectLaserhitWavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(DustLaserHitEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(DustLaserHitEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(DustLaserHitEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(DustLaserHitEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(DustLaserHitEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the DustLaserHitEffect type (Effect 54), its asset fx_dust_laser_hit: fills its
   GameObjectType and stores it in its family. */
void DustLaserHitEffect_Register(uint32_t family)
{
	GameObjectType_size(DustLaserHitEffectType_VA) = 0x5Cu;
	GameObjectType_startup(DustLaserHitEffectType_VA) = 0xFAFF0u;
	GameObjectType_shutdown(DustLaserHitEffectType_VA) = 0xFAFC0u;
	GameObjectType_state_machine(DustLaserHitEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = HitSpotBlueEffectRecord_VA;
	return eax;
}

/* The HitSpotBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HitSpotBlueEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(HitSpotBlueEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FB13Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(HitSpotBlueEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(HitSpotBlueEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The HitSpotBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HitSpotBlueEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXHitSpotBlueText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FB16Du, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(HitSpotBlueEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FB17Cu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43480000u;
	range_min = 0x42C80000u;
	snd_name = HitSpotBlueEffectLaserhitWavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(HitSpotBlueEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(HitSpotBlueEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(HitSpotBlueEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(HitSpotBlueEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(HitSpotBlueEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the HitSpotBlueEffect type (Effect 53), its asset FX_HitSpot_blue: fills its GameObjectType
   and stores it in its family. */
void HitSpotBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(HitSpotBlueEffectType_VA) = 0x5Cu;
	GameObjectType_startup(HitSpotBlueEffectType_VA) = 0xFB160u;
	GameObjectType_shutdown(HitSpotBlueEffectType_VA) = 0xFB130u;
	GameObjectType_state_machine(HitSpotBlueEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = HitSpotRedEffectRecord_VA;
	return eax;
}

/* The HitSpotRedEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HitSpotRedEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = BurstRecord_scene(HitSpotRedEffectRecord_VA);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000FB2AFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		BurstRecord_scene(HitSpotRedEffectRecord_VA) = 0u;
	}
	list = BurstRecord_sounds_VA(HitSpotRedEffectRecord_VA);
	eax = vcObjectListRelease(list);
	return eax;
}

/* The HitSpotRedEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HitSpotRedEffect_Startup(void)
{
	uint32_t clear = 0, count = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, name = 0, range_max = 0, range_min = 0, set = 0, snd_name = 0, type = 0;
	double f0 = 0, t1 = 0;

	name = FXHitSpotRedText_VA;
	type = 0xBu;
	eax = x86_call(vcObjectGet_entry, 0x000FB2DDu, 2, type, name);
	clear = 4u;
	set = 0u;
	handle = eax;
	BurstRecord_scene(HitSpotRedEffectRecord_VA) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000FB2ECu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	range_max = 0x43480000u;
	range_min = 0x42C80000u;
	snd_name = HitSpotRedEffectLaserhitWavText_VA;
	count = 4u;
	list = BurstRecord_sounds_VA(HitSpotRedEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	eax = BurstRecord_scene(HitSpotRedEffectRecord_VA);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		edx = vcClassByType(MEM16(BurstRecord_scene_VA(HitSpotRedEffectRecord_VA) + 0x2u));
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
		return eax;
	f0 = FLOAT_AT(esi + 0x104u);
	t1 = 1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
	{
		BurstRecord_burst_count(HitSpotRedEffectRecord_VA) = 1u;
		MEM32(esi + 0x104u) = 0u;
		return eax;
	}
	eax = x87_ftol(FLOAT_AT(esi + 0x104u));
	BurstRecord_burst_count(HitSpotRedEffectRecord_VA) = eax;
	MEM32(esi + 0x104u) = 0u;
	return eax;
}

/* Registers the HitSpotRedEffect type (Effect 52), its asset FX_HitSpot_red: fills its GameObjectType
   and stores it in its family. */
void HitSpotRedEffect_Register(uint32_t family)
{
	GameObjectType_size(HitSpotRedEffectType_VA) = 0x5Cu;
	GameObjectType_startup(HitSpotRedEffectType_VA) = 0xFB2D0u;
	GameObjectType_shutdown(HitSpotRedEffectType_VA) = 0xFB2A0u;
	GameObjectType_state_machine(HitSpotRedEffectType_VA) = 0x10BD30u;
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
	uint32_t eax = 0;

	eax = ZenCruiserTurret1MuzzleEffectRecord_VA;
	return eax;
}

/* The ZenCruiserTurret1MuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurret1MuzzleEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenCruiserTurret1MuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FB423u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + ZenCruiserTurret1MuzzleEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The ZenCruiserTurret1MuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurret1MuzzleEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = ZenCruiserTurret1MuzzleEffectFXZenturretmuzzle01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FB450u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FB4C4u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + ZenCruiserTurret1MuzzleEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(ZenCruiserTurret1MuzzleEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(ZenCruiserTurret1MuzzleEffectRecord_VA) = ZenCruiserTurret1MuzzleEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FB4E9u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenCruiserTurret1MuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FB502u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(ZenCruiserTurret1MuzzleEffectType_VA) = 0xFB440u;
	GameObjectType_shutdown(ZenCruiserTurret1MuzzleEffectType_VA) = 0xFB410u;
	GameObjectType_state_machine(ZenCruiserTurret1MuzzleEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = ZenDestroidMuzzleEffectRecord_VA;
	return eax;
}

/* The ZenDestroidMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenDestroidMuzzleEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenDestroidMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FB5B3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + ZenDestroidMuzzleEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The ZenDestroidMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenDestroidMuzzleEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FxZenDestriodMuzzleText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FB5E0u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FB654u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + ZenDestroidMuzzleEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(ZenDestroidMuzzleEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(ZenDestroidMuzzleEffectRecord_VA) = ZenDestroidMuzzleEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FB679u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenDestroidMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FB692u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(ZenDestroidMuzzleEffectType_VA) = 0xFB5D0u;
	GameObjectType_shutdown(ZenDestroidMuzzleEffectType_VA) = 0xFB5A0u;
	GameObjectType_state_machine(ZenDestroidMuzzleEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = CyclopsTurretMuzzleEffectRecord_VA;
	return eax;
}

/* The CyclopsTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CyclopsTurretMuzzleEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + CyclopsTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FB743u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + CyclopsTurretMuzzleEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The CyclopsTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsTurretMuzzleEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FxCyclopsturretmuzzleText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FB770u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FB7E4u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + CyclopsTurretMuzzleEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(CyclopsTurretMuzzleEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(CyclopsTurretMuzzleEffectRecord_VA) = CyclopsTurretMuzzleEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FB809u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + CyclopsTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FB822u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(CyclopsTurretMuzzleEffectType_VA) = 0xFB760u;
	GameObjectType_shutdown(CyclopsTurretMuzzleEffectType_VA) = 0xFB730u;
	GameObjectType_state_machine(CyclopsTurretMuzzleEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = RDFTurretMuzzleEffectRecord_VA;
	return eax;
}

/* The RDFTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t RDFTurretMuzzleEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + RDFTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FB8D3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + RDFTurretMuzzleEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The RDFTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFTurretMuzzleEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FxRdfturretmuzzleText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FB900u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FB974u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + RDFTurretMuzzleEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(RDFTurretMuzzleEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(RDFTurretMuzzleEffectRecord_VA) = RDFTurretMuzzleEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FB999u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + RDFTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FB9B2u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(RDFTurretMuzzleEffectType_VA) = 0xFB8F0u;
	GameObjectType_shutdown(RDFTurretMuzzleEffectType_VA) = 0xFB8C0u;
	GameObjectType_state_machine(RDFTurretMuzzleEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = MPASniperEffectRecord_VA;
	return eax;
}

/* The MPASniperEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MPASniperEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + MPASniperEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FBA63u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + MPASniperEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The MPASniperEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MPASniperEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FxMpaSniperText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FBA90u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FBB04u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + MPASniperEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(MPASniperEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(MPASniperEffectRecord_VA) = MPASniperEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FBB29u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + MPASniperEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FBB42u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(MPASniperEffectType_VA) = 0xFBA80u;
	GameObjectType_shutdown(MPASniperEffectType_VA) = 0xFBA50u;
	GameObjectType_state_machine(MPASniperEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = FPAMuzzleFlashEffectRecord_VA;
	return eax;
}

/* The FPAMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPAMuzzleFlashEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + FPAMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FBBF3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + FPAMuzzleFlashEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The FPAMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAMuzzleFlashEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXFpaMuzzleFlashText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FBC20u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FBC94u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + FPAMuzzleFlashEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(FPAMuzzleFlashEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(FPAMuzzleFlashEffectRecord_VA) = FPAMuzzleFlashEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FBCB9u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + FPAMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FBCD2u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(FPAMuzzleFlashEffectType_VA) = 0xFBC10u;
	GameObjectType_shutdown(FPAMuzzleFlashEffectType_VA) = 0xFBBE0u;
	GameObjectType_state_machine(FPAMuzzleFlashEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = SpartanCannonEffectRecord_VA;
	return eax;
}

/* The SpartanCannonEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SpartanCannonEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + SpartanCannonEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FBD83u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + SpartanCannonEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The SpartanCannonEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SpartanCannonEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXSpartanCannonText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FBDB0u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FBE24u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + SpartanCannonEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(SpartanCannonEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(SpartanCannonEffectRecord_VA) = SpartanCannonEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FBE49u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + SpartanCannonEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FBE62u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(SpartanCannonEffectType_VA) = 0xFBDA0u;
	GameObjectType_shutdown(SpartanCannonEffectType_VA) = 0xFBD70u;
	GameObjectType_state_machine(SpartanCannonEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = MakkArmLaserEffectRecord_VA;
	return eax;
}

/* The MakkArmLaserEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MakkArmLaserEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + MakkArmLaserEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FBF13u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + MakkArmLaserEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The MakkArmLaserEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MakkArmLaserEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXMakkArmLaserText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FBF40u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FBFB4u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + MakkArmLaserEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(MakkArmLaserEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(MakkArmLaserEffectRecord_VA) = MakkArmLaserEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FBFD9u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + MakkArmLaserEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FBFF2u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(MakkArmLaserEffectType_VA) = 0xFBF30u;
	GameObjectType_shutdown(MakkArmLaserEffectType_VA) = 0xFBF00u;
	GameObjectType_state_machine(MakkArmLaserEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = MakkCannonEffectRecord_VA;
	return eax;
}

/* The MakkCannonEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MakkCannonEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + MakkCannonEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FC0A3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + MakkCannonEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The MakkCannonEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MakkCannonEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXMakkCannonText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC0D0u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FC144u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + MakkCannonEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(MakkCannonEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(MakkCannonEffectRecord_VA) = MakkCannonEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FC169u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + MakkCannonEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FC182u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(MakkCannonEffectType_VA) = 0xFC0C0u;
	GameObjectType_shutdown(MakkCannonEffectType_VA) = 0xFC090u;
	GameObjectType_state_machine(MakkCannonEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = ZenCruiserTurretMuzzleEffectRecord_VA;
	return eax;
}

/* The ZenCruiserTurretMuzzleEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurretMuzzleEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenCruiserTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FC233u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + ZenCruiserTurretMuzzleEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The ZenCruiserTurretMuzzleEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurretMuzzleEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = ZenCruiserTurretMuzzleEffectFXZenturretmuzzle01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC260u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FC2D4u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + ZenCruiserTurretMuzzleEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(ZenCruiserTurretMuzzleEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(ZenCruiserTurretMuzzleEffectRecord_VA) = ZenCruiserTurretMuzzleEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FC2F9u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + ZenCruiserTurretMuzzleEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FC312u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(ZenCruiserTurretMuzzleEffectType_VA) = 0xFC250u;
	GameObjectType_shutdown(ZenCruiserTurretMuzzleEffectType_VA) = 0xFC220u;
	GameObjectType_state_machine(ZenCruiserTurretMuzzleEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = MuzzleFlashBlueEffectRecord_VA;
	return eax;
}

/* The MuzzleFlashBlueEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MuzzleFlashBlueEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + MuzzleFlashBlueEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FC3C3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + MuzzleFlashBlueEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The MuzzleFlashBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MuzzleFlashBlueEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXMuzzleFlashBlue01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC3F0u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FC464u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + MuzzleFlashBlueEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(MuzzleFlashBlueEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(MuzzleFlashBlueEffectRecord_VA) = MuzzleFlashBlueEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FC489u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + MuzzleFlashBlueEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FC4A2u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(MuzzleFlashBlueEffectType_VA) = 0xFC3E0u;
	GameObjectType_shutdown(MuzzleFlashBlueEffectType_VA) = 0xFC3B0u;
	GameObjectType_state_machine(MuzzleFlashBlueEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = RDFDestroidMuzzleFlashEffectRecord_VA;
	return eax;
}

/* The RDFDestroidMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t RDFDestroidMuzzleFlashEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + RDFDestroidMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FC553u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + RDFDestroidMuzzleFlashEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The RDFDestroidMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFDestroidMuzzleFlashEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FxRdfDestriodMFlashText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC580u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FC5F4u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + RDFDestroidMuzzleFlashEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(RDFDestroidMuzzleFlashEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(RDFDestroidMuzzleFlashEffectRecord_VA) = RDFDestroidMuzzleFlashEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FC619u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + RDFDestroidMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FC632u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(RDFDestroidMuzzleFlashEffectType_VA) = 0xFC570u;
	GameObjectType_shutdown(RDFDestroidMuzzleFlashEffectType_VA) = 0xFC540u;
	GameObjectType_state_machine(RDFDestroidMuzzleFlashEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0;

	eax = VeritechMuzzleFlashEffectRecord_VA;
	return eax;
}

/* The VeritechMuzzleFlashEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t VeritechMuzzleFlashEffect_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + VeritechMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000FC6E3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi + VeritechMuzzleFlashEffectRecord_VA) = 0u;
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
}

/* The VeritechMuzzleFlashEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t VeritechMuzzleFlashEffect_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, type = 0;

	name = FXVeritechMuzzleFlash00Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC710u, 2, type, name);
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	edi = MEM32(ebx + 0x104u);
	if ((int32_t)edi >= 5)
		edi = 5u;
	esi = 0u;
	if (edi != 0u)
	{
		do
		{
			handle = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
			x86_call(vcObjectAddRef_entry, 0x000FC784u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi * 4u + VeritechMuzzleFlashEffectRecord_VA) = eax;
			esi++;
		} while (esi < edi);
	}
	handle = ebp;
	MuzzleFlashRecord_count(VeritechMuzzleFlashEffectRecord_VA) = edi;
	MuzzleFlashRecord_life(VeritechMuzzleFlashEffectRecord_VA) = VeritechMuzzleFlashEffectLife_VA;
	x86_call(vcObjectRelease_entry, 0x000FC7A9u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		eax = MEM32(esi + VeritechMuzzleFlashEffectRecord_VA);
		if (eax != 0u)
		{
			flags = 0x16u;
			handle = eax;
			eax = x86_call(vcSceneObjectSetFlags_entry, 0x000FC7C2u, 2, handle, flags);
		}
		esi += 4u;
	} while (esi < 0x14u);
	return eax;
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
	GameObjectType_startup(VeritechMuzzleFlashEffectType_VA) = 0xFC700u;
	GameObjectType_shutdown(VeritechMuzzleFlashEffectType_VA) = 0xFC6D0u;
	GameObjectType_state_machine(VeritechMuzzleFlashEffectType_VA) = 0x10C020u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CatsEyeThrustEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FC85Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CatsEyeThrustEffectScene = 0u;
	return eax;
}

/* Returns the address 0x22632C, where CatsEyeThrustEffect keeps the scene object it clones from;
   CatsEyeThrustEffect_Startup fills it and CatsEyeThrustEffect_Shutdown releases it. */
uint32_t CatsEyeThrustEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = CatsEyeThrustEffectScene_VA;
	return eax;
}

/* The CatsEyeThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CatsEyeThrustEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxCatseyeThrustText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC88Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	CatsEyeThrustEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FC904u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FC904u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = CatsEyeThrustEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FC904u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the CatsEyeThrustEffect type (Effect 38), its asset fx_catseye_thrust: fills its
   GameObjectType and stores it in its family. */
void CatsEyeThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(CatsEyeThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(CatsEyeThrustEffectType_VA) = 0xFC880u;
	GameObjectType_shutdown(CatsEyeThrustEffectType_VA) = 0xFC850u;
	GameObjectType_state_machine(CatsEyeThrustEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ZenMPALegThrustEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FC98Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ZenMPALegThrustEffectScene = 0u;
	return eax;
}

/* Returns the address 0x226374, where ZenMPALegThrustEffect keeps the scene object it clones from;
   ZenMPALegThrustEffect_Startup fills it and ZenMPALegThrustEffect_Shutdown releases it. */
uint32_t ZenMPALegThrustEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ZenMPALegThrustEffectScene_VA;
	return eax;
}

/* The ZenMPALegThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenMPALegThrustEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxZenMpaLegthrust01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FC9BEu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ZenMPALegThrustEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCA34u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCA34u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ZenMPALegThrustEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCA34u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ZenMPALegThrustEffect type (Effect 37), its asset fx_zen_mpa_legthrust01: fills its
   GameObjectType and stores it in its family. */
void ZenMPALegThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenMPALegThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenMPALegThrustEffectType_VA) = 0xFC9B0u;
	GameObjectType_shutdown(ZenMPALegThrustEffectType_VA) = 0xFC980u;
	GameObjectType_state_machine(ZenMPALegThrustEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ZenMPABackThrustEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FCABBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ZenMPABackThrustEffectScene = 0u;
	return eax;
}

/* Returns the address 0x2263BC, where ZenMPABackThrustEffect keeps the scene object it clones from;
   ZenMPABackThrustEffect_Startup fills it and ZenMPABackThrustEffect_Shutdown releases it. */
uint32_t ZenMPABackThrustEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ZenMPABackThrustEffectScene_VA;
	return eax;
}

/* The ZenMPABackThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenMPABackThrustEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxZenMpaBackthrust01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FCAEEu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ZenMPABackThrustEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCB64u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCB64u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ZenMPABackThrustEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCB64u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ZenMPABackThrustEffect type (Effect 36), its asset fx_zen_mpa_backthrust01: fills its
   GameObjectType and stores it in its family. */
void ZenMPABackThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenMPABackThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenMPABackThrustEffectType_VA) = 0xFCAE0u;
	GameObjectType_shutdown(ZenMPABackThrustEffectType_VA) = 0xFCAB0u;
	GameObjectType_state_machine(ZenMPABackThrustEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = FPAThrustersEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FCBEBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	FPAThrustersEffectScene = 0u;
	return eax;
}

/* Returns the address 0x226404, where FPAThrustersEffect keeps the scene object it clones from;
   FPAThrustersEffect_Startup fills it and FPAThrustersEffect_Shutdown releases it. */
uint32_t FPAThrustersEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = FPAThrustersEffectScene_VA;
	return eax;
}

/* The FPAThrustersEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAThrustersEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxFpaThrusters02Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FCC1Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	FPAThrustersEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCC94u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCC94u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = FPAThrustersEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCC94u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the FPAThrustersEffect type (Effect 35), its asset fx_fpa_thrusters02: fills its
   GameObjectType and stores it in its family. */
void FPAThrustersEffect_Register(uint32_t family)
{
	GameObjectType_size(FPAThrustersEffectType_VA) = 0x70u;
	GameObjectType_startup(FPAThrustersEffectType_VA) = 0xFCC10u;
	GameObjectType_shutdown(FPAThrustersEffectType_VA) = 0xFCBE0u;
	GameObjectType_state_machine(FPAThrustersEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = CyclopsThrustEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FCD1Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	CyclopsThrustEffectScene = 0u;
	return eax;
}

/* Returns the address 0x22644C, where CyclopsThrustEffect keeps the scene object it clones from;
   CyclopsThrustEffect_Startup fills it and CyclopsThrustEffect_Shutdown releases it. */
uint32_t CyclopsThrustEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = CyclopsThrustEffectScene_VA;
	return eax;
}

/* The CyclopsThrustEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsThrustEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxCyclopsThrustText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FCD4Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	CyclopsThrustEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCDC4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCDC4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = CyclopsThrustEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCDC4u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the CyclopsThrustEffect type (Effect 34), its asset fx_cyclops_thrust: fills its
   GameObjectType and stores it in its family. */
void CyclopsThrustEffect_Register(uint32_t family)
{
	GameObjectType_size(CyclopsThrustEffectType_VA) = 0x70u;
	GameObjectType_startup(CyclopsThrustEffectType_VA) = 0xFCD40u;
	GameObjectType_shutdown(CyclopsThrustEffectType_VA) = 0xFCD10u;
	GameObjectType_state_machine(CyclopsThrustEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ZenShuttleNewEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FCE4Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ZenShuttleNewEffectScene = 0u;
	return eax;
}

/* Returns the address 0x226494, where ZenShuttleNewEffect keeps the scene object it clones from;
   ZenShuttleNewEffect_Startup fills it and ZenShuttleNewEffect_Shutdown releases it. */
uint32_t ZenShuttleNewEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ZenShuttleNewEffectScene_VA;
	return eax;
}

/* The ZenShuttleNewEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenShuttleNewEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FXZenShuttleNewText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FCE7Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ZenShuttleNewEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCEF4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCEF4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ZenShuttleNewEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FCEF4u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ZenShuttleNewEffect type (Effect 33), its asset FX_zen_shuttle_new: fills its
   GameObjectType and stores it in its family. */
void ZenShuttleNewEffect_Register(uint32_t family)
{
	GameObjectType_size(ZenShuttleNewEffectType_VA) = 0x70u;
	GameObjectType_startup(ZenShuttleNewEffectType_VA) = 0xFCE70u;
	GameObjectType_shutdown(ZenShuttleNewEffectType_VA) = 0xFCE40u;
	GameObjectType_state_machine(ZenShuttleNewEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ThrustRed01BigEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FCF7Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ThrustRed01BigEffectScene = 0u;
	return eax;
}

/* Returns the address 0x2264DC, where ThrustRed01BigEffect keeps the scene object it clones from;
   ThrustRed01BigEffect_Startup fills it and ThrustRed01BigEffect_Shutdown releases it. */
uint32_t ThrustRed01BigEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ThrustRed01BigEffectScene_VA;
	return eax;
}

/* The ThrustRed01BigEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustRed01BigEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxThrustRed01BigText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FCFAEu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ThrustRed01BigEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD024u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD024u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ThrustRed01BigEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD024u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ThrustRed01BigEffect type (Effect 32), its asset fx_thrust_red01_big: fills its
   GameObjectType and stores it in its family. */
void ThrustRed01BigEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustRed01BigEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustRed01BigEffectType_VA) = 0xFCFA0u;
	GameObjectType_shutdown(ThrustRed01BigEffectType_VA) = 0xFCF70u;
	GameObjectType_state_machine(ThrustRed01BigEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ThrustRed01EffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD0ABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ThrustRed01EffectScene = 0u;
	return eax;
}

/* Returns the address 0x226524, where ThrustRed01Effect keeps the scene object it clones from;
   ThrustRed01Effect_Startup fills it and ThrustRed01Effect_Shutdown releases it. */
uint32_t ThrustRed01EffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ThrustRed01EffectScene_VA;
	return eax;
}

/* The ThrustRed01Effect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustRed01Effect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FxThrustRed01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FD0DEu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ThrustRed01EffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD154u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD154u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ThrustRed01EffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD154u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ThrustRed01Effect type (Effect 31), its asset fx_thrust_red01: fills its GameObjectType
   and stores it in its family. */
void ThrustRed01Effect_Register(uint32_t family)
{
	GameObjectType_size(ThrustRed01EffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustRed01EffectType_VA) = 0xFD0D0u;
	GameObjectType_shutdown(ThrustRed01EffectType_VA) = 0xFD0A0u;
	GameObjectType_state_machine(ThrustRed01EffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = PlayerThrustBlueEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD1DBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	PlayerThrustBlueEffectScene = 0u;
	return eax;
}

/* Hands out where PlayerThrustBlueEffect keeps the scene its effects clone
   (PlayerThrustBlueEffectScene). */
uint32_t PlayerThrustBlueEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = PlayerThrustBlueEffectScene_VA;
	return eax;
}

/* The PlayerThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PlayerThrustBlueEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = PlayerThrustBlueEffectFXThrustBlueAnimText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FD20Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	PlayerThrustBlueEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD284u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD284u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = PlayerThrustBlueEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD284u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the PlayerThrustBlueEffect type (Effect 30), its asset FX_thrust_blue_anim: the one
   VeritechVictoryDanceStart makes: fills its GameObjectType and stores it in its family. */
void PlayerThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(PlayerThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(PlayerThrustBlueEffectType_VA) = 0xFD200u;
	GameObjectType_shutdown(PlayerThrustBlueEffectType_VA) = 0xFD1D0u;
	GameObjectType_state_machine(PlayerThrustBlueEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ThrustBPBlueEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD30Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ThrustBPBlueEffectScene = 0u;
	return eax;
}

/* Returns the address 0x2265B4, where ThrustBPBlueEffect keeps the scene object it clones from;
   ThrustBPBlueEffect_Startup fills it and ThrustBPBlueEffect_Shutdown releases it. */
uint32_t ThrustBPBlueEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ThrustBPBlueEffectScene_VA;
	return eax;
}

/* The ThrustBPBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustBPBlueEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = FXThrustBpblueAnim01Text_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FD33Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ThrustBPBlueEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD3B4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD3B4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ThrustBPBlueEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD3B4u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ThrustBPBlueEffect type (Effect 29), its asset FX_thrust_bpblue_anim01: fills its
   GameObjectType and stores it in its family. */
void ThrustBPBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustBPBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustBPBlueEffectType_VA) = 0xFD330u;
	GameObjectType_shutdown(ThrustBPBlueEffectType_VA) = 0xFD300u;
	GameObjectType_state_machine(ThrustBPBlueEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = GuardianThrustBlueEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD43Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	GuardianThrustBlueEffectScene = 0u;
	return eax;
}

/* Hands out where GuardianThrustBlueEffect keeps the scene its effects clone
   (GuardianThrustBlueEffectScene). */
uint32_t GuardianThrustBlueEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = GuardianThrustBlueEffectScene_VA;
	return eax;
}

/* The GuardianThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GuardianThrustBlueEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = GuardianThrustBlueEffectFXThrustBlueAnimText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FD46Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	GuardianThrustBlueEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD4E4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD4E4u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = GuardianThrustBlueEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD4E4u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the GuardianThrustBlueEffect type (Effect 28), its asset FX_thrust_blue_anim: the two a
   veritech makes at its exhaust nodes as a guardian (VeritechEnterGuardian; the menu's veritech in that
   mode, VeritechRemakeThrusts); the same code and data as ThrustBlueEffect (the fighter's) and
   PlayerThrustBlueEffect (the battloid's): fills its GameObjectType and stores it in its family. */
void GuardianThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(GuardianThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(GuardianThrustBlueEffectType_VA) = 0xFD460u;
	GameObjectType_shutdown(GuardianThrustBlueEffectType_VA) = 0xFD430u;
	GameObjectType_state_machine(GuardianThrustBlueEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ThrustBlueEffectScene;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD56Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ThrustBlueEffectScene = 0u;
	return eax;
}

/* Hands out where ThrustBlueEffect keeps the scene its effects clone (ThrustBlueEffectScene). */
uint32_t ThrustBlueEffectSceneGet(void)
{
	uint32_t eax = 0;

	eax = ThrustBlueEffectScene_VA;
	return eax;
}

/* The ThrustBlueEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ThrustBlueEffect_Startup(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, name = 0, type = 0;

	name = ThrustBlueEffectFXThrustBlueAnimText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000FD59Eu, 2, type, name);
	ecx = vcObjectCacheHandle;
	ThrustBlueEffectScene = eax;
	if (eax == ecx)
	{
		edi = vcObjectCacheData;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD614u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		eax = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				flags = 0x10016u;
				handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
				ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD614u, 2, handle, flags);
				eax = MEM32(edi + 0x104u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		return eax;
	}
	ecx = ThrustBlueEffectScene;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	eax = MEM32(edi + 0x104u);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			flags = 0x10016u;
			handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
			ignored = x86_call(vcSceneObjectSetFlags_entry, 0x000FD614u, 2, handle, flags);
			eax = MEM32(edi + 0x104u);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	return eax;
}

/* Registers the ThrustBlueEffect type (Effect 27), its asset FX_thrust_blue_anim: the two an object
   makes at its attachment nodes (ArmourPackWeaponCreateThrusts), VF1AXFighter's and VF1SXFighter's
   exhausts: fills its GameObjectType and stores it in its family. */
void ThrustBlueEffect_Register(uint32_t family)
{
	GameObjectType_size(ThrustBlueEffectType_VA) = 0x70u;
	GameObjectType_startup(ThrustBlueEffectType_VA) = 0xFD590u;
	GameObjectType_shutdown(ThrustBlueEffectType_VA) = 0xFD560u;
	GameObjectType_state_machine(ThrustBlueEffectType_VA) = 0xEF220u;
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
	uint32_t eax = 0;

	eax = MotionTrailEffectRecord_VA;
	return eax;
}

/* The MotionTrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MotionTrailEffect_Startup(void)
{
	uint32_t eax = 0, name = 0, type = 0;

	name = FxMotionTrailText_VA;
	type = 2u;
	eax = x86_call(vcObjectGet_entry, 0x000FD69Cu, 2, type, name);
	TrailRecord_scene(MotionTrailEffectRecord_VA) = eax;
	return eax;
}

/* The MotionTrailEffect type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MotionTrailEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = TrailRecord_scene(MotionTrailEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD6BBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	TrailRecord_scene(MotionTrailEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the MotionTrailEffect type (Effect 26), its asset fx_motion_trail: fills its GameObjectType
   and stores it in its family. */
void MotionTrailEffect_Register(uint32_t family)
{
	GameObjectType_size(MotionTrailEffectType_VA) = 0x60u;
	GameObjectType_startup(MotionTrailEffectType_VA) = 0xFD690u;
	GameObjectType_shutdown(MotionTrailEffectType_VA) = 0xFD6B0u;
	GameObjectType_state_machine(MotionTrailEffectType_VA) = 0x10C340u;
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
	uint32_t eax = 0;

	eax = HeavyMissileContrailEffectRecord_VA;
	return eax;
}

/* The HeavyMissileContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HeavyMissileContrailEffect_Startup(void)
{
	uint32_t eax = 0, name = 0, type = 0;

	name = HeavyMissileContrailEffectFXMissileContrailAnimText_VA;
	type = 2u;
	eax = x86_call(vcObjectGet_entry, 0x000FD7ACu, 2, type, name);
	TrailRecord_scene(HeavyMissileContrailEffectRecord_VA) = eax;
	return eax;
}

/* The HeavyMissileContrailEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t HeavyMissileContrailEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = TrailRecord_scene(HeavyMissileContrailEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD7CBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	TrailRecord_scene(HeavyMissileContrailEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the HeavyMissileContrailEffect type (Effect 23), its asset FX_Missile_contrail_anim:
   RDFHeavyMissile's, PlayerRDFHeavyMissile's and ZenHeavyMissile's: fills its GameObjectType and stores
   it in its family. */
void HeavyMissileContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(HeavyMissileContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(HeavyMissileContrailEffectType_VA) = 0xFD7A0u;
	GameObjectType_shutdown(HeavyMissileContrailEffectType_VA) = 0xFD7C0u;
	GameObjectType_state_machine(HeavyMissileContrailEffectType_VA) = 0x10C340u;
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
	uint32_t eax = 0;

	eax = LightMissileContrailEffectRecord_VA;
	return eax;
}

/* The LightMissileContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t LightMissileContrailEffect_Startup(void)
{
	uint32_t eax = 0, name = 0, type = 0;

	name = LightMissileContrailEffectFXMissileContrailAnimText_VA;
	type = 2u;
	eax = x86_call(vcObjectGet_entry, 0x000FD8BCu, 2, type, name);
	TrailRecord_scene(LightMissileContrailEffectRecord_VA) = eax;
	return eax;
}

/* The LightMissileContrailEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t LightMissileContrailEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = TrailRecord_scene(LightMissileContrailEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD8DBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	TrailRecord_scene(LightMissileContrailEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the LightMissileContrailEffect type (Effect 25), its asset FX_Missile_contrail_anim: the
   light missiles' (RDF, the player's, Zen, FPA, PodOfficerSled): fills its GameObjectType and stores it
   in its family. */
void LightMissileContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(LightMissileContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(LightMissileContrailEffectType_VA) = 0xFD8B0u;
	GameObjectType_shutdown(LightMissileContrailEffectType_VA) = 0xFD8D0u;
	GameObjectType_state_machine(LightMissileContrailEffectType_VA) = 0x10C340u;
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
	uint32_t eax = 0;

	eax = FighterContrailEffectRecord_VA;
	return eax;
}

/* The FighterContrailEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FighterContrailEffect_Startup(void)
{
	uint32_t eax = 0, name = 0, type = 0;

	name = FighterContrailEffectFXMissileContrailAnimText_VA;
	type = 2u;
	eax = x86_call(vcObjectGet_entry, 0x000FD9CCu, 2, type, name);
	TrailRecord_scene(FighterContrailEffectRecord_VA) = eax;
	return eax;
}

/* The FighterContrailEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FighterContrailEffect_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = TrailRecord_scene(FighterContrailEffectRecord_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000FD9EBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	TrailRecord_scene(FighterContrailEffectRecord_VA) = 0u;
	return eax;
}

/* Registers the FighterContrailEffect type (Effect 24), its asset FX_Missile_contrail_anim:
   VF1AXFighter's and VF1SXFighter's: fills its GameObjectType and stores it in its family. */
void FighterContrailEffect_Register(uint32_t family)
{
	GameObjectType_size(FighterContrailEffectType_VA) = 0x60u;
	GameObjectType_startup(FighterContrailEffectType_VA) = 0xFD9C0u;
	GameObjectType_shutdown(FighterContrailEffectType_VA) = 0xFD9E0u;
	GameObjectType_state_machine(FighterContrailEffectType_VA) = 0x10C340u;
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
	uint32_t eax = 0;

	eax = CrateExplosionBlastEffectRecord_VA;
	return eax;
}

/* The CrateExplosionBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CrateExplosionBlastEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	range_max = BlastConstants_explosion4_max_BITS(CrateExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(CrateExplosionBlastEffectConstants_VA);
	snd_name = CrateExplosionBlastEffectConstants_VA;
	count = 4u;
	list = BlastRecord_explosion4_sounds_VA(CrateExplosionBlastEffectRecord_VA);
	BlastRecord_effect(CrateExplosionBlastEffectRecord_VA) = 0x3Fu;
	BlastRecord_smoke_puffs(CrateExplosionBlastEffectRecord_VA) = 2u;
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	range_max = BlastConstants_explosion13_max_BITS(CrateExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion13_min_BITS(CrateExplosionBlastEffectConstants_VA);
	snd_name = BlastConstants_explosion13_name_VA(CrateExplosionBlastEffectConstants_VA);
	count = 4u;
	list = BlastRecord_explosion13_sounds_VA(CrateExplosionBlastEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	type = 6u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x3Fu;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The CrateExplosionBlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t CrateExplosionBlastEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	list = BlastRecord_explosion4_sounds_VA(CrateExplosionBlastEffectRecord_VA);
	vcObjectListRelease(list);
	list = BlastRecord_explosion13_sounds_VA(CrateExplosionBlastEffectRecord_VA);
	vcObjectListRelease(list);
	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x3Fu;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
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
	GameObjectType_startup(CrateExplosionBlastEffectType_VA) = 0xFDAD0u;
	GameObjectType_shutdown(CrateExplosionBlastEffectType_VA) = 0xFDB40u;
	GameObjectType_state_machine(CrateExplosionBlastEffectType_VA) = 0x10C5E0u;
	GameObjectFamily_types(family)[4] = CrateExplosionBlastEffectType_VA;
}

/* Hands BlastEffectSetRecord the CyclopsExplosionBlastEffect's BlastRecord: the explosion it makes, its
   smoke puffs and its two lists of sounds. */
uint32_t CyclopsExplosionBlastEffectRecordGet(void)
{
	uint32_t eax = 0;

	eax = CyclopsExplosionBlastEffectRecord_VA;
	return eax;
}

/* The CyclopsExplosionBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CyclopsExplosionBlastEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	range_max = BlastConstants_explosion4_max_BITS(CyclopsExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(CyclopsExplosionBlastEffectConstants_VA);
	snd_name = CyclopsExplosionBlastEffectConstants_VA;
	count = 4u;
	list = BlastRecord_explosion4_sounds_VA(CyclopsExplosionBlastEffectRecord_VA);
	BlastRecord_effect(CyclopsExplosionBlastEffectRecord_VA) = 0x3Eu;
	BlastRecord_smoke_puffs(CyclopsExplosionBlastEffectRecord_VA) = 8u;
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	range_max = BlastConstants_explosion13_max_BITS(CyclopsExplosionBlastEffectConstants_VA);
	range_min = BlastConstants_explosion13_min_BITS(CyclopsExplosionBlastEffectConstants_VA);
	snd_name = BlastConstants_explosion13_name_VA(CyclopsExplosionBlastEffectConstants_VA);
	count = 4u;
	list = BlastRecord_explosion13_sounds_VA(CyclopsExplosionBlastEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	type = 6u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x3Eu;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The CyclopsExplosionBlastEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t CyclopsExplosionBlastEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	list = BlastRecord_explosion4_sounds_VA(CyclopsExplosionBlastEffectRecord_VA);
	vcObjectListRelease(list);
	list = BlastRecord_explosion13_sounds_VA(CyclopsExplosionBlastEffectRecord_VA);
	vcObjectListRelease(list);
	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x3Eu;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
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
	GameObjectType_startup(CyclopsExplosionBlastEffectType_VA) = 0xFDBD0u;
	GameObjectType_shutdown(CyclopsExplosionBlastEffectType_VA) = 0xFDC40u;
	GameObjectType_state_machine(CyclopsExplosionBlastEffectType_VA) = 0x10C5E0u;
	GameObjectFamily_types(family)[3] = CyclopsExplosionBlastEffectType_VA;
}

/* Returns the address 0x226A10 of the record Explosion01LargeBlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01LargeBlastEffectRecordGet(void)
{
	uint32_t eax = 0;

	eax = Explosion01LargeBlastEffectRecord_VA;
	return eax;
}

/* The Explosion01LargeBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01LargeBlastEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01LargeBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01LargeBlastEffectConstants_VA);
	snd_name = Explosion01LargeBlastEffectConstants_VA;
	count = 4u;
	list = BlastRecord_explosion4_sounds_VA(Explosion01LargeBlastEffectRecord_VA);
	BlastRecord_effect(Explosion01LargeBlastEffectRecord_VA) = 0x3Du;
	BlastRecord_smoke_puffs(Explosion01LargeBlastEffectRecord_VA) = 6u;
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	range_max = BlastConstants_explosion13_max_BITS(Explosion01LargeBlastEffectConstants_VA);
	range_min = BlastConstants_explosion13_min_BITS(Explosion01LargeBlastEffectConstants_VA);
	snd_name = BlastConstants_explosion13_name_VA(Explosion01LargeBlastEffectConstants_VA);
	count = 4u;
	list = BlastRecord_explosion13_sounds_VA(Explosion01LargeBlastEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	type = 6u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x3Du;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The Explosion01LargeBlastEffect type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t Explosion01LargeBlastEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	list = BlastRecord_explosion4_sounds_VA(Explosion01LargeBlastEffectRecord_VA);
	vcObjectListRelease(list);
	list = BlastRecord_explosion13_sounds_VA(Explosion01LargeBlastEffectRecord_VA);
	vcObjectListRelease(list);
	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x3Du;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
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
	GameObjectType_startup(Explosion01LargeBlastEffectType_VA) = 0xFDCD0u;
	GameObjectType_shutdown(Explosion01LargeBlastEffectType_VA) = 0xFDD40u;
	GameObjectType_state_machine(Explosion01LargeBlastEffectType_VA) = 0x10C5E0u;
	GameObjectFamily_types(family)[2] = Explosion01LargeBlastEffectType_VA;
}

/* Returns the address 0x226AF0 of the record Explosion01MedBlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01MedBlastEffectRecordGet(void)
{
	uint32_t eax = 0;

	eax = Explosion01MedBlastEffectRecord_VA;
	return eax;
}

/* The Explosion01MedBlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01MedBlastEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01MedBlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01MedBlastEffectConstants_VA);
	snd_name = Explosion01MedBlastEffectConstants_VA;
	count = 4u;
	list = BlastRecord_explosion4_sounds_VA(Explosion01MedBlastEffectRecord_VA);
	BlastRecord_effect(Explosion01MedBlastEffectRecord_VA) = 0x3Cu;
	BlastRecord_smoke_puffs(Explosion01MedBlastEffectRecord_VA) = 4u;
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	range_max = BlastConstants_explosion13_max_BITS(Explosion01MedBlastEffectConstants_VA);
	range_min = BlastConstants_explosion13_min_BITS(Explosion01MedBlastEffectConstants_VA);
	snd_name = BlastConstants_explosion13_name_VA(Explosion01MedBlastEffectConstants_VA);
	count = 4u;
	list = BlastRecord_explosion13_sounds_VA(Explosion01MedBlastEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	type = 6u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x3Cu;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The Explosion01MedBlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01MedBlastEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	list = BlastRecord_explosion4_sounds_VA(Explosion01MedBlastEffectRecord_VA);
	vcObjectListRelease(list);
	list = BlastRecord_explosion13_sounds_VA(Explosion01MedBlastEffectRecord_VA);
	vcObjectListRelease(list);
	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x3Cu;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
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
	GameObjectType_startup(Explosion01MedBlastEffectType_VA) = 0xFDDD0u;
	GameObjectType_shutdown(Explosion01MedBlastEffectType_VA) = 0xFDE40u;
	GameObjectType_state_machine(Explosion01MedBlastEffectType_VA) = 0x10C5E0u;
	GameObjectFamily_types(family)[1] = Explosion01MedBlastEffectType_VA;
}

/* Returns the address 0x226BD0 of the record Explosion01BlastEffect_Register fills and the effect's
   state machine reads its constants and scene from. */
uint32_t Explosion01BlastEffectRecordGet(void)
{
	uint32_t eax = 0;

	eax = Explosion01BlastEffectRecord_VA;
	return eax;
}

/* The Explosion01BlastEffect type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Explosion01BlastEffect_Startup(void)
{
	uint32_t count = 0, eax = 0, family = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, type = 0;

	range_max = BlastConstants_explosion4_max_BITS(Explosion01BlastEffectConstants_VA);
	range_min = BlastConstants_explosion4_min_BITS(Explosion01BlastEffectConstants_VA);
	snd_name = Explosion01BlastEffectConstants_VA;
	count = 4u;
	list = BlastRecord_explosion4_sounds_VA(Explosion01BlastEffectRecord_VA);
	BlastRecord_effect(Explosion01BlastEffectRecord_VA) = 0x3Bu;
	BlastRecord_smoke_puffs(Explosion01BlastEffectRecord_VA) = 2u;
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	range_max = BlastConstants_explosion13_max_BITS(Explosion01BlastEffectConstants_VA);
	range_min = BlastConstants_explosion13_min_BITS(Explosion01BlastEffectConstants_VA);
	snd_name = BlastConstants_explosion13_name_VA(Explosion01BlastEffectConstants_VA);
	count = 4u;
	list = BlastRecord_explosion13_sounds_VA(Explosion01BlastEffectRecord_VA);
	vcObjectListCreate(list, count, snd_name, range_min, range_max);
	type = 6u;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x3Bu;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* The Explosion01BlastEffect type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t Explosion01BlastEffect_Shutdown(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, list = 0, type = 0;

	list = BlastRecord_explosion4_sounds_VA(Explosion01BlastEffectRecord_VA);
	vcObjectListRelease(list);
	list = BlastRecord_explosion13_sounds_VA(Explosion01BlastEffectRecord_VA);
	vcObjectListRelease(list);
	type = 6u;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x3Bu;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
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
	GameObjectType_startup(Explosion01BlastEffectType_VA) = 0xFDED0u;
	GameObjectType_shutdown(Explosion01BlastEffectType_VA) = 0xFDF40u;
	GameObjectType_state_machine(Explosion01BlastEffectType_VA) = 0x10C5E0u;
	GameObjectFamily_types(family)[0] = Explosion01BlastEffectType_VA;
}

/* The update of a held sound effect on a parent: when its volume has moved from last_position, moves the
   sound there (ObjectSetPosition). */
uint32_t SceneObjectSyncCachedTransform(uint32_t object)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, object_2 = 0, object_handle = 0, position = 0, position_2 = 0, rotation = 0;
	double f0 = 0, t1 = 0;

	object_2 = object;
	g_esp = g_esp - 0x30u;
	position = g_esp;
	rotation = g_esp + 0xCu;
	handle = MEM32(object_2 + 0x60u);
	x86_call(vcSceneObjectGetTransform_entry, 0x0010A55Bu, 3, handle, rotation, position);
	eax = g_eax;
	ignored = g_ecx;
	if (FLOAT_AT(object_2 + 0x64u) == FLOAT_AT(g_esp) && FLOAT_AT(object_2 + 0x68u) == FLOAT_AT(g_esp + 4u))
	{
		f0 = FLOAT_AT(object_2 + 0x6Cu);
		t1 = FLOAT_AT(g_esp + 8u);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 != t1)
		{
			position_2 = g_esp;
			object_handle = MEM32(object_2 + 0x5Cu);
			ObjectSetPosition(object_handle, position_2);
			eax = MEM32(g_esp + 4u);
			ecx = MEM32(g_esp + 8u);
			MEM32(object_2 + 0x64u) = MEM32(g_esp);
			MEM32(object_2 + 0x68u) = eax;
			MEM32(object_2 + 0x6Cu) = ecx;
		}
		g_esp = g_esp + 0x30u;
		return eax;
	}
	position_2 = g_esp;
	object_handle = MEM32(object_2 + 0x5Cu);
	ObjectSetPosition(object_handle, position_2);
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 8u);
	MEM32(object_2 + 0x64u) = MEM32(g_esp);
	MEM32(object_2 + 0x68u) = eax;
	MEM32(object_2 + 0x6Cu) = ecx;
	g_esp = g_esp + 0x30u;
	return eax;
}

/* Starts a sound effect: puts its volume on the parent's node and plays the next of its type's sounds
   there. With a scale other than 0 the sound is held and follows the parent
   (SceneObjectSyncCachedTransform); with 0 it plays once and the effect destroys itself. */
void SceneObjectAttachToSceneObject(uint32_t esi, uint32_t edi, uint32_t entry, uint32_t entry_handle)
{
	uint32_t attachment = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, parent = 0, position = 0, position_2 = 0, position_3 = 0, rotation = 0, slot = 0, slot_2 = 0, sound_handle = 0, template = 0;
	uint32_t saved_entry_handle = 0, saved_entry = 0;

	g_esp = g_esp - 0x30u;
	saved_entry = entry;
	saved_entry_handle = entry_handle;
	if (FLOAT_AT(edi + 0x30u) == 0.0f)
		ebp = 0u;
	else
		ebp = 1u;
	if ((int32_t)MEM32(SceneAttachmentEffect_template(esi) + 0x40u) <= 0)
	{
		handle = entry_handle;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	template = SceneAttachmentEffect_template(esi);
	eax = vcObjectListGetNext(template);
	ebx = eax;
	eax = MEM32(edi + 0x4Cu);
	if (eax == 0u)
	{
		ecx = MEM32(edi + 4u);
		edx = MEM32(edi + 8u);
		MEM32(g_esp) = MEM32(edi);
		MEM32(g_esp + 4u) = ecx;
		MEM32(g_esp + 8u) = edx;
		if (ebp == 0u)
		{
			position_2 = g_esp;
			sound_handle = ebx;
			vcSoundPlayAtPoint(sound_handle, position_2);
			handle = saved_entry_handle;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			g_esp = g_esp + 0x30u;
			return;
		}
		position_2 = g_esp;
		sound_handle = ebx;
		vcSoundPlayAtPointHeld(sound_handle, position_2);
		SceneAttachmentEffect_quadtree_object(esi) = ebx;
		g_esp = g_esp + 0x30u;
		return;
	}
	ecx = MEM32(edi + 0x50u);
	if (ecx == 0xFFFFFFFFu)
	{
		position = g_esp;
		rotation = g_esp + 0xCu;
		handle = eax;
		x86_call(vcSceneObjectGetTransform_entry, 0x0010A66Au, 3, handle, rotation, position);
		ignored = g_eax;
		ignored_2 = g_ecx;
		position = g_esp;
		matrix_2 = g_esp + 0xCu;
		attachment = SceneAttachmentEffect_attachment(esi);
		SceneObjectSetTransform(attachment, matrix_2, position);
		slot = 0u;
		parent = MEM32(edi + 0x4Cu);
		attachment = SceneAttachmentEffect_attachment(esi);
		x86_call(vcSceneObjectAttach_entry, 0x0010A68Cu, 3, attachment, parent, slot);
	}
	else
	{
		position_3 = g_esp;
		matrix = g_esp + 0xCu;
		slot_2 = ecx;
		handle = eax;
		SceneObjectGetAttachedTransform(handle, slot_2, matrix, position_3, &ignored, &ignored_2);
		position = g_esp;
		matrix_2 = g_esp + 0xCu;
		attachment = SceneAttachmentEffect_attachment(esi);
		SceneObjectSetTransform(attachment, matrix_2, position);
		slot_2 = MEM32(edi + 0x50u);
		handle = MEM32(edi + 0x4Cu);
		eax = ObjectGetAttachPointBone(handle, slot_2);
		slot = eax;
		parent = MEM32(edi + 0x4Cu);
		attachment = SceneAttachmentEffect_attachment(esi);
		x86_call(vcSceneObjectAttach_entry, 0x0010A655u, 3, attachment, parent, slot);
	}
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 8u);
	SceneAttachmentEffect_last_position_BITS(esi)[0] = MEM32(g_esp);
	SceneAttachmentEffect_last_position_BITS(esi)[1] = eax;
	SceneAttachmentEffect_last_position_BITS(esi)[2] = ecx;
	if (ebp == 0u)
	{
		position_2 = g_esp;
		sound_handle = ebx;
		vcSoundPlayAtPoint(sound_handle, position_2);
		handle = saved_entry_handle;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x30u;
		return;
	}
	MEM32(saved_entry + 8u) = 0x10A540u;
	if (ebp == 0u)
	{
		position_2 = g_esp;
		sound_handle = ebx;
		vcSoundPlayAtPoint(sound_handle, position_2);
		handle = saved_entry_handle;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x30u;
		return;
	}
	position_2 = g_esp;
	sound_handle = ebx;
	vcSoundPlayAtPointHeld(sound_handle, position_2);
	SceneAttachmentEffect_quadtree_object(esi) = ebx;
	g_esp = g_esp + 0x30u;
}

/* Sets up a new sound effect: takes its type's list of sounds and makes the vcVolumeObject (box -1 to 1,
   the effect as its user) that stands for it in the scene. */
void SceneAttachmentCreate(uint32_t esi, uint32_t edi)
{
	uint32_t attachment = 0, bounds = 0, clear = 0, eax = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0, type = 0, user = 0;
	uint32_t t1 = 0, t2 = 0;

	t1 = ((int32_t)edi >> 11) & 0x7Fu;
	eax = t1 - 0x55u;
	g_esp = g_esp - 0x18u;
	if (t1 == 0x55u)
	{
		eax = SceneAttachmentGetTemplate();
		SceneAttachmentEffect_template(esi) = eax;
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			eax = SparksLoopEffectSoundsGet();
			SceneAttachmentEffect_template(esi) = eax;
		}
		else if (eax == 1u)
		{
			eax = SceneAttachmentGetType();
			SceneAttachmentEffect_template(esi) = eax;
		}
	}
	type = 0x1Au;
	x86_call(vcObjectCreate_entry, 0x0010A743u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	bounds = g_esp;
	handle = eax;
	SceneAttachmentEffect_attachment(esi) = eax;
	MEM32(g_esp) = 0xBF800000u;
	MEM32(g_esp + 4u) = 0xBF800000u;
	MEM32(g_esp + 8u) = 0xBF800000u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x14u) = 0x3F800000u;
	vcVolumeObjectSetHitBounds(handle, bounds);
	clear = 0u;
	set = 0x1F016u;
	attachment = SceneAttachmentEffect_attachment(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010A791u, 3, attachment, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	groups = 8u;
	attachment = SceneAttachmentEffect_attachment(esi);
	vcSceneObjectSetCollisionGroups(attachment, groups);
	user = edi;
	attachment = SceneAttachmentEffect_attachment(esi);
	x86_call(vcSceneObjectSetUser_entry, 0x0010A7A6u, 2, attachment, user);
	SceneAttachmentEffect_quadtree_object(esi) = 0u;
	g_esp = g_esp + 0x18u;
}

/* The state machine of the effects that are only a sound (SparksLoopEffect, BuildingDebrisEffect): makes
   their point in the scene (SceneAttachmentCreate), plays on being started
   (SceneObjectAttachToSceneObject), stops a held sound and leaves the parent when destroyed, and
   releases the point when freed. */
uint32_t SceneAttachmentEffectStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t attachment = 0, data_2 = 0, eax = 0, edi = 0, entry_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, parent = 0, quadtree_object = 0, scene_attachment_effect = 0, slot = 0;

	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		scene_attachment_effect = object;
		SceneAttachmentCreate(scene_attachment_effect, handle);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
		{
			if (id != 0xFFFEu)
			{
				eax = 0u;
				return eax;
			}
			scene_attachment_effect = object;
			attachment = SceneAttachmentEffect_attachment(scene_attachment_effect);
			edi = 0u;
			if (attachment != 0u)
			{
				handle_2 = attachment;
				x86_call(vcObjectRelease_entry, 0x0010A88Du, 1, handle_2);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				SceneAttachmentEffect_attachment(scene_attachment_effect) = edi;
			}
			eax = 1u;
			return eax;
		}
		scene_attachment_effect = object;
		attachment = SceneAttachmentEffect_attachment(scene_attachment_effect);
		edi = 0u;
		if (attachment != 0u)
		{
			slot = 0xFFFFFFFFu;
			parent = edi;
			handle_2 = attachment;
			x86_call(vcSceneObjectAttach_entry, 0x0010A850u, 3, handle_2, parent, slot);
		}
		quadtree_object = SceneAttachmentEffect_quadtree_object(scene_attachment_effect);
		if (quadtree_object != edi)
		{
			object_2 = quadtree_object;
			ObjectRemoveFromQuadtree(object_2);
			SceneAttachmentEffect_quadtree_object(scene_attachment_effect) = edi;
		}
		GameObjectEntry_update(game_object_entry) = edi;
		eax = 1u;
		return eax;
	}
	scene_attachment_effect = object;
	entry_handle = handle;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	SceneObjectAttachToSceneObject(scene_attachment_effect, data_2, game_object_entry_2, entry_handle);
	eax = 1u;
	return eax;
}

/* Tells a thrust effect how hard it burns: sets each of its scene objects' blend (+0x200 to 8, +0x204 to
   0, +0x208 to 5, +0x20C to the value) to the fraction of the boost range the entity is at; the veritech
   passes how far over its top speed it flies, 0 to 1 (VeritechUpdate); EffectCreateSceneObjects starts
   them at 0. */
uint32_t ThrustEffectSetBoost(uint32_t effect_handle, uint32_t boost)
{
	uint32_t blend = 0, eax = 0, ebp = 0, edi = 0, esi = 0, frame_a = 0, frame_b = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0, thrust_effect = 0, thrust_effect_handle = 0;
	uint32_t saved_boost = 0;

	saved_boost = boost;
	eax = effect_handle;
	if (eax != GameObjectLastHandle)
	{
		thrust_effect_handle = eax;
		GameObjectFromHandle(thrust_effect_handle, &eax, &ignored, &ignored_2);
		thrust_effect = eax;
	}
	else
		thrust_effect = GameObjectLastObject;
	if (thrust_effect != 0u)
	{
		eax = ThrustEffect_scene_count(thrust_effect);
		edi = 0u;
		if ((int32_t)eax > 0)
		{
			ebp = saved_boost;
			esi = thrust_effect + 0x58u;
			do
			{
				mode = 8u;
				handle = MEM32(esi);
				vcObjectSetMorphMode(handle, mode);
				blend = ebp;
				frame_b = 5u;
				frame_a = 0u;
				handle = MEM32(esi);
				vcObjectSetMorphBlend(handle, frame_a, frame_b, blend);
				eax = ThrustEffect_scene_count(thrust_effect);
				edi++;
				esi += 4u;
			} while ((int32_t)edi < (int32_t)eax);
		}
	}
	return eax;
}

/* Starts a thrust or recon light effect: copies its EffectStart and time, puts its scenes on the
   parent's node, shows them with their morph started at that time and sets the boost to none
   (ThrustEffectSetBoost). */
void EffectCreateSceneObjects(uint32_t data, uint32_t effect, uint32_t handle, uint32_t time)
{
	uint32_t boost = 0, clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, effect_handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, node = 0, node_2 = 0, parent = 0, parent_2 = 0, parent_3 = 0, set = 0, slot = 0, slot_2 = 0, start_time = 0, thrust_effect = 0, thrust_effect_2 = 0, vc_scene_object_handle = 0;
	uint32_t saved_time = 0, saved_handle = 0;

	saved_handle = handle;
	saved_time = time;
	Effect_position_BITS(effect)[0] = EffectStart_position_BITS(data)[0];
	Effect_position_BITS(effect)[1] = EffectStart_position_BITS(data)[1];
	Effect_position_BITS(effect)[2] = EffectStart_position_BITS(data)[2];
	Effect_matrix_BITS(effect)[0] = EffectStart_matrix_BITS(data)[0];
	Effect_matrix_BITS(effect)[1] = EffectStart_matrix_BITS(data)[1];
	Effect_matrix_BITS(effect)[2] = EffectStart_matrix_BITS(data)[2];
	Effect_matrix_BITS(effect)[3] = EffectStart_matrix_BITS(data)[3];
	Effect_matrix_BITS(effect)[4] = EffectStart_matrix_BITS(data)[4];
	ebx = effect + 0xCu;
	Effect_matrix_BITS(effect)[5] = EffectStart_matrix_BITS(data)[5];
	Effect_matrix_BITS(effect)[6] = EffectStart_matrix_BITS(data)[6];
	Effect_matrix_BITS(effect)[7] = EffectStart_matrix_BITS(data)[7];
	Effect_matrix_BITS(effect)[8] = EffectStart_matrix_BITS(data)[8];
	Effect_scale_BITS(effect) = EffectStart_scale_BITS(data);
	Effect_time(effect) = time;
	Effect_box_BITS(effect)[0] = EffectStart_box_BITS(data)[0];
	Effect_box_BITS(effect)[1] = EffectStart_box_BITS(data)[1];
	Effect_box_BITS(effect)[2] = EffectStart_box_BITS(data)[2];
	Effect_box_BITS(effect)[3] = EffectStart_box_BITS(data)[3];
	Effect_box_BITS(effect)[4] = EffectStart_box_BITS(data)[4];
	Effect_box_BITS(effect)[5] = EffectStart_box_BITS(data)[5];
	parent = EffectStart_parent(data);
	Effect_parent(effect) = parent;
	node = EffectStart_node(data);
	Effect_node(effect) = node;
	if (parent != 0u)
	{
		thrust_effect = effect;
		matrix = ebx;
		slot_2 = node;
		vc_scene_object_handle = parent;
		SceneObjectGetAttachedTransform(vc_scene_object_handle, slot_2, matrix, thrust_effect, &ignored, &ignored_2);
		ebp = 0u;
		if (ThrustEffect_scene_count(effect) <= 0)
		{
			ebx = 0u;
			if (ThrustEffect_scene_count(effect) <= 0)
			{
				boost = 0u;
				effect_handle = saved_handle;
				ThrustEffectSetBoost(effect_handle, boost);
				return;
			}
			edi = effect + 0x58u;
			do
			{
				clear = 4u;
				set = 0u;
				handle_2 = MEM32(edi);
				x86_call(vcSceneObjectChangeFlags_entry, 0x0010AA10u, 3, handle_2, set, clear);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				start_time = saved_time;
				handle_2 = MEM32(edi);
				vcObjectSetMorphStartTime(handle_2, start_time);
				ebx++;
				edi += 4u;
			} while ((int32_t)ebx < ThrustEffect_scene_count(effect));
			boost = 0u;
			effect_handle = saved_handle;
			ThrustEffectSetBoost(effect_handle, boost);
			return;
		}
		edi = effect + 0x58u;
		do
		{
			thrust_effect_2 = effect;
			matrix_2 = ebx;
			handle_2 = MEM32(edi);
			SceneObjectSetTransform(handle_2, matrix_2, thrust_effect_2);
			node_2 = Effect_node(effect);
			parent_3 = Effect_parent(effect);
			eax = ObjectGetAttachPointBone(parent_3, node_2);
			slot = eax;
			parent_2 = Effect_parent(effect);
			handle_2 = MEM32(edi);
			x86_call(vcSceneObjectAttach_entry, 0x0010A9E9u, 3, handle_2, parent_2, slot);
			ebp++;
			edi += 4u;
		} while ((int32_t)ebp < ThrustEffect_scene_count(effect));
	}
	ebx = 0u;
	if (ThrustEffect_scene_count(effect) <= 0)
	{
		boost = 0u;
		effect_handle = saved_handle;
		ThrustEffectSetBoost(effect_handle, boost);
		return;
	}
	edi = effect + 0x58u;
	do
	{
		clear = 4u;
		set = 0u;
		handle_2 = MEM32(edi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010AA10u, 3, handle_2, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		start_time = saved_time;
		handle_2 = MEM32(edi);
		vcObjectSetMorphStartTime(handle_2, start_time);
		ebx++;
		edi += 4u;
	} while ((int32_t)ebx < ThrustEffect_scene_count(effect));
	boost = 0u;
	effect_handle = saved_handle;
	ThrustEffectSetBoost(effect_handle, boost);
}

/* Sets up a new ReconLightEffect: takes its scene (ReconLightEffectSceneGet) into ThrustEffect.template
   and clones the scene's models into ThrustEffect.scenes, hidden. */
void EffectSceneObjectsCloneFromTemplate(uint32_t handle, uint32_t effect)
{
	uint32_t clear = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0, thrust_effect = 0;

	thrust_effect = effect;
	if ((handle & 0x3F800u) == 0x2A000u)
	{
		eax = ReconLightEffectSceneGet();
		ThrustEffect_template(thrust_effect) = eax;
	}
	eax = MEM32(ThrustEffect_template(thrust_effect));
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0x104u);
	esi = 0u;
	ThrustEffect_scene_count(thrust_effect) = eax;
	if ((int32_t)eax <= 0)
		return;
	edi = thrust_effect + 0x58u;
	do
	{
		handle_2 = MEM32(MEM32(ebx + 0x108u) + esi * 8u);
		eax = x86_call(vcObjectClone_entry, 0x0010AACFu, 1, handle_2);
		clear = 0u;
		set = 4u;
		handle_2 = eax;
		MEM32(edi) = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010AADBu, 3, handle_2, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < ThrustEffect_scene_count(thrust_effect));
}

/* The ReconLightEffect type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ReconLightEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, edi = 0, esi = 0, game_object_message = 0, handle = 0, handle_2 = 0, handle_3 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, thrust_effect = 0, thrust_effect_2 = 0, time_2 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		EffectSceneObjectsCloneFromTemplate(handle, object);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			thrust_effect_2 = object;
			EffectAttachSceneObjects(thrust_effect_2);
			eax = 1u;
			return eax;
		}
		thrust_effect_2 = object;
		edi = 0u;
		if (ThrustEffect_scene_count(thrust_effect_2) <= 0)
		{
			eax = 1u;
			return eax;
		}
		esi = thrust_effect_2 + 0x58u;
		do
		{
			handle_3 = MEM32(esi);
			x86_call(vcObjectRelease_entry, 0x0010AB88u, 1, handle_3);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = 0u;
			edi++;
			esi += 4u;
		} while ((int32_t)edi < ThrustEffect_scene_count(thrust_effect_2));
		eax = 1u;
		return eax;
	}
	thrust_effect = object;
	time_2 = time;
	handle_2 = handle;
	data_2 = data;
	EffectCreateSceneObjects(data_2, thrust_effect, handle_2, time_2);
	eax = 1u;
	return eax;
}

/* Hides every piece of a chunks effect and marks it free, with none in the air. */
void ChunksEffectResetPieces(uint32_t effect)
{
	uint32_t clear = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, piece_count = 0, set = 0;

	edi = 0u;
	if (ChunksEffect_piece_count(effect) <= 0)
	{
		piece_count = ChunksEffect_piece_count(effect);
		ChunksEffect_pieces_thrown(effect) = 0;
		ChunksEffect_pieces_free(effect) = piece_count;
		return;
	}
	esi = effect + 0x58u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			clear = 0u;
			set = 4u;
			handle = eax;
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010AC01u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
		}
		MEM32(esi + 0x34u) = 1u;
		edi++;
		esi += 0x68u;
	} while ((int32_t)edi < ChunksEffect_piece_count(effect));
	piece_count = ChunksEffect_piece_count(effect);
	ChunksEffect_pieces_thrown(effect) = 0;
	ChunksEffect_pieces_free(effect) = piece_count;
}

/* Releases the scene object of every piece of a freed chunks effect. */
void ChunksEffectReleasePieces(uint32_t effect)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	edi = 0u;
	if (ChunksEffect_piece_count(effect) <= 0)
		return;
	esi = effect + 0x58u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x0010AC5Du, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = 0u;
		}
		edi++;
		esi += 0x68u;
	} while ((int32_t)edi < ChunksEffect_piece_count(effect));
}

/* The update of a chunks effect with pieces in the air: moves each along its throw (and with the level's
   gravity), turns it by its spin, and after its life hides it and frees it; takes itself off when none
   is left. */
uint32_t ChunksEffectUpdate(uint32_t entry, uint32_t effect, uint32_t time)
{
	uint32_t a = 0, b = 0, chunks_effect = 0, clear = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pieces_thrown = 0, pieces_thrown_2 = 0, pieces_thrown_3 = 0, pitch = 0, position = 0, roll = 0, set = 0;
	uint32_t stack = 0, stack_8C = 0, saved_time = 0, saved_entry = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x84u;
	saved_entry = entry;
	saved_time = time;
	chunks_effect = effect;
	pieces_thrown = ChunksEffect_pieces_thrown(chunks_effect);
	eax = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	if ((int32_t)pieces_thrown <= 0)
	{
		pieces_thrown_2 = ChunksEffect_pieces_thrown(chunks_effect);
		if (pieces_thrown_2 == 0u)
			MEM32(saved_entry + 8u) = 0u;
		g_esp = g_esp + 0x84u;
		return pieces_thrown_2;
	}
	MEM32(g_esp + 0x30u) = g_esp;
	MEM32(g_esp + 0x2Cu) = g_esp;
	MEM32(g_esp + 0x28u) = g_esp;
	MEM32(g_esp + 0x38u) = g_esp + 0x18u;
	do
	{
		ecx = eax;
		if (ChunksEffect_piece_count(chunks_effect) <= (int32_t)eax)
			ebp = 0xFFFFFFFFu;
		else
		{
			eax = eax * 0x68u + chunks_effect + 0x8Cu;
			for (;;)
			{
				if (MEM32(eax) == 0u)
				{
					ebp = ecx;
					break;
				}
				eax += 0x68u;
				ecx++;
				if (ChunksEffect_piece_count(chunks_effect) <= (int32_t)ecx)
				{
					ebp = 0xFFFFFFFFu;
					break;
				}
			}
		}
		eax = ebp * 0x68u;
		esi = eax + chunks_effect + 0x58u;
		MEM32(g_esp) = MEM32(eax + chunks_effect + 0x70u);
		MEM32(g_esp + 4u) = MEM32(esi + 0x24u);
		MEM32(g_esp + 8u) = MEM32(esi + 0x30u);
		MEM32(g_esp + 0x34u) = MEM32(esi + 0x5Cu);
		ebx = MEM32(g_esp + 0x30u);
		eax = MEM32(g_esp + 0x2Cu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x34u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x34u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x34u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edx = saved_time - MEM32(esi + 0x60u);
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 0x14u) = esi + 4u;
		stack_8C = float_to_bits((float)x87_round(f0 * 0.001f));
		ebx = MEM32(g_esp + 0x28u);
		ecx = MEM32(g_esp + 0x14u);
		eax = MEM32(g_esp + 0x38u);
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_8C));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_8C)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_8C)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		f0_2 = LevelGravityGet();
		if (f0_2 != 0.0f)
		{
			stack = esi + 0x50u;
			MEMF(g_esp + 0x14u) = (float)x87_round(x87_float(stack_8C) * x87_float(stack_8C));
			MEM32(g_esp + 0x10u) = g_esp + 0x18u;
			MEM32(g_esp + 0xCu) = g_esp + 0x18u;
			ebx = stack;
			ecx = MEM32(g_esp + 0x10u);
			eax = MEM32(g_esp + 0xCu);
			t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x14u));
			t6 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x14u)) + FLOAT_AT(ecx));
			t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x14u)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t6;
			MEMF(eax + 4u) = (float)t7;
		}
		if (MEM32(esi) != 0u)
		{
			roll = MEM32(esi + 0x40u);
			ebx = esi + 0x38u;
			pitch = MEM32(esi + 0x3Cu);
			heading = MEM32(esi + 0x38u);
			out = g_esp + 0x3Cu;
			MatrixSetEulerAngles(out, heading, pitch, roll);
			b = esi + 0x10u;
			a = g_esp + 0x3Cu;
			out = g_esp + 0x60u;
			Matrix3x3Multiply(out, a, b);
			position = g_esp + 0x18u;
			matrix = g_esp + 0x60u;
			handle = MEM32(esi);
			SceneObjectSetTransform(handle, matrix, position);
			MEM32(g_esp + 0xCu) = esi + 0x44u;
			MEM32(g_esp + 0x10u) = ebx;
			stack = ebx;
			ebx = MEM32(g_esp + 0xCu);
			ecx = MEM32(g_esp + 0x10u);
			eax = stack;
			t8 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_8C));
			t9 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_8C)) + FLOAT_AT(ecx));
			t10 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_8C)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t8 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t9;
			MEMF(eax + 4u) = (float)t10;
		}
		if (MEM32(esi + 0x64u) <= saved_time - MEM32(esi + 0x60u))
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				clear = 0u;
				set = 4u;
				handle = eax;
				x86_call(vcSceneObjectChangeFlags_entry, 0x0010AECCu, 3, handle, set, clear);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(esi + 0x34u) = 1u;
				eax = ChunksEffect_pieces_thrown(chunks_effect) - 1u;
				ChunksEffect_pieces_free(chunks_effect)++;
				ChunksEffect_pieces_thrown(chunks_effect) = eax;
			}
		}
		pieces_thrown_3 = ChunksEffect_pieces_thrown(chunks_effect);
		eax = ebp + 1u;
		ecx = MEM32(g_esp + 0x24u) + 1u;
		MEM32(g_esp + 0x24u) = ecx;
	} while ((int32_t)ecx < (int32_t)pieces_thrown_3);
	pieces_thrown_2 = ChunksEffect_pieces_thrown(chunks_effect);
	if (pieces_thrown_2 == 0u)
		MEM32(saved_entry + 8u) = 0u;
	g_esp = g_esp + 0x84u;
	return pieces_thrown_2;
}

/* Starts a chunks effect: copies its EffectStart and time and asks for state 0, whose timer throws the
   pieces. */
void ChunksEffectStart(uint32_t effect, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t eax = 0;

	Effect_parent(effect) = EffectStart_parent(data);
	Effect_node(effect) = EffectStart_node(data);
	Effect_time(effect) = time;
	Effect_position_BITS(effect)[0] = EffectStart_position_BITS(data)[0];
	Effect_position_BITS(effect)[1] = EffectStart_position_BITS(data)[1];
	Effect_position_BITS(effect)[2] = EffectStart_position_BITS(data)[2];
	Effect_matrix_BITS(effect)[0] = EffectStart_matrix_BITS(data)[0];
	Effect_matrix_BITS(effect)[1] = EffectStart_matrix_BITS(data)[1];
	Effect_matrix_BITS(effect)[2] = EffectStart_matrix_BITS(data)[2];
	Effect_matrix_BITS(effect)[3] = EffectStart_matrix_BITS(data)[3];
	Effect_matrix_BITS(effect)[4] = EffectStart_matrix_BITS(data)[4];
	Effect_matrix_BITS(effect)[5] = EffectStart_matrix_BITS(data)[5];
	Effect_matrix_BITS(effect)[6] = EffectStart_matrix_BITS(data)[6];
	Effect_matrix_BITS(effect)[7] = EffectStart_matrix_BITS(data)[7];
	Effect_matrix_BITS(effect)[8] = EffectStart_matrix_BITS(data)[8];
	Effect_scale_BITS(effect) = EffectStart_scale_BITS(data);
	Effect_box_BITS(effect)[0] = EffectStart_box_BITS(data)[0];
	Effect_box_BITS(effect)[1] = EffectStart_box_BITS(data)[1];
	Effect_box_BITS(effect)[2] = EffectStart_box_BITS(data)[2];
	Effect_box_BITS(effect)[3] = EffectStart_box_BITS(data)[3];
	Effect_box_BITS(effect)[4] = EffectStart_box_BITS(data)[4];
	Effect_box_BITS(effect)[5] = EffectStart_box_BITS(data)[5];
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Sets up a new chunks effect: takes its type's ChunksRecord, gives each of its piece_count pieces a
   clone of one of the scene's models picked at random, and resets them (ChunksEffectResetPieces). */
void ChunksEffectChildrenInit(uint32_t eax, uint32_t ecx)
{
	uint32_t chunks_effect = 0, eax_2 = 0, ebp = 0, edi = 0, esi = 0, handle = 0, ignored = 0, record = 0, scene = 0;
	uint32_t stack = 0;

	chunks_effect = ecx;
	eax = (((int32_t)eax >> 11) & 0x7Fu) - 7u;
	if (eax <= 0xFu)
	{
		switch (eax)
		{
		case 0:
			eax_2 = Chunk1SmallEffectPiecesGet();
			break;
		case 1:
			eax_2 = Chunk1MediumEffectPiecesGet();
			break;
		case 2:
			eax_2 = Chunk1LargeEffectPiecesGet();
			break;
		case 3:
			eax_2 = CharacterDamageChunksSmallEffectPiecesGet();
			break;
		case 4:
			eax_2 = CharacterDamageChunksMedEffectPiecesGet();
			break;
		case 5:
			eax_2 = CharacterDamageChunksLargeGetEffectPieces();
			break;
		case 6:
			eax_2 = CharacterDamageChunksSmallBGetEffectPieces();
			break;
		case 7:
			eax_2 = CharacterDamageChunksMedBGetEffectPieces();
			break;
		case 8:
			eax_2 = CharacterDamageChunksLargeBGetEffectPieces();
			break;
		case 9:
			eax_2 = CharacterDamageChunksSmallGGetEffectPieces();
			break;
		case 10:
			eax_2 = CharacterDamageChunksMedGGetEffectPieces();
			break;
		case 11:
			eax_2 = CharacterDamageChunksLargeGGetEffectPieces();
			break;
		case 12:
			eax_2 = CharacterDamageChunksSmallWGetEffectPieces();
			break;
		case 13:
			eax_2 = CharacterDamageChunksMedWGetEffectPieces();
			break;
		case 14:
			eax_2 = CharacterDamageChunksLargeWGetEffectPieces();
			break;
		case 15:
			eax_2 = CyclopsDamageChunkEffectGetPieces();
			break;
		}
		ChunksEffect_record(chunks_effect) = eax_2;
	}
	record = ChunksEffect_record(chunks_effect);
	ChunksEffect_spec(chunks_effect) = record + 8u;
	ChunksEffect_piece_count(chunks_effect) = ChunksRecord_piece_count(record);
	scene = ChunksRecord_scene(record);
	if (scene != vcObjectCacheHandle)
	{
		if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = scene;
			eax_2 = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(scene >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			ebp = eax_2;
		}
	}
	else
		ebp = vcObjectCacheData;
	esi = 0u;
	stack = MEM32(ebp + 0x104u);
	if (ChunksEffect_piece_count(chunks_effect) <= 0)
	{
		ChunksEffectResetPieces(chunks_effect);
		return;
	}
	edi = chunks_effect + 0x58u;
	do
	{
		x86_call(vcRandom_entry, 0x0010B0EDu, 0);
		eax_2 = g_eax;
		ignored = g_ecx;
		handle = MEM32(MEM32(ebp + 0x108u) + x86_urem64(0u, eax_2, stack) * 8u);
		eax_2 = x86_call(vcObjectClone_entry, 0x0010B102u, 1, handle);
		MEM32(edi) = eax_2;
		edi += 0x68u;
		esi++;
	} while ((int32_t)esi < ChunksEffect_piece_count(chunks_effect));
	ChunksEffectResetPieces(chunks_effect);
}

/* A chunks effect's throw: until ChunksSpec's throw_time is over, throws throw_count of its free pieces
   from the parent's node (or a random point of its box), each at a random speed and spin within
   throw_angle of the effect's direction, and waits throw_gap; after that it asks for state 1. */
void ChunksEffectPiecesSpawn(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t effect, uint32_t entry, uint32_t arg1, uint32_t arg2, uint32_t time)
{
	uint32_t center = 0, direction = 0, direction_2 = 0, duration_ms = 0, eax = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, matrix_2 = 0, matrix_3 = 0, node = 0, parent = 0, position = 0, position_2 = 0, slot = 0, spec = 0, spin = 0, spin_random = 0, spread = 0, spread_2 = 0, throw_angle = 0, throw_time = 0, time_2 = 0, vector = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = time;
	spec = ChunksEffect_spec(effect);
	ecx = MEM32(g_esp + 0x10u);
	throw_time = ChunksSpec_throw_time(spec);
	g_esp = g_esp - 0xA4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	time_2 = Effect_time(effect);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (ecx - time_2 <= MEM32(throw_time))
	{
		spin = ChunksSpec_spin(spec);
		MEM32(g_esp + 0x50u) = MEM32(spin);
		edx = MEM32(spin + 4u);
		MEM32(g_esp + 0x58u) = MEM32(spin + 8u);
		spin_random = ChunksSpec_spin_random(spec);
		MEM32(g_esp + 0x54u) = edx;
		MEM32(g_esp + 0x44u) = MEM32(spin_random);
		edx = MEM32(spin_random + 4u);
		ecx = MEM32(spin_random + 8u);
		MEM32(g_esp + 0x48u) = edx;
		t1 = MEM32(ChunksSpec_throw_count(spec));
		MEM32(g_esp + 0x4Cu) = ecx;
		MEM32(g_esp + 0x28u) = 0u;
		if (t1 <= 0u)
		{
			if (ChunksEffect_pieces_thrown(effect) > 0)
				MEM32(MEM32(g_esp + 0xB0u) + 8u) = 0x10AC80u;
			MEM32(MEM32(g_esp + 0xB0u) + 0x18u) = MEM32(ChunksSpec_throw_gap(ChunksEffect_spec(effect)));
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xA4u;
			g_esp = g_esp + 0x14u;
			return;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp;
		do
		{
			if (ChunksEffect_pieces_free(effect) > 0)
			{
				parent = Effect_parent(effect);
				if (parent == 0u)
				{
					edx = effect + 0x34u;
					MEM32(g_esp + 0x10u) = edx;
					MEM32(g_esp + 0xCu) = effect + 0x40u;
					MEM32(g_esp + 0x64u) = g_esp + 0x20u;
					ebx_2 = MEM32(g_esp + 0xCu);
					ecx = MEM32(g_esp + 0x10u);
					eax = MEM32(g_esp + 0x64u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t2;
					ecx = g_esp + 0x20u;
					MEM32(g_esp + 0x60u) = 0x3F000000u;
					MEM32(g_esp + 0x10u) = g_esp + 0x20u;
					MEM32(g_esp + 0xCu) = ecx;
					ebx_2 = MEM32(g_esp + 0x10u);
					eax = MEM32(g_esp + 0xCu);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x60u));
					t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x60u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x60u));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t3;
					eax = g_esp + 0x30u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_ecx = ecx;
					x86_call(vcBoxCenter_entry, 0x0010B2A9u, 0);
					ecx = g_ecx;
					g_esp = g_esp + 8u;
					g_ecx = ecx;
					x86_call(vcRandomUnit_entry, 0x0010B2B1u, 0);
					ecx = g_ecx;
					f0 = x87_pop();
					MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(f0 * FLOAT_AT(g_esp + 0x20u)) + FLOAT_AT(g_esp + 0x30u));
					g_ecx = ecx;
					x86_call(vcRandomUnit_entry, 0x0010B2C2u, 0);
					ecx = g_ecx;
					f0 = x87_pop();
					MEMF(g_esp + 0x18u) = (float)x87_round(x87_round(f0 * FLOAT_AT(g_esp + 0x24u)) + FLOAT_AT(g_esp + 0x34u));
					x86_call(vcRandomUnit_entry, 0x0010B2D3u, 0);
					f0 = x87_pop();
					MEMF(g_esp + 0x1Cu) = (float)x87_round(x87_round(f0 * FLOAT_AT(g_esp + 0x28u)) + FLOAT_AT(g_esp + 0x38u));
				}
				else
				{
					ecx = g_esp + 0x14u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					node = Effect_node(effect);
					edx = g_esp + 0x90u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = node;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = parent;
					handle = MEM32(g_esp);
					slot = MEM32(g_esp + 4u);
					matrix_3 = MEM32(g_esp + 8u);
					position_2 = MEM32(g_esp + 0xCu);
					SceneObjectGetAttachedTransform(handle, slot, matrix_3, position_2, &ignored, &ignored_2);
					g_esp = g_esp + 0x10u;
				}
				eax = 0u;
				if (ChunksEffect_piece_count(effect) <= 0)
					eax = 0xFFFFFFFFu;
				else
				{
					ecx = effect + 0x8Cu;
					while (MEM32(ecx) != 1u)
					{
						ecx += 0x68u;
						eax++;
						if (ChunksEffect_piece_count(effect) <= (int32_t)eax)
						{
							eax = 0xFFFFFFFFu;
							break;
						}
					}
				}
				esi_2 = eax * 0x68u + effect + 0x58u;
				if (MEM32(esi_2) != 0u)
				{
					MEM32(esi_2 + 4u) = MEM32(g_esp + 0x14u);
					ebx_2 = esi_2 + 4u;
					MEM32(esi_2 + 8u) = MEM32(g_esp + 0x18u);
					eax = MEM32(g_esp + 0x1Cu);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = effect + 0x18u;
					edx = g_esp + 0x6Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					MEM32(esi_2 + 0xCu) = eax;
					matrix = MEM32(g_esp);
					direction_2 = MEM32(g_esp + 4u);
					OrthonormalBasisBuildFromDirection(matrix, direction_2, &ignored, &ignored_2, &ebp);
					throw_angle = ChunksSpec_throw_angle(ChunksEffect_spec(effect));
					g_esp = g_esp + 4u;
					edx = g_esp + 0x6Cu;
					MEMF(g_esp) = (float)FLOAT_AT(throw_angle);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					eax = g_esp + 0x44u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					direction = MEM32(g_esp);
					matrix_2 = MEM32(g_esp + 4u);
					spread_2 = MEM32(g_esp + 8u);
					ebp = DirectionBuildRandomSpread(throw_angle, ebp, direction, matrix_2, spread_2);
					ecx = g_esp + 0x48u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					vector = MEM32(g_esp);
					VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp, &ignored64);
					edx = g_esp + 0x4Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					ebp = esi_2 + 0x10u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp;
					matrix = MEM32(g_esp);
					direction_2 = MEM32(g_esp + 4u);
					OrthonormalBasisBuildFromDirection(matrix, direction_2, &ignored, &ignored_2, &ebp);
					g_esp = g_esp + 0x18u;
					MEM32(g_esp + 0xCu) = ChunksEffect_spec(effect);
					x86_call(vcRandomSpread_entry, 0x0010B389u, 0);
					f0 = x87_pop();
					eax = MEM32(g_esp + 0xCu);
					f0 = x87_round(x87_round(f0 * FLOAT_AT(MEM32(eax + 0x28u))) + FLOAT_AT(MEM32(eax + 0x24u)));
					MEM32(esi_2 + 0x60u) = MEM32(g_esp + 0xC0u);
					MEMF(esi_2 + 0x5Cu) = (float)f0;
					MEM32(esi_2 + 0x64u) = MEM32(ChunksSpec_life(ChunksEffect_spec(effect)));
					f0 = LevelGravityGet();
					if (f0 != 0.0f)
					{
						MEM32(esi_2 + 0x50u) = MEM32(ChunksSpec_gravity(ChunksEffect_spec(effect)));
						MEM32(esi_2 + 0x54u) = MEM32(ChunksSpec_gravity(ChunksEffect_spec(effect)) + 4u);
						MEM32(esi_2 + 0x58u) = MEM32(ChunksSpec_gravity(ChunksEffect_spec(effect)) + 8u);
					}
					ecx = MEM32(g_esp + 0x48u);
					edx = MEM32(g_esp + 0x54u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					MEM32(esi_2 + 0x38u) = 0u;
					MEM32(esi_2 + 0x3Cu) = 0u;
					MEM32(esi_2 + 0x40u) = 0u;
					center = MEM32(g_esp);
					spread = MEM32(g_esp + 4u);
					RandomSpreadRange(center, spread, &ecx, &f0);
					MEMF(esi_2 + 0x44u) = (float)f0;
					eax = MEM32(g_esp + 0x54u);
					ecx = MEM32(g_esp + 0x60u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					center = MEM32(g_esp);
					spread = MEM32(g_esp + 4u);
					RandomSpreadRange(center, spread, &ecx, &f0);
					MEMF(esi_2 + 0x48u) = (float)f0;
					edx = MEM32(g_esp + 0x60u);
					eax = MEM32(g_esp + 0x6Cu);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					center = MEM32(g_esp);
					spread = MEM32(g_esp + 4u);
					RandomSpreadRange(center, spread, &ecx, &f0);
					MEMF(esi_2 + 0x4Cu) = (float)f0;
					ecx = MEM32(esi_2);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					handle = MEM32(g_esp);
					matrix_2 = MEM32(g_esp + 4u);
					position = MEM32(g_esp + 8u);
					SceneObjectSetTransform(handle, matrix_2, position);
					edx = MEM32(esi_2);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 4u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					x86_call(vcSceneObjectChangeFlags_entry, 0x0010B447u, 0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(esi_2);
					handle = MEM32(g_esp);
					EffectPiecesDeactivate(handle);
					ecx = MEM32(esi_2);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(ChunksSpec_life(ChunksEffect_spec(effect)));
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					handle = MEM32(g_esp);
					duration_ms = MEM32(g_esp + 4u);
					EffectPiecesActivate(handle, duration_ms);
					MEM32(esi_2 + 0x34u) = 0u;
					eax = ChunksEffect_pieces_thrown(effect) + 1u;
					ChunksEffect_pieces_free(effect)--;
					ChunksEffect_pieces_thrown(effect) = eax;
					g_esp = g_esp + 0x3Cu;
				}
			}
			edx = MEM32(ChunksSpec_throw_count(ChunksEffect_spec(effect)));
			eax = MEM32(g_esp + 0x2Cu) + 1u;
			MEM32(g_esp + 0x2Cu) = eax;
		} while (eax < edx);
		g_esp = g_esp + 4u;
		if (ChunksEffect_pieces_thrown(effect) > 0)
			MEM32(MEM32(g_esp + 0xB0u) + 8u) = 0x10AC80u;
		MEM32(MEM32(g_esp + 0xB0u) + 0x18u) = MEM32(ChunksSpec_throw_gap(ChunksEffect_spec(effect)));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xA4u;
		g_esp = g_esp + 0x14u;
		return;
	}
	eax = MEM32(g_esp + 0xB0u);
	edx = MEM32(eax + 0x10u) | 1u;
	MEM16(eax + 0xEu) = 1u;
	MEM32(eax + 0x10u) = edx;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xA4u;
	g_esp = g_esp + 0x14u;
}

/* The state machine of the chunk effects (Effect 7 to 22, the chunks and the character damage chunks):
   how their objects answer each message in each state (GameObjectDeliver). Hands back whether one was
   answered. */
uint32_t ChunksEffect_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t chunks_effect = 0, chunks_effect_2 = 0, chunks_effect_3 = 0, chunks_effect_4 = 0, data_2 = 0, data_3 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, handle_3 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, state_2 = 0, state_3 = 0, time_2 = 0, time_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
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
				{
					eax = 0u;
					return eax;
				}
				handle_3 = handle;
				GameObjectDestroy(handle_3, &ignored, &ignored_2, &ignored_3);
				eax = 1u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				state_2 = state_3;
				GameObjectEntry_timer(game_object_entry) = MEM32(ChunksSpec_end_wait(ChunksEffect_spec(object)));
				return state_2;
			}
			if (id == 0xFFFBu)
			{
				GameObjectEntry_flags(game_object_entry) |= 1u;
				GameObjectEntry_next_state(game_object_entry) = 2;
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			MEM32(data) = 0u;
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_timer(game_object_entry) = MEM32(ChunksSpec_delay(ChunksEffect_spec(object)));
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFBu)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			MEM32(data) = 0u;
			eax = 1u;
			return eax;
		}
		chunks_effect_2 = object;
		time_3 = time;
		data_3 = data;
		handle_2 = handle;
		game_object_entry_2 = game_object_entry;
		ChunksEffectPiecesSpawn(ebx, ebp, state_3, chunks_effect_2, game_object_entry_2, handle_2, data_3, time_3);
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		chunks_effect_3 = object;
		ChunksEffectChildrenInit(handle, chunks_effect_3);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			chunks_effect_4 = object;
			ChunksEffectResetPieces(chunks_effect_4);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFEu)
		{
			eax = 0u;
			return eax;
		}
		chunks_effect_4 = object;
		ChunksEffectReleasePieces(chunks_effect_4);
		eax = 1u;
		return eax;
	}
	time_2 = time;
	data_2 = data;
	chunks_effect = saved_object;
	ChunksEffectStart(chunks_effect, data_2, game_object_entry, time_2);
	eax = 1u;
	return eax;
}

/* Starts an attached effect: puts its particle system on the parent's node (at the start's place when
   there is no parent), shows it, restarts and unpauses it and asks for state 1. */
void SceneObjectAttachChild(uint32_t data, uint32_t time, uint32_t ebx, uint32_t ebp, uint32_t effect)
{
	uint32_t attached_effect = 0, attached_effect_2 = 0, clear = 0, eax = 0, ecx = 0, edi = 0, edx = 0, effect_start = 0, ignored = 0, ignored_2 = 0, matrix = 0, matrix_2 = 0, node = 0, node_2 = 0, parent = 0, parent_2 = 0, parent_3 = 0, paused = 0, rotation = 0, scene = 0, set = 0, slot = 0, slot_2 = 0, vc_scene_object_handle = 0;
	uint32_t saved_effect = 0, saved_edi = 0;

	Effect_scale_BITS(effect) = EffectStart_scale_BITS(data);
	Effect_time(effect) = time;
	parent = EffectStart_parent(data);
	Effect_parent(effect) = parent;
	node = EffectStart_node(data);
	Effect_node(effect) = node;
	if (parent == 0u)
	{
		effect_start = data;
		matrix_2 = data + 0xCu;
		scene = AttachedEffect_scene(effect);
		SceneObjectSetTransform(scene, matrix_2, effect_start);
		clear = 4u;
		set = 0u;
		scene = AttachedEffect_scene(effect);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010B719u, 3, scene, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		scene = AttachedEffect_scene(effect);
		ebx = vcParticleSystemRestart(edx, ebx, ebp, scene);
		paused = 0u;
		scene = AttachedEffect_scene(effect);
		vcParticleSystemSetPaused(scene, paused);
		ecx = MEM32(ebx + 0x10u) | 1u;
		MEM16(ebx + 0xEu) = 1u;
		MEM32(ebx + 0x10u) = ecx;
		return;
	}
	saved_effect = effect;
	edi = effect + 0xCu;
	saved_edi = edi;
	if (node == 0xFFFFFFFFu)
	{
		vc_scene_object_handle = parent;
		rotation = saved_edi;
		attached_effect = saved_effect;
		x86_call(vcSceneObjectGetTransform_entry, 0x0010B6DCu, 3, vc_scene_object_handle, rotation, attached_effect);
		ignored = g_eax;
		ignored_2 = g_ecx;
		attached_effect = effect;
		matrix_2 = edi;
		scene = AttachedEffect_scene(effect);
		SceneObjectSetTransform(scene, matrix_2, attached_effect);
		slot = 0u;
		parent_2 = Effect_parent(effect);
		scene = AttachedEffect_scene(effect);
		x86_call(vcSceneObjectAttach_entry, 0x0010B6F6u, 3, scene, parent_2, slot);
		clear = 4u;
		set = 0u;
		scene = AttachedEffect_scene(effect);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010B719u, 3, scene, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		scene = AttachedEffect_scene(effect);
		ebx = vcParticleSystemRestart(edx, ebx, ebp, scene);
		paused = 0u;
		scene = AttachedEffect_scene(effect);
		vcParticleSystemSetPaused(scene, paused);
		ecx = MEM32(ebx + 0x10u) | 1u;
		MEM16(ebx + 0xEu) = 1u;
		MEM32(ebx + 0x10u) = ecx;
		return;
	}
	slot_2 = node;
	vc_scene_object_handle = parent;
	matrix = saved_edi;
	attached_effect_2 = saved_effect;
	SceneObjectGetAttachedTransform(vc_scene_object_handle, slot_2, matrix, attached_effect_2, &ignored, &ignored_2);
	attached_effect = effect;
	matrix_2 = edi;
	scene = AttachedEffect_scene(effect);
	SceneObjectSetTransform(scene, matrix_2, attached_effect);
	node_2 = Effect_node(effect);
	parent_3 = Effect_parent(effect);
	eax = ObjectGetAttachPointBone(parent_3, node_2);
	slot = eax;
	parent_2 = Effect_parent(effect);
	scene = AttachedEffect_scene(effect);
	x86_call(vcSceneObjectAttach_entry, 0x0010B6D1u, 3, scene, parent_2, slot);
	clear = 4u;
	set = 0u;
	scene = AttachedEffect_scene(effect);
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010B719u, 3, scene, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	scene = AttachedEffect_scene(effect);
	ebx = vcParticleSystemRestart(edx, ebx, ebp, scene);
	paused = 0u;
	scene = AttachedEffect_scene(effect);
	vcParticleSystemSetPaused(scene, paused);
	ecx = MEM32(ebx + 0x10u) | 1u;
	MEM16(ebx + 0xEu) = 1u;
	MEM32(ebx + 0x10u) = ecx;
}

/* Sets up a new attached effect: takes its type's AttachedRecord into AttachedEffect.template and clones
   the record's particle system into AttachedEffect.scene. */
void EffectCloneSceneByType(uint32_t handle, uint32_t effect)
{
	uint32_t eax = 0, scene = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x42u;
	if (handle > 0x11u)
	{
		scene = AttachedRecord_scene(AttachedEffect_template(effect));
		eax = x86_call(vcObjectClone_entry, 0x0010B7F3u, 1, scene);
		AttachedEffect_scene(effect) = eax;
		return;
	}
	switch (handle)
	{
	case 0:
		eax = SparksEffectSceneGet();
		break;
	case 2:
		eax = DamageSmokeZenSmallEffectSceneGet();
		break;
	case 3:
		eax = DamageSmokeEffectSceneGet();
		break;
	case 4:
		eax = DamageSmokeZenLargeEffectSceneGet();
		break;
	case 5:
		eax = DamageSmokeFastSmallEffectSceneGet();
		break;
	case 6:
		eax = DamageSmokeFastMediumEffectSceneGet();
		break;
	case 1:
		eax = DamageFireEffectSceneGet();
		break;
	case 7:
		eax = BuildingSmoke01EffectSceneGet();
		break;
	case 8:
		eax = BuildingSmoke02EffectSceneGet();
		break;
	case 9:
		eax = BuildingSmoke03EffectSceneGet();
		break;
	case 10:
		eax = BuildingGlass01EffectSceneGet();
		break;
	case 11:
		eax = BuildingGlass02EffectSceneGet();
		break;
	case 12:
		eax = BuildingGlass03EffectSceneGet();
		break;
	case 13:
		eax = BuildingExplosion01EffectSceneGet();
		break;
	case 14:
		eax = BuildingExplosion02EffectSceneGet();
		break;
	case 15:
		eax = BuildingExplosion03EffectSceneGet();
		break;
	case 16:
		eax = ScoutPodRadarEffectSceneGet();
		break;
	case 17:
		eax = BuildingSmoulderEffectSceneGet();
		break;
	}
	AttachedEffect_template(effect) = eax;
	scene = AttachedRecord_scene(AttachedEffect_template(effect));
	eax = x86_call(vcObjectClone_entry, 0x0010B7F3u, 1, scene);
	AttachedEffect_scene(effect) = eax;
}

/* Winds an attached effect down: takes its particle system off the parent, stops it emitting and sets
   the timer to the longest one of its particles lives, after which the effect goes; with no particle
   system it goes at once. */
void GameObjectActivateSceneObject(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, esi = 0, parent = 0, scene = 0, scene_2 = 0, slot = 0;

	scene = AttachedEffect_scene(object);
	if (scene == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		if (esi == 0u)
		{
			eax = GameObjectEntry_flags(entry) | 1u;
			GameObjectEntry_next_state(entry) = 3;
			GameObjectEntry_flags(entry) = eax;
			return;
		}
		slot = 0xFFFFFFFFu;
		parent = 0u;
		scene_2 = AttachedEffect_scene(object);
		x86_call(vcSceneObjectAttach_entry, 0x0010B8A6u, 3, scene_2, parent, slot);
		scene_2 = AttachedEffect_scene(object);
		vcParticleSystemStopEmitting(scene_2);
		GameObjectEntry_timer(entry) = MEM32(esi + 0x114u) + MEM32(esi + 0x110u);
		return;
	}
	if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
	{
		eax = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 3;
		GameObjectEntry_flags(entry) = eax;
		return;
	}
	vcObjectCacheHandle = scene;
	eax = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(scene >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	esi = eax;
	if (esi == 0u)
	{
		eax = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 3;
		GameObjectEntry_flags(entry) = eax;
		return;
	}
	slot = 0xFFFFFFFFu;
	parent = 0u;
	scene_2 = AttachedEffect_scene(object);
	x86_call(vcSceneObjectAttach_entry, 0x0010B8A6u, 3, scene_2, parent, slot);
	scene_2 = AttachedEffect_scene(object);
	vcParticleSystemStopEmitting(scene_2);
	GameObjectEntry_timer(entry) = MEM32(esi + 0x114u) + MEM32(esi + 0x110u);
}

/* The state machine of the attached effects (sparks, damage and building smoke, glass, explosions):
   clones its particle system and puts it on the parent for the record's life (-1: until destroyed).
   Destroyed or timed out, it stays until its last particles are gone (GameObjectActivateSceneObject). */
uint32_t AttachedEffectStateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t attached_effect = 0, attached_effect_2 = 0, clear = 0, data_2 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, life = 0, scene = 0, scene_2 = 0, set = 0, state_2 = 0, state_3 = 0, time_2 = 0;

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
				{
					eax = 0u;
					return eax;
				}
				handle_2 = handle;
				GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
				eax = 1u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				attached_effect_2 = object;
				GameObjectActivateSceneObject(game_object_entry, attached_effect_2);
				eax = 1u;
				return eax;
			}
			if (id == 0xFFFBu)
			{
				GameObjectEntry_flags(game_object_entry) |= 1u;
				GameObjectEntry_next_state(game_object_entry) = 3;
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			MEM32(data) = 0u;
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			life = AttachedRecord_life(AttachedEffect_template(object));
			if (life == 0xFFFFFFFFu)
			{
				eax = 1u;
				return eax;
			}
			GameObjectEntry_timer(game_object_entry) = life;
			state_2 = state_3;
			return state_2;
		}
		if (id == 0xFFFBu)
		{
			handle_2 = handle;
			GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		MEM32(data) = 0u;
		GameObjectEntry_flags(game_object_entry) |= 1u;
		GameObjectEntry_next_state(game_object_entry) = 2;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		attached_effect = object;
		EffectCloneSceneByType(handle, attached_effect);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			scene = AttachedEffect_scene(object);
			clear = 0u;
			set = 4u;
			handle_2 = scene;
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010B993u, 3, handle_2, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		attached_effect = object;
		scene_2 = AttachedEffect_scene(attached_effect);
		x86_call(vcObjectRelease_entry, 0x0010B964u, 1, scene_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		AttachedEffect_scene(attached_effect) = 0u;
		eax = 1u;
		return eax;
	}
	attached_effect = object;
	time_2 = time;
	data_2 = data;
	SceneObjectAttachChild(data_2, time_2, game_object_entry, ebp, attached_effect);
	eax = 1u;
	return eax;
}

/* Sets up a new burst effect: takes where its type keeps its BurstRecord (particle system, sounds and
   how many particles) into BurstEffect.template. */
void EffectCreateSceneByType(uint32_t handle, uint32_t effect)
{
	uint32_t eax = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x34u;
	if (handle > 0xDu)
		return;
	switch (handle)
	{
	case 0:
		eax = HitSpotRedEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 1:
		eax = HitSpotBlueEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 2:
		eax = DustLaserHitEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 3:
		eax = WaterSplashEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 4:
		eax = RockChunksEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 5:
		eax = SmokeLightEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 6:
		eax = FootDustEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 7:
		eax = Explosion01EffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 8:
		eax = Explosion01MedEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 9:
		eax = Explosion01LargeEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 10:
		eax = CyclopsExplosionEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 11:
		eax = CrateExplosionEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 12:
		eax = VeritechBulletsEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	case 13:
		eax = DustFlybyEffectSceneGet();
		BurstEffect_template(effect) = eax;
		return;
	}
}

/* The state machine of the 14 burst effects (hit spots, splashes, dust, explosions): a new one takes its
   type's record (EffectCreateSceneByType); started, it throws its particles, plays its sound and goes
   (BurstEffectStart). */
uint32_t BurstEffectStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, effect = 0, effect_2 = 0, entry_handle = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, start = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		effect = object;
		EffectCreateSceneByType(handle, effect);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFBu)
		{
			eax = 0u;
			return eax;
		}
		handle_2 = handle;
		GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
		eax = 1u;
		return eax;
	}
	start = data;
	effect_2 = object;
	entry_handle = handle;
	BurstEffectStart(entry_handle, effect_2, start);
	eax = 1u;
	return eax;
}

/* Sets up a new muzzle flash: takes its type's MuzzleFlashRecord into MuzzleFlashEffect.template and
   clones each of its scene objects into MuzzleFlashEffect.scenes. */
void GameObjectCloneTemplateSceneObjects(uint32_t object_handle, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, handle = 0;

	object_handle = (((int32_t)object_handle >> 11) & 0x7Fu) - 0x27u;
	if (object_handle <= 0xCu)
	{
		switch (object_handle)
		{
		case 0:
			eax = VeritechMuzzleFlashEffectSceneObjectsGet();
			break;
		case 1:
			eax = RDFDestroidMuzzleFlashEffectSceneObjectsGet();
			break;
		case 2:
			eax = MuzzleFlashBlueEffectSceneObjectsGet();
			break;
		case 3:
			eax = ZenCruiserTurretMuzzleEffectSceneObjectsGet();
			break;
		case 4:
			eax = MakkCannonEffectSceneObjectsGet();
			break;
		case 5:
			eax = MakkArmLaserEffectSceneObjectsGet();
			break;
		case 6:
			eax = SpartanCannonEffectSceneObjectsGet();
			break;
		case 7:
			eax = FPAMuzzleFlashEffectSceneObjectsGet();
			break;
		case 8:
			eax = MPASniperEffectSceneObjectsGet();
			break;
		case 9:
			eax = RDFTurretMuzzleEffectSceneObjectsGet();
			break;
		case 10:
			eax = CyclopsTurretMuzzleEffectSceneObjectsGet();
			break;
		case 11:
			eax = ZenDestroidMuzzleEffectSceneObjectsGet();
			break;
		case 12:
			eax = ZenCruiserTurret1MuzzleEffectSceneObjectsGet();
			break;
		}
		MuzzleFlashEffect_template(object) = eax;
	}
	edi = 0u;
	if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)) <= 0)
		return;
	ebx = object + 0x5Cu;
	do
	{
		eax = MEM32(MuzzleFlashEffect_template(object) + edi * 4u);
		if (eax == 0u)
			MEM32(ebx) = 0u;
		else
		{
			handle = eax;
			eax = x86_call(vcObjectClone_entry, 0x0010BE52u, 1, handle);
			MEM32(ebx) = eax;
		}
		edi++;
		ebx += 4u;
	} while ((int32_t)edi < MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)));
}

/* Takes a destroyed muzzle flash's scenes off their parent and hides them. */
void MuzzleFlashEffectDetach(uint32_t ebx)
{
	uint32_t clear = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0, set = 0, slot = 0;

	edi = 0u;
	if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(ebx)) <= 0)
		return;
	esi = ebx + 0x5Cu;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			slot = 0xFFFFFFFFu;
			parent = 0u;
			handle = eax;
			x86_call(vcSceneObjectAttach_entry, 0x0010BED1u, 3, handle, parent, slot);
			clear = 0u;
			set = 4u;
			handle = MEM32(esi);
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010BEDDu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
		}
		edi++;
		esi += 4u;
	} while ((int32_t)edi < MuzzleFlashRecord_count(MuzzleFlashEffect_template(ebx)));
}

/* Starts a muzzle flash: copies its EffectStart and time, puts each of its scenes on the parent's node
   with its animation begun, shows it and sets the timer to the record's life. */
void SceneAttachmentCreateFromTemplate(uint32_t data, uint32_t object, uint32_t entry, uint32_t time)
{
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, matrix = 0, muzzle_flash_effect = 0, node = 0, parent = 0, parent_2 = 0, set = 0, slot = 0, start_time = 0, template = 0;
	uint32_t stack_1FFFF8 = 0, saved_entry = 0;

	saved_entry = entry;
	stack_1FFFF8 = time;
	Effect_position_BITS(object)[0] = EffectStart_position_BITS(data)[0];
	Effect_position_BITS(object)[1] = EffectStart_position_BITS(data)[1];
	Effect_position_BITS(object)[2] = EffectStart_position_BITS(data)[2];
	Effect_matrix_BITS(object)[0] = EffectStart_matrix_BITS(data)[0];
	Effect_matrix_BITS(object)[1] = EffectStart_matrix_BITS(data)[1];
	Effect_matrix_BITS(object)[2] = EffectStart_matrix_BITS(data)[2];
	Effect_matrix_BITS(object)[3] = EffectStart_matrix_BITS(data)[3];
	Effect_matrix_BITS(object)[4] = EffectStart_matrix_BITS(data)[4];
	Effect_matrix_BITS(object)[5] = EffectStart_matrix_BITS(data)[5];
	ebx = object + 0xCu;
	Effect_matrix_BITS(object)[6] = EffectStart_matrix_BITS(data)[6];
	Effect_matrix_BITS(object)[7] = EffectStart_matrix_BITS(data)[7];
	Effect_matrix_BITS(object)[8] = EffectStart_matrix_BITS(data)[8];
	Effect_scale_BITS(object) = EffectStart_scale_BITS(data);
	ebp = stack_1FFFF8;
	Effect_time(object) = ebp;
	Effect_box_BITS(object)[0] = EffectStart_box_BITS(data)[0];
	Effect_box_BITS(object)[1] = EffectStart_box_BITS(data)[1];
	Effect_box_BITS(object)[2] = EffectStart_box_BITS(data)[2];
	Effect_box_BITS(object)[3] = EffectStart_box_BITS(data)[3];
	Effect_box_BITS(object)[4] = EffectStart_box_BITS(data)[4];
	Effect_box_BITS(object)[5] = EffectStart_box_BITS(data)[5];
	template = MuzzleFlashEffect_template(object);
	Effect_parent(object) = EffectStart_parent(data);
	Effect_node(object) = EffectStart_node(data);
	stack_1FFFF8 = 0u;
	if (MuzzleFlashRecord_count(template) <= 0)
	{
		game_object_entry = saved_entry;
		GameObjectEntry_timer(game_object_entry) = MEM32(MuzzleFlashRecord_life(MuzzleFlashEffect_template(object)));
		GameObjectEntry_update(game_object_entry) = 0u;
		return;
	}
	edi = object + 0x5Cu;
	do
	{
		eax = MEM32(edi);
		if (eax != 0u)
		{
			muzzle_flash_effect = object;
			matrix = ebx;
			handle = eax;
			SceneObjectSetTransform(handle, matrix, muzzle_flash_effect);
			node = Effect_node(object);
			parent_2 = Effect_parent(object);
			eax = ObjectGetAttachPointBone(parent_2, node);
			slot = eax;
			parent = Effect_parent(object);
			handle = MEM32(edi);
			x86_call(vcSceneObjectAttach_entry, 0x0010BFC8u, 3, handle, parent, slot);
			start_time = ebp;
			handle = MEM32(edi);
			vcObjectSetMorphStartTime(handle, start_time);
			index = 0u;
			handle = MEM32(edi);
			EffectPieceReset(handle, index);
			clear = 4u;
			set = 0u;
			handle = MEM32(edi);
			x86_call(vcSceneObjectChangeFlags_entry, 0x0010BFE7u, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
		}
		eax = stack_1FFFF8 + 1u;
		edi += 4u;
		stack_1FFFF8 = eax;
	} while ((int32_t)eax < MuzzleFlashRecord_count(MuzzleFlashEffect_template(object)));
	game_object_entry = saved_entry;
	GameObjectEntry_timer(game_object_entry) = MEM32(MuzzleFlashRecord_life(MuzzleFlashEffect_template(object)));
	GameObjectEntry_update(game_object_entry) = 0u;
}

/* The state machine of the muzzle flash effects (Effect 39 to 51): how their objects answer each message
   in each state (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MuzzleFlashEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, edi = 0, esi = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, muzzle_flash_effect = 0, muzzle_flash_effect_2 = 0, time_2 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		muzzle_flash_effect = object;
		GameObjectCloneTemplateSceneObjects(handle, muzzle_flash_effect);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFEu)
		{
			if (id == 0xFFFAu)
			{
				muzzle_flash_effect_2 = object;
				MuzzleFlashEffectDetach(muzzle_flash_effect_2);
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			handle_2 = handle;
			GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
			eax = 1u;
			return eax;
		}
		muzzle_flash_effect_2 = object;
		esi = 0u;
		if (MuzzleFlashRecord_count(MuzzleFlashEffect_template(muzzle_flash_effect_2)) <= 0)
		{
			eax = 1u;
			return eax;
		}
		edi = muzzle_flash_effect_2 + 0x5Cu;
		do
		{
			handle_2 = MEM32(edi);
			x86_call(vcObjectRelease_entry, 0x0010C0B8u, 1, handle_2);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			esi++;
			edi += 4u;
		} while ((int32_t)esi < MuzzleFlashRecord_count(MuzzleFlashEffect_template(muzzle_flash_effect_2)));
		eax = 1u;
		return eax;
	}
	muzzle_flash_effect = object;
	time_2 = time;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	SceneAttachmentCreateFromTemplate(data_2, muzzle_flash_effect, game_object_entry_2, time_2);
	eax = 1u;
	return eax;
}

/* Starts a trail effect: puts its trail on the parent's node (at the start's place when there is no
   parent), starts it empty (SceneObjectResetPointList), shows it and asks for state 1. */
void TrailEffectAttachSceneObject(uint32_t eax, uint32_t ebx, uint32_t edi)
{
	uint32_t clear = 0, eax_2 = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, parent = 0, parent_2 = 0, position = 0, position_2 = 0, rotation = 0, scene = 0, set = 0, slot = 0, time = 0, time_2 = 0, time_3 = 0, trail_effect = 0, trail_effect_2 = 0, vc_scene_object_handle = 0;

	trail_effect = eax;
	TrailEffect_parent(edi) = TrailEffect_time(trail_effect);
	TrailEffect_node(edi) = TrailEffect_parent(trail_effect);
	time = TrailEffect_time(trail_effect);
	g_esp = g_esp - 0x30u;
	if (time == 0u)
	{
		trail_effect_2 = trail_effect;
		matrix_2 = trail_effect + 0xCu;
		scene = TrailEffect_scene(edi);
		SceneObjectSetTransform(scene, matrix_2, trail_effect_2);
		scene = TrailEffect_scene(edi);
		SceneObjectResetPointList(scene);
		clear = 4u;
		set = 0u;
		scene = TrailEffect_scene(edi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010C1E7u, 3, scene, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		ecx = GameObjectEntry_flags(ebx) | 1u;
		GameObjectEntry_next_state(ebx) = 1;
		GameObjectEntry_flags(ebx) = ecx;
		g_esp = g_esp + 0x30u;
		return;
	}
	parent_2 = TrailEffect_parent(trail_effect);
	if (parent_2 == 0xFFFFFFFFu)
	{
		position = g_esp;
		rotation = g_esp + 0xCu;
		handle = time;
		x86_call(vcSceneObjectGetTransform_entry, 0x0010C199u, 3, handle, rotation, position);
		ignored = g_eax;
		ignored_2 = g_ecx;
		position = g_esp;
		matrix_2 = g_esp + 0xCu;
		scene = TrailEffect_scene(edi);
		SceneObjectSetTransform(scene, matrix_2, position);
		slot = 0u;
		time_2 = TrailEffect_time(trail_effect);
		scene = TrailEffect_scene(edi);
		x86_call(vcSceneObjectAttach_entry, 0x0010C1BBu, 3, scene, time_2, slot);
		scene = TrailEffect_scene(edi);
		SceneObjectResetPointList(scene);
		clear = 4u;
		set = 0u;
		scene = TrailEffect_scene(edi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010C1E7u, 3, scene, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		ecx = GameObjectEntry_flags(ebx) | 1u;
		GameObjectEntry_next_state(ebx) = 1;
		GameObjectEntry_flags(ebx) = ecx;
		g_esp = g_esp + 0x30u;
		return;
	}
	position_2 = g_esp;
	matrix = g_esp + 0xCu;
	vc_scene_object_handle = parent_2;
	handle = time;
	SceneObjectGetAttachedTransform(handle, vc_scene_object_handle, matrix, position_2, &ignored, &ignored_2);
	position = g_esp;
	matrix_2 = g_esp + 0xCu;
	scene = TrailEffect_scene(edi);
	SceneObjectSetTransform(scene, matrix_2, position);
	parent = TrailEffect_parent(trail_effect);
	time_3 = TrailEffect_time(trail_effect);
	eax_2 = ObjectGetAttachPointBone(time_3, parent);
	slot = eax_2;
	time_2 = TrailEffect_time(trail_effect);
	scene = TrailEffect_scene(edi);
	x86_call(vcSceneObjectAttach_entry, 0x0010C184u, 3, scene, time_2, slot);
	scene = TrailEffect_scene(edi);
	SceneObjectResetPointList(scene);
	clear = 4u;
	set = 0u;
	scene = TrailEffect_scene(edi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010C1E7u, 3, scene, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	ecx = GameObjectEntry_flags(ebx) | 1u;
	GameObjectEntry_next_state(ebx) = 1;
	GameObjectEntry_flags(ebx) = ecx;
	g_esp = g_esp + 0x30u;
}

/* Sets up a new trail effect: takes its type's TrailRecord and makes its vcGeometryTrail with the
   record's material, constants and point count, hidden. */
void TrailEffectCreateSceneObject(uint32_t eax, uint32_t esi)
{
	uint32_t clear = 0, count = 0, eax_2 = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, record = 0, scene = 0, scene_2 = 0, set = 0, type = 0;

	eax = (((int32_t)eax >> 11) & 0x7Fu) - 0x17u;
	if (eax <= 3u)
	{
		switch (eax)
		{
		case 1:
			eax_2 = FighterContrailEffectRecordGet();
			break;
		case 2:
			eax_2 = LightMissileContrailEffectRecordGet();
			break;
		case 3:
			eax_2 = MotionTrailEffectRecordGet();
			break;
		case 0:
			eax_2 = HeavyMissileContrailEffectRecordGet();
			break;
		}
		TrailEffect_record(esi) = eax_2;
	}
	type = 0xDu;
	x86_call(vcObjectCreate_entry, 0x0010C239u, 1, type);
	eax_2 = g_eax;
	ignored = g_edx;
	record = TrailEffect_record(esi);
	TrailEffect_scene(esi) = eax_2;
	ecx = TrailRecord_scene(record);
	if (ecx != 0u)
	{
		object_handle = ecx;
		handle = eax_2;
		vcGeometryTrailSetMaterial(ecx, handle, object_handle);
	}
	scene = TrailEffect_scene(esi);
	if (scene == vcObjectCacheHandle)
	{
		eax_2 = vcObjectCacheData;
		MEM32(eax_2 + 0xE4u) = MEM32(TrailRecord_life(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xE8u) = MEM32(TrailRecord_fade(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xECu) = MEM32(TrailRecord_gap(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF0u) = MEM32(TrailRecord_width(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF4u) = MEM32(TrailRecord_min_distance(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF8u) = MEM32(TrailRecord_distance_fade(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xFCu) = MEM32(TrailRecord_fade_near(TrailEffect_record(esi)));
		clear = 0u;
		MEM32(eax_2 + 0x100u) = MEM32(TrailRecord_fade_far(TrailEffect_record(esi)));
		set = 0x12006u;
		scene_2 = TrailEffect_scene(esi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010C317u, 3, scene_2, set, clear);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		count = MEM32(TrailRecord_point_count(TrailEffect_record(esi)));
		scene_2 = TrailEffect_scene(esi);
		vcGeometryTrailSetPointCount(scene_2, count);
		return;
	}
	if (scene == 0u || (scene & ~0xFFFFFFu) != 0u)
	{
		eax_2 = 0u;
		MEM32(eax_2 + 0xE4u) = MEM32(TrailRecord_life(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xE8u) = MEM32(TrailRecord_fade(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xECu) = MEM32(TrailRecord_gap(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF0u) = MEM32(TrailRecord_width(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF4u) = MEM32(TrailRecord_min_distance(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xF8u) = MEM32(TrailRecord_distance_fade(TrailEffect_record(esi)));
		MEM32(eax_2 + 0xFCu) = MEM32(TrailRecord_fade_near(TrailEffect_record(esi)));
		clear = 0u;
		MEM32(eax_2 + 0x100u) = MEM32(TrailRecord_fade_far(TrailEffect_record(esi)));
		set = 0x12006u;
		scene_2 = TrailEffect_scene(esi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010C317u, 3, scene_2, set, clear);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		count = MEM32(TrailRecord_point_count(TrailEffect_record(esi)));
		scene_2 = TrailEffect_scene(esi);
		vcGeometryTrailSetPointCount(scene_2, count);
		return;
	}
	vcObjectCacheHandle = scene;
	eax_2 = MEM32((scene & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(scene >> 16) + 0x6Cu));
	vcObjectCacheData = eax_2;
	MEM32(eax_2 + 0xE4u) = MEM32(TrailRecord_life(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xE8u) = MEM32(TrailRecord_fade(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xECu) = MEM32(TrailRecord_gap(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xF0u) = MEM32(TrailRecord_width(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xF4u) = MEM32(TrailRecord_min_distance(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xF8u) = MEM32(TrailRecord_distance_fade(TrailEffect_record(esi)));
	MEM32(eax_2 + 0xFCu) = MEM32(TrailRecord_fade_near(TrailEffect_record(esi)));
	clear = 0u;
	MEM32(eax_2 + 0x100u) = MEM32(TrailRecord_fade_far(TrailEffect_record(esi)));
	set = 0x12006u;
	scene_2 = TrailEffect_scene(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010C317u, 3, scene_2, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	count = MEM32(TrailRecord_point_count(TrailEffect_record(esi)));
	scene_2 = TrailEffect_scene(esi);
	vcGeometryTrailSetPointCount(scene_2, count);
}

/* Unused: an entry in the middle of TrailEffectCreateSceneObject, from where the record's constants, the
   flags and the point count go to the trail. */
uint32_t TrailEffectUpdateSceneObjectTransform(uint32_t esi)
{
	uint32_t clear = 0, count = 0, eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scene = 0, set = 0;

	eax = vcObjectCacheData;
	MEM32(eax + 0xE4u) = MEM32(TrailRecord_life(TrailEffect_record(esi)));
	MEM32(eax + 0xE8u) = MEM32(TrailRecord_fade(TrailEffect_record(esi)));
	MEM32(eax + 0xECu) = MEM32(TrailRecord_gap(TrailEffect_record(esi)));
	MEM32(eax + 0xF0u) = MEM32(TrailRecord_width(TrailEffect_record(esi)));
	MEM32(eax + 0xF4u) = MEM32(TrailRecord_min_distance(TrailEffect_record(esi)));
	MEM32(eax + 0xF8u) = MEM32(TrailRecord_distance_fade(TrailEffect_record(esi)));
	MEM32(eax + 0xFCu) = MEM32(TrailRecord_fade_near(TrailEffect_record(esi)));
	clear = 0u;
	MEM32(eax + 0x100u) = MEM32(TrailRecord_fade_far(TrailEffect_record(esi)));
	set = 0x12006u;
	scene = TrailEffect_scene(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x0010C317u, 3, scene, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	count = MEM32(TrailRecord_point_count(TrailEffect_record(esi)));
	scene = TrailEffect_scene(esi);
	eax = vcGeometryTrailSetPointCount(scene, count);
	return eax;
}

/* The state machine of the trail effects, the missiles' contrails (Effect 23 to 25) and
   MotionTrailEffect: how their objects answer each message in each state (GameObjectDeliver). Hands back
   whether one was answered. */
uint32_t TrailEffect_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t clear = 0, data_2 = 0, eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0, scene = 0, scene_2 = 0, set = 0, slot = 0, state_2 = 0, state_3 = 0, trail_effect = 0, trail_effect_2 = 0;

	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	state_3 = state;
	if (state_3 != 0x7FFFu)
	{
		if (state_3 == 1u)
		{
			if (GameObjectMessage_id(game_object_message) != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			slot = 0xFFFFFFFFu;
			MEM32(data) = 0u;
			scene_2 = TrailEffect_scene(object);
			parent = 0u;
			handle_2 = scene_2;
			x86_call(vcSceneObjectAttach_entry, 0x0010C42Du, 3, handle_2, parent, slot);
			GameObjectEntry_flags(game_object_entry) |= state_3;
			state_2 = state_3;
			GameObjectEntry_next_state(game_object_entry) = 2;
			return state_2;
		}
		if (state_3 != 2u)
		{
			if (state_3 != 3u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
			{
				eax = 0u;
				return eax;
			}
			handle_2 = handle;
			GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_timer(game_object_entry) = MEM32(TrailRecord_life(TrailEffect_record(object)));
			eax = 1u;
			return eax;
		}
		if (id == 0xFFFBu)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 3;
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		MEM32(data) = 0u;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		trail_effect = object;
		TrailEffectCreateSceneObject(handle, trail_effect);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		trail_effect_2 = object;
		data_2 = data;
		TrailEffectAttachSceneObject(data_2, game_object_entry, trail_effect_2);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFEu)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		scene_2 = TrailEffect_scene(object);
		clear = 0u;
		set = 4u;
		handle_2 = scene_2;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0010C3F6u, 3, handle_2, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = 1u;
		return eax;
	}
	trail_effect = object;
	scene = TrailEffect_scene(trail_effect);
	x86_call(vcObjectRelease_entry, 0x0010C3C7u, 1, scene);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	TrailEffect_scene(trail_effect) = 0u;
	eax = 1u;
	return eax;
}

/* Starts a blast: makes its record's smoke_puffs smoke puffs (SmokeLight02EffectCreateBurst) and its
   explosion effect, plays the next sound of one of its two explosion lists, picked at random, and
   destroys itself. */
void BlastEffectStart(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t object, uint32_t object_handle, uint32_t time)
{
	uint32_t blast_effect = 0, blast_effect_handle = 0, box = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, matrix = 0, node = 0, parent = 0, position = 0, position_2 = 0, record = 0, scale = 0, smoke_puffs = 0, sound_handle = 0, type = 0;
	uint32_t stack = 0, stack_8 = 0, saved_object_handle = 0;
	double f0 = 0;

	saved_object_handle = object_handle;
	BlastEffect_position_BITS(object)[0] = EffectStart_position_BITS(data)[0];
	BlastEffect_position_BITS(object)[1] = EffectStart_position_BITS(data)[1];
	BlastEffect_position_BITS(object)[2] = EffectStart_position_BITS(data)[2];
	BlastEffect_matrix_BITS(object)[0] = EffectStart_matrix_BITS(data)[0];
	BlastEffect_matrix_BITS(object)[1] = EffectStart_matrix_BITS(data)[1];
	BlastEffect_matrix_BITS(object)[2] = EffectStart_matrix_BITS(data)[2];
	edi = object + 0xCu;
	BlastEffect_matrix_BITS(object)[3] = EffectStart_matrix_BITS(data)[3];
	BlastEffect_matrix_BITS(object)[4] = EffectStart_matrix_BITS(data)[4];
	BlastEffect_matrix_BITS(object)[5] = EffectStart_matrix_BITS(data)[5];
	BlastEffect_matrix_BITS(object)[6] = EffectStart_matrix_BITS(data)[6];
	BlastEffect_matrix_BITS(object)[7] = EffectStart_matrix_BITS(data)[7];
	BlastEffect_matrix_BITS(object)[8] = EffectStart_matrix_BITS(data)[8];
	record = BlastEffect_record(object);
	BlastEffect_scale_BITS(object) = EffectStart_scale_BITS(data);
	BlastEffect_time(object) = time;
	blast_effect = object;
	smoke_puffs = BlastRecord_smoke_puffs(record);
	SmokeLight02EffectCreateBurst(ebx, ebp, smoke_puffs, blast_effect, &object, &edi);
	box = 0u;
	matrix = edi;
	position_2 = object;
	scale = 0u;
	node = 0xFFFFFFFFu;
	parent = 0u;
	type = MEM32(MEM32(object + 0x58u));
	EffectCreateInstance(type, parent, node, scale, position_2, matrix, box, &ignored, &ignored_2);
	x86_call(vcRandomUnit_entry, 0x0010C541u, 0);
	ignored_2 = g_ecx;
	f0 = x87_pop();
	stack = object;
	if (!(f0 < 0.5))
		stack_8 = MEM32(object + 0x58u) + 0x50u;
	else
		stack_8 = MEM32(object + 0x58u) + 8u;
	list = stack_8;
	eax = vcObjectListGetNext(list);
	sound_handle = eax;
	position = stack;
	vcSoundPlayAtPoint(sound_handle, position);
	stack = saved_object_handle;
	blast_effect_handle = stack;
	GameObjectDestroy(blast_effect_handle, &ignored, &ignored_2, &ignored_3);
}

/* Sets up a new blast effect: takes its type's BlastRecord into BlastEffect.record. */
void BlastEffectSetRecord(uint32_t object_handle, uint32_t object)
{
	uint32_t eax = 0;

	object_handle = ((int32_t)object_handle >> 11) & 0x7Fu;
	if (object_handle > 4u)
		return;
	switch (object_handle)
	{
	case 0:
		eax = Explosion01BlastEffectRecordGet();
		BlastEffect_record(object) = eax;
		return;
	case 1:
		eax = Explosion01MedBlastEffectRecordGet();
		BlastEffect_record(object) = eax;
		return;
	case 2:
		eax = Explosion01LargeBlastEffectRecordGet();
		BlastEffect_record(object) = eax;
		return;
	case 3:
		eax = CyclopsExplosionBlastEffectRecordGet();
		BlastEffect_record(object) = eax;
		return;
	case 4:
		eax = CrateExplosionBlastEffectRecordGet();
		BlastEffect_record(object) = eax;
		return;
	}
}

/* The blast effects' state machine (Effect 0 to 4): on 0xFFFF picks its type's record
   (BlastEffectSetRecord), on 0xFFF9 starts the blast (BlastEffectStart): the explosion effect of the
   record, its smoke puffs and one of its two sounds. */
uint32_t BlastEffect_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t blast_effect = 0, data_2 = 0, eax = 0, game_object_message = 0, handle = 0, id = 0, object_handle = 0, time_2 = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		blast_effect = object;
		BlastEffectSetRecord(handle, blast_effect);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	blast_effect = object;
	time_2 = time;
	object_handle = handle;
	data_2 = data;
	BlastEffectStart(data_2, ebx, ebp, blast_effect, object_handle, time_2);
	eax = 1u;
	return eax;
}

/* Hands SceneAttachmentCreate the sound list of Effect 85, a type nothing registers: the list is never
   filled. */
uint32_t SceneAttachmentGetTemplate(void)
{
	uint32_t eax = 0;

	eax = SceneAttachmentTemplateSounds_VA;
	return eax;
}

void EffectFamilyRegister_entry(void)
{
	g_edx = EffectFamilyRegister();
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
	SmokeLight02EffectInitState(g_eax, g_ebx, g_ebp, g_esi, ARG32(0), ARG32(2));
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
	g_eax = SmokeLight02Effect_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SmokeLight02EffectCreateBurst(g_ebx, g_ebp, ARG32(0), ARG32(1), &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_out;
	g_edi = edi_out;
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
	g_eax = CyclopsDamageChunkEffect_Startup(g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CyclopsDamageChunkEffect_Register_entry(void)
{
	g_edx = CyclopsDamageChunkEffect_Register(ARG32(0));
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
	g_eax = CharacterDamageChunksLargeWEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksMedWEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksSmallWEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksLargeGEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksMedGEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksSmallGEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksLargeBEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksMedBEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksSmallBEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksLargeEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksMedEffect_Startup(g_esi, g_edi);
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
	g_eax = CharacterDamageChunksSmallEffect_Startup(g_esi, g_edi);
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
	g_eax = Chunk1LargeEffect_Startup(g_esi, g_edi);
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
	g_eax = Chunk1MediumEffect_Startup(g_esi, g_edi);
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
	g_eax = Chunk1SmallEffect_Startup(g_esi, g_edi);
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
	ChunksEffectPiecesSpawn(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChunksEffect_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ChunksEffect_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectAttachChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectAttachChild(g_eax, g_edx, g_ebx, g_ebp, g_esi);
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
	g_eax = AttachedEffectStateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	BlastEffectStart(g_eax, g_ebx, g_ebp, g_esi, ARG32(1), ARG32(2));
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
	g_eax = BlastEffect_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
