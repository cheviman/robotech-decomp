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
	uint32_t skybox = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013668Cu, 2, 1u, 0x80u);
	skybox = g_eax;
	return skybox;
}

/* The vcSkybox class destroy: lets go of each of its objects (the count at +4) and frees it. */
uint32_t vcSkybox_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t i = 0, object_slot = 0, result = 0, vc_skybox = 0;

	vc_skybox = object;
	i = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		g_edx = edx;
		x86_call(crt_free, 0x001366C0u, 1, vc_skybox);
		result = g_eax;
		return result;
	}
	object_slot = vc_skybox + 8u;
	do
	{
		vcObjectRelease(MEM32(object_slot));
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcSkybox_object_count(vc_skybox));
	g_edx = edx;
	x86_call(crt_free, 0x001366C0u, 1, vc_skybox);
	result = g_eax;
	return result;
}

/* The vcSkybox class collect: collects each of its objects and hands back the changed bits with theirs. */
uint32_t vcSkybox_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, i = 0, object_slot = 0, vc_skybox = 0;

	vc_skybox = object;
	i = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return changed;
	changed_bits = changed;
	object_slot = vc_skybox + 8u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(object_slot), list);
		changed_bits |= changed_2;
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcSkybox_object_count(vc_skybox));
	return changed_bits;
}

/* The vcSkybox size in bytes: 0x80, plus the sizes of its objects when asked with the children. */
uint32_t vcSkybox_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t i = 0, object_slot = 0, size = 0, size_2 = 0, vc_skybox = 0;

	size = 0x80u;
	if (with_children == 0u)
		return 0x80u;
	vc_skybox = object;
	i = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return size;
	object_slot = vc_skybox + 8u;
	do
	{
		size_2 = vcObjectGetSize(MEM32(object_slot), with_children);
		size += size_2;
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcSkybox_object_count(vc_skybox));
	return size;
}

/* The vcSkybox class reload: skips its 8 bytes of counts and reloads each of its objects
   (vcObjectReload). Hands back 1. */
uint32_t vcSkybox_Reload(uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0, i = 0, object_slot = 0, vc_skybox = 0;

	file_2 = file;
	vcFileSkip(file_2, 8u);
	vc_skybox = object;
	i = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
		return 1u;
	object_slot = vc_skybox + 8u;
	do
	{
		vcObjectReload(file_2, MEM32(object_slot));
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcSkybox_object_count(vc_skybox));
	return 1u;
}

/* Releases the objects in arg0's cached list, sets its count to min(arg1, 0x1E), then AddRefs and copies
   that many object handles from arg2 into the list. */
void SkyboxSetObjects(uint32_t handle, uint32_t count, uint32_t object_handles)
{
	uint32_t i = 0, object_count = 0, object_handles_2 = 0, object_slot = 0, released_slot = 0, skybox = 0, vc_skybox = 0, vc_skybox_handle = 0;

	vc_skybox_handle = handle;
	if (vc_skybox_handle != vcObjectCacheHandle)
	{
		if (vc_skybox_handle == 0u || (vc_skybox_handle & ~0xFFFFFFu) != 0u)
			skybox = 0u;
		else
		{
			vcObjectCacheHandle = vc_skybox_handle;
			vc_skybox = MEM32((vc_skybox_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_skybox_handle >> 16)));
			vcObjectCacheData = vc_skybox;
			skybox = vc_skybox;
		}
	}
	else
		skybox = vcObjectCacheData;
	object_slot = skybox + 8u;
	if (object_slot != 0u)
	{
		i = 0u;
		if (vcSkybox_object_count(skybox) > 0)
		{
			released_slot = object_slot;
			do
			{
				vcObjectRelease(MEM32(released_slot));
				i++;
				released_slot += 4u;
			} while ((int32_t)i < vcSkybox_object_count(skybox));
		}
	}
	object_count = count;
	if ((int32_t)object_count > 0x1E)
		object_count = 0x1Eu;
	vcSkybox_object_count(skybox) = object_count;
	if ((int32_t)object_count > 0)
	{
		object_handles_2 = object_handles;
		if (object_handles_2 != 0u)
		{
			i = 0u;
			if ((int32_t)object_count > 0)
			{
				do
				{
					vcObjectAddRef(MEM32(object_handles_2 + i * 4u));
					MEM32(object_slot) = MEM32(object_handles_2 + i * 4u);
					i++;
					object_slot += 4u;
				} while ((int32_t)i < vcSkybox_object_count(skybox));
			}
		}
	}
}

/* Binds vcObjectCacheHandle/vcObjectCacheData to arg0's class and, when arg1 is within the list count,
   AddRefs arg2, Releases the list's previous object at arg1 and stores arg2 there. */
