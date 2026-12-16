/**
 *    Name:        engine/vcTexture.c
 *    Description: the engine's vcTexture class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Stores a texture stage state value into vcRenderTextureStageStates_VA/D3D__TextureState_VA, sets
   D3D__DirtyFlags, and dispatches special stage states to D3DDevice_SetTextureState_TexCoordIndex,
   D3DDevice_SetTextureState_BorderColor, D3DDevice_SetTextureState_ColorKeyColor and
   D3DDevice_SetTextureState_BumpEnv. */
void TextureStageStateSet(uint32_t stage, uint32_t state)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, stage_2 = 0, state_2 = 0;

	stage_2 = stage;
	state_2 = state;
	edx = stage_2 << 5;
	eax = (edx + state_2) << 2;
	edi = MEM32(eax + vcRenderTextureStageStates_VA);
	if ((int32_t)state_2 < 0xC)
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax + D3D__TextureState_VA) = edi;
		D3D__DirtyFlags = ecx | edx;
		return;
	}
	if (state_2 == 0xCu)
	{
		ecx = D3D__DirtyFlags;
		carry = edi < 0x19u;
		MEM32(edx * 4u + (D3D__TextureState_VA + 0x30u)) = edi;
		D3D__DirtyFlags = ecx | (((eax - eax - carry) & ~0x400Eu) + 0x480Fu);
		return;
	}
	if ((int32_t)state_2 < 0x16)
	{
		ecx = D3DDIRTYFROMTEXTURESTATE(state_2);
		edx = D3D__DirtyFlags;
		MEM32(eax + D3D__TextureState_VA) = edi;
		D3D__DirtyFlags = edx | ecx;
		return;
	}
	if (state_2 == 0x1Cu)
	{
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00116F26u, 2, stage_2, edi);
		return;
	}
	if (state_2 == 0x1Du)
	{
		x86_call(D3DDevice_SetTextureState_BorderColor, 0x00116F35u, 2, stage_2, edi);
		return;
	}
	if (state_2 == 0x1Eu)
	{
		x86_call(D3DDevice_SetTextureState_ColorKeyColor, 0x00116F44u, 2, stage_2, edi);
		return;
	}
	if ((int32_t)state_2 <= 0x1B)
		x86_call(D3DDevice_SetTextureState_BumpEnv, 0x00116F54u, 3, stage_2, state_2, edi);
}

/* Binds the texture at arg0 to stage arg1 with D3DDevice_SetTexture, caches it in 0x23D370, and updates
   the stage color and alpha ops in vcRenderTextureStageStates from the texture's flag bits. */
uint32_t TextureStageBind(uint32_t edx, uint32_t texture, uint32_t stage)
{
	uint16_t flags = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, resource = 0, stage_2 = 0, vc_texture = 0;
	uint32_t texture_3 = 0;

	texture_3 = texture;
	vc_texture = texture;
	resource = 0u;
	edi = 1u;
	ebx = 2u;
	if (vc_texture != 0u)
		resource = vcTexture_resource(vc_texture);
	stage_2 = stage;
	if (TextureStageBound(stage_2) == resource)
		return edx;
	TextureBindCount = TextureBindCount + 1u;
	x86_call(D3DDevice_SetTexture, 0x00117890u, 2, stage_2, resource);
	edx = g_edx;
	vc_texture = texture_3;
	TextureStageBound(stage_2) = resource;
	if (vc_texture != 0u)
	{
		flags = (uint16_t)vcTexture_flags(vc_texture);
		if (((flags >> 8) & 2u) != 0u)
			edi = 3u;
		if (((flags >> 8) & 8u) != 0u)
			ebx = 1u;
	}
	eax = stage_2 << 5;
	if (edi != vcRenderTextureStageStates(eax))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		ecx = D3D__DirtyFlags;
		vcRenderTextureStageStates(eax) = edi;
		D3D__TextureState(eax) = edi;
		D3D__DirtyFlags = ecx | edx;
	}
	if (edi != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x4u)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x4u)) = edi;
		MEM32(eax * 4u + (D3D__TextureState_VA + 0x4u)) = edi;
		D3D__DirtyFlags = ecx | edx;
	}
	if (ebx != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0xCu)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0xCu)) = ebx;
		MEM32(eax * 4u + (D3D__TextureState_VA + 0xCu)) = ebx;
		D3D__DirtyFlags = ecx | edx;
	}
	if (ebx != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x10u)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x10u)) = ebx;
		MEM32(eax * 4u + (D3D__TextureState_VA + 0x10u)) = ebx;
		D3D__DirtyFlags = ecx | edx;
	}
	return edx;
}

