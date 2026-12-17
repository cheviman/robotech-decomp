/**
 *    Name:        engine/vcMotionFiles.c
 *    Description: the engine's vcMotionFiles class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcMotionFiles: allocates its 0x20 bytes, zeroed. */
uint32_t vcMotionFiles_Create(uint32_t edx)
{
	uint32_t allocated = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0011CBE9u, 2, 1u, 0x20u);
	allocated = g_eax;
	return allocated;
}

/* The destroy callback of vcMotionFiles: frees its two tables (+0x1C and +0x18) and the record. */
uint32_t vcMotionFiles_Destroy(uint32_t edx, uint32_t motion_files)
{
	uint32_t freed = 0, vc_motion_files = 0;

	vc_motion_files = motion_files;
	g_edx = edx;
	x86_call(crt_free, 0x0011CBFEu, 1, vcMotionFiles_quads(vc_motion_files));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0011CC07u, 1, vcMotionFiles_motion_index(vc_motion_files));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0011CC0Du, 1, vc_motion_files);
	freed = g_eax;
	return freed;
}

/* The copy callback of vcMotionFiles: makes a new record with the other's 0x20 bytes and, when the other
   has a table of frames (+0x1C), a copy of it (0x20 bytes for each frame of each file). Hands back the
   new record. */
uint32_t vcMotionFiles_Copy(uint32_t edx, uint32_t source)
{
	uint8_t byte_count = 0;
	uint32_t allocated = 0, allocated_quads = 0, byte_count_2 = 0, copy = 0, copy_length = 0, quads = 0, quads_copy = 0, result = 0, vc_motion_files = 0;

	g_edx = edx;
	x86_call(crt_malloc, 0x0011CC2Bu, 1, 0x20u);
	allocated = g_eax;
	edx = g_edx;
	vc_motion_files = source;
	copy = allocated;
	x86_rep_movs32(copy, vc_motion_files, 8u);
	if (MEM32(copy + 0x1Cu) != 0u)
	{
		byte_count_2 = (MEM32(copy + 0xCu) * MEM32(copy)) << 5;
		g_edx = edx;
		x86_call(crt_malloc, 0x0011CC57u, 1, byte_count_2);
		allocated_quads = g_eax;
		copy_length = byte_count_2;
		MEM32(copy + 0x1Cu) = allocated_quads;
		quads = vcMotionFiles_quads(vc_motion_files);
		quads_copy = allocated_quads;
		byte_count = (uint8_t)copy_length;
		copy_length = copy_length >> 2;
		x86_rep_movs32(quads_copy, quads, copy_length);
		x86_rep_movs8(quads_copy + copy_length * 4u, quads + copy_length * 4u, 0u);
	}
	result = copy;
	return result;
}

/* Hands back the size of a vcMotionFiles in bytes: from its counts (+0xC and +0x10), four bytes a word. */
uint32_t vcMotionFiles_GetSize(uint32_t motion_files)
{
	return (vcMotionFiles_motion_count(motion_files) + vcMotionFiles_quad_count(motion_files) * 8u + 8u) << 2;
}

typedef volatile struct
{
	uint32_t at_0;
} vcMotionFilesReadIndexTable_Locals;

/* Fills the array at +0x18 with 0xFFFFFFFF and then, for each of the +0x14 entries, reads a u32 index
   with vcFileReadU32 and stores the entry number at that index, building the motion file's index table. */
void vcMotionFilesReadIndexTable(uint32_t ecx, uint32_t file, uint32_t vc_motion_files)
{
	vcMotionFilesReadIndexTable_Locals *local = NULL;
	uint32_t frame = 0, i = 0, i_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcMotionFilesReadIndexTable_Locals *)XBOX_PTR(frame);
	local->at_0 = ecx;
	i = 0u;
	if (vcMotionFiles_motion_count(vc_motion_files) > 0)
	{
		do
		{
			MEM32(vcMotionFiles_motion_index(vc_motion_files) + i * 4u) = 0xFFFFFFFFu;
			i++;
		} while ((int32_t)i < vcMotionFiles_motion_count(vc_motion_files));
	}
	i_2 = 0u;
	if (vcMotionFiles_animated_bone_count(vc_motion_files) > 0)
	{
		do
		{
			vcFileReadU32(file, frame);
			MEM32(vcMotionFiles_motion_index(vc_motion_files) + local->at_0 * 4u) = i_2;
			i_2++;
		} while ((int32_t)i_2 < vcMotionFiles_animated_bone_count(vc_motion_files));
	}
	g_esp = g_esp + 4u;
}

/* Reads eax 0x20-byte motion quads with FileReadQuads (or one vcFileReadIfOpen block when ebx is at
   least 7) and swaps the first two floats when ebx is below 6. */
