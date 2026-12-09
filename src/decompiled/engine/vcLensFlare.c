/**
 *    Name:        engine/vcLensFlare.c
 *    Description: the engine's vcLensFlare class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcLensFlare: allocates its 0x150 bytes, zeroed. */
uint32_t vcLensFlare_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x150u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00125EECu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax + 0x14Cu) = 0u;
	return eax;
}

/* The destroy callback of vcLensFlare: lets go of the five pictures (+0xC) and the five sprites that
   show them (0x3C bytes each from +0x20) and frees the record. */
uint32_t vcLensFlare_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, field = 0, handle = 0, ignored = 0, ignored_2 = 0, object_2 = 0, ptr = 0;
	uint32_t t1 = 0;

	object_2 = object;
	edi = object_2 + 0x20u;
	esi = object_2 + 0xCu;
	ebx = 5u;
	do
	{
		handle = MEM32(esi);
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x00125F1Bu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		field = edi;
		vcObjectReleaseField(field, &ignored, &edx);
		esi += 4u;
		edi += 0x3Cu;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	ptr = object_2;
	g_edx = edx;
	x86_call(crt_free, 0x00125F33u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The collect callback of vcLensFlare: collects its five pictures (vcObjectCollectChanged) and hands
   back the changed bits it was given with theirs. */
uint32_t vcLensFlare_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, list_3 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	list_2 = list;
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		list_3 = list_2;
		handle = MEM32(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00125F61u, 2, handle, list_3);
		ebx |= eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	eax = ebx;
	return eax;
}

/* Hands back the size of a vcLensFlare: 0x150 bytes, and with a what to count the sizes of its five
   pictures. */
uint32_t vcLensFlare_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, what_2 = 0, what_3 = 0;
	uint32_t t1 = 0;

	what_2 = what;
	ebx = 0x150u;
	if (what_2 == 0u)
	{
		eax = ebx;
		return eax;
	}
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		what_3 = what_2;
		handle = MEM32(esi);
		eax = x86_call(vcObjectGetSize_entry, 0x00125FA9u, 2, handle, what_3);
		ebx += eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	eax = ebx;
	return eax;
}

/* The reload callback of vcLensFlare: skips the three words at the start of the file and reloads the
   sprites of its five pictures. Hands back 1. */
uint32_t vcLensFlare_Reload(uint32_t handle, uint32_t file)
{
	uint32_t bytes = 0, eax = 0, ecx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, handle_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	bytes = 0xCu;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x00125FCFu, 2, file_3, bytes);
	esi = saved_handle;
	edi = 0xCu;
	do
	{
		if (esi != vcObjectCacheHandle)
		{
			if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				ecx = vcClassByType(esi >> 16);
				vcObjectCacheHandle = esi;
				eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		handle_2 = MEM32(edi + eax);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x00126031u, 2, file_3, handle_2);
		edi += 4u;
	} while ((int32_t)edi < 0x20);
	eax = 1u;
	return eax;
}

/* Puts a picture in one of a lens flare's five places (vcLensFlare.pictures), moving the references, and
   sets that place's quad to the picture's size, centred. */