/* The create callback of vcTexture: allocates its 0x28 bytes, zeroed, with 1.0 at +0xC. */
uint32_t vcTexture_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00117F39u, 2, 1u, 0x28u);
	eax = g_eax;
	MEM32(eax + 0xCu) = 0x3F800000u;
	return eax;
}

/* The destroy callback of vcTexture: takes its size (+0x20) off the total of texture memory (0x23D4A4),
   lets go of its device resource (TextureReleaseResource) and of each object in its list (+0x10, count
   at +8) and frees the list and the record. */
uint32_t vcTexture_Destroy(uint32_t edx, uint32_t texture)
{
	uint32_t eax = 0, edi = 0, vc_texture = 0;

	vc_texture = texture;
	TextureMemoryUsed = (uint32_t)TextureMemoryUsed - vcTexture_memory_size(vc_texture);
	edx = TextureReleaseResource(edx, vc_texture);
	edi = 0u;
	if (vcTexture_object_count(vc_texture) <= 0)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00117FA0u, 1, vcTexture_objects(vc_texture));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00117FA6u, 1, vc_texture);
		eax = g_eax;
		return eax;
	}
	do
	{
		edx = vcTexture_objects(vc_texture);
		vcObjectRelease(MEM32(edx + edi * 4u));
		edi++;
	} while ((int32_t)edi < vcTexture_object_count(vc_texture));
	g_edx = edx;
	x86_call(crt_free, 0x00117FA0u, 1, vcTexture_objects(vc_texture));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00117FA6u, 1, vc_texture);
	eax = g_eax;
	return eax;
}

/* The collect callback of vcTexture: collects every object in its list (vcObjectCollectChanged) and
   hands back the changed bits it was given with theirs. */
uint32_t vcTexture_Collect(uint32_t texture, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebx = 0, esi = 0, vc_collect_list = 0, vc_texture = 0;

	vc_texture = texture;
	esi = 0u;
	if (vcTexture_object_count(vc_texture) <= 0)
		return changed;
	ebx = changed;
	vc_collect_list = list;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(vcTexture_objects(vc_texture) + esi * 4u), vc_collect_list);
		ebx |= changed_2;
		esi++;
	} while ((int32_t)esi < vcTexture_object_count(vc_texture));
	return ebx;
}

/* Hands back the size of a vcTexture's record: 0x28 bytes and 4 for each object in its list. */
uint32_t vcTexture_GetSize(uint32_t texture)
{
	return vcTexture_object_count(texture) * 4u + 0x28u;
}

/* The reload callback of vcTexture: skips the fixed part of the file (0x40 bytes only before version 7,
   0xC, and 4 from version 6) and reloads each object in its list. Hands back 1. */
uint32_t vcTexture_Reload(uint32_t file, uint32_t version, uint32_t texture)
{
	uint32_t esi = 0, file_2 = 0, vc_texture = 0, version_2 = 0;

	file_2 = file;
	version_2 = version;
	if (version_2 < 7u)
		vcFileSkip(file_2, 0x40u);
	vcFileSkip(file_2, 0xCu);
	if (version_2 >= 6u)
		vcFileSkip(file_2, 4u);
	vc_texture = texture;
	esi = 0u;
	if (vcTexture_object_count(vc_texture) > 0)
	{
		do
		{
			vcObjectReload(file_2, MEM32(vcTexture_objects(vc_texture) + esi * 4u));
			esi++;
		} while ((int32_t)esi < vcTexture_object_count(vc_texture));
	}
	return 1u;
}

