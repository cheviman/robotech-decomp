/**
 *    Name:        engine/vcSpline.c
 *    Description: the engine's vcSpline class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Hands back in arg1 the direction a vcSplineObject's spline runs in at the parameter arg2 (0 to 1 along
   it, times the node count to find the segment: nodes of 0x2C bytes at +0x28 of the vcSpline, count at
   +4, the spline of the object handle arg0 at +0xBC): the next node minus this one, or when this node's
   kind (+0x24) is 1 the derivative of the Hermite blend of the two; normalised and turned by the matrix
   the caller keeps in ebx. LinkNodeMoveAlongSpline uses it to aim the entity along its path. */
uint32_t SplineGetDirection(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t handle, uint32_t direction, uint32_t parameter)
{
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, vector = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, ignored64 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = direction;
	MEM32(g_esp + 0xCu) = parameter;
	eax = MEM32(g_esp + 4u);
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0x14u;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	MEM32(g_esp + 4u) = ecx;
	ecx = MEM32(ecx + 0xBCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			edx = MEM32(vcClassByType(ecx >> 16) + 0x6Cu);
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = ecx;
			esi_2 = ecx;
		}
	}
	else
		esi_2 = eax;
	g_esp = g_esp - 8u;
	f0 = x87_round((double)(int32_t)MEM32(esi_2 + 4u) * FLOAT_AT(g_esp + 0x30u));
	MEMF(g_esp + 0x30u) = (float)f0;
	MEMD(g_esp) = f0;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x0012F06Au, 0);
	ecx = g_ecx;
	edx = g_edx;
	f0_2 = x87_pop();
	MEMF(g_esp + 0x28u) = (float)x87_round(FLOAT_AT(g_esp + 0x30u) - f0_2);
	MEMD(g_esp) = FLOAT_AT(g_esp + 0x30u);
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x0012F07Eu, 0);
	f0_2 = x87_pop();
	g_esp = g_esp + 8u;
	eax = x87_ftol(f0_2);
	edx = MEM32(esi_2 + 0x28u);
	ebx_2 = MEM32(esi_2 + 8u);
	ecx = eax * 0x2Cu + edx;
	MEM32(g_esp + 8u) = ecx;
	if (ebx_2 == 0u)
		eax = ecx + 0x2Cu;
	else
	{
		t1 = eax;
		eax = edx;
		if (t1 != MEM32(esi_2 + 4u) - 1u)
			eax = ecx + 0x2Cu;
	}
	t2 = MEM32(ecx + 0x24u);
	MEM32(g_esp + 0x28u) = eax;
	if (t2 != 1u)
	{
		MEM32(g_esp + 0x20u) = g_esp + 0x10u;
		ebx_2 = MEM32(g_esp + 0x28u);
		ecx = MEM32(g_esp + 8u);
		eax = MEM32(g_esp + 0x20u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
	}
	else
	{
		f0 = FLOAT_AT(g_esp + 0x20u);
		MEMF(g_esp + 8u) = (float)x87_round(f0 + f0);
		f0 = x87_round(FLOAT_AT(g_esp + 0x20u) * FLOAT_AT(g_esp + 0x20u));
		MEMF(g_esp + 0x28u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 8u) - 1.0) - f0) * 3.0);
		f0 = x87_round(f0 * 3.0);
		f1 = x87_round(x87_round(x87_round(1.0 - x87_round(FLOAT_AT(g_esp + 0x20u) * 4.0)) + f0) * 3.0);
		f2 = x87_round(x87_round(FLOAT_AT(g_esp + 8u) - f0) * 3.0);
		MEMF(g_esp + 0x10u) = (float)x87_round(x87_round(x87_round(x87_round(f2 * FLOAT_AT(eax + 0xCu)) + x87_round(f1 * FLOAT_AT(ecx + 0x18u))) + x87_round(f0 * FLOAT_AT(eax))) + x87_round(FLOAT_AT(g_esp + 0x28u) * FLOAT_AT(ecx)));
		t4 = f2;
		f2 = f0;
		f0 = t4;
		MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f2 * FLOAT_AT(eax + 4u)) + x87_round(f0 * FLOAT_AT(eax + 0x10u))) + x87_round(f1 * FLOAT_AT(ecx + 0x1Cu))) + x87_round(FLOAT_AT(g_esp + 0x28u) * FLOAT_AT(ecx + 4u)));
		t5 = x87_round(f2 * FLOAT_AT(eax + 8u));
		MEMF(g_esp + 0x18u) = (float)x87_round(x87_round(x87_round(t5 + x87_round(f0 * FLOAT_AT(eax + 0x14u))) + x87_round(f1 * FLOAT_AT(ecx + 0x20u))) + x87_round(FLOAT_AT(g_esp + 0x28u) * FLOAT_AT(ecx + 8u)));
	}
	ecx = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	vector = MEM32(g_esp);
	VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp, &ignored64);
	edx = g_esp + 0x14u;
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x20u) = edx;
	eax = MEM32(g_esp + 0x24u);
	ebx_2 = MEM32(g_esp + 0xCu);
	ecx = MEM32(g_esp + 0x20u);
	t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
	t7 = x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx))));
	t8 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
	t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t9;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0x10u;
	return ebp;
}

