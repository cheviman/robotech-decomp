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
void SplineGetDirection(uint32_t ebx, uint32_t esi, uint32_t handle, uint32_t direction, uint32_t parameter)
{
	uint32_t closed = 0, edx = 0, frame = 0, ignored = 0, next_node = 0, next_node_2 = 0, node = 0, nodes = 0, out_direction = 0, segment = 0, spline = 0, spline_object = 0, spline_object_2 = 0, spline_object_3 = 0, spline_ref = 0, tangent = 0, tangent_2 = 0, vc_class = 0, vc_spline_object_handle = 0;
	uint32_t stack_1FFFF8 = 0, direction_2 = 0;
	float stack = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, ignored64 = 0, y = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	direction_2 = direction;
	vc_spline_object_handle = handle;
	edx = vcObjectCacheHandle;
	if (vc_spline_object_handle != edx)
	{
		if (vc_spline_object_handle == 0u || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
		{
			spline_object = vcObjectCacheData;
			spline_object_2 = 0u;
		}
		else
		{
			edx = vc_spline_object_handle;
			vc_class = vcClassByType(vc_spline_object_handle >> 16);
			vcObjectCacheHandle = edx;
			spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = spline_object;
			spline_object_2 = spline_object;
		}
	}
	else
	{
		spline_object = vcObjectCacheData;
		spline_object_2 = spline_object;
	}
	MEM32(frame + 0x14u) = spline_object_2;
	spline_ref = vcSplineObject_spline(spline_object_2);
	MEM32(frame + 0xCu) = ebx;
	MEM32(frame + 8u) = esi;
	if (spline_ref != edx)
	{
		if (spline_ref == 0u || (spline_ref & ~0xFFFFFFu) != 0u)
			spline = 0u;
		else
		{
			vcObjectCacheHandle = spline_ref;
			edx = vcClass_instances(vcClassByType(spline_ref >> 16));
			spline_ref = MEM32((spline_ref & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = spline_ref;
			spline = spline_ref;
		}
	}
	else
		spline = spline_object;
	f0 = x87_round((double)(int32_t)vcSpline_segment_count(spline) * x87_float(parameter));
	stack_1FFFF8 = float_to_bits((float)f0);
	MEMD(frame) = f0;
	g_ecx = spline_ref;
	g_edx = edx;
	x86_call(crt_floor, 0x0012F06Au, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	spline_ref = g_ecx;
	edx = g_edx;
	f0_2 = x87_pop();
	stack = (float)x87_round(x87_float(stack_1FFFF8) - f0_2);
	MEMD(frame) = x87_float(stack_1FFFF8);
	g_ecx = spline_ref;
	g_edx = edx;
	x86_call(crt_floor, 0x0012F07Eu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	segment = x87_ftol(f0_2);
	nodes = vcSpline_nodes(spline);
	closed = vcSpline_closed(spline);
	node = segment * 0x2Cu + nodes;
	MEM32(frame + 0x10u) = node;
	if (closed == 0u)
		next_node = node + 0x2Cu;
	else
	{
		t1 = segment;
		next_node = nodes;
		if (t1 != vcSpline_segment_count(spline) - 1u)
			next_node = node + 0x2Cu;
	}
	stack_1FFFF8 = next_node;
	if (vcSplineNode_curve(node) != 1u)
	{
		next_node_2 = stack_1FFFF8;
		node = MEM32(frame + 0x10u);
		tangent = frame + 0x18u;
		y = x87_round((double)Vector3_y(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_y(vcSplineNode_position_VA(node)));
		t2 = x87_round((double)Vector3_z(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_z(vcSplineNode_position_VA(node)));
		Vector3_x(tangent) = (float)x87_round((double)Vector3_x(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_x(vcSplineNode_position_VA(node)));
		Vector3_y(tangent) = (float)y;
		Vector3_z(tangent) = (float)t2;
	}
	else
	{
		f0 = stack;
		MEMF(frame + 0x10u) = (float)x87_round(f0 + f0);
		f0 = x87_round((double)stack * stack);
		stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x10u) - 1.0) - f0) * 3.0));
		f0 = x87_round(f0 * 3.0);
		f1 = x87_round(x87_round(x87_round(1.0 - x87_round(stack * 4.0)) + f0) * 3.0);
		f2 = x87_round(x87_round(FLOAT_AT(frame + 0x10u) - f0) * 3.0);
		MEMF(frame + 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f2 * (double)Vector3_x(vcSplineNode_handle_in_VA(next_node))) + x87_round(f1 * (double)Vector3_x(vcSplineNode_handle_out_VA(node)))) + x87_round(f0 * (double)Vector3_x(vcSplineNode_position_VA(next_node)))) + x87_round(x87_float(stack_1FFFF8) * (double)Vector3_x(vcSplineNode_position_VA(node))));
		t3 = f2;
		f2 = f0;
		f0 = t3;
		MEMF(frame + 0x1Cu) = (float)x87_round(x87_round(x87_round(x87_round(f2 * (double)Vector3_y(vcSplineNode_position_VA(next_node))) + x87_round(f0 * (double)Vector3_y(vcSplineNode_handle_in_VA(next_node)))) + x87_round(f1 * (double)Vector3_y(vcSplineNode_handle_out_VA(node)))) + x87_round(x87_float(stack_1FFFF8) * (double)Vector3_y(vcSplineNode_position_VA(node))));
		t4 = x87_round(f2 * (double)Vector3_z(vcSplineNode_position_VA(next_node)));
		MEMF(frame + 0x20u) = (float)x87_round(x87_round(x87_round(t4 + x87_round(f0 * (double)Vector3_z(vcSplineNode_handle_in_VA(next_node)))) + x87_round(f1 * (double)Vector3_z(vcSplineNode_handle_out_VA(node)))) + x87_round(x87_float(stack_1FFFF8) * (double)Vector3_z(vcSplineNode_position_VA(node))));
	}
	MEM32(frame + 4u) = frame + 0x18u;
	VectorNormalize(MEM32(frame + 4u), &ignored, &ignored64);
	out_direction = direction_2;
	spline_object_3 = MEM32(frame + 0x14u);
	tangent_2 = frame + 0x18u;
	t5 = x87_round((double)vcSceneObject_rotation(spline_object_3)[2] * (double)Vector3_z(tangent_2));
	t6 = x87_round((double)vcSceneObject_rotation(spline_object_3)[5] * (double)Vector3_z(tangent_2));
	y = x87_round(t6 + x87_round(x87_round((double)vcSceneObject_rotation(spline_object_3)[4] * (double)Vector3_y(tangent_2)) + x87_round((double)vcSceneObject_rotation(spline_object_3)[3] * (double)Vector3_x(tangent_2))));
	t7 = x87_round((double)vcSceneObject_rotation(spline_object_3)[8] * (double)Vector3_z(tangent_2));
	t8 = x87_round(t7 + x87_round(x87_round((double)vcSceneObject_rotation(spline_object_3)[7] * (double)Vector3_y(tangent_2)) + x87_round((double)vcSceneObject_rotation(spline_object_3)[6] * (double)Vector3_x(tangent_2))));
	Vector3_x(out_direction) = (float)x87_round(t5 + x87_round(x87_round((double)vcSceneObject_rotation(spline_object_3)[1] * (double)Vector3_y(tangent_2)) + x87_round((double)vcSceneObject_rotation(spline_object_3)[0] * (double)Vector3_x(tangent_2))));
	Vector3_y(out_direction) = (float)y;
	Vector3_z(out_direction) = (float)t8;
	g_esp = g_esp + 0x24u;
}