void LensFlareElementSetObject(uint32_t handle, uint32_t picture, uint32_t slot)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, element = 0, esi = 0, field = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, offset_x = 0, offset_y = 0, slot_2 = 0, width = 0;
	uint32_t saved_picture = 0, stack = 0;
	double f0 = 0;

	stack = handle;
	saved_picture = picture;
	eax = stack;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	slot_2 = slot;
	handle = MEM32(ebx + slot_2 * 4u + 0xCu);
	x86_call(vcObjectRelease_entry, 0x001260AAu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	esi = saved_picture;
	handle = esi;
	x86_call(vcObjectAddRef_entry, 0x001260B4u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(ebx + slot_2 * 4u + 0xCu) = eax;
	ebx = slot_2 * 0x3Cu + ebx + 0x20u;
	field = ebx;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	if (esi == vcObjectCacheHandle)
	{
		edi = vcObjectCacheData;
		height = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu));
		width = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u));
		object = esi;
		element = ebx;
		UiElementInit(element, object, width, height);
		eax = MEM32(edi + 0x1Cu);
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		eax = MEM32(edi + 0x18u);
		f0 = (double)(int32_t)stack;
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		offset_y = float_to_bits((float)f0);
		offset_x = float_to_bits((float)(double)(int32_t)stack);
		element = ebx;
		QuadSetOffset(element, offset_x, offset_y);
		return;
	}
	if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		height = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu));
		width = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u));
		object = esi;
		element = ebx;
		UiElementInit(element, object, width, height);
		eax = MEM32(edi + 0x1Cu);
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		eax = MEM32(edi + 0x18u);
		f0 = (double)(int32_t)stack;
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		offset_y = float_to_bits((float)f0);
		offset_x = float_to_bits((float)(double)(int32_t)stack);
		element = ebx;
		QuadSetOffset(element, offset_x, offset_y);
		return;
	}
	ecx = vcClassByType(esi >> 16);
	vcObjectCacheHandle = esi;
	edi = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = edi;
	height = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu));
	width = float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u));
	object = esi;
	element = ebx;
	UiElementInit(element, object, width, height);
	eax = MEM32(edi + 0x1Cu);
	stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
	eax = MEM32(edi + 0x18u);
	f0 = (double)(int32_t)stack;
	stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
	offset_y = float_to_bits((float)f0);
	offset_x = float_to_bits((float)(double)(int32_t)stack);
	element = ebx;
	QuadSetOffset(element, offset_x, offset_y);
}

/* Says whether anything in the scene stands on the 50000 unit ray from a point along a direction,
   leaving out what the layers mask does: the lens flare's test that it is not hidden. */
void SceneRaycastSegment(uint32_t layers, uint32_t *p_origin, uint32_t *p_direction, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t origin = *p_origin;
	uint32_t direction = *p_direction;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx = 0, filter = 0, hit = 0, ignored = 0, ray = 0, vector = 0, x = 0, y = 0, y_2 = 0, z = 0, z_2 = 0;
	uint32_t saved_layers = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x48u;
	saved_layers = layers;
	MEM32(g_esp + 0xCu) = Vector3_x_BITS(direction);
	y = Vector3_y_BITS(direction);
	z_2 = Vector3_z_BITS(direction);
	MEM32(g_esp + 0x10u) = y;
	x = Vector3_x_BITS(origin);
	MEM32(g_esp + 0x14u) = z_2;
	y_2 = Vector3_y_BITS(origin);
	MEM32(g_esp) = x;
	z = Vector3_z_BITS(origin);
	vector = g_esp + 0xCu;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	MEM32(g_esp + 4u) = y_2;
	MEM32(g_esp + 8u) = z;
	MEM32(g_esp + 0x18u) = 0x47435000u;
	VectorNormalize(y_2, vector, &ignored, p_ebx, p_ebp, &ignored64);
	hit = g_esp + 0x1Cu;
	filter = 1u;
	ray = g_esp;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x24u) = saved_layers;
	SceneHitTreeRaycast(ray, filter, hit, &eax, &ecx);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	g_esp = g_esp + 0x48u;
	*p_origin = eax;
	*p_direction = ecx;
}

/* Draws a lens flare in a view: when its place is ahead of the camera, on the screen and not hidden
   (SceneRaycastSegment), draws the quads of ScreenQuadList, the glow at its spot and the reflections
   along the line to the screen's middle, fainter the farther from it. */
