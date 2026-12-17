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
	uint32_t dirty_bit = 0, dirty_bits = 0, dirty_flags = 0, dirty_flags_2 = 0, stage_2 = 0, stage_offset = 0, state_2 = 0, state_offset = 0, value = 0;

	stage_2 = stage;
	state_2 = state;
	stage_offset = stage_2 << 5;
	state_offset = (stage_offset + state_2) << 2;
	value = MEM32(state_offset + vcRenderTextureStageStates_VA);
	if ((int32_t)state_2 < 0xC)
	{
		dirty_bit = shl32(1u, (int)(stage_2 & 0x1Fu));
		dirty_flags = D3D__DirtyFlags;
		MEM32(state_offset + D3D__TextureState_VA) = value;
		D3D__DirtyFlags = dirty_flags | dirty_bit;
		return;
	}
	if (state_2 == 0xCu)
	{
		dirty_flags = D3D__DirtyFlags;
		carry = value < 0x19u;
		MEM32(stage_offset * 4u + (D3D__TextureState_VA + 0x30u)) = value;
		D3D__DirtyFlags = dirty_flags | (((state_offset - state_offset - carry) & ~0x400Eu) + 0x480Fu);
		return;
	}
	if ((int32_t)state_2 < 0x16)
	{
		dirty_bits = D3DDIRTYFROMTEXTURESTATE(state_2);
		dirty_flags_2 = D3D__DirtyFlags;
		MEM32(state_offset + D3D__TextureState_VA) = value;
		D3D__DirtyFlags = dirty_flags_2 | dirty_bits;
		return;
	}
	if (state_2 == 0x1Cu)
	{
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00116F26u, 2, stage_2, value);
		return;
	}
	if (state_2 == 0x1Du)
	{
		x86_call(D3DDevice_SetTextureState_BorderColor, 0x00116F35u, 2, stage_2, value);
		return;
	}
	if (state_2 == 0x1Eu)
	{
		x86_call(D3DDevice_SetTextureState_ColorKeyColor, 0x00116F44u, 2, stage_2, value);
		return;
	}
	if ((int32_t)state_2 <= 0x1B)
		x86_call(D3DDevice_SetTextureState_BumpEnv, 0x00116F54u, 3, stage_2, state_2, value);
}

/* Binds the texture at arg0 to stage arg1 with D3DDevice_SetTexture, caches it in 0x23D370, and updates
   the stage color and alpha ops in vcRenderTextureStageStates from the texture's flag bits. */
uint32_t TextureStageBind(uint32_t edx, uint32_t texture, uint32_t stage)
{
	uint16_t flags = 0;
	uint32_t address_mode = 0, dirty_flags = 0, filter_mode = 0, resource = 0, stage_2 = 0, stage_offset = 0, vc_texture = 0;
	uint32_t texture_3 = 0;

	texture_3 = texture;
	vc_texture = texture;
	resource = 0u;
	address_mode = 1u;
	filter_mode = 2u;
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
			address_mode = 3u;
		if (((flags >> 8) & 8u) != 0u)
			filter_mode = 1u;
	}
	stage_offset = stage_2 << 5;
	if (address_mode != vcRenderTextureStageStates(stage_offset))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		dirty_flags = D3D__DirtyFlags;
		vcRenderTextureStageStates(stage_offset) = address_mode;
		D3D__TextureState(stage_offset) = address_mode;
		D3D__DirtyFlags = dirty_flags | edx;
	}
	if (address_mode != MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0x4u)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		dirty_flags = D3D__DirtyFlags;
		MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0x4u)) = address_mode;
		MEM32(stage_offset * 4u + (D3D__TextureState_VA + 0x4u)) = address_mode;
		D3D__DirtyFlags = dirty_flags | edx;
	}
	if (filter_mode != MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0xCu)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		dirty_flags = D3D__DirtyFlags;
		MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0xCu)) = filter_mode;
		MEM32(stage_offset * 4u + (D3D__TextureState_VA + 0xCu)) = filter_mode;
		D3D__DirtyFlags = dirty_flags | edx;
	}
	if (filter_mode != MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0x10u)))
	{
		edx = shl32(1u, (int)(stage_2 & 0x1Fu));
		dirty_flags = D3D__DirtyFlags;
		MEM32(stage_offset * 4u + (vcRenderTextureStageStates_VA + 0x10u)) = filter_mode;
		MEM32(stage_offset * 4u + (D3D__TextureState_VA + 0x10u)) = filter_mode;
		D3D__DirtyFlags = dirty_flags | edx;
	}
	return edx;
}

