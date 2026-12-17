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
	uint32_t vc_ref_object = 0;

	vc_ref_object = object;
	vcRefObject_vertex_buffer_set(vc_ref_object) = -1;
	vcRefObject_first_vertex(vc_ref_object) = 0u;
}

/* The vcRefObject class in_use callback: locks a vertex buffer (MeshLockVertexBuffer) and always hands
   back 0, so a vcRefObject never waits in the release queue. */
uint32_t vcRefObject_InUse(uint32_t handle)
{
	MeshLockVertexBuffer(handle);
	return 0u;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	float at_C;
} ModelDrawIndexed_Locals;

/* Draws the object's meshes after the bounding sphere at offset 0x12C passes PlaneSetClassifySphere's
   visibility test, calling Matrix4x4FromRotationAndTranslation, TransformSetOrDefault,
   VertexBufferSetStream and LightEnableFromObjectLists, then RenderMaterialBind, D3DDevice_SetIndices
   and D3DDevice_DrawIndexedVertices for each mesh. */
void ModelDrawIndexed(uint32_t handle, uint32_t camera, uint32_t orientation, uint32_t position)
{
	ModelDrawIndexed_Locals *local = NULL;
	uint32_t bounds = 0, cached_handle = 0, camera_2 = 0, entry_ptr = 0, frame = 0, ignored = 0, ignored_2 = 0, index_ranges = 0, model = 0, next_entry = 0, plane_mask = 0, range_offset = 0, triangle_indices = 0, vc_class = 0, vc_mesh = 0, vc_ref_object = 0, vc_ref_object_2 = 0, vc_ref_object_handle = 0, vector3 = 0, world_center = 0;
	uint32_t stack = 0, orientation_2 = 0, camera_3 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (ModelDrawIndexed_Locals *)XBOX_PTR(frame);
	camera_3 = camera;
	orientation_2 = orientation;
	vc_ref_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_ref_object_handle != cached_handle)
	{
		if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_ref_object = vcObjectCacheData;
			vc_ref_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_ref_object_handle;
			vc_class = vcClassByType(vc_ref_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_ref_object = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_ref_object;
			vc_ref_object_2 = vc_ref_object;
		}
	}
	else
	{
		vc_ref_object = vcObjectCacheData;
		vc_ref_object_2 = vc_ref_object;
	}
	model = vcRefObject_model(vc_ref_object_2);
	if (model != cached_handle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x50u;
			return;
		}
		vcObjectCacheHandle = model;
		vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
		vcObjectCacheData = vc_mesh;
		stack_200000 = vc_mesh;
	}
	else
		stack_200000 = vc_ref_object;
	range_offset = 0u;
	if (stack_200000 != 0u && (uint32_t)vcRefObject_vertex_buffer_set(vc_ref_object_2) != 0xFFFFFFFFu)
	{
		local->at_C = Sphere_radius(vcRefObject_bounds_VA(vc_ref_object_2));
		bounds = vc_ref_object_2 + 0x12Cu;
		vector3 = position;
		world_center = frame;
		f1 = x87_round((double)Sphere_centre(bounds)[1] + (double)Vector3_y(vector3));
		t1 = x87_round((double)Sphere_centre(bounds)[2] + (double)Vector3_z(vector3));
		MEMF(world_center) = (float)x87_round((double)Sphere_centre(bounds)[0] + (double)Vector3_x(vector3));
		MEMF(world_center + 4u) = (float)f1;
		MEMF(world_center + 8u) = (float)t1;
		camera_2 = camera;
		plane_mask = PlaneSetClassifySphere(camera_2 + 0x90u, frame, 0x40u);
		if (plane_mask != 0u)
		{
			Matrix4x4FromRotationAndTranslation(frame + 0x10u, orientation_2, position);
			TransformSetOrDefault(frame + 0x10u);
			VertexBufferSetStream(vcRefObject_vertex_buffer_set(vc_ref_object_2));
			LightEnableFromObjectLists(range_offset, range_offset, range_offset);
			stack = range_offset;
			if (vcRefObject_entry_count(vc_ref_object_2) <= (int32_t)range_offset)
			{
				g_esp = g_esp + 0x50u;
				return;
			}
			entry_ptr = vc_ref_object_2 + 0xCu;
			do
			{
				index_ranges = MEM32(stack_200000 + 0x7Cu);
				triangle_indices = MEM32(index_ranges + range_offset + 0xCu);
				index_ranges += range_offset;
				if (triangle_indices != 0u)
				{
					RenderMaterialBind(entry_ptr, camera_3, &ignored, &ignored_2);
					x86_call(D3DDevice_SetIndices, 0x00136041u, 2, 0u, vcRefObject_first_vertex(vc_ref_object_2) + MEM32(index_ranges));
					x86_call(D3DDevice_DrawIndexedVertices, 0x00136050u, 3, 5u, MEM32(index_ranges + 0x10u), MEM32(index_ranges + 0x14u));
				}
				range_offset += 0x18u;
				entry_ptr += 0x24u;
				next_entry = stack + 1u;
				stack = next_entry;
			} while ((int32_t)next_entry < vcRefObject_entry_count(vc_ref_object_2));
		}
	}
	g_esp = g_esp + 0x50u;
}

