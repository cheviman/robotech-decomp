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
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00125EECu, 2, 1u, 0x150u);
	eax = g_eax;
	MEM32(eax + 0x14Cu) = 0u;
	return eax;
}

/* The destroy callback of vcLensFlare: lets go of the five pictures (+0xC) and the five sprites that
   show them (0x3C bytes each from +0x20) and frees the record. */
uint32_t vcLensFlare_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, object_2 = 0;
	uint32_t t1 = 0;

	object_2 = object;
	edi = object_2 + 0x20u;
	esi = object_2 + 0xCu;
	ebx = 5u;
	do
	{
		vcObjectRelease(MEM32(esi));
		vcObjectReleaseField(edi, &ignored, &edx);
		esi += 4u;
		edi += 0x3Cu;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_edx = edx;
	x86_call(crt_free, 0x00125F33u, 1, object_2);
	eax = g_eax;
	return eax;
}

/* The collect callback of vcLensFlare: collects its five pictures (vcObjectCollectChanged) and hands
   back the changed bits it was given with theirs. */
uint32_t vcLensFlare_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, list_2 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	list_2 = list;
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		eax = vcObjectCollectChanged(MEM32(esi), list_2);
		ebx |= eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	return ebx;
}

/* Hands back the size of a vcLensFlare: 0x150 bytes, and with a what to count the sizes of its five
   pictures. */
uint32_t vcLensFlare_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, what_2 = 0;
	uint32_t t1 = 0;

	what_2 = what;
	ebx = 0x150u;
	if (what_2 == 0u)
		return ebx;
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		eax = vcObjectGetSize(MEM32(esi), what_2);
		ebx += eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	return ebx;
}

/* The reload callback of vcLensFlare: skips the three words at the start of the file and reloads the
   sprites of its five pictures. Hands back 1. */
uint32_t vcLensFlare_Reload(uint32_t handle, uint32_t file)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, file_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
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
		vcObjectReload(file_2, MEM32(edi + eax));
		edi += 4u;
	} while ((int32_t)edi < 0x20);
	return 1u;
}

/* Puts a picture in one of a lens flare's five places (vcLensFlare.pictures), moving the references, and
   sets that place's quad to the picture's size, centred. */
void LensFlareElementSetObject(uint32_t handle, uint32_t picture, uint32_t slot)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0, ignored_3 = 0, picture_2 = 0, slot_2 = 0;
	uint32_t stack = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	slot_2 = slot;
	vcObjectRelease(MEM32(ebx + slot_2 * 4u + 0xCu));
	picture_2 = picture;
	eax = vcObjectAddRef(picture_2);
	MEM32(ebx + slot_2 * 4u + 0xCu) = eax;
	ebx = slot_2 * 0x3Cu + ebx + 0x20u;
	vcObjectReleaseField(ebx, &ignored, &ignored_3);
	if (picture_2 == vcObjectCacheHandle)
	{
		edi = vcObjectCacheData;
		UiElementInit(ebx, picture_2, float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u)), float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu)));
		eax = MEM32(edi + 0x1Cu);
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		eax = MEM32(edi + 0x18u);
		QuadSetOffset(ebx, float_to_bits((float)(double)(int32_t)(0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1))), float_to_bits((float)(double)(int32_t)stack));
		return;
	}
	if (picture_2 == 0u || (picture_2 & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		UiElementInit(ebx, picture_2, float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u)), float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu)));
		eax = MEM32(edi + 0x1Cu);
		stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
		eax = MEM32(edi + 0x18u);
		QuadSetOffset(ebx, float_to_bits((float)(double)(int32_t)(0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1))), float_to_bits((float)(double)(int32_t)stack));
		return;
	}
	ecx = vcClassByType(picture_2 >> 16);
	vcObjectCacheHandle = picture_2;
	edi = MEM32((picture_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = edi;
	UiElementInit(ebx, picture_2, float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u)), float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu)));
	eax = MEM32(edi + 0x1Cu);
	stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
	eax = MEM32(edi + 0x18u);
	QuadSetOffset(ebx, float_to_bits((float)(double)(int32_t)(0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1))), float_to_bits((float)(double)(int32_t)stack));
}

/* Says whether anything in the scene stands on the 50000 unit ray from a point along a direction,
   leaving out what the layers mask does: the lens flare's test that it is not hidden. */
