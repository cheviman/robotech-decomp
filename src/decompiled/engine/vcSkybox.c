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
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x80u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013668Cu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSkybox class destroy: lets go of each of its objects (the count at +4) and frees it. */
uint32_t vcSkybox_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, vc_skybox = 0, vc_skybox_2 = 0;

	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		vc_skybox_2 = vc_skybox;
		g_edx = edx;
		x86_call(crt_free, 0x001366C0u, 1, vc_skybox_2);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		return eax;
	}
	edi = vc_skybox + 8u;
	do
	{
		handle = MEM32(edi);
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x001366ABu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	vc_skybox_2 = vc_skybox;
	g_edx = edx;
	x86_call(crt_free, 0x001366C0u, 1, vc_skybox_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSkybox class collect: collects each of its objects and hands back the changed bits with theirs. */
uint32_t vcSkybox_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, vc_skybox = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		changed_2 = changed;
		return changed_2;
	}
	ebp = changed;
	edi = vc_skybox + 8u;
	do
	{
		list_2 = saved_list;
		handle = MEM32(edi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x001366F5u, 2, handle, list_2);
		ebp |= eax;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	eax = ebp;
	return eax;
}

/* The vcSkybox size in bytes: 0x80, plus the sizes of its objects when asked with the children. */
uint32_t vcSkybox_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, vc_skybox = 0, what = 0;
	uint32_t saved_with_children = 0;

	saved_with_children = with_children;
	ebp = 0x80u;
	if (with_children == 0u)
	{
		eax = 0x80u;
		return eax;
	}
	vc_skybox = object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		eax = ebp;
		return eax;
	}
	edi = vc_skybox + 8u;
	do
	{
		what = saved_with_children;
		handle = MEM32(edi);
		eax = x86_call(vcObjectGetSize_entry, 0x0013674Eu, 2, handle, what);
		ebp += eax;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	eax = ebp;
	return eax;
}

/* The vcSkybox class reload: skips its 8 bytes of counts and reloads each of its objects
   (vcObjectReload). Hands back 1. */
uint32_t vcSkybox_Reload(uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, handle = 0, vc_skybox = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	file_2 = file;
	bytes = 8u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x0013677Fu, 2, file_3, bytes);
	vc_skybox = saved_object;
	esi = 0u;
	if (vcSkybox_object_count(vc_skybox) <= 0)
	{
		eax = 1u;
		return eax;
	}
	edi = vc_skybox + 8u;
	do
	{
		handle = MEM32(edi);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x0013679Cu, 2, file_3, handle);
		esi++;
		edi += 4u;
	} while ((int32_t)esi < vcSkybox_object_count(vc_skybox));
	eax = 1u;
	return eax;
}

/* Releases the objects in arg0's cached list, sets its count to min(arg1, 0x1E), then AddRefs and copies
   that many object handles from arg2 into the list. */