/* The vcSpline class destroy: frees the spline node array (+0x28) and the spline. */
uint32_t vcSpline_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t result = 0, vc_spline = 0;

	vc_spline = object;
	g_edx = edx;
	x86_call(crt_free, 0x0012F38Eu, 1, vcSpline_nodes(vc_spline));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0012F394u, 1, vc_spline);
	result = g_eax;
	return result;
}

/* The vcSpline size in bytes: 0x2C for the spline and 0x2C for each of its nodes (the count in its first
   word). */
uint32_t vcSpline_GetSize(uint32_t object)
{
	return (vcSpline_node_count(object) + 1u) * 0x2Cu;
}

/* Reads the spline's node array from a file: for each node it reads three vec3s with FileReadTriples and
   two u32s with vcFileReadU32, advancing 0x2C bytes per node; called from vcSpline_Load. */
void SplineLoadNodes(uint32_t node_count, uint32_t nodes, uint32_t file)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, nodes_left = 0;
	uint32_t t1 = 0;

	nodes_left = node_count;
	node = nodes;
	if ((int32_t)nodes_left > 0)
	{
		do
		{
			FileReadTriples(file, node, 1u, &ignored, &ignored_2);
			FileReadTriples(file, node + 0xCu, 1u, &ignored, &ignored_2);
			FileReadTriples(file, node + 0x18u, 1u, &ignored, &ignored_2);
			vcFileReadU32(file, node + 0x24u);
			vcFileReadU32(file, node + 0x28u);
			node += 0x2Cu;
			t1 = nodes_left;
			nodes_left = t1 - 1u;
		} while (t1 != 1u);
	}
}