void MotionFilesReadQuads(uint32_t quad_count, uint32_t quads, uint32_t version_number, uint32_t file)
{
	uint32_t quad_ptr = 0, quads_left = 0, swapped_z = 0;
	uint32_t t1 = 0;

	quad_ptr = quads;
	if ((int32_t)version_number >= 7)
	{
		vcFileReadIfOpen(file, quad_ptr, quad_count << 5);
		return;
	}
	if ((int32_t)quad_count <= 0)
		return;
	quads_left = quad_count;
	do
	{
		FileReadQuads(file, quad_ptr, 1u);
		if ((int32_t)version_number < 6)
		{
			swapped_z = MEM32(quad_ptr + 8u);
			MEMF(quad_ptr + 8u) = (float)FLOAT_AT(quad_ptr);
			MEM32(quad_ptr) = swapped_z;
		}
		FileReadQuads(file, quad_ptr + 0x10u, 1u);
		quad_ptr += 0x20u;
		t1 = quads_left;
		quads_left = t1 - 1u;
	} while (t1 != 1u);
}

/* Fetches the object for the given handle through vcClassByType, stores its frame count, stride and
   index count, and allocates the frame buffer (count<<5 bytes) and index buffer with crt_malloc, copying
   the source data into the frame buffer when one is given. */
uint32_t MotionFileSetupData(uint32_t ecx, uint32_t edx, uint32_t handle, uint32_t index_count, uint32_t stride, uint32_t file_count, uint32_t source)
{
	uint32_t byte_count = 0, copy_length = 0, edx_2 = 0, motion_count = 0, motion_index = 0, quad_count = 0, quads = 0, quads_2 = 0, source_quads = 0, vc_motion_files = 0, vc_motion_files_2 = 0, vc_motion_files_handle = 0;

	vc_motion_files_handle = handle;
	if (vc_motion_files_handle != vcObjectCacheHandle)
	{
		if (vc_motion_files_handle == 0u || (vc_motion_files_handle & ~0xFFFFFFu) != 0u)
			vc_motion_files_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_motion_files_handle;
			edx = vcClassByType(vc_motion_files_handle >> 16);
			ecx = vcClass_instances(edx);
			vc_motion_files = MEM32((vc_motion_files_handle & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = vc_motion_files;
			vc_motion_files_2 = vc_motion_files;
		}
	}
	else
		vc_motion_files_2 = vcObjectCacheData;
	motion_count = index_count;
	quad_count = (file_count - 1u) * stride + motion_count;
	if ((int32_t)quad_count <= 0)
		return ecx;
	byte_count = quad_count << 5;
	g_edx = edx;
	x86_call(crt_malloc, 0x0011CDCCu, 1, byte_count);
	quads = g_eax;
	edx_2 = source;
	vcMotionFiles_quads(vc_motion_files_2) = quads;
	if (edx_2 != 0u)
	{
		copy_length = byte_count;
		source_quads = edx_2;
		edx_2 = copy_length;
		copy_length = copy_length >> 2;
		quads_2 = quads;
		x86_rep_movs32(quads_2, source_quads, copy_length);
		x86_rep_movs8(quads_2 + copy_length * 4u, source_quads + copy_length * 4u, 0u);
		motion_count = index_count;
	}
	g_edx = edx_2;
	x86_call(crt_malloc, 0x0011CDFFu, 1, motion_count * 4u);
	motion_index = g_eax;
	ecx = file_count;
	vcMotionFiles_motion_index(vc_motion_files_2) = motion_index;
	vcMotionFiles_quad_count(vc_motion_files_2) = quad_count;
	vcMotionFiles_frame_count(vc_motion_files_2) = ecx;
	vcMotionFiles_motion_count(vc_motion_files_2) = motion_count;
	vcMotionFiles_animated_bone_count(vc_motion_files_2) = stride;
	return ecx;
}

/* Resolves an object handle through vcClassByType into vcObjectCacheData and returns
   MEM32(data)*1000/FLOAT_AT(data+8). */
uint32_t ObjectCacheGetDurationMs(uint32_t handle)
{
	uint32_t duration_ms = 0, vc_motion = 0, vc_motion_handle = 0;

	vc_motion_handle = handle;
	if (vc_motion_handle == vcObjectCacheHandle)
	{
		vc_motion = vcObjectCacheData;
		if (vc_motion == 0u)
		{
			duration_ms = 0u;
			return duration_ms;
		}
		duration_ms = x87_ftol(x87_round(x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * 1e+03) / (double)vcMotion_frame_rate(vc_motion)));
		return duration_ms;
	}
	if (vc_motion_handle == 0u || (vc_motion_handle & ~0xFFFFFFu) != 0u)
	{
		duration_ms = 0u;
		return duration_ms;
	}
	vcObjectCacheHandle = vc_motion_handle;
	vc_motion = MEM32((vc_motion_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_motion_handle >> 16)));
	vcObjectCacheData = vc_motion;
	if (vc_motion == 0u)
	{
		duration_ms = 0u;
		return duration_ms;
	}
	duration_ms = x87_ftol(x87_round(x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * 1e+03) / (double)vcMotion_frame_rate(vc_motion)));
	return duration_ms;
}