/* The vcRefObject class create: a zeroed record of 0x144 bytes with its fields set to their starts
   (RefObjectInitFields). */
uint32_t vcRefObject_Create(uint32_t edx)
{
	uint32_t allocated = 0, result = 0, vc_ref_object = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013607Du, 2, 1u, 0x144u);
	allocated = g_eax;
	vc_ref_object = allocated;
	RefObjectInitFields(vc_ref_object);
	result = vc_ref_object;
	return result;
}

/* The vcRefObject class destroy: lets go of the model it refers to (+8) and of the object of each of its
   entries (the count at +4, 0x24 bytes each from +0xC), then frees it. */
uint32_t vcRefObject_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t entry_ptr = 0, freed = 0, i = 0, vc_ref_object = 0;

	vc_ref_object = object;
	DoNothing();
	vcObjectRelease(vcRefObject_model(vc_ref_object));
	i = 0u;
	if (vcRefObject_entry_count(vc_ref_object) <= 0)
	{
		g_edx = edx;
		x86_call(crt_free, 0x001360D2u, 1, vc_ref_object);
		freed = g_eax;
		return freed;
	}
	entry_ptr = vc_ref_object + 0xCu;
	do
	{
		vcObjectRelease(vcRefObjectEntry_object(entry_ptr));
		i++;
		entry_ptr += 0x24u;
	} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
	g_edx = edx;
	x86_call(crt_free, 0x001360D2u, 1, vc_ref_object);
	freed = g_eax;
	return freed;
}

/* The vcRefObject class collect: collects the model it refers to and the object of each entry, and hands
   back the changed bits with theirs. */
uint32_t vcRefObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, entry_ptr = 0, i = 0, result = 0, vc_ref_object = 0;

	vc_ref_object = object;
	changed_2 = vcObjectCollectChanged(vcRefObject_model(vc_ref_object), list);
	changed_bits = changed | changed_2;
	i = 0u;
	if (vcRefObject_entry_count(vc_ref_object) <= 0)
	{
		result = changed_bits;
		return result;
	}
	entry_ptr = vc_ref_object + 0xCu;
	do
	{
		changed_2 = vcObjectCollectChanged(vcRefObjectEntry_object(entry_ptr), list);
		changed_bits |= changed_2;
		i++;
		entry_ptr += 0x24u;
	} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
	result = changed_bits;
	return result;
}

/* The vcRefObject size in bytes: 0x144, and, when asked with the children, the sizes of the model and of
   every entry object too. */
uint32_t vcRefObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t entry_ptr = 0, i = 0, result = 0, size = 0, total_size = 0, vc_ref_object = 0, with_children_2 = 0;

	with_children_2 = with_children;
	result = 0x144u;
	if (with_children_2 == 0u)
		return result;
	vc_ref_object = object;
	size = vcObjectGetSize(vcRefObject_model(vc_ref_object), with_children_2);
	total_size = size + 0x144u;
	i = 0u;
	if (vcRefObject_entry_count(vc_ref_object) > 0)
	{
		entry_ptr = vc_ref_object + 0xCu;
		do
		{
			size = vcObjectGetSize(vcRefObjectEntry_object(entry_ptr), with_children);
			total_size += size;
			i++;
			entry_ptr += 0x24u;
		} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
	}
	result = total_size;
	return result;
}