/* The vcSpline class create: a spline with no nodes whose box (+0x10 to +0x24) is empty (FLT_MAX for the
   minimum, -FLT_MAX for the maximum). */
uint32_t vcSpline_Create(uint32_t edx)
{
	uint32_t spline = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0012F419u, 2, 1u, 0x2Cu);
	spline = g_eax;
	LevelBox_min_x(vcSpline_bounds_VA(spline)) = 3.4028235e+38f;
	LevelBox_min_y(vcSpline_bounds_VA(spline)) = 3.4028235e+38f;
	LevelBox_min_z(vcSpline_bounds_VA(spline)) = 3.4028235e+38f;
	LevelBox_max_x(vcSpline_bounds_VA(spline)) = -3.4028235e+38f;
	LevelBox_max_y(vcSpline_bounds_VA(spline)) = -3.4028235e+38f;
	LevelBox_max_z(vcSpline_bounds_VA(spline)) = -3.4028235e+38f;
	return spline;
}

/* The vcSpline class copy: fills the spline from the given one and gives it its own copy of the node
   array (count x 0x2C bytes). Hands back it. */
uint32_t vcSpline_Copy(uint32_t handle, uint32_t source)
{
	uint8_t size_low = 0;
	uint32_t copy_size = 0, new_nodes = 0, new_nodes_2 = 0, node_bytes = 0, nodes = 0, spline = 0, vc_spline = 0, vc_spline_2 = 0, vc_spline_handle = 0;

	vc_spline_handle = handle;
	if (vc_spline_handle == vcObjectCacheHandle)
	{
		spline = vcObjectCacheData;
		vc_spline_2 = source;
		x86_rep_movs32(spline, vc_spline_2, 0xBu);
		if (vcSpline_nodes(spline) != 0u)
		{
			node_bytes = vcSpline_node_count(spline) * 0x2Cu;
			g_edx = node_bytes;
			x86_call(crt_malloc, 0x0012F4AEu, 1, node_bytes);
			new_nodes = g_eax;
			copy_size = vcSpline_node_count(spline) * 0x2Cu;
			vcSpline_nodes(spline) = new_nodes;
			nodes = vcSpline_nodes(vc_spline_2);
			new_nodes_2 = new_nodes;
			size_low = (uint8_t)copy_size;
			copy_size = copy_size >> 2;
			x86_rep_movs32(new_nodes_2, nodes, copy_size);
			x86_rep_movs8(new_nodes_2 + copy_size * 4u, nodes + copy_size * 4u, size_low & 3u);
		}
		return spline;
	}
	if (vc_spline_handle == 0u || (vc_spline_handle & ~0xFFFFFFu) != 0u)
	{
		spline = 0u;
		vc_spline_2 = source;
		x86_rep_movs32(spline, vc_spline_2, 0xBu);
		if (vcSpline_nodes(spline) != 0u)
		{
			node_bytes = vcSpline_node_count(spline) * 0x2Cu;
			g_edx = node_bytes;
			x86_call(crt_malloc, 0x0012F4AEu, 1, node_bytes);
			new_nodes = g_eax;
			copy_size = vcSpline_node_count(spline) * 0x2Cu;
			vcSpline_nodes(spline) = new_nodes;
			nodes = vcSpline_nodes(vc_spline_2);
			new_nodes_2 = new_nodes;
			size_low = (uint8_t)copy_size;
			copy_size = copy_size >> 2;
			x86_rep_movs32(new_nodes_2, nodes, copy_size);
			x86_rep_movs8(new_nodes_2 + copy_size * 4u, nodes + copy_size * 4u, size_low & 3u);
		}
		return spline;
	}
	vcObjectCacheHandle = vc_spline_handle;
	vc_spline = MEM32((vc_spline_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_spline_handle >> 16)));
	vcObjectCacheData = vc_spline;
	spline = vc_spline;
	vc_spline_2 = source;
	x86_rep_movs32(spline, vc_spline_2, 0xBu);
	if (vcSpline_nodes(spline) != 0u)
	{
		node_bytes = vcSpline_node_count(spline) * 0x2Cu;
		g_edx = node_bytes;
		x86_call(crt_malloc, 0x0012F4AEu, 1, node_bytes);
		new_nodes = g_eax;
		copy_size = vcSpline_node_count(spline) * 0x2Cu;
		vcSpline_nodes(spline) = new_nodes;
		nodes = vcSpline_nodes(vc_spline_2);
		new_nodes_2 = new_nodes;
		size_low = (uint8_t)copy_size;
		copy_size = copy_size >> 2;
		x86_rep_movs32(new_nodes_2, nodes, copy_size);
		x86_rep_movs8(new_nodes_2 + copy_size * 4u, nodes + copy_size * 4u, size_low & 3u);
	}
	return spline;
}