/* Resolves a handle through vcObjectCacheHandle/vcObjectCacheData and vcClassByType and returns the
   cached object's first field. (Uncertain: whether that field is the object itself or its vtable, since
   ObjectGetAttachPointBox treats the cached value as the object.) */
uint32_t ObjectCacheGetObject(uint32_t handle)
{
	uint32_t handle_2 = 0, object_data = 0, resolved = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		object_data = vcObjectCacheData;
		if (object_data == 0u)
		{
			object_data = 0u;
			return object_data;
		}
		resolved = MEM32(object_data);
		return resolved;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		object_data = 0u;
		return object_data;
	}
	vcObjectCacheHandle = handle_2;
	object_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = object_data;
	if (object_data == 0u)
	{
		object_data = 0u;
		return object_data;
	}
	resolved = MEM32(object_data);
	return resolved;
}

/* Walks the frame/index buffers of the object set up by MotionFileSetupData, calling QuaternionToMatrix
   (and MatrixMultiply4x4 to combine two blocks) to emit 0x40-byte entries into the caller's output
   buffer. */
void MotionFileBuildBoneMatrices(uint32_t handle, uint32_t model_handle, uint32_t matrices, uint32_t motion_number)
{
	uint32_t cached_handle = 0, eax = 0, frame = 0, matrix_out = 0, motion_count = 0, next_bone = 0, object_data = 0, parent_bone = 0, parent_bone_2 = 0, parent_ptr = 0, quaternion = 0, rest_quad = 0, rotation_ptr = 0, translation_ptr = 0, vc_class = 0, vc_motion_files = 0, vc_motion_files_handle = 0, vc_multi_sub_handle = 0, vector3 = 0;
	uint32_t stack = 0, stack_88 = 0, next_bone_2 = 0, motion_index = 0, matrices_2 = 0, right = 0, parent_ptr_2 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	matrices_2 = matrices;
	vc_motion_files_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_motion_files_handle != cached_handle)
	{
		if (vc_motion_files_handle == 0u || (vc_motion_files_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			vc_motion_files = 0u;
		}
		else
		{
			cached_handle = vc_motion_files_handle;
			vc_class = vcClassByType(vc_motion_files_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_motion_files_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
			vc_motion_files = object_data;
		}
	}
	else
	{
		object_data = vcObjectCacheData;
		vc_motion_files = object_data;
	}
	vc_multi_sub_handle = model_handle;
	if (vc_multi_sub_handle != cached_handle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_handle;
			object_data = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_handle >> 16)));
			vcObjectCacheData = object_data;
		}
	}
	parent_ptr = MEM32(object_data + 0x14u);
	eax = motion_number;
	rest_quad = vcMotionFiles_quads(vc_motion_files);
	matrix_out = matrices;
	if (eax == 0u || (uint32_t)vcMotionFiles_frame_count(vc_motion_files) == 0u)
	{
		next_bone_2 = 0u;
		if (vcMotionFiles_motion_count(vc_motion_files) <= 0)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		parent_ptr += 0x3Cu;
		translation_ptr = rest_quad + 0x10u;
		parent_ptr_2 = parent_ptr;
		do
		{
			parent_bone = MEM32(parent_ptr);
			quaternion = rest_quad;
			if (parent_bone != 0xFFFFFFFFu)
			{
				right = (parent_bone << 6) + matrices_2;
				QuaternionToMatrix(frame + 0x40u, quaternion, translation_ptr);
				MatrixMultiply4x4(matrix_out, frame + 0x40u, right);
			}
			else
				QuaternionToMatrix(matrix_out, quaternion, translation_ptr);
			next_bone = next_bone_2 + 1u;
			parent_ptr = parent_ptr_2 + 0x80u;
			matrix_out += 0x40u;
			rest_quad += 0x20u;
			translation_ptr += 0x20u;
			next_bone_2 = next_bone;
			parent_ptr_2 = parent_ptr;
		} while ((int32_t)next_bone < vcMotionFiles_motion_count(vc_motion_files));
		g_esp = g_esp + 0x80u;
		return;
	}
	motion_index = vcMotionFiles_motion_index(vc_motion_files);
	motion_count = vcMotionFiles_motion_count(vc_motion_files);
	eax = ((vcMotionFiles_animated_bone_count(vc_motion_files) * (eax - 1u) + motion_count) << 5) + rest_quad;
	stack_88 = eax;
	next_bone_2 = 0u;
	if ((int32_t)motion_count <= 0)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	stack = parent_ptr + 0x3Cu;
	for (;;)
	{
		if (MEM32(motion_index) != 0xFFFFFFFFu)
		{
			rotation_ptr = eax;
			stack_88 = eax + 0x20u;
		}
		else
			rotation_ptr = rest_quad;
		parent_bone_2 = MEM32(stack);
		vector3 = rotation_ptr + 0x10u;
		if (parent_bone_2 != 0xFFFFFFFFu)
		{
			QuaternionToMatrix(frame, rotation_ptr, vector3);
			MatrixMultiply4x4(matrix_out, frame, (parent_bone_2 << 6) + matrices_2);
		}
		else
			QuaternionToMatrix(matrix_out, rotation_ptr, vector3);
		next_bone = next_bone_2 + 1u;
		matrix_out += 0x40u;
		rest_quad += 0x20u;
		next_bone_2 = next_bone;
		stack = stack + 0x80u;
		motion_index = motion_index + 4u;
		if (vcMotionFiles_motion_count(vc_motion_files) <= (int32_t)next_bone)
			break;
		eax = stack_88;
	}
	g_esp = g_esp + 0x80u;
}