/* The vcRefObject class reload: skips the 8 bytes of its counts, then reloads the model and each entry
   object (vcObjectReload). Hands back 1. */
uint32_t vcRefObject_Reload(uint32_t file, uint32_t object)
{
	uint32_t entry_ptr = 0, file_2 = 0, i = 0, vc_ref_object = 0;

	file_2 = file;
	vcFileSkip(file_2, 8u);
	vc_ref_object = object;
	vcObjectReload(file_2, vcRefObject_model(vc_ref_object));
	i = 0u;
	if (vcRefObject_entry_count(vc_ref_object) <= 0)
		return 1u;
	entry_ptr = vc_ref_object + 0xCu;
	do
	{
		vcObjectReload(file_2, vcRefObjectEntry_object(entry_ptr));
		i++;
		entry_ptr += 0x24u;
	} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
	return 1u;
}

/* Calls vcBoxCenter for the box center and stores the half-diagonal distance to the corner as the sphere
   radius at offset 0xC. */
void BoundingSphereSetFromBox(uint32_t sphere, uint32_t box)
{
	uint32_t level_box = 0, level_box_3 = 0, max_x_ptr = 0;
	uint32_t box_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	box_2 = box;
	level_box = box;
	vcBoxCenter(level_box, sphere);
	max_x_ptr = level_box + 0xCu;
	level_box_3 = box_2;
	f0 = x87_round(FLOAT_AT(max_x_ptr) - (double)LevelBox_min_x(level_box_3));
	f1 = x87_round(FLOAT_AT(max_x_ptr + 4u) - (double)LevelBox_min_y(level_box_3));
	f2 = x87_round(FLOAT_AT(max_x_ptr + 8u) - (double)LevelBox_min_z(level_box_3));
	Sphere_radius(sphere) = (float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
}

/* Replaces the object's model reference at offset 8, releasing the old meshes and setting the mesh count
   to at most 8 and the bounding sphere from the new model's box via BoundingSphereSetFromBox, then
   calling vcObjectReleaseLater. */
void ModelSetReference(uint32_t handle, uint32_t model_handle)
{
	uint32_t entry_count = 0, entry_ptr = 0, i = 0, vc_class = 0, vc_mesh = 0, vc_ref_object = 0, vc_ref_object_handle = 0;

	vc_ref_object_handle = handle;
	if (vc_ref_object_handle != vcObjectCacheHandle)
	{
		if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
			vc_ref_object = 0u;
		else
		{
			vc_class = vcClassByType(vc_ref_object_handle >> 16);
			vcObjectCacheHandle = vc_ref_object_handle;
			vc_ref_object = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_ref_object;
		}
	}
	else
		vc_ref_object = vcObjectCacheData;
	i = model_handle;
	vcObjectAddRef(i);
	vcObjectRelease(vcRefObject_model(vc_ref_object));
	vcRefObject_model(vc_ref_object) = i;
	if (i == 0u)
	{
		if (vcRefObject_entry_count(vc_ref_object) > 0)
		{
			entry_ptr = vc_ref_object + 0xCu;
			do
			{
				vcObjectRelease(vcRefObjectEntry_object(entry_ptr));
				i++;
				entry_ptr += 0x24u;
			} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
		}
		vcRefObject_entry_count(vc_ref_object) = 0;
		Sphere_radius(vcRefObject_bounds_VA(vc_ref_object)) = -1.0;
		vcObjectReleaseLater(vc_ref_object_handle, 0u);
		return;
	}
	if (i == vcObjectCacheHandle)
	{
		vc_mesh = vcObjectCacheData;
		entry_count = vcMesh_lod_range_count(vc_mesh);
		if ((int32_t)entry_count > 8)
			entry_count = 8u;
		vcRefObject_entry_count(vc_ref_object) = entry_count;
		BoundingSphereSetFromBox(vc_ref_object + 0x12Cu, vc_mesh + 0x28u);
		vcObjectReleaseLater(vc_ref_object_handle, 0u);
		return;
	}
	if ((i & ~0xFFFFFFu) != 0u)
	{
		vc_mesh = 0u;
		entry_count = vcMesh_lod_range_count(vc_mesh);
		if ((int32_t)entry_count > 8)
			entry_count = 8u;
		vcRefObject_entry_count(vc_ref_object) = entry_count;
		BoundingSphereSetFromBox(vc_ref_object + 0x12Cu, vc_mesh + 0x28u);
		vcObjectReleaseLater(vc_ref_object_handle, 0u);
		return;
	}
	vcObjectCacheHandle = i;
	vc_mesh = MEM32((i & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(i >> 16)));
	vcObjectCacheData = vc_mesh;
	entry_count = vcMesh_lod_range_count(vc_mesh);
	if ((int32_t)entry_count > 8)
		entry_count = 8u;
	vcRefObject_entry_count(vc_ref_object) = entry_count;
	BoundingSphereSetFromBox(vc_ref_object + 0x12Cu, vc_mesh + 0x28u);
	vcObjectReleaseLater(vc_ref_object_handle, 0u);
}

/* Binds vcObjectCacheHandle/vcObjectCacheData to arg0's class and, when arg1 is within the cache count,
   AddRefs arg2, Releases the entry's previous object and stores arg2 in cache entry arg1 at offset 0xC. */
void ObjectCacheSetEntryObject(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t entry_offset = 0, index_2 = 0, previous_object = 0, ref_object_ptr = 0, vc_material_handle = 0, vc_ref_object = 0, vc_ref_object_handle = 0;

	vc_ref_object_handle = handle;
	if (vc_ref_object_handle == vcObjectCacheHandle)
	{
		ref_object_ptr = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < vcRefObject_entry_count(ref_object_ptr))
		{
			vc_material_handle = object_handle;
			vcObjectAddRef(vc_material_handle);
			entry_offset = index_2 * 9u;
			previous_object = vcRefObjectEntry_object(ref_object_ptr + 0xCu + entry_offset * 4u);
			ref_object_ptr = ref_object_ptr + entry_offset * 4u + 0xCu;
			vcObjectRelease(previous_object);
			MEM32(ref_object_ptr) = vc_material_handle;
		}
		return;
	}
	if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
	{
		ref_object_ptr = 0u;
		index_2 = index;
		if ((int32_t)index_2 < vcRefObject_entry_count(ref_object_ptr))
		{
			vc_material_handle = object_handle;
			vcObjectAddRef(vc_material_handle);
			entry_offset = index_2 * 9u;
			previous_object = vcRefObjectEntry_object(ref_object_ptr + 0xCu + entry_offset * 4u);
			ref_object_ptr = ref_object_ptr + entry_offset * 4u + 0xCu;
			vcObjectRelease(previous_object);
			MEM32(ref_object_ptr) = vc_material_handle;
		}
		return;
	}
	vcObjectCacheHandle = vc_ref_object_handle;
	vc_ref_object = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_ref_object_handle >> 16)));
	vcObjectCacheData = vc_ref_object;
	ref_object_ptr = vc_ref_object;
	index_2 = index;
	if ((int32_t)index_2 < vcRefObject_entry_count(ref_object_ptr))
	{
		vc_material_handle = object_handle;
		vcObjectAddRef(vc_material_handle);
		entry_offset = index_2 * 9u;
		previous_object = vcRefObjectEntry_object(ref_object_ptr + 0xCu + entry_offset * 4u);
		ref_object_ptr = ref_object_ptr + entry_offset * 4u + 0xCu;
		vcObjectRelease(previous_object);
		MEM32(ref_object_ptr) = vc_material_handle;
	}
}

