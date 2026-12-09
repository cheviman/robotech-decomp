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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	ecx = stage;
	esi = state;
	edx = ecx << 5;
	eax = (edx + esi) << 2;
	edi = MEM32(eax + vcRenderTextureStageStates_VA);
	if ((int32_t)esi < 0xC)
	{
		edx = shl32(1u, (int)(ecx & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax + D3D__TextureState_VA) = edi;
		D3D__DirtyFlags = ecx | edx;
		return;
	}
	if (esi == 0xCu)
	{
		ecx = D3D__DirtyFlags;
		carry = edi < 0x19u;
		MEM32(edx * 4u + (D3D__TextureState_VA + 0x30u)) = edi;
		D3D__DirtyFlags = ecx | (((eax - eax - carry) & ~0x400Eu) + 0x480Fu);
		return;
	}
	if ((int32_t)esi < 0x16)
	{
		ecx = D3DDIRTYFROMTEXTURESTATE(esi);
		edx = D3D__DirtyFlags;
		MEM32(eax + D3D__TextureState_VA) = edi;
		D3D__DirtyFlags = edx | ecx;
		return;
	}
	if (esi == 0x1Cu)
	{
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00116F26u, 2, ecx, edi);
		return;
	}
	if (esi == 0x1Du)
	{
		x86_call(D3DDevice_SetTextureState_BorderColor, 0x00116F35u, 2, ecx, edi);
		return;
	}
	if (esi == 0x1Eu)
	{
		x86_call(D3DDevice_SetTextureState_ColorKeyColor, 0x00116F44u, 2, ecx, edi);
		return;
	}
	if ((int32_t)esi <= 0x1B)
		x86_call(D3DDevice_SetTextureState_BumpEnv, 0x00116F54u, 3, ecx, esi, edi);
}

/* Binds the texture at arg0 to stage arg1 with D3DDevice_SetTexture, caches it in 0x23D370, and updates
   the stage color and alpha ops in vcRenderTextureStageStates from the texture's flag bits. */
uint32_t TextureStageBind(uint32_t edx, uint32_t texture, uint32_t stage)
{
	uint16_t flags = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, vc_texture = 0;
	uint32_t saved_texture = 0;

	saved_texture = texture;
	vc_texture = texture;
	ebp = 0u;
	edi = 1u;
	ebx = 2u;
	if (vc_texture != 0u)
		ebp = vcTexture_resource(vc_texture);
	esi = stage;
	if (TextureStageBound(esi) == ebp)
		return edx;
	TextureBindCount = TextureBindCount + 1u;
	x86_call(D3DDevice_SetTexture, 0x00117890u, 2, esi, ebp);
	edx = g_edx;
	vc_texture = saved_texture;
	TextureStageBound(esi) = ebp;
	if (vc_texture != 0u)
	{
		flags = (uint16_t)vcTexture_flags(vc_texture);
		if (((flags >> 8) & 2u) != 0u)
			edi = 3u;
		if (((flags >> 8) & 8u) != 0u)
			ebx = 1u;
	}
	eax = esi << 5;
	if (edi != vcRenderTextureStageStates(eax))
	{
		edx = shl32(1u, (int)(esi & 0x1Fu));
		ecx = D3D__DirtyFlags;
		vcRenderTextureStageStates(eax) = edi;
		D3D__TextureState(eax) = edi;
		D3D__DirtyFlags = ecx | edx;
	}
	if (edi != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x4u)))
	{
		edx = shl32(1u, (int)(esi & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x4u)) = edi;
		MEM32(eax * 4u + (D3D__TextureState_VA + 0x4u)) = edi;
		D3D__DirtyFlags = ecx | edx;
	}
	if (ebx != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0xCu)))
	{
		edx = shl32(1u, (int)(esi & 0x1Fu));
		ecx = D3D__DirtyFlags;
		MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0xCu)) = ebx;
		MEM32(eax * 4u + (D3D__TextureState_VA + 0xCu)) = ebx;
		D3D__DirtyFlags = ecx | edx;
	}
	if (ebx != MEM32(eax * 4u + (vcRenderTextureStageStates_VA + 0x10u)))
	{
		edx = shl32(1u, (int)(esi & 0x1Fu));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, vc_texture = 0;

	vc_texture = texture;
	esi = 0u;
	if (vcTexture_object_count(vc_texture) <= 0)
		return changed;
	ebx = changed;
	ebp = list;
	do
	{
		eax = vcObjectCollectChanged(MEM32(vcTexture_objects(vc_texture) + esi * 4u), ebp);
		ebx |= eax;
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
	uint32_t ebx = 0, esi = 0, vc_texture = 0;
	uint32_t saved_texture = 0;

	saved_texture = texture;
	ebx = file;
	esi = version;
	if (esi < 7u)
		vcFileSkip(ebx, 0x40u);
	vcFileSkip(ebx, 0xCu);
	if (esi >= 6u)
		vcFileSkip(ebx, 4u);
	vc_texture = saved_texture;
	esi = 0u;
	if (vcTexture_object_count(vc_texture) > 0)
	{
		do
		{
			vcObjectReload(ebx, MEM32(vcTexture_objects(vc_texture) + esi * 4u));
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
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0x18u);
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return MEM32(0x18u);
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	return MEM32(eax + 0x18u);
}

/* Returns the object's height field at offset 0x1C, using vcObjectCacheHandle and vcObjectCacheData. */
uint32_t vcTextureGetHeight(uint32_t handle)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0x1Cu);
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return MEM32(0x1Cu);
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	return MEM32(eax + 0x1Cu);
}