/* Copies the NUL-terminated string at arg0 (the startup passes "Media\Textures") into the texture
   directory buffer at 0x23D3A0. */
uint32_t TexturesPathSet(uint32_t path)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0;

	eax = path;
	edx = TexturesPath_VA - eax;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	return eax;
}

/* Returns the object's width field at offset 0x18, using vcObjectCacheHandle and vcObjectCacheData. */
uint32_t vcTextureGetWidth(uint32_t handle)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0x18u);
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return MEM32(0x18u);
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return MEM32(vc_object_cache_data + 0x18u);
}

/* Returns the object's height field at offset 0x1C, using vcObjectCacheHandle and vcObjectCacheData. */
uint32_t vcTextureGetHeight(uint32_t handle)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0x1Cu);
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return MEM32(0x1Cu);
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return MEM32(vc_object_cache_data + 0x1Cu);
}

/* Sets a rectangle from the object's width and height fields by calling vcRectSet. */
void vcTextureGetRect(uint32_t handle, uint32_t rect)
{
	uint32_t eax = 0, handle_2 = 0, rect_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	rect_2 = rect;
	vcRectSet(rect_2, 0u, 0u, MEM32(eax + 0x18u), MEM32(eax + 0x1Cu));
}

/* Releases the texture's frames and allocates the list again with the count given. */
void vcTextureSetFrameCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, edi = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	if (MEM32(esi + 0x10u) == 0u)
	{
		count_2 = count;
		if (count_2 != 0u)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x0011828Au, 2, count_2, 4u);
			eax = g_eax;
			MEM32(esi + 0x10u) = eax;
		}
		MEM32(esi + 8u) = count_2;
		return;
	}
	edi = 0u;
	if ((int32_t)MEM32(esi + 8u) > 0)
	{
		do
		{
			edx = MEM32(esi + 0x10u);
			vcObjectRelease(MEM32(edx + edi * 4u));
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
	}
	g_edx = edx;
	x86_call(crt_free, 0x00118270u, 1, MEM32(esi + 0x10u));
	edx = g_edx;
	MEM32(esi + 0x10u) = 0u;
	count_2 = count;
	if (count_2 != 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0011828Au, 2, count_2, 4u);
		eax = g_eax;
		MEM32(esi + 0x10u) = eax;
	}
	MEM32(esi + 8u) = count_2;
}

/* The handle of the frame given, when bit 1 of the flags argument is set, else of the frame of the time
   given at the texture's frame rate, looping or going back and forth (flag 0x20). */
uint32_t vcTextureGetFrame(uint32_t handle, uint32_t time_ms, uint32_t index, uint8_t flags)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, vc_class = 0;
	double f0 = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vc_class = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			edi = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = MEM32(edi + 8u);
	if (esi == 0u)
		return eax;
	if ((flags & 2u) != 0u)
		return MEM32(MEM32(edi + 0x10u) + index * 4u);
	f0 = (double)(int32_t)time_ms;
	if ((int32_t)time_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(x87_round(f0 * FLOAT_AT(edi + 0xCu)) * 0.033f);
	if ((MEM8(edi) & 0x20u) == 0u)
	{
		eax = x87_ftol(f0);
		edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, esi);
		eax = MEM32(MEM32(edi + 0x10u) + edx * 4u);
		return eax;
	}
	esi--;
	eax = x87_ftol(f0);
	edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, esi * 2u);
	if ((int32_t)esi < (int32_t)edx)
		return MEM32(MEM32(edi + 0x10u) + (esi * 2u - edx) * 4u);
	eax = MEM32(MEM32(edi + 0x10u) + edx * 4u);
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[68];
	uint32_t handle;
	uint32_t at_48;
	uint32_t at_4C[5];
} vcTexture_Load_Locals;

/* The vcTexture class load: hands back 0 for a file older than version 4; otherwise reads its flags, its
   settings and the count of its objects (sizing its list with vcTextureSetFrameCount), loads each object
   of the list, then reads its pixels (vcObjectLoadChunk) and adds its memory_size to TextureMemoryUsed.
   Hands back 1, 0 when the pixels are not there. */