/* The vcRefObject class copy: fills the new object from the given one (0x51 words), points it at the
   same model (ModelSetReference) and gives each entry the same object (ObjectCacheSetEntryObject). Hands
   back the new object. */
uint32_t vcRefObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t entry_ptr = 0, i = 0, vc_class = 0, vc_ref_object = 0, vc_ref_object_2 = 0, vc_ref_object_handle = 0;
	uint32_t source_2 = 0;

	source_2 = source;
	vc_ref_object_handle = handle;
	if (vc_ref_object_handle != vcObjectCacheHandle)
	{
		if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
			vc_ref_object = 0u;
		else
		{
			vc_class = vcClassByType(vc_ref_object_handle >> 16);
			vcObjectCacheHandle = vc_ref_object_handle;
			vc_ref_object = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_ref_object;
		}
	}
	else
		vc_ref_object = vcObjectCacheData;
	vc_ref_object_2 = source;
	x86_rep_movs32(vc_ref_object, vc_ref_object_2, 0x51u);
	ModelSetReference(vc_ref_object_handle, vcRefObject_model(vc_ref_object_2));
	i = 0u;
	if (vcRefObject_entry_count(vc_ref_object) <= 0)
		return vc_ref_object;
	entry_ptr = source_2 + 0xCu;
	do
	{
		ObjectCacheSetEntryObject(vc_ref_object_handle, i, vcRefObjectEntry_object(entry_ptr));
		entry_ptr += 0x24u;
		i++;
	} while ((int32_t)i < vcRefObject_entry_count(vc_ref_object));
	return vc_ref_object;
}

