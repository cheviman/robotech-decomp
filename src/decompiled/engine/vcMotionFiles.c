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
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0011CBE9u, 2, 1u, 0x20u);
	eax = g_eax;
	return eax;
}

/* The destroy callback of vcMotionFiles: frees its two tables (+0x1C and +0x18) and the record. */
uint32_t vcMotionFiles_Destroy(uint32_t edx, uint32_t motion_files)
{
	uint32_t eax = 0, vc_motion_files = 0;

	vc_motion_files = motion_files;
	g_edx = edx;
	x86_call(crt_free, 0x0011CBFEu, 1, vcMotionFiles_quads(vc_motion_files));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0011CC07u, 1, vcMotionFiles_motion_index(vc_motion_files));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0011CC0Du, 1, vc_motion_files);
	eax = g_eax;
	return eax;
}

/* The copy callback of vcMotionFiles: makes a new record with the other's 0x20 bytes and, when the other
   has a table of frames (+0x1C), a copy of it (0x20 bytes for each frame of each file). Hands back the
   new record. */
uint32_t vcMotionFiles_Copy(uint32_t edx, uint32_t source)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, quads = 0, vc_motion_files = 0;

	g_edx = edx;
	x86_call(crt_malloc, 0x0011CC2Bu, 1, 0x20u);
	eax = g_eax;
	edx = g_edx;
	vc_motion_files = source;
	ebx = eax;
	x86_rep_movs32(ebx, vc_motion_files, 8u);
	if (MEM32(ebx + 0x1Cu) != 0u)
	{
		esi = (MEM32(ebx + 0xCu) * MEM32(ebx)) << 5;
		g_edx = edx;
		x86_call(crt_malloc, 0x0011CC57u, 1, esi);
		eax = g_eax;
		ecx = esi;
		MEM32(ebx + 0x1Cu) = eax;
		quads = vcMotionFiles_quads(vc_motion_files);
		edi = eax;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_movs32(edi, quads, ecx);
		x86_rep_movs8(edi + ecx * 4u, quads + ecx * 4u, 0u);
	}
	return ebx;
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
	if ((int32_t)MEM32(vc_motion_files + 0x14u) > 0)
	{
		do
		{
			vcFileReadU32(file, frame);
			MEM32(vcMotionFiles_motion_index(vc_motion_files) + local->at_0 * 4u) = i_2;
			i_2++;
		} while ((int32_t)i_2 < (int32_t)MEM32(vc_motion_files + 0x14u));
	}
	g_esp = g_esp + 4u;
}

/* Reads eax 0x20-byte motion quads with FileReadQuads (or one vcFileReadIfOpen block when ebx is at
   least 7) and swaps the first two floats when ebx is below 6. */
void MotionFilesReadQuads(uint32_t quad_count, uint32_t quads, uint32_t ebx, uint32_t file)
{
	uint32_t eax = 0, ebp = 0, esi = 0;
	uint32_t t1 = 0;

	esi = quads;
	if ((int32_t)ebx >= 7)
	{
		vcFileReadIfOpen(file, esi, quad_count << 5);
		return;
	}
	if ((int32_t)quad_count <= 0)
		return;
	ebp = quad_count;
	do
	{
		FileReadQuads(file, esi, 1u);
		if ((int32_t)ebx < 6)
		{
			eax = MEM32(esi + 8u);
			MEMF(esi + 8u) = (float)FLOAT_AT(esi);
			MEM32(esi) = eax;
		}
		FileReadQuads(file, esi + 0x10u, 1u);
		esi += 0x20u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

/* Fetches the object for the given handle through vcClassByType, stores its frame count, stride and
   index count, and allocates the frame buffer (count<<5 bytes) and index buffer with crt_malloc, copying
   the source data into the frame buffer when one is given. */
uint32_t MotionFileSetupData(uint32_t ecx, uint32_t edx, uint32_t handle, uint32_t index_count, uint32_t stride, uint32_t file_count, uint32_t source)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx_2 = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			ecx = vcClass_instances(edx);
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = vc_object_cache_data;
			ebp = vc_object_cache_data;
		}
	}
	else
		ebp = vcObjectCacheData;
	edi = index_count;
	ebx = (file_count - 1u) * stride + edi;
	if ((int32_t)ebx <= 0)
		return ecx;
	esi = ebx << 5;
	g_edx = edx;
	x86_call(crt_malloc, 0x0011CDCCu, 1, esi);
	eax = g_eax;
	edx_2 = source;
	MEM32(ebp + 0x1Cu) = eax;
	if (edx_2 != 0u)
	{
		ecx_2 = esi;
		esi = edx_2;
		edx_2 = ecx_2;
		ecx_2 = ecx_2 >> 2;
		edi = eax;
		x86_rep_movs32(edi, esi, ecx_2);
		x86_rep_movs8(edi + ecx_2 * 4u, esi + ecx_2 * 4u, 0u);
		edi = index_count;
	}
	g_edx = edx_2;
	x86_call(crt_malloc, 0x0011CDFFu, 1, edi * 4u);
	eax = g_eax;
	ecx = file_count;
	MEM32(ebp + 0x18u) = eax;
	MEM32(ebp + 0x10u) = ebx;
	MEM32(ebp) = ecx;
	MEM32(ebp + 0xCu) = edi;
	MEM32(ebp + 0x14u) = stride;
	return ecx;
}

/* Resolves an object handle through vcClassByType into vcObjectCacheData and returns
   MEM32(data)*1000/FLOAT_AT(data+8). */