uint32_t vcTexture_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcTexture_Load_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, object_handle = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (vcTexture_Load_Locals *)XBOX_PTR(frame);
	local->handle = arg0;
	local->at_48 = arg1;
	local->at_4C[0] = arg2;
	local->at_4C[1] = arg3;
	local->at_4C[2] = arg4;
	local->at_4C[3] = arg5;
	local->at_4C[4] = arg6;
	ebp = local->at_4C[0];
	if (ebp < 4u)
	{
		g_esp = g_esp + 0x60u;
		return 0u;
	}
	edi = local->at_48;
	if (ebp < 7u)
		vcFileReadBytes(edi, frame, 0x40u);
	esi = local->at_4C[1];
	vcFileReadU32(edi, esi);
	vcFileReadU32(edi, esi + 4u);
	vcFileReadU32(edi, frame + 0x4Cu);
	edx = g_edx;
	vcTextureSetFrameCount(edx, local->handle, local->at_4C[0]);
	if (ebp >= 6u)
		vcFileReadU32(edi, esi + 0xCu);
	ebx = 0u;
	if ((int32_t)MEM32(esi + 8u) > 0)
	{
		do
		{
			object_handle = vcObjectLoad(edi);
			MEM32(MEM32(esi + 0x10u) + ebx * 4u) = object_handle;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(esi + 8u));
	}
	if (ebp < 6u)
	{
		eax = MEM32(esi + 8u);
		MEM32(esi + 0xCu) = 0x3F800000u;
		if (eax != 0u)
			MEM32(esi) = MEM32(esi) | 0x10u;
	}
	eax = vcObjectLoadChunk(edi, local->handle);
	if (eax != 0u)
	{
		TextureMemoryUsed = TextureMemoryUsed + MEM32(esi + 0x20u);
		g_esp = g_esp + 0x60u;
		return 1u;
	}
	g_esp = g_esp + 0x60u;
	return eax;
}

/* Returns the object cache data for the entry that vcTextureGetFrame selects at time arg1, resolving its
   handle through vcClassByType. */
uint32_t vcTextureGetFrameData(uint32_t handle, uint32_t time_ms, uint32_t index, uint8_t flags)
{
	uint32_t vc_object_cache_data = 0, vc_object_cache_handle = 0;

	flags = (uint8_t)flags;
	vc_object_cache_handle = vcTextureGetFrame(handle, time_ms, index, flags);
	if (vc_object_cache_handle == vcObjectCacheHandle)
		return vcObjectCacheData;
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
		return 0u;
	vcObjectCacheHandle = vc_object_cache_handle;
	vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return vc_object_cache_data;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C;
	uint8_t gap_10[16];
	uint32_t at_20;
} TextureStageTransformSet_Locals;

/* Builds a rotation/translation matrix with Matrix4x4FromRotationAndTranslation, multiplies it into the
   given matrix with Matrix4MultiplyAffine, and sets the two 0.5 scale fields at +0x30/+0x34. */
