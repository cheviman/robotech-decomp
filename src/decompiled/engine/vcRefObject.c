/**
 *    Name:        engine/vcRefObject.c
 *    Description: the engine's vcRefObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets the new vcRefObject's fields at 0x13C to -1 and 0x140 to 0, called from vcRefObject_Create. */
void RefObjectInitFields(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = object;
	MEM32(object_2 + 0x13Cu) = 0xFFFFFFFFu;
	MEM32(object_2 + 0x140u) = 0u;
}

/* The vcRefObject class in_use callback: locks a vertex buffer (MeshLockVertexBuffer) and always hands
   back 0, so a vcRefObject never waits in the release queue. */
uint32_t vcRefObject_InUse(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle)
{
	uint32_t eax = 0;

	MeshLockVertexBuffer(handle, &ebx, &ebp, &esi, &edi);
	eax = 0u;
	return eax;
}

/* Draws the object's meshes after the bounding sphere at offset 0x12C passes PlaneSetClassifySphere's
   visibility test, calling Matrix4x4FromRotationAndTranslation, TransformSetOrDefault,
   VertexBufferSetStream and LightEnableFromObjectLists, then RenderMaterialBind, D3DDevice_SetIndices
   and D3DDevice_DrawIndexedVertices for each mesh. */
void ModelDrawIndexed(uint32_t handle, uint32_t camera, uint32_t orientation, uint32_t position)
{
	uint32_t base_vertex_index = 0, camera_2 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, out = 0, planes = 0, primitive_type = 0, rotation = 0, skip_mask = 0, slot = 0, sphere = 0, vector3 = 0, vector3_2 = 0, vertex_count = 0;
	uint32_t stack = 0, stack_58 = 0, saved_position = 0, saved_orientation = 0, saved_camera = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x50u;
	stack_200000 = handle;
	saved_camera = camera;
	saved_orientation = orientation;
	saved_position = position;
	eax = stack_200000;
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	ecx = MEM32(edi + 8u);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x50u;
			return;
		}
		vcObjectCacheHandle = ecx;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = ecx;
		stack_200000 = ecx;
	}
	else
		stack_200000 = eax;
	ebp = 0u;
	if (stack_200000 != 0u && MEM32(edi + 0x13Cu) != 0xFFFFFFFFu)
	{
		MEM32(g_esp + 0xCu) = MEM32(edi + 0x138u);
		stack = edi + 0x12Cu;
		stack_58 = g_esp;
		ebx = stack;
		vector3 = position;
		eax = stack_58;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		camera_2 = camera;
		skip_mask = 0x40u;
		sphere = g_esp;
		planes = camera_2 + 0x90u;
		eax = PlaneSetClassifySphere(planes, sphere, skip_mask);
		if (eax != 0u)
		{
			vector3_2 = saved_position;
			rotation = saved_orientation;
			out = g_esp + 0x10u;
			Matrix4x4FromRotationAndTranslation(out, rotation, vector3_2);
			matrix = g_esp + 0x10u;
			TransformSetOrDefault(matrix);
			slot = MEM32(edi + 0x13Cu);
			VertexBufferSetStream(slot);
			count = ebp;
			more_lights = ebp;
			lights = ebp;
			LightEnableFromObjectLists(lights, more_lights, count);
			stack_58 = ebp;
			if ((int32_t)MEM32(edi + 4u) <= (int32_t)ebp)
			{
				g_esp = g_esp + 0x50u;
				return;
			}
			ebx = edi + 0xCu;
			do
			{
				esi = MEM32(stack_200000 + 0x7Cu);
				eax = MEM32(esi + ebp + 0xCu);
				esi += ebp;
				if (eax != 0u)
				{
					camera = saved_camera;
					material = ebx;
					RenderMaterialBind(material, camera, &ignored, &ignored_2, &ebx, &ebp, &esi, &edi);
					base_vertex_index = MEM32(edi + 0x140u) + MEM32(esi);
					index_data_2 = 0u;
					x86_call(D3DDevice_SetIndices, 0x00136041u, 2, index_data_2, base_vertex_index);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					index_data = MEM32(esi + 0x14u);
					vertex_count = MEM32(esi + 0x10u);
					primitive_type = 5u;
					ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x00136050u, 3, primitive_type, vertex_count, index_data);
				}
				ebp += 0x18u;
				ebx += 0x24u;
				eax = stack_58 + 1u;
				stack_58 = eax;
			} while ((int32_t)eax < (int32_t)MEM32(edi + 4u));
		}
	}
	g_esp = g_esp + 0x50u;
}