/* The load callback of vcMotionFiles (version 5 or later, else 0): reads its six words, sets up its
   buffers from them (MotionFileSetupData), reads the table of where each motion is (a block from version
   7, vcMotionFilesReadIndexTable before) and the quads (MotionFilesReadQuads). Hands back 1. */
uint32_t vcMotionFiles_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t motion_files)
{
	uint32_t animated_bone_count_ptr = 0, file_2 = 0, motion_count = 0, motion_count_ptr = 0, result = 0, vc_motion_files = 0, vc_motion_files_handle = 0, version_number = 0, version_number_2 = 0;
	uint32_t version_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	if (version < 5u)
	{
		result = 0u;
		return result;
	}
	vc_motion_files = motion_files;
	file_2 = file;
	vcFileReadU32(file_2, vc_motion_files);
	motion_count_ptr = vc_motion_files + 0xCu;
	vcFileReadU32(file_2, motion_count_ptr);
	vcFileReadU32(file_2, vc_motion_files + 8u);
	vcFileReadU32(file_2, vc_motion_files + 4u);
	animated_bone_count_ptr = vc_motion_files + 0x14u;
	vcFileReadU32(file_2, animated_bone_count_ptr);
	vcFileReadU32(file_2, vc_motion_files + 0x10u);
	motion_count = MEM32(motion_count_ptr);
	vc_motion_files_handle = handle_2;
	motion_count = MotionFileSetupData(motion_count, vc_motion_files_handle, vc_motion_files_handle, motion_count, MEM32(animated_bone_count_ptr), vcMotionFiles_frame_count(vc_motion_files), 0u);
	version_number_2 = version_2;
	if (version_number_2 >= 7u)
		vcFileReadU32s(file_2, vcMotionFiles_motion_index(vc_motion_files), MEM32(motion_count_ptr));
	else
		vcMotionFilesReadIndexTable(motion_count, file_2, vc_motion_files);
	version_number = version_number_2;
	MotionFilesReadQuads(vcMotionFiles_quad_count(vc_motion_files), vcMotionFiles_quads(vc_motion_files), version_number, file_2);
	result = 1u;
	return result;
}

void vcMotionFiles_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMotionFiles_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMotionFiles_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMotionFiles_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMotionFiles_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMotionFiles_Copy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMotionFiles_GetSize_entry(void)
{
	g_eax = vcMotionFiles_GetSize(ARG32(1));
	g_esp += 4u;
}

void vcMotionFilesReadIndexTable_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMotionFilesReadIndexTable(g_ecx, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionFilesReadQuads_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MotionFilesReadQuads(g_eax, g_ecx, g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionFileSetupData_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ecx = MotionFileSetupData(g_ecx, g_edx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCacheGetDurationMs_entry(void)
{
	g_eax = ObjectCacheGetDurationMs(ARG32(0));
	g_esp += 4u;
}

void ObjectCacheGetObject_entry(void)
{
	g_eax = ObjectCacheGetObject(ARG32(0));
	g_esp += 4u;
}

void MotionFileBuildBoneMatrices_entry(void)
{
	MotionFileBuildBoneMatrices(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void vcMotionFiles_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMotionFiles_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