/* Sets a rectangle from the object's width and height fields by calling vcRectSet. */
void vcTextureGetRect(uint32_t handle, uint32_t rect)
{
	uint32_t eax = 0, ecx = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	ecx = rect;
	vcRectSet(ecx, 0u, 0u, MEM32(eax + 0x18u), MEM32(eax + 0x1Cu));
}

/* Releases the texture's frames and allocates the list again with the count given. */
void vcTextureSetFrameCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t eax = 0, edi = 0, esi = 0;
	uint32_t saved_count = 0;

	saved_count = count;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = vcClassByType(eax >> 16);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	if (MEM32(esi + 0x10u) == 0u)
	{
		edi = saved_count;
		if (edi != 0u)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x0011828Au, 2, edi, 4u);
			eax = g_eax;
			MEM32(esi + 0x10u) = eax;
		}
		MEM32(esi + 8u) = edi;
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
	edi = saved_count;
	if (edi != 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0011828Au, 2, edi, 4u);
		eax = g_eax;
		MEM32(esi + 0x10u) = eax;
	}
	MEM32(esi + 8u) = edi;
}

/* The handle of the frame given, when bit 1 of the flags argument is set, else of the frame of the time
   given at the texture's frame rate, looping or going back and forth (flag 0x20). */
uint32_t vcTextureGetFrame(uint32_t handle, uint32_t time_ms, uint32_t index, uint8_t flags)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0;
	double f0 = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			edi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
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

/* The vcTexture class load: hands back 0 for a file older than version 4; otherwise reads its flags, its
   settings and the count of its objects (sizing its list with vcTextureSetFrameCount), loads each object
   of the list, then reads its pixels (vcObjectLoadChunk) and adds its memory_size to TextureMemoryUsed.
   Hands back 1, 0 when the pixels are not there. */