/* The vcRefObject class create: a zeroed record of 0x144 bytes with its fields set to their starts
   (RefObjectInitFields). */
uint32_t vcRefObject_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, esi = 0, ignored = 0, object = 0, size = 0;

	size = 0x144u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013607Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	object = esi;
	RefObjectInitFields(object);
	eax = esi;
	return eax;
}

/* The vcRefObject class destroy: lets go of the model it refers to (+8) and of the object of each of its
   entries (the count at +4, 0x24 bytes each from +0xC), then frees it. */
uint32_t vcRefObject_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_2 = 0, ptr = 0;

	object_2 = object;
	DoNothing();
	handle = MEM32(object_2 + 8u);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x001360A5u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = 0u;
	if ((int32_t)MEM32(object_2 + 4u) <= 0)
	{
		ptr = object_2;
		g_edx = edx;
		x86_call(crt_free, 0x001360D2u, 1, ptr);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		return eax;
	}
	ebx = object_2 + 0xCu;
	do
	{
		handle = MEM32(ebx);
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x001360BDu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		edi++;
		ebx += 0x24u;
	} while ((int32_t)edi < (int32_t)MEM32(object_2 + 4u));
	ptr = object_2;
	g_edx = edx;
	x86_call(crt_free, 0x001360D2u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcRefObject class collect: collects the model it refers to and the object of each entry, and hands
   back the changed bits with theirs. */
uint32_t vcRefObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, object_2 = 0;
	uint32_t saved_list = 0, saved_changed = 0;

	saved_changed = changed;
	saved_list = list;
	object_2 = object;
	list_2 = list;
	handle = MEM32(object_2 + 8u);
	eax = x86_call(vcObjectCollectChanged_entry, 0x001360F5u, 2, handle, list_2);
	ebp = saved_changed | eax;
	esi = 0u;
	if ((int32_t)MEM32(object_2 + 4u) <= 0)
	{
		eax = ebp;
		return eax;
	}
	edi = object_2 + 0xCu;
	do
	{
		list_2 = saved_list;
		handle = MEM32(edi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x0013611Du, 2, handle, list_2);
		ebp |= eax;
		esi++;
		edi += 0x24u;
	} while ((int32_t)esi < (int32_t)MEM32(object_2 + 4u));
	eax = ebp;
	return eax;
}

/* The vcRefObject size in bytes: 0x144, and, when asked with the children, the sizes of the model and of
   every entry object too. */
uint32_t vcRefObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, object_2 = 0, what = 0, with_children_2 = 0;
	uint32_t saved_with_children = 0;

	saved_with_children = with_children;
	with_children_2 = with_children;
	eax = 0x144u;
	if (with_children_2 == 0u)
		return eax;
	object_2 = object;
	what = with_children_2;
	handle = MEM32(object_2 + 8u);
	eax = x86_call(vcObjectGetSize_entry, 0x0013615Eu, 2, handle, what);
	esi = eax + 0x144u;
	edi = 0u;
	if ((int32_t)MEM32(object_2 + 4u) > 0)
	{
		ebx = object_2 + 0xCu;
		do
		{
			what = saved_with_children;
			handle = MEM32(ebx);
			eax = x86_call(vcObjectGetSize_entry, 0x00136183u, 2, handle, what);
			esi += eax;
			edi++;
			ebx += 0x24u;
		} while ((int32_t)edi < (int32_t)MEM32(object_2 + 4u));
	}
	eax = esi;
	return eax;
}

/* The vcRefObject class reload: skips the 8 bytes of its counts, then reloads the model and each entry
   object (vcObjectReload). Hands back 1. */
uint32_t vcRefObject_Reload(uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	file_2 = file;
	bytes = 8u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x001361AFu, 2, file_3, bytes);
	ebx = saved_object;
	handle = MEM32(ebx + 8u);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x001361BDu, 2, file_3, handle);
	esi = 0u;
	if ((int32_t)MEM32(ebx + 4u) <= 0)
	{
		eax = 1u;
		return eax;
	}
	edi = ebx + 0xCu;
	do
	{
		handle = MEM32(edi);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x001361D9u, 2, file_3, handle);
		esi++;
		edi += 0x24u;
	} while ((int32_t)esi < (int32_t)MEM32(ebx + 4u));
	eax = 1u;
	return eax;
}

/* Calls vcBoxCenter for the box center and stores the half-diagonal distance to the corner as the sphere
   radius at offset 0xC. */