void SceneRaycastSegment(uint32_t layers, uint32_t *p_origin, uint32_t *p_direction)
{
	uint32_t origin = *p_origin;
	uint32_t direction = *p_direction;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx = 0, frame = 0, ignored = 0, x = 0, y = 0, y_2 = 0, z = 0, z_2 = 0;
	uint32_t saved_layers = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	saved_layers = layers;
	MEM32(frame + 0xCu) = Vector3_x_BITS(direction);
	y = Vector3_y_BITS(direction);
	z_2 = Vector3_z_BITS(direction);
	MEM32(frame + 0x10u) = y;
	x = Vector3_x_BITS(origin);
	MEM32(frame + 0x14u) = z_2;
	y_2 = Vector3_y_BITS(origin);
	MEM32(frame) = x;
	z = Vector3_z_BITS(origin);
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x20u) = 0u;
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = 0u;
	MEM32(frame + 0x2Cu) = 0u;
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 0x34u) = 0u;
	MEM32(frame + 0x38u) = 0u;
	MEM32(frame + 0x3Cu) = 0u;
	MEM32(frame + 0x40u) = 0u;
	MEM32(frame + 0x44u) = 0u;
	MEM32(frame + 4u) = y_2;
	MEM32(frame + 8u) = z;
	MEM32(frame + 0x18u) = 0x47435000u;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x24u) = saved_layers;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &eax, &ecx);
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
void LensFlareDraw(uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_78 = 0;
	float stack = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	MEM32(frame + 0x74u) = handle;
	MEM32(frame + 0x78u) = view;
	eax = MEM32(frame + 0x74u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x18u) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x18u) = eax;
		}
		edi = MEM32(frame + 0x18u);
	}
	else
	{
		edi = vcObjectCacheData;
		MEM32(frame + 0x18u) = edi;
	}
	ebp = MEM32(frame + 0x78u);
	eax = MEM32(ebp + 0x1B4u);
	ecx = MEM32(ebp + 0x1B8u);
	MEM32(frame + 0x40u) = MEM32(ebp + 0x1B0u);
	MEM32(frame + 0x44u) = eax;
	MEM32(frame + 0x48u) = ecx;
	MEM32(frame + 0x20u) = frame + 0x34u;
	ebx = MEM32(frame + 0x18u);
	ecx = MEM32(frame + 0x78u);
	eax = MEM32(frame + 0x20u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = frame + 0x34u;
	MEM32(frame + 4u) = eax;
	VectorNormalize(MEM32(frame + 4u), &eax, &ignored64);
	MEM32(frame + 0x78u) = frame + 0x34u;
	MEM32(frame + 0x20u) = frame + 0x40u;
	ebx = MEM32(frame + 0x20u);
	ecx = MEM32(frame + 0x78u);
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(frame + 0x1Cu) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0 = FLOAT_AT(frame + 0x1Cu);
	t3 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
	if (f0 < t3)
	{
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	eax = MEM32(ebp + 0x2C8u);
	MEM32(frame + 4u) = *p_esi;
	MEM32(frame + 0x78u) = eax - MEM32(ebp + 0x2C0u);
	f0 = (double)(int32_t)MEM32(frame + 0x78u);
	MEM32(frame) = frame + 0x14u;
	MEMF(frame + 0x30u) = (float)x87_round(f0 / f0);
	CameraProjectToScreen(ebp, edi, frame + 0x74u, MEM32(frame));
	eax = MEM32(frame + 0x74u);
	ecx = MEM32(ebp + 0x2C0u);
	if ((int32_t)eax <= (int32_t)ecx || (int32_t)MEM32(ebp + 0x2C8u) <= (int32_t)eax)
	{
		*p_esi = MEM32(frame + 4u);
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	eax = MEM32(frame + 0x14u);
	if ((int32_t)eax <= (int32_t)MEM32(ebp + 0x2C4u) || (int32_t)MEM32(ebp + 0x2CCu) <= (int32_t)eax)
	{
		*p_esi = MEM32(frame + 4u);
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	MEM32(frame) = MEM32(edi + 0x14Cu);
	eax = ebp;
	ecx = edi;
	SceneRaycastSegment(MEM32(frame), &eax, &ecx);
	if (eax != 0u)
	{
		*p_esi = MEM32(frame + 4u);
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	ecx = MEM32(ebp + 0x2C8u);
	f0 = (double)(int32_t)MEM32(frame + 0x74u);
	edx = MEM32(ebp + 0x2CCu);
	MEM32(frame + 0x54u) = eax;
	eax = MEM32(ebp + 0x2C0u);
	MEMF(frame + 0x4Cu) = (float)f0;
	ecx = ((int32_t)(ecx - eax) >> 1) + eax;
	eax = MEM32(ebp + 0x2C4u);
	MEMF(frame + 0x50u) = (float)(double)(int32_t)MEM32(frame + 0x14u);
	MEM32(frame + 0x78u) = ecx;
	MEMF(frame + 0x34u) = (float)(double)(int32_t)MEM32(frame + 0x78u);
	MEM32(frame + 0x78u) = ((int32_t)(edx - eax) >> 1) + eax;
	f0 = (double)(int32_t)MEM32(frame + 0x78u);
	MEM32(frame) = frame + 0x4Cu;
	MEMF(frame + 0x38u) = (float)f0;
	MEM32(frame + 0x3Cu) = 0u;
	VectorSubtract(frame + 0x40u, frame + 0x34u, MEM32(frame));
	f0_2 = VectorLength(frame + 0x40u);
	MEMF(frame + 0x1Cu) = (float)f0_2;
	VectorNormalize(frame + 0x40u, &ignored, &ignored64);
	f0 = FLOAT_AT(frame + 0x38u);
	MEM32(frame + 0x74u) = x87_ftol(FLOAT_AT(frame + 0x34u));
	edx = MEM32(ebp + 0x2C4u);
	ebx = MEM32(ebp + 0x2C0u);
	MEM32(frame + 0x14u) = x87_ftol(f0);
	eax = MEM32(ebp + 0x2CCu) - edx;
	ecx = eax - ((int32_t)eax >> 31);
	eax = MEM32(ebp + 0x2C8u) - ebx;
	eax = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
	ecx = (int32_t)ecx >> 1;
	MEM32(frame + 0x78u) = eax * eax + ecx * ecx;
	f0 = x87_round(sqrt((double)(int32_t)MEM32(frame + 0x78u)));
	if (!(FLOAT_AT(frame + 0x1Cu) < f0))
		MEM32(frame + 0x20u) = 0u;
	else
		MEMF(frame + 0x20u) = (float)x87_round(1.0 - x87_round(FLOAT_AT(frame + 0x1Cu) / f0));
	MEM32(frame) = ebp;
	RenderMaterialBind(0u, MEM32(frame), &ignored, &ecx);
	RenderStateSetPair(1u, &ignored, &ecx);
	eax = ScreenQuadListCount;
	MEM32(frame + 0x78u) = 0u;
	if ((int32_t)eax <= 0)
	{
		MEM32(frame) = 0u;
		RenderStateSetPair(MEM32(frame), &eax, &ecx);
		*p_esi = MEM32(frame + 4u);
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	esi = ScreenQuadList_VA;
	for (;;)
	{
		if (FLOAT_AT(frame + 0x1Cu) > 0.0)
		{
			f0 = FLOAT_AT(frame + 0x1Cu);
			MEM32(frame) = ecx;
			MEMF(frame) = (float)x87_round(f0 * FLOAT_AT(esi + 4u));
			VectorScale(frame + 0x64u, frame + 0x40u, MEM32(frame));
			MEM32(frame + 0x28u) = frame + 0x64u;
			MEM32(frame + 0x2Cu) = frame + 0x34u;
			MEM32(frame + 0x24u) = frame + 0x58u;
			ebx = MEM32(frame + 0x2Cu);
			ecx = MEM32(frame + 0x28u);
			eax = MEM32(frame + 0x24u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			f0 = FLOAT_AT(frame + 0x5Cu);
			MEM32(frame + 0x74u) = x87_ftol(FLOAT_AT(frame + 0x58u));
			MEM32(frame + 0x14u) = x87_ftol(f0);
		}
		MEMF(MEM32(esi) * 0x3Cu + edi + 0x38u) = (float)x87_round(FLOAT_AT(frame + 0x30u) * FLOAT_AT(esi + 8u));
		edi = MEM32(esi + 0xCu);
		ecx = edi >> 24;
		MEM32(frame + 0x2Cu) = ecx;
		f0 = (double)(int32_t)MEM32(frame + 0x2Cu);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		edx = MEM32(esi) * 0x3Cu;
		eax = (x87_ftol(x87_round(f0 * FLOAT_AT(frame + 0x20u))) << 24) | (edi & 0xFFFFFFu);
		edi = MEM32(frame + 0x18u);
		MEM32(frame) = eax;
		UiElementSetColor(edx + edi + 0x20u, MEM32(frame));
		ecx = ScreenQuadListCount;
		ebx = MEM32(frame + 0x78u);
		eax = ecx - 2u;
		if (ebx == eax || ebx == ecx - 1u)
		{
			if (esi != ScreenQuadList_VA)
			{
				ecx--;
				if (ebx != ecx)
				{
					if (ebx == eax)
					{
						MEM32(frame + 0x78u) = (int32_t)(MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u)) >> 1;
						f0 = (double)(int32_t)MEM32(frame + 0x78u);
						f1 = (double)(int32_t)MEM32(frame + 0x74u);
						if (!(f1 <= f0))
							MEMF(MEM32(esi) * 0x3Cu + edi + 0x38u) = (float)x87_round(x87_round(x87_round(1.0 - x87_round(x87_round(f1 - f0) / f0)) * 0.8f) + 0.7f);
						else
							MEMF(MEM32(esi) * 0x3Cu + edi + 0x38u) = (float)x87_round(x87_round(x87_round(f1 / f0) * 0.8f) + 0.7f);
						ecx = MEM32(esi) * 0x3Cu;
						MEMF(frame) = (float)(double)(int32_t)MEM32(frame + 0x14u);
						stack = (float)(double)(int32_t)MEM32(frame + 0x74u);
						stack_78 = ecx + edi + 0x20u;
						QuadDrawClipped(stack_78, float_to_bits(stack), MEM32(frame), &ignored, &ecx, &ignored_2);
					}
				}
				else
				{
					eax = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
					MEMF(frame + 0x78u) = (float)(double)(int32_t)MEM32(frame + 0x74u);
					MEM32(frame + 0x2Cu) = eax;
					ecx = MEM32(frame + 0x78u);
					eax = MEM32(esi) * 0x3Cu + edi + 0x20u;
					MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x78u) / (double)(int32_t)MEM32(frame + 0x2Cu)) * 3.6e+02);
					QuadDrawRotated(eax, ecx, float_to_bits((float)(double)(int32_t)MEM32(frame + 0x14u)), MEM32(frame), &ignored, &ecx);
				}
			}
			else
			{
				edx = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
				MEMF(frame + 0x78u) = (float)(double)(int32_t)MEM32(frame + 0x74u);
				MEM32(frame + 0x2Cu) = edx;
				eax = MEM32(frame + 0x78u);
				edx = MEM32(esi) * 0x3Cu + edi + 0x20u;
				MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x78u) / (double)(int32_t)MEM32(frame + 0x2Cu)) * -1.8e+02);
				QuadDrawRotated(edx, eax, float_to_bits((float)(double)(int32_t)MEM32(frame + 0x14u)), MEM32(frame), &ignored, &ecx);
			}
		}
		else if (esi == ScreenQuadList_VA)
		{
			edx = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
			MEMF(frame + 0x78u) = (float)(double)(int32_t)MEM32(frame + 0x74u);
			MEM32(frame + 0x2Cu) = edx;
			eax = MEM32(frame + 0x78u);
			edx = MEM32(esi) * 0x3Cu + edi + 0x20u;
			MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x78u) / (double)(int32_t)MEM32(frame + 0x2Cu)) * -1.8e+02);
			QuadDrawRotated(edx, eax, float_to_bits((float)(double)(int32_t)MEM32(frame + 0x14u)), MEM32(frame), &ignored, &ecx);
		}
		else
		{
			eax = MEM32(esi) * 0x3Cu;
			MEMF(frame) = (float)(double)(int32_t)MEM32(frame + 0x14u);
			stack = (float)(double)(int32_t)MEM32(frame + 0x74u);
			stack_78 = eax + edi + 0x20u;
			QuadDrawClipped(stack_78, float_to_bits(stack), MEM32(frame), &ignored, &ecx, &ignored_2);
		}
		eax = ScreenQuadListCount;
		ebx++;
		esi += 0x10u;
		MEM32(frame + 0x78u) = ebx;
		if ((int32_t)eax <= (int32_t)ebx)
			break;
		edi = MEM32(frame + 0x18u);
	}
	MEM32(frame) = 0u;
	RenderStateSetPair(MEM32(frame), &eax, &ecx);
	*p_esi = MEM32(frame + 4u);
	g_esp = g_esp + 0x7Cu;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* The load callback of vcLensFlare: reads three words, then its five pictures (vcObjectLoad, each given
   to LensFlareElementSetObject), and from version 1 on one word more (+0x14C). Hands back 1. */
uint32_t vcLensFlare_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0;
	uint32_t saved_object = 0, saved_version = 0, saved_handle = 0;

	saved_handle = handle;
	saved_version = version;
	saved_object = object;
	ebx = object;
	file_2 = file;
	vcFileReadU32s(file_2, ebx, 3u);
	esi = 0u;
	ebx += 0xCu;
	do
	{
		vcObjectRelease(MEM32(ebx));
		eax = vcObjectLoad(file_2);
		edi = eax;
		LensFlareElementSetObject(saved_handle, edi, esi);
		vcObjectRelease(edi);
		esi++;
		ebx += 4u;
	} while ((int32_t)esi < 5);
	if (saved_version != 0u)
		vcFileReadU32(file_2, saved_object + 0x14Cu);
	return 1u;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SceneRaycastSegment(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void LensFlareDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t esi_out = g_esi;
	LensFlareDraw(ARG32(0), ARG32(1), &eax_out, &ecx_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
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