/* The create callback of vcTexture: allocates its 0x28 bytes, zeroed, with 1.0 at +0xC. */
uint32_t vcTexture_Create(uint32_t edx)
{
	uint32_t vc_texture = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00117F39u, 2, 1u, 0x28u);
	vc_texture = g_eax;
	MEM32(vc_texture + 0xCu) = 0x3F800000u;
	return vc_texture;
}

/* The destroy callback of vcTexture: takes its size (+0x20) off the total of texture memory (0x23D4A4),
   lets go of its device resource (TextureReleaseResource) and of each object in its list (+0x10, count
   at +8) and frees the list and the record. */
uint32_t vcTexture_Destroy(uint32_t edx, uint32_t texture)
{
	uint32_t freed = 0, i = 0, vc_texture = 0;

	vc_texture = texture;
	TextureMemoryUsed = (uint32_t)TextureMemoryUsed - vcTexture_memory_size(vc_texture);
	edx = TextureReleaseResource(edx, vc_texture);
	i = 0u;
	if (vcTexture_object_count(vc_texture) <= 0)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00117FA0u, 1, vcTexture_objects(vc_texture));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00117FA6u, 1, vc_texture);
		freed = g_eax;
		return freed;
	}
	do
	{
		edx = vcTexture_objects(vc_texture);
		vcObjectRelease(MEM32(edx + i * 4u));
		i++;
	} while ((int32_t)i < vcTexture_object_count(vc_texture));
	g_edx = edx;
	x86_call(crt_free, 0x00117FA0u, 1, vcTexture_objects(vc_texture));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00117FA6u, 1, vc_texture);
	freed = g_eax;
	return freed;
}

/* The collect callback of vcTexture: collects every object in its list (vcObjectCollectChanged) and
   hands back the changed bits it was given with theirs. */
uint32_t vcTexture_Collect(uint32_t texture, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, i = 0, result = 0, vc_collect_list = 0, vc_texture = 0;

	vc_texture = texture;
	i = 0u;
	if (vcTexture_object_count(vc_texture) <= 0)
		return changed;
	changed_bits = changed;
	vc_collect_list = list;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(vcTexture_objects(vc_texture) + i * 4u), vc_collect_list);
		changed_bits |= changed_2;
		i++;
	} while ((int32_t)i < vcTexture_object_count(vc_texture));
	result = changed_bits;
	return result;
}

/* Hands back the size of a vcTexture's record: 0x28 bytes and 4 for each object in its list. */
uint32_t vcTexture_GetSize(uint32_t texture)
{
	uint32_t size = 0;

	size = vcTexture_object_count(texture) * 4u + 0x28u;
	return size;
}

/* The reload callback of vcTexture: skips the fixed part of the file (0x40 bytes only before version 7,
   0xC, and 4 from version 6) and reloads each object in its list. Hands back 1. */
uint32_t vcTexture_Reload(uint32_t file, uint32_t version, uint32_t texture)
{
	uint32_t file_2 = 0, i = 0, vc_texture = 0, version_2 = 0;

	file_2 = file;
	version_2 = version;
	if (version_2 < 7u)
		vcFileSkip(file_2, 0x40u);
	vcFileSkip(file_2, 0xCu);
	if (version_2 >= 6u)
		vcFileSkip(file_2, 4u);
	vc_texture = texture;
	i = 0u;
	if (vcTexture_object_count(vc_texture) > 0)
	{
		do
		{
			vcObjectReload(file_2, MEM32(vcTexture_objects(vc_texture) + i * 4u));
			i++;
		} while ((int32_t)i < vcTexture_object_count(vc_texture));
	}
	return 1u;
}

/* Copies the NUL-terminated string at arg0 (the startup passes "Media\Textures") into the texture
   directory buffer at 0x23D3A0. */
uint32_t TexturesPathSet(uint32_t path)
{
	uint8_t character = 0;
	uint32_t destination_offset = 0, path_ptr = 0;

	path_ptr = path;
	destination_offset = TexturesPath_VA - path_ptr;
	do
	{
		character = MEM8(path_ptr);
		MEM8(destination_offset + path_ptr) = character;
		path_ptr++;
	} while (character != 0u);
	return path_ptr;
}