void SkyboxSetObject(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t index_2 = 0, object_handle_2 = 0, skybox = 0, vc_skybox = 0, vc_skybox_handle = 0;

	vc_skybox_handle = handle;
	if (vc_skybox_handle == vcObjectCacheHandle)
	{
		skybox = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < vcSkybox_object_count(skybox))
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			vcObjectRelease(vcSkybox_objects(skybox)[(int32_t)index_2]);
			vcSkybox_objects(skybox)[(int32_t)index_2] = object_handle_2;
		}
		return;
	}
	if (vc_skybox_handle == 0u || (vc_skybox_handle & ~0xFFFFFFu) != 0u)
	{
		skybox = 0u;
		index_2 = index;
		if ((int32_t)index_2 < vcSkybox_object_count(skybox))
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			vcObjectRelease(vcSkybox_objects(skybox)[(int32_t)index_2]);
			vcSkybox_objects(skybox)[(int32_t)index_2] = object_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = vc_skybox_handle;
	vc_skybox = MEM32((vc_skybox_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_skybox_handle >> 16)));
	vcObjectCacheData = vc_skybox;
	skybox = vc_skybox;
	index_2 = index;
	if ((int32_t)index_2 < vcSkybox_object_count(skybox))
	{
		object_handle_2 = object_handle;
		vcObjectAddRef(object_handle_2);
		vcObjectRelease(vcSkybox_objects(skybox)[(int32_t)index_2]);
		vcSkybox_objects(skybox)[(int32_t)index_2] = object_handle_2;
	}
}

typedef volatile struct
{
	uint32_t orientation[9];
} SkyNodeDrawModels_Locals;

/* Draws every model of a sky node's vcObject (ModelDrawIndexed) with the camera's matrices and an
   identity matrix. */
void SkyNodeDrawModels(uint32_t handle, uint32_t camera, uint32_t position)
{
	SkyNodeDrawModels_Locals *local = NULL;
	uint32_t frame = 0, i = 0, object_slot = 0, skybox = 0, vc_skybox = 0, vc_skybox_handle = 0, vector3 = 0;
	uint32_t camera_2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (SkyNodeDrawModels_Locals *)XBOX_PTR(frame);
	camera_2 = camera;
	vc_skybox_handle = handle;
	if (vc_skybox_handle != vcObjectCacheHandle)
	{
		if (vc_skybox_handle == 0u || (vc_skybox_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
		vcObjectCacheHandle = vc_skybox_handle;
		vc_skybox = MEM32((vc_skybox_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_skybox_handle >> 16)));
		vcObjectCacheData = vc_skybox;
		skybox = vc_skybox;
	}
	else
		skybox = vcObjectCacheData;
	if (skybox != 0u)
	{
		local->orientation[0] = 0x3F800000u;
		local->orientation[1] = 0u;
		local->orientation[2] = 0u;
		local->orientation[3] = 0u;
		local->orientation[4] = 0x3F800000u;
		local->orientation[5] = 0u;
		local->orientation[6] = 0u;
		local->orientation[7] = 0u;
		local->orientation[8] = 0x3F800000u;
		i = 0u;
		if (vcSkybox_object_count(skybox) > 0)
		{
			vector3 = position;
			object_slot = skybox + 8u;
			do
			{
				ModelDrawIndexed(MEM32(object_slot), camera_2, frame, vector3);
				i++;
				object_slot += 4u;
			} while ((int32_t)i < vcSkybox_object_count(skybox));
		}
	}
	g_esp = g_esp + 0x24u;
}

/* The vcSkybox class copy: fills the new skybox from the given one (0x20 words) and gives it the same
   objects (SkyboxSetObjects). Hands back the new skybox. */
uint32_t vcSkybox_Copy(uint32_t handle, uint32_t source)
{
	uint32_t skybox = 0, vc_class = 0, vc_skybox = 0, vc_skybox_handle = 0;

	vc_skybox_handle = handle;
	if (vc_skybox_handle != vcObjectCacheHandle)
	{
		if (vc_skybox_handle == 0u || (vc_skybox_handle & ~0xFFFFFFu) != 0u)
			skybox = 0u;
		else
		{
			vc_class = vcClassByType(vc_skybox_handle >> 16);
			vcObjectCacheHandle = vc_skybox_handle;
			skybox = MEM32((vc_skybox_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = skybox;
		}
	}
	else
		skybox = vcObjectCacheData;
	vc_skybox = source;
	x86_rep_movs32(skybox, vc_skybox, 0x20u);
	SkyboxSetObjects(vc_skybox_handle, vcSkybox_object_count(vc_skybox), vc_skybox + 8u);
	return skybox;
}

/* The vcSkybox class load: reads its two words and its count, sizes its list (SkyboxSetObjects) and
   loads each object into its place (SkyboxSetObject). Hands back 1. */
uint32_t vcSkybox_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t count_field = 0, file_2 = 0, i = 0, object_handle = 0, object_handle_3 = 0, vc_skybox = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	vc_skybox = object;
	vcFileReadU32(file_2, vc_skybox);
	count_field = vc_skybox + 4u;
	vcFileReadU32(file_2, count_field);
	SkyboxSetObjects(handle_2, MEM32(count_field), 0u);
	i = 0u;
	if ((int32_t)MEM32(count_field) > 0)
	{
		do
		{
			object_handle = vcObjectLoad(file_2);
			object_handle_3 = object_handle;
			SkyboxSetObject(handle_2, i, object_handle_3);
			vcObjectRelease(object_handle_3);
			i++;
		} while ((int32_t)i < (int32_t)MEM32(count_field));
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