uint32_t vcTexture_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x50u);
	if (ebp_2 < 4u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x40u;
		g_esp = g_esp + 0x20u;
		return 0u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x54u);
	if (ebp_2 < 7u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		eax = g_esp + 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadBytes_entry, 0x0011838Cu, 0);
		g_esp = g_esp + 0xCu;
	}
	esi_2 = MEM32(g_esp + 0x5Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x0011839Au, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x001183A4u, 0);
	edx = g_esp + 0x68u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x001183AFu, 0);
	edx = g_edx;
	eax = MEM32(g_esp + 0x70u);
	ecx = MEM32(g_esp + 0x68u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	vcTextureSetFrameCount(edx, MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp + 0x20u;
	if (ebp_2 >= 6u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x001183D0u, 0);
		g_esp = g_esp + 8u;
	}
	eax = MEM32(esi_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			eax = x86_call(vcObjectLoad_entry, 0x001183E6u, 0);
			g_esp = g_esp + 4u;
			MEM32(MEM32(esi_2 + 0x10u) + ebx_2 * 4u) = eax;
			ebx_2++;
		} while ((int32_t)ebx_2 < (int32_t)MEM32(esi_2 + 8u));
	}
	g_esp = g_esp + 4u;
	if (ebp_2 < 6u)
	{
		eax = MEM32(esi_2 + 8u);
		MEM32(esi_2 + 0xCu) = 0x3F800000u;
		if (eax != 0u)
			MEM32(esi_2) = MEM32(esi_2) | 0x10u;
	}
	edx = MEM32(g_esp + 0x50u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	eax = x86_call(vcObjectLoadChunk_entry, 0x00118419u, 0);
	g_esp = g_esp + 8u;
	if (eax != 0u)
	{
		g_esp = g_esp + 4u;
		TextureMemoryUsed = TextureMemoryUsed + MEM32(esi_2 + 0x20u);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x40u;
		g_esp = g_esp + 0x20u;
		return 1u;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x40u;
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Returns the object cache data for the entry that vcTextureGetFrame selects at time arg1, resolving its
   handle through vcClassByType. */
uint32_t vcTextureGetFrameData(uint32_t handle, uint32_t time_ms, uint32_t index, uint8_t flags)
{
	uint32_t eax = 0;

	flags = (uint8_t)flags;
	eax = vcTextureGetFrame(handle, time_ms, index, flags);
	if (eax == vcObjectCacheHandle)
		return vcObjectCacheData;
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return 0u;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	return eax;
}

/* Builds a rotation/translation matrix with Matrix4x4FromRotationAndTranslation, multiplies it into the
   given matrix with Matrix4MultiplyAffine, and sets the two 0.5 scale fields at +0x30/+0x34. */
void TextureStageTransformSet(uint32_t esi, uint32_t matrix)
{
	uint32_t saved_matrix = 0;

	g_esp = g_esp - 0x8Cu;
	saved_matrix = matrix;
	Matrix4x4Identity(g_esp + 0xCu);
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F000000u;
	MEM32(g_esp + 0x20u) = 0xBF000000u;
	Matrix4x4FromRotationAndTranslation(g_esp + 0x4Cu, saved_matrix, g_esp);
	Matrix4MultiplyAffine(esi, g_esp + 0x4Cu, g_esp + 0xCu);
	MEM32(esi + 0x30u) = 0x3F000000u;
	MEM32(esi + 0x34u) = 0x3F000000u;
	g_esp = g_esp + 0x8Cu;
}

/* The vcTexture class's chunk load: unless the texture's pixels are already there, reads its width,
   height, mip level count and format, makes the device texture (D3DDevice_CreateTexture2) and reads each
   level's bytes into it, adding them up into memory_size; keeps the texture in resource. Hands back 0
   when the device does not make it. */
uint32_t vcTexture_LoadChunk(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x24u);
	if (MEM32(edi_2 + 8u) != 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		g_esp = g_esp + 0x20u;
		return 1u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x28u);
	ebp_2 = edi_2 + 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013EBBAu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013EBC4u, 0);
	ebx_2 = edi_2 + 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013EBCEu, 0);
	eax = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013EBD9u, 0);
	edx = MEM32(g_esp + 0x34u);
	eax = MEM32(ebx_2);
	ecx = MEM32(edi_2 + 0x1Cu);
	ebp_2 = MEM32(ebp_2);
	g_esp = g_esp + 0x20u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 3u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_edx = edx;
	eax = x86_call(D3DDevice_CreateTexture2, 0x0013EBF7u, 0);
	ebp_2 = 0u;
	g_esp = g_esp + 0x1Cu;
	MEM32(g_esp + 0x10u) = eax;
	if (eax != 0u)
	{
		t1 = MEM32(ebx_2);
		MEM32(edi_2 + 0x20u) = ebp_2;
		if ((int32_t)t1 > 0)
		{
			do
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				ecx = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(D3DTexture_LockRect, 0x0013EC23u, 0);
				g_esp = g_esp + 0x14u;
				edx = g_esp + 0x30u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(vcFileReadU32_entry, 0x0013EC2Eu, 0);
				eax = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x24u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(vcFileReadIfOpen_entry, 0x0013EC3Eu, 0);
				MEM32(edi_2 + 0x20u) = MEM32(edi_2 + 0x20u) + MEM32(g_esp + 0x44u);
				ebp_2++;
				t2 = MEM32(ebx_2);
				g_esp = g_esp + 0x14u;
				eax = MEM32(g_esp + 0x10u);
			} while ((int32_t)ebp_2 < (int32_t)t2);
		}
		MEM32(edi_2 + 0x24u) = eax;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		g_esp = g_esp + 0x20u;
		return 1u;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	g_esp = g_esp + 0x20u;
	return 0u;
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
	g_eax = vcTexture_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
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
	g_eax = vcTexture_LoadChunk(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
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