/* Returns the object's width field at offset 0x18, using vcObjectCacheHandle and vcObjectCacheData. */
uint32_t vcTextureGetWidth(uint32_t handle)
{
	uint32_t vc_texture = 0, vc_texture_handle = 0, width = 0;

	vc_texture_handle = handle;
	if (vc_texture_handle == vcObjectCacheHandle)
		return vcTexture_width(vcObjectCacheData);
	if (vc_texture_handle == 0u || (vc_texture_handle & ~0xFFFFFFu) != 0u)
	{
		width = MEM32(0x18u);
		return width;
	}
	vcObjectCacheHandle = vc_texture_handle;
	vc_texture = MEM32((vc_texture_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_texture_handle >> 16)));
	vcObjectCacheData = vc_texture;
	return vcTexture_width(vc_texture);
}

/* Returns the object's height field at offset 0x1C, using vcObjectCacheHandle and vcObjectCacheData. */
uint32_t vcTextureGetHeight(uint32_t handle)
{
	uint32_t height = 0, vc_texture = 0, vc_texture_handle = 0;

	vc_texture_handle = handle;
	if (vc_texture_handle == vcObjectCacheHandle)
		return vcTexture_height(vcObjectCacheData);
	if (vc_texture_handle == 0u || (vc_texture_handle & ~0xFFFFFFu) != 0u)
	{
		height = MEM32(0x1Cu);
		return height;
	}
	vcObjectCacheHandle = vc_texture_handle;
	vc_texture = MEM32((vc_texture_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_texture_handle >> 16)));
	vcObjectCacheData = vc_texture;
	return vcTexture_height(vc_texture);
}

/* Sets a rectangle from the object's width and height fields by calling vcRectSet. */
void vcTextureGetRect(uint32_t handle, uint32_t rect)
{
	uint32_t rect_2 = 0, vc_texture = 0, vc_texture_handle = 0;

	vc_texture_handle = handle;
	if (vc_texture_handle != vcObjectCacheHandle)
	{
		if (vc_texture_handle == 0u || (vc_texture_handle & ~0xFFFFFFu) != 0u)
			vc_texture = 0u;
		else
		{
			vcObjectCacheHandle = vc_texture_handle;
			vc_texture = MEM32((vc_texture_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_texture_handle >> 16)));
			vcObjectCacheData = vc_texture;
		}
	}
	else
		vc_texture = vcObjectCacheData;
	rect_2 = rect;
	vcRectSet(rect_2, 0u, 0u, vcTexture_width(vc_texture), vcTexture_height(vc_texture));
}

/* Releases the texture's frames and allocates the list again with the count given. */
void vcTextureSetFrameCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, i = 0, objects = 0, vc_texture = 0, vc_texture_2 = 0, vc_texture_handle = 0;

	vc_texture_handle = handle;
	if (vc_texture_handle != vcObjectCacheHandle)
	{
		if (vc_texture_handle == 0u || (vc_texture_handle & ~0xFFFFFFu) != 0u)
			vc_texture_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_texture_handle;
			edx = vcClassByType(vc_texture_handle >> 16);
			vc_texture = MEM32((vc_texture_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_texture;
			vc_texture_2 = vc_texture;
		}
	}
	else
		vc_texture_2 = vcObjectCacheData;
	if (vcTexture_objects(vc_texture_2) == 0u)
	{
		count_2 = count;
		if (count_2 != 0u)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x0011828Au, 2, count_2, 4u);
			objects = g_eax;
			vcTexture_objects(vc_texture_2) = objects;
		}
		vcTexture_object_count(vc_texture_2) = count_2;
		return;
	}
	i = 0u;
	if (vcTexture_object_count(vc_texture_2) > 0)
	{
		do
		{
			edx = vcTexture_objects(vc_texture_2);
			vcObjectRelease(MEM32(edx + i * 4u));
			i++;
		} while ((int32_t)i < vcTexture_object_count(vc_texture_2));
	}
	g_edx = edx;
	x86_call(crt_free, 0x00118270u, 1, vcTexture_objects(vc_texture_2));
	edx = g_edx;
	vcTexture_objects(vc_texture_2) = 0u;
	count_2 = count;
	if (count_2 != 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0011828Au, 2, count_2, 4u);
		objects = g_eax;
		vcTexture_objects(vc_texture_2) = objects;
	}
	vcTexture_object_count(vc_texture_2) = count_2;
}