void BoundingSphereSetFromBox(uint32_t esi, uint32_t box)
{
	uint32_t ebx = 0, level_box = 0, level_box_2 = 0, level_box_3 = 0, sphere = 0;
	uint32_t stack = 0, stack_8 = 0, saved_box = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_box = box;
	level_box = box;
	sphere = esi;
	level_box_2 = level_box;
	x86_call(vcBoxCenter_entry, 0x0013620Fu, 2, level_box_2, sphere);
	stack_8 = level_box + 0xCu;
	ebx = stack_8;
	level_box_3 = saved_box;
	f0 = x87_round(FLOAT_AT(ebx) - (double)LevelBox_min_x(level_box_3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)LevelBox_min_y(level_box_3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)LevelBox_min_z(level_box_3));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	Sphere_radius(esi) = (float)x87_round(x87_float(stack) * 0.5);
}

/* Replaces the object's model reference at offset 8, releasing the old meshes and setting the mesh count
   to at most 8 and the bounding sphere from the new model's box via BoundingSphereSetFromBox, then
   calling vcObjectReleaseLater. */
void ModelSetReference(uint32_t handle, uint32_t model_handle)
{
	uint32_t box = 0, check = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = model_handle;
	handle = esi;
	x86_call(vcObjectAddRef_entry, 0x001362BBu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(edi + 8u);
	x86_call(vcObjectRelease_entry, 0x001362C4u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(edi + 8u) = esi;
	if (esi == 0u)
	{
		if ((int32_t)MEM32(edi + 4u) > 0)
		{
			ebx = edi + 0xCu;
			do
			{
				handle = MEM32(ebx);
				x86_call(vcObjectRelease_entry, 0x001362E8u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				esi++;
				ebx += 0x24u;
			} while ((int32_t)esi < (int32_t)MEM32(edi + 4u));
		}
		check = 0u;
		handle = handle_2;
		MEM32(edi + 4u) = 0u;
		MEM32(edi + 0x138u) = 0xBF800000u;
		x86_call(vcObjectReleaseLater_entry, 0x00136310u, 2, handle, check);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	if (esi == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		ecx = MEM32(eax + 4u);
		if ((int32_t)ecx > 8)
			ecx = 8u;
		box = eax + 0x28u;
		esi = edi + 0x12Cu;
		MEM32(edi + 4u) = ecx;
		BoundingSphereSetFromBox(esi, box);
		check = 0u;
		handle = handle_2;
		x86_call(vcObjectReleaseLater_entry, 0x00136382u, 2, handle, check);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	if ((esi & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		ecx = MEM32(eax + 4u);
		if ((int32_t)ecx > 8)
			ecx = 8u;
		box = eax + 0x28u;
		esi = edi + 0x12Cu;
		MEM32(edi + 4u) = ecx;
		BoundingSphereSetFromBox(esi, box);
		check = 0u;
		handle = handle_2;
		x86_call(vcObjectReleaseLater_entry, 0x00136382u, 2, handle, check);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	vcObjectCacheHandle = esi;
	eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(esi >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = MEM32(eax + 4u);
	if ((int32_t)ecx > 8)
		ecx = 8u;
	box = eax + 0x28u;
	esi = edi + 0x12Cu;
	MEM32(edi + 4u) = ecx;
	BoundingSphereSetFromBox(esi, box);
	check = 0u;
	handle = handle_2;
	x86_call(vcObjectReleaseLater_entry, 0x00136382u, 2, handle, check);
	ignored = g_eax;
	ignored_3 = g_edx;
}

/* Binds vcObjectCacheHandle/vcObjectCacheData to arg0's class and, when arg1 is within the cache count,
   AddRefs arg2, Releases the entry's previous object and stores arg2 in cache entry arg1 at offset 0xC. */
void ObjectCacheSetEntryObject(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_2 = 0, object_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 4u))
		{
			object_handle_2 = object_handle;
			handle = object_handle_2;
			x86_call(vcObjectAddRef_entry, 0x001363EFu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0xCu);
			esi = esi + edx * 4u + 0xCu;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x00136400u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = object_handle_2;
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
			x86_call(vcObjectAddRef_entry, 0x001363EFu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0xCu);
			esi = esi + edx * 4u + 0xCu;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x00136400u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = object_handle_2;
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
		x86_call(vcObjectAddRef_entry, 0x001363EFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edx = index_2 * 9u;
		eax = MEM32(esi + edx * 4u + 0xCu);
		esi = esi + edx * 4u + 0xCu;
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00136400u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = object_handle_2;
	}
}

/* The vcRefObject class copy: fills the new object from the given one (0x51 words), points it at the
   same model (ModelSetReference) and gives each entry the same object (ObjectCacheSetEntryObject). Hands
   back the new object. */
uint32_t vcRefObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, index = 0, model_handle = 0, object_handle = 0, source_2 = 0;
	uint32_t saved_source = 0;

	saved_source = source;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	source_2 = source;
	x86_rep_movs32(ebx, source_2, 0x51u);
	model_handle = MEM32(source_2 + 8u);
	handle = handle_2;
	ModelSetReference(handle, model_handle);
	esi = 0u;
	if ((int32_t)MEM32(ebx + 4u) <= 0)
	{
		eax = ebx;
		return eax;
	}
	edi = saved_source + 0xCu;
	do
	{
		object_handle = MEM32(edi);
		index = esi;
		handle = handle_2;
		ObjectCacheSetEntryObject(handle, index, object_handle);
		edi += 0x24u;
		esi++;
	} while ((int32_t)esi < (int32_t)MEM32(ebx + 4u));
	eax = ebx;
	return eax;
}

/* The vcRefObject class load: reads the two counts, loads the model it refers to (ModelSetReference)
   and, for each of its entries, the object it holds (ObjectCacheSetEntryObject). Hands back 1. */
uint32_t vcRefObject_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, model_handle = 0, object_2 = 0, object_handle = 0, to = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	object_2 = object;
	file_2 = file;
	to = object_2;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001364C2u, 2, file_3, to);
	ignored = g_edx;
	ebx = object_2 + 4u;
	to = ebx;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001364CCu, 2, file_3, to);
	ignored = g_edx;
	file_3 = file_2;
	eax = x86_call(vcObjectLoad_entry, 0x001364D2u, 1, file_3);
	esi = eax;
	model_handle = esi;
	handle = saved_handle;
	ModelSetReference(handle, model_handle);
	handle = esi;
	x86_call(vcObjectRelease_entry, 0x001364E5u, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	esi = 0u;
	if ((int32_t)MEM32(ebx) > 0)
	{
		do
		{
			file_3 = file_2;
			eax = x86_call(vcObjectLoad_entry, 0x001364F7u, 1, file_3);
			ebp = eax;
			object_handle = ebp;
			index = esi;
			handle = saved_handle;
			ObjectCacheSetEntryObject(handle, index, object_handle);
			handle = ebp;
			x86_call(vcObjectRelease_entry, 0x0013650Bu, 1, handle);
			ignored_2 = g_eax;
			ignored_3 = g_ecx;
			ignored = g_edx;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebx));
	}
	eax = 1u;
	return eax;
}

/* Creates a new object with vcObjectCreate, gives it arg0's name through
   vcObjectGetName/vcObjectSetName, calls ModelSetReference with the class's field 0xBC, then copies
   every cached entry of the class into the new object with ObjectCacheSetEntryObject and returns it. */
uint32_t vcRefObjectCreateFromObject(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, index = 0, model_handle = 0, name = 0, object_handle = 0, type = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	type = 0x10u;
	x86_call(vcObjectCreate_entry, 0x00136618u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	handle = handle_2;
	ebx = eax;
	eax = x86_call(vcObjectGetName_entry, 0x00136620u, 1, handle);
	name = eax;
	handle = ebx;
	x86_call(vcObjectSetName_entry, 0x00136627u, 2, handle, name);
	model_handle = MEM32(edi + 0xBCu);
	handle = ebx;
	ModelSetReference(handle, model_handle);
	esi = 0u;
	if ((int32_t)MEM32(edi + 0x1E4u) <= 0)
	{
		eax = ebx;
		return eax;
	}
	ebp = edi + 0xC0u;
	do
	{
		object_handle = MEM32(ebp);
		index = esi;
		handle = ebx;
		ObjectCacheSetEntryObject(handle, index, object_handle);
		esi++;
		ebp += 0x24u;
	} while ((int32_t)esi < (int32_t)MEM32(edi + 0x1E4u));
	eax = ebx;
	return eax;
}

void RefObjectInitFields_entry(void)
{
	RefObjectInitFields(ARG32(0));
	g_esp += 4u;
}

void vcRefObject_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_InUse(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelDrawIndexed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelDrawIndexed(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoundingSphereSetFromBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BoundingSphereSetFromBox(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelSetReference_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelSetReference(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCacheSetEntryObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectCacheSetEntryObject(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRefObjectCreateFromObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObjectCreateFromObject(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