void SkyboxSetObjects(uint32_t handle, uint32_t count, uint32_t object_handles)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object_handles = 0, saved_count = 0;

	saved_count = count;
	saved_object_handles = object_handles;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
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
				handle = MEM32(ebp);
				x86_call(vcObjectRelease_entry, 0x00136829u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				esi++;
				ebp += 4u;
			} while ((int32_t)esi < (int32_t)MEM32(edi + 4u));
		}
	}
	eax = saved_count;
	if ((int32_t)eax > 0x1E)
		eax = 0x1Eu;
	MEM32(edi + 4u) = eax;
	if ((int32_t)eax > 0)
	{
		ebp = saved_object_handles;
		if (ebp != 0u)
		{
			esi = 0u;
			if ((int32_t)eax > 0)
			{
				do
				{
					handle = MEM32(ebp + esi * 4u);
					x86_call(vcObjectAddRef_entry, 0x0013686Au, 1, handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					MEM32(ebx) = MEM32(ebp + esi * 4u);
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
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_2 = 0, object_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
		{
			object_handle_2 = object_handle;
			handle = object_handle_2;
			x86_call(vcObjectAddRef_entry, 0x001368EFu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			handle = MEM32(esi + index_2 * 4u + 8u);
			x86_call(vcObjectRelease_entry, 0x001368F9u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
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
			handle = object_handle_2;
			x86_call(vcObjectAddRef_entry, 0x001368EFu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			handle = MEM32(esi + index_2 * 4u + 8u);
			x86_call(vcObjectRelease_entry, 0x001368F9u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi + index_2 * 4u + 8u) = object_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	esi = eax;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
	{
		object_handle_2 = object_handle;
		handle = object_handle_2;
		x86_call(vcObjectAddRef_entry, 0x001368EFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = MEM32(esi + index_2 * 4u + 8u);
		x86_call(vcObjectRelease_entry, 0x001368F9u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi + index_2 * 4u + 8u) = object_handle_2;
	}
}

/* Draws every model of a sky node's vcObject (ModelDrawIndexed) with the camera's matrices and an
   identity matrix. */
void SkyNodeDrawModels(uint32_t handle, uint32_t camera, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, orientation = 0, vector3 = 0, vector3_2 = 0;
	uint32_t saved_camera = 0;

	g_esp = g_esp - 0x24u;
	saved_camera = camera;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
		vcObjectCacheHandle = handle_2;
		eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		ebx = eax;
	}
	else
		ebx = vcObjectCacheData;
	if (ebx != 0u)
	{
		MEM32(g_esp) = 0x3F800000u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0x3F800000u;
		MEM32(g_esp + 0x14u) = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		MEM32(g_esp + 0x1Cu) = 0u;
		MEM32(g_esp + 0x20u) = 0x3F800000u;
		esi = 0u;
		if ((int32_t)MEM32(ebx + 4u) > 0)
		{
			vector3 = position;
			edi = ebx + 8u;
			do
			{
				vector3_2 = vector3;
				orientation = g_esp;
				camera = saved_camera;
				handle = MEM32(edi);
				ModelDrawIndexed(handle, camera, orientation, vector3_2);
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
	uint32_t eax = 0, ebx = 0, edx = 0, handle_2 = 0, object_count = 0, object_handles = 0, vc_skybox = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_skybox = source;
	x86_rep_movs32(ebx, vc_skybox, 0x20u);
	object_handles = vc_skybox + 8u;
	object_count = vcSkybox_object_count(vc_skybox);
	handle = handle_2;
	SkyboxSetObjects(handle, object_count, object_handles);
	eax = ebx;
	return eax;
}

/* The vcSkybox class load: reads its two words and its count, sizes its list (SkyboxSetObjects) and
   loads each object into its place (SkyboxSetObject). Hands back 1. */
uint32_t vcSkybox_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t count = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, object_2 = 0, object_handle = 0, object_handles = 0, to = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	object_2 = object;
	to = object_2;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x00136A82u, 2, file_3, to);
	ignored = g_edx;
	edi = object_2 + 4u;
	to = edi;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x00136A8Cu, 2, file_3, to);
	ignored = g_edx;
	object_handles = 0u;
	count = MEM32(edi);
	handle = saved_handle;
	SkyboxSetObjects(handle, count, object_handles);
	esi = 0u;
	if ((int32_t)MEM32(edi) > 0)
	{
		do
		{
			file_3 = file_2;
			eax = x86_call(vcObjectLoad_entry, 0x00136AADu, 1, file_3);
			ebx = eax;
			object_handle = ebx;
			index = esi;
			handle = saved_handle;
			SkyboxSetObject(handle, index, object_handle);
			handle = ebx;
			x86_call(vcObjectRelease_entry, 0x00136AC1u, 1, handle);
			ignored_2 = g_eax;
			ignored_3 = g_ecx;
			ignored = g_edx;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(edi));
	}
	eax = 1u;
	return eax;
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