void TextureStageTransformSet(uint32_t out, uint32_t matrix)
{
	TextureStageTransformSet_Locals *local = NULL;
	uint32_t frame = 0;
	uint32_t matrix_2 = 0;

	g_esp = g_esp - 0x8Cu;
	frame = g_esp;
	local = (TextureStageTransformSet_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
	Matrix4x4Identity(frame + 0xCu);
	local->at_0[2] = 0u;
	local->at_0[1] = 0u;
	local->at_0[0] = 0u;
	local->at_C = 0x3F000000u;
	local->at_20 = 0xBF000000u;
	Matrix4x4FromRotationAndTranslation(frame + 0x4Cu, matrix_2, frame);
	Matrix4MultiplyAffine(out, frame + 0x4Cu, frame + 0xCu);
	MEM32(out + 0x30u) = 0x3F000000u;
	MEM32(out + 0x34u) = 0x3F000000u;
	g_esp = g_esp + 0x8Cu;
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t at_8;
	uint8_t gap_C[4];
	uint32_t at_10[3];
	uint32_t at_1C[4];
} vcTexture_LoadChunk_Locals;

/* The vcTexture class's chunk load: unless the texture's pixels are already there, reads its width,
   height, mip level count and format, makes the device texture (D3DDevice_CreateTexture2) and reads each
   level's bytes into it, adding them up into memory_size; keeps the texture in resource. Hands back 0
   when the device does not make it. */
uint32_t vcTexture_LoadChunk(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcTexture_LoadChunk_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t saved_eax = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (vcTexture_LoadChunk_Locals *)XBOX_PTR(frame);
	local->at_10[0] = arg0;
	local->at_10[1] = arg1;
	local->at_10[2] = arg2;
	local->at_1C[0] = arg3;
	local->at_1C[1] = arg4;
	local->at_1C[2] = arg5;
	local->at_1C[3] = arg6;
	edi = local->at_1C[0];
	if (MEM32(edi + 8u) != 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return 1u;
	}
	esi = local->at_10[1];
	ebp = edi + 0x18u;
	vcFileReadU32(esi, ebp);
	vcFileReadU32(esi, edi + 0x1Cu);
	ebx = edi + 0x14u;
	vcFileReadU32(esi, ebx);
	vcFileReadU32(esi, frame);
	edx = local->at_0;
	g_edx = edx;
	eax = x86_call(D3DDevice_CreateTexture2, 0x0013EBF7u, 7, MEM32(ebp), MEM32(edi + 0x1Cu), 1u, MEM32(ebx), 0u, edx, 3u);
	ebp = 0u;
	saved_eax = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return 0u;
	}
	t1 = MEM32(ebx);
	MEM32(edi + 0x20u) = ebp;
	if ((int32_t)t1 > 0)
	{
		do
		{
			x86_call(D3DTexture_LockRect, 0x0013EC23u, 5, eax, ebp, frame + 4u, 0u, 0u);
			vcFileReadU32(esi, frame + 0x1Cu);
			vcFileReadIfOpen(esi, local->at_8, local->at_1C[0]);
			MEM32(edi + 0x20u) = MEM32(edi + 0x20u) + local->at_1C[0];
			t2 = MEM32(ebx);
			eax = saved_eax;
			ebp++;
		} while ((int32_t)ebp < (int32_t)t2);
	}
	MEM32(edi + 0x24u) = eax;
	g_esp = g_esp + 0x2Cu;
	return 1u;
}

/* Releases the D3D resource stored at offset 0x24 of the texture with D3DResource_Release and clears
   that field to zero. */
uint32_t TextureReleaseResource(uint32_t edx, uint32_t object)
{
	uint32_t resource = 0, vc_texture = 0;

	vc_texture = object;
	resource = vcTexture_resource(vc_texture);
	if (resource != 0u)
	{
		g_edx = edx;
		x86_call(D3DResource_Release, 0x0013EC82u, 1, resource);
		edx = g_edx;
	}
	vcTexture_resource(vc_texture) = 0u;
	return edx;
}

void TextureStageStateSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TextureStageStateSet(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextureStageBind_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = TextureStageBind(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTexture_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTexture_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTexture_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTexture_GetSize_entry(void)
{
	g_eax = vcTexture_GetSize(ARG32(1));
	g_esp += 4u;
}

void vcTexture_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TexturesPathSet_entry(void)
{
	g_eax = TexturesPathSet(ARG32(0));
	g_esp += 4u;
}

void vcTextureGetWidth_entry(void)
{
	g_eax = vcTextureGetWidth(ARG32(0));
	g_esp += 4u;
}

void vcTextureGetHeight_entry(void)
{
	g_eax = vcTextureGetHeight(ARG32(0));
	g_esp += 4u;
}

void vcTextureGetRect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcTextureGetRect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTextureSetFrameCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcTextureSetFrameCount(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTextureGetFrame_entry(void)
{
	g_eax = vcTextureGetFrame(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void vcTexture_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTextureGetFrameData_entry(void)
{
	g_eax = vcTextureGetFrameData(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TextureStageTransformSet_entry(void)
{
	TextureStageTransformSet(g_esi, ARG32(0));
	g_esp += 4u;
}

void vcTexture_LoadChunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTexture_LoadChunk(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextureReleaseResource_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = TextureReleaseResource(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