/* The vcSpline class load: reads its four counts and settings and its box (FileReadBox), then, when it
   has nodes, makes their array and reads them (SplineLoadNodes). Hands back 1. */
uint32_t vcSpline_Load(uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0, new_nodes = 0, node_count = 0, result = 0, vc_spline = 0, vc_spline_node = 0;

	vc_spline = object;
	file_2 = file;
	vcFileReadU32(file_2, vc_spline);
	vcFileReadU32(file_2, vc_spline + 4u);
	vcFileReadU32(file_2, vc_spline + 8u);
	vcFileReadU32(file_2, vc_spline + 0xCu);
	result = FileReadBox(file_2, vc_spline + 0x10u);
	node_count = vcSpline_node_count(vc_spline);
	if ((int32_t)node_count > 0)
	{
		g_edx = result;
		x86_call(crt_malloc, 0x0012F52Bu, 1, node_count * 0x2Cu);
		new_nodes = g_eax;
		vc_spline_node = new_nodes;
		node_count = vcSpline_node_count(vc_spline);
		vcSpline_nodes(vc_spline) = vc_spline_node;
		SplineLoadNodes(node_count, vc_spline_node, file_2);
	}
	return 1u;
}

/* Sets the object's box at +0x10 to +infinity/-infinity and adds every spline node vertex (MEM32(spline)
   nodes, stride 0x2C, offsets 0/0xC/0x18) to it with BoxAddVertices. */
void SplineComputeBounds(uint32_t handle)
{
	uint32_t bounds = 0, spline = 0, vc_spline = 0, vc_spline_handle = 0;

	vc_spline_handle = handle;
	if (vc_spline_handle != vcObjectCacheHandle)
	{
		if (vc_spline_handle == 0u || (vc_spline_handle & ~0xFFFFFFu) != 0u)
			spline = 0u;
		else
		{
			vcObjectCacheHandle = vc_spline_handle;
			vc_spline = MEM32((vc_spline_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_spline_handle >> 16)));
			vcObjectCacheData = vc_spline;
			spline = vc_spline;
		}
	}
	else
		spline = vcObjectCacheData;
	bounds = spline + 0x10u;
	LevelBox_min_x(bounds) = 3.4028235e+38f;
	LevelBox_min_y(bounds) = 3.4028235e+38f;
	LevelBox_min_z(bounds) = 3.4028235e+38f;
	LevelBox_max_x(bounds) = -3.4028235e+38f;
	LevelBox_max_y(bounds) = -3.4028235e+38f;
	LevelBox_max_z(bounds) = -3.4028235e+38f;
	BoxAddVertices(bounds, vcSpline_node_count(spline), vcSpline_nodes(spline), 0x2Cu);
	BoxAddVertices(bounds, vcSpline_node_count(spline), vcSpline_nodes(spline) + 0xCu, 0x2Cu);
	BoxAddVertices(bounds, vcSpline_node_count(spline), vcSpline_nodes(spline) + 0x18u, 0x2Cu);
}

void SplineGetDirection_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineGetDirection(g_ebx, g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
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
