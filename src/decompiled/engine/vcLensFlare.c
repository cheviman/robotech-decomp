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
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, vc_lens_flare = 0;
	uint32_t t1 = 0;

	vc_lens_flare = object;
	edi = vc_lens_flare + 0x20u;
	esi = vc_lens_flare + 0xCu;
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
	x86_call(crt_free, 0x00125F33u, 1, vc_lens_flare);
	eax = g_eax;
	return eax;
}

/* The collect callback of vcLensFlare: collects its five pictures (vcObjectCollectChanged) and hands
   back the changed bits it was given with theirs. */
uint32_t vcLensFlare_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebx = 0, edi = 0, esi = 0, list_2 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	list_2 = list;
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(esi), list_2);
		ebx |= changed_2;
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
	uint32_t ebx = 0, edi = 0, esi = 0, size = 0, what_2 = 0;
	uint32_t t1 = 0;

	what_2 = what;
	ebx = 0x150u;
	if (what_2 == 0u)
		return ebx;
	esi = object + 0xCu;
	edi = 5u;
	do
	{
		size = vcObjectGetSize(MEM32(esi), what_2);
		ebx += size;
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
	uint32_t edi = 0, file_2 = 0, vc_class = 0, vc_lens_flare = 0, vc_lens_flare_handle = 0;
	uint32_t handle_3 = 0;

	handle_3 = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
	vc_lens_flare_handle = handle_3;
	edi = 0xCu;
	do
	{
		if (vc_lens_flare_handle != vcObjectCacheHandle)
		{
			if (vc_lens_flare_handle == 0u || (vc_lens_flare_handle & ~0xFFFFFFu) != 0u)
				vc_lens_flare = 0u;
			else
			{
				vc_class = vcClassByType(vc_lens_flare_handle >> 16);
				vcObjectCacheHandle = vc_lens_flare_handle;
				vc_lens_flare = MEM32((vc_lens_flare_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
				vcObjectCacheData = vc_lens_flare;
			}
		}
		else
			vc_lens_flare = vcObjectCacheData;
		vcObjectReload(file_2, MEM32(edi + vc_lens_flare));
		edi += 4u;
	} while ((int32_t)edi < 0x20);
	return 1u;
}

/* Puts a picture in one of a lens flare's five places (vcLensFlare.pictures), moving the references, and
   sets that place's quad to the picture's size, centred. */
void LensFlareElementSetObject(uint32_t handle, uint32_t picture, uint32_t slot)
{
	uint32_t eax = 0, ebx = 0, edi = 0, ignored = 0, ignored_3 = 0, object_handle = 0, picture_2 = 0, slot_2 = 0, vc_class = 0, vc_lens_flare = 0, vc_lens_flare_handle = 0;
	uint32_t stack = 0;

	vc_lens_flare_handle = handle;
	if (vc_lens_flare_handle != vcObjectCacheHandle)
	{
		if (vc_lens_flare_handle == 0u || (vc_lens_flare_handle & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = vc_lens_flare_handle;
			vc_lens_flare = MEM32((vc_lens_flare_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_lens_flare_handle >> 16)));
			vcObjectCacheData = vc_lens_flare;
			ebx = vc_lens_flare;
		}
	}
	else
		ebx = vcObjectCacheData;
	slot_2 = slot;
	vcObjectRelease(vcLensFlare_pictures(ebx)[(int32_t)slot_2]);
	picture_2 = picture;
	object_handle = vcObjectAddRef(picture_2);
	vcLensFlare_pictures(ebx)[(int32_t)slot_2] = object_handle;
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
	vc_class = vcClassByType(picture_2 >> 16);
	vcObjectCacheHandle = picture_2;
	edi = MEM32((picture_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = edi;
	UiElementInit(ebx, picture_2, float_to_bits((float)(double)(int32_t)MEM32(edi + 0x18u)), float_to_bits((float)(double)(int32_t)MEM32(edi + 0x1Cu)));
	eax = MEM32(edi + 0x1Cu);
	stack = 0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
	eax = MEM32(edi + 0x18u);
	QuadSetOffset(ebx, float_to_bits((float)(double)(int32_t)(0u - ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1))), float_to_bits((float)(double)(int32_t)stack));
}

typedef volatile struct
{
	float at_0;
	float y;
	float z;
	float at_C;
	float y_2;
	float z_2;
	uint32_t at_18;
	uint32_t at_1C[11];
} SceneRaycastSegment_Locals;

/* Says whether anything in the scene stands on the 50000 unit ray from a point along a direction,
   leaving out what the layers mask does: the lens flare's test that it is not hidden. */
void SceneRaycastSegment(uint32_t layers, uint32_t *p_origin, uint32_t *p_direction)
{
	SceneRaycastSegment_Locals *local = NULL;
	uint32_t origin = *p_origin;
	uint32_t direction = *p_direction;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx = 0, frame = 0, ignored = 0;
	uint32_t layers_2 = 0;
	float x = 0, y = 0, y_2 = 0, z = 0, z_2 = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (SceneRaycastSegment_Locals *)XBOX_PTR(frame);
	layers_2 = layers;
	local->at_C = Vector3_x(direction);
	y = Vector3_y(direction);
	z_2 = Vector3_z(direction);
	local->y_2 = y;
	x = Vector3_x(origin);
	local->z_2 = z_2;
	y_2 = Vector3_y(origin);
	local->at_0 = x;
	z = Vector3_z(origin);
	local->at_1C[0] = 0u;
	local->at_1C[1] = 0u;
	local->at_1C[2] = 0u;
	local->at_1C[3] = 0u;
	local->at_1C[4] = 0u;
	local->at_1C[5] = 0u;
	local->at_1C[6] = 0u;
	local->at_1C[7] = 0u;
	local->at_1C[8] = 0u;
	local->at_1C[9] = 0u;
	local->at_1C[10] = 0u;
	local->y = y_2;
	local->z = z;
	local->at_18 = 0x47435000u;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	local->at_1C[0] = 0u;
	local->at_1C[2] = layers_2;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &eax, &ecx);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	g_esp = g_esp + 0x48u;
	*p_origin = eax;
	*p_direction = ecx;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	uint32_t at_4;
	uint8_t gap_8[12];
	uint32_t at_14;
	uint32_t vc_lens_flare;    /* vcLensFlare * */
	float at_1C;
	union { uint32_t u; float f; } at_20;
	uint32_t at_24[3];
	float at_30;
	float at_34[2];
	uint32_t at_3C;
	uint32_t at_40[3];
	float at_4C[2];
	uint32_t at_54;
	float at_58[2];
	uint8_t gap_60[20];
	uint32_t at_74;
	union { uint32_t u; float f; } at_78;
} LensFlareDraw_Locals;

/* Draws a lens flare in a view: when its place is ahead of the camera, on the screen and not hidden
   (SceneRaycastSegment), draws the quads of ScreenQuadList, the glow at its spot and the reflections
   along the line to the screen's middle, fainter the farther from it. */
void LensFlareDraw(uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	LensFlareDraw_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, screen_quad_list_entry = 0, vc_lens_flare = 0, vc_lens_flare_2 = 0, vc_lens_flare_3 = 0, vc_lens_flare_handle = 0;
	uint32_t element = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, length = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	local = (LensFlareDraw_Locals *)XBOX_PTR(frame);
	local->at_74 = handle;
	local->at_78.u = view;
	vc_lens_flare_handle = local->at_74;
	if (vc_lens_flare_handle != vcObjectCacheHandle)
	{
		if (vc_lens_flare_handle == 0u || (vc_lens_flare_handle & ~0xFFFFFFu) != 0u)
			local->vc_lens_flare = 0u;
		else
		{
			vcObjectCacheHandle = vc_lens_flare_handle;
			vc_lens_flare = MEM32((vc_lens_flare_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_lens_flare_handle >> 16)));
			vcObjectCacheData = vc_lens_flare;
			local->vc_lens_flare = vc_lens_flare;
		}
		edi = local->vc_lens_flare;
	}
	else
	{
		edi = vcObjectCacheData;
		local->vc_lens_flare = edi;
	}
	ebp = local->at_78.u;
	eax = MEM32(ebp + 0x1B4u);
	ecx = MEM32(ebp + 0x1B8u);
	local->at_40[0] = MEM32(ebp + 0x1B0u);
	local->at_40[1] = eax;
	local->at_40[2] = ecx;
	local->at_20.u = frame + 0x34u;
	vc_lens_flare_3 = local->vc_lens_flare;
	ecx = local->at_78.u;
	eax = local->at_20.u;
	f1 = x87_round(FLOAT_AT(vc_lens_flare_3 + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(vc_lens_flare_3 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(vc_lens_flare_3) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = frame + 0x34u;
	local->at_4 = eax;
	VectorNormalize(local->at_4, &eax, &ignored64);
	local->at_78.u = frame + 0x34u;
	local->at_20.u = frame + 0x40u;
	ebx = local->at_20.u;
	ecx = local->at_78.u;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	local->at_1C = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0 = (double)local->at_1C;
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
	local->at_4 = *p_esi;
	local->at_78.u = eax - MEM32(ebp + 0x2C0u);
	f0 = (double)(int32_t)local->at_78.u;
	local->at_0.u = frame + 0x14u;
	local->at_30 = (float)x87_round(f0 / f0);
	CameraProjectToScreen(ebp, edi, frame + 0x74u, local->at_0.u);
	eax = local->at_74;
	ecx = MEM32(ebp + 0x2C0u);
	if ((int32_t)eax <= (int32_t)ecx || (int32_t)MEM32(ebp + 0x2C8u) <= (int32_t)eax)
	{
		*p_esi = local->at_4;
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	eax = local->at_14;
	if ((int32_t)eax <= (int32_t)MEM32(ebp + 0x2C4u) || (int32_t)MEM32(ebp + 0x2CCu) <= (int32_t)eax)
	{
		*p_esi = local->at_4;
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	local->at_0.u = MEM32(edi + 0x14Cu);
	eax = ebp;
	ecx = edi;
	SceneRaycastSegment(local->at_0.u, &eax, &ecx);
	if (eax != 0u)
	{
		*p_esi = local->at_4;
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	ecx = MEM32(ebp + 0x2C8u);
	f0 = (double)(int32_t)local->at_74;
	edx = MEM32(ebp + 0x2CCu);
	local->at_54 = eax;
	eax = MEM32(ebp + 0x2C0u);
	local->at_4C[0] = (float)f0;
	ecx = ((int32_t)(ecx - eax) >> 1) + eax;
	eax = MEM32(ebp + 0x2C4u);
	local->at_4C[1] = (float)(double)(int32_t)local->at_14;
	local->at_78.u = ecx;
	local->at_34[0] = (float)(double)(int32_t)local->at_78.u;
	local->at_78.u = ((int32_t)(edx - eax) >> 1) + eax;
	f0 = (double)(int32_t)local->at_78.u;
	local->at_0.u = frame + 0x4Cu;
	local->at_34[1] = (float)f0;
	local->at_3C = 0u;
	VectorSubtract(frame + 0x40u, frame + 0x34u, local->at_0.u);
	length = VectorLength(frame + 0x40u);
	local->at_1C = (float)length;
	VectorNormalize(frame + 0x40u, &ignored, &ignored64);
	f0 = (double)local->at_34[1];
	local->at_74 = x87_ftol((double)local->at_34[0]);
	edx = MEM32(ebp + 0x2C4u);
	ebx = MEM32(ebp + 0x2C0u);
	local->at_14 = x87_ftol(f0);
	eax = MEM32(ebp + 0x2CCu) - edx;
	ecx = eax - ((int32_t)eax >> 31);
	eax = MEM32(ebp + 0x2C8u) - ebx;
	eax = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
	ecx = (int32_t)ecx >> 1;
	local->at_78.u = eax * eax + ecx * ecx;
	f0 = x87_round(sqrt((double)(int32_t)local->at_78.u));
	if (!((double)local->at_1C < f0))
		local->at_20.u = 0u;
	else
		local->at_20.f = (float)x87_round(1.0 - x87_round((double)local->at_1C / f0));
	local->at_0.u = ebp;
	RenderMaterialBind(0u, local->at_0.u, &ignored, &ecx);
	RenderStateSetPair(1u, &ignored, &ecx);
	eax = ScreenQuadListCount;
	local->at_78.u = 0u;
	if ((int32_t)eax <= 0)
	{
		local->at_0.u = 0u;
		RenderStateSetPair(local->at_0.u, &eax, &ecx);
		*p_esi = local->at_4;
		g_esp = g_esp + 0x7Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	screen_quad_list_entry = ScreenQuadList_VA;
	for (;;)
	{
		if ((double)local->at_1C > 0.0)
		{
			f0 = (double)local->at_1C;
			local->at_0.u = ecx;
			local->at_0.f = (float)x87_round(f0 * FLOAT_AT(screen_quad_list_entry + 4u));
			VectorScale(frame + 0x64u, frame + 0x40u, local->at_0.u);
			local->at_24[1] = frame + 0x64u;
			local->at_24[2] = frame + 0x34u;
			local->at_24[0] = frame + 0x58u;
			ebx = local->at_24[2];
			ecx = local->at_24[1];
			eax = local->at_24[0];
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			f0 = (double)local->at_58[1];
			local->at_74 = x87_ftol((double)local->at_58[0]);
			local->at_14 = x87_ftol(f0);
		}
		MEMF(MEM32(screen_quad_list_entry) * 0x3Cu + edi + 0x38u) = (float)x87_round((double)local->at_30 * FLOAT_AT(screen_quad_list_entry + 8u));
		edi = MEM32(screen_quad_list_entry + 0xCu);
		ecx = edi >> 24;
		local->at_24[2] = ecx;
		f0 = (double)(int32_t)local->at_24[2];
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		edx = MEM32(screen_quad_list_entry) * 0x3Cu;
		eax = (x87_ftol(x87_round(f0 * x87_float(local->at_20.u))) << 24) | (edi & 0xFFFFFFu);
		vc_lens_flare_2 = local->vc_lens_flare;
		local->at_0.u = eax;
		UiElementSetColor(edx + vc_lens_flare_2 + 0x20u, local->at_0.u);
		ecx = ScreenQuadListCount;
		i = local->at_78.u;
		eax = ecx - 2u;
		if (i == eax || i == ecx - 1u)
		{
			if (screen_quad_list_entry != ScreenQuadList_VA)
			{
				ecx--;
				if (i != ecx)
				{
					if (i == eax)
					{
						local->at_78.u = (int32_t)(MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u)) >> 1;
						f0 = (double)(int32_t)local->at_78.u;
						f1 = (double)(int32_t)local->at_74;
						if (!(f1 <= f0))
							MEMF(MEM32(screen_quad_list_entry) * 0x3Cu + vc_lens_flare_2 + 0x38u) = (float)x87_round(x87_round(x87_round(1.0 - x87_round(x87_round(f1 - f0) / f0)) * 0.8f) + 0.7f);
						else
							MEMF(MEM32(screen_quad_list_entry) * 0x3Cu + vc_lens_flare_2 + 0x38u) = (float)x87_round(x87_round(x87_round(f1 / f0) * 0.8f) + 0.7f);
						ecx = MEM32(screen_quad_list_entry) * 0x3Cu;
						local->at_0.f = (float)(double)(int32_t)local->at_14;
						stack = (float)(double)(int32_t)local->at_74;
						element = ecx + vc_lens_flare_2 + 0x20u;
						QuadDrawClipped(element, float_to_bits(stack), local->at_0.u, &ignored, &ecx, &ignored_2);
					}
				}
				else
				{
					eax = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
					local->at_78.f = (float)(double)(int32_t)local->at_74;
					local->at_24[2] = eax;
					ecx = local->at_78.u;
					eax = MEM32(screen_quad_list_entry) * 0x3Cu + vc_lens_flare_2 + 0x20u;
					local->at_0.f = (float)x87_round(x87_round(x87_float(local->at_78.u) / (double)(int32_t)local->at_24[2]) * 3.6e+02);
					QuadDrawRotated(eax, ecx, float_to_bits((float)(double)(int32_t)local->at_14), local->at_0.u, &ignored, &ecx);
				}
			}
			else
			{
				edx = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
				local->at_78.f = (float)(double)(int32_t)local->at_74;
				local->at_24[2] = edx;
				eax = local->at_78.u;
				edx = MEM32(screen_quad_list_entry) * 0x3Cu + vc_lens_flare_2 + 0x20u;
				local->at_0.f = (float)x87_round(x87_round(x87_float(local->at_78.u) / (double)(int32_t)local->at_24[2]) * -1.8e+02);
				QuadDrawRotated(edx, eax, float_to_bits((float)(double)(int32_t)local->at_14), local->at_0.u, &ignored, &ecx);
			}
		}
		else if (screen_quad_list_entry == ScreenQuadList_VA)
		{
			edx = MEM32(ebp + 0x2C8u) - MEM32(ebp + 0x2C0u);
			local->at_78.f = (float)(double)(int32_t)local->at_74;
			local->at_24[2] = edx;
			eax = local->at_78.u;
			edx = MEM32(screen_quad_list_entry) * 0x3Cu + vc_lens_flare_2 + 0x20u;
			local->at_0.f = (float)x87_round(x87_round(x87_float(local->at_78.u) / (double)(int32_t)local->at_24[2]) * -1.8e+02);
			QuadDrawRotated(edx, eax, float_to_bits((float)(double)(int32_t)local->at_14), local->at_0.u, &ignored, &ecx);
		}
		else
		{
			eax = MEM32(screen_quad_list_entry) * 0x3Cu;
			local->at_0.f = (float)(double)(int32_t)local->at_14;
			stack = (float)(double)(int32_t)local->at_74;
			element = eax + vc_lens_flare_2 + 0x20u;
			QuadDrawClipped(element, float_to_bits(stack), local->at_0.u, &ignored, &ecx, &ignored_2);
		}
		eax = ScreenQuadListCount;
		i++;
		screen_quad_list_entry += 0x10u;
		local->at_78.u = i;
		if ((int32_t)eax <= (int32_t)i)
			break;
		edi = local->vc_lens_flare;
	}
	local->at_0.u = 0u;
	RenderStateSetPair(local->at_0.u, &eax, &ecx);
	*p_esi = local->at_4;
	g_esp = g_esp + 0x7Cu;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* The load callback of vcLensFlare: reads three words, then its five pictures (vcObjectLoad, each given
   to LensFlareElementSetObject), and from version 1 on one word more (+0x14C). Hands back 1. */
uint32_t vcLensFlare_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t ebx = 0, file_2 = 0, i = 0, object_handle = 0, object_handle_2 = 0;
	uint32_t object_2 = 0, version_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	object_2 = object;
	ebx = object;
	file_2 = file;
	vcFileReadU32s(file_2, ebx, 3u);
	i = 0u;
	ebx += 0xCu;
	do
	{
		vcObjectRelease(MEM32(ebx));
		object_handle = vcObjectLoad(file_2);
		object_handle_2 = object_handle;
		LensFlareElementSetObject(handle_2, object_handle_2, i);
		vcObjectRelease(object_handle_2);
		i++;
		ebx += 4u;
	} while ((int32_t)i < 5);
	if (version_2 != 0u)
		vcFileReadU32(file_2, object_2 + 0x14Cu);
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