uint32_t ObjectCacheGetDurationMs(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax == 0u)
			return 0u;
		return x87_ftol(x87_round(x87_round((double)(int32_t)MEM32(eax) * 1e+03) / FLOAT_AT(eax + 8u)));
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return 0u;
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = eax;
	if (eax == 0u)
		return 0u;
	return x87_ftol(x87_round(x87_round((double)(int32_t)MEM32(eax) * 1e+03) / FLOAT_AT(eax + 8u)));
}

/* Resolves a handle through vcObjectCacheHandle/vcObjectCacheData and vcClassByType and returns the
   cached object's first field. (Uncertain: whether that field is the object itself or its vtable, since
   ObjectGetAttachPointBox treats the cached value as the object.) */
uint32_t ObjectCacheGetObject(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax == 0u)
			return 0u;
		return MEM32(eax);
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return 0u;
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = eax;
	if (eax == 0u)
		return 0u;
	return MEM32(eax);
}

/* Walks the frame/index buffers of the object set up by MotionFileSetupData, calling QuaternionToMatrix
   (and MatrixMultiply4x4 to combine two blocks) to emit 0x40-byte entries into the caller's output
   buffer. */
void MotionFileBuildBoneMatrices(uint32_t handle, uint32_t model_handle, uint32_t matrices, uint32_t motion_number)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, model_handle_2 = 0, quaternion = 0, vc_class = 0, vector3 = 0;
	uint32_t stack = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, matrices_2 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	matrices_2 = matrices;
	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ebp = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebp = eax;
	}
	model_handle_2 = model_handle;
	if (model_handle_2 != edx)
	{
		if (model_handle_2 == 0u || (model_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = model_handle_2;
			eax = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model_handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	edx = MEM32(eax + 0x14u);
	eax = motion_number;
	esi = MEM32(ebp + 0x1Cu);
	edi = matrices;
	if (eax == 0u || MEM32(ebp) == 0u)
	{
		stack_8C = 0u;
		if ((int32_t)MEM32(ebp + 0xCu) <= 0)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		edx += 0x3Cu;
		ebx = esi + 0x10u;
		stack_90 = edx;
		do
		{
			eax = MEM32(edx);
			quaternion = esi;
			if (eax != 0xFFFFFFFFu)
			{
				stack_88 = (eax << 6) + matrices_2;
				QuaternionToMatrix(frame + 0x40u, quaternion, ebx);
				MatrixMultiply4x4(edi, frame + 0x40u, stack_88);
			}
			else
				QuaternionToMatrix(edi, quaternion, ebx);
			eax = stack_8C + 1u;
			edx = stack_90 + 0x80u;
			edi += 0x40u;
			esi += 0x20u;
			ebx += 0x20u;
			stack_8C = eax;
			stack_90 = edx;
		} while ((int32_t)eax < (int32_t)MEM32(ebp + 0xCu));
		g_esp = g_esp + 0x80u;
		return;
	}
	stack_90 = MEM32(ebp + 0x18u);
	ecx = MEM32(ebp + 0xCu);
	eax = ((MEM32(ebp + 0x14u) * (eax - 1u) + ecx) << 5) + esi;
	stack_88 = eax;
	stack_8C = 0u;
	if ((int32_t)ecx <= 0)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	stack = edx + 0x3Cu;
	for (;;)
	{
		if (MEM32(stack_90) != 0xFFFFFFFFu)
		{
			ecx = eax;
			stack_88 = eax + 0x20u;
		}
		else
			ecx = esi;
		ebx = MEM32(stack);
		vector3 = ecx + 0x10u;
		if (ebx != 0xFFFFFFFFu)
		{
			QuaternionToMatrix(frame, ecx, vector3);
			MatrixMultiply4x4(edi, frame, (ebx << 6) + matrices_2);
		}
		else
			QuaternionToMatrix(edi, ecx, vector3);
		eax = stack_8C + 1u;
		edi += 0x40u;
		esi += 0x20u;
		stack_8C = eax;
		stack = stack + 0x80u;
		stack_90 = stack_90 + 4u;
		if ((int32_t)MEM32(ebp + 0xCu) <= (int32_t)eax)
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
	uint32_t ebp = 0, ecx = 0, edx = 0, file_2 = 0, motion_count_ptr = 0, vc_motion_files = 0;
	uint32_t version_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	if (version < 5u)
		return 0u;
	vc_motion_files = motion_files;
	file_2 = file;
	vcFileReadU32(file_2, vc_motion_files);
	motion_count_ptr = vc_motion_files + 0xCu;
	vcFileReadU32(file_2, motion_count_ptr);
	vcFileReadU32(file_2, vc_motion_files + 8u);
	vcFileReadU32(file_2, vc_motion_files + 4u);
	ebp = vc_motion_files + 0x14u;
	vcFileReadU32(file_2, ebp);
	vcFileReadU32(file_2, vc_motion_files + 0x10u);
	ecx = MEM32(motion_count_ptr);
	edx = handle_2;
	ecx = MotionFileSetupData(ecx, edx, edx, ecx, MEM32(ebp), MEM32(vc_motion_files), 0u);
	ebp = version_2;
	if (ebp >= 7u)
		vcFileReadU32s(file_2, vcMotionFiles_motion_index(vc_motion_files), MEM32(motion_count_ptr));
	else
		vcMotionFilesReadIndexTable(ecx, file_2, vc_motion_files);
	MotionFilesReadQuads(vcMotionFiles_quad_count(vc_motion_files), vcMotionFiles_quads(vc_motion_files), ebp, file_2);
	return 1u;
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