/* The vcSpline class destroy: frees the spline node array (+0x28) and the spline. */
uint32_t vcSpline_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, nodes = 0, vc_spline = 0, vc_spline_2 = 0;

	vc_spline = object;
	nodes = vcSpline_nodes(vc_spline);
	g_edx = edx;
	x86_call(crt_free, 0x0012F38Eu, 1, nodes);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_spline_2 = vc_spline;
	g_edx = edx;
	x86_call(crt_free, 0x0012F394u, 1, vc_spline_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSpline size in bytes: 0x2C for the spline and 0x2C for each of its nodes (the count in its first
   word). */
uint32_t vcSpline_GetSize(uint32_t object)
{
	uint32_t eax = 0;

	eax = (vcSpline_node_count(object) + 1u) * 0x2Cu;
	return eax;
}

/* Reads the spline's node array from a file: for each node it reads three vec3s with FileReadTriples and
   two u32s with vcFileReadU32, advancing 0x2C bytes per node; called from vcSpline_Load. */
void SplineLoadNodes(uint32_t eax, uint32_t ecx, uint32_t edi)
{
	uint32_t buffer = 0, count = 0, ebx = 0, esi = 0, file = 0, ignored = 0, ignored_2 = 0, to = 0;
	uint32_t t1 = 0;

	ebx = eax;
	esi = ecx;
	if ((int32_t)ebx <= 0)
		return;
	do
	{
		count = 1u;
		buffer = esi;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi + 0xCu;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi + 0x18u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x24u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012F3EBu, 2, file, to);
		ignored_2 = g_edx;
		to = esi + 0x28u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012F3F5u, 2, file, to);
		ignored_2 = g_edx;
		esi += 0x2Cu;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
}

/* The vcSpline class create: a spline with no nodes whose box (+0x10 to +0x24) is empty (FLT_MAX for the
   minimum, -FLT_MAX for the maximum). */
uint32_t vcSpline_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x2Cu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012F419u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax + 0x10u) = 0x7F7FFFFFu;
	MEM32(eax + 0x14u) = 0x7F7FFFFFu;
	MEM32(eax + 0x18u) = 0x7F7FFFFFu;
	MEM32(eax + 0x1Cu) = 0xFF7FFFFFu;
	MEM32(eax + 0x20u) = 0xFF7FFFFFu;
	MEM32(eax + 0x24u) = 0xFF7FFFFFu;
	return eax;
}

/* The vcSpline class copy: fills the spline from the given one and gives it its own copy of the node
   array (count x 0x2C bytes). Hands back it. */
uint32_t vcSpline_Copy(uint32_t handle, uint32_t source)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle_2 = 0, nodes = 0, size = 0, vc_spline = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		vc_spline = source;
		x86_rep_movs32(ebx, vc_spline, 0xBu);
		if (MEM32(ebx + 0x28u) != 0u)
		{
			edx = MEM32(ebx) * 0x2Cu;
			size = edx;
			g_edx = edx;
			x86_call(crt_malloc, 0x0012F4AEu, 1, size);
			eax = g_eax;
			edx = g_edx;
			ecx = MEM32(ebx) * 0x2Cu;
			MEM32(ebx + 0x28u) = eax;
			nodes = vcSpline_nodes(vc_spline);
			edi = eax;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			x86_rep_movs32(edi, nodes, ecx);
			x86_rep_movs8(edi + ecx * 4u, nodes + ecx * 4u, eax_2 & 3u);
		}
		eax = ebx;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		vc_spline = source;
		x86_rep_movs32(ebx, vc_spline, 0xBu);
		if (MEM32(ebx + 0x28u) != 0u)
		{
			edx = MEM32(ebx) * 0x2Cu;
			size = edx;
			g_edx = edx;
			x86_call(crt_malloc, 0x0012F4AEu, 1, size);
			eax = g_eax;
			edx = g_edx;
			ecx = MEM32(ebx) * 0x2Cu;
			MEM32(ebx + 0x28u) = eax;
			nodes = vcSpline_nodes(vc_spline);
			edi = eax;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			x86_rep_movs32(edi, nodes, ecx);
			x86_rep_movs8(edi + ecx * 4u, nodes + ecx * 4u, eax_2 & 3u);
		}
		eax = ebx;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ebx = eax;
	vc_spline = source;
	x86_rep_movs32(ebx, vc_spline, 0xBu);
	if (MEM32(ebx + 0x28u) != 0u)
	{
		edx = MEM32(ebx) * 0x2Cu;
		size = edx;
		g_edx = edx;
		x86_call(crt_malloc, 0x0012F4AEu, 1, size);
		eax = g_eax;
		edx = g_edx;
		ecx = MEM32(ebx) * 0x2Cu;
		MEM32(ebx + 0x28u) = eax;
		nodes = vcSpline_nodes(vc_spline);
		edi = eax;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_movs32(edi, nodes, ecx);
		x86_rep_movs8(edi + ecx * 4u, nodes + ecx * 4u, eax_2 & 3u);
	}
	eax = ebx;
	return eax;
}

