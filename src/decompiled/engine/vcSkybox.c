/**
 *    Name:        engine/vcSkybox.c
 *    Description: the engine's vcSkybox class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcSkybox class create: a zeroed record of 0x80 bytes (a count at +4 and the handles of its objects
   from +8). */
uint32_t vcSkybox_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013668Cu, 2, 1u, 0x80u);
	eax = g_eax;
	return eax;
}

/* The vcSkybox class destroy: lets go of each of its objects (the count at +4) and frees it. */
uint32_t vcSkybox_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, edi = 0, esi = 0, vc_skybox = 0;

	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		g_edx = edx;
		x86_call(crt_free, 0x001366C0u, 1, vc_skybox);
		eax = g_eax;
		return eax;
	}
	edi = vc_skybox + 8u;
	do
	{
		vcObjectRelease(MEM32(edi));
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	g_edx = edx;
	x86_call(crt_free, 0x001366C0u, 1, vc_skybox);
	eax = g_eax;
	return eax;
}

/* The vcSkybox class collect: collects each of its objects and hands back the changed bits with theirs. */
uint32_t vcSkybox_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebp = 0, edi = 0, esi = 0, vc_skybox = 0;

	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return changed;
	ebp = changed;
	edi = vc_skybox + 8u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(edi), list);
		ebp |= changed_2;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	return ebp;
}

/* The vcSkybox size in bytes: 0x80, plus the sizes of its objects when asked with the children. */
uint32_t vcSkybox_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t ebp = 0, edi = 0, esi = 0, size = 0, vc_skybox = 0;

	ebp = 0x80u;
	if (with_children == 0u)
		return 0x80u;
	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return ebp;
	edi = vc_skybox + 8u;
	do
	{
		size = vcObjectGetSize(MEM32(edi), with_children);
		ebp += size;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	return ebp;
}

/* The vcSkybox class reload: skips its 8 bytes of counts and reloads each of its objects
   (vcObjectReload). Hands back 1. */
uint32_t vcSkybox_Reload(uint32_t file, uint32_t object)
{
	uint32_t edi = 0, esi = 0, file_2 = 0, vc_skybox = 0;

	file_2 = file;
	vcFileSkip(file_2, 8u);
	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return 1u;
	edi = vc_skybox + 8u;
	do
	{
		vcObjectReload(file_2, MEM32(edi));
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	return 1u;
}

/* Releases the objects in arg0's cached list, sets its count to min(arg1, 0x1E), then AddRefs and copies
   that many object handles from arg2 into the list. */
void SkyboxSetObjects(uint32_t handle, uint32_t count, uint32_t object_handles)
{
	uint32_t count_2 = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, object_handles_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
	}
	else
		edi = vcObjectCacheData;
	ebx = edi + 8u;
	if (ebx != 0u)
	{
		esi = 0u;
		if ((int32_t)MEM32(edi + 4u) > 0)
		{
			ebp = ebx;
			do
			{
				vcObjectRelease(MEM32(ebp));
				esi++;
				ebp += 4u;
			} while ((int32_t)esi < (int32_t)MEM32(edi + 4u));
		}
	}
	count_2 = count;
	if ((int32_t)count_2 > 0x1E)
		count_2 = 0x1Eu;
	MEM32(edi + 4u) = count_2;
	if ((int32_t)count_2 > 0)
	{
		object_handles_2 = object_handles;
		if (object_handles_2 != 0u)
		{
			esi = 0u;
			if ((int32_t)count_2 > 0)
			{
				do
				{
					vcObjectAddRef(MEM32(object_handles_2 + esi * 4u));
					MEM32(ebx) = MEM32(object_handles_2 + esi * 4u);
					esi++;
					ebx += 4u;
				} while ((int32_t)esi < (int32_t)MEM32(edi + 4u));
			}
		}
	}
}

/* Binds vcObjectCacheHandle/vcObjectCacheData to arg0's class and, when arg1 is within the list count,
   AddRefs arg2, Releases the list's previous object at arg1 and stores arg2 there. */