void LensFlareDraw(uint32_t edi, uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t a = 0, additive = 0, b = 0, camera = 0, camera_2 = 0, color = 0, degrees = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, element = 0, esi = 0, ignored = 0, ignored_3 = 0, layers = 0, material = 0, out = 0, scale = 0, screen_x = 0, screen_y = 0, vector = 0, vector_2 = 0, world_point = 0, x = 0, y = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = view;
	eax = MEM32(g_esp + 4u);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0x5Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0x10u) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x10u) = eax;
		}
		edi_2 = MEM32(g_esp + 0x10u);
	}
	else
	{
		edi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x10u) = edi_2;
	}
	ebp_2 = MEM32(g_esp + 0x70u);
	eax = MEM32(ebp_2 + 0x1B4u);
	ecx = MEM32(ebp_2 + 0x1B8u);
	MEM32(g_esp + 0x38u) = MEM32(ebp_2 + 0x1B0u);
	MEM32(g_esp + 0x3Cu) = eax;
	MEM32(g_esp + 0x40u) = ecx;
	MEM32(g_esp + 0x18u) = g_esp + 0x2Cu;
	ebx_2 = MEM32(g_esp + 0x10u);
	ecx = MEM32(g_esp + 0x70u);
	eax = MEM32(g_esp + 0x18u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	vector = MEM32(g_esp);
	VectorNormalize(ecx, vector, &eax, &ebx_2, &ebp_2, &ignored64);
	ecx = g_esp + 0x30u;
	edx = g_esp + 0x3Cu;
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x70u) = ecx;
	MEM32(g_esp + 0x18u) = edx;
	ebx_2 = MEM32(g_esp + 0x18u);
	ecx = MEM32(g_esp + 0x70u);
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 0x14u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
	f0 = FLOAT_AT(g_esp + 0x14u);
	t3 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
	if (f0 < t3)
	{
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x5Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		return;
	}
	eax = MEM32(ebp_2 + 0x2C8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_esi;
	MEM32(g_esp + 0x74u) = eax - MEM32(ebp_2 + 0x2C0u);
	f0 = (double)(int32_t)MEM32(g_esp + 0x74u);
	ecx = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	edx = g_esp + 0x74u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	MEMF(g_esp + 0x3Cu) = (float)x87_round(f0 / f0);
	camera = MEM32(g_esp);
	world_point = MEM32(g_esp + 4u);
	screen_x = MEM32(g_esp + 8u);
	screen_y = MEM32(g_esp + 0xCu);
	CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp_2);
	eax = MEM32(g_esp + 0x80u);
	ecx = MEM32(ebp_2 + 0x2C0u);
	g_esp = g_esp + 0x10u;
	if ((int32_t)eax <= (int32_t)ecx || (int32_t)MEM32(ebp_2 + 0x2C8u) <= (int32_t)eax)
	{
		*p_esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x5Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		return;
	}
	eax = MEM32(g_esp + 0x10u);
	if ((int32_t)eax <= (int32_t)MEM32(ebp_2 + 0x2C4u) || (int32_t)MEM32(ebp_2 + 0x2CCu) <= (int32_t)eax)
	{
		*p_esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x5Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(edi_2 + 0x14Cu);
	eax = ebp_2;
	ecx = edi_2;
	layers = MEM32(g_esp);
	SceneRaycastSegment(layers, &eax, &ecx, &ebx_2, &ebp_2);
	g_esp = g_esp + 4u;
	if (eax != 0u)
	{
		*p_esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x5Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		return;
	}
	ecx = MEM32(ebp_2 + 0x2C8u);
	f0 = (double)(int32_t)MEM32(g_esp + 0x70u);
	edx = MEM32(ebp_2 + 0x2CCu);
	MEM32(g_esp + 0x50u) = eax;
	eax = MEM32(ebp_2 + 0x2C0u);
	MEMF(g_esp + 0x48u) = (float)f0;
	ecx = ((int32_t)(ecx - eax) >> 1) + eax;
	eax = MEM32(ebp_2 + 0x2C4u);
	MEMF(g_esp + 0x4Cu) = (float)(double)(int32_t)MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0x74u) = ecx;
	edx = ((int32_t)(edx - eax) >> 1) + eax;
	eax = g_esp + 0x48u;
	MEMF(g_esp + 0x30u) = (float)(double)(int32_t)MEM32(g_esp + 0x74u);
	MEM32(g_esp + 0x74u) = edx;
	f0 = (double)(int32_t)MEM32(g_esp + 0x74u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ecx = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	MEMF(g_esp + 0x3Cu) = (float)f0;
	edx = g_esp + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MEM32(g_esp + 0x44u) = 0u;
	out = MEM32(g_esp);
	a = MEM32(g_esp + 4u);
	b = MEM32(g_esp + 8u);
	VectorSubtract(out, a, b);
	eax = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	vector = MEM32(g_esp);
	f0_2 = VectorLength(vector);
	MEMF(g_esp + 0x28u) = (float)f0_2;
	ecx = g_esp + 0x4Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	vector = MEM32(g_esp);
	VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp_2, &ignored64);
	f0 = FLOAT_AT(g_esp + 0x44u);
	g_esp = g_esp + 0x14u;
	eax = x87_ftol(f0);
	f0 = FLOAT_AT(g_esp + 0x34u);
	MEM32(g_esp + 0x70u) = eax;
	edx = MEM32(ebp_2 + 0x2C4u);
	ebx_2 = MEM32(ebp_2 + 0x2C0u);
	MEM32(g_esp + 0x10u) = x87_ftol(f0);
	eax = MEM32(ebp_2 + 0x2CCu) - edx;
	ecx = eax - ((int32_t)eax >> 31);
	eax = MEM32(ebp_2 + 0x2C8u) - ebx_2;
	eax = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
	ecx = (int32_t)ecx >> 1;
	MEM32(g_esp + 0x74u) = eax * eax + ecx * ecx;
	f0 = x87_round(sqrt((double)(int32_t)MEM32(g_esp + 0x74u)));
	if (!(FLOAT_AT(g_esp + 0x18u) < f0))
		MEM32(g_esp + 0x1Cu) = 0u;
	else
		MEMF(g_esp + 0x1Cu) = (float)x87_round(1.0 - x87_round(FLOAT_AT(g_esp + 0x18u) / f0));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	material = MEM32(g_esp);
	camera_2 = MEM32(g_esp + 4u);
	RenderMaterialBind(material, camera_2, &ignored, &ecx, &ebx_2, &ebp_2, p_esi, &edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	additive = MEM32(g_esp);
	RenderStateSetPair(additive, &ignored, &ecx);
	eax = ScreenQuadListCount;
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0x74u) = 0u;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		additive = MEM32(g_esp);
		RenderStateSetPair(additive, &eax, &ecx);
		g_esp = g_esp + 4u;
		*p_esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x5Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		return;
	}
	esi = ScreenQuadList_VA;
	for (;;)
	{
		if (FLOAT_AT(g_esp + 0x18u) > 0.0)
		{
			f0 = FLOAT_AT(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			ecx = g_esp + 0x40u;
			edx = g_esp + 0x64u;
			MEMF(g_esp) = (float)x87_round(f0 * FLOAT_AT(esi + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			out = MEM32(g_esp);
			vector_2 = MEM32(g_esp + 4u);
			scale = MEM32(g_esp + 8u);
			VectorScale(out, vector_2, scale);
			eax = g_esp + 0x6Cu;
			ecx = g_esp + 0x3Cu;
			edx = g_esp + 0x60u;
			g_esp = g_esp + 0xCu;
			MEM32(g_esp + 0x24u) = eax;
			MEM32(g_esp + 0x28u) = ecx;
			MEM32(g_esp + 0x20u) = edx;
			ebx_2 = MEM32(g_esp + 0x28u);
			ecx = MEM32(g_esp + 0x24u);
			eax = MEM32(g_esp + 0x20u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			f0 = FLOAT_AT(g_esp + 0x58u);
			MEM32(g_esp + 0x70u) = x87_ftol(FLOAT_AT(g_esp + 0x54u));
			MEM32(g_esp + 0x10u) = x87_ftol(f0);
		}
		MEMF(MEM32(esi) * 0x3Cu + edi_2 + 0x38u) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) * FLOAT_AT(esi + 8u));
		edi_2 = MEM32(esi + 0xCu);
		ecx = edi_2 >> 24;
		MEM32(g_esp + 0x28u) = ecx;
		f0 = (double)(int32_t)MEM32(g_esp + 0x28u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		edx = MEM32(esi) * 0x3Cu;
		eax = (x87_ftol(x87_round(f0 * FLOAT_AT(g_esp + 0x1Cu))) << 24) | (edi_2 & 0xFFFFFFu);
		edi_2 = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx + edi_2 + 0x20u;
		element = MEM32(g_esp);
		color = MEM32(g_esp + 4u);
		UiElementSetColor(element, color);
		ecx = ScreenQuadListCount;
		ebx_2 = MEM32(g_esp + 0x7Cu);
		eax = ecx - 2u;
		g_esp = g_esp + 8u;
		if (ebx_2 == eax || ebx_2 == ecx - 1u)
		{
			if (esi != ScreenQuadList_VA)
			{
				ecx--;
				if (ebx_2 != ecx)
				{
					if (ebx_2 == eax)
					{
						MEM32(g_esp + 0x74u) = (int32_t)(MEM32(ebp_2 + 0x2C8u) - MEM32(ebp_2 + 0x2C0u)) >> 1;
						f0 = (double)(int32_t)MEM32(g_esp + 0x74u);
						f1 = (double)(int32_t)MEM32(g_esp + 0x70u);
						if (!(f1 <= f0))
							MEMF(MEM32(esi) * 0x3Cu + edi_2 + 0x38u) = (float)x87_round(x87_round(x87_round(1.0 - x87_round(x87_round(f1 - f0) / f0)) * 0.8f) + 0.7f);
						else
							MEMF(MEM32(esi) * 0x3Cu + edi_2 + 0x38u) = (float)x87_round(x87_round(x87_round(f1 / f0) * 0.8f) + 0.7f);
						f0 = (double)(int32_t)MEM32(g_esp + 0x10u);
						g_esp = g_esp - 8u;
						ecx = MEM32(esi) * 0x3Cu;
						MEMF(g_esp + 4u) = (float)f0;
						MEMF(g_esp) = (float)(double)(int32_t)MEM32(g_esp + 0x78u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx + edi_2 + 0x20u;
						element = MEM32(g_esp);
						x = MEM32(g_esp + 4u);
						y = MEM32(g_esp + 8u);
						QuadDrawClipped(element, x, y, &ignored, &ecx, &ignored_3);
						g_esp = g_esp + 0xCu;
					}
				}
				else
				{
					eax = MEM32(ebp_2 + 0x2C8u) - MEM32(ebp_2 + 0x2C0u);
					MEMF(g_esp + 0x74u) = (float)(double)(int32_t)MEM32(g_esp + 0x70u);
					MEM32(g_esp + 0x28u) = eax;
					ecx = MEM32(g_esp + 0x74u);
					f0 = x87_round(FLOAT_AT(g_esp + 0x74u) / (double)(int32_t)MEM32(g_esp + 0x28u));
					g_esp = g_esp - 8u;
					eax = MEM32(esi) * 0x3Cu + edi_2 + 0x20u;
					MEMF(g_esp + 4u) = (float)x87_round(f0 * 3.6e+02);
					MEMF(g_esp) = (float)(double)(int32_t)MEM32(g_esp + 0x18u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					element = MEM32(g_esp);
					x = MEM32(g_esp + 4u);
					y = MEM32(g_esp + 8u);
					degrees = MEM32(g_esp + 0xCu);
					QuadDrawRotated(element, x, y, degrees, &ignored, &ecx);
					g_esp = g_esp + 0x10u;
				}
			}
			else
			{
				edx = MEM32(ebp_2 + 0x2C8u) - MEM32(ebp_2 + 0x2C0u);
				MEMF(g_esp + 0x74u) = (float)(double)(int32_t)MEM32(g_esp + 0x70u);
				MEM32(g_esp + 0x28u) = edx;
				eax = MEM32(g_esp + 0x74u);
				f0 = x87_round(FLOAT_AT(g_esp + 0x74u) / (double)(int32_t)MEM32(g_esp + 0x28u));
				g_esp = g_esp - 8u;
				edx = MEM32(esi) * 0x3Cu + edi_2 + 0x20u;
				MEMF(g_esp + 4u) = (float)x87_round(f0 * -1.8e+02);
				MEMF(g_esp) = (float)(double)(int32_t)MEM32(g_esp + 0x18u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				degrees = MEM32(g_esp + 0xCu);
				QuadDrawRotated(element, x, y, degrees, &ignored, &ecx);
				g_esp = g_esp + 0x10u;
			}
		}
		else if (esi == ScreenQuadList_VA)
		{
			edx = MEM32(ebp_2 + 0x2C8u) - MEM32(ebp_2 + 0x2C0u);
			MEMF(g_esp + 0x74u) = (float)(double)(int32_t)MEM32(g_esp + 0x70u);
			MEM32(g_esp + 0x28u) = edx;
			eax = MEM32(g_esp + 0x74u);
			f0 = x87_round(FLOAT_AT(g_esp + 0x74u) / (double)(int32_t)MEM32(g_esp + 0x28u));
			g_esp = g_esp - 8u;
			edx = MEM32(esi) * 0x3Cu + edi_2 + 0x20u;
			MEMF(g_esp + 4u) = (float)x87_round(f0 * -1.8e+02);
			MEMF(g_esp) = (float)(double)(int32_t)MEM32(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			degrees = MEM32(g_esp + 0xCu);
			QuadDrawRotated(element, x, y, degrees, &ignored, &ecx);
			g_esp = g_esp + 0x10u;
		}
		else
		{
			f0 = (double)(int32_t)MEM32(g_esp + 0x10u);
			g_esp = g_esp - 8u;
			eax = MEM32(esi) * 0x3Cu;
			MEMF(g_esp + 4u) = (float)f0;
			MEMF(g_esp) = (float)(double)(int32_t)MEM32(g_esp + 0x78u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax + edi_2 + 0x20u;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ecx, &ignored_3);
			g_esp = g_esp + 0xCu;
		}
		eax = ScreenQuadListCount;
		ebx_2++;
		esi += 0x10u;
		MEM32(g_esp + 0x74u) = ebx_2;
		if ((int32_t)eax <= (int32_t)ebx_2)
			break;
		edi_2 = MEM32(g_esp + 0x14u);
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	additive = MEM32(g_esp);
	RenderStateSetPair(additive, &eax, &ecx);
	g_esp = g_esp + 4u;
	*p_esi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x5Cu;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
}

/* The load callback of vcLensFlare: reads three words, then its five pictures (vcObjectLoad, each given
   to LensFlareElementSetObject), and from version 1 on one word more (+0x14C). Hands back 1. */
uint32_t vcLensFlare_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t count = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, picture = 0, slot = 0, to = 0, vc_lens_flare = 0;
	uint32_t saved_object = 0, saved_version = 0, saved_handle = 0;

	saved_handle = handle;
	saved_version = version;
	saved_object = object;
	ebx = object;
	file_2 = file;
	count = 3u;
	vc_lens_flare = ebx;
	file_3 = file_2;
	x86_call(vcFileReadU32s_entry, 0x00126775u, 3, file_3, vc_lens_flare, count);
	ignored = g_eax;
	ignored_2 = g_edx;
	esi = 0u;
	ebx += 0xCu;
	do
	{
		handle = MEM32(ebx);
		x86_call(vcObjectRelease_entry, 0x00126788u, 1, handle);
		ignored = g_eax;
		ignored_3 = g_ecx;
		ignored_2 = g_edx;
		file_3 = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x0012678Eu, 1, file_3);
		edi = eax;
		slot = esi;
		picture = edi;
		handle = saved_handle;
		LensFlareElementSetObject(handle, picture, slot);
		handle = edi;
		x86_call(vcObjectRelease_entry, 0x001267A2u, 1, handle);
		ignored = g_eax;
		ignored_3 = g_ecx;
		ignored_2 = g_edx;
		esi++;
		ebx += 4u;
	} while ((int32_t)esi < 5);
	if (saved_version != 0u)
	{
		to = saved_object + 0x14Cu;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x001267C6u, 2, file_3, to);
		ignored_2 = g_edx;
	}
	eax = 1u;
	return eax;
}

void vcLensFlare_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLensFlare_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLensFlare_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLensFlare_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLensFlare_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_Reload(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LensFlareElementSetObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LensFlareElementSetObject(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneRaycastSegment_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	SceneRaycastSegment(ARG32(0), &eax_out, &ecx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void LensFlareDraw_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	LensFlareDraw(g_edi, ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void vcLensFlare_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLensFlare_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