/* The vcRefObject class load: reads the two counts, loads the model it refers to (ModelSetReference)
   and, for each of its entries, the object it holds (ObjectCacheSetEntryObject). Hands back 1. */
uint32_t vcRefObject_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t entry_count_ptr = 0, file_2 = 0, i = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, vc_ref_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_ref_object = object;
	file_2 = file;
	vcFileReadU32(file_2, vc_ref_object);
	entry_count_ptr = vc_ref_object + 4u;
	vcFileReadU32(file_2, entry_count_ptr);
	object_handle_2 = vcObjectLoad(file_2);
	object_handle = object_handle_2;
	ModelSetReference(handle_2, object_handle);
	vcObjectRelease(object_handle);
	i = 0u;
	if ((int32_t)MEM32(entry_count_ptr) > 0)
	{
		do
		{
			object_handle_2 = vcObjectLoad(file_2);
			object_handle_3 = object_handle_2;
			ObjectCacheSetEntryObject(handle_2, i, object_handle_3);
			vcObjectRelease(object_handle_3);
			i++;
		} while ((int32_t)i < (int32_t)MEM32(entry_count_ptr));
	}
	return 1u;
}

/* Creates a new object with vcObjectCreate, gives it arg0's name through
   vcObjectGetName/vcObjectSetName, calls ModelSetReference with the class's field 0xBC, then copies
   every cached entry of the class into the new object with ObjectCacheSetEntryObject and returns it. */
uint32_t vcRefObjectCreateFromObject(uint32_t handle)
{
	uint32_t child_ptr = 0, i = 0, object_handle = 0, object_handle_2 = 0, object_name = 0, vc_class = 0, vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle != vcObjectCacheHandle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			vc_class = vcClassByType(vc_object_handle >> 16);
			vcObjectCacheHandle = vc_object_handle;
			vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_object;
		}
	}
	else
		vc_object = vcObjectCacheData;
	object_handle = vcObjectCreate(0x10u);
	object_handle_2 = object_handle;
	object_name = vcObjectGetName(vc_object_handle);
	vcObjectSetName(object_handle_2, object_name);
	ModelSetReference(object_handle_2, vcObject_model(vc_object));
	i = 0u;
	if (vcObject_material_count(vc_object) <= 0)
		return object_handle_2;
	child_ptr = vc_object + 0xC0u;
	do
	{
		ObjectCacheSetEntryObject(object_handle_2, i, MaterialInstance_material(child_ptr));
		i++;
		child_ptr += 0x24u;
	} while ((int32_t)i < vcObject_material_count(vc_object));
	return object_handle_2;
}

void RefObjectInitFields_entry(void)
{
	RefObjectInitFields(ARG32(0));
	g_esp += 4u;
}

void vcRefObject_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRefObject_InUse(ARG32(0));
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