void SkyboxSetObject(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t esi = 0, handle_2 = 0, index_2 = 0, object_handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			vcObjectRelease(MEM32(esi + index_2 * 4u + 8u));
			MEM32(esi + index_2 * 4u + 8u) = object_handle_2;
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			vcObjectRelease(MEM32(esi + index_2 * 4u + 8u));
			MEM32(esi + index_2 * 4u + 8u) = object_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	esi = vc_object_cache_data;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
	{
		object_handle_2 = object_handle;
		vcObjectAddRef(object_handle_2);
		vcObjectRelease(MEM32(esi + index_2 * 4u + 8u));
		MEM32(esi + index_2 * 4u + 8u) = object_handle_2;
	}
}

typedef volatile struct
{
	uint32_t at_0[9];
} SkyNodeDrawModels_Locals;

/* Draws every model of a sky node's vcObject (ModelDrawIndexed) with the camera's matrices and an
   identity matrix. */
void SkyNodeDrawModels(uint32_t handle, uint32_t camera, uint32_t position)
{
	SkyNodeDrawModels_Locals *local = NULL;
	uint32_t ebx = 0, edi = 0, esi = 0, frame = 0, handle_2 = 0, vc_object_cache_data = 0, vector3 = 0;
	uint32_t camera_2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (SkyNodeDrawModels_Locals *)XBOX_PTR(frame);
	camera_2 = camera;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
		vcObjectCacheHandle = handle_2;
		vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		ebx = vc_object_cache_data;
	}
	else
		ebx = vcObjectCacheData;
	if (ebx != 0u)
	{
		local->at_0[0] = 0x3F800000u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
		local->at_0[3] = 0u;
		local->at_0[4] = 0x3F800000u;
		local->at_0[5] = 0u;
		local->at_0[6] = 0u;
		local->at_0[7] = 0u;
		local->at_0[8] = 0x3F800000u;
		esi = 0u;
		if ((int32_t)MEM32(ebx + 4u) > 0)
		{
			vector3 = position;
			edi = ebx + 8u;
			do
			{
				ModelDrawIndexed(MEM32(edi), camera_2, frame, vector3);
				esi++;
				edi += 4u;
			} while ((int32_t)esi < (int32_t)MEM32(ebx + 4u));
		}
	}
	g_esp = g_esp + 0x24u;
}

/* The vcSkybox class copy: fills the new skybox from the given one (0x20 words) and gives it the same
   objects (SkyboxSetObjects). Hands back the new skybox. */
uint32_t vcSkybox_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, handle_2 = 0, vc_class = 0, vc_skybox = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_skybox = source;
	x86_rep_movs32(ebx, vc_skybox, 0x20u);
	SkyboxSetObjects(handle_2, vcSkybox_object_count(vc_skybox), vc_skybox + 8u);
	return ebx;
}

/* The vcSkybox class load: reads its two words and its count, sizes its list (SkyboxSetObjects) and
   loads each object into its place (SkyboxSetObject). Hands back 1. */
uint32_t vcSkybox_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t edi = 0, esi = 0, file_2 = 0, object_2 = 0, object_handle = 0, object_handle_3 = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	object_2 = object;
	vcFileReadU32(file_2, object_2);
	edi = object_2 + 4u;
	vcFileReadU32(file_2, edi);
	SkyboxSetObjects(handle_2, MEM32(edi), 0u);
	esi = 0u;
	if ((int32_t)MEM32(edi) > 0)
	{
		do
		{
			object_handle = vcObjectLoad(file_2);
			object_handle_3 = object_handle;
			SkyboxSetObject(handle_2, esi, object_handle_3);
			vcObjectRelease(object_handle_3);
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(edi));
	}
	return 1u;
}

void vcSkybox_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyboxSetObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SkyboxSetObjects(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyboxSetObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SkyboxSetObject(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyNodeDrawModels_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SkyNodeDrawModels(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkybox_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkybox_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