/* The handle of the frame given, when bit 1 of the flags argument is set, else of the frame of the time
   given at the texture's frame rate, looping or going back and forth (flag 0x20). */
uint32_t vcTextureGetFrame(uint32_t handle, uint32_t time_ms, uint32_t index, uint8_t flags)
{
	uint32_t frame_count = 0, frame_handle = 0, frame_index = 0, frame_number = 0, texture_handle = 0, vc_class = 0, vc_texture = 0;
	double f0 = 0;

	texture_handle = handle;
	if (texture_handle != vcObjectCacheHandle)
	{
		if (texture_handle == 0u || (texture_handle & ~0xFFFFFFu) != 0u)
			vc_texture = 0u;
		else
		{
			vc_class = vcClassByType(texture_handle >> 16);
			vcObjectCacheHandle = texture_handle;
			vc_texture = MEM32((texture_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_texture;
		}
	}
	else
		vc_texture = vcObjectCacheData;
	frame_count = vcTexture_object_count(vc_texture);
	if (frame_count == 0u)
		return texture_handle;
	if ((flags & 2u) != 0u)
	{
		frame_handle = MEM32(vcTexture_objects(vc_texture) + index * 4u);
		return frame_handle;
	}
	f0 = (double)(int32_t)time_ms;
	if ((int32_t)time_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(x87_round(f0 * (double)vcTexture_frame_rate(vc_texture)) * 0.033f);
	if ((MEM8(vcTexture_flags_VA(vc_texture)) & 0x20u) == 0u)
	{
		frame_number = x87_ftol(f0);
		frame_index = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, frame_count);
		texture_handle = MEM32(vcTexture_objects(vc_texture) + frame_index * 4u);
		return texture_handle;
	}
	frame_count--;
	frame_number = x87_ftol(f0);
	frame_index = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, frame_count * 2u);
	if ((int32_t)frame_count < (int32_t)frame_index)
	{
		frame_handle = MEM32(vcTexture_objects(vc_texture) + (frame_count * 2u - frame_index) * 4u);
		return frame_handle;
	}
	texture_handle = MEM32(vcTexture_objects(vc_texture) + frame_index * 4u);
	return texture_handle;
}

typedef volatile struct
{
	uint8_t gap_0[68];
	uint32_t handle;    /* the handle of a vcTexture */
	uint32_t file;
	uint32_t at_4C;
	uint32_t texture;    /* vcTexture * */
	uint32_t at_54[3];
} vcTexture_Load_Locals;

/* The vcTexture class load: hands back 0 for a file older than version 4; otherwise reads its flags, its
   settings and the count of its objects (sizing its list with vcTextureSetFrameCount), loads each object
   of the list, then reads its pixels (vcObjectLoadChunk) and adds its memory_size to TextureMemoryUsed.
   Hands back 1, 0 when the pixels are not there. */
uint32_t vcTexture_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t texture, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcTexture_Load_Locals *local = NULL;
	uint32_t chunk_loaded = 0, edx = 0, file_2 = 0, frame = 0, i = 0, object_count = 0, object_handle = 0, result = 0, texture_2 = 0, version_number = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (vcTexture_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->at_4C = version;
	local->texture = texture;
	local->at_54[0] = arg4;
	local->at_54[1] = arg5;
	local->at_54[2] = arg6;
	version_number = local->at_4C;
	if (version_number < 4u)
	{
		result = 0u;
		g_esp = g_esp + 0x60u;
		return result;
	}
	file_2 = local->file;
	if (version_number < 7u)
		vcFileReadBytes(file_2, frame, 0x40u);
	texture_2 = local->texture;
	vcFileReadU32(file_2, texture_2);
	vcFileReadU32(file_2, texture_2 + 4u);
	vcFileReadU32(file_2, frame + 0x4Cu);
	edx = g_edx;
	vcTextureSetFrameCount(edx, local->handle, local->at_4C);
	if (version_number >= 6u)
		vcFileReadU32(file_2, texture_2 + 0xCu);
	i = 0u;
	if (vcTexture_object_count(texture_2) > 0)
	{
		do
		{
			object_handle = vcObjectLoad(file_2);
			MEM32(vcTexture_objects(texture_2) + i * 4u) = object_handle;
			i++;
		} while ((int32_t)i < vcTexture_object_count(texture_2));
	}
	if (version_number < 6u)
	{
		object_count = vcTexture_object_count(texture_2);
		vcTexture_frame_rate(texture_2) = 1.0;
		if (object_count != 0u)
			vcTexture_flags(texture_2) |= 0x10u;
	}
	chunk_loaded = vcObjectLoadChunk(file_2, local->handle);
	if (chunk_loaded != 0u)
	{
		TextureMemoryUsed = (uint32_t)TextureMemoryUsed + vcTexture_memory_size(texture_2);
		result = 1u;
		g_esp = g_esp + 0x60u;
		return result;
	}
	g_esp = g_esp + 0x60u;
	return chunk_loaded;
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
	uint32_t translation_x;
	uint32_t translation_y;
	uint32_t translation_z;
	uint32_t matrix_xx;
	uint8_t gap_10[16];
	uint32_t matrix_yy;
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
	local->translation_z = 0u;
	local->translation_y = 0u;
	local->translation_x = 0u;
	local->matrix_xx = 0x3F000000u;
	local->matrix_yy = 0xBF000000u;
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
	uint32_t handle;    /* the handle of a vcTexture */
	uint32_t file;
	uint32_t version;
	uint32_t at_1C[4];
} vcTexture_LoadChunk_Locals;

/* The vcTexture class's chunk load: unless the texture's pixels are already there, reads its width,
   height, mip level count and format, makes the device texture (D3DDevice_CreateTexture2) and reads each
   level's bytes into it, adding them up into memory_size; keeps the texture in resource. Hands back 0
   when the device does not make it. */
uint32_t vcTexture_LoadChunk(uint32_t handle, uint32_t file, uint32_t version, uint32_t texture, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcTexture_LoadChunk_Locals *local = NULL;
	uint32_t file_2 = 0, format = 0, frame = 0, i = 0, mip_levels_ptr = 0, resource_2 = 0, result = 0, vc_texture = 0, width_ptr = 0;
	uint32_t resource_3 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (vcTexture_LoadChunk_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_1C[0] = texture;
	local->at_1C[1] = arg4;
	local->at_1C[2] = arg5;
	local->at_1C[3] = arg6;
	vc_texture = local->at_1C[0];
	if ((uint32_t)vcTexture_object_count(vc_texture) != 0u)
	{
		result = 1u;
		g_esp = g_esp + 0x2Cu;
		return result;
	}
	file_2 = local->file;
	width_ptr = vc_texture + 0x18u;
	vcFileReadU32(file_2, width_ptr);
	vcFileReadU32(file_2, vc_texture + 0x1Cu);
	mip_levels_ptr = vc_texture + 0x14u;
	vcFileReadU32(file_2, mip_levels_ptr);
	vcFileReadU32(file_2, frame);
	format = local->at_0;
	g_edx = format;
	resource_2 = x86_call(D3DDevice_CreateTexture2, 0x0013EBF7u, 7, MEM32(width_ptr), vcTexture_height(vc_texture), 1u, MEM32(mip_levels_ptr), 0u, format, 3u);
	i = 0u;
	resource_3 = resource_2;
	if (resource_2 == 0u)
	{
		result = 0u;
		g_esp = g_esp + 0x2Cu;
		return result;
	}
	t1 = MEM32(mip_levels_ptr);
	vcTexture_memory_size(vc_texture) = i;
	if ((int32_t)t1 > 0)
	{
		do
		{
			x86_call(D3DTexture_LockRect, 0x0013EC23u, 5, resource_2, i, frame + 4u, 0u, 0u);
			vcFileReadU32(file_2, frame + 0x1Cu);
			vcFileReadIfOpen(file_2, local->at_8, local->at_1C[0]);
			vcTexture_memory_size(vc_texture) += local->at_1C[0];
			t2 = MEM32(mip_levels_ptr);
			resource_2 = resource_3;
			i++;
		} while ((int32_t)i < (int32_t)t2);
	}
	vcTexture_resource(vc_texture) = resource_2;
	result = 1u;
	g_esp = g_esp + 0x2Cu;
	return result;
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