/* The vcSpline class load: reads its four counts and settings and its box (FileReadBox), then, when it
   has nodes, makes their array and reads them (SplineLoadNodes). Hands back 1. */
uint32_t vcSpline_Load(uint32_t file, uint32_t object)
{
	uint32_t box = 0, eax = 0, ecx = 0, edx = 0, file_2 = 0, file_3 = 0, ignored = 0, node_count = 0, size = 0, to = 0, vc_spline = 0, vc_spline_2 = 0;

	vc_spline = object;
	file_2 = file;
	vc_spline_2 = vc_spline;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0012F4F1u, 2, file_3, vc_spline_2);
	ignored = g_edx;
	to = vc_spline + 4u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0012F4FBu, 2, file_3, to);
	ignored = g_edx;
	to = vc_spline + 8u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0012F505u, 2, file_3, to);
	ignored = g_edx;
	to = vc_spline + 0xCu;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0012F50Fu, 2, file_3, to);
	ignored = g_edx;
	box = vc_spline + 0x10u;
	file_3 = file_2;
	edx = FileReadBox(file_3, box);
	node_count = vcSpline_node_count(vc_spline);
	if ((int32_t)node_count > 0)
	{
		size = node_count * 0x2Cu;
		g_edx = edx;
		x86_call(crt_malloc, 0x0012F52Bu, 1, size);
		eax = g_eax;
		edx = g_edx;
		ecx = eax;
		node_count = vcSpline_node_count(vc_spline);
		vcSpline_nodes(vc_spline) = ecx;
		SplineLoadNodes(node_count, ecx, file_2);
	}
	eax = 1u;
	return eax;
}

/* Sets the object's box at +0x10 to +infinity/-infinity and adds every spline node vertex (MEM32(spline)
   nodes, stride 0x2C, offsets 0/0xC/0x18) to it with BoxAddVertices. */
void SplineComputeBounds(uint32_t handle)
{
	uint32_t box = 0, count = 0, eax = 0, edi = 0, esi = 0, handle_2 = 0, stride = 0, vertices = 0;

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
	esi = edi + 0x10u;
	MEM32(esi) = 0x7F7FFFFFu;
	MEM32(esi + 4u) = 0x7F7FFFFFu;
	MEM32(esi + 8u) = 0x7F7FFFFFu;
	MEM32(esi + 0xCu) = 0xFF7FFFFFu;
	MEM32(esi + 0x10u) = 0xFF7FFFFFu;
	MEM32(esi + 0x14u) = 0xFF7FFFFFu;
	stride = 0x2Cu;
	vertices = MEM32(edi + 0x28u);
	count = MEM32(edi);
	box = esi;
	BoxAddVertices(box, count, vertices, stride);
	stride = 0x2Cu;
	vertices = MEM32(edi + 0x28u) + 0xCu;
	count = MEM32(edi);
	box = esi;
	BoxAddVertices(box, count, vertices, stride);
	stride = 0x2Cu;
	vertices = MEM32(edi + 0x28u) + 0x18u;
	count = MEM32(edi);
	box = esi;
	BoxAddVertices(box, count, vertices, stride);
}

void SplineGetDirection_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = SplineGetDirection(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpline_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpline_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpline_GetSize_entry(void)
{
	g_eax = vcSpline_GetSize(ARG32(1));
	g_esp += 4u;
}

void SplineLoadNodes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineLoadNodes(g_eax, g_ecx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpline_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpline_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpline_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpline_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpline_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpline_Load(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineComputeBounds_entry(void)
{
	SplineComputeBounds(ARG32(0));
	g_esp += 4u;
}
