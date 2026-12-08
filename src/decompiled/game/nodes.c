/**
 *    Name:        game/nodes.c
 *    Description: the game's nodes, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Walks the container at arg1+0xD0 with ListGetFirst/ListRemoveCurrent/ListClear, freeing each entry via
   crt_free (and its +0x10 field for type-2 entries) and clearing MEM32(0x1BC760). */
void CinemaNodeDestroy(uint32_t eax, uint32_t edx, uint32_t node)
{
	uint32_t container = 0, eax_2 = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, list = 0, node_handle = 0, ptr = 0;
	uint32_t saved_node = 0;

	saved_node = node;
	node_handle = eax;
	NodeDestroySubtree(node_handle, &ignored, &edx);
	edi = saved_node + 0xD0u;
	list = edi;
	ListGetFirst(list, &eax_2, &ignored_2);
	esi = eax_2;
	if (esi == 0u)
	{
		container = edi;
		ListClear(edx, container);
		CinemaPlaying = 0u;
		return;
	}
	do
	{
		if (MEM32(esi) == 2u)
		{
			ptr = MEM32(esi + 0x10u);
			g_edx = edx;
			x86_call(crt_free, 0x00016BAFu, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
		}
		ptr = esi;
		g_edx = edx;
		x86_call(crt_free, 0x00016BB8u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		container = edi;
		edx = ListRemoveCurrent(edx, container);
		list = edi;
		ListGetFirst(list, &eax_2, &ignored_2);
		esi = eax_2;
	} while (esi != 0u);
	container = edi;
	ListClear(edx, container);
	CinemaPlaying = 0u;
}

/* Reads an object of the CinemaNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CinemaNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t bytes = 0, count = 0, destination = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, load_file = 0, manager = 0, number = 0, rect = 0, size = 0, source = 0, to = 0, value = 0;
	uint32_t stack = 0;

	ebx = version;
	edi = file;
	load_file = edi;
	g_esp = g_esp - 0x1Cu;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	MEM32(g_esp + 0x14u) = esi_2;
	if (esi_2 == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	if (esi_2 != GameObjectLastHandle)
	{
		handle = esi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 4u) = eax;
		ebp_2 = eax;
	}
	else
		ebp_2 = GameObjectLastObject;
	to = ebp_2 + 0xE0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C50u, 2, file, to);
	ignored_2 = g_edx;
	to = ebp_2 + 0xE4u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C5Du, 2, file, to);
	ignored_2 = g_edx;
	to = ebp_2 + 0xE8u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C6Au, 2, file, to);
	ignored_2 = g_edx;
	to = ebp_2 + 0xECu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C77u, 2, file, to);
	ignored_2 = g_edx;
	to = ebp_2 + 0xF4u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C84u, 2, file, to);
	ignored_2 = g_edx;
	to = g_esp + 0x10u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00016C8Fu, 2, file, to);
	edx = g_edx;
	eax = MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0xCu) = 0u;
	if ((int32_t)eax <= 0)
	{
		eax = esi_2;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	for (;;)
	{
		size = 0x3Cu;
		g_edx = edx;
		x86_call(crt_malloc, 0x00016CB7u, 1, size);
		eax = g_eax;
		edx = g_edx;
		esi_2 = eax;
		value = esi_2;
		list = ebp_2 + 0xD0u;
		ListAppend(edx, list, value);
		to = esi_2;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016CCDu, 2, file, to);
		ignored_2 = g_edx;
		eax = esi_2 + 4u;
		MEM32(g_esp + 8u) = eax;
		if ((int32_t)ebx < 4)
			MEM32(eax) = 0u;
		else
		{
			to = eax;
			file = edi;
			x86_call(vcFileReadU32_entry, 0x00016CE3u, 2, file, to);
			ignored_2 = g_edx;
		}
		eax = esi_2 + 0x10u;
		to = eax;
		file = edi;
		MEM32(g_esp + 0x18u) = eax;
		x86_call(vcFileReadU32_entry, 0x00016CFCu, 2, file, to);
		ignored_2 = g_edx;
		ebp_2 = esi_2 + 0x14u;
		to = ebp_2;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016D06u, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x18u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016D10u, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x1Cu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016D1Au, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x20u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016D24u, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x24u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00016D2Eu, 2, file, to);
		ignored_2 = g_edx;
		file = edi;
		MEM32(esi_2 + 0x28u) = 0u;
		GameObjectLoad(file, &eax, &edx);
		MEM32(esi_2 + 8u) = eax;
		if ((int32_t)ebx <= 1)
			MEM32(esi_2 + 0xCu) = 0u;
		else
		{
			file = edi;
			GameObjectLoad(file, &eax, &edx);
			MEM32(esi_2 + 0xCu) = eax;
		}
		eax = MEM32(g_esp + 0x14u);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &edx);
		}
		else
			eax = GameObjectLastObject;
		esi_2 = MEM32(esi_2);
		MEM32(g_esp + 4u) = eax;
		if (esi_2 != 2u)
		{
			if (esi_2 == 3u && (int32_t)ebx < 5)
				MEM32(ebp_2) = 0u;
		}
		else
		{
			size = 0x120u;
			g_edx = edx;
			x86_call(crt_malloc, 0x00016D90u, 1, size);
			eax = g_eax;
			edx = g_edx;
			esi_2 = eax;
			if (esi_2 != 0u)
			{
				MEM8(esi_2) = 0u;
				if ((int32_t)ebx > 2)
				{
					stack = MEM32(ebp_2);
					MEM8(g_esp + 3u) = 0u;
					eax = StringTableGet();
					manager = eax;
					number = stack;
					vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
					if (eax == 0u)
						eax = g_esp + 3u;
					count = 0xFEu;
					source = eax;
					destination = esi_2;
					x86_call(crt_strncpy, 0x00016DDEu, 3, destination, source, count);
					ignored_2 = g_edx;
				}
				else
				{
					bytes = 0xFFu;
					to = esi_2;
					file = edi;
					x86_call(vcFileReadBytes_entry, 0x00016DB1u, 3, file, to, bytes);
				}
				rect = esi_2 + 0x100u;
				file = edi;
				x86_call(vcFileReadRect_entry, 0x00016DEEu, 2, file, rect);
				to = esi_2 + 0x110u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x00016DFBu, 2, file, to);
				ignored_2 = g_edx;
				to = esi_2 + 0x114u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x00016E08u, 2, file, to);
				ignored_2 = g_edx;
				to = esi_2 + 0x118u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x00016E15u, 2, file, to);
				ignored_2 = g_edx;
				ebp_2 = esi_2 + 0x11Cu;
				to = ebp_2;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x00016E22u, 2, file, to);
				edx = g_edx;
				if ((int32_t)ebx <= 3)
					MEM32(ebp_2) = 0xFFFFFFFFu;
				MEM32(MEM32(g_esp + 0x18u)) = esi_2;
				eax = MEM32(g_esp + 8u);
				MEM32(eax) = MEM32(eax) | 1u;
			}
		}
		ecx = MEM32(g_esp + 0x10u);
		eax = MEM32(g_esp + 0xCu) + 1u;
		MEM32(g_esp + 0xCu) = eax;
		if ((int32_t)ecx <= (int32_t)eax)
			break;
		ebp_2 = MEM32(g_esp + 4u);
	}
	esi_2 = MEM32(g_esp + 0x14u);
	eax = esi_2;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* Collects what an object of the CinemaNode type refers to that has to be saved (GameObjectCollect). */
uint32_t CinemaNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	changed = saved_changed;
	node_handle = esi;
	eax = Node_Collect(node_handle, changed);
	return eax;
}

/* Starts a cinema node's play: clears its time and its events' flags, finds the longest event (+0xE8),
   marks it playing (+0xEC), keeps its handle as the cinema playing, stops every pad's rumble, turns the
   vibration off and puts player 0's camera into its cinema view. */
void CinemaNodeBegin(uint32_t cinema_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, enabled = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, mode = 0, object_handle = 0, view = 0;

	ebx = cinema_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = esi + 0xD0u;
	ebp = 0u;
	list = edi;
	CinemaNode_end_time(esi) = 0;
	ListGetFirst(list, &eax, &ignored);
	if (eax != 0u)
	{
		do
		{
			ecx = MEM32(eax + 0x24u);
			if (CinemaNode_end_time(esi) < (int32_t)ecx)
				CinemaNode_end_time(esi) = ecx;
			if (MEM32(eax) == 4u)
			{
				object_handle = MEM32(eax + 0xCu);
				GameObjectResetFlagWord(object_handle);
			}
			list = edi;
			ListGetNext(list, &eax, &ignored);
		} while (eax != ebp);
	}
	CinemaNode_time(esi) = ebp;
	CinemaNode_previous_time(esi) = ebp;
	MEM32(esi + 0xF0u) = ebp;
	CinemaNode_playing(esi) = 1u;
	CinemaPlaying = ebx;
	vcPadRumbleStopAll(&ignored_3, &ignored_2);
	enabled = ebp;
	vcPadSetVibrationEnabled(enabled, &ignored_3, &ignored, &ignored_2);
	ecx = Players(0);
	if (ecx == ebp)
		return;
	if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = Players(0);
	}
	else
		eax = GameObjectLastObject;
	if (eax == ebp)
		return;
	if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	eax += 0x50u;
	if (eax != ebp)
	{
		ecx = MEM32(eax + 4u);
		if (ecx == 3u || ecx == 5u || ecx == 4u)
		{
			mode = ebp;
			view = eax;
			PlayerCameraUpdateViewport(view, mode, &ignored_3, &ebx, &ebp, &esi, &edi);
		}
	}
}

/* Ends a cinema: sends state 2 to the object of each event of its list (+0xD0), settles the nodes some
   events touch (a spline's wrapped value, a link's transform, a path node), clears its event count
   (+0xEC), time (+0xE0) and flag, gives the pause owner back (0x1BC760) and turns the pads' vibration on
   again. */
uint32_t CinemaNodeEnd(uint32_t cinema_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, enabled = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, node = 0, node_handle = 0, object_handle = 0, state = 0;

	eax = cinema_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ebp = 0u;
	if (CinemaNode_playing(eax) == 0u)
		return eax;
	ebx = eax + 0xD0u;
	esi = CinemaNode_flags(eax) & ~2u;
	list = ebx;
	CinemaNode_time(eax) = ebp;
	CinemaNode_playing(eax) = ebp;
	CinemaNode_flags(eax) = esi;
	ListGetFirst(list, &eax, &ignored);
	edi = eax;
	if (edi == ebp)
	{
		ecx = VibrationOn;
		CinemaPlaying = ebp;
		enabled = ecx;
		vcPadSetVibrationEnabled(enabled, &eax, &ignored, &ignored_2);
		return eax;
	}
	do
	{
		eax = MEM32(edi);
		if (eax != 1u)
		{
			if (eax == 4u)
			{
				object_handle = MEM32(edi + 0xCu);
				GameObjectResetFlagWord(object_handle);
			}
		}
		else
		{
			esi = MEM32(edi + 8u);
			if (esi != ebp)
			{
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (MEM32(eax + 0xC8u) != 2u)
				{
					state = 2u;
					object_handle = esi;
					GameObjectSendSetOrToggleState(object_handle, state);
				}
				eax = ((int32_t)esi >> 11) & 0x7Fu;
				if (eax != 0xEu)
				{
					if (eax != 9u)
					{
						if (eax == 0x12u)
						{
							node = esi;
							LinkNodeUpdateTransform(node);
						}
					}
					else
					{
						node_handle = esi;
						NodeResetWrappedValue(node_handle);
					}
				}
				else
				{
					node_handle = esi;
					NodeFamilySavePreviousTransform(node_handle);
				}
			}
		}
		list = ebx;
		MEM32(edi + 0x28u) = ebp;
		ListGetNext(list, &eax, &ignored);
		edi = eax;
	} while (edi != ebp);
	ecx = VibrationOn;
	CinemaPlaying = ebp;
	enabled = ecx;
	vcPadSetVibrationEnabled(enabled, &eax, &ignored, &ignored_2);
	return eax;
}

/* Hands back the address of the event list (+0xD0) of the cinema behind the handle; the pause, the main
   loop and the update read its time (+0x10) and length (+0x18) from it. */
uint32_t CinemaNodeEventListFromHandle(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax += 0xD0u;
		return eax;
	}
	eax = GameObjectLastObject + 0xD0u;
	return eax;
}

/* Walks every Reticle object of GameObjectFamilies(11) and, for each element in the object's list at
   +0xD0 whose state is 1, copies vcScreenRect_VA into a rect and draws the element's text with
   vcTextSetSize and vcTextDrawInRect (elements of type 3 or 5 go to ScreenElementSendDraw instead). */
void ReticleDrawElements(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t color = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, element = 0, esi = 0, flags = 0, from = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, indent_bits = 0, list = 0, rect = 0, screen = 0, size = 0, text = 0, to = 0;
	uint32_t saved_esi = 0;

	eax = GameObjectFamilies(11);
	ebx = MEM32(eax + 0x54u);
	esi = MEM32(ebx + 0x28u);
	ebp = 0u;
	g_esp = g_esp - 0x10u;
	saved_esi = esi;
	if ((int32_t)esi <= 0)
	{
		g_esp = g_esp + 0x10u;
		*p_eax = eax;
		return;
	}
	do
	{
		eax = MEM32((MEM32(ebx) + 0x1Cu) * ebp + MEM32(ebx + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			*p_ecx = MEM32(eax + 0xECu);
			if (*p_ecx != 0u)
			{
				edi = eax + 0xD0u;
				list = edi;
				ListGetFirst(list, &eax, p_ecx);
				if (eax != 0u)
				{
					do
					{
						if (MEM32(eax + 0x28u) == 1u)
						{
							ecx = MEM32(eax);
							if (ecx != 2u)
							{
								if (ecx == 3u || ecx == 5u)
								{
									screen = 0u;
									element = MEM32(eax + 0x10u);
									ScreenElementSendDraw(element, screen);
								}
							}
							else
							{
								esi = MEM32(eax + 0x10u);
								from = vcScreenRect_VA;
								to = g_esp;
								x86_call(vcRectCopy_entry, 0x000171D6u, 2, to, from);
								ignored_3 = g_eax;
								ignored_2 = g_edx;
								MEM32(g_esp + 4u) = MEM32(g_esp + 0xCu) - 0x3Cu;
								size = float_to_bits((float)(double)(int32_t)MEM32(esi + 0x118u));
								ignored_3 = x86_call(vcTextSetSize_entry, 0x000171F2u, 1, size);
								x87_pop();
								indent_bits = 0u;
								flags = 3u;
								text = esi;
								color = MEM32(esi + 0x11Cu);
								rect = g_esp;
								ignored_3 = x86_call(vcTextDrawInRect_entry, 0x0001720Au, 5, rect, color, text, flags, indent_bits);
								size = 0xBF800000u;
								ignored_3 = x86_call(vcTextSetSize_entry, 0x00017214u, 1, size);
								x87_pop();
							}
						}
						list = edi;
						ListGetNext(list, &eax, p_ecx);
					} while (eax != 0u);
					esi = saved_esi;
				}
			}
		}
		ebp++;
	} while ((int32_t)ebp < (int32_t)esi);
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Scans the objects of the game-object family at index 11 through GameObjectFromHandle and returns 1
   when one of them has bit 0 of the word at +0xF4 set, otherwise 0. */
uint32_t CinemaNodeAnyFlagSet(void)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = MEM32(GameObjectFamilies(11) + 0x54u);
	ebp = MEM32(esi + 0x28u);
	edi = 0u;
	if ((int32_t)ebp <= 0)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		eax = MEM32((MEM32(esi) + 0x1Cu) * edi + MEM32(esi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if ((int8_t)(MEM8(eax + 0xF4u) & 1u) > 0)
				break;
		}
		edi++;
		if ((int32_t)ebp <= (int32_t)edi)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = 1u;
	return eax;
}

/* A cinema's update: its time (+0xE0) goes on 33 a call up to its length (+0xE8), and each event of its
   list (+0xD0) whose stretch the time enters or leaves does its kind's part: 1 tells an object 1 on
   entering and 2 on leaving; 3 makes a ScreenFadeElement with the event's mode and colour for the
   stretch's length and destroys it on leaving; 5 the same with a LetterboxElement; 4 sends 9000 to an
   object once. Past its length it ends (CinemaNodeEnd). */
uint32_t CinemaNodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t cinema_handle = 0, colour = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, element = 0, esi = 0, family = 0, from = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, message_id = 0, mode = 0, object_handle = 0, receiver = 0, sender = 0, start_data = 0, start_data_size = 0, state = 0, time_ms = 0, to = 0, type = 0;
	uint32_t stack = 0, stack_200000 = 0;

	g_esp = g_esp - 0x38u;
	stack_200000 = entry;
	ebx = object;
	esi = MEM32(stack_200000);
	stack_200000 = esi;
	if (EditorModeOn == 0u && (MEM8(ebx + 0xF4u) & 1u) != 0u)
	{
		cinema_handle = esi;
		CinemaNodeRunning = 1u;
		CinemaNodeBegin(cinema_handle);
		MEM32(ebx + 0xF4u) = MEM32(ebx + 0xF4u) & ~1u;
	}
	eax = MEM32(ebx + 0xECu);
	ecx = MEM32(ebx + 0xE0u);
	MEM32(ebx + 0xE4u) = ecx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	ecx += 0x21u;
	MEM32(ebx + 0xE0u) = ecx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	if ((int32_t)MEM32(ebx + 0xE8u) < (int32_t)ecx)
	{
		if (eax == 0u)
		{
			g_esp = g_esp + 0x38u;
			return eax;
		}
		cinema_handle = esi;
		eax = CinemaNodeEnd(cinema_handle);
		CinemaNodeRunning = 0u;
		g_esp = g_esp + 0x38u;
		return eax;
	}
	edi = ebx + 0xD0u;
	list = edi;
	ListGetFirst(list, &eax, &ignored);
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	do
	{
		ecx = MEM32(ebx + 0xE0u);
		eax = MEM32(esi + 0x28u);
		ebp = eax;
		if ((int32_t)ecx < (int32_t)MEM32(esi + 0x20u) || (int32_t)MEM32(esi + 0x24u) < (int32_t)ecx)
		{
			if (eax == 1u)
				ebp = 0u;
		}
		else if (eax == 0u)
			ebp = 1u;
		if (ebp != eax || (ebp != 0u && (MEM8(esi + 4u) & 1u) != 0u))
		{
			ecx = MEM32(esi);
			if (ecx != 1u)
			{
				if (ecx != 3u)
				{
					if (ecx != 5u)
					{
						if (ecx == 4u && eax == 0u)
						{
							MEM32(esi + 0x28u) = 1u;
							if (EditorModeOn == 0u)
							{
								data_size = 0u;
								data = 0u;
								receiver = MEM32(esi + 0xCu);
								sender = stack_200000;
								message_id = 0x2328u;
								x86_call(GameObjectSendMessage, 0x000174EDu, 5, message_id, sender, receiver, data, data_size);
							}
						}
					}
					else if (ebp != eax)
					{
						if (ebp != 1u)
						{
							eax = MEM32(esi + 0x10u);
							if (eax != 0u)
							{
								handle = eax;
								GameObjectDestroy(handle, &ignored_2, &ignored, &ignored_3);
							}
							MEM32(esi + 0x10u) = 0u;
						}
						else
						{
							stack = g_esp + 0x1Cu;
							x86_rep_stos32(g_esp + 0x1Cu, 0u, 7u);
							to = stack;
							from = vcScreenRect_VA;
							x86_call(vcRectCopy_entry, 0x000174A5u, 2, to, from);
							ignored_2 = g_eax;
							ignored_3 = g_edx;
							start_data_size = 0x1Cu;
							start_data = g_esp + 0x1Cu;
							type = 0x15u;
							family = 0xCu;
							GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
							MEM32(esi + 0x10u) = eax;
						}
					}
				}
				else if (ebp != eax)
				{
					if (ebp != 1u)
					{
						eax = MEM32(esi + 0x10u);
						if (eax != 0u)
						{
							handle = eax;
							GameObjectDestroy(handle, &ignored_2, &ignored, &ignored_3);
						}
						MEM32(esi + 0x10u) = 0u;
					}
					else
					{
						stack = g_esp;
						x86_rep_stos32(g_esp, 0u, 7u);
						to = stack;
						from = vcScreenRect_VA;
						x86_call(vcRectCopy_entry, 0x0001740Du, 2, to, from);
						ignored_2 = g_eax;
						ignored_3 = g_edx;
						start_data_size = 0x1Cu;
						start_data = g_esp;
						type = 0x18u;
						family = 0xCu;
						GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
						ecx = MEM32(esi + 0x24u);
						edx = MEM32(esi + 0x20u);
						MEM32(esi + 0x10u) = eax;
						if ((int32_t)ecx < (int32_t)edx)
						{
							ecx ^= edx;
							edi = edx ^ ecx;
							MEM32(esi + 0x24u) = ecx;
							edx = MEM32(esi + 0x24u) ^ edi;
							MEM32(esi + 0x20u) = edi;
							MEM32(esi + 0x24u) = edx;
						}
						time_ms = MEM32(esi + 0x24u) - MEM32(esi + 0x20u);
						colour = MEM32(esi + 0x18u);
						mode = MEM32(esi + 0x14u);
						element = eax;
						ScreenFadeElementSet(element, mode, colour, time_ms);
					}
				}
			}
			else
			{
				ecx = MEM32(esi + 8u);
				if (ecx != 0u && ebp != eax)
				{
					if (ebp != 1u)
					{
						state = 2u;
						object_handle = ecx;
						GameObjectSendSetOrToggleState(object_handle, state);
					}
					else
					{
						state = ebp;
						object_handle = ecx;
						GameObjectSendSetOrToggleState(object_handle, state);
					}
				}
			}
			MEM32(esi + 0x28u) = ebp;
			edi = ebx + 0xD0u;
		}
		list = edi;
		ListGetNext(list, &eax, &ignored);
		esi = eax;
	} while (esi != 0u);
	g_esp = g_esp + 0x38u;
	return eax;
}

/* Initializes a Reticle object: GameObjectCopyFromTemplate for the base, ListInit on the element list at
   +0xD0, clears +0xE0/+0xE8/+0xEC/+0xF4, sets +0xE4 to -1, installs the class descriptor at +8 and sets
   flag 0x100 in +0x40. */
void CinemaNodeInit(uint32_t data, uint32_t handle, uint32_t object, uint32_t entry)
{
	uint32_t list = 0, object_handle = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	list = object + 0xD0u;
	ListInit(list);
	CinemaNode_time(object) = 0;
	CinemaNode_end_time(object) = 0;
	CinemaNode_playing(object) = 0u;
	CinemaNode_flags(object) = 0u;
	CinemaNode_previous_time(object) = -1;
	MEM32(saved_entry + 8u) = 0x172C0u;
	Node_flags(object) |= 0x100u;
}

/* The CinemaNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CinemaNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t cinema_handle = 0, data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_2 = 0, object_handle = 0;
	uint32_t saved_edi = 0, saved_object = 0;

	saved_object = object;
	edx = entry;
	eax = message;
	edi = GameObjectEntry_handle(edx);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AF8u)
		{
			data_3 = data;
			object_handle = edi;
			GameObjectSendMessageToChildren(object_handle, data_3, &ignored, &ignored_2);
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AF9u)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AFAu)
		{
			if (eax != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			eax = edi;
			CinemaNodeDestroy(eax, edx, object);
			eax = 1u;
			return eax;
		}
		data_4 = data;
		node_handle = edi;
		NodeSetOrToggleState(node_handle, data_4, &ignored, &ignored_2, &ignored_3);
		saved_edi = edi;
		if (MEM32(saved_object + 0xC8u) != 1u)
		{
			cinema_handle = saved_edi;
			CinemaNodeEnd(cinema_handle);
			eax = 1u;
			return eax;
		}
		cinema_handle = saved_edi;
		CinemaNodeBegin(cinema_handle);
		eax = 1u;
		return eax;
	}
	object_2 = object;
	data_2 = data;
	entry = edx;
	handle = edi;
	CinemaNodeInit(data_2, handle, object_2, entry);
	eax = 1u;
	return eax;
}

/* Registers the CinemaNode type (Node 17), the levels' "new cinema", "opening cine", "closing cine":
   fills its GameObjectType and stores it in its family. */
void CinemaNode_Register(uint32_t family)
{
	GameObjectType_size(CinemaNodeType_VA) = 0xF8u;
	GameObjectType_startup(CinemaNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(CinemaNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(CinemaNodeType_VA) = 0x175A0u;
	GameObjectType_load(CinemaNodeType_VA) = 0x16BF0u;
	GameObjectType_collect(CinemaNodeType_VA) = 0x16E80u;
	GameObjectType_version(CinemaNodeType_VA) = 5u;
	GameObjectType_flags(CinemaNodeType_VA) = 0u;
	GameObjectFamily_types(family)[17] = CinemaNodeType_VA;
}

/* Fills a TerrainNode (edi) from its template (esi) with GameObjectCopyFromTemplate; when the template's
   terrain (+0x74) is positive, takes a reference to it (vcObjectAddRef) into +0xD0, creates its scene
   object (vcSceneObjectSetCollisionGroups type 2) when it is non-zero and records the node's handle
   (ebx) in LevelTerrainNode; then, when +0xD0 holds a terrain, resets its decals (TerrainDecalsReset). */
void TerrainNodeInit(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t eax = 0, groups = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object_handle = 0, template = 0;
	uint32_t saved_eax = 0;

	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = NodeStart_argument(data);
	if ((int32_t)eax <= 0)
	{
		eax = TerrainNode_terrain(node);
		if (eax != 0u)
		{
			saved_eax = eax;
			handle_2 = saved_eax;
			TerrainDecalsReset(handle_2);
		}
		return;
	}
	handle_2 = eax;
	x86_call(vcObjectAddRef_entry, 0x0002DDE7u, 1, handle_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored = g_edx;
	TerrainNode_terrain(node) = eax;
	if (eax != 0u)
	{
		groups = 2u;
		handle_2 = eax;
		vcSceneObjectSetCollisionGroups(handle_2, groups);
	}
	LevelTerrainNode = handle;
	eax = TerrainNode_terrain(node);
	if (eax != 0u)
	{
		saved_eax = eax;
		handle_2 = saved_eax;
		TerrainDecalsReset(handle_2);
	}
}

/* The TerrainNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TerrainNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ebx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, node_handle = 0, object_handle = 0, position = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	ebx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFF9u)
	{
		data_2 = data;
		node = object;
		TerrainNodeInit(ebx, data_2, node);
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AF8u)
	{
		data_3 = data;
		object_handle = ebx;
		GameObjectSendMessageToChildren(object_handle, data_3, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFAu)
	{
		data_4 = data;
		node_handle = ebx;
		NodeSetOrToggleState(node_handle, data_4, &ignored, &ignored_2, &ignored_3);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFBu)
	{
		MEM32(data) = TerrainNode_terrain(object);
		eax = 1u;
		return eax;
	}
	if (eax != 0x2AF9u)
	{
		if (eax == 0xF006u)
		{
			MEM32(data) = TerrainNode_terrain(object);
			eax = 1u;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = ebx;
		NodeDestroySubtree(node_handle, &ignored, &ignored_3);
		if (LevelTerrainNode == ebx)
			LevelTerrainNode = 0u;
		handle = MEM32(saved_object + 0xD0u);
		x86_call(vcObjectRelease_entry, 0x0002DF3Eu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = 1u;
		return eax;
	}
	eax = object;
	position = eax + 0x7Cu;
	matrix = eax + 0x88u;
	handle = TerrainNode_terrain(eax);
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	return eax;
}

/* Reads an object of the TerrainNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t TerrainNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t clear = 0, eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, set = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 == GameObjectLastHandle)
	{
		esi_2 = GameObjectLastObject;
		file = ebx;
		eax = x86_call(vcObjectLoad_entry, 0x0002DF99u, 1, file);
		clear = 0x14u;
		set = 0u;
		handle = eax;
		MEM32(esi_2 + 0xD0u) = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0002DFA9u, 3, handle, set, clear);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		groups = 2u;
		handle = MEM32(esi_2 + 0xD0u);
		vcSceneObjectSetCollisionGroups(handle, groups);
		esi_2 = MEM32(esi_2 + 0xD0u);
		LevelTerrainNode = edi_2;
		if (esi_2 != 0u)
		{
			handle = esi_2;
			TerrainDecalsReset(handle);
		}
		eax = edi_2;
		return eax;
	}
	handle = edi_2;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	esi_2 = eax;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x0002DF99u, 1, file);
	clear = 0x14u;
	set = 0u;
	handle = eax;
	MEM32(esi_2 + 0xD0u) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0002DFA9u, 3, handle, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	groups = 2u;
	handle = MEM32(esi_2 + 0xD0u);
	vcSceneObjectSetCollisionGroups(handle, groups);
	esi_2 = MEM32(esi_2 + 0xD0u);
	LevelTerrainNode = edi_2;
	if (esi_2 != 0u)
	{
		handle = esi_2;
		TerrainDecalsReset(handle);
	}
	eax = edi_2;
	return eax;
}

/* Collects a node (Node_Collect) and the vcObject it holds at +0xD0 (vcObjectCollectChanged), returning
   the two results ORed. The Collect of LightNode, TerrainNode and EffectNode. */
uint32_t NodeCollectVcObject(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	changed = esi;
	node_handle = edi;
	eax = Node_Collect(node_handle, changed);
	edi = eax;
	list = esi;
	handle = MEM32(ebx + 0xD0u);
	eax = x86_call(vcObjectCollectChanged_entry, 0x0002E01Du, 2, handle, list);
	eax |= edi;
	return eax;
}

/* Registers the TerrainNode type (Node 11), one a level, named as it: m101, granite city, training,
   base: fills its GameObjectType and stores it in its family. */
void TerrainNode_Register(uint32_t family)
{
	GameObjectType_version(TerrainNodeType_VA) = 0u;
	GameObjectType_flags(TerrainNodeType_VA) = 0u;
	GameObjectType_size(TerrainNodeType_VA) = 0xD4u;
	GameObjectType_startup(TerrainNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(TerrainNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(TerrainNodeType_VA) = 0x2DE20u;
	GameObjectType_load(TerrainNodeType_VA) = 0x2DF50u;
	GameObjectType_collect(TerrainNodeType_VA) = 0x2DFE0u;
	GameObjectFamily_types(family)[11] = TerrainNodeType_VA;
}

/* Takes the game object recorded in global 0x1EA274, gets its scene object from slot 0xD0, and either
   applies color 0xFFF5F5F5 through TerrainDrawWireframe or calls vcObjectDrawWithTrail with the two
   arguments. */
uint32_t LevelTerrainDraw(uint32_t draw_view, uint32_t use_flat_color, uint8_t draw_flags)
{
	uint8_t flags = 0;
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, texture_factor = 0, view = 0;
	uint32_t saved_draw_flags = 0, saved_use_flat_color = 0, saved_draw_view = 0;

	saved_draw_view = draw_view;
	saved_use_flat_color = use_flat_color;
	saved_draw_flags = draw_flags;
	eax = LevelTerrainNode;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	eax = TerrainNode_terrain(eax);
	if (eax == 0u)
		return eax;
	if (saved_use_flat_color != 0u)
	{
		texture_factor = 0xFFF5F5F5u;
		view = saved_draw_view;
		handle = eax;
		return TerrainDrawWireframe(handle, view, texture_factor);
	}
	view = saved_draw_view;
	handle = eax;
	flags = (uint8_t)saved_draw_flags;
	return vcObjectDrawWithTrail(handle, view, flags);
}

/* Resolves the current game object from the global handle at 0x1EA274 (via GameObjectFromHandle or
   GameObjectLastObject) and calls TerrainGetHeightAtPoint on its grid field at +0xD0, returning -1 or 0
   when no object is available. */
void LevelTerrainGetHeight(uint32_t point, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, double *p_f0)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, normal = 0, point_2 = 0;
	uint32_t saved_point = 0;
	double f0 = 0, f0_2 = 0;

	saved_point = point;
	eax = LevelTerrainNode;
	if (eax == 0u)
	{
		f0 = -1.0;
		*p_eax = eax;
		*p_f0 = f0;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		normal = 0u;
		point_2 = saved_point;
		handle = TerrainNode_terrain(eax);
		*p_eax = eax;
		*p_f0 = f0_2;
		TerrainGetHeightAtPoint(handle, point_2, normal, p_eax, p_ebx, p_ebp, p_esi, p_f0);
		return;
	}
	f0 = 0.0f;
	*p_eax = eax;
	*p_f0 = f0;
}

/* Resolves the handle at 0x1EA274 and returns the vcObject at +0xD0, or 0 when there is no object. */
uint32_t LevelTerrainGetObject(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = LevelTerrainNode;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = TerrainNode_terrain(eax);
		return eax;
	}
	return eax;
}

/* Initializes the Node family and registers all its types and classes. */
void NodeFamilyRegister(void)
{
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(NodeFamily_VA, 0u, 0x86u);
	family = NodeFamily_VA;
	GameObjectFamily_name(NodeFamily_VA) = NodeText_VA;
	GameObjectFamily_startup(NodeFamily_VA) = 0u;
	GameObjectFamily_shutdown(NodeFamily_VA) = 0u;
	GameObjectFamily_version(NodeFamily_VA) = 0u;
	GameObjectFamily_type_count(NodeFamily_VA) = 0x1Au;
	FolderNode_Register(family);
	family = NodeFamily_VA;
	PlayerStandInEntityNode_Register(family);
	family = NodeFamily_VA;
	LightNode_Register(family);
	family = NodeFamily_VA;
	PlayerStandInMSONode_Register(family);
	family = NodeFamily_VA;
	HelperNode_Register(family);
	family = NodeFamily_VA;
	AnimationNode_Register(family);
	family = NodeFamily_VA;
	ModelNode_Register(family);
	family = NodeFamily_VA;
	SceneObjectNode_Register(family);
	family = NodeFamily_VA;
	CameraNode_Register(family);
	family = NodeFamily_VA;
	SplineNode_Register(family);
	family = NodeFamily_VA;
	PointNode_Register(family);
	family = NodeFamily_VA;
	TerrainNode_Register(family);
	family = NodeFamily_VA;
	EffectNode_Register(family);
	family = NodeFamily_VA;
	SkyNode_Register(family);
	family = NodeFamily_VA;
	PathNode_Register(family);
	family = NodeFamily_VA;
	SpawnGroupNode_Register(family);
	family = NodeFamily_VA;
	WaterNode_Register(family);
	family = NodeFamily_VA;
	CinemaNode_Register(family);
	family = NodeFamily_VA;
	LinkNode_Register(family);
	family = NodeFamily_VA;
	SoundNode_Register(family);
	family = NodeFamily_VA;
	BoxVolumeNode_Register(family);
	family = NodeFamily_VA;
	CollisionVolumeNode_Register(family);
	family = NodeFamily_VA;
	NodeClassRegister(family);
	family = NodeFamily_VA;
	RawBlockNode_Register(family);
	family = NodeFamily_VA;
	CiviliansNode_Register(family);
	family = NodeFamily_VA;
	KeyValCountersNode_Register(family);
	definition = NodeFamily_VA;
	family = 0xBu;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
}

/* Does nothing, serving as the shutdown counterpart to NodeFamilyRegister. */
void NodeFamilyShutdown(void)
{
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
}

/* Sets the object's field at 0xC8 to the given value, or toggles it between 1 and 2 if no value is
   given. */
void NodeSetOrToggleState(uint32_t node_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t handle = 0, ignored = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	*p_eax = node_handle;
	if (*p_eax != GameObjectLastHandle)
	{
		handle = *p_eax;
		GameObjectFromHandle(handle, p_eax, &ignored, p_edx);
	}
	else
		*p_eax = GameObjectLastObject;
	*p_ecx = MEM32(saved_data);
	if (*p_ecx != 0u)
	{
		MEM32(*p_eax + 0xC8u) = *p_ecx;
		return;
	}
	*p_ecx = MEM32(*p_eax + 0xC8u);
	if (*p_ecx == 1u)
	{
		MEM32(*p_eax + 0xC8u) = 2u;
		return;
	}
	if (*p_ecx != 2u)
	{
		return;
	}
	MEM32(*p_eax + 0xC8u) = 1u;
}

/* The state of the node of a handle (Node.state, +0xC8: 1 on, 2 off, 0 until set), 0 when there is no
   node. SpawnActionApply, OrientSpawnActionSpawn and SpawnStateTriggerUpdate read the spawned node's
   with it. */
uint32_t NodeGetState(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(eax + 0xC8u);
	return eax;
}

/* Collects what a node refers to that has to be saved (GameObjectCollect), for 16 of the 26 node types. */
uint32_t Node_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, object_handle = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	eax = node_handle;
	ebx = 0u;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		esi = MEM32(eax + 0xBCu);
		if (esi == 0u)
		{
			eax = ebx;
			return eax;
		}
		ebp = saved_changed;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			list = ebp;
			object_handle = esi;
			eax = GameObjectCollect(object_handle, list);
			esi = MEM32(edi + 0xC0u);
			ebx |= eax;
		} while (esi != 0u);
	}
	eax = ebx;
	return eax;
}

/* Takes a Node out of its parent Node's doubly-linked child list (the links at +0xC0/+0xC4, the parent's
   first child at +0xBC), fixing the neighbours; used when a Node is destroyed. */
void NodeUnlinkFromParent(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, p_edx);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0xB8u);
	if ((eax & 0x7C0000u) != 0x2C0000u)
	{
		*p_eax = eax;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, p_edx);
	}
	else
		eax = GameObjectLastObject;
	if (MEM32(eax + 0xBCu) == edi)
	{
		ecx = MEM32(esi + 0xC4u);
		if (ecx == 0u)
			ecx = MEM32(esi + 0xC0u);
		MEM32(eax + 0xBCu) = ecx;
	}
	eax = MEM32(esi + 0xC4u);
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		*p_edx = MEM32(esi + 0xC0u);
		MEM32(eax + 0xC0u) = *p_edx;
	}
	eax = MEM32(esi + 0xC0u);
	if (eax == 0u)
	{
		*p_eax = eax;
		return;
	}
	if (eax == GameObjectLastHandle)
	{
		eax = GameObjectLastObject;
		MEM32(eax + 0xC4u) = MEM32(esi + 0xC4u);
		*p_eax = eax;
		return;
	}
	handle = eax;
	GameObjectFromHandle(handle, &eax, &ignored, p_edx);
	MEM32(eax + 0xC4u) = MEM32(esi + 0xC4u);
	*p_eax = eax;
}

/* What a node does when it is destroyed: destroys each child of its list (+0xBC), takes itself out of
   its parent's list (NodeUnlinkFromParent) and clears its owner and sibling links. */
void NodeDestroySubtree(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	ebx = node_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, p_eax, &ignored, p_edx);
		esi = *p_eax;
	}
	else
		esi = GameObjectLastObject;
	edi = 0u;
	if (Node_first_child(esi) != 0u)
	{
		do
		{
			handle = Node_first_child(esi);
			GameObjectDestroy(handle, &ignored_2, &ignored, p_edx);
		} while (Node_first_child(esi) != edi);
	}
	node_handle = ebx;
	NodeUnlinkFromParent(node_handle, p_eax, p_edx);
	Node_parent(esi) = edi;
	Node_next_sibling(esi) = edi;
	Node_previous_sibling(esi) = edi;
	Node_first_child(esi) = edi;
}

/* Not a function: the return of NodeDestroySubtree, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void NodeDestroySubtreeReturn(void)
{
}

/* Copies one object's placement (position, orientation, scale fields +0x4C to +0xB4), its name and its
   +0x40 and +0x44 words onto another, then sends it message 0x2AFA with the source's +0xC8 and the
   recursive message. */
void GameObjectCopyPlacement(uint32_t ebx, uint32_t source_handle, uint32_t target_handle, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint8_t edx_2 = 0;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, sender_handle = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = source_handle;
	MEM32(g_esp + 8u) = target_handle;
	eax = MEM32(g_esp + 4u);
	t1 = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (eax != t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	ebx_2 = MEM32(g_esp + 0x10u);
	if (ebx_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (esi_2 == 0u || eax == 0u)
	{
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_esi = esi_2;
		return;
	}
	MEM32(eax + 0x4Cu) = MEM32(esi_2 + 0x4Cu);
	MEM32(eax + 0x50u) = MEM32(esi_2 + 0x50u);
	MEM32(eax + 0x54u) = MEM32(esi_2 + 0x54u);
	MEM32(eax + 0xACu) = MEM32(esi_2 + 0xACu);
	MEM32(eax + 0xB0u) = MEM32(esi_2 + 0xB0u);
	MEM32(eax + 0xB4u) = MEM32(esi_2 + 0xB4u);
	MEM32(eax + 0x7Cu) = MEM32(esi_2 + 0x7Cu);
	MEM32(eax + 0x80u) = MEM32(esi_2 + 0x80u);
	MEM32(eax + 0x84u) = MEM32(esi_2 + 0x84u);
	MEM32(eax + 0x88u) = MEM32(esi_2 + 0x88u);
	MEM32(eax + 0x8Cu) = MEM32(esi_2 + 0x8Cu);
	MEM32(eax + 0x90u) = MEM32(esi_2 + 0x90u);
	MEM32(eax + 0x94u) = MEM32(esi_2 + 0x94u);
	MEM32(eax + 0x98u) = MEM32(esi_2 + 0x98u);
	MEM32(eax + 0x9Cu) = MEM32(esi_2 + 0x9Cu);
	MEM32(eax + 0xA0u) = MEM32(esi_2 + 0xA0u);
	MEM32(eax + 0xA4u) = MEM32(esi_2 + 0xA4u);
	MEM32(eax + 0xA8u) = MEM32(esi_2 + 0xA8u);
	MEM32(eax + 0x58u) = MEM32(esi_2 + 0x58u);
	MEM32(eax + 0x5Cu) = MEM32(esi_2 + 0x5Cu);
	MEM32(eax + 0x60u) = MEM32(esi_2 + 0x60u);
	MEM32(eax + 0x64u) = MEM32(esi_2 + 0x64u);
	MEM32(eax + 0x68u) = MEM32(esi_2 + 0x68u);
	MEM32(eax + 0x6Cu) = MEM32(esi_2 + 0x6Cu);
	MEM32(eax + 0x70u) = MEM32(esi_2 + 0x70u);
	edx = MEM32(esi_2 + 0x74u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	MEM32(eax + 0x74u) = edx;
	MEM32(eax + 0x78u) = MEM32(esi_2 + 0x78u);
	ecx = esi_2;
	edi = eax - esi_2;
	do
	{
		edx_2 = MEM8(ecx);
		MEM8(edi + ecx) = edx_2;
		ecx++;
	} while (edx_2 != 0u);
	MEM32(eax + 0x40u) = MEM32(esi_2 + 0x40u);
	ecx = MEM32(esi_2 + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	MEM32(eax + 0x44u) = ecx;
	sender_handle = MEM32(g_esp);
	object_handle = MEM32(g_esp + 4u);
	GameObjectSendMessageRecursive(sender_handle, object_handle, &ignored_3, &ignored_2);
	edx = MEM32(esi_2 + 0xC8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 4u;
	eax = g_esp + 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x2AFAu;
	MEM32(g_esp + 0x2Cu) = edx;
	x86_call(GameObjectSendMessage, 0x0003939Cu, 0);
	g_esp = g_esp + 0x1Cu;
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
}

/* Reads a game object from the file with GameObjectCreateInFile, fills its fields and matrices through
   FileReadTriples, FileReadMatrix and vcFileReadU32, then reads a child count and loads and attaches
   each child with GameObjectLoad and GameObjectAttachChild. */
void NodeLoad(uint32_t load_file, uint32_t load_type, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t buffer = 0, child_handle = 0, count = 0, data = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, family = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent_handle = 0, size = 0, type = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = load_file;
	MEM32(g_esp + 8u) = load_type;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x84u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	x86_rep_stos32(g_esp + 0x10u, 0u, 0x20u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	eax = g_esp + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	ecx = g_esp + 0x6Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	FileReadMatrix(file, buffer);
	eax = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x80u;
	edx = g_esp + 0x28u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	MEM32(g_esp + 0x78u) = 0u;
	MEM32(g_esp + 0xACu) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xB4u) = 1u;
	file = MEM32(g_esp);
	family = MEM32(g_esp + 4u);
	type = MEM32(g_esp + 8u);
	data = MEM32(g_esp + 0xCu);
	size = MEM32(g_esp + 0x10u);
	eax = GameObjectCreateInFile(file, family, type, data, size);
	ebx_2 = eax;
	g_esp = g_esp + 0x28u;
	if (ebx_2 == 0u)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		eax = 0u;
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	if (ebx_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
		edi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		edi_2 = GameObjectLastObject;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadBytes_entry, 0x000397DCu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x000397E6u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x000397F0u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x000397FAu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xACu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x7Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x4Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	g_esp = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x88u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	FileReadMatrix(file, buffer);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	FileReadMatrix(file, buffer);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xC8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00039848u, 0);
	eax = g_esp + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00039853u, 0);
	eax = MEM32(g_esp + 0x2Cu);
	edi_2 = 0u;
	g_esp = g_esp + 0x20u;
	if ((int32_t)eax <= 0)
	{
		eax = ebx_2;
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		file = MEM32(g_esp);
		GameObjectLoad(file, &eax, &ignored_2);
		g_esp = g_esp + 4u;
		if (eax == 0u)
		{
			edi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			eax = 0u;
			g_esp = g_esp + 4u;
			ebx_2 = MEM32(g_esp);
			g_esp = ebp_2;
			ebp_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			*p_eax = eax;
			*p_ebx = ebx_2;
			*p_ebp = ebp_2;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		parent_handle = MEM32(g_esp);
		child_handle = MEM32(g_esp + 4u);
		GameObjectAttachChild(ignored_2, parent_handle, child_handle);
		g_esp = g_esp + 8u;
		if (ebx_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &ignored, &ignored_3, &ignored_2);
			g_esp = g_esp + 4u;
		}
		edi_2++;
	} while ((int32_t)edi_2 < (int32_t)MEM32(g_esp + 0xCu));
	eax = ebx_2;
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Updates the entity's motion direction at 0xE4/0xE8/0xEC through GameObjectSetPlacement and, for the
   object handle in 0xD0, advances or wraps the path fraction in 0xD4 using GameObjectWrapPathFraction
   with GameObjectWrapOffsetInRange, NodePathFollowUpdatePosition and NodePathComputeTransform. */
uint32_t NodePathFollowUpdate(uint32_t eax, uint32_t node)
{
	uint32_t angle_delta = 0, eax_2 = 0, ecx = 0, edi = 0, fraction = 0, object_handle = 0, offset = 0, parent_handle = 0, path_handle = 0, placed_handle = 0, position = 0;
	uint32_t stack = 0;
	double f0 = 0, f0_2 = 0, t1 = 0;

	ecx = node + 0xE4u;
	if (!((double)LinkNode_angle_step(node)[0] < 0.0001f) || !(FLOAT_AT(ecx) > -0.0001f) || !((double)LinkNode_angle_step(node)[1] < 0.0001f) || !((double)LinkNode_angle_step(node)[1] > -0.0001f) || !((double)LinkNode_angle_step(node)[2] < 0.0001f))
	{
		position = 0u;
		angle_delta = ecx;
		placed_handle = Node_parent(node);
		eax = GameObjectSetPlacement(placed_handle, angle_delta, position);
	}
	else
	{
		f0 = (double)LinkNode_angle_step(node)[2];
		t1 = -0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 > t1))
		{
			position = 0u;
			angle_delta = ecx;
			placed_handle = Node_parent(node);
			eax = GameObjectSetPlacement(placed_handle, angle_delta, position);
		}
	}
	edi = LinkNode_target(node);
	if (edi == 0u)
		return eax;
	eax = ((int32_t)edi >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		offset = 1u - x87_ftol(x87_round((double)LinkNode_target_param(node) * -1e+04));
		object_handle = edi;
		eax_2 = GameObjectWrapOffsetInRange(object_handle, offset);
		stack = eax_2;
		f0 = (double)(int32_t)stack;
		LinkNode_target_param(node) = (float)f0;
		if (f0 >= 1e+04)
			LinkNode_target_param_BITS(node) = 0x461C3C00u;
		fraction = x87_ftol((double)LinkNode_target_param(node));
		parent_handle = Node_parent(node);
		path_handle = LinkNode_target(node);
		eax = NodePathFollowUpdatePosition(path_handle, parent_handle, fraction);
		LinkNode_target_param(node) = (float)x87_round((double)LinkNode_target_param(node) * 0.0001f);
		return eax;
	}
	if (eax != 0xEu)
		return eax;
	offset = LinkNode_target_param_BITS(node);
	object_handle = edi;
	f0_2 = GameObjectWrapPathFraction(object_handle, offset);
	stack = float_to_bits((float)f0_2);
	LinkNode_target_param(node) = (float)f0_2;
	fraction = stack;
	parent_handle = Node_parent(node);
	path_handle = LinkNode_target(node);
	eax_2 = NodePathComputeTransform(path_handle, parent_handle, fraction);
	return eax_2;
}

/* When the object's state at +0xC8 is 1 and its pointer at +0xB8 is set, calls NodePathFollowUpdate with
   the object and the caller's values. */
uint32_t NodePathFollowIfActive(uint32_t eax, uint32_t entry, uint32_t object)
{
	uint32_t esi = 0;

	esi = object;
	if ((uint32_t)Node_state(esi) == 1u)
	{
		eax = Node_parent(esi);
		if (eax != 0u)
		{
			eax = entry;
			eax = NodePathFollowUpdate(eax, esi);
		}
	}
	return eax;
}

/* The LinkNode's start: copies the template, takes the path id from +0x74 into +0xD0, clears the
   path-follow fields (+0xD4..+0xEC) and installs the path-follow update. */
void LinkNodeInitialize(uint32_t handle, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, object_handle = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	ecx = 0u;
	LinkNode_target(node) = 0u;
	eax = NodeStart_argument(data);
	if ((int32_t)eax > 0)
		LinkNode_target(node) = eax;
	LinkNode_angle_step_BITS(node)[0] = ecx;
	LinkNode_angle_step_BITS(node)[1] = ecx;
	LinkNode_angle_step_BITS(node)[2] = ecx;
	LinkNode_parent_angles_BITS(node)[0] = ecx;
	LinkNode_parent_angles_BITS(node)[1] = ecx;
	LinkNode_parent_angles_BITS(node)[2] = ecx;
	LinkNode_target_param_BITS(node) = ecx;
	MEM32(saved_entry + 8u) = 0x39E60u;
	Node_flags(node) |= 0x40u;
}

/* If the node's +0xC8 flag is 1, resolves the handle at +0xB8 with GameObjectFromHandle and copies the
   parent's position (+0xAC, +0xB0, +0xB4) into the node's +0xD8, +0xDC, +0xE0, calling
   NodeSetOrToggleState first. */
void LinkNodeApplyState(uint32_t data, uint32_t node_handle, uint32_t node)
{
	uint32_t data_2 = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle_2 = 0;

	data_2 = data;
	node_handle_2 = node_handle;
	NodeSetOrToggleState(node_handle_2, data_2, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 1u)
		return;
	eax = Node_parent(node);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
	}
	else
		eax = GameObjectLastObject;
	LinkNode_parent_angles_BITS(node)[0] = Node_rotation_angles_BITS(eax)[0];
	LinkNode_parent_angles_BITS(node)[1] = Node_rotation_angles_BITS(eax)[1];
	LinkNode_parent_angles_BITS(node)[2] = Node_rotation_angles_BITS(eax)[2];
}

/* The LinkNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LinkNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, object_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	esi = entry;
	ecx = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AF8u)
		{
			data_4 = data;
			object_handle = ecx;
			GameObjectSendMessageToChildren(object_handle, data_4, &ignored, &ignored_2);
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AF9u)
		{
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AFAu)
		{
			data_2 = data;
			node = object;
			LinkNodeApplyState(data_2, ecx, node);
			eax = 1u;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = ecx;
		NodeDestroySubtree(node_handle, &ignored, &ignored_3);
		MEM32(saved_object + 0xD0u) = 0u;
		eax = 1u;
		return eax;
	}
	data_3 = data;
	entry = esi;
	node = object;
	handle = ecx;
	LinkNodeInitialize(handle, node, data_3, entry);
	eax = 1u;
	return eax;
}

/* Collects what an object of the LinkNode type refers to that has to be saved (GameObjectCollect). */
uint32_t LinkNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	changed = esi;
	node_handle = edi;
	eax = Node_Collect(node_handle, changed);
	edi = eax;
	changed = esi;
	node_handle = MEM32(ebx + 0xD0u);
	eax = Node_Collect(node_handle, changed);
	eax |= edi;
	return eax;
}

/* Updates a node's transform: resolves the handle, reads a type from +0xD0, sets +0xD4 from
   NodeResolveHandle or NodeGetOwnPart, and if the +0xE4/+0xE8/+0xEC values are non-zero computes a
   difference from the parent's position and calls GameObjectSetPlacement, otherwise calls
   NodePathFollowUpdate. */
void LinkNodeUpdateTransform(uint32_t node)
{
	uint32_t angle_delta = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, placed_handle = 0, position = 0;
	uint32_t stack = 0, stack_14 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = node;
	edi = stack_200000;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	ecx = LinkNode_target(esi);
	eax = ((int32_t)ecx >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		node_handle = ecx;
		eax = NodeResolveHandle(node_handle);
		LinkNode_target_param(esi) = (float)x87_round((double)(int32_t)MEM32(eax + 0xCu) * 0.0001f);
	}
	else if (eax == 0xEu)
	{
		node_handle = ecx;
		eax = NodeGetOwnPart(node_handle);
		LinkNode_target_param_BITS(esi) = MEM32(eax + 0x14u);
	}
	if ((double)LinkNode_angle_step(esi)[0] < 0.0001f && (double)LinkNode_angle_step(esi)[0] > -0.0001f && (double)LinkNode_angle_step(esi)[1] < 0.0001f && (double)LinkNode_angle_step(esi)[1] > -0.0001f && (double)LinkNode_angle_step(esi)[2] < 0.0001f && (double)LinkNode_angle_step(esi)[2] > -0.0001f)
	{
		NodePathFollowUpdate(eax, esi);
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = Node_parent(esi);
	if (eax == GameObjectLastHandle)
	{
		eax = GameObjectLastObject;
		stack_14 = eax + 0xACu;
		stack = esi + 0xD8u;
		stack_200000 = g_esp;
		ebx = stack;
		ecx = stack_14;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		position = 0u;
		angle_delta = g_esp;
		placed_handle = Node_parent(esi);
		GameObjectSetPlacement(placed_handle, angle_delta, position);
		g_esp = g_esp + 0xCu;
		return;
	}
	handle = eax;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	stack_14 = eax + 0xACu;
	stack = esi + 0xD8u;
	stack_200000 = g_esp;
	ebx = stack;
	ecx = stack_14;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	position = 0u;
	angle_delta = g_esp;
	placed_handle = Node_parent(esi);
	GameObjectSetPlacement(placed_handle, angle_delta, position);
	g_esp = g_esp + 0xCu;
}

/* Reads an object of the LinkNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LinkNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, node = 0, to = 0;

	ebx = version;
	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	file = edi;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi_2 + 0xD0u) = eax;
	if ((int32_t)ebx < 1)
	{
		node = ebp_2;
		LinkNodeUpdateTransform(node);
	}
	else
	{
		to = esi_2 + 0xD4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0003A246u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx >= 2)
	{
		count = 1u;
		buffer = esi_2 + 0xE4u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	}
	if ((int32_t)ebx >= 3)
	{
		count = 1u;
		buffer = esi_2 + 0xD8u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	}
	eax = ebp_2;
	return eax;
}

/* Registers the LinkNode type (Node 18), the levels' "link" and "node link": fills its GameObjectType
   and stores it in its family. */
void LinkNode_Register(uint32_t family)
{
	GameObjectType_size(LinkNodeType_VA) = 0xF0u;
	GameObjectType_startup(LinkNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(LinkNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(LinkNodeType_VA) = 0x39F50u;
	GameObjectType_load(LinkNodeType_VA) = 0x3A1E0u;
	GameObjectType_collect(LinkNodeType_VA) = 0x3A020u;
	GameObjectType_version(LinkNodeType_VA) = 3u;
	GameObjectType_flags(LinkNodeType_VA) = 0u;
	GameObjectFamily_types(family)[18] = LinkNodeType_VA;
}

/* Advances the value at +0xE8 by the increment at +0xEC and wraps it back inside the range [+0xDC,
   +0xE0], doing nothing unless the field at +0xC8 equals 1. */
uint32_t NodeAdvanceWrappedValue(uint32_t object)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	eax = object;
	if ((uint32_t)Node_state(eax) != 1u)
		return eax;
	edx = (uint32_t)SplineNode_position(eax) + SplineNode_position_step(eax);
	ecx = SplineNode_position_max(eax);
	SplineNode_position(eax) = edx;
	if ((int32_t)ecx < (int32_t)edx)
		SplineNode_position(eax) = SplineNode_position_min(eax) - ecx + edx;
	edx = SplineNode_position(eax);
	esi = SplineNode_position_min(eax);
	if ((int32_t)edx < (int32_t)esi)
		SplineNode_position(eax) = ecx - esi + edx;
	return eax;
}

/* Collects what an object of the SplineNode type refers to that has to be saved (GameObjectCollect). */
uint32_t SplineNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	changed = esi;
	node_handle = edi;
	eax = Node_Collect(node_handle, changed);
	edi = eax;
	list = esi;
	handle = MEM32(ebx + 0xD0u);
	eax = x86_call(vcObjectCollectChanged_entry, 0x0003A38Du, 2, handle, list);
	list = esi;
	handle = MEM32(ebx + 0xD4u);
	edi |= eax;
	eax = x86_call(vcObjectCollectChanged_entry, 0x0003A39Cu, 2, handle, list);
	eax |= edi;
	return eax;
}

/* Resolves a node handle through GameObjectLastHandle/GameObjectLastObject and GameObjectFromHandle and
   returns a pointer to the node's +0xD8 field, or 0 when the handle resolves to no object. */
uint32_t NodeResolveHandle(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax += 0xD8u;
	return eax;
}

/* Resolves the handle the same way (GameObjectLastObject or GameObjectFromHandle) and sets the node's
   +0xE8 value back to the value at +0xE4. */
void NodeResetWrappedValue(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		SplineNode_position(eax) = SplineNode_start_position(eax);
		return;
	}
	eax = GameObjectLastObject;
	SplineNode_position(eax) = SplineNode_start_position(eax);
}

/* For each of the spline object's points (count at the object's first word, stride 0x2C) it gets the
   transform with vcSceneObjectGetTransform, formats a name with vcFormat and crt_strncpy, creates
   GameObjects with GameObjectCreate, positions them through Matrix3x3MultiplyVector/GameObjectMoveTo and
   initializes them with GameObjectSetSplineKind/GameObjectSetSplineKindWithData. */
void SplineNodeCreateObjects(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t node_handle, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	bool L_03A544 = false;
	uint32_t data = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi_2 = 0, family = 0, ignored = 0, ignored_2 = 0, matrix = 0, moved_handle = 0, object_handle = 0, out = 0, position = 0, spline = 0, start_data = 0, start_data_size = 0, type = 0, vector = 0;
	uint32_t t1 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = node_handle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	eax = SplineNode_spline_object(edx);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0xDCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx && eax != 0u && (eax & ~0xFFFFFFu) == 0u)
	{
		ecx = eax;
		esi_2 = vcClassByType(eax >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(esi_2 + 0x6Cu));
	}
	eax = SplineNode_spline(edx);
	if (eax == ecx)
	{
		esi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x28u) = esi_2;
		L_03A544 = true;
	}
	if (L_03A544 || (eax != 0u && (eax & ~0xFFFFFFu) == 0u))
	{
		if (!L_03A544)
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x28u) = eax;
			esi_2 = eax;
		}
		if (esi_2 != 0u && (int32_t)MEM32(esi_2) <= 0x1E)
		{
			edx_2 = SplineNode_spline_object(edx);
			eax = g_esp + 0x30u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			ecx = g_esp + 0xC8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx_2;
			x86_call(vcSceneObjectGetTransform_entry, 0x0003A56Eu, 0);
			eax = MEM32(esi_2);
			edx_2 = 0u;
			g_esp = g_esp + 0xCu;
			MEM32(g_esp + 0x10u) = 0u;
			if ((int32_t)eax > 0)
			{
				MEM32(g_esp + 0x2Cu) = edx_2;
				do
				{
					t1 = MEM32(esi_2 + 0x28u) + MEM32(g_esp + 0x2Cu);
					ebx_2 = t1;
					MEM32(g_esp + 0x3Cu) = ebx_2;
					if (t1 != 0u)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0x40u;
						x86_rep_stos32(g_esp + 0x44u, 0u, 0x20u);
						eax = MEM32(ebp_2 + 8u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx_2 + 1u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = PathNodeControlPointFormat_VA;
						MEM32(g_esp + 0x8Cu) = eax;
						MEM32(g_esp + 0x9Cu) = 0x3F800000u;
						MEM32(g_esp + 0xA0u) = 0u;
						MEM32(g_esp + 0xA4u) = 0u;
						MEM32(g_esp + 0xA8u) = 0u;
						MEM32(g_esp + 0xACu) = 0x3F800000u;
						MEM32(g_esp + 0xB0u) = 0u;
						MEM32(g_esp + 0xB4u) = 0u;
						MEM32(g_esp + 0xB8u) = 0u;
						MEM32(g_esp + 0xBCu) = 0x3F800000u;
						eax = x86_call(vcFormat_entry, 0x0003A61Eu, 0);
						g_esp = g_esp + 8u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						ecx = g_esp + 0x48u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						x86_call(crt_strncpy, 0x0003A62Cu, 0);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0x80u;
						edx_2 = g_esp + 0x50u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0xAu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0xBu;
						family = MEM32(g_esp);
						type = MEM32(g_esp + 4u);
						start_data = MEM32(g_esp + 8u);
						start_data_size = MEM32(g_esp + 0xCu);
						GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
						esi_2 = eax;
						eax = MEM32(g_esp + 0x2Cu);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = esi_2;
						object_handle = MEM32(g_esp);
						spline = MEM32(g_esp + 4u);
						GameObjectSetSplineKind(object_handle, spline);
						g_esp = g_esp + 0x24u;
						if (esi_2 != 0u)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebx_2;
							ecx = g_esp + 0xC8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							edx_2 = g_esp + 0x24u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							out = MEM32(g_esp);
							matrix = MEM32(g_esp + 4u);
							vector = MEM32(g_esp + 8u);
							Matrix3x3MultiplyVector(out, matrix, vector);
							eax = g_esp + 0x3Cu;
							ecx = g_esp + 0x28u;
							edx_2 = g_esp + 0x28u;
							g_esp = g_esp + 0xCu;
							MEM32(g_esp + 0xCu) = eax;
							MEM32(g_esp + 0x14u) = ecx;
							MEM32(g_esp + 0x18u) = edx_2;
							ebx_2 = MEM32(g_esp + 0x14u);
							ecx = MEM32(g_esp + 0xCu);
							eax = MEM32(g_esp + 0x18u);
							f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
							t2 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t2;
							eax = g_esp + 0x1Cu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							moved_handle = MEM32(g_esp);
							position = MEM32(g_esp + 4u);
							GameObjectMoveTo(edx_2, moved_handle, position);
							x86_rep_stos32(g_esp + 0x48u, 0u, 0x20u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x40u;
							ecx = g_esp + 0x4Cu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = SplineHandleInText_VA;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							MEM32(g_esp + 0x94u) = esi_2;
							MEM32(g_esp + 0xA4u) = 0x3F800000u;
							MEM32(g_esp + 0xA8u) = 0u;
							MEM32(g_esp + 0xACu) = 0u;
							MEM32(g_esp + 0xB0u) = 0u;
							MEM32(g_esp + 0xB4u) = 0x3F800000u;
							MEM32(g_esp + 0xB8u) = 0u;
							MEM32(g_esp + 0xBCu) = 0u;
							MEM32(g_esp + 0xC0u) = 0u;
							MEM32(g_esp + 0xC4u) = 0x3F800000u;
							x86_call(crt_strncpy, 0x0003A726u, 0);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x80u;
							edx_2 = g_esp + 0x58u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xAu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xBu;
							family = MEM32(g_esp);
							type = MEM32(g_esp + 4u);
							start_data = MEM32(g_esp + 8u);
							start_data_size = MEM32(g_esp + 0xCu);
							GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
							edi_2 = eax;
							eax = MEM32(g_esp + 0x34u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edi_2;
							object_handle = MEM32(g_esp);
							spline = MEM32(g_esp + 4u);
							data = MEM32(g_esp + 8u);
							GameObjectSetSplineKindWithData(object_handle, spline, data);
							ecx = MEM32(g_esp + 0x6Cu);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx + 0xCu;
							edx_2 = g_esp + 0xF8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							eax = g_esp + 0x54u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							out = MEM32(g_esp);
							matrix = MEM32(g_esp + 4u);
							vector = MEM32(g_esp + 8u);
							Matrix3x3MultiplyVector(out, matrix, vector);
							ecx = g_esp + 0x6Cu;
							edx_2 = g_esp + 0x58u;
							eax = g_esp + 0x58u;
							g_esp = g_esp + 0x3Cu;
							MEM32(g_esp + 0xCu) = ecx;
							MEM32(g_esp + 0x18u) = edx_2;
							MEM32(g_esp + 0x14u) = eax;
							ebx_2 = MEM32(g_esp + 0x18u);
							ecx = MEM32(g_esp + 0xCu);
							eax = MEM32(g_esp + 0x14u);
							f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
							t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t3;
							ecx = g_esp + 0x1Cu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edi_2;
							moved_handle = MEM32(g_esp);
							position = MEM32(g_esp + 4u);
							GameObjectMoveTo(edx_2, moved_handle, position);
							x86_rep_stos32(g_esp + 0x48u, 0u, 0x20u);
							MEM32(g_esp + 0x88u) = esi_2;
							MEM32(g_esp + 0x98u) = 0x3F800000u;
							MEM32(g_esp + 0x9Cu) = 0u;
							MEM32(g_esp + 0xA0u) = 0u;
							MEM32(g_esp + 0xA4u) = 0u;
							MEM32(g_esp + 0xA8u) = 0x3F800000u;
							MEM32(g_esp + 0xACu) = 0u;
							MEM32(g_esp + 0xB0u) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x40u;
							edx_2 = g_esp + 0x4Cu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = SplineHandleOutText_VA;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							MEM32(g_esp + 0xC0u) = 0u;
							MEM32(g_esp + 0xC4u) = 0x3F800000u;
							x86_call(crt_strncpy, 0x0003A81Eu, 0);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x80u;
							eax = g_esp + 0x58u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xAu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xBu;
							family = MEM32(g_esp);
							type = MEM32(g_esp + 4u);
							start_data = MEM32(g_esp + 8u);
							start_data_size = MEM32(g_esp + 0xCu);
							GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
							ecx = MEM32(g_esp + 0x34u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 1u;
							esi_2 = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							object_handle = MEM32(g_esp);
							spline = MEM32(g_esp + 4u);
							data = MEM32(g_esp + 8u);
							GameObjectSetSplineKindWithData(object_handle, spline, data);
							edx_2 = MEM32(g_esp + 0x6Cu);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2 + 0x18u;
							eax = g_esp + 0xF8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							ecx = g_esp + 0x54u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							out = MEM32(g_esp);
							matrix = MEM32(g_esp + 4u);
							vector = MEM32(g_esp + 8u);
							Matrix3x3MultiplyVector(out, matrix, vector);
							edx_2 = g_esp + 0x6Cu;
							eax = g_esp + 0x58u;
							ecx = g_esp + 0x58u;
							g_esp = g_esp + 0x3Cu;
							MEM32(g_esp + 0xCu) = edx_2;
							MEM32(g_esp + 0x18u) = eax;
							MEM32(g_esp + 0x14u) = ecx;
							ebx_2 = MEM32(g_esp + 0x18u);
							ecx = MEM32(g_esp + 0xCu);
							eax = MEM32(g_esp + 0x14u);
							f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
							t4 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t4;
							edx_2 = g_esp + 0x1Cu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							moved_handle = MEM32(g_esp);
							position = MEM32(g_esp + 4u);
							GameObjectMoveTo(edx_2, moved_handle, position);
							g_esp = g_esp + 8u;
						}
						esi_2 = MEM32(g_esp + 0x28u);
					}
					eax = MEM32(esi_2);
					ecx = MEM32(g_esp + 0x2Cu) + 0x2Cu;
					edx_2 = MEM32(g_esp + 0x10u) + 1u;
					MEM32(g_esp + 0x10u) = edx_2;
					MEM32(g_esp + 0x2Cu) = ecx;
				} while ((int32_t)edx_2 < (int32_t)eax);
			}
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Calls GameObjectCopyFromTemplate, then resolves the spline's scene object either by vcObjectAddRef of
   the handle at edi+0x74 or by vcObjectCreate/vcObjectGet plus SplineObjectSetSpline, stores them in the
   node's 0xD0/0xD4 fields, sets the node's 0xE0/0xEC/0xF0 defaults and 0x40 flags, and calls
   SplineNodeCreateObjects; finally flags the scene object with vcSceneObjectChangeFlags. */
void SplineNodeSpawn(uint32_t handle, uint32_t ebp, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, node_handle = 0, object_handle = 0, set = 0, spline = 0, template = 0, type = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = NodeStart_argument(data);
	if (eax != 0u)
	{
		if ((int32_t)eax > 0)
		{
			handle_2 = eax;
			x86_call(vcObjectAddRef_entry, 0x0003A93Du, 1, handle_2);
			eax = g_eax;
			ignored_3 = g_ecx;
			ignored = g_edx;
			handle_2 = eax;
			SplineNode_spline_object(node) = eax;
			eax = SplineObjectGetSpline(handle_2);
			handle_2 = eax;
			x86_call(vcObjectAddRef_entry, 0x0003A94Fu, 1, handle_2);
			eax = g_eax;
			ignored_3 = g_ecx;
			ignored = g_edx;
			node_handle = handle;
			edx = node;
			SplineNode_spline(node) = eax;
			MEM32(node + 0xF4u) = 0u;
			SplineNode_position_min(node) = 0;
			SplineNode_start_position(node) = 0;
			SplineNode_position_max(node) = 0x2710;
			SplineNode_position_step(node) = 0xA;
			MEM32(node + 0xF0u) = 1u;
			SplineNodeCreateObjects(edx, handle, ebp, node_handle, &node, &data);
		}
	}
	else
	{
		type = 5u;
		x86_call(vcObjectCreate_entry, 0x0003A8F8u, 1, type);
		eax = g_eax;
		ignored = g_edx;
		name = data;
		type = 4u;
		SplineNode_spline_object(node) = eax;
		eax = x86_call(vcObjectGet_entry, 0x0003A906u, 2, type, name);
		SplineNode_spline(node) = eax;
		if (eax == 0u)
			return;
		spline = eax;
		handle_2 = SplineNode_spline_object(node);
		SplineObjectSetSpline(handle_2, spline);
		handle_2 = SplineNode_spline(node);
		x86_call(vcObjectRelease_entry, 0x0003A930u, 1, handle_2);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
	}
	eax = MEM32(node + 0xD0u);
	if (eax != 0u && EditorModeOn != 0u)
	{
		clear = 4u;
		set = 0u;
		handle_2 = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x0003A9BAu, 3, handle_2, set, clear);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
	}
	eax = MEM32(node + 0x40u) | 0x142u;
	MEM32(node + 0xC8u) = 1u;
	MEM32(node + 0x40u) = eax;
	MEM32(saved_entry + 8u) = 0x3A2F0u;
}

/* Called from SplineNode_StateMachine, it sends a message to the node's children with
   GameObjectSendMessageToChildren, takes the scene object's bounds with vcSceneObjectGetBounds and draws
   the spline's indexed line list with IndexedLineListDrawTransformed, then sets the spline data's
   +0xC0/+0xC4/+0xC8 to 0, 0, 1. */
void SplineNodeStateMachineDrawSpline(uint32_t node, uint32_t data, uint32_t handle)
{
	uint32_t corners = 0, data_2 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, rotation = 0, translation = 0;

	ecx = vcObjectCacheHandle;
	edi = node;
	eax = SplineNode_spline_object(edi);
	g_esp = g_esp - 0x18u;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = SplineNode_spline(edi);
	if (eax != ecx && eax != 0u && (eax & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = eax;
		vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	}
	data_2 = data;
	GameObjectSendMessageToChildren(handle, data_2, &ignored, &ignored_2);
	corners = g_esp;
	handle_2 = SplineNode_spline_object(edi);
	x86_call(vcSceneObjectGetBounds_entry, 0x0003AA92u, 2, handle_2, corners);
	translation = edi + 0x7Cu;
	rotation = edi + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	MEM32(esi + 0xC0u) = 0u;
	MEM32(esi + 0xC4u) = 0u;
	MEM32(esi + 0xC8u) = 0x3F800000u;
	g_esp = g_esp + 0x18u;
}

/* The SplineNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SplineNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, node_2 = 0, node_handle = 0, position = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	ecx = entry;
	eax = message;
	ebx = GameObjectEntry_handle(ecx);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax != 0x2AF9u)
			{
				if (eax == 0x2AFAu)
				{
					data_4 = data;
					node_handle = ebx;
					NodeSetOrToggleState(node_handle, data_4, &ignored, &ignored_2, &ignored_3);
					eax = 1u;
					return eax;
				}
				if (eax == 0x2AFBu)
				{
					MEM32(data) = SplineNode_spline(object);
					eax = 1u;
					return eax;
				}
				if (eax == 0xF006u)
				{
					MEM32(data) = SplineNode_spline_object(object);
					eax = 1u;
					return eax;
				}
				if (eax != 0xFFFAu)
				{
					eax = 0u;
					return eax;
				}
				node_handle = ebx;
				NodeDestroySubtree(node_handle, &ignored, &ignored_3);
				esi = saved_object;
				handle = SplineNode_spline_object(esi);
				x86_call(vcObjectRelease_entry, 0x0003AC09u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				handle = SplineNode_spline(esi);
				x86_call(vcObjectRelease_entry, 0x0003AC15u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				SplineNode_spline_object(esi) = 0u;
				SplineNode_spline(esi) = 0u;
				eax = 1u;
				return eax;
			}
			eax = object;
			position = eax + 0x7Cu;
			matrix = eax + 0x88u;
			handle = SplineNode_spline_object(eax);
			SceneObjectSetTransform(handle, matrix, position);
			eax = 1u;
			return eax;
		}
		node = object;
		handle_2 = ebx;
		data_2 = data;
		SplineNodeStateMachineDrawSpline(node, data_2, handle_2);
		eax = 1u;
		return eax;
	}
	node_2 = object;
	data_3 = data;
	entry = ecx;
	SplineNodeSpawn(ebx, ebp, node_2, data_3, entry);
	eax = 1u;
	return eax;
}

/* Reads an object of the SplineNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SplineNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t ecx_2 = 0;
	uint32_t arg1 = 0, arg2 = 0, clear = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, name = 0, node_handle = 0, object_handle = 0, set = 0, to = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, saved_version = 0;

	saved_version = version;
	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	stack = ebx;
	stack_18 = ebp;
	to = esi_2 + 0xD8u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003AC98u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xDCu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACA5u, 2, file, to);
	ignored_2 = g_edx;
	ebx_2 = esi_2 + 0xE0u;
	to = ebx_2;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACB2u, 2, file, to);
	ignored_2 = g_edx;
	ebp_2 = esi_2 + 0xE4u;
	to = ebp_2;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACBFu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xE8u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACCCu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xECu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACD9u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xF0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACE6u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xF4u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0003ACF3u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)saved_version < 2)
	{
		edx = MEM32(ebp_2) * 5u;
		MEM32(ebx_2) = (MEM32(ebx_2) * 5u) << 1;
		ecx = (MEM32(esi_2 + 0xECu) * 5u) << 1;
		MEM32(ebp_2) = edx << 1;
		MEM32(esi_2 + 0xECu) = ecx;
	}
	file = edi;
	eax = x86_call(vcObjectLoad_entry, 0x0003AD2Au, 1, file);
	file = edi;
	MEM32(esi_2 + 0xD0u) = eax;
	eax = x86_call(vcObjectLoad_entry, 0x0003AD36u, 1, file);
	handle = MEM32(esi_2 + 0xD0u);
	MEM32(esi_2 + 0xD4u) = eax;
	eax = x86_call(vcObjectGetName_entry, 0x0003AD48u, 1, handle);
	ebp_2 = stack_18;
	edx = eax + 1u;
	ebx_2 = stack;
	do
	{
		ecx_2 = MEM8(eax);
		eax++;
	} while (ecx_2 != 0u);
	edi = saved_eax;
	if (eax == edx)
	{
		stack = edi & 0x7FFu;
		handle = MEM32(esi_2 + 0xD4u);
		eax = x86_call(vcObjectGetName_entry, 0x0003AD77u, 1, handle);
		arg1 = eax;
		format = SplineNodeObjectNameFormat_VA;
		arg2 = stack;
		eax = x86_call(vcFormat_entry, 0x0003AD85u, 3, format, arg1, arg2);
		name = eax;
		handle = MEM32(esi_2 + 0xD0u);
		x86_call(vcObjectSetName_entry, 0x0003AD92u, 2, handle, name);
	}
	eax = MEM32(esi_2 + 0xD0u);
	if (eax == 0u || EditorModeOn == 0u)
	{
		stack = 0u;
		stack_18 = 4u;
	}
	else
	{
		stack = 4u;
		stack_18 = 0u;
	}
	handle = eax;
	set = stack_18;
	clear = stack;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0003ADB9u, 3, handle, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if ((int32_t)saved_version < 1)
	{
		object_handle = edi;
		GameObjectDestroyChildren(object_handle);
	}
	node_handle = edi;
	edx = esi_2;
	SplineNodeCreateObjects(edx, ebx_2, ebp_2, node_handle, &esi_2, &edi);
	eax = edi;
	return eax;
}

/* Registers the SplineNode type (Node 9), its control points with their handles in and out: fills its
   GameObjectType and stores it in its family. */
void SplineNode_Register(uint32_t family)
{
	GameObjectType_size(SplineNodeType_VA) = 0xF8u;
	GameObjectType_startup(SplineNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(SplineNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(SplineNodeType_VA) = 0x3AAE0u;
	GameObjectType_load(SplineNodeType_VA) = 0x3AC40u;
	GameObjectType_collect(SplineNodeType_VA) = 0x3A350u;
	GameObjectType_version(SplineNodeType_VA) = 2u;
	GameObjectType_flags(SplineNodeType_VA) = 0u;
	GameObjectFamily_types(family)[9] = SplineNodeType_VA;
}

/* Places the entity along its spline at the distance given by the caller, using
   SplineObjectEvaluatePoint/SplineGetDirection and LevelTerrainGetHeight, then offsets it by the other
   object's 0xAC/0xB0/0xB4 (masked off by bits 0x10/0x20/0x40 of its 0x40 flags) and calls
   GameObjectSetPlacement. */
uint32_t NodePathFollowUpdatePosition(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	uint32_t angle_delta = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, parameter = 0, pitch = 0, placed_handle = 0, point = 0, position = 0, position_2 = 0, roll = 0, to_world = 0;
	uint32_t stack = 0, stack_74 = 0, stack_78 = 0, saved_fraction = 0, saved_parent_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	saved_parent_handle = parent_handle;
	saved_fraction = fraction;
	eax = GameObjectLastHandle;
	esi = path_handle;
	if (esi != eax)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	ebx = saved_parent_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x6Cu;
		return eax;
	}
	to_world = 1u;
	parameter = float_to_bits((float)x87_round((double)(int32_t)saved_fraction * 0.0001f));
	position_2 = g_esp + 0x3Cu;
	handle = MEM32(edi + 0xD0u);
	SplineObjectEvaluatePoint(handle, position_2, parameter, to_world, &ebx, &esi, &edi);
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u && (MEM32(eax + 0xF4u) & 2u) != 0u)
	{
		point = g_esp + 0x3Cu;
		LevelTerrainGetHeight(point, &ignored_3, &ebx, &ebp, &esi, &f0);
		if (f0 != -1.0)
			MEMF(g_esp + 0x40u) = (float)f0;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u && (MEM32(eax + 0xF4u) & 1u) != 0u)
	{
		ecx = saved_fraction;
		eax = MEM32(edi + 0xD8u) + ecx;
		stack_78 = eax;
		if ((int32_t)eax > 0x2710)
		{
			eax = ecx;
			stack_78 = eax;
		}
		if ((int32_t)eax < 0)
			stack_78 = ecx;
		parameter = float_to_bits((float)x87_round((double)(int32_t)stack_78 * 0.0001f));
		direction = g_esp + 0xCu;
		handle = MEM32(edi + 0xD0u);
		ebp = SplineGetDirection(ebx, ebp, esi, handle, direction, parameter);
		eax = MEM32(edi + 0xF0u);
		MEM32(g_esp + 0x24u) = 0u;
		MEM32(g_esp + 0x28u) = 0x3F800000u;
		MEM32(g_esp + 0x2Cu) = 0u;
		if (eax == 0xFFFFFFFFu)
		{
			stack = g_esp + 0xCu;
			stack_74 = g_esp + 0xCu;
			ebx = stack;
			eax = stack_74;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF800000u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF800000u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF800000u));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
		}
		stack_74 = g_esp + 0x24u;
		stack_78 = g_esp + 0xCu;
		stack = g_esp + 0x18u;
		ebx = stack_78;
		ecx = stack_74;
		eax = stack;
		f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0_2;
		stack_74 = g_esp + 0xCu;
		stack_78 = g_esp + 0x18u;
		stack = g_esp + 0x30u;
		ebx = stack_78;
		ecx = stack_74;
		eax = stack;
		f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0_2;
		edx = MEM32(g_esp + 0x30u);
		eax = MEM32(g_esp + 0xCu);
		MEM32(g_esp + 0x48u) = MEM32(g_esp + 0x18u);
		ecx = MEM32(g_esp + 0x1Cu);
		MEM32(g_esp + 0x4Cu) = edx;
		edx = MEM32(g_esp + 0x34u);
		MEM32(g_esp + 0x54u) = ecx;
		ecx = MEM32(g_esp + 0x20u);
		MEM32(g_esp + 0x50u) = eax;
		eax = MEM32(g_esp + 0x10u);
		MEM32(g_esp + 0x58u) = edx;
		edx = MEM32(g_esp + 0x38u);
		MEM32(g_esp + 0x60u) = ecx;
		MEM32(g_esp + 0x5Cu) = eax;
		eax = MEM32(g_esp + 0x14u);
		roll = g_esp + 8u;
		MEM32(g_esp + 0x64u) = edx;
		MEM32(g_esp + 0x68u) = eax;
		pitch = g_esp + 4u;
		heading = g_esp;
		matrix = g_esp + 0x48u;
		MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
		ebx = saved_parent_handle;
	}
	MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(ebp + 0xACu));
	if ((MEM8(edi + 0x40u) & 0x10u) != 0u)
		MEM32(g_esp) = 0u;
	MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(ebp + 0xB0u));
	if ((MEM8(edi + 0x40u) & 0x20u) != 0u)
		MEM32(g_esp + 4u) = 0u;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(ebp + 0xB4u));
	if ((MEM8(edi + 0x40u) & 0x40u) != 0u)
		MEM32(g_esp + 8u) = 0u;
	position = g_esp + 0x3Cu;
	angle_delta = g_esp;
	placed_handle = ebx;
	eax = GameObjectSetPlacement(placed_handle, angle_delta, position);
	g_esp = g_esp + 0x6Cu;
	return eax;
}

/* Advances the object's wrapped value at offset 0xF0 by the value at 0xE0 and wraps it into [0,1)
   (probably a phase or animation cycle) when offset 0xC8 is 1, returning the comparison status of the
   wrapped value. */
uint32_t ObjectAdvanceWrappedValue(uint32_t eax, uint32_t object)
{
	uint32_t ecx = 0;
	double f0 = 0, t1 = 0;

	ecx = object;
	if ((uint32_t)Node_state(ecx) != 1u)
		return eax;
	f0 = x87_round((double)PathNode_speed(ecx) + (double)PathNode_fraction(ecx));
	PathNode_fraction(ecx) = (float)f0;
	if (f0 > 1.0)
		PathNode_fraction(ecx) = (float)x87_round(f0 - 1.0);
	f0 = (double)PathNode_fraction(ecx);
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 < t1)
		PathNode_fraction(ecx) = (float)x87_round((double)PathNode_fraction(ecx) + 1.0);
	return eax;
}

/* Converts a game object handle to its object and returns a pointer to its path data (point count at
   +0xD0, point array pointer at +0xD8), or 0 if the handle resolves to nothing. */
uint32_t NodeGetOwnPart(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax += 0xD0u;
	return eax;
}

/* Resolves the GameObject for a handle with GameObjectFromHandle and copies its field 0xE4 into field
   0xF0; called by CinemaNodeEnd for each node, so it probably saves the node's previous value before the
   node is updated. */
void NodeFamilySavePreviousTransform(uint32_t node_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		PathNode_fraction_BITS(eax) = PathNode_start_fraction_BITS(eax);
		return;
	}
	eax = GameObjectLastObject;
	PathNode_fraction_BITS(eax) = PathNode_start_fraction_BITS(eax);
}

/* Formats a message with vcFormat from one of three format strings (0x18FEB0, 0x18FE9C, 0x18FE80)
   selected by index (<9, <0x63, else) using index+1 and handle, then passes the result with edx to
   GameObjectSetString; returns edx unchanged when handle is null, index is negative, or MEM32(0x1BC474)
   is zero. */
uint32_t PathNodeFormatMessage(uint32_t edx, uint32_t handle, uint32_t index)
{
	uint32_t arg1 = 0, eax = 0, esi = 0, format = 0, object_handle = 0, text = 0;

	esi = handle;
	if (esi == 0u)
		return edx;
	eax = index;
	if ((int32_t)eax < 0 || EditorModeOn == 0u)
		return edx;
	if ((int32_t)eax >= 9)
	{
		if ((int32_t)eax >= 0x63)
		{
			arg1 = eax + 1u;
			format = PathNodeControlPointFormat_VA;
			g_edx = edx;
			x86_call(vcFormat_entry, 0x0003B7F1u, 2, format, arg1);
			eax = g_eax;
			edx = g_edx;
			text = eax;
			object_handle = esi;
			edx = GameObjectSetString(edx, object_handle, text);
			return edx;
		}
		arg1 = eax + 1u;
		format = PathNodeControlPoint0Format_VA;
		g_edx = edx;
		x86_call(vcFormat_entry, 0x0003B7D9u, 2, format, arg1);
		eax = g_eax;
		edx = g_edx;
		text = eax;
		object_handle = esi;
		edx = GameObjectSetString(edx, object_handle, text);
		return edx;
	}
	arg1 = eax + 1u;
	format = PathNodeControlPoint00Format_VA;
	g_edx = edx;
	x86_call(vcFormat_entry, 0x0003B7BCu, 2, format, arg1);
	eax = g_eax;
	edx = g_edx;
	text = eax;
	object_handle = esi;
	edx = GameObjectSetString(edx, object_handle, text);
	return edx;
}

/* Not a function: the return of PathNodeFormatMessage, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
void PathNodeFormatMessageReturn(void)
{
}

/* Converts the game object handle to its object, sums the distances between consecutive path points
   (count at 0xD0, points at 0xD8) and writes into arg0 the point lying at fraction arg1 of the total
   path length, interpolating inside the segment it falls in. */
void GameObjectGetPathPointAtFraction(uint32_t eax, uint32_t position, uint32_t fraction, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = position;
	MEM32(g_esp + 8u) = fraction;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x20u;
	if (eax != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		edx = eax_2;
	}
	else
		edx = GameObjectLastObject;
	if (edx == 0u)
	{
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_ebx = ebx;
		*p_ebp = ebp_2;
		*p_esi = esi;
		*p_edi = edi;
		return;
	}
	eax_2 = MEM32(edx + 0xD0u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM32(ebp_2 - 4u) = 0u;
	if ((int32_t)(eax_2 - 1u) > 0)
	{
		edi_2 = 0u;
		do
		{
			eax_2 = MEM32(edx + 0xD8u) + edi_2;
			MEM32(ebp_2 - 8u) = eax_2 + 0x20u;
			MEM32(ebp_2 - 0xCu) = eax_2;
			ebx_2 = MEM32(ebp_2 - 0xCu);
			ecx = MEM32(ebp_2 - 8u);
			f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(ebp_2 - 0x10u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
			esi_2++;
			edi_2 += 0x20u;
			eax_2 = MEM32(edx + 0xD0u) - 1u;
			MEMF(ebp_2 - 4u) = (float)x87_round(FLOAT_AT(ebp_2 - 0x10u) + FLOAT_AT(ebp_2 - 4u));
		} while ((int32_t)esi_2 < (int32_t)eax_2);
	}
	esi_2 = 0u;
	ecx = MEM32(edx + 0xD0u) - 1u;
	MEMF(ebp_2 - 8u) = (float)x87_round(FLOAT_AT(ebp_2 - 4u) * FLOAT_AT(ebp_2 + 0xCu));
	MEM32(ebp_2 - 4u) = 0u;
	if ((int32_t)ecx <= 0)
	{
		edi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_ebx = ebx;
		*p_ebp = ebp_2;
		*p_esi = esi;
		*p_edi = edi;
		return;
	}
	edi_2 = 0u;
	for (;;)
	{
		eax_2 = MEM32(edx + 0xD8u) + edi_2;
		MEM32(ebp_2 - 0x10u) = eax_2 + 0x20u;
		MEM32(ebp_2 - 0xCu) = eax_2;
		ebx_2 = MEM32(ebp_2 - 0xCu);
		ecx = MEM32(ebp_2 - 0x10u);
		f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(ebp_2 - 0x14u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		f0 = x87_round(FLOAT_AT(ebp_2 - 0x14u) + FLOAT_AT(ebp_2 - 4u));
		if (!(f0 > FLOAT_AT(ebp_2 - 8u)))
		{
			eax_2 = MEM32(edx + 0xD0u);
			MEMF(ebp_2 - 4u) = (float)f0;
			esi_2++;
			edi_2 += 0x20u;
			if ((int32_t)(eax_2 - 1u) <= (int32_t)esi_2)
				break;
			continue;
		}
		esi_2 = esi_2 << 5;
		eax_2 = MEM32(edx + 0xD8u) + esi_2;
		MEM32(ebp_2 - 0x10u) = eax_2;
		MEM32(ebp_2 - 0xCu) = eax_2 + 0x20u;
		MEM32(ebp_2 - 0x14u) = ebp_2 - 0x20u;
		ebx_2 = MEM32(ebp_2 - 0xCu);
		ecx = MEM32(ebp_2 - 0x10u);
		eax_2 = MEM32(ebp_2 - 0x14u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		MEM32(ebp_2 - 0x14u) = ebp_2 - 0x20u;
		ebx_2 = MEM32(ebp_2 - 0x14u);
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
		f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
		if (!(0.0f >= f0))
		{
			f0 = x87_round(sqrt(f0));
			f1 = x87_round(1.0 / f0);
			f3 = f1;
			t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
			t4 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
			t5 = x87_round(f3 * FLOAT_AT(ebx_2));
			MEMF(ebx_2 + 8u) = (float)t3;
			MEMF(ebx_2 + 4u) = (float)t4;
			MEMF(ebx_2) = (float)t5;
			MEMF(ebp_2 - 0x10u) = (float)f0;
		}
		else
			MEMF(ebp_2 - 0x10u) = (float)f0;
		ecx = MEM32(edx + 0xD8u) + esi_2;
		MEMF(ebp_2 - 0x14u) = (float)x87_round(FLOAT_AT(ebp_2 - 8u) - FLOAT_AT(ebp_2 - 4u));
		MEM32(ebp_2 - 0xCu) = ebp_2 - 0x20u;
		MEM32(ebp_2 - 0x10u) = ecx;
		ebx_2 = MEM32(ebp_2 - 0xCu);
		ecx = MEM32(ebp_2 - 0x10u);
		eax_2 = MEM32(ebp_2 + 8u);
		t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x14u));
		t7 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x14u)) + FLOAT_AT(ecx));
		t8 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x14u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax_2 + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)t7;
		MEMF(eax_2 + 4u) = (float)t8;
		edi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_ebx = ebx;
		*p_ebp = ebp_2;
		*p_esi = esi;
		*p_edi = edi;
		return;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Resolves the GameObject handle with GameObjectFromHandle and, over the 0x20-byte entries of the list
   at offset 0xD8, sums the distances between consecutive entries, multiplies the total by the float
   arg1, and at the segment where the running distance passes that value writes the normalized direction
   between the two entries into arg0. */
void PathGetDirectionAtDistance(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t direction, uint32_t fraction, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = direction;
	MEM32(g_esp + 8u) = fraction;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x10u;
	if (eax != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		edx = eax_2;
	}
	else
		edx = GameObjectLastObject;
	eax_2 = MEM32(edx + 0xD0u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM32(ebp_2 - 4u) = 0u;
	if ((int32_t)(eax_2 - 1u) > 0)
	{
		edi_2 = 0u;
		do
		{
			eax_2 = MEM32(edx + 0xD8u) + edi_2;
			MEM32(ebp_2 - 8u) = eax_2 + 0x20u;
			MEM32(ebp_2 - 0xCu) = eax_2;
			ebx_2 = MEM32(ebp_2 - 0xCu);
			ecx = MEM32(ebp_2 - 8u);
			f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(ebp_2 - 0x10u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
			esi_2++;
			edi_2 += 0x20u;
			eax_2 = MEM32(edx + 0xD0u) - 1u;
			MEMF(ebp_2 - 4u) = (float)x87_round(FLOAT_AT(ebp_2 - 0x10u) + FLOAT_AT(ebp_2 - 4u));
		} while ((int32_t)esi_2 < (int32_t)eax_2);
	}
	esi_2 = 0u;
	ecx = MEM32(edx + 0xD0u) - 1u;
	MEMF(ebp_2 - 8u) = (float)x87_round(FLOAT_AT(ebp_2 - 4u) * FLOAT_AT(ebp_2 + 0xCu));
	MEM32(ebp_2 - 4u) = 0u;
	if ((int32_t)ecx <= 0)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	edi_2 = 0u;
	for (;;)
	{
		eax_2 = MEM32(edx + 0xD8u) + edi_2;
		MEM32(ebp_2 + 0xCu) = eax_2 + 0x20u;
		MEM32(ebp_2 - 0x10u) = eax_2;
		ebx_2 = MEM32(ebp_2 - 0x10u);
		ecx = MEM32(ebp_2 + 0xCu);
		f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(ebp_2 - 0xCu) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		f0 = x87_round(FLOAT_AT(ebp_2 - 0xCu) + FLOAT_AT(ebp_2 - 4u));
		if (!(f0 > FLOAT_AT(ebp_2 - 8u)))
		{
			eax_2 = MEM32(edx + 0xD0u);
			MEMF(ebp_2 - 4u) = (float)f0;
			esi_2++;
			edi_2 += 0x20u;
			if ((int32_t)(eax_2 - 1u) <= (int32_t)esi_2)
				break;
			continue;
		}
		eax_2 = (esi_2 << 5) + MEM32(edx + 0xD8u);
		MEM32(ebp_2 + 0xCu) = eax_2;
		MEM32(ebp_2 - 0x10u) = eax_2 + 0x20u;
		ebx_2 = MEM32(ebp_2 - 0x10u);
		ecx = MEM32(ebp_2 + 0xCu);
		eax_2 = MEM32(ebp_2 + 8u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		ebx_2 = MEM32(ebp_2 + 8u);
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
		f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
		if (!(0.0f >= f0))
		{
			f0 = x87_round(sqrt(f0));
			f1 = x87_round(1.0 / f0);
			f3 = f1;
			t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
			t4 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
			t5 = x87_round(f3 * FLOAT_AT(ebx_2));
			MEMF(ebx_2 + 8u) = (float)t3;
			MEMF(ebx_2 + 4u) = (float)t4;
			MEMF(ebx_2) = (float)t5;
			MEMF(ebp_2 + 0xCu) = (float)f0;
			edi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			g_esp = ebp_2;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
		MEMF(ebp_2 + 0xCu) = (float)f0;
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* When the global at 0x1BC474 is set, reads the point at index index of the path object's list (0xD8,
   stride 0x20), formats a name with vcFormat and crt_strncpy, creates a GameObject there with
   GameObjectCreate, and links it with GameObjectMoveTo and PathNodeFormatMessage. */
void PathNodeCreateObject(uint32_t handle, uint32_t node, uint32_t index, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, family = 0, ignored = 0, index_2 = 0, moved_handle = 0, object_handle = 0, path = 0, position = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = node;
	MEM32(g_esp + 0xCu) = index;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	edx = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 0x84u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (edx != 0u && EditorModeOn != 0u)
	{
		ebx_2 = MEM32(ebp_2 + 0x10u);
		x86_rep_stos32(g_esp + 0x10u, 0u, 0x20u);
		ecx = MEM32(edx + 0xD8u);
		MEM32(g_esp + 0x50u) = MEM32(ebp_2 + 8u);
		MEM32(g_esp + 0x60u) = 0x3F800000u;
		MEM32(g_esp + 0x64u) = 0u;
		MEM32(g_esp + 0x68u) = 0u;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x70u) = 0x3F800000u;
		MEM32(g_esp + 0x74u) = 0u;
		MEM32(g_esp + 0x78u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0u;
		MEM32(g_esp + 0x80u) = 0x3F800000u;
		esi_2 = ebx_2 << 5;
		eax = ecx + esi_2;
		MEM32(g_esp + 0x54u) = MEM32(ecx + esi_2);
		MEM32(g_esp + 0x58u) = MEM32(eax + 4u);
		edx = MEM32(eax + 8u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = PathNodeControlPointFormat_VA;
		MEM32(g_esp + 0x68u) = edx;
		eax = x86_call(vcFormat_entry, 0x0003BC8Cu, 0);
		g_esp = g_esp + 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		x86_call(crt_strncpy, 0x0003BC9Au, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		edx = g_esp + 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xAu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &edx);
		edi_2 = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object_handle = MEM32(g_esp);
		path = MEM32(g_esp + 4u);
		edx = GameObjectSetPathKind(edx, object_handle, path);
		g_esp = g_esp + 0x24u;
		if (edi_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0xCu) + 0xD8u) + esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			moved_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			edx = GameObjectMoveTo(edx, moved_handle, position);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			handle = MEM32(g_esp);
			index_2 = MEM32(g_esp + 4u);
			edx = PathNodeFormatMessage(edx, handle, index_2);
			g_esp = g_esp + 0x10u;
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	*p_edx = edx;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Checks a GameObject with GameObjectFindSelfOrOwnerOfType and PlayerStandInEntityNodeGetObject
   (accepting type bits 1 or 2), and when the object is valid or the global at 0x1BC474 is set, calls
   PathNodeCreateObject for every index below the count at 0xD0. */
void PathRefreshNodeObjects(uint32_t ebp, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_path_node)
{
	uint32_t path_node = *p_path_node;
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, index = 0, node = 0, node_handle = 0, object_handle = 0, type = 0;

	type = 1u;
	object_handle = *p_ebx;
	GameObjectFindSelfOrOwnerOfType(object_handle, type, &eax, p_ebx);
	esi = eax;
	if (esi != 0u)
	{
		node_handle = esi;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		eax = ((int32_t)eax >> 18) & 0x1Fu;
		if (eax != 2u && eax != 1u)
			esi = 0u;
	}
	eax = EditorModeOn;
	if (eax != 0u || esi != 0u)
	{
		eax = PathNode_point_count(path_node);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				index = esi;
				node = path_node;
				handle = *p_ebx;
				PathNodeCreateObject(handle, node, index, &ignored_2, p_ebx, &ebp, &esi, &path_node);
				eax = MEM32(path_node + 0xD0u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
	}
	*p_eax = eax;
	*p_path_node = path_node;
}

/* Sets the GameObject's flags and count, mallocs the 0x140-byte entry list at 0xD8 (capacity 0xA),
   stores the callback 0x3B5E0 into entry+8 and the default distance/limit fields, then calls
   PathRefreshNodeObjects to fill the nodes. */
uint32_t PathInitialize(uint32_t node, uint32_t handle, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, object_handle = 0, size = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebx = handle;
	template = data;
	object_handle = ebx;
	edi = node;
	edx = GameObjectCopyFromTemplate(object_handle, template);
	ebp = 1u;
	Node_flags(edi) |= 0x142u;
	Node_state(edi) = 1;
	MEM32(saved_entry + 8u) = 0x3B5E0u;
	eax = NodeStart_argument(data);
	if (eax == 0xFFFFFFFFu)
		return eax;
	size = 0x140u;
	PathNode_point_capacity(edi) = 0xA;
	g_edx = edx;
	x86_call(crt_malloc, 0x0003BD93u, 1, size);
	eax = g_eax;
	edx = g_edx;
	PathNode_points(edi) = eax;
	eax = 0u;
	PathNode_point_count(edi) = 0;
	PathNode_speed_BITS(edi) = 0x3BA3D70Au;
	MEM32(edi + 0xECu) = 0x41F00000u;
	PathNode_start_fraction_BITS(edi) = 0u;
	MEM32(edi + 0xDCu) = ebp;
	PathNode_fraction_BITS(edi) = 0u;
	MEM32(edi + 0xF4u) = ebp;
	MEM32(edi + 0xE8u) = 0u;
	PathNode_loaded_at(edi) = vcGameTime;
	MEM32(edi + 0x100u) = 0u;
	PathNode_width_BITS(edi) = 0x41200000u;
	MEM32(edi + 0x108u) = 0u;
	if (NodeStart_argument(data) != ebp)
	{
		PathNode_flags(edi) = eax;
		PathRefreshNodeObjects(ebp, &eax, &ebx, &edi);
		return eax;
	}
	PathNode_flags(edi) |= ebp;
	Node_position_BITS(edi)[0] = eax;
	Node_position_BITS(edi)[1] = eax;
	Node_position_BITS(edi)[2] = eax;
	MEM32(edi + 0x100u) = NodeStart_object(data);
	PathRefreshNodeObjects(ebp, &eax, &ebx, &edi);
	return eax;
}

/* Sends the incoming message to children with GameObjectSendMessageToChildren, then for each of the
   esi+0xD0 entries (0x20 bytes each at esi+0xD8) builds a basis with Vector3BuildBasis and transforms
   segment endpoints, calling LineVerticesDrawTransformed with the 0xFF00B400 mask. */
uint32_t PathNodeBuildSegments(uint32_t eax, uint32_t node, uint32_t draw_data)
{
	uint32_t bitangent = 0, data = 0, direction = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, line_color = 0, line_end = 0, line_start = 0, object_handle = 0, rotation = 0, tangent = 0, translation = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, stack_58 = 0, stack_5C = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0;

	data = draw_data;
	object_handle = eax;
	g_esp = g_esp - 0x3Cu;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0x3F800000u;
	MEM32(g_esp + 0x2Cu) = 0u;
	GameObjectSendMessageToChildren(object_handle, data, &eax_2, &ignored);
	eax_2 = (eax_2 & ~0xFFu) | MEM8(PathNode_flags_VA(node));
	if ((eax_2 & 1u) == 0u)
	{
		edi = 0u;
		stack_5C = float_to_bits((float)x87_round((double)PathNode_width(node) * 0.5));
		stack_58 = 0u;
		if ((int32_t)(PathNode_point_count(node) - 1u) <= 0)
		{
			g_esp = g_esp + 0x3Cu;
			return eax_2;
		}
		do
		{
			translation = 0u;
			rotation = 0u;
			eax_2 = PathNode_points(node) + edi;
			line_color = 0xFF00B400u;
			line_end = eax_2 + 0x20u;
			line_start = eax_2;
			LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_2, &ignored);
			if (x87_float(stack_5C) > 0.0f)
			{
				eax_2 = PathNode_points(node) + edi;
				stack_50 = eax_2 + 0x20u;
				stack_4C = eax_2;
				stack_54 = g_esp + 0x30u;
				ebx = stack_4C;
				ecx = stack_50;
				eax_2 = stack_54;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax_2 + 4u) = (float)f1;
				MEMF(eax_2 + 8u) = (float)t1;
				bitangent = g_esp + 0x18u;
				tangent = g_esp + 0x24u;
				direction = g_esp + 0x30u;
				Vector3BuildBasis(direction, tangent, bitangent);
				eax_2 = PathNode_points(node);
				ecx = MEM32(eax_2 + edi);
				eax_2 += edi;
				MEM32(g_esp + 0xCu) = ecx;
				MEM32(g_esp + 0x10u) = MEM32(eax_2 + 4u);
				MEM32(g_esp + 0x14u) = MEM32(eax_2 + 8u);
				stack_54 = g_esp + 0x18u;
				stack_50 = g_esp + 0xCu;
				stack_4C = g_esp + 0xCu;
				ebx = stack_54;
				ecx = stack_50;
				eax_2 = stack_4C;
				t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_5C));
				t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_5C)) + FLOAT_AT(ecx));
				t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_5C)) + FLOAT_AT(ecx + 4u));
				MEMF(eax_2 + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)t3;
				MEMF(eax_2 + 4u) = (float)t4;
				ecx = PathNode_points(node);
				eax_2 = ecx + edi;
				MEM32(g_esp) = MEM32(ecx + edi + 0x20u);
				MEM32(g_esp + 4u) = MEM32(eax_2 + 0x24u);
				MEM32(g_esp + 8u) = MEM32(eax_2 + 0x28u);
				stack_54 = g_esp + 0x18u;
				stack_50 = g_esp;
				stack_4C = g_esp;
				ebx = stack_54;
				ecx = stack_50;
				eax_2 = stack_4C;
				t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_5C));
				t6 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_5C)) + FLOAT_AT(ecx));
				t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_5C)) + FLOAT_AT(ecx + 4u));
				MEMF(eax_2 + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)t6;
				MEMF(eax_2 + 4u) = (float)t7;
				translation = 0u;
				rotation = 0u;
				line_color = 0xFF00B400u;
				line_end = g_esp;
				line_start = g_esp + 0xCu;
				LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_2, &ignored);
				eax_2 = PathNode_points(node);
				f0 = -x87_float(stack_5C);
				ecx = MEM32(eax_2 + edi);
				stack_44 = float_to_bits((float)f0);
				stack_4C = float_to_bits((float)f0);
				eax_2 += edi;
				MEM32(g_esp + 0xCu) = ecx;
				MEM32(g_esp + 0x10u) = MEM32(eax_2 + 4u);
				MEM32(g_esp + 0x14u) = MEM32(eax_2 + 8u);
				stack_48 = g_esp + 0x18u;
				stack_54 = g_esp + 0xCu;
				stack_50 = g_esp + 0xCu;
				ebx = stack_48;
				ecx = stack_54;
				eax_2 = stack_50;
				t8 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_4C));
				t9 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_4C)) + FLOAT_AT(ecx));
				t10 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_4C)) + FLOAT_AT(ecx + 4u));
				MEMF(eax_2 + 8u) = (float)x87_round(t8 + FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)t9;
				MEMF(eax_2 + 4u) = (float)t10;
				ecx = PathNode_points(node);
				eax_2 = ecx + edi;
				MEM32(g_esp) = MEM32(ecx + edi + 0x20u);
				MEM32(g_esp + 4u) = MEM32(eax_2 + 0x24u);
				MEM32(g_esp + 8u) = MEM32(eax_2 + 0x28u);
				stack = stack_44;
				stack_4C = g_esp + 0x18u;
				stack_48 = g_esp;
				stack_44 = g_esp;
				ebx = stack_4C;
				ecx = stack_48;
				eax_2 = stack_44;
				t11 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
				t12 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack)) + FLOAT_AT(ecx));
				t13 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack)) + FLOAT_AT(ecx + 4u));
				MEMF(eax_2 + 8u) = (float)x87_round(t11 + FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)t12;
				MEMF(eax_2 + 4u) = (float)t13;
				translation = 0u;
				rotation = 0u;
				line_color = 0xFF00B400u;
				line_end = g_esp;
				line_start = g_esp + 0xCu;
				LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_2, &ignored);
			}
			edi += 0x20u;
			eax_2 = stack_58 + 1u;
			stack_58 = eax_2;
		} while ((int32_t)eax_2 < (int32_t)(PathNode_point_count(node) - 1u));
	}
	g_esp = g_esp + 0x3Cu;
	return eax_2;
}

/* The PathNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PathNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, draw_data = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, ptr = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	esi = entry;
	edx = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax == 0x2AF9u)
			{
				eax = 1u;
				return eax;
			}
			if (eax == 0x2AFAu)
			{
				data_3 = data;
				node_handle = edx;
				NodeSetOrToggleState(node_handle, data_3, &ignored, &ignored_2, &ignored_3);
				eax = 1u;
				return eax;
			}
			if (eax != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			node_handle = edx;
			NodeDestroySubtree(node_handle, &ignored, &ignored_3);
			esi = saved_object;
			edx = PathNode_points(esi);
			ptr = edx;
			g_edx = edx;
			x86_call(crt_free, 0x0003C21Eu, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			PathNode_points(esi) = 0u;
			eax = 1u;
			return eax;
		}
		draw_data = data;
		node_2 = saved_object;
		eax = edx;
		PathNodeBuildSegments(eax, node_2, draw_data);
		eax = 1u;
		return eax;
	}
	node = object;
	entry = esi;
	data_2 = data;
	handle = edx;
	PathInitialize(node, handle, data_2, entry);
	eax = 1u;
	return eax;
}

/* Not a function: the end of PathNode_StateMachine's switch: a return. Nothing calls it. */
uint32_t PathNode_StateMachineTail(uint32_t eax)
{
	return eax;
}

/* Reads an object of the PathNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PathNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t family_version, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, load_type = 0, object_handle = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = file;
	MEM32(g_esp + 8u) = type;
	MEM32(g_esp + 0xCu) = family_version;
	MEM32(g_esp + 0x10u) = version;
	g_esp = g_esp - 8u;
	eax = MEM32(g_esp + 0x18u);
	ecx = MEM32(g_esp + 0x14u);
	edx = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	load_file = MEM32(g_esp);
	load_type = MEM32(g_esp + 4u);
	NodeLoad(load_file, load_type, &eax, &ebx, &ebp, &esi_2, &edi);
	g_esp = g_esp + 0x10u;
	MEM32(g_esp + 8u) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x14u;
		return eax;
	}
	t1 = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		edi_2 = GameObjectLastObject;
	ebp_2 = edi_2 + 0xD0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C298u, 0);
	ebx_2 = edi_2 + 0xD4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C2A5u, 0);
	edx = g_edx;
	eax = MEM32(edi_2 + 0xD8u);
	g_esp = g_esp + 0x10u;
	if (eax != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0003C2B8u, 0);
		edx = g_edx;
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(ebx_2) << 5;
	g_edx = edx;
	eax = x86_call(crt_malloc, 0x0003C2C6u, 0);
	MEM32(edi_2 + 0xD8u) = eax;
	ebx_2 = 0u;
	g_esp = g_esp + 4u;
	if ((int32_t)MEM32(ebp_2) > 0)
	{
		MEM32(g_esp + 0x10u) = ebx_2;
		do
		{
			ecx = MEM32(edi_2 + 0xD8u);
			eax = MEM32(g_esp + 0x10u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 1u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx + eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			file = MEM32(g_esp);
			buffer = MEM32(g_esp + 4u);
			count = MEM32(g_esp + 8u);
			FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
			eax = MEM32(ebp_2);
			ebx_2++;
			ecx = MEM32(g_esp + 0x1Cu) + 0x20u;
			g_esp = g_esp + 0xCu;
			MEM32(g_esp + 0x10u) = ecx;
		} while ((int32_t)ebx_2 < (int32_t)eax);
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xDCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C318u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xE8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C325u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xE0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C332u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xE4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C33Fu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xECu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C34Cu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xF0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C359u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xF4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0003C366u, 0);
	ebx_2 = MEM32(g_esp + 0x60u);
	g_esp = g_esp + 0x38u;
	if ((int32_t)ebx_2 > 1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0xFCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0003C37Fu, 0);
		g_esp = g_esp + 8u;
	}
	if ((int32_t)ebx_2 <= 2)
		MEM32(edi_2 + 0x100u) = 0x96u;
	else
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x100u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0003C394u, 0);
		g_esp = g_esp + 8u;
	}
	if ((int32_t)ebx_2 <= 3)
	{
		eax = MEM32(ebp_2);
		ecx = 0u;
		MEM32(edi_2 + 0x104u) = 0x42C80000u;
		if ((int32_t)eax <= 0)
		{
			if ((int32_t)ebx_2 < 1)
			{
				ecx = MEM32(g_esp + 0x14u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				object_handle = MEM32(g_esp);
				GameObjectDestroyChildren(object_handle);
				g_esp = g_esp + 4u;
			}
			ebx_2 = MEM32(g_esp + 0x14u);
			PathRefreshNodeObjects(ebp_2, &ignored_3, &ebx_2, &edi_2);
			MEM32(edi_2 + 0xF8u) = vcGameTime;
			eax = ebx_2;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			g_esp = g_esp + 0x14u;
			return eax;
		}
		eax = 0u;
		edx = 0x3F800000u;
		do
		{
			MEM32(eax + MEM32(edi_2 + 0xD8u) + 0xCu) = edx;
			MEM32(eax + MEM32(edi_2 + 0xD8u) + 0x10u) = edx;
			eax += 0x20u;
			ecx++;
		} while ((int32_t)ecx < (int32_t)MEM32(ebp_2));
	}
	else
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x104u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0003C3B9u, 0);
		eax = MEM32(ebp_2);
		ebx_2 = 0u;
		g_esp = g_esp + 8u;
		MEM32(g_esp + 0x10u) = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2 + MEM32(edi_2 + 0xD8u) + 0xCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(vcFileReadU32_entry, 0x0003C3E1u, 0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2 + MEM32(edi_2 + 0xD8u) + 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(vcFileReadU32_entry, 0x0003C3F2u, 0);
				ecx = MEM32(ebp_2);
				eax = MEM32(g_esp + 0x20u) + 1u;
				ebx_2 += 0x20u;
				g_esp = g_esp + 0x10u;
				MEM32(g_esp + 0x10u) = eax;
			} while ((int32_t)eax < (int32_t)ecx);
		}
		ebx_2 = MEM32(g_esp + 0x28u);
	}
	if ((int32_t)ebx_2 < 1)
	{
		ecx = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		object_handle = MEM32(g_esp);
		GameObjectDestroyChildren(object_handle);
		g_esp = g_esp + 4u;
	}
	ebx_2 = MEM32(g_esp + 0x14u);
	PathRefreshNodeObjects(ebp_2, &ignored_3, &ebx_2, &edi_2);
	MEM32(edi_2 + 0xF8u) = vcGameTime;
	eax = ebx_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Registers the PathNode type (Node 14), the levels' "new grid", "new waypath", "reentry pod path",
   "exit path": fills its GameObjectType and stores it in its family. */
uint32_t PathNode_Register(uint32_t family)
{
	uint32_t eax = 0;

	eax = family;
	GameObjectType_size(PathNodeType_VA) = 0x10Cu;
	GameObjectType_startup(PathNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(PathNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(PathNodeType_VA) = 0x3C160u;
	GameObjectType_load(PathNodeType_VA) = 0x3C240u;
	GameObjectType_collect(PathNodeType_VA) = 0x385E0u;
	GameObjectType_version(PathNodeType_VA) = 4u;
	GameObjectType_flags(PathNodeType_VA) = 0u;
	GameObjectFamily_types(eax)[14] = PathNodeType_VA;
	return eax;
}

/* PathNodeRegisterTail fills the global NodeFamily class descriptor's function pointers and count at
   0x1EB00C..0x1EB028 (without the size) and stores it in eax+0x48. */
void PathNodeRegisterTail(uint32_t family)
{
	GameObjectType_startup(PathNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(PathNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(PathNodeType_VA) = 0x3C160u;
	GameObjectType_load(PathNodeType_VA) = 0x3C240u;
	GameObjectType_collect(PathNodeType_VA) = 0x385E0u;
	GameObjectType_version(PathNodeType_VA) = 4u;
	GameObjectType_flags(PathNodeType_VA) = 0u;
	GameObjectFamily_types(family)[14] = PathNodeType_VA;
}

/* Appends a point (three floats and two 1.0f) to a PathNode's 32-byte point array, growing the array by
   five when full (at most 999 points), and rebuilds the node's objects with PathNodeCreateObject. */
void PathNodeAddPoint(uint32_t node_handle, uint32_t position, uint32_t *p_edx, uint32_t *p_ebp)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, index = 0, node = 0, ptr = 0, size = 0;
	uint32_t saved_ebp = 0, saved_position = 0, saved_node_handle = 0;

	saved_node_handle = node_handle;
	saved_position = position;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, p_edx);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	ecx = PathNode_point_count(ebx);
	if ((int32_t)ecx >= 0x3E7)
	{
		return;
	}
	eax = PathNode_point_capacity(ebx);
	if ((int32_t)eax <= (int32_t)ecx)
	{
		saved_ebp = *p_ebp;
		size = (eax + 5u) << 5;
		g_edx = *p_edx;
		x86_call(crt_malloc, 0x0003C53Cu, 1, size);
		eax = g_eax;
		*p_edx = g_edx;
		esi = PathNode_points(ebx);
		ecx = (uint32_t)PathNode_point_capacity(ebx) << 5;
		ebp = eax;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		edi = ebp;
		x86_rep_movs32(edi, esi, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
		ptr = PathNode_points(ebx);
		g_edx = *p_edx;
		x86_call(crt_free, 0x0003C569u, 1, ptr);
		ignored_2 = g_eax;
		ignored = g_ecx;
		*p_edx = g_edx;
		eax = PathNode_point_capacity(ebx);
		esi = saved_node_handle;
		PathNode_points(ebx) = ebp;
		PathNode_point_capacity(ebx) = eax + 5u;
		*p_ebp = saved_ebp;
	}
	eax = saved_position;
	MEM32(((uint32_t)PathNode_point_count(ebx) << 5) + PathNode_points(ebx)) = Vector3_x_BITS(eax);
	edi = Vector3_y_BITS(eax);
	MEM32(((uint32_t)PathNode_point_count(ebx) << 5) + PathNode_points(ebx) + 4u) = edi;
	MEM32(((uint32_t)PathNode_point_count(ebx) << 5) + PathNode_points(ebx) + 8u) = Vector3_z_BITS(eax);
	MEM32(((uint32_t)PathNode_point_count(ebx) << 5) + PathNode_points(ebx) + 0xCu) = 0x3F800000u;
	MEM32(((uint32_t)PathNode_point_count(ebx) << 5) + PathNode_points(ebx) + 0x10u) = 0x3F800000u;
	index = PathNode_point_count(ebx);
	node = ebx;
	handle = esi;
	PathNodeCreateObject(handle, node, index, p_edx, &ebx, p_ebp, &esi, &edi);
	MEM32(ebx + 0xD0u) = MEM32(ebx + 0xD0u) + 1u;
}

/* Computes the entity's path-follow transform: resolves both handles with GameObjectFromHandle, gets the
   point at the current fraction with GameObjectGetPathPointAtFraction, optionally samples
   LevelTerrainGetHeight and builds the frame with PathGetDirectionAtDistance and
   MatrixGetHeadingPitchRoll, subtracts the entity's own position and passes the result to
   GameObjectSetPlacement, writing the transform back through the caller's pointer. */
uint32_t NodePathComputeTransform(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	uint32_t angle_delta = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, fraction_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, pitch = 0, placed_handle = 0, point = 0, position = 0, position_2 = 0, roll = 0;
	uint32_t saved_fraction = 0, saved_parent_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x84u;
	saved_parent_handle = parent_handle;
	saved_fraction = fraction;
	ebp = path_handle;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_parent_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = 0u;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x84u;
		return eax;
	}
	if (MEM32(esi + 0xC8u) == 2u)
	{
		eax = EditorModeOn;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x84u;
			return eax;
		}
	}
	ebx = saved_fraction;
	fraction_2 = ebx;
	position = g_esp + 0x3Cu;
	eax = ebp;
	GameObjectGetPathPointAtFraction(eax, position, fraction_2, &ebx, &ebp, &esi, &edi);
	if (MEM32(esi + 0xE8u) != 0u)
	{
		point = g_esp + 0x3Cu;
		LevelTerrainGetHeight(point, &ignored_3, &ebx, &ebp, &esi, &f0);
		if (f0 != -1.0)
			MEMF(g_esp + 0x40u) = (float)f0;
	}
	if (MEM32(esi + 0xDCu) == 0u)
	{
		position_2 = g_esp + 0x3Cu;
		MEMF(g_esp + 0x48u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(edi + 0xACu));
		angle_delta = g_esp + 0x48u;
		placed_handle = saved_parent_handle;
		MEMF(g_esp + 0x4Cu) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(edi + 0xB0u));
		MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(edi + 0xB4u));
		eax = GameObjectSetPlacement(placed_handle, angle_delta, position_2);
		g_esp = g_esp + 0x84u;
		return eax;
	}
	fraction_2 = ebx;
	direction = g_esp + 0x18u;
	eax = ebp;
	PathGetDirectionAtDistance(eax, ebx, ebp, direction, fraction_2, &esi, &edi);
	eax = MEM32(esi + 0xF4u);
	MEM32(g_esp + 0x54u) = 0u;
	MEM32(g_esp + 0x58u) = 0x3F800000u;
	MEM32(g_esp + 0x5Cu) = 0u;
	if (eax == 0xFFFFFFFFu)
	{
		MEM32(g_esp + 0xCu) = 0xBF800000u;
		MEM32(g_esp + 0x14u) = g_esp + 0x18u;
		MEM32(g_esp + 0x10u) = g_esp + 0x18u;
		ebx = MEM32(g_esp + 0x14u);
		eax = MEM32(g_esp + 0x10u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0xCu));
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0xCu));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0xCu));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
	}
	MEM32(g_esp + 0x10u) = g_esp + 0x54u;
	MEM32(g_esp + 0xCu) = g_esp + 0x18u;
	MEM32(g_esp + 0x14u) = g_esp + 0x24u;
	ebx = MEM32(g_esp + 0xCu);
	ecx = MEM32(g_esp + 0x10u);
	eax = MEM32(g_esp + 0x14u);
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	MEM32(g_esp + 0x10u) = g_esp + 0x18u;
	MEM32(g_esp + 0xCu) = g_esp + 0x24u;
	MEM32(g_esp + 0x14u) = g_esp + 0x30u;
	ebx = MEM32(g_esp + 0xCu);
	ecx = MEM32(g_esp + 0x10u);
	eax = MEM32(g_esp + 0x14u);
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	eax = MEM32(g_esp + 0x30u);
	ecx = MEM32(g_esp + 0x18u);
	MEM32(g_esp + 0x60u) = MEM32(g_esp + 0x24u);
	edx = MEM32(g_esp + 0x28u);
	MEM32(g_esp + 0x64u) = eax;
	eax = MEM32(g_esp + 0x34u);
	MEM32(g_esp + 0x6Cu) = edx;
	edx = MEM32(g_esp + 0x2Cu);
	MEM32(g_esp + 0x68u) = ecx;
	ecx = MEM32(g_esp + 0x1Cu);
	MEM32(g_esp + 0x70u) = eax;
	eax = MEM32(g_esp + 0x38u);
	MEM32(g_esp + 0x78u) = edx;
	MEM32(g_esp + 0x74u) = ecx;
	ecx = MEM32(g_esp + 0x20u);
	roll = g_esp;
	MEM32(g_esp + 0x7Cu) = eax;
	MEM32(g_esp + 0x80u) = ecx;
	pitch = g_esp + 4u;
	heading = g_esp + 8u;
	matrix = g_esp + 0x60u;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	position_2 = g_esp + 0x3Cu;
	MEMF(g_esp + 0x48u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(edi + 0xACu));
	angle_delta = g_esp + 0x48u;
	placed_handle = saved_parent_handle;
	MEMF(g_esp + 0x4Cu) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(edi + 0xB0u));
	MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(edi + 0xB4u));
	eax = GameObjectSetPlacement(placed_handle, angle_delta, position_2);
	g_esp = g_esp + 0x84u;
	return eax;
}

/* Walks the objects of GameObjectFamilies(11), tests each handle's type field through
   PlayerStandInEntityNodeGetObject for value 0x40000, and returns the index-th such object (0 when
   none). */
uint32_t PlayerStandInEntityNodeFindNth(uint32_t index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, node_handle = 0;
	uint32_t stack = 0, saved_index = 0;

	saved_index = index;
	edi = MEM32(GameObjectFamilies(11) + 0x14u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	stack = 0u;
	if ((int32_t)ebp <= 0)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			node_handle = esi;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			if ((eax & 0x7C0000u) == 0x40000u)
			{
				ecx = stack;
				if (ecx == saved_index)
					break;
				stack = ecx + 1u;
			}
		}
		ebx++;
		if ((int32_t)ebp <= (int32_t)ebx)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = esi;
	return eax;
}

/* Makes a game object of type 6 at the position and orientation (+0x7C..+0xB4) of the object arg0
   resolves to, for the PlayerStandInEntityNode's sixth kind of object. */
uint32_t PlayerStandInEntityNodeCreateAtObject(uint32_t eax, uint32_t type)
{
	uint32_t eax_2 = 0, edx = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, start_data = 0, start_data_size = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x1Cu;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edx = eax_2;
	}
	else
		edx = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 7u);
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp) = Node_position_BITS(edx)[0];
	MEM32(g_esp + 4u) = Node_position_BITS(edx)[1];
	MEM32(g_esp + 8u) = Node_position_BITS(edx)[2];
	MEM32(g_esp + 0xCu) = Node_rotation_angles_BITS(edx)[0];
	MEM32(g_esp + 0x10u) = Node_rotation_angles_BITS(edx)[1];
	start_data_size = 0x1Cu;
	start_data = g_esp;
	type = saved_type;
	family = 6u;
	MEM32(g_esp + 0x14u) = Node_rotation_angles_BITS(edx)[2];
	GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x1Cu;
	return eax_2;
}

/* Resolves the game object from the handle at esi (via GameObjectFromHandle, or GameObjectLastObject
   when it matches GameObjectLastHandle), sends it message 0xF004 with a result pointer, stores the
   returned value into the game object's 0xD0 field, then calls GameObjectCopyPlacement with the handle. */
void PlayerStandInEntityNode_SendGameObjectMessage(uint32_t ebx, uint32_t data, uint32_t arg1, uint32_t node)
{
	uint32_t data_2 = 0, data_size = 0, eax = 0, ecx = 0, edi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0, source_handle = 0, target_handle = 0;
	uint32_t saved_node = 0, saved_arg1 = 0;

	g_esp = g_esp - 8u;
	saved_arg1 = arg1;
	saved_node = node;
	eax = MEM32(data);
	if (eax == GameObjectLastHandle)
	{
		edi = GameObjectLastObject;
		ecx = MEM32(data);
		MEM32(g_esp) = 0u;
		data_size = 8u;
		MEM32(g_esp + 4u) = 0u;
		data_2 = g_esp;
		MEM32(g_esp) = ecx;
		receiver = MEM32(saved_node + 0xD0u);
		sender = 0u;
		message_id = 0xF004u;
		eax = x86_call(GameObjectSendMessage, 0x0004CA31u, 5, message_id, sender, receiver, data_2, data_size);
		if (eax != 0u)
			MEM32(edi + 0xD0u) = MEM32(g_esp + 4u);
		target_handle = MEM32(data);
		source_handle = saved_arg1;
		GameObjectCopyPlacement(ebx, source_handle, target_handle, &data, &edi);
		g_esp = g_esp + 8u;
		return;
	}
	handle = eax;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	edi = eax;
	ecx = MEM32(data);
	MEM32(g_esp) = 0u;
	data_size = 8u;
	MEM32(g_esp + 4u) = 0u;
	data_2 = g_esp;
	MEM32(g_esp) = ecx;
	receiver = MEM32(saved_node + 0xD0u);
	sender = 0u;
	message_id = 0xF004u;
	eax = x86_call(GameObjectSendMessage, 0x0004CA31u, 5, message_id, sender, receiver, data_2, data_size);
	if (eax != 0u)
		MEM32(edi + 0xD0u) = MEM32(g_esp + 4u);
	target_handle = MEM32(data);
	source_handle = saved_arg1;
	GameObjectCopyPlacement(ebx, source_handle, target_handle, &data, &edi);
	g_esp = g_esp + 8u;
}

/* Reads an object of the PlayerStandInEntityNode type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t PlayerStandInEntityNode_Load(uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0;

	ebx = file;
	ebp = version;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		handle = edi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	file = ebx;
	GameObjectLoad(file, &eax, &ignored_2);
	MEM32(esi_2 + 0xD0u) = eax;
	if ((int32_t)ebp >= 1)
	{
		file = ebx;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(esi_2 + 0xD4u) = eax;
	}
	eax = edi_2;
	return eax;
}

/* Collects what an object of the PlayerStandInEntityNode type refers to that has to be saved
   (GameObjectCollect). */
uint32_t PlayerStandInEntityNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, object_handle = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	changed = esi;
	node_handle = edi;
	eax = Node_Collect(node_handle, changed);
	edi = eax;
	list = esi;
	object_handle = MEM32(ebx + 0xD0u);
	eax = GameObjectCollect(object_handle, list);
	eax |= edi;
	return eax;
}

/* Resolves the object for node_handle, clears its field 0xD0, then dispatches on kind (1-6) to create a
   child through GameObjectCreateAtSourceTransform, GameObjectCreatePlacedAtSourceTransform,
   GameObjectCreatePlayerOnOpenPort, PlayerStandInEntityNodeCreateAtObject or GameObjectCreateWithString
   and stores the new handle in field 0xD0. */
void PlayerStandInEntityNodeCreateObjectByKind(uint32_t node_handle, uint32_t kind, uint32_t entity_type)
{
	uint32_t arg3 = 0, arg4 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, source_handle = 0, type = 0;
	uint32_t saved_entity_type = 0, saved_kind = 0;

	saved_kind = kind;
	saved_entity_type = entity_type;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	edx = 0u;
	ecx = saved_kind - 1u;
	MEM32(edi + 0xD0u) = 0u;
	if (ecx > 6u)
		return;
	switch (ecx)
	{
	case 4:
		type = saved_entity_type;
		eax = esi;
		eax = GameObjectCreateAtSourceTransform(eax, type);
		MEM32(edi + 0xD0u) = eax;
		return;
	case 1:
		arg4 = edx;
		arg3 = edx;
		source_handle = esi;
		type = saved_entity_type;
		ebx = 0u;
		eax = GameObjectCreatePlacedAtSourceTransform(ebx, type, source_handle, arg3, arg4);
		MEM32(edi + 0xD0u) = eax;
		return;
	case 0:
		type = saved_entity_type;
		eax = esi;
		eax = GameObjectCreatePlayerOnOpenPort(eax, type);
		MEM32(edi + 0xD0u) = eax;
		return;
	case 3:
		MEM32(edi + 0xD0u) = edx;
		return;
	case 5:
		type = saved_entity_type;
		eax = esi;
		eax = PlayerStandInEntityNodeCreateAtObject(eax, type);
		MEM32(edi + 0xD0u) = eax;
		return;
	case 6:
		type = saved_entity_type;
		eax = GameObjectCreateWithString(esi, type);
		MEM32(edi + 0xD0u) = eax;
		return;
	case 2:
		return;
	}
}

/* Resolves the handle through GameObjectFromHandle and returns the object's field 0xD0, or 0 when the
   handle has no object. */
void PlayerStandInEntityNodeGetObject(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, handle = 0, ignored = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	eax = MEM32(eax + 0xD0u);
	*p_eax = eax;
}

/* Finds the PlayerStandInEntityNode whose +0xD0 (the entity it stands in for) equals entity.
   EntityProximityTrigger_Load uses it for the files before version 3, which saved that value and not a
   handle. */
uint32_t PlayerStandInEntityNodeFindByEntity(uint32_t entity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	edi = MEM32(GameObjectFamilies(11) + 0x14u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	if ((int32_t)ebp <= 0)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				eax = 0u;
			else
				eax = MEM32(eax + 0xD0u);
			if (eax == saved_entity)
				break;
		}
		ebx++;
		if ((int32_t)ebp <= (int32_t)ebx)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = esi;
	return eax;
}

/* Allocates an entity from the node's pool with EntityPoolAllocate, fills it in via EntityAIFromIndex,
   AISetAimScatterFromSkill and EntityAISetTypeIndex, and initializes its game object with AIInitialize,
   storing the handle at the node's 0x198. */
void PlayerStandInEntityNodeCreateGameObject(uint32_t node, uint32_t handle)
{
	uint32_t ai = 0, behaviour = 0, eax = 0, ebx = 0, esi = 0, index = 0, owner = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ebx = node + 8u;
	behaviour = 0u;
	eax = EntityPoolAllocate(behaviour);
	index = eax;
	Entity_ai(node) = eax;
	eax = EntityAIFromIndex(index);
	esi = eax;
	EntityAI_kind(esi) = 1;
	EntityAI_attention_radius(esi) = 0x7D0;
	EntityAI_battle_range(esi) = 0x3E8;
	EntityAI_origin_BITS(esi)[0] = MEM32(ebx);
	EntityAI_origin_BITS(esi)[1] = Entity_position_BITS(node)[1];
	EntityAI_origin_BITS(esi)[2] = Entity_position_BITS(node)[2];
	EntityAI_destination_BITS(esi)[0] = MEM32(ebx);
	EntityAI_destination_BITS(esi)[1] = Entity_position_BITS(node)[1];
	ai = esi;
	EntityAI_destination_BITS(esi)[2] = Entity_position_BITS(node)[2];
	EntityAI_skill(esi) = 3;
	AISetAimScatterFromSkill(ai);
	ai = esi;
	EntityAISetTypeIndex(ai);
	EntityAI_activity_radius_BITS(esi) = 0x447A0000u;
	owner = node;
	ai = esi;
	EntityAI_team(esi) = Entity_side(node);
	EntityAI_owner(esi) = saved_handle;
	AIInitialize(ai, owner);
}

/* Resolves the node's target handle at edi+0xD4 through GameObjectFromHandle and, by the object's type
   tag, caches the target's index and values into edi+0xD8..edi+0xE4, or clears the handle when the
   object is gone. */
void PlayerStandInEntityNode_ResolveTarget(uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = PlayerStandInEntityNode_source(edi);
	if (eax == 0u || EditorModeOn != 0u)
		return;
	ecx = GameObjectLastHandle;
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
	{
		edx = GameObjectLastObject;
		eax = edx;
	}
	if (eax == 0u)
		esi = 0u;
	else
		esi = PlayerStandInEntityNode_object(eax);
	eax = ((int32_t)esi >> 18) & 0x1Fu;
	if (eax != 1u)
	{
		if (eax != 2u)
		{
			PlayerStandInEntityNode_source(edi) = 0u;
			return;
		}
		if (esi != ecx)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = edx;
		PlayerStandInEntityNode_entity_type(edi) = ((int32_t)esi >> 11) & 0x7Fu;
		if (eax == 0u)
			return;
		PlayerStandInEntityNode_side(edi) = MEM32(eax + 0x184u);
		PlayerStandInEntityNode_pack(edi) = MEM32(eax + 0x180u);
		return;
	}
	if (esi != ecx)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = edx;
	if (eax == 0u)
		return;
	PlayerStandInEntityNode_entity_type(edi) = ((int32_t)MEM32(eax + 0x44u) >> 11) & 0x7Fu;
	PlayerStandInEntityNode_side(edi) = 1;
	eax = MEM32(eax + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	PlayerStandInEntityNode_pack(edi) = MEM32(eax + 0x180u);
	PlayerStandInEntityNode_player(edi) = 1u;
}

/* The node's per-frame update installed by PlayerStandInEntityNode_Initialize: it resolves the node's
   owning object with GameObjectFromHandle, refreshes the target through
   PlayerStandInEntityNode_ResolveTarget, sends message 0xF003 with GameObjectSendMessage and computes a
   direction vector with GameObjectSetPlacement. */
uint32_t PlayerStandInEntityNode_Update(uint32_t entry, uint32_t object)
{
	bool L_04CFBD = false;
	uint32_t angle_delta = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, matrix = 0, message_id = 0, object_handle = 0, pitch = 0, placed_handle = 0, position = 0, receiver = 0, roll = 0, sender = 0, state = 0;
	uint32_t stack = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x54u;
	stack_200000 = entry;
	stack_1FFFFC = object;
	ebx = stack_200000;
	ebp = MEM32(ebx);
	esi = stack_1FFFFC;
	if (MEM32(esi + 0xBCu) == 0u)
	{
		eax = MEM32(esi + 0xD4u);
		if (eax == 0u)
		{
			MEM32(ebx + 8u) = 0u;
			g_esp = g_esp + 0x54u;
			return eax;
		}
	}
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		eax = 0u;
	else
		eax = MEM32(eax + 0xD0u);
	eax &= 0x7C0000u;
	if (eax == 0x1C0000u)
	{
		MEM32(ebx + 8u) = 0u;
		g_esp = g_esp + 0x54u;
		return eax;
	}
	if (MEM32(esi + 0xD4u) != 0u && EditorModeOn == 0u)
	{
		if (MEM32(esi + 0xD8u) == 0xFFFFFFFFu)
		{
			edi = esi;
			PlayerStandInEntityNode_ResolveTarget(edi);
		}
		if (MEM32(esi + 0xBCu) == 0u)
			MEM32(ebx + 8u) = 0u;
		if (MEM32(esi + 0xC8u) == 1u)
		{
			state = 1u;
			object_handle = ebp;
			GameObjectSendSetOrToggleState(object_handle, state);
		}
	}
	eax = MEM32(esi + 0xD0u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x54u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x54u;
		return eax;
	}
	eax = MEM32(esi + 0xD0u);
	L_04CFBD = (eax & 0x7C0000u) != 0x40000u;
	if (!L_04CFBD)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		ecx = GameObjectLastHandle;
		if (MEM32(eax + 0x44u) != ecx)
		{
			eax = MEM32(esi + 0xD0u);
			if (eax != ecx)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			handle = MEM32(eax + 0x44u);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		L_04CFBD = eax != 0u;
	}
	if (L_04CFBD)
	{
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xCu);
		data_size = 0x30u;
		data = g_esp + 0x24u;
		receiver = MEM32(esi + 0xD0u);
		sender = ebp;
		message_id = 0xF003u;
		eax = x86_call(GameObjectSendMessage, 0x0004CFE3u, 5, message_id, sender, receiver, data, data_size);
		if (eax != 0u)
		{
			roll = g_esp + 8u;
			pitch = g_esp + 4u;
			heading = g_esp;
			matrix = g_esp + 0x24u;
			PlayerStandInEntityNodeSendTransform = 0u;
			MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
			roll = g_esp + 0x14u;
			pitch = g_esp + 0x10u;
			heading = g_esp + 0xCu;
			matrix = esi + 0x88u;
			MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
			stack_1FFFFC = g_esp + 0xCu;
			stack = g_esp;
			stack_200000 = g_esp + 0x18u;
			ebx = stack;
			ecx = stack_1FFFFC;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			position = g_esp + 0x48u;
			angle_delta = g_esp + 0x18u;
			placed_handle = ebp;
			eax = GameObjectSetPlacement(placed_handle, angle_delta, position);
			PlayerStandInEntityNodeSendTransform = 1u;
		}
	}
	g_esp = g_esp + 0x54u;
	return eax;
}

/* Sets the node's text from PlayerStandInEntityText_VA or from PlayerStandInEntityNodeCreateObjectByKind
   when esi+0x74 is a valid index, clears the target fields, and installs PlayerStandInEntityNode_Update
   as the node's update function pointer. */
void PlayerStandInEntityNode_Initialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, edi = 0, entity_type = 0, esi = 0, kind = 0, node_handle = 0, object_handle = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	esi = data;
	edi = handle;
	template = esi;
	object_handle = edi;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = NodeStart_argument(esi);
	ebp = 0u;
	if ((int32_t)eax <= 0)
	{
		edi = node;
		x86_rep_movs32(edi, PlayerStandInEntityText_VA, 5u);
		edi += 0x14u;
		MEM16(edi) = MEM16(PlayerStandInEntityText_VA + 0x14u);
		MEM8(edi + 2u) = MEM8(PlayerStandInEntityText_VA + 0x16u);
		PlayerStandInEntityNode_object(node) = ebp;
	}
	else
	{
		entity_type = eax & 0xFFFFu;
		kind = MEM16(NodeStart_argument_VA(esi) + 0x2u);
		node_handle = edi;
		PlayerStandInEntityNodeCreateObjectByKind(node_handle, kind, entity_type);
		Node_flags(node) |= 0x10000000u;
	}
	PlayerStandInEntityNode_source(node) = ebp;
	PlayerStandInEntityNode_side(node) = ebp;
	PlayerStandInEntityNode_pack(node) = ebp;
	PlayerStandInEntityNode_player(node) = ebp;
	PlayerStandInEntityNode_entity_type(node) = -1;
	if (EditorModeOn == ebp)
		MEM32(saved_entry + 8u) = 0x4CE70u;
}

/* Manages the stand-in node's game object handle (esi+0xD0): destroys it with GameObjectDestroy when the
   node state (esi+0xC8) is 2, otherwise builds one with GameObjectCreatePlacedAtSourceTransform, sends
   it GameObjectSendMessage 0x2AFA, sets its flags 0x40000/0x80000, and sends 0xF009 messages to
   GameObjectFamilies(7) and GameObjectFamilies(11). */
void PlayerStandInEntityNode_SyncGameObject(uint32_t node, uint32_t node_handle, uint32_t data)
{
	uint32_t arg3 = 0, arg4 = 0, data_2 = 0, data_3 = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_2 = 0, node_handle_2 = 0, receiver = 0, sender = 0, source_handle = 0, type = 0;
	uint32_t saved_ecx = 0, saved_data = 0;

	g_esp = g_esp - 0x10u;
	saved_data = data;
	ebp = node_handle;
	edi = data;
	data_2 = edi;
	node_handle_2 = ebp;
	NodeSetOrToggleState(node_handle_2, data_2, &ignored, &ignored_2, &ignored_3);
	eax = PlayerStandInEntityNode_object(node);
	if (eax != 0u)
	{
		if (PlayerStandInEntityNode_source(node) != 0u && (uint32_t)Node_state(node) == 2u)
		{
			handle = eax;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			PlayerStandInEntityNode_object(node) = 0u;
			g_esp = g_esp + 0x10u;
			return;
		}
		if (eax != 0u)
		{
			data_size = 4u;
			data_3 = edi;
			receiver = eax;
			sender = ebp;
			message_id = 0x2AFAu;
			x86_call(GameObjectSendMessage, 0x0004D190u, 5, message_id, sender, receiver, data_3, data_size);
			g_esp = g_esp + 0x10u;
			return;
		}
	}
	if (EditorModeOn != 0u || (uint32_t)Node_state(node) != 1u || PlayerStandInEntityNode_source(node) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if ((uint32_t)PlayerStandInEntityNode_entity_type(node) == 0xFFFFFFFFu)
	{
		edi = node;
		PlayerStandInEntityNode_ResolveTarget(edi);
	}
	ebx = PlayerStandInEntityNode_side(node);
	arg4 = 1u;
	arg3 = PlayerStandInEntityNode_pack(node);
	source_handle = ebp;
	type = PlayerStandInEntityNode_entity_type(node);
	eax = GameObjectCreatePlacedAtSourceTransform(ebx, type, source_handle, arg3, arg4);
	data_size = 4u;
	data_3 = saved_data;
	receiver = eax;
	sender = ebp;
	message_id = 0x2AFAu;
	PlayerStandInEntityNode_object(node) = eax;
	x86_call(GameObjectSendMessage, 0x0004D20Du, 5, message_id, sender, receiver, data_3, data_size);
	node_handle_2 = PlayerStandInEntityNode_source(node);
	PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_2);
	ecx = PlayerStandInEntityNode_object(node);
	edx = GameObjectFamilies(7);
	MEM32(g_esp) = eax;
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = ebp;
	MEM32(g_esp + 0xCu) = ebp;
	edi = MEM32(edx + 0x10u);
	ecx = MEM32(edi + 0x28u);
	ebx = 0u;
	saved_ecx = ecx;
	if ((int32_t)ecx > 0)
	{
		do
		{
			eax = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0)
			{
				data_size = 0x10u;
				data_3 = g_esp;
				receiver = eax;
				sender = ebp;
				message_id = 0xF009u;
				x86_call(GameObjectSendMessage, 0x0004D271u, 5, message_id, sender, receiver, data_3, data_size);
				ecx = saved_ecx;
			}
			ebx++;
		} while ((int32_t)ebx < (int32_t)ecx);
	}
	edi = MEM32(GameObjectFamilies(11) + 0x30u);
	ecx = MEM32(edi + 0x28u);
	ebx = 0u;
	saved_ecx = ecx;
	if ((int32_t)ecx > 0)
	{
		do
		{
			eax = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0)
			{
				data_size = 0x10u;
				data_3 = g_esp;
				receiver = eax;
				sender = ebp;
				message_id = 0xF009u;
				x86_call(GameObjectSendMessage, 0x0004D2BCu, 5, message_id, sender, receiver, data_3, data_size);
				ecx = saved_ecx;
			}
			ebx++;
		} while ((int32_t)ebx < (int32_t)ecx);
	}
	eax = PlayerStandInEntityNode_object(node);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	edi = MEM32(eax + 4u) | 0x40000u;
	MEM32(eax + 4u) = edi;
	ecx = edi;
	if (PlayerStandInEntityNode_player(node) != 0u)
		MEM32(eax + 4u) = ecx | 0x80000u;
	handle = PlayerStandInEntityNode_object(node);
	node_2 = eax;
	PlayerStandInEntityNodeCreateGameObject(node_2, handle);
	g_esp = g_esp + 0x10u;
}

/* Draws the entity's on-screen overlay: sends GameObjectSendMessageToChildren, projects screen
   rectangles with CameraProjectToScreen and draws drop-shadowed vcTextDraw labels plus colored bars for
   the object fields at +0x24/+0x28/+0xA4, and outlines the objects from EntityGetAI/GameObjectFromHandle
   using vcSceneObjectGetBounds and vcSceneObjectGetTransform. */
void PlayerStandInEntityNodeDrawMarker(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t arg2)
{
	bool L_04D7D5 = false, L_04D888 = false;
	uint32_t bounds = 0, box = 0, camera = 0, center = 0, color = 0, color_2 = 0, color_3 = 0, corners = 0, data = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, entity = 0, font = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_box = 0, line_color = 0, matrix = 0, object = 0, object_handle = 0, object_handle_2 = 0, percent = 0, position = 0, radius = 0, rotation = 0, rotation_2 = 0, scale = 0, screen_x = 0, screen_y = 0, size = 0, text = 0, translation = 0, world_point = 0, x = 0, y = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	ebp = arg2;
	ebx = ecx;
	data = esi;
	object_handle = ebx;
	edi = eax;
	g_esp = g_esp - 0x6Cu;
	GameObjectSendMessageToChildren(object_handle, data, &ignored, &ecx);
	if (PlayerStandInEntityNode_object(edi) != 0u)
	{
		if (ebp == 0u)
		{
			percent = 0x40000000u;
			color = edi + 0x7Cu;
			box = edi + 0x88u;
			object = esi;
			ecx = IndexedLineListDrawScaled(object, box, color, percent);
		}
		eax_2 = PlayerStandInEntityNode_object(edi);
		if ((eax_2 & 0x7C0000u) == 0x40000u && (eax_2 & 0x3F800u) == 0u)
		{
			ebp = edi + 0x7Cu;
			translation = ebp;
			rotation_2 = edi + 0x88u;
			line_color = 0xFF00B400u;
			line_box = g_esp + 0x30u;
			MEM32(g_esp + 0x30u) = 0xC0200000u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0xC0200000u;
			MEM32(g_esp + 0x3Cu) = 0x40200000u;
			MEM32(g_esp + 0x40u) = 0x41400000u;
			MEM32(g_esp + 0x44u) = 0x40200000u;
			IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
			color_3 = 0xFF00B400u;
			bounds = g_esp + 0x30u;
			object_handle_2 = ebx;
			GameObjectDrawTransformedBoundingBox(object_handle_2, bounds, color_3);
			screen_y = g_esp + 4u;
			screen_x = g_esp;
			world_point = ebp;
			camera = MEM32(esi);
			CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x0004D61Au, 1, font);
			size = 0x41200000u;
			ignored = x86_call(vcTextSetSize_entry, 0x0004D624u, 1, size);
			x87_pop();
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x0004D630u, 1, scale);
			x87_pop();
			text = edi;
			color = 0xFF373737u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0));
			x86_call(vcTextDraw_entry, 0x0004D65Eu, 4, x, y, color, text);
			ignored = g_eax;
			ignored_2 = g_ecx;
			text = edi;
			color = 0xFFFFFFFFu;
			y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			x86_call(vcTextDraw_entry, 0x0004D67Bu, 4, x, y, color, text);
			ignored = g_eax;
			ecx = g_ecx;
		}
		eax_2 = PlayerStandInEntityNode_object(edi);
		if ((eax_2 & 0x7C0000u) != 0x80000u)
		{
			object_handle_2 = ebx;
			SceneObjectGetModel(object_handle_2, &eax_2, &ecx);
			edi = eax_2;
			if (edi != 0u)
			{
				corners = g_esp + 0x30u;
				handle = edi;
				x86_call(vcSceneObjectGetBounds_entry, 0x0004D95Au, 2, handle, corners);
				position = g_esp + 0x18u;
				rotation = g_esp + 0x48u;
				handle = edi;
				x86_call(vcSceneObjectGetTransform_entry, 0x0004D96Au, 3, handle, rotation, position);
				ignored = g_eax;
				ignored_2 = g_ecx;
				translation = g_esp + 0x18u;
				rotation_2 = g_esp + 0x48u;
				line_color = 0xFFFF0000u;
				line_box = g_esp + 0x30u;
				IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
		if (eax_2 != GameObjectLastHandle)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored_2, &ignored_3);
		}
		else
			eax_2 = GameObjectLastObject;
		ecx_2 = ((int32_t)PlayerStandInEntityNode_object(edi) >> 11) & 0x7Fu;
		if (ecx_2 == 0x22u)
			L_04D7D5 = true;
		else
		{
			if (ecx_2 == 0x31u || ecx_2 == 0x32u || ecx_2 == 0x33u)
			{
				if (ecx_2 != 0x22u)
				{
					if (ecx_2 != 0x31u)
					{
						if (ecx_2 != 0x32u)
						{
							MEM32(g_esp + 0x30u) = 0xC2820000u;
							MEM32(g_esp + 0x38u) = 0xC2F00000u;
							MEM32(g_esp + 0x3Cu) = 0x42820000u;
							MEM32(g_esp + 0x40u) = 0x43A28000u;
							MEM32(g_esp + 0x44u) = 0x42BE0000u;
							L_04D888 = true;
						}
						if (!L_04D888)
						{
							MEM32(g_esp + 0x30u) = 0xC1A00000u;
							MEM32(g_esp + 0x38u) = 0xC2480000u;
							MEM32(g_esp + 0x3Cu) = 0x41A00000u;
							MEM32(g_esp + 0x40u) = 0x420C0000u;
							MEM32(g_esp + 0x44u) = 0x42480000u;
							L_04D888 = true;
						}
					}
					if (!L_04D888)
					{
						if (!L_04D888)
						{
							MEM32(g_esp + 0x30u) = 0xC1700000u;
							MEM32(g_esp + 0x38u) = 0xC1200000u;
							MEM32(g_esp + 0x3Cu) = 0x41700000u;
							MEM32(g_esp + 0x40u) = 0x41200000u;
							MEM32(g_esp + 0x44u) = 0x41C80000u;
							L_04D888 = true;
						}
					}
				}
				if (!L_04D888)
				{
					if (!L_04D888)
					{
						if (!L_04D888)
							L_04D7D5 = true;
					}
				}
			}
			if (!L_04D888)
			{
				if (!L_04D888)
				{
					if (!L_04D888)
					{
						if (!L_04D7D5)
						{
							entity = eax_2;
							eax_2 = EntityGetAI(entity);
							ebp = eax_2;
							if (ebp == 0u)
							{
								g_esp = g_esp + 0x6Cu;
								return;
							}
							MEM32(g_esp + 0xCu) = 0u;
							MEM32(g_esp + 0x10u) = 0x3F800000u;
							MEM32(g_esp + 0x14u) = 0u;
							MEM32(g_esp + 0x18u) = 0x3F800000u;
							MEM32(g_esp + 0x1Cu) = 0u;
							MEM32(g_esp + 0x20u) = 0u;
							matrix = g_esp + 0xCu;
							color_2 = 0xFF0000FFu;
							MEMF(g_esp) = (float)(double)(int32_t)EntityAI_attention_radius(ebp);
							radius = MEM32(g_esp);
							edi += 0x7Cu;
							center = edi;
							object_handle_2 = ebx;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ignored_2);
							matrix = g_esp + 0x18u;
							color_2 = 0xFF0000FFu;
							radius = MEM32(g_esp);
							center = edi;
							object_handle_2 = ebx;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ignored_2);
							ecx_2 = EntityAI_activity_radius_BITS(ebp);
							matrix = g_esp + 0xCu;
							color_2 = 0xFF00FF00u;
							radius = ecx_2;
							center = edi;
							object_handle_2 = ebx;
							MEM32(g_esp) = ecx_2;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ignored_2);
							matrix = g_esp + 0x18u;
							color_2 = 0xFF00FF00u;
							radius = MEM32(g_esp);
							center = edi;
							object_handle_2 = ebx;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ignored_2);
							matrix = g_esp + 0xCu;
							color_2 = 0xFFFF0000u;
							MEMF(g_esp) = (float)(double)(int32_t)EntityAI_battle_range(ebp);
							ebp = MEM32(g_esp);
							radius = ebp;
							center = edi;
							object_handle_2 = ebx;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ignored_2);
							matrix = g_esp + 0x18u;
							color_2 = 0xFFFF0000u;
							radius = ebp;
							center = edi;
							object_handle_2 = ebx;
							GameObjectDrawOrientedOutline(object_handle_2, center, radius, color_2, matrix, &ignored, &ecx);
							object_handle_2 = ebx;
							SceneObjectGetModel(object_handle_2, &eax_2, &ecx);
							edi = eax_2;
							if (edi != 0u)
							{
								corners = g_esp + 0x30u;
								handle = edi;
								x86_call(vcSceneObjectGetBounds_entry, 0x0004D95Au, 2, handle, corners);
								position = g_esp + 0x18u;
								rotation = g_esp + 0x48u;
								handle = edi;
								x86_call(vcSceneObjectGetTransform_entry, 0x0004D96Au, 3, handle, rotation, position);
								ignored = g_eax;
								ignored_2 = g_ecx;
								translation = g_esp + 0x18u;
								rotation_2 = g_esp + 0x48u;
								line_color = 0xFFFF0000u;
								line_box = g_esp + 0x30u;
								IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
							}
							g_esp = g_esp + 0x6Cu;
							return;
						}
					}
				}
			}
		}
		if (L_04D888 || L_04D888 || L_04D888 || L_04D7D5)
		{
			if (!L_04D888)
			{
				if (!L_04D888)
				{
					if (!L_04D888)
					{
						MEM32(g_esp + 0x30u) = 0xC2A00000u;
						MEM32(g_esp + 0x38u) = 0xC2A00000u;
						MEM32(g_esp + 0x3Cu) = 0x42A00000u;
						MEM32(g_esp + 0x40u) = 0x42480000u;
						MEM32(g_esp + 0x44u) = 0x42A00000u;
					}
				}
			}
			ebp = edi + 0x7Cu;
			translation = ebp;
			rotation_2 = edi + 0x88u;
			line_color = 0xFF00B400u;
			line_box = g_esp + 0x30u;
			MEM32(g_esp + 0x34u) = 0u;
			IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
			color_3 = 0xFF0000B4u;
			bounds = g_esp + 0x30u;
			object_handle_2 = ebx;
			GameObjectDrawTransformedBoundingBox(object_handle_2, bounds, color_3);
			screen_y = g_esp + 4u;
			screen_x = g_esp;
			world_point = ebp;
			camera = MEM32(esi);
			CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x0004D8DCu, 1, font);
			size = 0x41200000u;
			ignored = x86_call(vcTextSetSize_entry, 0x0004D8E6u, 1, size);
			x87_pop();
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x0004D8F2u, 1, scale);
			x87_pop();
			text = edi;
			color = 0xFF373737u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0));
			x86_call(vcTextDraw_entry, 0x0004D920u, 4, x, y, color, text);
			ignored = g_eax;
			ignored_2 = g_ecx;
			text = edi;
			color = 0xFFFFFFFFu;
			y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			x86_call(vcTextDraw_entry, 0x0004D93Du, 4, x, y, color, text);
			ignored = g_eax;
			ecx = g_ecx;
			object_handle_2 = ebx;
			SceneObjectGetModel(object_handle_2, &eax_2, &ecx);
			edi = eax_2;
			if (edi != 0u)
			{
				corners = g_esp + 0x30u;
				handle = edi;
				x86_call(vcSceneObjectGetBounds_entry, 0x0004D95Au, 2, handle, corners);
				position = g_esp + 0x18u;
				rotation = g_esp + 0x48u;
				handle = edi;
				x86_call(vcSceneObjectGetTransform_entry, 0x0004D96Au, 3, handle, rotation, position);
				ignored = g_eax;
				ignored_2 = g_ecx;
				translation = g_esp + 0x18u;
				rotation_2 = g_esp + 0x48u;
				line_color = 0xFFFF0000u;
				line_box = g_esp + 0x30u;
				IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
	}
	ebp = edi + 0x7Cu;
	translation = ebp;
	edi += 0x88u;
	rotation_2 = edi;
	line_color = 0xFFFF8040u;
	line_box = g_esp + 0x18u;
	MEM32(g_esp + 0x18u) = 0xC0400000u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0xC0400000u;
	MEM32(g_esp + 0x24u) = 0x40400000u;
	MEM32(g_esp + 0x28u) = 0x40C00000u;
	MEM32(g_esp + 0x2Cu) = 0x40400000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	MEM32(g_esp + 4u) = 0x3F000000u;
	MEM32(g_esp + 8u) = g_esp + 0x18u;
	MEM32(g_esp) = g_esp + 0x18u;
	ebx = MEM32(g_esp + 8u);
	eax_2 = MEM32(g_esp);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 4u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 4u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	MEM32(g_esp + 8u) = 0x3F000000u;
	MEM32(g_esp) = g_esp + 0x24u;
	MEM32(g_esp + 4u) = g_esp + 0x24u;
	ebx = MEM32(g_esp);
	eax_2 = MEM32(g_esp + 4u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 8u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 8u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t2;
	translation = ebp;
	rotation_2 = edi;
	line_color = 0xFFFF8080u;
	MEMF(g_esp + 0x28u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 6.0);
	line_box = g_esp + 0x18u;
	MEM32(g_esp + 0x1Cu) = 0x40C00000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	translation = ebp;
	rotation_2 = edi;
	line_color = 0xFFFF0000u;
	line_box = g_esp + 0x18u;
	MEMF(g_esp) = (float)x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x28u) - FLOAT_AT(g_esp + 0x1Cu)) * 0.65f) + FLOAT_AT(g_esp + 0x1Cu));
	MEM32(g_esp + 0x18u) = 0xBE000000u;
	f0 = FLOAT_AT(g_esp);
	MEM32(g_esp + 0x20u) = 0x3FC00000u;
	MEM32(g_esp + 0x24u) = 0x3E000000u;
	MEM32(g_esp + 0x2Cu) = 0x40000000u;
	MEMF(g_esp + 0x1Cu) = (float)x87_round(f0 - 0.75);
	f0 = x87_round(FLOAT_AT(g_esp) + 0.25);
	MEMF(g_esp + 4u) = (float)f0;
	MEMF(g_esp + 0x28u) = (float)x87_round(f0 - 0.75);
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	ecx_2 = MEM32(g_esp);
	edx = MEM32(g_esp + 4u);
	translation = ebp;
	rotation_2 = edi;
	line_color = 0xFF00FF40u;
	MEM32(g_esp + 0x18u) = 0xBF900000u;
	MEM32(g_esp + 0x1Cu) = ecx_2;
	MEM32(g_esp + 0x20u) = 0x3FC00000u;
	MEM32(g_esp + 0x24u) = 0xBF600000u;
	MEM32(g_esp + 0x28u) = edx;
	MEM32(g_esp + 0x2Cu) = 0x3FE00000u;
	line_box = g_esp + 0x18u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	eax_2 = MEM32(g_esp + 4u);
	translation = ebp;
	rotation_2 = edi;
	line_color = 0xFF00FF40u;
	MEM32(g_esp + 0x1Cu) = MEM32(g_esp);
	line_box = g_esp + 0x18u;
	MEM32(g_esp + 0x18u) = 0x3F600000u;
	MEM32(g_esp + 0x20u) = 0x3FC00000u;
	MEM32(g_esp + 0x24u) = 0x3F900000u;
	MEM32(g_esp + 0x28u) = eax_2;
	MEM32(g_esp + 0x2Cu) = 0x3FE00000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0x6Cu;
}

/* The PlayerStandInEntityNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInEntityNode_StateMachine(uint32_t ebx, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg1 = 0, arg2 = 0, data_2 = 0, data_3 = 0, data_4 = 0, data_5 = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_2 = 0, receiver = 0, sender = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = entry;
	eax = message;
	ecx = GameObjectEntry_handle(edx);
	esi = GameObjectMessage_sender(eax);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax == 0x2AF9u)
			{
				eax = object;
				GameObjectSendTransformToChild(eax);
				eax = 1u;
				return eax;
			}
			if (eax != 0x2AFCu)
			{
				if (eax == 0xF001u)
				{
					eax = PlayerStandInEntityNode_object(object);
					if (eax == 0u)
					{
						eax = 1u;
						return eax;
					}
					edx = data;
					data_size = 0x28u;
					data_5 = edx;
					receiver = eax;
					sender = ecx;
					message_id = 0xF001u;
					x86_call(GameObjectSendMessage, 0x0004DA8Du, 5, message_id, sender, receiver, data_5, data_size);
					eax = 1u;
					return eax;
				}
				if (eax == 0xF006u)
				{
					eax = PlayerStandInEntityNode_object(object);
					if (eax == 0u)
					{
						eax = 1u;
						return eax;
					}
					edx = data;
					data_size = 4u;
					data_5 = edx;
					receiver = eax;
					sender = ecx;
					message_id = 0xF006u;
					x86_call(GameObjectSendMessage, 0x0004DAC4u, 5, message_id, sender, receiver, data_5, data_size);
					eax = 1u;
					return eax;
				}
				if (eax == 0xF009u)
				{
					eax = PlayerStandInEntityNode_object(object);
					if (eax == 0u)
					{
						eax = 1u;
						return eax;
					}
					edx = data;
					data_size = 0x10u;
					data_5 = edx;
					receiver = eax;
					sender = ecx;
					message_id = 0xF009u;
					x86_call(GameObjectSendMessage, 0x0004DAF7u, 5, message_id, sender, receiver, data_5, data_size);
					eax = 1u;
					return eax;
				}
				if (eax != 0x2AFAu)
				{
					if (eax != 0xFFFAu)
					{
						eax = 0u;
						return eax;
					}
					node_handle = ecx;
					NodeDestroySubtree(node_handle, &ignored, &ignored_2);
					esi = saved_object;
					handle = PlayerStandInEntityNode_object(esi);
					GameObjectDestroy(handle, &ignored, &ignored_3, &ignored_2);
					PlayerStandInEntityNode_object(esi) = 0u;
					eax = 1u;
					return eax;
				}
				node = object;
				data_4 = data;
				node_handle_2 = ecx;
				PlayerStandInEntityNode_SyncGameObject(node, node_handle_2, data_4);
				eax = 1u;
				return eax;
			}
			data_3 = data;
			node_3 = object;
			arg1 = ecx;
			PlayerStandInEntityNode_SendGameObjectMessage(ebx, data_3, arg1, node_3);
			eax = 1u;
			return eax;
		}
		arg2 = esi;
		esi = data;
		eax = saved_object;
		PlayerStandInEntityNodeDrawMarker(eax, ecx, esi, arg2);
		eax = 1u;
		return eax;
	}
	node_2 = object;
	data_2 = data;
	entry = edx;
	PlayerStandInEntityNode_Initialize(data_2, ecx, node_2, entry);
	eax = 1u;
	return eax;
}

/* Registers the PlayerStandInEntityNode type (Node 1), named "Player Stand-in Entity": fills its
   GameObjectType and stores it in its family. */
void PlayerStandInEntityNode_Register(uint32_t family)
{
	GameObjectType_size(PlayerStandInEntityNodeType_VA) = 0xE8u;
	GameObjectType_startup(PlayerStandInEntityNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(PlayerStandInEntityNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(PlayerStandInEntityNodeType_VA) = 0x4D990u;
	GameObjectType_load(PlayerStandInEntityNodeType_VA) = 0x4CA60u;
	GameObjectType_collect(PlayerStandInEntityNodeType_VA) = 0x4CAD0u;
	GameObjectType_version(PlayerStandInEntityNodeType_VA) = 1u;
	GameObjectType_flags(PlayerStandInEntityNodeType_VA) = 0u;
	GameObjectFamily_types(family)[1] = PlayerStandInEntityNodeType_VA;
}

/* Sets the group's own state with NodeSetOrToggleState, then sends message 0x2AFA with the same state to
   each of the up to 100 objects it made (the handles at +0xE8). */
void SpawnGroupNodeSendStateToMembers(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t data_2 = 0, data_3 = 0, data_size = 0, eax = 0, ebp = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, receiver = 0, sender = 0;
	uint32_t saved_node = 0;
	uint32_t t1 = 0;

	saved_node = node;
	data_2 = data;
	node_handle = handle;
	NodeSetOrToggleState(node_handle, data_2, &ignored, &ignored_2, &ignored_3);
	esi = saved_node + 0xE8u;
	ebp = 0x64u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			data_size = 4u;
			data_3 = data;
			receiver = eax;
			sender = handle;
			message_id = 0x2AFAu;
			x86_call(GameObjectSendMessage, 0x0009EC25u, 5, message_id, sender, receiver, data_3, data_size);
		}
		esi += 4u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

/* Reads the handle at emitter+0xB8 and, when its tag bits are 0x2C0000/0x800, resolves it with
   PlayerStandInEntityNodeGetObject and returns the result only if its tag is 0x80000, otherwise 0. */
uint32_t EmitterGetAttachedEntity(uint32_t emitter)
{
	uint32_t eax = 0, ignored = 0, node_handle = 0;

	eax = Node_parent(emitter);
	if (eax != 0u && (eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u)
	{
		node_handle = eax;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		if ((eax & 0x7C0000u) != 0x80000u)
			eax = 0u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and returns whether the object's field 0x420 is greater
   than its field 0x418. */
uint32_t SpawnGroupNodeHasSpawnedAll(uint32_t node_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0x420u);
	esi = MEM32(eax + 0x418u);
	overflow = x86_overflow_sub32(ecx, esi, 0u);
	negative = (ecx - esi) >> 31;
	eax = (negative ^ overflow) == 0u;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and returns whether every entry of the object's flag
   array at 0x27C is zero, or the object has no slots. */
uint32_t SpawnGroupNodeHasNoneAlive(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	edx = MEM32(eax + 0x420u);
	ecx = 0u;
	if ((int32_t)edx <= 0)
	{
		eax = 1u;
		return eax;
	}
	eax += 0x27Cu;
	while (MEM32(eax) == 0u)
	{
		ecx++;
		eax += 4u;
		if ((int32_t)edx <= (int32_t)ecx)
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and counts the non-zero entries of the object's flag
   array at 0x27C. */
uint32_t SpawnGroupNodeCountAlive(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	edx = MEM32(ecx + 0x420u);
	eax = 0u;
	if ((int32_t)edx <= 0)
		return eax;
	ecx += 0x27Cu;
	do
	{
		if (MEM32(ecx) != 0u)
			eax++;
		ecx += 4u;
		t1 = edx;
		edx = t1 - 1u;
	} while (t1 != 1u);
	return eax;
}

/* For each of the +0xD0 entries at +0xD8 it formats a name with vcFormat, creates an object with
   GameObjectCreate, sets its transform from the matrix at +0x88 and position at +0xD8, then calls
   Matrix3x3Multiply, MatrixGetHeadingPitchRoll and GameObjectSetPlacement. */
void SpawnGroupNodeCreatePoints(uint32_t ebx, uint32_t node, uint32_t parent, uint32_t *p_eax, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t edi = *p_edi;
	uint32_t a = 0, angle_delta = 0, b = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, family = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_handle = 0, out = 0, pitch = 0, placed_handle = 0, point_index = 0, position = 0, roll = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = parent;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	eax = EditorModeOn;
	g_esp = g_esp - 0xE0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != 0u && (int32_t)ebx_2 < SpawnGroupNode_point_count(node))
	{
		MEM32(g_esp + 8u) = ebx_2;
		do
		{
			edx = MEM32(g_esp + 8u);
			x86_rep_stos32(g_esp + 0x40u, 0u, 0x20u);
			ecx = SpawnGroupNode_points(node);
			MEM32(g_esp + 0x80u) = MEM32(ebp_2 + 8u);
			eax = ecx + edx;
			MEM32(g_esp + 0x90u) = 0x3F800000u;
			MEM32(g_esp + 0x94u) = 0u;
			MEM32(g_esp + 0x98u) = 0u;
			MEM32(g_esp + 0x9Cu) = 0u;
			MEM32(g_esp + 0xA0u) = 0x3F800000u;
			MEM32(g_esp + 0xA4u) = 0u;
			MEM32(g_esp + 0xA8u) = 0u;
			MEM32(g_esp + 0xACu) = 0u;
			MEM32(g_esp + 0xB0u) = 0x3F800000u;
			MEM32(g_esp + 0x84u) = MEM32(eax);
			MEM32(g_esp + 0x88u) = MEM32(eax + 4u);
			MEM32(g_esp + 0x8Cu) = MEM32(eax + 8u);
			eax = ebx_2 + 1u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpawnGroupNodePointFormat_VA;
			MEM32(g_esp + 0x24u) = eax;
			eax = x86_call(vcFormat_entry, 0x0009F258u, 0);
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			ecx = g_esp + 0x48u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			x86_call(crt_strncpy, 0x0009F266u, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x80u;
			edx = g_esp + 0x50u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xAu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xBu;
			family = MEM32(g_esp);
			type = MEM32(g_esp + 4u);
			start_data = MEM32(g_esp + 8u);
			start_data_size = MEM32(g_esp + 0xCu);
			GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
			edi_2 = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			object_handle = MEM32(g_esp);
			point_index = MEM32(g_esp + 4u);
			PointNodeSetSpawnGroupPoint(object_handle, point_index);
			g_esp = g_esp + 0x24u;
			if (edi_2 != 0u)
			{
				if (edi_2 != GameObjectLastHandle)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					handle = MEM32(g_esp);
					GameObjectFromHandle(handle, &ignored_3, &ignored, &ignored_2);
					g_esp = g_esp + 4u;
				}
				ecx = Node_rotation_BITS(node)[3];
				edx = Node_rotation_BITS(node)[6];
				ebx_2 = MEM32(g_esp + 8u);
				MEM32(g_esp + 0x1Cu) = Node_rotation_BITS(node)[0];
				eax = Node_rotation_BITS(node)[1];
				MEM32(g_esp + 0x20u) = ecx;
				ecx = Node_rotation_BITS(node)[4];
				MEM32(g_esp + 0x24u) = edx;
				edx = Node_rotation_BITS(node)[7];
				MEM32(g_esp + 0x28u) = eax;
				eax = Node_rotation_BITS(node)[2];
				MEM32(g_esp + 0x2Cu) = ecx;
				ecx = Node_rotation_BITS(node)[5];
				MEM32(g_esp + 0x30u) = edx;
				edx = Node_rotation_BITS(node)[8];
				MEM32(g_esp + 0x34u) = eax;
				MEM32(g_esp + 0x38u) = ecx;
				ecx = SpawnGroupNode_points(node);
				eax = g_esp + 0x1Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				MEM32(g_esp + 0x40u) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx + ebx_2 + 0xCu;
				eax = g_esp + 0xCCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				MEM32(g_esp + 0x18u) = 0u;
				MEM32(g_esp + 0x1Cu) = 0u;
				MEM32(g_esp + 0x20u) = 0u;
				out = MEM32(g_esp);
				a = MEM32(g_esp + 4u);
				b = MEM32(g_esp + 8u);
				Matrix3x3Multiply(out, a, b);
				ecx = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				edx = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				eax = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				ecx = g_esp + 0xDCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				matrix = MEM32(g_esp);
				heading = MEM32(g_esp + 4u);
				pitch = MEM32(g_esp + 8u);
				roll = MEM32(g_esp + 0xCu);
				MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = SpawnGroupNode_points(node) + ebx_2;
				eax = g_esp + 0x2Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				placed_handle = MEM32(g_esp);
				angle_delta = MEM32(g_esp + 4u);
				position = MEM32(g_esp + 8u);
				GameObjectSetPlacement(placed_handle, angle_delta, position);
				g_esp = g_esp + 0x28u;
			}
			ebx_2 = MEM32(g_esp + 0x18u);
			eax = SpawnGroupNode_point_count(node);
			MEM32(g_esp + 8u) = MEM32(g_esp + 8u) + 0x30u;
		} while ((int32_t)ebx_2 < (int32_t)eax);
	}
	edi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_ebp = ebp_2;
	*p_edi = edi_2;
}

/* Reads an object of the SpawnGroupNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SpawnGroupNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t spawn_file, uint32_t type, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, object_handle = 0, parent = 0, ptr = 0, size = 0, to = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 8u;
	saved_version = version;
	edi = spawn_file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	MEM32(g_esp) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	to = esi_2 + 0x42Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F518u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x438u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F525u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x474u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F532u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x444u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F53Fu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x448u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F54Cu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x44Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F559u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x468u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F566u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x46Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F573u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x470u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F583u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x450u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F590u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x454u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F59Du, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x458u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5AAu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x45Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5B7u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x460u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5C4u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x464u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5D1u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x478u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5DEu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x47Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5EEu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x434u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F5FBu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x43Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F608u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x440u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F615u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x418u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F622u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x420u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F62Fu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x488u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F63Cu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x424u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F649u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x428u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F659u, 2, file, to);
	ignored_2 = g_edx;
	ebx_2 = esi_2 + 0xD0u;
	to = ebx_2;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F666u, 2, file, to);
	ignored_2 = g_edx;
	ebp_2 = esi_2 + 0xD4u;
	to = ebp_2;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F673u, 2, file, to);
	edx = g_edx;
	eax = MEM32(esi_2 + 0xD8u);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0009F686u, 1, ptr);
		ignored_3 = g_eax;
		ignored = g_ecx;
		edx = g_edx;
	}
	size = (MEM32(ebp_2) * 3u) << 4;
	g_edx = edx;
	x86_call(crt_malloc, 0x0009F698u, 1, size);
	eax = g_eax;
	edx = g_edx;
	MEM32(esi_2 + 0xD8u) = eax;
	ebp_2 = 0u;
	if ((int32_t)MEM32(ebx_2) > 0)
	{
		ebx_2 = 0u;
		do
		{
			count = 1u;
			buffer = MEM32(esi_2 + 0xD8u) + ebx_2;
			file = edi;
			FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
			buffer = ebx_2 + MEM32(esi_2 + 0xD8u) + 0xCu;
			file = edi;
			FileReadMatrix(file, buffer);
			ebx_2 += 0x30u;
			ebp_2++;
		} while ((int32_t)ebp_2 < (int32_t)MEM32(esi_2 + 0xD0u));
	}
	to = esi_2 + 0x48Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F6F0u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x490u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F6FDu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x41Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F70Au, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x480u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F717u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x498u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F724u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x410u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F731u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x4A0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F73Eu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x4A4u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F74Bu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x4A8u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F75Bu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x4ACu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F768u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x4B0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F775u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x430u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F782u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xE0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0009F78Fu, 2, file, to);
	ignored_2 = g_edx;
	ebx_2 = saved_version;
	ebp_2 = 0u;
	MEM32(esi_2 + 0x4B8u) = 0u;
	if ((int32_t)ebx_2 >= 1)
	{
		to = g_esp + 4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F7AEu, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x4BCu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F7BBu, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x4C0u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F7C8u, 2, file, to);
		ignored_2 = g_edx;
		to = esi_2 + 0x4C4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F7D5u, 2, file, to);
		ignored_2 = g_edx;
	}
	MEM32(esi_2 + 0x4D0u) = ebp_2;
	if ((int32_t)ebx_2 >= 2)
	{
		file = edi;
		GameObjectLoad(file, &eax, &ignored_2);
		file = edi;
		MEM32(esi_2 + 0x4B8u) = eax;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(esi_2 + 0x4D0u) = eax;
	}
	if ((int32_t)ebx_2 > 3)
	{
		to = esi_2 + 0xE4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F810u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 <= 4)
		MEM32(esi_2 + 0xDCu) = 1u;
	else
	{
		to = esi_2 + 0xDCu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F825u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 5)
	{
		to = esi_2 + 0x4C8u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F846u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 8)
	{
		to = esi_2 + 0x4D4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F85Bu, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 9 && (int32_t)ebx_2 < 0xE)
	{
		to = g_esp + 4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F873u, 2, file, to);
		ignored_2 = g_edx;
		if (MEM32(g_esp + 4u) == ebp_2)
			f0 = 0.0f;
		else
			f0 = 1.0;
		MEMF(esi_2 + 0x4DCu) = (float)f0;
	}
	if ((int32_t)ebx_2 > 0xA)
	{
		to = esi_2 + 0x484u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F8A4u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 0xB)
	{
		to = esi_2 + 0x4D8u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F8B9u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 0xC)
	{
		to = esi_2 + 0x4CCu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F8CEu, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)ebx_2 > 0xD)
	{
		to = esi_2 + 0x4DCu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0009F8E3u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = esi_2 + 0x27Cu;
	ecx = 0x64u;
	do
	{
		MEM32(eax - 0x194u) = ebp_2;
		MEM32(eax) = ebp_2;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 4u;
	} while (t1 != 1u);
	edi = MEM32(g_esp);
	MEM32(esi_2 + 0x40u) = MEM32(esi_2 + 0x40u) | 0x142u;
	MEM32(esi_2 + 0x494u) = vcGameTime;
	MEM32(esi_2 + 0x414u) = 0xFFFFFFFFu;
	MEM32(esi_2 + 0x49Cu) = 1u;
	MEM32(esi_2 + 0x40Cu) = ebp_2;
	if ((int32_t)ebx_2 < 3)
	{
		object_handle = edi;
		GameObjectDestroyChildren(object_handle);
	}
	parent = edi;
	SpawnGroupNodeCreatePoints(ebx_2, esi_2, parent, &ignored_3, &ebp_2, &edi);
	MEM32(esi_2 + 0x4B4u) = x87_ftol(FLOAT_AT(esi_2 + 0x428u));
	if ((int32_t)ebp_2 < (int32_t)MEM32(esi_2 + 0x41Cu))
	{
		x86_call(vcRandom_entry, 0x0009F96Cu, 0);
		eax = g_eax;
		ignored = g_ecx;
		MEM32(esi_2 + 0x4B4u) = MEM32(esi_2 + 0x4B4u) + x86_urem64(0u, eax, MEM32(esi_2 + 0x41Cu));
	}
	eax = edi;
	g_esp = g_esp + 8u;
	return eax;
}

/* Updates the emitter identified by arg0: it checks its state, manages its spawn timers using vcGameTime
   and vcRandom, creates game objects with GameObjectCreate (clamping positions to LevelBoundsMin/Max),
   and maintains its pool of spawned object handles. */
uint32_t SpawnGroupNodeUpdate(uint32_t group_handle)
{
	bool L_09FC6F = false, L_09FCFE = false, L_09FD13 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t a = 0, a_2 = 0, ai = 0, ai_data = 0, attach_flags = 0, b = 0, b_2 = 0, behaviour = 0, clear = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, emitter = 0, end = 0, entity = 0, esi = 0, family = 0, flags = 0, groups = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, mask = 0, matrix = 0, matrix_2 = 0, name = 0, node_handle = 0, out = 0, owner = 0, pitch = 0, point = 0, position = 0, roll = 0, set = 0, set_2 = 0, slot = 0, start = 0, start_data = 0, start_data_size = 0, table = 0, target_node = 0, theme_number = 0, type = 0, value = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	ebp = group_handle;
	g_esp = g_esp - 0xA8u;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	ebx = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	ecx = Node_state(esi);
	eax = 2u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp) = 0xFFFFFFFFu;
	MEM32(g_esp + 0x90u) = 0u;
	MEM32(g_esp + 0x94u) = 2u;
	MEM32(g_esp + 0x98u) = 4u;
	MEM32(g_esp + 0x1Cu) = 0u;
	if (ecx == 2u || EditorModeOn != ebx || (uint32_t)SpawnGroupNode_active(esi) == ebx)
	{
		g_esp = g_esp + 0xA8u;
		return eax;
	}
	eax = SpawnGroupNode_launching(esi);
	if (eax != ebx)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi != ebx)
		{
			node_handle = Node_parent(esi);
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				node_handle = Node_parent(esi);
				PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == ebx)
			{
				clear = 0x10u;
				set_2 = ebx;
				handle = MEM32(edi + 0x194u);
				x86_call(vcSceneObjectChangeFlags_entry, 0x0009FB48u, 3, handle, set_2, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
				groups = 0x1010u;
				handle = MEM32(edi + 0x194u);
				eax = vcSceneObjectSetCollisionGroups(handle, groups);
				SpawnGroupNode_launching(esi) = ebx;
				SpawnGroupNode_active(esi) = ebx;
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			b = eax + 8u;
			a_2 = edi + 8u;
			out = g_esp + 0x9Cu;
			MEM32(g_esp + 4u) = MEM32(MEM32(MEM32(eax) + 0x30u));
			VectorSubtract(out, a_2, b, &ignored_3, &ignored);
			b_2 = g_esp + 0x9Cu;
			eax = g_esp + 0x9Cu;
			a = eax;
			f0 = Vector3DotProduct(a, b_2);
			f1 = x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(g_esp + 4u));
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f1, f0, 0u);
			if (!(f1 <= f0))
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			clear = 0x10u;
			set_2 = ebx;
			handle = MEM32(edi + 0x194u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x0009FAFDu, 3, handle, set_2, clear);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			groups = 0x1010u;
			handle = MEM32(edi + 0x194u);
			vcSceneObjectSetCollisionGroups(handle, groups);
		}
		SpawnGroupNode_launching(esi) = ebx;
	}
	node_handle = ebp;
	eax = SpawnGroupNodeHasSpawnedAll(node_handle);
	if (eax != 0u)
	{
		Node_state(esi) = 2;
		g_esp = g_esp + 0xA8u;
		return eax;
	}
	eax = SpawnGroupNode_spawn_mode(esi);
	if (eax == 1u || eax == 5u)
		L_09FD13 = true;
	else
	{
		if (eax != 3u)
		{
			do
			{
				if (L_09FCFE || eax != 2u)
				{
					if (L_09FCFE || eax != 4u)
					{
						if (!L_09FCFE)
						{
							if (eax != 6u)
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							edi = MEM32(GameObjectFamilies(11) + 0x4Cu);
							ebx = MEM32(edi + 0x28u);
							ebp = 0u;
							MEM32(g_esp + 4u) = 0u;
							if ((int32_t)ebx > 0)
							{
								do
								{
									eax = MEM32((MEM32(edi) + 0x1Cu) * ebp + MEM32(edi + 0x24u));
									if ((int32_t)(eax & 0x7F800000u) > 0)
									{
										node_handle = eax;
										eax = SpawnGroupNodeCountAlive(node_handle);
										MEM32(g_esp + 4u) = MEM32(g_esp + 4u) + eax;
									}
									ebp++;
								} while ((int32_t)ebp < (int32_t)ebx);
							}
							eax = MEM32(g_esp + 4u);
							if (SpawnGroupNode_quota(esi) <= (int32_t)eax)
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							SpawnGroupNode_quota(esi) = x87_ftol(FLOAT_AT(esi + 0x428u));
							eax = SpawnGroupNode_quota_jitter(esi);
							overflow = 0u;
							zero = eax == 0u;
							negative = eax >> 31;
						}
						L_09FCFE = false;
						L_09FD13 = (negative ^ overflow) | zero;
						if (!L_09FD13)
						{
							x86_call(vcRandom_entry, 0x0009FD05u, 0);
							eax = g_eax;
							ignored = g_ecx;
							SpawnGroupNode_quota(esi) += x86_urem64(0u, eax, (uint32_t)SpawnGroupNode_quota_jitter(esi));
							L_09FD13 = true;
						}
					}
					if (!L_09FD13)
					{
						if (!L_09FD13)
						{
							eax = SpawnGroupNode_spawned(esi);
							if (SpawnGroupNode_quota(esi) <= (int32_t)eax)
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							eax = vcGameTime;
							if (eax < SpawnGroupNode_next_time(esi))
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							f0_2 = (double)(int32_t)SpawnGroupNode_interval_jitter(esi);
							SpawnGroupNode_next_time(esi) = SpawnGroupNode_interval(esi) * 0x3E8u + eax;
							if (f0_2 > 0.0f)
							{
								x86_call(vcRandom_entry, 0x0009FC59u, 0);
								eax = g_eax;
								ignored = g_ecx;
								SpawnGroupNode_next_time(esi) += x86_urem64(0u, eax, SpawnGroupNode_interval_jitter(esi) * 0x3E8u);
							}
							L_09FC6F = true;
						}
					}
				}
				else
				{
					if (SpawnGroupNode_quota(esi) <= SpawnGroupNode_spawned(esi))
					{
						g_esp = g_esp + 0xA8u;
						return eax;
					}
					L_09FC6F = true;
				}
				if (L_09FD13)
					break;
				if (L_09FD13)
					break;
				if (L_09FC6F)
				{
					L_09FC6F = false;
					SpawnGroupNode_quota(esi) = x87_ftol(FLOAT_AT(esi + 0x428u));
					t1 = SpawnGroupNode_quota_jitter(esi);
					t2 = t1 - ebx;
					overflow = x86_overflow_sub32(t1, ebx, 0u);
					zero = t2 == 0u;
					negative = t2 >> 31;
					L_09FCFE = true;
				}
			} while (L_09FCFE);
		}
		if (!L_09FD13)
		{
			if (!L_09FD13)
			{
				eax = vcGameTime;
				if (eax < SpawnGroupNode_next_time(esi))
				{
					g_esp = g_esp + 0xA8u;
					return eax;
				}
				f0_2 = (double)(int32_t)SpawnGroupNode_interval_jitter(esi);
				SpawnGroupNode_next_time(esi) = SpawnGroupNode_interval(esi) * 0x3E8u + eax;
				L_09FD13 = !(f0_2 > 0.0f);
				if (!L_09FD13)
				{
					x86_call(vcRandom_entry, 0x0009FBD1u, 0);
					eax = g_eax;
					ignored = g_ecx;
					SpawnGroupNode_next_time(esi) += x86_urem64(0u, eax, SpawnGroupNode_interval_jitter(esi) * 0x3E8u);
					L_09FD13 = true;
				}
			}
		}
	}
	if (L_09FD13)
	{
		emitter = esi;
		eax = EmitterGetAttachedEntity(emitter);
		if (eax != 0u)
		{
			node_handle = Node_parent(esi);
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			eax = 0u;
			ebx = 1u;
			MEM32(g_esp + 0x1Cu) = 1u;
			if (edi == 0u)
			{
				SpawnGroupNode_launching(esi) = eax;
				SpawnGroupNode_active(esi) = eax;
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			name = SpawnText_VA;
			handle = MEM32(edi + 0x194u);
			eax = ObjectFindEmbeddedChildIndex(handle, name);
			ecx = SpawnGroupNode_points(esi);
			position = ecx;
			matrix_2 = ecx + 0xCu;
			slot = eax;
			handle = MEM32(edi + 0x194u);
			SceneObjectGetAttachedTransform(handle, slot, matrix_2, position, &ignored_3, &ignored);
			SpawnGroupNode_point_count(esi) = ebx;
		}
		if ((uint32_t)SpawnGroupNode_placement(esi) == 0u)
		{
			handle = Players(0);
			x86_call(ObjectHandleIsAlive, 0x0009FDAFu, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				eax = Players(0);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				eax = Player_entity(eax);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				ebp = 0u;
				if (SpawnGroupNode_point_count(esi) <= 0)
					SpawnGroupNode_point(esi) = (int16_t)MEM16(g_esp + 0x18u);
				else
				{
					ecx = 0u;
					ebx = eax + 8u;
					do
					{
						edi = (ecx * 3u) << 4;
						b_2 = SpawnGroupNode_points(esi) + edi;
						a = ebx;
						f0 = VectorDistance(a, b_2);
						if (f0 > FLOAT_AT(g_esp + 0x14u))
						{
							MEMF(g_esp + 0x14u) = (float)f0;
							MEM32(g_esp + 0x18u) = ebp;
						}
						end = SpawnGroupNode_points(esi) + edi;
						start = ebx;
						SceneRaycastIsClear(start, end, &eax, &ebp);
						if (eax == 0u)
							MEM32(g_esp) = ebp;
						ebp++;
						ecx = (int16_t)ebp;
					} while ((int32_t)ecx < SpawnGroupNode_point_count(esi));
					if (MEM16(g_esp) != 0xFFFFu)
						SpawnGroupNode_point(esi) = (int16_t)MEM16(g_esp);
					else
						SpawnGroupNode_point(esi) = (int16_t)MEM16(g_esp + 0x18u);
				}
			}
		}
		eax = MEM32(g_esp + 0x1Cu);
		ebp = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		if (eax == 0u)
		{
			eax = (uint32_t)SpawnGroupNode_counts(esi)[2] + SpawnGroupNode_counts(esi)[1] + SpawnGroupNode_counts(esi)[0];
			if ((int32_t)eax <= (int32_t)ebp)
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			ebx = esi + 0x454u;
			MEM32(g_esp + 4u) = ebx;
		}
		else
		{
			ebx = esi + 0x454u;
			eax = 1u;
			MEM32(g_esp + 4u) = ebx;
		}
		for (;;)
		{
			ecx = MEM32(esi + 0x420u);
			edx = 0u;
			eax--;
			MEM32(g_esp + 0x14u) = eax;
			if ((int32_t)MEM32(esi + 0x418u) <= (int32_t)ecx)
				break;
			if (MEM32(esi + 0x410u) == 1u)
			{
				t3 = MEM32(esi + 0x414u) + 1u;
				eax = t3;
				MEM32(esi + 0x414u) = eax;
				if ((int32_t)t3 < 0 || (int32_t)MEM32(esi + 0xD0u) <= (int32_t)eax)
					MEM32(esi + 0x414u) = edx;
			}
			MEMF(g_esp + 8u) = (float)FLOAT_AT(((MEM32(esi + 0x414u) * 3u) << 4) + MEM32(esi + 0xD8u));
			MEMF(g_esp + 0xCu) = (float)FLOAT_AT(((MEM32(esi + 0x414u) * 3u) << 4) + MEM32(esi + 0xD8u) + 4u);
			MEMF(g_esp + 0x10u) = (float)FLOAT_AT(((MEM32(esi + 0x414u) * 3u) << 4) + MEM32(esi + 0xD8u) + 8u);
			x86_rep_stos32(g_esp + 0x34u, 0u, 0x17u);
			ecx = MEM32(g_esp + 0xCu);
			MEM32(g_esp + 0x68u) = 0u;
			MEM32(g_esp + 0x40u) = 0u;
			MEM32(g_esp + 0x44u) = 0u;
			MEM32(g_esp + 0x48u) = 0u;
			MEM32(g_esp + 0x34u) = MEM32(g_esp + 8u);
			MEM32(g_esp + 0x3Cu) = MEM32(g_esp + 0x10u);
			t4 = MEM32(esi + 0x410u);
			MEM32(g_esp + 0x70u) = edx;
			MEM32(g_esp + 0x74u) = edx;
			MEM32(g_esp + 0x38u) = ecx;
			if (t4 == edx)
			{
				eax = ebp;
				edx = (int32_t)eax >> 31;
				t5 = x86_srem64(edx, eax, 3u);
				MEM32(g_esp) = (MEM32(g_esp + 0x90u + t5 * 4u) * 5u) << 2;
				f0_2 = (double)(int32_t)MEM32(g_esp);
				MEM32(g_esp) = (x86_sdiv64(edx, eax, 3u) * 5u) << 3;
				MEMF(g_esp + 0x34u) = (float)x87_round(f0_2 + FLOAT_AT(g_esp + 8u));
				MEMF(g_esp + 0x3Cu) = (float)x87_round((double)(int32_t)MEM32(g_esp) + FLOAT_AT(g_esp + 0x10u));
			}
			if ((double)LevelBoundsMax(0) < FLOAT_AT(g_esp + 0x34u))
				MEM32(g_esp + 0x34u) = LevelBoundsMax_BITS(0);
			if ((double)LevelBoundsMin(0) > FLOAT_AT(g_esp + 0x34u))
				MEM32(g_esp + 0x34u) = LevelBoundsMin_BITS(0);
			if ((double)LevelBoundsMax(1) < FLOAT_AT(g_esp + 0xCu))
				MEM32(g_esp + 0x38u) = LevelBoundsMax_BITS(1);
			if ((double)LevelBoundsMin(1) > FLOAT_AT(g_esp + 0x38u))
				MEM32(g_esp + 0x38u) = LevelBoundsMin_BITS(1);
			if ((double)LevelBoundsMax(2) < FLOAT_AT(g_esp + 0x3Cu))
				MEM32(g_esp + 0x3Cu) = LevelBoundsMax_BITS(2);
			if ((double)LevelBoundsMin(2) > FLOAT_AT(g_esp + 0x3Cu))
				MEM32(g_esp + 0x3Cu) = LevelBoundsMin_BITS(2);
			roll = g_esp + 0x2Cu;
			pitch = g_esp + 0x28u;
			heading = g_esp + 0x24u;
			matrix = ((MEM32(esi + 0x414u) * 3u) << 4) + MEM32(esi + 0xD8u) + 0xCu;
			MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
			ecx = MEM32(g_esp + 0x24u);
			edx = MEM32(g_esp + 0x28u);
			MEM32(g_esp + 0x48u) = MEM32(g_esp + 0x2Cu);
			eax = MEM32(g_esp + 0x18u);
			MEM32(g_esp + 0x40u) = ecx;
			MEM32(g_esp + 0x44u) = edx;
			MEM32(g_esp + 0x4Cu) = 0u;
			MEM32(g_esp + 0x50u) = 0u;
			MEM32(g_esp + 0x54u) = 0u;
			if ((int32_t)eax >= 0 && (int32_t)eax < 2 && (int32_t)MEM32(ebx - 4u) <= (int32_t)ebp)
			{
				ebp = 0u;
				if ((int32_t)MEM32(ebx) > 0 && (int32_t)MEM32(ebx - 0xCu) > 0)
				{
					ebx += 4u;
					MEM32(g_esp + 0x18u) = eax + 1u;
					MEM32(g_esp + 4u) = ebx;
				}
			}
			eax = MEM32(esi + 0x47Cu);
			MEM32(g_esp + 0x20u) = ebp + 1u;
			MEM32(g_esp + 0x78u) = 0xFFFFFFFFu;
			if (eax != 2u)
				MEM32(g_esp + 0x78u) = eax;
			start_data_size = 0x5Cu;
			start_data = g_esp + 0x34u;
			type = MEM32(ebx - 0x10u);
			family = 2u;
			GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
			edi = eax;
			MEM32(g_esp + 0x30u) = edi;
			if (edi == 0u)
				break;
			if (edi != GameObjectLastHandle)
			{
				handle = edi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				ebp = eax;
			}
			else
				ebp = GameObjectLastObject;
			MEM32(ebp + 0x240u) = MEM32(esi + 0x4D8u);
			eax = MEM32(g_esp + 0x1Cu);
			MEM32(ebp + 0x260u) = MEM32(esi + 0x4DCu);
			if (eax != 0u)
			{
				clear = 0u;
				set_2 = 0x10u;
				handle = MEM32(ebp + 0x194u);
				x86_call(vcSceneObjectChangeFlags_entry, 0x000A01BBu, 3, handle, set_2, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
				groups = 0x1010u;
				handle = MEM32(ebp + 0x194u);
				vcSceneObjectSetCollisionGroups(handle, groups);
				MEM32(esi + 0x278u) = edi;
			}
			if (MEM32(MEM32(MEM32(ebp) + 0xE8u)) != 0u)
			{
				point = ebp + 8u;
				LevelTerrainGetHeight(point, &ignored_3, &ebx, &ebp, &esi, &f0);
				MEMF(g_esp) = (float)f0;
				if (f0 != -1.0)
				{
					eax = MEM32(ebp);
					if (eax == 0u)
						f0_2 = 2e+01;
					else
						f0_2 = FLOAT_AT(MEM32(eax + 0x30u));
					if (x87_round(FLOAT_AT(ebp + 0xCu) - f0_2) < FLOAT_AT(g_esp))
						MEMF(ebp + 0xCu) = (float)x87_round(f0_2 + FLOAT_AT(g_esp));
				}
			}
			behaviour = MEM32(ebx + 8u);
			eax = EntityPoolAllocate(behaviour);
			index = eax;
			MEM32(ebp + 0x198u) = eax;
			eax = EntityAIFromIndex(index);
			edi = eax;
			EntityAI_behaviour_instance(edi) = -1;
			EntityAI_kind(edi) = 1;
			EntityAI_attention_radius(edi) = MEM32(esi + 0x42Cu);
			eax = MEM32(esi + 0x430u);
			EntityAI_battle_range(edi) = eax;
			if (eax == 0u)
				EntityAI_battle_range(edi) = 0x3E8;
			eax = MEM32(g_esp + 4u);
			EntityAI_group_limit(edi) = MEM32(eax + 0x14u);
			MEM32(edi + 0x30u) = MEM32(esi + 0x434u);
			EntityAI_behaviour(edi) = MEM32(eax + 8u);
			EntityAI_origin_BITS(edi)[0] = MEM32(g_esp + 8u);
			EntityAI_origin_BITS(edi)[1] = MEM32(g_esp + 0xCu);
			EntityAI_origin_BITS(edi)[2] = MEM32(g_esp + 0x10u);
			EntityAI_destination_BITS(edi)[0] = MEM32(g_esp + 8u);
			EntityAI_destination_BITS(edi)[1] = MEM32(g_esp + 0xCu);
			EntityAI_destination_BITS(edi)[2] = MEM32(g_esp + 0x10u);
			EntityAI_transform(edi) = MEM32(esi + 0x480u);
			EntityAI_start_mode(edi) = MEM32(esi + 0x484u);
			EntityAI_skill(edi) = MEM32(esi + 0x438u);
			ai = edi;
			EntityAI_skill_tier(edi) = MEM32(esi + 0x43Cu);
			AISetAimScatterFromSkill(ai);
			ai = edi;
			EntityAISetTypeIndex(ai);
			EntityAI_group_mode(edi) = MEM32(esi + 0x4A0u);
			EntityAI_group_spacing(edi) = MEM32(esi + 0x4A4u);
			EntityAI_formation(edi) = MEM32(esi + 0x4A8u);
			EntityAI_activity_radius_BITS(edi) = MEM32(esi + 0x474u);
			EntityAI_group_id(edi) = MEM32(esi + 0x4B0u);
			EntityAI_group_refresh(edi) = MEM32(esi + 0x4ACu);
			EntityAI_channels(edi) = MEM32(esi + 0xDCu);
			value = MEM32(MEM32(ebp) + 0xFCu);
			entity = ebp;
			table = EntityAIs_VA;
			EntityAISetKind(eax, table, entity, value);
			EntityAI_assigned_target(edi) = MEM32(esi + 0x4B8u);
			EntityAI_target_type(edi) = MEM32(esi + 0x4D4u);
			set = MEM32(esi + 0x4BCu);
			ebx = edi + 8u;
			mask = 1u;
			flags = ebx;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0x4C0u);
			mask = 4u;
			flags = ebx;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0x4C4u);
			mask = 2u;
			flags = ebx;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0x4C8u);
			mask = 8u;
			flags = ebx;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0x4CCu);
			mask = 0x20u;
			flags = ebx;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0xE0u) & 8u;
			mask = 8u;
			flags = edi;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0xE0u) & 0x10u;
			mask = 0x10u;
			flags = edi;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0xE0u) & 0x20u;
			mask = 0x20u;
			flags = edi;
			FlagsSetMask(flags, mask, set);
			set = MEM32(esi + 0xE0u) & 0x100u;
			mask = 0x100u;
			flags = edi;
			FlagsSetMask(flags, mask, set);
			EntityAI_flags(edi) |= 4u;
			eax = MEM32(esi + 0x47Cu);
			if (eax != 2u)
			{
				MEM32(ebp + 0x184u) = eax;
				EntityAI_team(edi) = MEM32(esi + 0x47Cu);
			}
			else
			{
				MEM32(ebp + 0x184u) = 0xFFFFFFFFu;
				EntityAI_team(edi) = -1;
			}
			ebx = MEM32(g_esp + 0x30u);
			EntityAI_owner(edi) = ebx;
			eax = MEM32(esi + 0x498u);
			if (eax != 0xFFFFFFFFu)
			{
				theme_number = eax;
				ai = edi;
				AISetTheme(ai, theme_number);
			}
			eax = EntityAI_owner(edi);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			owner = eax;
			ai = edi;
			AIInitialize(ai, owner);
			MEM32(esi + MEM32(esi + 0x420u) * 4u + 0xE8u) = ebx;
			MEM32(esi + MEM32(esi + 0x420u) * 4u + 0x27Cu) = 1u;
			eax = MEM32(esi + 0x4D0u);
			edx = MEM32(esi + 0x420u) + 1u;
			MEM32(esi + 0x40Cu) = MEM32(esi + 0x40Cu) + 1u;
			MEM32(esi + 0x420u) = edx;
			if (eax != 0u && (eax & 0x3F800u) == 0x7000u)
			{
				ai_data = edi;
				GameObjectDetachAttachment(ai_data);
				edx = MEM32(esi + 0x4D0u);
				if ((edx & 0x3F800u) == 0x7000u)
				{
					eax = MEM32(esi + 0xE4u);
					ecx = 1u;
					if (((eax >> 8) & 2u) != 0u)
						ecx = 0xFFFFFFFFu;
					attach_flags = eax;
					direction = ecx;
					target_node = edx;
					ai_data = edi;
					GameObjectSetTarget(ai_data, target_node, direction, attach_flags);
				}
			}
			eax = MEM32(g_esp + 0x14u);
			if ((int32_t)eax <= 0)
				break;
			eax = MEM32(g_esp + 0x14u);
			ebp = MEM32(g_esp + 0x20u);
			ebx = MEM32(g_esp + 4u);
		}
		g_esp = g_esp + 0xA8u;
		return eax;
	}
}

/* reads the handle stored at entry and passes it to SpawnGroupNodeUpdate, returning the result. */
uint32_t SpawnGroupNodeUpdateFromHandle(uint32_t entry)
{
	uint32_t eax = 0, group_handle = 0;
	uint32_t stack = 0;

	stack = GameObjectEntry_handle(entry);
	group_handle = stack;
	eax = SpawnGroupNodeUpdate(group_handle);
	return eax;
}

/* Initializes a game object's fields (flag 0x142 at +0x40, vcGameTime, child counts 3/4), stores
   SpawnGroupNodeUpdateFromHandle at object+8, allocates a 0x90-byte buffer at object+0xD8 with
   crt_malloc, zeroes the two 0x64-entry arrays at object+0xE8 and object+0x27C, and calls
   GameObjectCopyFromTemplate and SpawnGroupNodeCreatePoints. */
void SpawnGroupNodeInitialize(uint32_t data, uint32_t node, uint32_t entry, uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, object_handle = 0, parent = 0, size = 0, template = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;

	saved_entry = entry;
	ebp = handle;
	ebx = data;
	template = ebx;
	object_handle = ebp;
	esi = node;
	edx = GameObjectCopyFromTemplate(object_handle, template);
	Node_flags(esi) |= 0x142u;
	MEM32(saved_entry + 8u) = 0xA0620u;
	edi = 0u;
	if ((int32_t)NodeStart_argument(ebx) < 0)
		return;
	ebx = 3u;
	size = 0x90u;
	SpawnGroupNode_point_capacity(esi) = 3;
	g_edx = edx;
	x86_call(crt_malloc, 0x000A067Fu, 1, size);
	eax = g_eax;
	edx = g_edx;
	SpawnGroupNode_points(esi) = eax;
	SpawnGroupNode_point_count(esi) = edi;
	SpawnGroupNode_next_time(esi) = vcGameTime;
	SpawnGroupNode_entity_types(esi)[1] = -1;
	SpawnGroupNode_entity_types(esi)[2] = -1;
	SpawnGroupNode_theme(esi) = -1;
	SpawnGroupNode_point(esi) = -1;
	SpawnGroupNode_active(esi) = 1;
	SpawnGroupNode_ai_channels(esi) = 1u;
	SpawnGroupNode_target_type(esi) = -1;
	SpawnGroupNode_attention_radius(esi) = edi;
	SpawnGroupNode_battle_range(esi) = edi;
	SpawnGroupNode_entity_types(esi)[0] = 4;
	SpawnGroupNode_counts(esi)[0] = edi;
	SpawnGroupNode_counts(esi)[1] = edi;
	SpawnGroupNode_counts(esi)[2] = edi;
	SpawnGroupNode_skill(esi) = 3;
	SpawnGroupNode_activity_radius_BITS(esi) = edi;
	SpawnGroupNode_group_limits(esi)[0] = edi;
	SpawnGroupNode_group_limits(esi)[1] = edi;
	SpawnGroupNode_group_limits(esi)[2] = edi;
	MEM32(esi + 0x488u) = edi;
	MEM32(esi + 0x478u) = edi;
	SpawnGroupNode_side(esi) = edi;
	MEM32(esi + 0x434u) = edi;
	SpawnGroupNode_behaviours(esi)[0] = edi;
	SpawnGroupNode_behaviours(esi)[1] = edi;
	SpawnGroupNode_behaviours(esi)[2] = edi;
	SpawnGroupNode_skill_tier(esi) = edi;
	SpawnGroupNode_interval(esi) = edi;
	MEM32(esi + 0x440u) = edi;
	SpawnGroupNode_member_limit(esi) = edi;
	SpawnGroupNode_spawn_mode(esi) = edi;
	SpawnGroupNode_members_made(esi) = edi;
	SpawnGroupNode_ai_transform(esi) = edi;
	SpawnGroupNode_ai_start_mode(esi) = edi;
	MEM32(esi + 0x428u) = edi;
	SpawnGroupNode_quota(esi) = edi;
	SpawnGroupNode_placement(esi) = edi;
	SpawnGroupNode_group_mode(esi) = edi;
	SpawnGroupNode_group_spacing(esi) = edi;
	SpawnGroupNode_formation(esi) = edi;
	SpawnGroupNode_group_refresh(esi) = edi;
	SpawnGroupNode_group_id(esi) = edi;
	SpawnGroupNode_spawned(esi) = edi;
	SpawnGroupNode_ai_flags(esi) = edi;
	SpawnGroupNode_target(esi) = edi;
	SpawnGroupNode_ai_flag_settings(esi)[0] = edi;
	SpawnGroupNode_ai_flag_settings(esi)[1] = edi;
	SpawnGroupNode_ai_flag_settings(esi)[2] = edi;
	SpawnGroupNode_ai_flag_settings(esi)[3] = edi;
	SpawnGroupNode_ai_flag_settings(esi)[4] = edi;
	SpawnGroupNode_path(esi) = edi;
	SpawnGroupNode_path_options(esi) = edi;
	SpawnGroupNode_launching(esi) = edi;
	SpawnGroupNode_friendly_reticle(esi) = edi;
	SpawnGroupNode_launch_speed_BITS(esi) = edi;
	eax = esi + 0x27Cu;
	ecx = 0x64u;
	do
	{
		MEM32(eax - 0x194u) = edi;
		MEM32(eax) = edi;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 4u;
	} while (t1 != 1u);
	parent = ebp;
	SpawnGroupNodeCreatePoints(ebx, esi, parent, &ignored, &ebp, &edi);
}

/* The SpawnGroupNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnGroupNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, data_5 = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, group_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, node = 0, node_2 = 0, node_handle = 0, object_2 = 0, object_handle = 0, ptr = 0, receiver = 0, sender = 0;
	uint32_t saved_object = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_object = object;
	edx = entry;
	eax = message;
	ebx = GameObjectEntry_handle(edx);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax == 0x2AF9u)
			{
				eax = 1u;
				return eax;
			}
			if (eax == 0x2AFAu)
			{
				data_4 = data;
				SpawnGroupNodeSendStateToMembers(ebx, data_4, object);
				eax = 1u;
				return eax;
			}
			if (eax != 0xF001u)
			{
				if (eax != 0x2B8Eu)
				{
					if (eax != 0x3F1u)
					{
						if (eax != 0x3EDu)
						{
							if (eax == 0xF003u)
							{
								esi = data;
								node_2 = object;
								EntityFindNearestObject(esi, node_2);
								eax = 1u;
								return eax;
							}
							if (eax != 0xFFFAu)
							{
								eax = 0u;
								return eax;
							}
							node_handle = ebx;
							NodeDestroySubtree(node_handle, &ignored, &edx);
							esi = saved_object;
							ptr = SpawnGroupNode_points(esi);
							g_edx = edx;
							x86_call(crt_free, 0x000A0A21u, 1, ptr);
							ignored = g_eax;
							ignored_2 = g_ecx;
							edx = g_edx;
							SpawnGroupNode_points(esi) = 0u;
							eax = 1u;
							return eax;
						}
						edi = data;
						esi = object + 0xE8u;
						ebp = 0x64u;
						do
						{
							eax = MEM32(esi);
							if (eax != 0u)
							{
								data_size = 4u;
								data_5 = edi;
								receiver = eax;
								sender = ebx;
								message_id = 0x3EDu;
								x86_call(GameObjectSendMessage, 0x000A09C7u, 5, message_id, sender, receiver, data_5, data_size);
							}
							esi += 4u;
							t1 = ebp;
							ebp = t1 - 1u;
						} while (t1 != 1u);
						eax = 1u;
						return eax;
					}
					edi = data;
					esi = object + 0xE8u;
					ebp = 0x64u;
					do
					{
						eax = MEM32(esi);
						if (eax != 0u)
						{
							data_size = 4u;
							data_5 = edi;
							receiver = eax;
							sender = ebx;
							message_id = 0x3F1u;
							x86_call(GameObjectSendMessage, 0x000A0985u, 5, message_id, sender, receiver, data_5, data_size);
						}
						esi += 4u;
						t2 = ebp;
						ebp = t2 - 1u;
					} while (t2 != 1u);
					eax = 1u;
					return eax;
				}
				esi = object;
				group_handle = ebx;
				Node_state(esi) = 1;
				SpawnGroupNodeUpdate(group_handle);
				Node_state(esi) = 2;
				eax = 1u;
				return eax;
			}
			edi = data;
			esi = object + 0xE8u;
			ebp = 0x64u;
			do
			{
				eax = MEM32(esi);
				if (eax != 0u)
				{
					data_size = 0x28u;
					data_5 = edi;
					receiver = eax;
					sender = ebx;
					message_id = 0xF001u;
					x86_call(GameObjectSendMessage, 0x000A090Du, 5, message_id, sender, receiver, data_5, data_size);
				}
				esi += 4u;
				t3 = ebp;
				ebp = t3 - 1u;
			} while (t3 != 1u);
			eax = 1u;
			return eax;
		}
		object_2 = object;
		data_3 = data;
		object_handle = ebx;
		GameObjectDrawLineStrip(object_handle, object_2, data_3);
		eax = 1u;
		return eax;
	}
	node = object;
	data_2 = data;
	handle = ebx;
	entry = edx;
	SpawnGroupNodeInitialize(data_2, node, entry, handle);
	eax = 1u;
	return eax;
}

/* Registers the SpawnGroupNode type (Node 15), the levels' "spawn group", "battle pods", "pod spawn":
   fills its GameObjectType and stores it in its family. */
void SpawnGroupNode_Register(uint32_t family)
{
	GameObjectType_size(SpawnGroupNodeType_VA) = 0x4E0u;
	GameObjectType_startup(SpawnGroupNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(SpawnGroupNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(SpawnGroupNodeType_VA) = 0xA0820u;
	GameObjectType_load(SpawnGroupNodeType_VA) = 0x9F4C0u;
	GameObjectType_collect(SpawnGroupNodeType_VA) = 0x385E0u;
	GameObjectType_version(SpawnGroupNodeType_VA) = 0xEu;
	GameObjectType_flags(SpawnGroupNodeType_VA) = 0u;
	GameObjectFamily_types(family)[15] = SpawnGroupNodeType_VA;
}

/* Once, creates the three SplashMWavText splash sounds and the BulletHitsWaterMWavText sound through
   vcObjectListCreate and then sets the loaded flag at 0x20F370. */
void WaterNodeInitSounds(void)
{
	uint32_t count = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0;

	if ((uint32_t)WaterSoundsMade == 0u)
	{
		range_max = 0x43340000u;
		range_min = 0x41A00000u;
		snd_name = Splash1MWavText_VA;
		count = 1u;
		list = WaterSplashSounds_VA;
		vcObjectListCreate(list, count, snd_name, range_min, range_max);
		range_max = 0x43340000u;
		range_min = 0x41A00000u;
		snd_name = Splash2MWavText_VA;
		count = 1u;
		list = WaterSplashSounds(1);
		vcObjectListCreate(list, count, snd_name, range_min, range_max);
		range_max = 0x43340000u;
		range_min = 0x41A00000u;
		snd_name = Splash3MWavText_VA;
		count = 1u;
		list = WaterSplashSounds(2);
		vcObjectListCreate(list, count, snd_name, range_min, range_max);
		range_max = 0x447A0000u;
		range_min = 0x42C80000u;
		snd_name = BulletHitsWaterMWavText_VA;
		count = 2u;
		list = WaterBulletHitSounds_VA;
		vcObjectListCreate(list, count, snd_name, range_min, range_max);
	}
	WaterSoundsMade = 1u;
}

/* Collects a node (Node_Collect) and the vcObject it holds at +0xD4 (vcObjectCollectChanged), returning
   the two results ORed. The Collect of SkyNode and WaterNode. */
uint32_t SkyWaterNode_Collect(uint32_t object_handle, uint32_t list)
{
	uint32_t changed = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_list;
	changed = esi;
	node_handle = edi;
	eax = Node_Collect(node_handle, changed);
	edi = eax;
	list = esi;
	handle = MEM32(ebx + 0xD4u);
	eax = x86_call(vcObjectCollectChanged_entry, 0x000A375Du, 2, handle, list);
	eax |= edi;
	return eax;
}

/* The WaterNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t WaterNode_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	eax = WaterSecondaryScene;
	esi = 0u;
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000A3782u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		WaterSecondaryScene = esi;
	}
	eax = WaterPrimaryScene;
	if (eax != esi)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x000A379Au, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		WaterPrimaryScene = esi;
	}
	if ((uint32_t)WaterSoundsMade != esi)
	{
		list = WaterSplashSounds_VA;
		vcObjectListRelease(list);
		list = WaterSplashSounds(1);
		vcObjectListRelease(list);
		list = WaterSplashSounds(2);
		vcObjectListRelease(list);
		list = WaterBulletHitSounds_VA;
		vcObjectListRelease(list);
	}
	eax = WaterThunderSound;
	WaterSoundsMade = esi;
	if (eax != esi)
	{
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000A37EBu, 1, handle);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		WaterThunderSound = esi;
		WaterThunderTime = esi;
	}
	return eax;
}

/* Hands back the word at +0xD0 of the node a handle names (the first word of its type's own record: a
   Node's base record is 0xD0 long), or -1 when the handle names none. It means something else in each
   type (SkyNode.kind, ...); PlayerViewRender and GameFrameProcess draw the screen quads of the nodes
   where it is 2. */
void WaterNodeGetKind(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, handle = 0, ignored = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(eax + 0xD0u);
		*p_eax = eax;
		return;
	}
	eax = 0xFFFFFFFFu;
	*p_eax = eax;
}

/* When the water sounds are loaded, picks one of the three splash sounds at 0x20F290 with
   vcRandomCosmetic and plays it at point through vcObjectListGetNext and vcSoundPlayAtPoint. */
uint32_t WaterPlayRandomSplash(uint32_t point)
{
	uint32_t eax = 0, ignored = 0, list = 0, position = 0, sound_handle = 0;
	uint32_t stack = 0, saved_point = 0;

	saved_point = point;
	eax = WaterSoundsMade;
	if (eax != 0u)
	{
		x86_call(vcRandomCosmetic_entry, 0x000A386Eu, 0);
		eax = g_eax;
		ignored = g_ecx;
		stack = saved_point;
		list = x86_urem64(0u, eax, 3u) * 9u * 8u + WaterSplashSounds_VA;
		eax = vcObjectListGetNext(list);
		sound_handle = eax;
		position = stack;
		eax = vcSoundPlayAtPoint(sound_handle, position);
	}
	return eax;
}

/* When the water sounds are loaded, plays the BulletHitsWaterMWavText sound at 0x20F248 at point through
   vcObjectListGetNext and vcSoundPlayAtPoint. */
uint32_t WaterPlayBulletHitSound(uint32_t point)
{
	uint32_t eax = 0, list = 0, position = 0, sound_handle = 0;
	uint32_t saved_point = 0;

	eax = WaterSoundsMade;
	if (eax != 0u)
	{
		saved_point = point;
		list = WaterBulletHitSounds_VA;
		eax = vcObjectListGetNext(list);
		sound_handle = eax;
		position = saved_point;
		eax = vcSoundPlayAtPoint(sound_handle, position);
	}
	return eax;
}

/* Per frame, for each WaterNode of kind 1: now and then (a random 9 to 29 s after the last) plays the
   rolling thunder sound (0x20F374) at a random point above the player (vcSoundPlayAtPoint), and updates
   its water. */
uint32_t WaterNodesUpdateWithThunder(uint32_t ecx, uint32_t camera)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, position = 0, sound_handle = 0;
	uint32_t saved_eax = 0;
	double f0 = 0;

	edi = MEM32(GameObjectFamilies(11) + 0x50u);
	eax = MEM32(edi + 0x28u);
	ebx = 0u;
	g_esp = g_esp - 0xCu;
	saved_eax = eax;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	ebp = camera;
	do
	{
		eax = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ecx, &ignored);
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
			if (MEM32(esi + 0xD0u) == 1u)
			{
				eax = MEM32(esi + 0xD4u);
				if (eax != vcObjectCacheHandle)
				{
					if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
						eax = 0u;
					else
					{
						vcObjectCacheHandle = eax;
						ecx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
						eax = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
						vcObjectCacheData = eax;
					}
				}
				else
					eax = vcObjectCacheData;
				if (MEM32(eax) == 1u && WaterThunderSound != 0u && (uint32_t)WaterThunderTime < vcGameTime && EditorModeOn == 0u)
				{
					MEM32(g_esp) = 0u;
					MEM32(g_esp + 4u) = 0u;
					MEM32(g_esp + 8u) = 0u;
					g_ecx = ecx;
					x86_call(vcRandomCosmeticSpread_entry, 0x000A39C8u, 0);
					ecx = g_ecx;
					f0 = x87_pop();
					MEM32(g_esp + 4u) = 0x447A0000u;
					MEMF(g_esp) = (float)x87_round(f0 * 6e+03);
					x86_call(vcRandomCosmeticSpread_entry, 0x000A39DFu, 0);
					ecx = g_ecx;
					f0 = x87_pop();
					position = g_esp;
					sound_handle = WaterThunderSound;
					MEMF(g_esp + 8u) = (float)x87_round(f0 * 6e+03);
					vcSoundPlayAtPoint(sound_handle, position);
					x86_call(vcRandomCosmetic_entry, 0x000A3A02u, 0);
					eax = g_eax;
					ignored_3 = g_ecx;
					WaterThunderTime = x86_urem64(0u, eax, 0x4E20u) + vcGameTime + 0x251Cu;
				}
				arg1 = ebp;
				arg0 = MEM32(esi + 0xD4u);
				x86_call(vcLineEffectDraw, 0x000A3A2Au, 2, arg0, arg1);
				ecx = g_ecx;
			}
		}
		eax = saved_eax;
		ebx++;
	} while ((int32_t)ebx < (int32_t)eax);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Looks through the WaterNodes of kind 0 for the first whose water object (+0xD4) has the point (x and z
   of arg0) inside its bounds, and hands back that object, or 0. */
void WaterNodeFindObjectAtPoint(uint32_t point, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t box = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, position = 0, result = 0, rotation = 0;
	uint32_t saved_eax = 0;

	edi = MEM32(GameObjectFamilies(11) + 0x50u);
	eax = MEM32(edi + 0x28u);
	ebx = 0u;
	g_esp = g_esp - 0x18u;
	saved_eax = eax;
	if ((int32_t)eax <= 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		return;
	}
	ebp = point;
	for (;;)
	{
		eax = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
			if (MEM32(esi + 0xD0u) == 0u)
			{
				eax = MEM32(esi + 0xD4u);
				if (eax != vcObjectCacheHandle)
				{
					if (eax != 0u && (eax & ~0xFFFFFFu) == 0u)
					{
						vcObjectCacheHandle = eax;
						*p_ecx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
						eax = MEM32((eax & 0xFFFFu) * 0x4Cu + *p_ecx);
						vcObjectCacheData = eax;
						if (eax != 0u)
						{
							position = eax + 0x24u;
							rotation = eax;
							box = eax + 0x60u;
							result = g_esp;
							*p_ecx = BoundingBoxTransformByMatrix(result, box, rotation, position);
							if (FLOAT_AT(ebp) >= FLOAT_AT(g_esp) && FLOAT_AT(ebp) <= FLOAT_AT(g_esp + 0xCu) && FLOAT_AT(ebp + 8u) >= FLOAT_AT(g_esp + 8u) && FLOAT_AT(ebp + 8u) <= FLOAT_AT(g_esp + 0x14u))
								break;
						}
					}
				}
				else
				{
					eax = vcObjectCacheData;
					if (eax != 0u)
					{
						position = eax + 0x24u;
						rotation = eax;
						box = eax + 0x60u;
						result = g_esp;
						*p_ecx = BoundingBoxTransformByMatrix(result, box, rotation, position);
						if (FLOAT_AT(ebp) >= FLOAT_AT(g_esp) && FLOAT_AT(ebp) <= FLOAT_AT(g_esp + 0xCu) && FLOAT_AT(ebp + 8u) >= FLOAT_AT(g_esp + 8u) && FLOAT_AT(ebp + 8u) <= FLOAT_AT(g_esp + 0x14u))
							break;
					}
				}
			}
		}
		ebx++;
		if ((int32_t)saved_eax <= (int32_t)ebx)
		{
			eax = 0u;
			g_esp = g_esp + 0x18u;
			*p_eax = eax;
			return;
		}
	}
	eax = MEM32(esi + 0xD4u);
	g_esp = g_esp + 0x18u;
	*p_eax = eax;
}

/* Recreates the two shared water objects (class 11, from the name pointers primary_name and
   secondary_name) into globals 0x20F368 and 0x20F36C, and when reregister is set first unregisters and
   then re-registers them on every family-11 object whose 0xD0 state is 0 through
   ObjectSetPrimarySceneObject and ObjectSetSecondarySceneObject. */
void WaterObjectsRebuild(uint32_t primary_name, uint32_t secondary_name, uint32_t reregister)
{
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, object_handle = 0, set = 0, type = 0;
	uint32_t saved_reregister = 0, saved_secondary_name = 0, saved_primary_name = 0;

	saved_primary_name = primary_name;
	saved_secondary_name = secondary_name;
	saved_reregister = reregister;
	esi = 0u;
	if (reregister != 0u)
	{
		edi = MEM32(GameObjectFamilies(11) + 0x50u);
		ebx = MEM32(edi + 0x28u);
		ebp = 0u;
		if ((int32_t)esi < (int32_t)ebx)
		{
			do
			{
				eax = MEM32((MEM32(edi) + 0x1Cu) * ebp + MEM32(edi + 0x24u));
				if ((int32_t)(eax & 0x7F800000u) > 0)
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						esi = eax;
					}
					else
						esi = GameObjectLastObject;
					if (MEM32(esi + 0xD0u) == 0u)
					{
						object_handle = 0u;
						handle = MEM32(esi + 0xD4u);
						ObjectSetPrimarySceneObject(handle, object_handle, &ebx, &ebp);
						object_handle = 0u;
						handle = MEM32(esi + 0xD4u);
						ObjectSetSecondarySceneObject(handle, object_handle, &ebx, &ebp);
					}
					esi = 0u;
				}
				ebp++;
			} while ((int32_t)ebp < (int32_t)ebx);
		}
		eax = WaterSecondaryScene;
		if (eax != esi)
		{
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x000A3C13u, 1, handle);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			WaterSecondaryScene = esi;
		}
		eax = WaterPrimaryScene;
		if (eax != esi)
		{
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x000A3C2Bu, 1, handle);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			WaterPrimaryScene = esi;
		}
	}
	eax = saved_secondary_name;
	if (MEM8(eax) != 0u && WaterSecondaryScene == esi)
	{
		name = eax;
		type = 0xBu;
		eax = x86_call(vcObjectGet_entry, 0x000A3C4Du, 2, type, name);
		WaterSecondaryScene = eax;
		if (eax != esi)
		{
			clear = 0x14u;
			set = esi;
			handle = eax;
			x86_call(vcSceneObjectChangeFlags_entry, 0x000A3C62u, 3, handle, set, clear);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			eax = WaterSecondaryScene;
			vcObjectCacheResolve(&eax, &ignored_2);
			MEM32(eax + 0x104u) = esi;
			MEM32(eax + 0x100u) = esi;
		}
	}
	eax = saved_primary_name;
	if (MEM8(eax) != 0u && WaterPrimaryScene == esi)
	{
		name = eax;
		type = 0xBu;
		eax = x86_call(vcObjectGet_entry, 0x000A3C94u, 2, type, name);
		WaterPrimaryScene = eax;
		if (eax != esi)
		{
			clear = 0x14u;
			set = esi;
			handle = eax;
			x86_call(vcSceneObjectChangeFlags_entry, 0x000A3CA9u, 3, handle, set, clear);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			eax = WaterPrimaryScene;
			vcObjectCacheResolve(&eax, &ignored_2);
			MEM32(eax + 0x104u) = esi;
			MEM32(eax + 0x100u) = esi;
		}
	}
	if (saved_reregister != esi)
	{
		edi = MEM32(GameObjectFamilies(11) + 0x50u);
		ebx = MEM32(edi + 0x28u);
		ebp = 0u;
		if ((int32_t)ebx <= (int32_t)esi)
			return;
		do
		{
			eax = MEM32((MEM32(edi) + 0x1Cu) * ebp + MEM32(edi + 0x24u));
			if ((int32_t)(eax & 0x7F800000u) > 0)
			{
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					esi = eax;
				}
				else
					esi = GameObjectLastObject;
				if (MEM32(esi + 0xD0u) == 0u)
				{
					object_handle = WaterPrimaryScene;
					handle = MEM32(esi + 0xD4u);
					ObjectSetPrimarySceneObject(handle, object_handle, &ebx, &ebp);
					object_handle = WaterSecondaryScene;
					handle = MEM32(esi + 0xD4u);
					ObjectSetSecondarySceneObject(handle, object_handle, &ebx, &ebp);
				}
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)ebx);
	}
}

/* Ensures the shared water objects exist by calling WaterObjectsRebuild with the names at 0x1A285C and
   0x1A2874 when either global is null, then registers globals 0x20F368 and 0x20F36C on the node's 0xD4
   object with ObjectSetPrimarySceneObject and ObjectSetSecondarySceneObject. */
void WaterNodeSetSharedObjects(uint32_t ebx, uint32_t ebp, uint32_t node)
{
	uint32_t eax = 0, handle = 0, object_handle = 0, primary_name = 0, reregister = 0, secondary_name = 0;

	eax = WaterPrimaryScene;
	if (eax == 0u || WaterSecondaryScene == 0u)
	{
		reregister = 0u;
		secondary_name = WaterNodeSplashParticlesText_VA;
		primary_name = WaterRippleParticlesText_VA;
		WaterObjectsRebuild(primary_name, secondary_name, reregister);
		eax = WaterPrimaryScene;
	}
	if (eax != 0u)
	{
		object_handle = eax;
		handle = WaterNode_object(node);
		ObjectSetPrimarySceneObject(handle, object_handle, &ebx, &ebp);
	}
	eax = WaterSecondaryScene;
	if (eax != 0u)
	{
		object_handle = eax;
		handle = WaterNode_object(node);
		ObjectSetSecondarySceneObject(handle, object_handle, &ebx, &ebp);
	}
}

/* Applies a water state taken from edi+0x74 to the node (0xD0) and its object (0xD4, addref'd from
   edi+0x78, given scene flags 0x14 by vcSceneObjectChangeFlags and vcSceneObjectSetCollisionGroups),
   setting 0xC8 to 1 unless the state is 2, in which case it caches the object via vcClassByType and tags
   it with 0x1CFE1. */
void WaterNodeApplyState(uint32_t node, uint32_t handle, uint32_t ebp, uint32_t data)
{
	uint32_t clear = 0, eax = 0, esi = 0, groups = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, template = 0;

	template = data;
	object_handle = handle;
	esi = node;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = NodeStart_argument(data);
	WaterNode_kind(esi) = eax;
	if (eax == 0u)
	{
		handle_2 = NodeStart_object(data);
		x86_call(vcObjectAddRef_entry, 0x000A3DFAu, 1, handle_2);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		clear = 0x14u;
		set = 0u;
		handle_2 = eax;
		WaterNode_object(esi) = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000A3E0Au, 3, handle_2, set, clear);
		ignored_3 = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		groups = 4u;
		handle_2 = WaterNode_object(esi);
		vcSceneObjectSetCollisionGroups(handle_2, groups);
		WaterNodeSetSharedObjects(handle, ebp, esi);
	}
	else if ((int32_t)eax <= 0 || (int32_t)eax > 2)
		WaterNode_object(esi) = 0u;
	else
	{
		handle_2 = NodeStart_object(data);
		x86_call(vcObjectAddRef_entry, 0x000A3DDAu, 1, handle_2);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		WaterNode_object(esi) = eax;
	}
	if ((uint32_t)WaterNode_kind(esi) != 2u)
	{
		Node_state(esi) = 1;
		return;
	}
	eax = WaterNode_object(esi);
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x14Cu) = 0x1CFE1u;
		Node_state(esi) = 1;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		Node_state(esi) = 1;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x14Cu) = 0x1CFE1u;
	Node_state(esi) = 1;
}

/* The WaterNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t WaterNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, node_handle = 0, object_2 = 0, object_handle = 0, position = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	ebx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFF9u)
	{
		data_2 = data;
		node = object;
		WaterNodeApplyState(node, ebx, ebp, data_2);
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AF9u)
	{
		eax = object;
		ecx = WaterNode_object(eax);
		if (ecx == 0u || (uint32_t)WaterNode_kind(eax) != 0u)
		{
			eax = 1u;
			return eax;
		}
		position = eax + 0x7Cu;
		matrix = eax + 0x88u;
		handle = ecx;
		SceneObjectSetTransform(handle, matrix, position);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AF8u)
	{
		data_3 = data;
		object_handle = ebx;
		GameObjectSendMessageToChildren(object_handle, data_3, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFBu)
	{
		MEM32(data) = WaterNode_object(object);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFCu)
	{
		data_3 = data;
		object_2 = saved_object;
		GameObjectCloneAttachedObject(object_2, data_3);
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	node_handle = ebx;
	NodeDestroySubtree(node_handle, &ignored, &ignored_3);
	esi = saved_object;
	handle = WaterNode_object(esi);
	x86_call(vcObjectRelease_entry, 0x000A3FB1u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	WaterNode_object(esi) = 0u;
	eax = 1u;
	return eax;
}

/* Reads an object of the WaterNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t WaterNode_Load(uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t bytes = 0, clear = 0, eax = 0, ebp = 0, ebx = 0, edi_2 = 0, esi_2 = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, max_range = 0, min_range = 0, name = 0, primary_name = 0, reregister = 0, secondary_name = 0, set = 0, snd_handle = 0, sound = 0, sound_handle = 0, to = 0, type_2 = 0;
	uint32_t saved_eax = 0;

	ebx = version;
	ebp = file;
	load_file = ebp;
	g_esp = g_esp - 0x80u;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x80u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	edi_2 = esi_2 + 0xD0u;
	to = edi_2;
	file = ebp;
	x86_call(vcFileReadU32_entry, 0x000A403Bu, 2, file, to);
	ignored_2 = g_edx;
	file = ebp;
	eax = x86_call(vcObjectLoad_entry, 0x000A4041u, 1, file);
	edi_2 = MEM32(edi_2);
	MEM32(esi_2 + 0xD4u) = eax;
	if (edi_2 != 0u || eax == 0u)
	{
		if (edi_2 == 2u)
		{
			vcObjectCacheResolve(&eax, &ignored_2);
			if (eax == 0u)
			{
				eax = saved_eax;
				g_esp = g_esp + 0x80u;
				return eax;
			}
			MEM32(eax + 0x14Cu) = 0x1CFE1u;
			eax = saved_eax;
			g_esp = g_esp + 0x80u;
			return eax;
		}
		if (edi_2 != 1u)
		{
			eax = saved_eax;
			g_esp = g_esp + 0x80u;
			return eax;
		}
		vcObjectCacheResolve(&eax, &ignored_2);
		if (MEM32(eax) != edi_2)
		{
			eax = saved_eax;
			g_esp = g_esp + 0x80u;
			return eax;
		}
		eax = LevelObjectGetTypeFlags();
		if ((eax & 1u) == 0u || WaterThunderSound != 0u)
		{
			eax = saved_eax;
			g_esp = g_esp + 0x80u;
			return eax;
		}
		type_2 = 0x1Du;
		x86_call(vcObjectCreate_entry, 0x000A415Bu, 1, type_2);
		eax = g_eax;
		ignored_2 = g_edx;
		name = RollingThunderLoopMWavText_VA;
		type_2 = 0xFu;
		WaterThunderSound = eax;
		eax = x86_call(vcObjectGet_entry, 0x000A416Cu, 2, type_2, name);
		esi_2 = eax;
		snd_handle = esi_2;
		sound_handle = WaterThunderSound;
		SoundSlotSetObject(sound_handle, snd_handle);
		max_range = 0x469C4000u;
		min_range = 0x44FA0000u;
		sound = WaterThunderSound;
		SoundObjectSetRange(sound, min_range, max_range);
		handle = esi_2;
		x86_call(vcObjectRelease_entry, 0x000A4196u, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		x86_call(vcRandomCosmetic_entry, 0x000A419Eu, 0);
		eax = g_eax;
		ignored = g_ecx;
		WaterThunderTime = x86_urem64(0u, eax, 0x2710u) + vcGameTime;
		eax = saved_eax;
		g_esp = g_esp + 0x80u;
		return eax;
	}
	clear = 0x14u;
	set = edi_2;
	handle = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000A4065u, 3, handle, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	groups = 4u;
	handle = MEM32(esi_2 + 0xD4u);
	vcSceneObjectSetCollisionGroups(handle, groups);
	if ((int32_t)ebx < 1)
	{
		WaterNodeSetSharedObjects(ebx, ebp, esi_2);
		eax = saved_eax;
		g_esp = g_esp + 0x80u;
		return eax;
	}
	MEM8(g_esp + 0x40u) = 0u;
	edi_2 = g_esp + 0x41u;
	x86_rep_stos32(edi_2, 0u, 0xFu);
	edi_2 += 0x3Cu;
	MEM16(edi_2) = 0u;
	MEM8(edi_2 + 2u) = 0u;
	MEM8(g_esp) = 0u;
	edi_2 = g_esp + 1u;
	x86_rep_stos32(edi_2, 0u, 0xFu);
	edi_2 += 0x3Cu;
	MEM16(edi_2) = 0u;
	MEM8(edi_2 + 2u) = 0u;
	bytes = 0x40u;
	to = g_esp + 0x40u;
	file = ebp;
	x86_call(vcFileReadBytes_entry, 0x000A40B2u, 3, file, to, bytes);
	bytes = 0x40u;
	to = g_esp;
	file = ebp;
	x86_call(vcFileReadBytes_entry, 0x000A40BFu, 3, file, to, bytes);
	if (WaterPrimaryScene == 0u || WaterSecondaryScene == 0u)
	{
		reregister = 1u;
		secondary_name = g_esp;
		primary_name = g_esp + 0x40u;
		WaterObjectsRebuild(primary_name, secondary_name, reregister);
	}
	WaterNodeInitSounds();
	WaterNodeSetSharedObjects(ebx, ebp, esi_2);
	eax = saved_eax;
	g_esp = g_esp + 0x80u;
	return eax;
}

/* Registers the WaterNode type (Node 16), its assets fx_water_splash01 and the splash sounds: fills its
   GameObjectType and stores it in its family. */
void WaterNode_Register(uint32_t family)
{
	GameObjectType_size(WaterNodeType_VA) = 0xD8u;
	GameObjectType_startup(WaterNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(WaterNodeType_VA) = 0xA3770u;
	GameObjectType_state_machine(WaterNodeType_VA) = 0xA3E90u;
	GameObjectType_load(WaterNodeType_VA) = 0xA3FD0u;
	GameObjectType_collect(WaterNodeType_VA) = 0xA3720u;
	GameObjectType_version(WaterNodeType_VA) = 1u;
	GameObjectType_flags(WaterNodeType_VA) = 0u;
	GameObjectFamily_types(family)[16] = WaterNodeType_VA;
}

/* Copies the 0x54-byte path node record at source into destination. */
void PathNodeCopy(uint32_t destination, uint32_t source)
{
	uint32_t eax = 0, ecx = 0;

	eax = source;
	ecx = destination;
	PathGraphNode_open(ecx) = PathGraphNode_open(eax);
	PathGraphNode_dead_end(ecx) = PathGraphNode_dead_end(eax);
	PathGraphNode_index(ecx) = PathGraphNode_index(eax);
	PathGraphNode_object(ecx) = PathGraphNode_object(eax);
	PathGraphNode_position_BITS(ecx)[0] = PathGraphNode_position_BITS(eax)[0];
	PathGraphNode_position_BITS(ecx)[1] = PathGraphNode_position_BITS(eax)[1];
	PathGraphNode_position_BITS(ecx)[2] = PathGraphNode_position_BITS(eax)[2];
	PathGraphNode_neighbour_count(ecx) = PathGraphNode_neighbour_count(eax);
	PathGraphNode_link_range(ecx) = PathGraphNode_link_range(eax);
	PathGraphNode_neighbours(ecx)[0] = PathGraphNode_neighbours(eax)[0];
	PathGraphNode_neighbours(ecx)[1] = PathGraphNode_neighbours(eax)[1];
	PathGraphNode_neighbours(ecx)[2] = PathGraphNode_neighbours(eax)[2];
	PathGraphNode_neighbours(ecx)[3] = PathGraphNode_neighbours(eax)[3];
	PathGraphNode_neighbours(ecx)[4] = PathGraphNode_neighbours(eax)[4];
	PathGraphNode_neighbours(ecx)[5] = PathGraphNode_neighbours(eax)[5];
	PathGraphNode_neighbours(ecx)[6] = PathGraphNode_neighbours(eax)[6];
	PathGraphNode_neighbours(ecx)[7] = PathGraphNode_neighbours(eax)[7];
	PathGraphNode_neighbours(ecx)[8] = PathGraphNode_neighbours(eax)[8];
	PathGraphNode_neighbours(ecx)[9] = PathGraphNode_neighbours(eax)[9];
}

/* Before a route search: sets every path node's flag (+0x44) to 1 and clears its two distances and its
   back link (+0x48, +0x4C, +0x50). */
void PathNodeSearchReset(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = 0u;
	ecx = 0u;
	if (PathNodeCount <= 0)
		return;
	eax = PathGraphNode_dead_end_VA(PathNodes_VA);
	do
	{
		if ((int32_t)eax >= 0x26E2A8)
			break;
		MEM32(eax - 4u) = 1u;
		MEM32(eax) = edx;
		MEM32(eax + 8u) = edx;
		MEM32(eax + 4u) = edx;
		eax += 0x54u;
		ecx++;
	} while ((int32_t)ecx < PathNodeCount);
}

/* Cuts a route short: finds the node arg2 among the first arg1 nodes of the route arg0 (from +0xC; arg1
   at most count minus 1) and removes the nodes after it up to the one at index arg1, shifting the rest
   down and lowering the count at +0xFAC. */
void PathRouteCutAfterNode(uint32_t route, uint32_t count, uint32_t value)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t t1 = 0;

	eax = count;
	ebx = 0u;
	if ((int32_t)eax <= 0)
		return;
	ecx = route;
	edx = PathRoute_count(ecx) - 1u;
	if ((int32_t)edx < (int32_t)eax)
		eax = edx;
	edx = 0u;
	if ((int32_t)eax > 0)
	{
		edi = value;
		esi = ecx + 0xCu;
		do
		{
			if (MEM32(esi) == edi)
			{
				ebx = edx;
				break;
			}
			edx++;
			esi += 4u;
		} while ((int32_t)edx < (int32_t)eax);
	}
	esi = ebx + 1u;
	if ((int32_t)eax <= (int32_t)esi)
		return;
	edi = ecx + esi * 4u + 0xCu;
	ebx = eax - esi;
	do
	{
		MEM32(edi) = 0u;
		eax = esi;
		if ((int32_t)esi < PathRoute_count(ecx))
		{
			edx = edi;
			do
			{
				eax++;
				if (PathRoute_count(ecx) <= (int32_t)eax)
					MEM32(edx) = 0u;
				else
					MEM32(edx) = MEM32(edx + 4u);
				edx += 4u;
			} while ((int32_t)eax < PathRoute_count(ecx));
		}
		t1 = ebx;
		ebx = t1 - 1u;
		PathRoute_count(ecx)--;
	} while (t1 != 1u);
}

/* Returns 1 if the node at node has no neighbor index in its +0x18 list (count at +0x40) that points to
   a node whose +0x44 flag is set, else 0. */
uint32_t NodeHasNoActiveNeighbor(uint32_t node)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	eax = node;
	esi = PathGraphNode_neighbour_count(eax);
	ecx = 0u;
	if ((int32_t)esi <= 0)
	{
		eax = 1u;
		return eax;
	}
	edi = PathNodeCount;
	edx = eax + 0x18u;
	for (;;)
	{
		eax = MEM32(edx);
		if ((int32_t)eax >= 0 && (int32_t)eax < (int32_t)edi && PathGraphNode_open(PathNodes(eax)) != 0u)
			break;
		ecx++;
		edx += 4u;
		if ((int32_t)esi <= (int32_t)ecx)
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Returns the greater of the absolute X and Z differences between node node_index's position at 0x259A48
   + node_index*0x54 and the two floats at position, or -1 if node_index >= MEM32(0x26E260). */
double NodeDistanceXZ(uint32_t node_index, uint32_t position)
{
	uint32_t eax = 0, ecx = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = node_index;
	eax = stack;
	if (PathNodeCount <= (int32_t)eax)
	{
		f0 = -1.0;
		return f0;
	}
	ecx = position;
	eax = eax * 0x54u;
	f0 = fabs(x87_round((double)Vector3_x(ecx) - FLOAT_AT(eax + PathGraphNode_position_VA(PathNodes_VA))));
	stack = float_to_bits((float)fabs(x87_round((double)Vector3_z(ecx) - FLOAT_AT(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u)))));
	if (!(f0 > x87_float(stack)))
		f0 = x87_float(stack);
	return f0;
}

/* For every node in the global array, stores the NodeDistanceXZ to node first_index at +0x48 and to node
   second_index at +0x44. */
void NodeListComputeDistances(uint32_t first_index, uint32_t second_index)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0;

	stack = first_index;
	ebx = stack;
	if ((int32_t)ebx >= 0)
	{
		esi = PathNodeCount;
		eax = esi - 1u;
		t1 = ebx - eax;
		overflow = x86_overflow_sub32(ebx, eax, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != 0u)
		{
			edi = second_index;
			if ((int32_t)edi >= 0)
			{
				t2 = edi - eax;
				overflow = x86_overflow_sub32(edi, eax, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) != 0u)
				{
					edx = 0u;
					if ((int32_t)esi <= 0)
						return;
					ecx = PathGraphNode_position_VA(PathNodes_VA);
					do
					{
						if ((int32_t)ecx >= 0x26E268)
							break;
						eax = PathGraphNode_position_VA(PathNodes(ebx));
						if ((int32_t)edx < (int32_t)esi)
						{
							f0 = fabs(x87_round(FLOAT_AT(eax) - FLOAT_AT(ecx)));
							stack = float_to_bits((float)fabs(x87_round(FLOAT_AT(eax + 8u) - FLOAT_AT(ecx + 8u))));
							if (!(f0 > x87_float(stack)))
								f0 = x87_float(stack);
						}
						else
							f0 = -1.0;
						MEMF(ecx + 0x48u) = (float)f0;
						eax = PathGraphNode_position_VA(PathNodes(edi));
						if ((int32_t)edx < PathNodeCount)
						{
							f0 = fabs(x87_round(FLOAT_AT(eax) - FLOAT_AT(ecx)));
							stack = float_to_bits((float)fabs(x87_round(FLOAT_AT(eax + 8u) - FLOAT_AT(ecx + 8u))));
							if (!(f0 > x87_float(stack)))
								f0 = x87_float(stack);
						}
						else
							f0 = -1.0;
						MEMF(ecx + 0x44u) = (float)f0;
						esi = PathNodeCount;
						ecx += 0x54u;
						edx++;
					} while ((int32_t)edx < (int32_t)esi);
				}
			}
		}
	}
}

/* Compares two nodes for sorting: a +4 value of 0xFFFFFFFF sorts last, then a nonzero +8 sorts first,
   then the float at +0 ascending; returns -1, 0 or 1. */
uint32_t NodeCompare(uint32_t first, uint32_t second)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = first;
	eax = PathGraphNode_index(edx);
	ecx = second;
	if (eax == 0xFFFFFFFFu)
	{
		if ((uint32_t)PathGraphNode_index(ecx) == 0xFFFFFFFFu)
		{
			eax = 0u;
			return eax;
		}
		if (eax == 0xFFFFFFFFu)
		{
			eax = 1u;
			return eax;
		}
	}
	if ((uint32_t)PathGraphNode_index(ecx) == 0xFFFFFFFFu)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = PathGraphNode_position_BITS(edx)[0];
	if (eax != 0u)
	{
		if (PathGraphNode_position_BITS(ecx)[0] != 0u)
		{
			eax = 0u;
			return eax;
		}
		if (eax != 0u)
		{
			eax = 1u;
			return eax;
		}
	}
	if (PathGraphNode_position_BITS(ecx)[0] != 0u)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	if (FLOAT_AT(edx) > FLOAT_AT(ecx))
	{
		eax = 1u;
		return eax;
	}
	if (!(FLOAT_AT(edx) < FLOAT_AT(ecx)))
	{
		eax = 0u;
		return eax;
	}
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Appends node index node_index to the path list at path+0xC (count at +0xFAC, max 0x64) and accumulates
   the path cost at +0xFB4 using the new node's +0x50 cost or the NodeDistanceXZ from the previous node;
   returns 0 if the list is full, else 1. */
uint32_t PathAddNode(uint32_t path, uint32_t node_index)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, node_index_2 = 0, position = 0;
	double f0 = 0;

	edx = path;
	eax = PathRoute_count(edx);
	if ((int32_t)eax >= 0x64)
	{
		eax = 0u;
		return eax;
	}
	ecx = node_index;
	MEM32(edx + eax * 4u + 0xCu) = ecx;
	esi = PathRoute_count(edx);
	if ((int32_t)esi <= 0)
	{
		PathRoute_cost_BITS(edx) = PathGraphNode_distance_from_start_BITS(PathNodes(MEM32(edx + esi * 4u + 0xCu)));
		PathRoute_count(edx) = esi + 1u;
		eax = 1u;
		return eax;
	}
	position = PathGraphNode_position_VA(PathNodes(MEM32(edx + esi * 4u + 8u)));
	node_index_2 = ecx;
	f0 = NodeDistanceXZ(node_index_2, position);
	f0 = x87_round(f0 + (double)PathRoute_cost(edx));
	PathRoute_count(edx) = esi + 1u;
	eax = 1u;
	PathRoute_cost(edx) = (float)f0;
	return eax;
}

/* If node_index is a valid node index, copies the three floats at 0x259A48 + node_index*0x54 into
   position and returns 1; otherwise returns 0. */
uint32_t NodeGetPosition(uint32_t node_index, uint32_t position)
{
	uint32_t eax = 0, ecx = 0;

	eax = node_index;
	if ((int32_t)eax < 0 || PathNodeCount <= (int32_t)eax)
	{
		eax = 0u;
		return eax;
	}
	ecx = position;
	eax = eax * 0x54u;
	Vector3_x_BITS(ecx) = MEM32(eax + PathGraphNode_position_VA(PathNodes_VA));
	Vector3_y_BITS(ecx) = MEM32(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x4u));
	Vector3_z_BITS(ecx) = MEM32(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u));
	eax = 1u;
	return eax;
}

/* Looks up the path node that PathNodeGraphBuild made for a PointNode's handle (handle) and the index of
   one of its points (index) in the table at 0x259A40, and returns it, or 0. */
uint32_t PathNodeFindByObjectAndIndex(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edx = index;
	esi = handle;
	edi = PathNodeCount;
	eax = 0u;
	ecx = PathGraphNode_index_VA(PathNodes_VA);
	do
	{
		if ((int32_t)edi <= (int32_t)eax)
			break;
		if (MEM32(ecx - 4u) == esi && MEM32(ecx) == edx)
		{
			eax = PathNodes(eax);
			return eax;
		}
		ecx += 0x54u;
		eax++;
	} while ((int32_t)ecx < 0x26E264);
	eax = 0u;
	return eax;
}

/* Copies the route that PathFindNodeRoute built in route (start position, node indices from +0xC, count
   at +0xFAC and its cost fields) into the entity's route record at entity. */
void PathFindRouteCopyToEntity(uint32_t route, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	eax = route;
	ecx = entity;
	EntityRoute_found(ecx) = PathRoute_found(eax);
	EntityRoute_cost_BITS(ecx) = PathRoute_cost_BITS(eax);
	EntityRoute_index(ecx) = PathRoute_index(eax);
	EntityRoute_count(ecx) = PathRoute_count(eax);
	EntityRoute_start_BITS(ecx)[0] = PathRoute_start_BITS(eax)[0];
	EntityRoute_start_BITS(ecx)[1] = PathRoute_start_BITS(eax)[1];
	EntityRoute_start_BITS(ecx)[2] = PathRoute_start_BITS(eax)[2];
	esi = 0u;
	if (PathRoute_count(eax) <= 0)
		return;
	edx = ecx + 0xCu;
	edi = eax - ecx;
	do
	{
		MEM32(edx) = MEM32(edi + edx);
		esi++;
		edx += 4u;
	} while ((int32_t)esi < PathRoute_count(eax));
}

/* Zeroes 0x26E260 and initializes every record of the path node array from 0x259A88 to 0x26E2A8, setting
   the flag at record-4 to 1 and clearing the record's other fields, as called by PathNodeGraphBuild. */
void PathNodeReset(void)
{
	uint32_t edi = 0, edx = 0, esi = 0;

	esi = 0u;
	PathNodeCount = 0u;
	edx = PathGraphNode_dead_end_VA(PathNodes_VA);
	do
	{
		MEM32(edx - 4u) = 1u;
		MEM32(edx) = esi;
		MEM32(edx - 0x44u) = esi;
		MEM32(edx - 0x48u) = esi;
		MEM32(edx - 0x40u) = esi;
		MEM32(edx - 0x3Cu) = esi;
		MEM32(edx - 0x38u) = esi;
		MEM32(edx - 8u) = esi;
		MEM32(edx + 4u) = esi;
		MEM32(edx + 8u) = esi;
		MEM32(edx - 0x34u) = esi;
		edi = edx - 0x30u;
		edx += 0x54u;
		x86_rep_stos32(edi, 0u, 0xAu);
	} while ((int32_t)edx < 0x26E2A8);
}

/* Adds neighbor_index to the list of up to 10 nearest-neighbor indices (into the 0x54-byte records at
   0x259A40) of the record indexed by node_index, measuring distances with VectorDistance and replacing
   the farthest stored neighbor when the list is full and neighbor_index is nearer. */
void NearestNeighborIndexAdd(uint32_t node_index, uint32_t neighbor_index)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0, saved_esi = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0;

	stack_200000 = node_index;
	eax = stack_200000;
	esi = 0u;
	stack_14 = 0u;
	stack_10 = 0xFFFFFFFFu;
	if ((int32_t)eax >= 0)
	{
		ecx = PathNodeCount - 1u;
		t1 = eax - ecx;
		overflow = x86_overflow_sub32(eax, ecx, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != 0u)
		{
			ebp = neighbor_index;
			if ((int32_t)ebp >= 0)
			{
				t2 = ebp - ecx;
				overflow = x86_overflow_sub32(ebp, ecx, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) == 0u)
					return;
				edi = PathNodes(eax);
				eax = MEM32(edi + 0x40u);
				if ((int32_t)eax < 0xA)
				{
					MEM32(edi + eax * 4u + 0x18u) = ebp;
					if (esi != 0u)
						return;
					MEM32(edi + 0x40u) = MEM32(edi + 0x40u) + 1u;
					return;
				}
				b = PathGraphNode_position_VA(PathNodes(ebp));
				esi = edi + 8u;
				a = esi;
				f0 = VectorDistance(a, b);
				saved_esi = esi;
				stack = float_to_bits((float)f0);
				edx = 0u;
				esi = edi + 0x18u;
				do
				{
					stack_C = PathGraphNode_position_VA(PathNodes(MEM32(esi)));
					ebx = saved_esi;
					ecx = stack_C;
					f0_2 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack_200000 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0_2 * f0_2) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
					if (x87_float(stack_200000) > x87_float(stack_14))
					{
						stack_14 = stack_200000;
						stack_10 = edx;
					}
					esi += 4u;
					edx++;
				} while ((int32_t)edx < 0xA);
				ecx = stack_10;
				if ((int32_t)ecx >= 0 && x87_float(stack_14) > x87_float(stack))
				{
					eax = ecx;
					esi = 1u;
					MEM32(edi + eax * 4u + 0x18u) = ebp;
					if (esi == 0u)
						MEM32(edi + 0x40u) = MEM32(edi + 0x40u) + 1u;
					return;
				}
			}
		}
	}
}

/* Collects path points from GameObjectFamilies(11) objects via NodeGetOwnPart, adds each as a node with
   PathNodeCopy, then links pairs of nodes within the distance stored at offset 0xC using
   SceneRaycastIsClear and NearestNeighborIndexAdd, probably building a navigation graph. */
void PathNodeGraphBuild(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t destination = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, end = 0, esi = 0, neighbor_index = 0, node_handle = 0, node_index = 0, source = 0, start = 0;
	uint32_t stack = 0, saved_edx = 0, stack_60 = 0, stack_64 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x54u;
	PathNodeReset();
	ebx = 0u;
	MEM32(g_esp + 0x44u) = 1u;
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x50u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	x86_rep_stos32(g_esp + 0x18u, 0u, 0xAu);
	ebp = MEM32(GameObjectFamilies(11) + 0x48u);
	eax = MEM32(ebp + 0x28u);
	ecx = PathNodeCount;
	stack_60 = eax;
	stack_64 = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			edi = MEM32((MEM32(ebp) + 0x1Cu) * ebx + MEM32(ebp + 0x24u));
			if ((int32_t)(edi & 0x7F800000u) > 0)
			{
				node_handle = edi;
				eax = NodeGetOwnPart(node_handle);
				esi = eax;
				if (esi == 0u || (MEM8(esi + 0x2Cu) & 1u) == 0u)
					ecx = PathNodeCount;
				else
				{
					eax = MEM32(esi);
					MEM32(g_esp) = edi;
					edi = 0u;
					if ((int32_t)eax <= 0)
						ecx = PathNodeCount;
					else
					{
						ecx = PathNodeCount;
						ebx = 0u;
						do
						{
							eax = MEM32(esi + 8u) + ebx;
							MEM32(g_esp + 8u) = MEM32(eax);
							edx = MEM32(eax + 4u);
							eax = MEM32(eax + 8u);
							MEM32(g_esp + 0xCu) = edx;
							edx = MEM32(esi + 0x30u);
							MEM32(g_esp + 4u) = edi;
							MEM32(g_esp + 0x10u) = eax;
							MEM32(g_esp + 0x14u) = edx;
							if ((int32_t)ecx >= 0)
							{
								t1 = ecx - 0x3E7u;
								overflow = x86_overflow_sub32(ecx, 0x3E7u, 0u);
								zero = t1 == 0u;
								negative = t1 >> 31;
								if (((negative ^ overflow) | zero) != 0u)
								{
									source = g_esp;
									destination = PathNodes(ecx);
									PathNodeCopy(destination, source);
									ecx = PathNodeCount + 1u;
									PathNodeCount = ecx;
								}
							}
							ebx += 0x20u;
							edi++;
						} while ((int32_t)edi < (int32_t)MEM32(esi));
						ebx = stack_64;
					}
				}
			}
			ebx++;
			stack_64 = ebx;
		} while ((int32_t)ebx < (int32_t)stack_60);
		ebx = 0u;
	}
	ebp = 0u;
	if ((int32_t)ecx <= (int32_t)ebx)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	edx = PathGraphNode_position_VA(PathNodes_VA);
	stack_64 = PathGraphNode_position_VA(PathNodes_VA);
	do
	{
		if ((int32_t)edx >= 0x26E268)
			break;
		esi = 0u;
		if ((int32_t)ecx > 0)
		{
			edi = PathGraphNode_position_VA(PathNodes_VA);
			do
			{
				if ((int32_t)edi >= 0x26E268)
					break;
				if (ebp != esi)
				{
					stack_60 = edi;
					saved_edx = edx;
					ebx = saved_edx;
					ecx = stack_60;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
					if ((double)(int32_t)MEM32(edx + 0xCu) >= x87_float(stack))
					{
						end = edi;
						start = edx;
						SceneRaycastIsClear(start, end, &eax, &ebp);
						if (eax != 0u)
						{
							neighbor_index = esi;
							node_index = ebp;
							NearestNeighborIndexAdd(node_index, neighbor_index);
						}
						edx = stack_64;
					}
					ecx = PathNodeCount;
				}
				edi += 0x54u;
				esi++;
			} while ((int32_t)esi < (int32_t)ecx);
		}
		edx += 0x54u;
		ebp++;
		stack_64 = edx;
	} while ((int32_t)ebp < (int32_t)ecx);
	g_esp = g_esp + 0x54u;
}

/* In the first arg2 nodes of the route arg0 (node numbers from +0xC), finds the first one that has the
   node arg1 among its neighbours (the table of path nodes, up to the count at node+0x28) and hands back
   that node, or 0xFFFFFFFF when none has it or the limit is under 1. */
uint32_t PathRouteFindFirstNeighbourOf(uint32_t route, uint32_t handle, uint32_t count)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	ebx = count;
	if ((int32_t)ebx <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	edi = route;
	eax = PathRoute_count(edi) - 1u;
	if ((int32_t)eax < (int32_t)ebx)
		ebx = eax;
	esi = 0u;
	if ((int32_t)ebx <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	ebp = handle;
	edi += 0xCu;
	for (;;)
	{
		eax = MEM32(edi);
		if ((int32_t)eax >= 0 && (int32_t)eax < PathNodeCount)
		{
			eax = PathNodes(eax);
			edx = MEM32(eax + 0x40u);
			ecx = 0u;
			if ((int32_t)edx > 0)
			{
				eax += 0x18u;
				do
				{
					if (MEM32(eax) == ebp)
					{
						eax = MEM32(route + esi * 4u + 0xCu);
						return eax;
					}
					ecx++;
					eax += 4u;
				} while ((int32_t)ecx < (int32_t)edx);
			}
		}
		esi++;
		edi += 4u;
		if ((int32_t)ebx <= (int32_t)esi)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
}

/* Shortens a route PathFindNodeRoute found (node numbers from +0xC, count at +0xFAC): from the end back,
   for each node finds the first earlier node of the route that has it for a neighbour
   (PathRouteFindFirstNeighbourOf) and cuts out the nodes between them (PathRouteCutAfterNode), so the
   path goes straight across. */
void PathRouteShorten(uint32_t route)
{
	uint32_t count = 0, count_2 = 0, eax = 0, edi = 0, esi = 0, handle = 0, value = 0;

	edi = route;
	esi = PathRoute_count(edi) - 1u;
	if ((int32_t)esi <= 0)
		return;
	do
	{
		count = esi - 1u;
		handle = MEM32(edi + esi * 4u + 0xCu);
		route = edi;
		eax = PathRouteFindFirstNeighbourOf(route, handle, count);
		if (eax != 0xFFFFFFFFu && (int32_t)eax < PathNodeCount)
		{
			value = eax;
			count_2 = esi;
			route = edi;
			PathRouteCutAfterNode(route, count_2, value);
			esi = PathRoute_count(edi);
		}
		esi--;
	} while ((int32_t)esi > 0);
}

/* Searches the global node list for a route from a start node index to a goal node index, using
   PathNodeSearchReset, NodeListComputeDistances, GameObjectSortLinkedHandlesByKey, PathAddNode and
   NodeHasNoActiveNeighbor, and returns 1 when a route to the goal is found. */
uint32_t PathFindNodeRoute(uint32_t route_list, uint32_t start_node, uint32_t goal_node)
{
	bool L_0AA2B2 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, first_index = 0, node = 0, node_index = 0, object = 0, path = 0, path_2 = 0, route = 0, second_index = 0;
	uint32_t saved_route_list = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_route_list = route_list;
	eax = PathNodeCount;
	ebx = 0u;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	esi = start_node;
	if ((int32_t)ebx <= (int32_t)esi)
	{
		eax--;
		t1 = esi - eax;
		overflow = x86_overflow_sub32(esi, eax, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != ebx)
		{
			ebp = goal_node;
			if ((int32_t)ebx <= (int32_t)ebp)
			{
				t2 = ebp - eax;
				overflow = x86_overflow_sub32(ebp, eax, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) == ebx)
				{
					eax = 0u;
					return eax;
				}
				if (esi == ebp)
				{
					eax = route_list;
					if (PathRoute_found(eax) == ebx)
					{
						path = eax;
						object = PathNodes(esi);
						GameObjectAddNodeToPath(object, path);
					}
					eax = 1u;
					return eax;
				}
				PathNodeSearchReset();
				second_index = ebp;
				first_index = esi;
				NodeListComputeDistances(first_index, second_index);
				edi = saved_route_list;
				esi = PathNodes(esi);
				for (;;)
				{
					do
					{
						edx = PathNodeCount;
						do
						{
							ecx = 0u;
							if ((int32_t)edx <= (int32_t)ebx)
							{
								eax = 0u;
								return eax;
							}
							eax = PathGraphNode_open_VA(PathNodes_VA);
							for (;;)
							{
								if ((int32_t)eax >= 0x26E2A4)
								{
									eax = 0u;
									return eax;
								}
								if (MEM32(eax) != ebx)
									break;
								eax += 0x54u;
								ecx++;
								if ((int32_t)ecx < (int32_t)edx)
									continue;
								eax = 0u;
								return eax;
							}
							eax = MEM32(esi + 0x40u);
							MEM32(esi + 0x44u) = ebx;
							if ((int32_t)eax <= (int32_t)ebx)
							{
								eax = 0u;
								return eax;
							}
							if ((int32_t)eax > 1)
							{
								node = esi;
								GameObjectSortLinkedHandlesByKey(node);
							}
							eax = MEM32(esi + 0x18u);
							if (PathGraphNode_open(PathNodes(eax)) == ebx)
							{
								eax = 0u;
								return eax;
							}
							node_index = eax;
							path_2 = edi;
							eax = PathAddNode(path_2, node_index);
							if (eax == ebx)
							{
								eax = 0u;
								return eax;
							}
							eax = PathRoute_count(edi);
							L_0AA2B2 = (int32_t)eax <= (int32_t)ebx;
							if (L_0AA2B2)
								break;
							edx = PathNodeCount;
						} while ((int32_t)edx < (int32_t)eax);
					} while (L_0AA2B2);
					if (MEM32(edi + eax * 4u + 8u) == ebp)
					{
						route = edi;
						PathRouteShorten(route);
						eax = 1u;
						return eax;
					}
					do
					{
						esi = PathNodes(MEM32(edi + eax * 4u + 8u));
						node = esi;
						eax = NodeHasNoActiveNeighbor(node);
						MEM32(esi + 0x48u) = eax;
						if (eax != ebx)
						{
							MEM32(esi + 0x44u) = ebx;
							MEM32(edi + PathRoute_count(edi) * 4u + 8u) = ebx;
							PathRoute_count(edi)--;
						}
						if (MEM32(esi + 0x48u) == ebx)
							break;
						eax = PathRoute_count(edi);
					} while ((int32_t)(eax - 1u) >= 0);
				}
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The SkyNode's start: copies the template, takes its kind from +0x74 and, by it, gets the sky's
   vcObject (type 0x11) or makes the star material (type 0x15, named StarmaterialText), keeping it at
   +0xD4. */
void SkyNodeInitialize(uint32_t handle, uint32_t node, uint32_t data)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, name = 0, object_handle = 0, template = 0, type = 0;
	uint32_t t1 = 0, t2 = 0;

	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	SkyNode_kind(node) = NodeStart_argument(data);
	ecx = 0u;
	t1 = SkyNode_kind(node);
	eax = t1;
	SkyNode_second_object(node) = 0u;
	MEM32(node + 0xD8u) = 0u;
	SkyNode_parallax_scale_BITS(node) = 0u;
	SkyNode_clear_depth(node) = 0u;
	if (t1 == 0u)
	{
		name = data;
		type = 0x11u;
		eax = x86_call(vcObjectGet_entry, 0x000ACB3Au, 2, type, name);
		SkyNode_object(node) = eax;
		MEM32(node + 0xD8u) = 1u;
		Node_state(node) = 1;
		return;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		type = 0x15u;
		x86_call(vcObjectCreate_entry, 0x000ACB06u, 1, type);
		eax = g_eax;
		ignored = g_edx;
		name = StarmaterialText_VA;
		handle_2 = eax;
		SkyNode_object(node) = eax;
		vcSpaceSceneSetMaterial(handle_2, name);
		name = data;
		handle_2 = SkyNode_object(node);
		x86_call(vcObjectSetName_entry, 0x000ACB24u, 2, handle_2, name);
		Node_state(node) = 1;
		return;
	}
	if (eax != 1u)
	{
		SkyNode_object(node) = ecx;
		Node_state(node) = 1;
		return;
	}
	eax = NodeStart_object(data);
	if (eax != ecx)
	{
		handle_2 = eax;
		x86_call(vcObjectAddRef_entry, 0x000ACAEBu, 1, handle_2);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		SkyNode_object(node) = eax;
		Node_state(node) = 1;
		return;
	}
	name = data;
	type = 0x17u;
	eax = x86_call(vcObjectGet_entry, 0x000ACAD1u, 2, type, name);
	SkyNode_object(node) = eax;
	Node_state(node) = 1;
}

/* The SkyNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SkyNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, object_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	ecx = message;
	eax = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	ecx = GameObjectMessage_id(ecx);
	if (ecx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (ecx == 0xFFF9u)
	{
		data_2 = data;
		node = object;
		SkyNodeInitialize(eax, node, data_2);
		eax = 1u;
		return eax;
	}
	if (ecx == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (ecx == 0x2AF8u)
	{
		data_3 = data;
		object_handle = eax;
		GameObjectSendMessageToChildren(object_handle, data_3, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	if (ecx == 0x2AFBu)
	{
		MEM32(data) = SkyNode_object(object);
		eax = 1u;
		return eax;
	}
	if (ecx != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	node_handle = eax;
	NodeDestroySubtree(node_handle, &ignored, &ignored_3);
	esi = saved_object;
	handle = SkyNode_object(esi);
	x86_call(vcObjectRelease_entry, 0x000ACC17u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	SkyNode_object(esi) = 0u;
	eax = 1u;
	return eax;
}

/* Reads an object of the SkyNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SkyNode_Load(uint32_t ebx, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;
	uint32_t saved_eax = 0;

	ebp = version;
	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	ebx_2 = esi_2 + 0xD0u;
	to = ebx_2;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000ACC95u, 2, file, to);
	ignored_2 = g_edx;
	file = edi;
	eax = x86_call(vcObjectLoad_entry, 0x000ACC9Bu, 1, file);
	MEM32(esi_2 + 0xD4u) = eax;
	if ((int32_t)ebp > 0)
	{
		file = edi;
		eax = x86_call(vcObjectLoad_entry, 0x000ACCAEu, 1, file);
		MEM32(esi_2 + 0xE4u) = eax;
	}
	if ((int32_t)ebp < 2)
	{
		ebx_2 = MEM32(ebx_2);
		if (ebx_2 == 0u || ebx_2 == 1u)
			MEM32(esi_2 + 0xD8u) = 1u;
		eax = saved_eax;
		return eax;
	}
	to = esi_2 + 0xD8u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000ACCC9u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xE0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000ACCD6u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xDCu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000ACCE3u, 2, file, to);
	ignored_2 = g_edx;
	eax = saved_eax;
	return eax;
}

/* Registers the SkyNode type (Node 13), the levels' sky_m..., star field, sun_m, space_nebula, clouds:
   fills its GameObjectType and stores it in its family. */
void SkyNode_Register(uint32_t family)
{
	GameObjectType_size(SkyNodeType_VA) = 0xE8u;
	GameObjectType_startup(SkyNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(SkyNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(SkyNodeType_VA) = 0xACB60u;
	GameObjectType_load(SkyNodeType_VA) = 0xACC40u;
	GameObjectType_collect(SkyNodeType_VA) = 0xA3720u;
	GameObjectType_version(SkyNodeType_VA) = 2u;
	GameObjectType_flags(SkyNodeType_VA) = 0u;
	GameObjectFamily_types(family)[13] = SkyNodeType_VA;
}

/* Draws a SkyNode by its kind at +0xD0: 0 its models (SkyNodeDrawModels, kept far by the scale at
   +0xDC), 1 a space scene (SpaceSceneDraw), 2 geometry (vcSkySceneDraw); clears the depth afterwards
   when +0xE0 is set. */
void SkyNodeRender(uint32_t ebx, uint32_t node_handle, uint32_t camera, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t depth = 0, eax = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, rect = 0, vector = 0;
	uint32_t stack = 0, stack_2C = 0, saved_camera = 0, stack_200000 = 0;
	uint32_t t1 = 0, t4 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = node_handle;
	saved_camera = camera;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	t1 = SkyNode_kind(esi);
	eax = t1;
	edi = saved_camera;
	if (t1 == 0u)
	{
		edx = Camera_position_BITS(edi)[0];
		if ((double)SkyNode_parallax_scale(esi) != 0.0f)
		{
			eax = Camera_position_BITS(edi)[2];
			ecx = g_esp;
			vector = ecx;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 8u) = eax;
			MEM32(g_esp + 4u) = 0u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, p_ebp, &f0);
			stack = g_esp;
			stack_2C = g_esp + 0x18u;
			stack_200000 = float_to_bits((float)-x87_round(x87_round(f0 / (double)SkyNode_parallax_scale(esi)) * f0));
			ebx_2 = stack;
			eax = stack_2C;
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * x87_float(stack_200000));
			t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * x87_float(stack_200000));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * x87_float(stack_200000));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			stack = g_esp + 0x18u;
			stack_200000 = g_esp + 0xCu;
			ebx_2 = saved_camera;
			ecx = stack;
			eax = stack_200000;
			f1 = x87_round((double)Camera_position(ebx_2)[1] + FLOAT_AT(ecx + 4u));
			t3 = x87_round((double)Camera_position(ebx_2)[2] + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round((double)Camera_position(ebx_2)[0] + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
		}
		else
		{
			eax = Camera_position_BITS(edi)[1];
			ecx = Camera_position_BITS(edi)[2];
			MEM32(g_esp + 0xCu) = edx;
			MEM32(g_esp + 0x10u) = eax;
			MEM32(g_esp + 0x14u) = ecx;
		}
		position = g_esp + 0xCu;
		camera = edi;
		handle = SkyNode_object(esi);
		SkyNodeDrawModels(handle, camera, position);
	}
	else
	{
		t4 = eax;
		eax = t4 - 1u;
		if (t4 == 1u)
		{
			camera = edi;
			handle = SkyNode_object(esi);
			SpaceSceneDraw(handle, camera);
			eax = SkyNode_clear_depth(esi);
			if (eax != 0u)
			{
				depth = 0x3F800000u;
				rect = edi + 0x2C0u;
				eax = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, rect, depth);
			}
			g_esp = g_esp + 0x24u;
			*p_eax = eax;
			return;
		}
		if (eax == 1u)
		{
			camera = edi;
			handle = SkyNode_object(esi);
			vcSkySceneDraw(handle, camera);
		}
	}
	eax = SkyNode_clear_depth(esi);
	if (eax != 0u)
	{
		depth = 0x3F800000u;
		rect = edi + 0x2C0u;
		eax = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, rect, depth);
	}
	g_esp = g_esp + 0x24u;
	*p_eax = eax;
}

/* Draws the level's SkyNodes in two passes (those with the flag at +0xD8 first, then the rest; kind 2
   always in the second) with SkyNodeRender. */
uint32_t SkyNodesRender(uint32_t camera)
{
	uint32_t camera_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0;
	uint32_t stack = 0, saved_camera = 0;

	saved_camera = camera;
	edi = MEM32(GameObjectFamilies(11) + 0x44u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	if ((int32_t)ebp > 0)
	{
		do
		{
			esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
			if ((int32_t)(esi & 0x7F800000u) > 0)
			{
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				if (MEM32(eax + 0xD8u) != 0u)
				{
					eax = MEM32(eax + 0xD0u);
					if (eax == 0u || eax == 1u)
					{
						camera_2 = saved_camera;
						node_handle = esi;
						SkyNodeRender(ebx, node_handle, camera_2, &ignored_3, &ebp);
					}
				}
			}
			ebx++;
		} while ((int32_t)ebx < (int32_t)ebp);
	}
	eax = GameObjectFamilies(11);
	edi = MEM32(eax + 0x44u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	if ((int32_t)ebp <= 0)
		return eax;
	do
	{
		ecx = MEM32(edi + 0x24u);
		eax = (MEM32(edi) + 0x1Cu) * ebx;
		esi = MEM32(eax + ecx);
		eax += ecx;
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			ecx = MEM32(eax + 0xD0u);
			if (ecx != 2u)
			{
				if (MEM32(eax + 0xD8u) == 0u && (ecx == 0u || ecx == 1u))
				{
					stack = saved_camera;
					node_handle = esi;
					camera_2 = stack;
					SkyNodeRender(ebx, node_handle, camera_2, &eax, &ebp);
				}
			}
			else
			{
				stack = saved_camera;
				node_handle = esi;
				camera_2 = stack;
				SkyNodeRender(ebx, node_handle, camera_2, &eax, &ebp);
			}
		}
		ebx++;
	} while ((int32_t)ebx < (int32_t)ebp);
	return eax;
}

/* The CameraNode's start: copies the template, clears its fields +0xD0..+0xE4 and the callback at +8,
   and sets the node flags 0x142. */
void CameraNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t ecx = 0, object_handle = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	ecx = Node_flags(node) | 0x142u;
	CameraNode_follow_player(node) = 0u;
	CameraNode_target(node) = 0u;
	CameraNode_target_offset_BITS(node)[0] = 0u;
	CameraNode_target_offset_BITS(node)[1] = 0u;
	CameraNode_target_offset_BITS(node)[2] = 0u;
	CameraNode_letterbox(node) = 0u;
	Node_flags(node) = ecx;
	MEM32(saved_entry + 8u) = 0u;
}

/* Turns a camera node on or off (NodeSetOrToggleState): on (its +0xC8 is 1), it becomes the camera
   (0x20FAB4; the one before is told 2), makes the letterbox if its +0xE4 is set and sets player 1's
   viewport; off, it lets go of both and stops its update. */
void CameraNodeSetState(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t node_handle, uint32_t node, uint32_t entry)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mode = 0, node_handle_2 = 0, object_handle = 0, state = 0, view = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	data_2 = data;
	node_handle_2 = node_handle;
	NodeSetOrToggleState(node_handle_2, data_2, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 1u)
	{
		if (CameraNodeCurrent == node_handle)
		{
			CameraNodeActive = 0u;
			CameraNodeCurrent = 0u;
		}
		if (CameraNode_letterbox(node) != 0u)
			LetterboxDestroy();
		MEM32(saved_entry + 8u) = 0u;
	}
	else
	{
		if ((uint32_t)CameraNodeActive != 0u)
		{
			eax = CameraNodeCurrent;
			if (eax != node_handle)
			{
				state = 2u;
				object_handle = eax;
				GameObjectSendSetOrToggleState(object_handle, state);
			}
		}
		CameraNodeActive = 1u;
		eax = CameraNode_letterbox(node);
		CameraNodeCurrent = node_handle;
		if (eax != 0u)
			LetterboxCreate();
		eax = Players(0);
		if (eax == 0u)
			return;
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		eax += 0x50u;
		if (eax != 0u)
		{
			ecx = MEM32(eax + 4u);
			if (ecx == 3u || ecx == 5u || ecx == 4u)
			{
				mode = 0u;
				view = eax;
				PlayerCameraUpdateViewport(view, mode, &ignored, &ebx, &ebp, &node_handle, &node);
				return;
			}
		}
	}
}

/* The CameraNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CameraNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, object_2 = 0, sender = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	ecx = entry;
	eax = message;
	edx = GameObjectMessage_sender(eax);
	ebx = GameObjectEntry_handle(ecx);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax == 0xF009u)
			{
				eax = data;
				if (eax != 0u)
				{
					ecx = object;
					if (CameraNode_target(ecx) == MEM32(eax + 8u))
					{
						CameraNode_target(ecx) = MEM32(eax + 0xCu);
						eax = 1u;
						return eax;
					}
				}
				eax = 1u;
				return eax;
			}
			if (eax == 0x2AF9u)
			{
				eax = object;
				GameObjectSaveTransformToGlobals(eax);
				eax = 1u;
				return eax;
			}
			if (eax != 0x2AFAu)
			{
				if (eax != 0xFFFAu)
				{
					eax = 0u;
					return eax;
				}
				node_handle_2 = ebx;
				NodeDestroySubtree(node_handle_2, &ignored, &ignored_2);
				ecx = 0u;
				if (CameraNodeCurrent == ebx)
				{
					CameraNodeCurrent = ecx;
					CameraNodeActive = ecx;
				}
				eax = saved_object;
				if (CameraNode_letterbox(eax) == ecx || (uint32_t)Node_state(eax) != 1u)
				{
					eax = 1u;
					return eax;
				}
				LetterboxDestroy();
				eax = 1u;
				return eax;
			}
			data_2 = data;
			node_2 = object;
			entry = ecx;
			node_handle = ebx;
			CameraNodeSetState(data_2, ebx, ebp, node_handle, node_2, entry);
			eax = 1u;
			return eax;
		}
		esi = data;
		object_2 = object;
		sender = edx;
		node_handle_3 = ebx;
		GameObjectDrawIndexedLineList(object_2, esi, node_handle_3, sender);
		eax = 1u;
		return eax;
	}
	node = object;
	data_2 = data;
	entry = ecx;
	handle = ebx;
	CameraNodeInitialize(data_2, handle, node, entry);
	eax = 1u;
	return eax;
}

/* Reads an object of the CameraNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CameraNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, object_handle = 0, state = 0, to = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;

	saved_version = version;
	ebx = file;
	edi = version;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	count = 1u;
	buffer = esi_2 + 0xD4u;
	file = ebx;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	to = esi_2 + 0xE0u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000AD431u, 2, file, to);
	ignored_2 = g_edx;
	t1 = edi;
	edi = esi_2 + 0xE4u;
	if ((int32_t)t1 <= 0)
		MEM32(edi) = 0u;
	else
	{
		to = edi;
		file = ebx;
		x86_call(vcFileReadU32_entry, 0x000AD445u, 2, file, to);
		ignored_2 = g_edx;
	}
	if ((int32_t)saved_version < 2)
		MEM32(edi) = 0u;
	file = ebx;
	GameObjectLoad(file, &eax, &ignored_2);
	state = MEM32(esi_2 + 0xC8u);
	object_handle = ebp_2;
	MEM32(esi_2 + 0xD0u) = eax;
	GameObjectSendSetOrToggleState(object_handle, state);
	eax = ebp_2;
	return eax;
}

/* Registers the CameraNode type (Node 8), the levels' "camera shot" and "new camera": fills its
   GameObjectType and stores it in its family. */
void CameraNode_Register(uint32_t family)
{
	GameObjectType_size(CameraNodeType_VA) = 0xE8u;
	GameObjectType_startup(CameraNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(CameraNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(CameraNodeType_VA) = 0xAD270u;
	GameObjectType_load(CameraNodeType_VA) = 0xAD3D0u;
	GameObjectType_collect(CameraNodeType_VA) = 0x385E0u;
	GameObjectType_version(CameraNodeType_VA) = 2u;
	GameObjectType_flags(CameraNodeType_VA) = 0u;
	GameObjectFamily_types(family)[8] = CameraNodeType_VA;
}

/* For each CameraNode whose state (+0xC8) is 1, builds its world transform
   (GameObjectBuildWorldTransform). The player camera's update calls it. */
void CameraNodesBuildWorldTransforms(void)
{
	uint32_t arg0 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	edi = MEM32(GameObjectFamilies(11) + 0x30u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	if ((int32_t)ebp <= 0)
		return;
	do
	{
		esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (MEM32(eax + 0xC8u) == 1u)
			{
				arg0 = esi;
				GameObjectBuildWorldTransform(eax, ebp, arg0);
			}
		}
		ebx++;
	} while ((int32_t)ebx < (int32_t)ebp);
}

/* Reads a node with NodeLoad, then the vcObject it holds (vcObjectLoad) into +0xD0. Hands back its
   handle. The Load of LightNode and AnimationNode. */
uint32_t NodeLoadVcObject(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		handle = esi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x000C80E9u, 1, file);
	MEM32(edi_2 + 0xD0u) = eax;
	eax = esi_2;
	return eax;
}

/* Inserts or moves the stand-in entity in the quadtree using QuadtreeObjectInsert when the object's flag
   bit 8 is set, otherwise QuadtreeObjectMove, computing the entity position with
   Matrix3x3MultiplyVector. */
void LightNodeUpdateQuadtree(uint32_t node)
{
	uint32_t eax = 0, handle = 0, matrix = 0, out = 0, position = 0, radius = 0, vector = 0;

	eax = LightNode_light(node);
	g_esp = g_esp - 0xCu;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			vector = node + 0x4Cu;
			matrix = node + 0x88u;
			out = g_esp;
			Matrix3x3MultiplyVector(out, matrix, vector);
			position = g_esp;
			handle = LightNode_light(node);
			QuadtreeObjectInsert(handle, position);
			g_esp = g_esp + 0xCu;
			return;
		}
		radius = 0xBF800000u;
		position = node + 0x7Cu;
		handle = LightNode_light(node);
		QuadtreeObjectMove(handle, position, radius);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			vector = node + 0x4Cu;
			matrix = node + 0x88u;
			out = g_esp;
			Matrix3x3MultiplyVector(out, matrix, vector);
			position = g_esp;
			handle = LightNode_light(node);
			QuadtreeObjectInsert(handle, position);
			g_esp = g_esp + 0xCu;
			return;
		}
		radius = 0xBF800000u;
		position = node + 0x7Cu;
		handle = LightNode_light(node);
		QuadtreeObjectMove(handle, position, radius);
		g_esp = g_esp + 0xCu;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if ((MEM8(eax + 0x24u) & 8u) != 0u)
	{
		vector = node + 0x4Cu;
		matrix = node + 0x88u;
		out = g_esp;
		Matrix3x3MultiplyVector(out, matrix, vector);
		position = g_esp;
		handle = LightNode_light(node);
		QuadtreeObjectInsert(handle, position);
		g_esp = g_esp + 0xCu;
		return;
	}
	radius = 0xBF800000u;
	position = node + 0x7Cu;
	handle = LightNode_light(node);
	QuadtreeObjectMove(handle, position, radius);
	g_esp = g_esp + 0xCu;
}

/* The LightNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LightNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg0 = 0, data_2 = 0, draw_data = 0, eax = 0, ecx = 0, edx = 0, enabled = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, object_2 = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	ecx = GameObjectMessage_sender(edx);
	esi = entry;
	eax = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFF9u)
	{
		object_2 = object;
		template = data;
		GameObjectInitModel(eax, template, object_2);
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0x2AF8u)
	{
		if (edx == 0x2AF9u)
		{
			node = object;
			LightNodeUpdateQuadtree(node);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AFAu)
		{
			data_2 = data;
			node_handle = eax;
			NodeSetOrToggleState(node_handle, data_2, &ignored, &ignored_2, &ignored_3);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AFBu)
		{
			MEM32(data) = LightNode_light(object);
			eax = 1u;
			return eax;
		}
		if (edx != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = eax;
		NodeDestroySubtree(node_handle, &ignored, &ignored_3);
		esi = saved_object;
		enabled = 0u;
		handle = LightNode_light(esi);
		QuadtreeObjectSetEnabled(handle, enabled);
		handle = LightNode_light(esi);
		x86_call(vcObjectRelease_entry, 0x000C86A8u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		eax = 1u;
		return eax;
	}
	draw_data = eax;
	eax = saved_object;
	arg0 = esi;
	esi = data;
	GameObjectDrawBoundingBox(eax, ecx, ebx, ebp, esi, edi, arg0, draw_data);
	eax = 1u;
	return eax;
}

/* Registers the LightNode type (Node 2), the levels' "omni", "direct", "default directional light",
   "sun": fills its GameObjectType and stores it in its family. */
void LightNode_Register(uint32_t family)
{
	GameObjectType_version(LightNodeType_VA) = 0u;
	GameObjectType_flags(LightNodeType_VA) = 0u;
	GameObjectType_size(LightNodeType_VA) = 0xD4u;
	GameObjectType_startup(LightNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(LightNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(LightNodeType_VA) = 0xC8590u;
	GameObjectType_load(LightNodeType_VA) = 0xC80A0u;
	GameObjectType_collect(LightNodeType_VA) = 0x2DFE0u;
	GameObjectFamily_types(family)[2] = LightNodeType_VA;
}

/* Walks the objects linked from a scene object's field 0xBC through 0xC0 and calls
   vcSceneObjectChangeFlags on each child whose GameObjectGetType is non-zero to add or remove flag 4
   according to set_flag; used by GuiBkgdScreenReset, GuiBkgdTextsSetFlag and
   SceneObjectSetVisibilityFlagsRecursive. */
uint32_t SceneObjectSetChildrenVisibleFlag(uint32_t object_handle, uint32_t set_flag)
{
	uint32_t clear = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, set = 0;
	uint32_t stack = 0, stack_14 = 0, saved_set_flag = 0;

	saved_set_flag = set_flag;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	esi = MEM32(eax + 0xBCu);
	if (esi == 0u)
		return eax;
	ebx = saved_set_flag;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		eax = esi & 0x3F800u;
		if (eax == 0x3800u)
		{
			object_handle = esi;
			eax = GameObjectGetType(object_handle);
			if (eax != 0u)
			{
				if (ebx == 0u)
				{
					stack = 0u;
					stack_14 = 4u;
				}
				else
				{
					stack = 4u;
					stack_14 = 0u;
				}
				handle = eax;
				set = stack_14;
				clear = stack;
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D82BAu, 3, handle, set, clear);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
		}
		esi = MEM32(edi + 0xC0u);
	} while (esi != 0u);
	return eax;
}

/* Walks the objects linked from a scene object's field 0xBC through 0xC0 and calls
   vcSceneObjectChangeFlags on each child whose GameObjectGetType is non-zero to add or remove flag 0x10
   according to set_flag; called by SceneObjectSetCollisionFlagsRecursive. */
uint32_t SceneObjectSetChildrenCollisionFlag(uint32_t object_handle, uint32_t set_flag)
{
	uint32_t clear = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, set = 0;
	uint32_t stack = 0, stack_14 = 0, saved_set_flag = 0;

	saved_set_flag = set_flag;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	esi = MEM32(eax + 0xBCu);
	if (esi == 0u)
		return eax;
	ebx = saved_set_flag;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		eax = esi & 0x3F800u;
		if (eax == 0x3800u)
		{
			object_handle = esi;
			eax = GameObjectGetType(object_handle);
			if (eax != 0u)
			{
				if (ebx == 0u)
				{
					stack = 0u;
					stack_14 = 0x10u;
				}
				else
				{
					stack = 0x10u;
					stack_14 = 0u;
				}
				handle = eax;
				set = stack_14;
				clear = stack;
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D834Au, 3, handle, set, clear);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
		}
		esi = MEM32(edi + 0xC0u);
	} while (esi != 0u);
	return eax;
}

/* For each object of a model node's scene (the vcObject at its +0xD0): of class 7, a SceneObjectNode
   with the object's name, position, rotation and handle, the object put in the scene; of class 3, a
   LightNode with its name and position. */
void ModelNodeCreateSceneNodes(uint32_t ebp, uint32_t edi, uint32_t node_handle, uint32_t node, uint32_t *p_ebx, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t esi = *p_esi;
	uint8_t ecx_2 = 0;
	uint16_t eax_2 = 0;
	uint32_t clear_flags = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, family = 0, groups = 0, handle = 0, ignored = 0, ignored_3 = 0, object_handle = 0, set_flags = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = node_handle;
	MEM32(g_esp + 8u) = node;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	eax = MEM32(MEM32(ebp_2 + 0xCu) + 0xD0u);
	g_esp = g_esp - 0x13Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != 0u)
	{
		if (eax != vcObjectCacheHandle)
		{
			if ((eax & ~0xFFFFFFu) != 0u)
				MEM32(g_esp + 0xCu) = 0u;
			else
			{
				vcObjectCacheHandle = eax;
				eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
				MEM32(g_esp + 0xCu) = eax;
			}
		}
		else
			MEM32(g_esp + 0xCu) = vcObjectCacheData;
		ecx = MEM32(MEM32(g_esp + 0xCu) + 0x104u);
		eax = 0u;
		MEM32(g_esp + 0x14u) = ecx;
		MEM32(g_esp + 0x10u) = 0u;
		if ((int32_t)ecx > 0)
		{
			for (;;)
			{
				ebx_2 = MEM32(MEM32(g_esp + 0xCu) + 0x108u) + eax * 8u;
				if (ebx_2 == 0u)
				{
					ecx = MEM32(g_esp + 0x14u);
					eax = MEM32(g_esp + 0x10u) + 1u;
					MEM32(g_esp + 0x10u) = eax;
					if ((int32_t)ecx <= (int32_t)eax)
						break;
					continue;
				}
				eax_2 = MEM16(ebx_2 + 2u);
				if (eax_2 != 7u)
				{
					if (eax_2 != 5u && eax_2 == 3u)
					{
						esi_2 = MEM32(ebx_2);
						eax = esi_2;
						vcObjectCacheResolve(&eax, &ignored_3);
						edx = eax;
						if (edx != 0u)
						{
							x86_rep_stos32(g_esp + 0xC8u, 0u, 0x20u);
							ecx = MEM32(edx + 0xCu);
							MEM32(g_esp + 0x108u) = MEM32(ebp_2 + 8u);
							eax = MEM32(edx + 0x10u);
							MEM32(g_esp + 0x10Cu) = ecx;
							ecx = MEM32(edx + 0x14u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(ebx_2);
							MEM32(g_esp + 0x140u) = esi_2;
							MEM32(g_esp + 0x114u) = eax;
							MEM32(g_esp + 0x118u) = ecx;
							MEM32(g_esp + 0x11Cu) = 0x3F800000u;
							MEM32(g_esp + 0x120u) = 0u;
							MEM32(g_esp + 0x124u) = 0u;
							MEM32(g_esp + 0x128u) = 0u;
							MEM32(g_esp + 0x12Cu) = 0x3F800000u;
							MEM32(g_esp + 0x130u) = 0u;
							MEM32(g_esp + 0x134u) = 0u;
							MEM32(g_esp + 0x138u) = 0u;
							MEM32(g_esp + 0x13Cu) = 0x3F800000u;
							eax = x86_call(vcObjectGetName_entry, 0x000D871Au, 0);
							g_esp = g_esp + 4u;
							edx = g_esp + 0xC8u;
							do
							{
								ecx_2 = MEM8(eax);
								MEM8(edx) = ecx_2;
								edx++;
								eax++;
							} while (ecx_2 != 0u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x80u;
							eax = g_esp + 0xCCu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 2u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xBu;
							family = MEM32(g_esp);
							type = MEM32(g_esp + 4u);
							start_data = MEM32(g_esp + 8u);
							start_data_size = MEM32(g_esp + 0xCu);
							GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x80000u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							object_handle = MEM32(g_esp);
							set_flags = MEM32(g_esp + 4u);
							clear_flags = MEM32(g_esp + 8u);
							GameObjectModifyFlags(object_handle, set_flags, clear_flags);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							handle = MEM32(g_esp);
							SceneObjectInsertIntoTrees(handle);
							g_esp = g_esp + 0x20u;
						}
					}
				}
				else
				{
					esi_2 = MEM32(ebx_2);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0x14u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					x86_call(vcSceneObjectChangeFlags_entry, 0x000D841Fu, 0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0xCu) + 0x114u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					handle = MEM32(g_esp);
					groups = MEM32(g_esp + 4u);
					vcSceneObjectSetCollisionGroups(handle, groups);
					edi_2 = vcObjectCacheHandle;
					g_esp = g_esp + 0x14u;
					if (esi_2 != edi_2)
					{
						if (esi_2 == 0u || (esi_2 & ~0xFFFFFFu) != 0u)
						{
							ecx = vcObjectCacheData;
							edx = 0u;
						}
						else
						{
							eax = vcClassByType(esi_2 >> 16);
							edi_2 = esi_2;
							vcObjectCacheHandle = edi_2;
							ecx = MEM32((esi_2 & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
							vcObjectCacheData = ecx;
							edx = ecx;
						}
					}
					else
					{
						ecx = vcObjectCacheData;
						edx = ecx;
					}
					eax = MEM32(edx + 0xBCu);
					if (eax != edi_2)
					{
						if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
						{
							ecx = MEM32(g_esp + 0x14u);
							eax = MEM32(g_esp + 0x10u) + 1u;
							MEM32(g_esp + 0x10u) = eax;
							if ((int32_t)ecx <= (int32_t)eax)
								break;
							continue;
						}
						vcObjectCacheHandle = eax;
						eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
						vcObjectCacheData = eax;
						ecx = eax;
					}
					if (ecx == 0u)
					{
						ecx = MEM32(g_esp + 0x14u);
						eax = MEM32(g_esp + 0x10u) + 1u;
						MEM32(g_esp + 0x10u) = eax;
						if ((int32_t)ecx <= (int32_t)eax)
							break;
						continue;
					}
					x86_rep_stos32(g_esp + 0x48u, 0u, 0x20u);
					ecx = MEM32(edx + 0x24u);
					MEM32(g_esp + 0x88u) = MEM32(ebp_2 + 8u);
					eax = MEM32(edx + 0x28u);
					MEM32(g_esp + 0x8Cu) = ecx;
					ecx = MEM32(edx + 0x2Cu);
					MEM32(g_esp + 0x90u) = eax;
					eax = MEM32(edx);
					MEM32(g_esp + 0x94u) = ecx;
					ecx = MEM32(edx + 4u);
					MEM32(g_esp + 0x98u) = eax;
					eax = MEM32(edx + 8u);
					MEM32(g_esp + 0x9Cu) = ecx;
					ecx = MEM32(edx + 0xCu);
					MEM32(g_esp + 0xA0u) = eax;
					eax = MEM32(edx + 0x10u);
					MEM32(g_esp + 0xA4u) = ecx;
					ecx = MEM32(edx + 0x14u);
					MEM32(g_esp + 0xA8u) = eax;
					eax = MEM32(edx + 0x18u);
					MEM32(g_esp + 0xACu) = ecx;
					ecx = MEM32(edx + 0x1Cu);
					edx = MEM32(edx + 0x20u);
					MEM32(g_esp + 0xB0u) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(ebx_2);
					MEM32(g_esp + 0xC0u) = esi_2;
					MEM32(g_esp + 0xB8u) = ecx;
					MEM32(g_esp + 0xBCu) = edx;
					eax = x86_call(vcObjectGetName_entry, 0x000D8571u, 0);
					g_esp = g_esp + 4u;
					edx = g_esp + 0x48u;
					do
					{
						ecx_2 = MEM8(eax);
						MEM8(edx) = ecx_2;
						edx++;
						eax++;
					} while (ecx_2 != 0u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0x80u;
					ecx = g_esp + 0x4Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 7u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xBu;
					family = MEM32(g_esp);
					type = MEM32(g_esp + 4u);
					start_data = MEM32(g_esp + 8u);
					start_data_size = MEM32(g_esp + 0xCu);
					GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					edi_2 = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0x80000u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					object_handle = MEM32(g_esp);
					set_flags = MEM32(g_esp + 4u);
					clear_flags = MEM32(g_esp + 8u);
					GameObjectModifyFlags(object_handle, set_flags, clear_flags);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0x14u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					x86_call(vcSceneObjectChangeFlags_entry, 0x000D85AEu, 0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0xCu) + 0x114u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					handle = MEM32(g_esp);
					groups = MEM32(g_esp + 4u);
					vcSceneObjectSetCollisionGroups(handle, groups);
					g_esp = g_esp + 0x30u;
					if (edi_2 != GameObjectLastHandle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						handle = MEM32(g_esp);
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
						edi_2 = eax;
						g_esp = g_esp + 4u;
					}
					else
						edi_2 = GameObjectLastObject;
					ecx = g_esp + 0x18u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					edx = g_esp + 0x28u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					x86_call(vcSceneObjectGetTransform_entry, 0x000D85EDu, 0);
					MEM32(edi_2 + 0x4Cu) = MEM32(g_esp + 0x24u);
					MEM32(edi_2 + 0x50u) = MEM32(g_esp + 0x28u);
					MEM32(edi_2 + 0x54u) = MEM32(g_esp + 0x2Cu);
					MEM32(edi_2 + 0x58u) = MEM32(g_esp + 0x30u);
					MEM32(edi_2 + 0x5Cu) = MEM32(g_esp + 0x34u);
					MEM32(edi_2 + 0x60u) = MEM32(g_esp + 0x38u);
					MEM32(edi_2 + 0x64u) = MEM32(g_esp + 0x3Cu);
					MEM32(edi_2 + 0x68u) = MEM32(g_esp + 0x40u);
					MEM32(edi_2 + 0x6Cu) = MEM32(g_esp + 0x44u);
					MEM32(edi_2 + 0x70u) = MEM32(g_esp + 0x48u);
					MEM32(edi_2 + 0x74u) = MEM32(g_esp + 0x4Cu);
					MEM32(edi_2 + 0x78u) = MEM32(g_esp + 0x50u);
					g_esp = g_esp + 0xCu;
				}
				ecx = MEM32(g_esp + 0x14u);
				eax = MEM32(g_esp + 0x10u) + 1u;
				MEM32(g_esp + 0x10u) = eax;
				if ((int32_t)ecx <= (int32_t)eax)
					break;
			}
		}
	}
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_ebx = ebx_2;
	*p_esi = esi_2;
}

/* Gives a model node the scene of a name (class 8): a clone of it at +0xD0, a node for each of its
   objects (ModelNodeCreateSceneNodes) and the name at +0xD4. */
void ModelNodeSetScene(uint32_t name, uint32_t ebp, uint32_t node, uint32_t handle)
{
	uint32_t count = 0, destination = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_2 = 0, node_2 = 0, node_handle = 0, source = 0, type = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	name_2 = name;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000D8789u, 2, type, name_2);
	edi = eax;
	if (edi != 0u)
	{
		handle = edi;
		eax = x86_call(vcObjectClone_entry, 0x000D8798u, 1, handle);
		handle = edi;
		ModelNode_scene(node) = eax;
		x86_call(vcObjectRelease_entry, 0x000D87A4u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		node_2 = node;
		node_handle = saved_handle;
		ModelNodeCreateSceneNodes(ebp, edi, node_handle, node_2, &name, &node);
		count = 0x40u;
		source = name;
		destination = node + 0xD4u;
		x86_call(crt_strncpy, 0x000D87BEu, 3, destination, source, count);
		ignored_3 = g_edx;
	}
	MEM32(node + 0x40u) = MEM32(node + 0x40u) | 0x142u;
}

/* Message 0x2AFC of a ModelNode: replaces its scene with a new clone of the model named at +0xD4
   (vcObjectGet class 8, vcObjectClone), releasing the old, makes its scene nodes
   (ModelNodeCreateSceneNodes), copies the name back and sets the node's flags 0x142. */
void ModelNodeRecreateScene(uint32_t eax, uint32_t ebx, uint32_t arg1, uint32_t arg2)
{
	uint32_t count = 0, destination = 0, eax_2 = 0, ebp = 0, ebx_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, node = 0, node_handle = 0, source = 0, source_handle = 0, target_handle = 0, type = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0;

	saved_arg1 = arg1;
	saved_arg2 = arg2;
	edi = eax;
	eax_2 = MEM32(edi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	target_handle = MEM32(edi);
	source_handle = saved_arg1;
	GameObjectCopyPlacement(ebx, source_handle, target_handle, &esi, &edi);
	ebp = MEM32(edi);
	ebx_2 = saved_arg2 + 0xD4u;
	name = ebx_2;
	type = 8u;
	eax_2 = x86_call(vcObjectGet_entry, 0x000D8816u, 2, type, name);
	edi = eax_2;
	if (edi != 0u)
	{
		handle = edi;
		eax_2 = x86_call(vcObjectClone_entry, 0x000D8825u, 1, handle);
		handle = edi;
		MEM32(esi + 0xD0u) = eax_2;
		x86_call(vcObjectRelease_entry, 0x000D8831u, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		node = esi;
		node_handle = ebp;
		ModelNodeCreateSceneNodes(ebp, edi, node_handle, node, &ebx_2, &esi);
		count = 0x40u;
		source = ebx_2;
		destination = esi + 0xD4u;
		x86_call(crt_strncpy, 0x000D8847u, 3, destination, source, count);
		ignored_2 = g_edx;
	}
	MEM32(esi + 0x40u) = MEM32(esi + 0x40u) | 0x142u;
}

/* The ModelNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ModelNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg1 = 0, arg2 = 0, data_2 = 0, data_3 = 0, eax = 0, ebx_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, object_handle_2 = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	edi = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFF9u)
	{
		ebx_2 = data;
		template = ebx_2;
		object_handle_2 = edi;
		GameObjectCopyFromTemplate(object_handle_2, template);
		esi = saved_object;
		ModelNode_collision_flags(esi) = 8u;
		if (MEM8(ebx_2) == 0u)
		{
			eax = 1u;
			return eax;
		}
		handle = edi;
		ModelNodeSetScene(ebx_2, ebp, esi, handle);
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFFEu || eax == 0x2AF9u)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AF8u)
	{
		data_3 = data;
		object_handle = edi;
		GameObjectSendMessageToChildren(object_handle, data_3, &ignored_2, &ignored_3);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFAu)
	{
		data_2 = data;
		node_handle = edi;
		NodeSetOrToggleState(node_handle, data_2, &ignored_2, &ignored_3, &ignored);
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AFBu)
	{
		MEM32(data) = ModelNode_scene(object);
		eax = 1u;
		return eax;
	}
	if (eax != 0x2AFCu)
	{
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = edi;
		NodeDestroySubtree(node_handle, &ignored_2, &ignored);
		handle = MEM32(saved_object + 0xD0u);
		x86_call(vcObjectRelease_entry, 0x000D8983u, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		eax = 1u;
		return eax;
	}
	eax = data;
	arg2 = object;
	arg1 = edi;
	ModelNodeRecreateScene(eax, ebx, arg1, arg2);
	eax = 1u;
	return eax;
}

/* Reads an object of the ModelNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ModelNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t eax_2 = 0;
	uint32_t bytes = 0, eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, name = 0, to = 0;
	uint32_t saved_ebp = 0;

	ebx = file;
	edi = version;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	saved_ebp = ebp_2;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	if ((int32_t)edi < 1)
	{
		file = ebx;
		MEM32(esi_2 + 0x114u) = 8u;
		eax = x86_call(vcObjectLoad_entry, 0x000D8A00u, 1, file);
		MEM32(esi_2 + 0xD0u) = eax;
		do
		{
			eax_2 = MEM8(esi_2);
			MEM8(esi_2 + 0xD4u) = eax_2;
			esi_2++;
		} while (eax_2 != 0u);
		eax = ebp_2;
		return eax;
	}
	bytes = 0x40u;
	ebp_2 = esi_2 + 0xD4u;
	to = ebp_2;
	file = ebx;
	x86_call(vcFileReadBytes_entry, 0x000D8A34u, 3, file, to, bytes);
	if ((int32_t)edi < 2)
		MEM32(esi_2 + 0x114u) = 8u;
	else
	{
		edi = esi_2 + 0x114u;
		to = edi;
		file = ebx;
		x86_call(vcFileReadU32_entry, 0x000D8A49u, 2, file, to);
		ignored_2 = g_edx;
		if (MEM32(edi) == 0u)
			MEM32(edi) = 8u;
	}
	handle = saved_ebp;
	name = ebp_2;
	ModelNodeSetScene(name, ebp_2, esi_2, handle);
	eax = saved_ebp;
	return eax;
}

/* Registers the ModelNode type (Node 6), a model placed in a level, 6,353 of them:
   small_rock_formations, wasteland_rockform, factory_fence, bldg_...: fills its GameObjectType and
   stores it in its family. */
void ModelNode_Register(uint32_t family)
{
	GameObjectType_size(ModelNodeType_VA) = 0x118u;
	GameObjectType_startup(ModelNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(ModelNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(ModelNodeType_VA) = 0xD8860u;
	GameObjectType_load(ModelNodeType_VA) = 0xD89A0u;
	GameObjectType_collect(ModelNodeType_VA) = 0x385E0u;
	GameObjectType_version(ModelNodeType_VA) = 2u;
	GameObjectType_flags(ModelNodeType_VA) = 0u;
	GameObjectFamily_types(family)[6] = ModelNodeType_VA;
}

/* Updates the node family's five slots by calling StatsAllocSlot and StatsSetValue, and sets the
   object's field at 0x18 to 0x96. */
uint32_t KeyValCountersNodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, stat_index = 0, sum = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebx = object;
	if (KeyValCountersNode_started(ebx) == 0u)
	{
		edi = 0u;
		esi = ebx + 0xD0u;
		do
		{
			eax = MEM32(esi);
			if (eax != 0xFFFFFFFFu)
			{
				stat_index = eax;
				eax = StatsAllocSlot(stat_index);
				if (eax != 0u)
					MEM32(esi + 0x18u) = StatEntry_count(eax);
				count = 0u;
				sum = 0u;
				stat_index = edi + 0x3Cu;
				StatsSetValue(stat_index, sum, count);
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 5);
		KeyValCountersNode_started(ebx) = 1u;
	}
	edi = 0u;
	esi = ebx + 0xE8u;
	do
	{
		eax = MEM32(esi - 0x18u);
		if (eax != 0xFFFFFFFFu)
		{
			stat_index = eax;
			eax = StatsAllocSlot(stat_index);
			if (eax != 0u)
			{
				eax = StatEntry_count(eax);
				ecx = MEM32(esi);
				if ((int32_t)ecx < (int32_t)eax)
				{
					count = eax - ecx;
					sum = 0u;
					stat_index = edi + 0x3Cu;
					StatsSetValue(stat_index, sum, count);
				}
			}
		}
		edi++;
		esi += 4u;
	} while ((int32_t)edi < 5);
	eax = saved_entry;
	GameObjectEntry_timer(eax) = 0x96;
	return eax;
}

/* Resets the node family object's five slots, sets its flags, calls StatsSetValue for each slot, and
   installs KeyValCountersNodeUpdate as the update callback at offset 8. */
void KeyValCountersNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t zero = 0;
	uint32_t count = 0, edi = 0, esi = 0, object_handle = 0, stat_index = 0, sum = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	Node_flags(node) |= 0x100u;
	Node_state(node) = 1;
	esi = 0u;
	edi = node + 0xE8u;
	do
	{
		count = 0u;
		sum = 0u;
		stat_index = esi + 0x3Cu;
		MEM32(edi - 0x18u) = 0xFFFFFFFFu;
		MEM32(edi) = 0u;
		StatsSetValue(stat_index, sum, count);
		edi += 4u;
		esi++;
	} while ((int32_t)esi < 5);
	KeyValCountersNode_started(node) = 0u;
	zero = EditorModeOn == 0u;
	MEM32(saved_entry + 8u) = ((zero == 0u) - 1u) & 0xD8AE0u;
}

/* The KeyValCountersNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t KeyValCountersNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0;

	esi = entry;
	ecx = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(message);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = ecx;
		NodeDestroySubtree(node_handle, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	node = object;
	data_2 = data;
	entry = esi;
	KeyValCountersNodeInitialize(data_2, ecx, node, entry);
	eax = 1u;
	return eax;
}

/* Reads an object of the KeyValCountersNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t KeyValCountersNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, object_handle = 0, state = 0, to = 0;
	uint32_t saved_eax = 0;
	uint32_t t1 = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	esi_2 = eax + 0xD0u;
	edi_2 = 5u;
	do
	{
		to = esi_2;
		file = ebx;
		x86_call(vcFileReadU32_entry, 0x000D8CDBu, 2, file, to);
		ignored_2 = g_edx;
		esi_2 += 4u;
		t1 = edi_2;
		edi_2 = t1 - 1u;
	} while (t1 != 1u);
	state = MEM32(saved_eax + 0xC8u);
	object_handle = ebp_2;
	GameObjectSendSetOrToggleState(object_handle, state);
	eax = ebp_2;
	return eax;
}

/* Registers the KeyValCountersNode type (Node 25), the levels' "level keyval counters", one a level:
   fills its GameObjectType and stores it in its family. */
void KeyValCountersNode_Register(uint32_t family)
{
	GameObjectType_version(KeyValCountersNodeType_VA) = 0u;
	GameObjectType_flags(KeyValCountersNodeType_VA) = 0u;
	GameObjectType_size(KeyValCountersNodeType_VA) = 0xFCu;
	GameObjectType_startup(KeyValCountersNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(KeyValCountersNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(KeyValCountersNodeType_VA) = 0xD8C10u;
	GameObjectType_load(KeyValCountersNodeType_VA) = 0xD8C80u;
	GameObjectType_collect(KeyValCountersNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[25] = KeyValCountersNodeType_VA;
}

/* Fills the record returned by CiviliansAllocUnit(arg0) with nine dwords copied from ecx and three from
   edi, then stores CiviliansNodeMotions's argument, edx, ebx, arg2 and vcGameTime in its fields and
   returns 1, or 0 when the table lookups at 0x221834/0x221854 or CiviliansNodeMotions fail. */
uint32_t CosmeticUnitCreate(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t edi, uint32_t model_index, uint32_t motion_index, uint32_t lane_speed)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edx = 0, esi = 0, handle = 0;
	uint32_t saved_lane_speed = 0, saved_motion_index = 0, saved_model_index = 0;

	saved_model_index = model_index;
	saved_motion_index = motion_index;
	saved_lane_speed = lane_speed;
	handle = eax;
	esi = ecx;
	eax_2 = CiviliansAllocUnit(handle);
	if (eax_2 == 0u)
	{
		eax_2 = 0u;
		return eax_2;
	}
	edx = saved_model_index;
	if (CiviliansNodeModels(edx) == 0u || CiviliansNodeSwatches(ebx) == 0u)
	{
		eax_2 = 0u;
		return eax_2;
	}
	ecx_2 = saved_motion_index;
	if (CiviliansNodeMotions(ecx_2) == 0u)
	{
		eax_2 = 0u;
		return eax_2;
	}
	CosmeticUnit_rotation_BITS(eax_2)[0] = MEM32(esi);
	CosmeticUnit_rotation_BITS(eax_2)[1] = MEM32(esi + 4u);
	CosmeticUnit_rotation_BITS(eax_2)[2] = MEM32(esi + 8u);
	CosmeticUnit_rotation_BITS(eax_2)[3] = MEM32(esi + 0xCu);
	CosmeticUnit_rotation_BITS(eax_2)[4] = MEM32(esi + 0x10u);
	CosmeticUnit_rotation_BITS(eax_2)[5] = MEM32(esi + 0x14u);
	CosmeticUnit_rotation_BITS(eax_2)[6] = MEM32(esi + 0x18u);
	CosmeticUnit_rotation_BITS(eax_2)[7] = MEM32(esi + 0x1Cu);
	CosmeticUnit_rotation_BITS(eax_2)[8] = MEM32(esi + 0x20u);
	CosmeticUnit_position_BITS(eax_2)[0] = Vector3_x_BITS(edi);
	CosmeticUnit_position_BITS(eax_2)[1] = Vector3_y_BITS(edi);
	esi = Vector3_z_BITS(edi);
	CosmeticUnit_state(eax_2) = ecx_2;
	CosmeticUnit_position_BITS(eax_2)[2] = esi;
	CosmeticUnit_model_index(eax_2) = edx;
	CosmeticUnit_swatch_index(eax_2) = ebx;
	CosmeticUnit_lane_speed(eax_2) = saved_lane_speed;
	CosmeticUnit_state_time(eax_2) = vcGameTime;
	eax_2 = 1u;
	return eax_2;
}

/* Spawns up to ecx random cosmetic units for the emitter at eax*0x4C+edx when its +0xF0 field is set,
   using vcRandomCosmeticUnit for position, heading and variant choices,
   MatrixSetHeadingPitch/OrthonormalBasisBuildFromDirection to build the transform and CosmeticUnitCreate
   to create each unit, incrementing the +0x120 counter and returning the number spawned in *p_eax. */
uint32_t CosmeticUnitSpawn(uint32_t eax, uint32_t ecx, uint32_t node, uint32_t motion_index)
{
	uint8_t eax_3 = 0;
	uint32_t direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, heading = 0, ignored = 0, ignored_2 = 0, lane_speed = 0, matrix = 0, model_index = 0, out = 0, pitch = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, saved_motion_index = 0, saved_node = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x3Cu;
	saved_node = node;
	saved_motion_index = motion_index;
	edx = node;
	esi = eax * 0x4Cu + edx;
	stack_48 = 0u;
	if (MEM32(esi + 0xF0u) == 0u)
	{
		eax_2 = 0u;
		g_esp = g_esp + 0x3Cu;
		return eax_2;
	}
	if ((int32_t)ecx <= 0)
	{
		eax_2 = stack_48;
		g_esp = g_esp + 0x3Cu;
		return eax_2;
	}
	stack = (eax + 3u) * 0x4Cu + edx;
	ebp = eax & 0xFu;
	stack_44 = ecx;
	do
	{
		ecx_2 = stack;
		stack_50 = MEM32(esi + 0xD8u);
		stack_4C = MEM32(ecx_2);
		x86_call(vcRandomCosmeticUnit_entry, 0x000D8FA9u, 0);
		ecx_2 = g_ecx;
		f0 = x87_pop();
		ecx_2 = MEM32(esi + 0xE0u);
		edx = MEM32(esi + 0xECu);
		f0 = x87_round(f0 * x87_round(x87_float(stack_4C) - x87_float(stack_50)));
		MEM32(g_esp + 0x10u) = MEM32(esi + 0xDCu);
		stack_4C = edx;
		f0 = x87_round(f0 + x87_float(stack_50));
		stack_50 = ecx_2;
		MEMF(g_esp + 0xCu) = (float)f0;
		g_ecx = ecx_2;
		x86_call(vcRandomCosmeticUnit_entry, 0x000D8FDEu, 0);
		ecx_2 = g_ecx;
		f0 = x87_pop();
		MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(f0 * x87_round(x87_float(stack_4C) - x87_float(stack_50))) + x87_float(stack_50));
		g_ecx = ecx_2;
		x86_call(vcRandomCosmeticUnit_entry, 0x000D8FF5u, 0);
		ecx_2 = g_ecx;
		f0 = x87_pop();
		if ((int32_t)x87_ftol(x87_round(f0 * 4.0)) >= 3)
			edi = 3u;
		else
		{
			g_ecx = ecx_2;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D900Au, 0);
			ecx_2 = g_ecx;
			f0 = x87_pop();
			edi = x87_ftol(x87_round(f0 * 4.0));
		}
		if (MEM32(esi + 0x118u) == 0u)
		{
			x86_call(vcRandomCosmetic_entry, 0x000D9034u, 0);
			eax_2 = g_eax;
			ignored = g_ecx;
			ecx_2 = 3u;
			ebx = x86_urem64(0u, eax_2, 3u);
		}
		else
			ebx = 3u;
		if ((MEM8(esi + 0xF0u) & 4u) == 0u)
		{
			MEM32(g_esp + 0x18u) = 0x3F800000u;
			MEM32(g_esp + 0x1Cu) = 0u;
			MEM32(g_esp + 0x20u) = 0u;
			MEM32(g_esp + 0x24u) = 0u;
			MEM32(g_esp + 0x28u) = 0x3F800000u;
			MEM32(g_esp + 0x2Cu) = 0u;
			MEM32(g_esp + 0x30u) = 0u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0x3F800000u;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9145u, 0);
			ecx_2 = g_ecx;
			f0 = x87_pop();
			heading = float_to_bits((float)x87_round(f0 * 359.9f));
			out = g_esp + 0x18u;
			pitch = 0u;
			MatrixSetHeadingPitch(out, heading, pitch, &ignored_2, &ignored);
		}
		else
		{
			eax_2 = MEM32(esi + 0xF8u);
			ecx_2 = MEM32(esi + 0xFCu);
			MEM32(g_esp) = MEM32(esi + 0xF4u);
			f0_2 = FLOAT_AT(g_esp);
			MEM32(g_esp + 4u) = eax_2;
			MEM32(g_esp + 8u) = ecx_2;
			if (f0_2 < 0.0001f && FLOAT_AT(g_esp) > -0.0001f && FLOAT_AT(g_esp + 4u) < 0.0001f && FLOAT_AT(g_esp + 4u) > -0.0001f && FLOAT_AT(g_esp + 8u) < 0.0001f && FLOAT_AT(g_esp + 8u) > -0.0001f)
			{
				MEM32(g_esp) = 0x3F800000u;
				MEM32(esi + 0xF4u) = 0x3F800000u;
			}
			direction = g_esp;
			matrix = g_esp + 0x18u;
			OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_2, &ignored, &ebp);
		}
		g_ecx = ignored;
		x86_call(vcRandomCosmeticUnit_entry, 0x000D9161u, 0);
		ignored = g_ecx;
		f0 = x87_pop();
		if ((uint32_t)x87_ftol(x87_round(f0 * 5.0)) >= 4u)
			eax_3 = 4u;
		else
		{
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9176u, 0);
			ignored = g_ecx;
			f0 = x87_pop();
			eax_3 = (uint8_t)x87_ftol(x87_round(f0 * 5.0));
		}
		lane_speed = ((eax_3 & 0xFu) << 4) | ebp;
		eax_2 = MEM32(saved_node + 0x598u);
		motion_index = saved_motion_index;
		model_index = edi;
		edi = g_esp + 0xCu;
		ecx_2 = g_esp + 0x18u;
		eax_2 = CosmeticUnitCreate(eax_2, ecx_2, ebx, edi, model_index, motion_index, lane_speed);
		if (eax_2 != 0u)
		{
			MEM32(esi + 0x120u) = MEM32(esi + 0x120u) + 1u;
			stack_48 = stack_48 + 1u;
		}
		t1 = stack_44;
		stack_44 = t1 - 1u;
	} while (t1 != 1u);
	eax_2 = stack_48;
	g_esp = g_esp + 0x3Cu;
	return eax_2;
}

/* The CiviliansNode type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CiviliansNode_Startup(void)
{
	uint32_t clear = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, name_2 = 0, set = 0, type = 0;

	type = 0x30u;
	x86_call(vcObjectCreate_entry, 0x000D91F7u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	CiviliansNodeScene = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D9209u, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = Male01Average140Text_VA;
	type = 6u;
	eax = x86_call(vcObjectGet_entry, 0x000D9215u, 2, type, name_2);
	name_2 = Female01Average150Text_VA;
	type = 6u;
	CiviliansNodeModels(0) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D9226u, 2, type, name_2);
	name_2 = Male02PhattBoy140Text_VA;
	type = 6u;
	CiviliansNodeModels(1) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D9237u, 2, type, name_2);
	name_2 = Female02ShortSkirt177Text_VA;
	type = 6u;
	CiviliansNodeModels(2) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D9248u, 2, type, name_2);
	name_2 = PeopleSwatches01Text_VA;
	type = 2u;
	CiviliansNodeModels(3) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D9259u, 2, type, name_2);
	name_2 = PeopleSwatches02Text_VA;
	type = 2u;
	CiviliansNodeSwatches(0) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D926Au, 2, type, name_2);
	name_2 = PeopleSwatches03Text_VA;
	type = 2u;
	CiviliansNodeSwatches(1) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D927Eu, 2, type, name_2);
	name_2 = PeopleRdfSwatches01Text_VA;
	type = 2u;
	CiviliansNodeSwatches(2) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D928Fu, 2, type, name_2);
	name_2 = CiviliansNodePhIdleText_VA;
	type = 9u;
	CiviliansNodeSwatches(3) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D92A0u, 2, type, name_2);
	name_2 = PhWalkText_VA;
	type = 9u;
	CiviliansNodeMotions(0) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D92B1u, 2, type, name_2);
	name_2 = PhRunText_VA;
	type = 9u;
	CiviliansNodeMotions(1) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D92C2u, 2, type, name_2);
	name_2 = PhDieText_VA;
	type = 9u;
	CiviliansNodeMotions(2) = eax;
	eax = x86_call(vcObjectGet_entry, 0x000D92D3u, 2, type, name_2);
	name = Male01Text_VA;
	CiviliansNodeMotions(3) = eax;
	eax = vcMultiSubObjectCreateByName(name);
	clear = 0u;
	set = 0x1014u;
	handle = eax;
	CiviliansNodeMale01Object = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D92F4u, 3, handle, set, clear);
	eax = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	return eax;
}

/* The CiviliansNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t CiviliansNode_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = CiviliansNodeScene;
	x86_call(vcObjectRelease_entry, 0x000D930Cu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = CiviliansNodeMale01Object;
	CiviliansNodeScene = 0u;
	x86_call(vcObjectRelease_entry, 0x000D9322u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	CiviliansNodeMale01Object = 0u;
	esi = CiviliansNodeModels_VA;
	do
	{
		handle = MEM32(esi);
		x86_call(vcObjectRelease_entry, 0x000D933Cu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221844);
	esi = CiviliansNodeMotions_VA;
	do
	{
		eax = MEM32(esi);
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000D935Du, 1, handle);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221854);
	esi = CiviliansNodeSwatches_VA;
	do
	{
		handle = MEM32(esi);
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000D937Eu, 1, handle);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221864);
	return eax;
}

/* Resolves the handle in node_handle to a scene object and calls vcSceneObjectChangeFlags with the
   object's +0x598 scene object, setting bit 4 of its change flags when arg1 is zero and clearing it when
   arg1 is non-zero. */
void SceneObjectChangeFlagsFromBool(uint32_t node_handle, uint32_t visible)
{
	uint32_t zero = 0, carry = 0;
	uint32_t clear = 0, eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0;
	uint32_t saved_visible = 0;

	saved_visible = visible;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = saved_visible;
		edx = ecx;
		carry = edx != 0u;
		edx = 0u - edx;
		clear = (edx - edx - carry) & 4u;
		zero = ecx == 0u;
		set = ((zero == 0u) - 1u) & 4u;
		handle = MEM32(eax + 0x598u);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000D93E6u, 3, handle, set, clear);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
}

/* Updates a scene object's sixteen cosmetic-unit slots: resolves the player object through Players and
   GameObjectFromHandle, sets the object's change flags with vcSceneObjectChangeFlags, then for each slot
   ages its timer against vcGameTime, switches its state with vcRandomCosmeticUnit, repositions it inside
   its box with vcBoxCenter and retires expired units. */
uint32_t SceneObjectUpdateCosmeticUnits(uint32_t ecx, uint32_t node, uint32_t time)
{
	bool L_0D9630 = false;
	uint8_t eax_2 = 0;
	uint32_t box = 0, box_2 = 0, candidate_handle = 0, centre = 0, clear = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, motion_index = 0, node_2 = 0, set = 0, sphere = 0, vector = 0;
	uint32_t stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, saved_eax = 0, stack_48 = 0, saved_time = 0, stack_1FFFFC = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x1Cu;
	stack_1FFFFC = node;
	saved_time = time;
	eax = EditorModeOn;
	esi = 0u;
	if (eax != 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	ebp = stack_1FFFFC;
	if (MEM32(ebp + 0x59Cu) == esi)
	{
		if (MEM32(ebp + 0xD0u) == esi)
		{
			eax = Players(0);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax != esi)
				MEM32(ebp + 0xD0u) = Player_entity(eax);
		}
		clear = 4u;
		set = esi;
		handle = MEM32(ebp + 0x598u);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000D9453u, 3, handle, set, clear);
		eax = g_eax;
		ecx = g_ecx;
		ignored_2 = g_edx;
		MEM32(ebp + 0x59Cu) = saved_time;
	}
	if (MEM32(ebp + 0xC8u) != 1u)
	{
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	if (MEM32(ebp + 0x5A0u) < saved_time)
	{
		eax = MEM32(ebp + 0xD0u);
		MEM32(g_esp + 0x18u) = MEM32(ebp + 0xD4u);
		MEM32(ebp + 0x5A4u) = esi;
		ebx = ebp + 0xD8u;
		stack_30 = ebx;
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == esi)
		{
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		MEM32(g_esp + 0xCu) = MEM32(eax + 8u);
		MEM32(g_esp + 0x10u) = MEM32(eax + 0xCu);
		MEM32(g_esp + 0x14u) = MEM32(eax + 0x10u);
		stack_1FFFFC = esi;
		stack_2C = ebp + 0xF0u;
		do
		{
			if (MEM32(ebx + 0x18u) != 0u)
			{
				candidate_handle = 0u;
				GameObjectSlotsRefreshInBounds(ebx, candidate_handle);
				box = ebx;
				sphere = g_esp + 0xCu;
				eax = SphereIntersectsBox(sphere, box);
				if (eax != 0u)
				{
					eax = MEM32(ebx + 0x48u);
					esi = MEM32(ebx + 0x28u);
					MEM32(ebx + 0x44u) = 1u;
					if ((int32_t)eax < (int32_t)esi)
					{
						esi -= eax;
						edi = 0u;
						if ((MEM8(stack_2C) & 4u) == 0u)
						{
							edx = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)esi) >> 32;
							eax = stack_1FFFFC;
							ebx = edx + (edx >> 31);
							motion_index = edi;
							node_2 = ebp;
							ecx_2 = ebx;
							eax = CosmeticUnitSpawn(eax, ecx_2, node_2, motion_index);
							edi = eax;
							eax = esi - ebx;
							esi = eax - ((int32_t)eax >> 31);
							eax = stack_1FFFFC;
							esi = (int32_t)esi >> 1;
							motion_index = 2u;
							node_2 = ebp;
							ecx_2 = esi;
							eax = CosmeticUnitSpawn(eax, ecx_2, node_2, motion_index);
							edi += eax;
						}
						eax = stack_1FFFFC;
						motion_index = 1u;
						node_2 = ebp;
						ecx_2 = esi;
						eax = CosmeticUnitSpawn(eax, ecx_2, node_2, motion_index);
						ebx = stack_30;
						edi += eax;
						if ((int32_t)edi < (int32_t)esi)
							MEM32(ebp + 0x5A4u) = MEM32(ebp + 0x5A4u) + (esi - edi);
					}
				}
				else
					MEM32(ebx + 0x44u) = eax;
			}
			ebx += 0x4Cu;
			eax = stack_1FFFFC + 1u;
			stack_1FFFFC = eax;
			stack_2C = stack_2C + 0x4Cu;
			stack_30 = ebx;
		} while ((int32_t)eax < 0x10);
		ecx = saved_time + 0x64u;
		MEM32(ebp + 0x5A0u) = ecx;
	}
	handle = MEM32(ebp + 0x598u);
	vcPhysiqueManagerGetFirstUnit(handle, &eax, &ecx);
	esi = eax;
	stack_2C = 0u;
	if (esi == 0u)
	{
		handle = MEM32(ebp + 0x598u);
		eax = CiviliansUpdateBoundingBox(handle);
		MEM32(ebp + 0x59Cu) = saved_time;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	do
	{
		edi = (MEM32(esi + 0x34u) & 0xFu) * 0x4Cu + ebp + 0xD8u;
		L_0D9630 = MEM32(ebp + 0x5A4u) == 0u || MEM32(edi + 0x44u) != 0u;
		if (!L_0D9630)
		{
			ecx = MEM32(edi + 0x48u);
			L_0D9630 = ecx == 0u;
			if (!L_0D9630)
			{
				eax = esi;
				esi = MEM32(esi + 0x44u);
				MEM32(edi + 0x48u) = ecx - 1u;
				ecx_2 = MEM32(ebp + 0x598u);
				saved_eax = eax;
				MEM32(ebp + 0x5A4u) = MEM32(ebp + 0x5A4u) - 1u;
				stack_48 = ecx_2;
				handle = stack_48;
				node = saved_eax;
				ecx = CiviliansFreeUnit(handle, node);
				stack_2C = 0u;
			}
		}
		if (L_0D9630)
		{
			eax_2 = MEM8(esi + 0x38u);
			if (eax_2 != 0u)
			{
				if (eax_2 != 1u)
				{
					if (eax_2 != 2u)
					{
						if (eax_2 == 3u && MEM32(esi + 0x30u) < vcGameTime)
							stack_2C = esi;
					}
					else
					{
						MEM32(g_esp) = MEM32(esi + 8u);
						MEM32(g_esp + 4u) = MEM32(esi + 0x14u);
						MEM32(g_esp + 8u) = MEM32(esi + 0x20u);
						stack_30 = g_esp;
						eax = esi + 0x24u;
						stack_1FFFFC = float_to_bits((float)FLOAT_AT(((MEM32(esi + 0x34u) >> 4) & 0xFu) * 4u + CiviliansFastSpeeds_VA));
						stack_28 = eax;
						stack_24 = eax;
						ebx = stack_30;
						ecx_2 = stack_28;
						eax = stack_24;
						t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
						t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx_2));
						t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx_2 + 4u));
						MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx_2 + 8u));
						MEMF(eax) = (float)t2;
						MEMF(eax + 4u) = (float)t3;
						ecx_2 = vcGameTime;
						if (MEM32(esi + 0x30u) < ecx_2)
						{
							x86_call(vcRandomCosmeticUnit_entry, 0x000D9813u, 0);
							ecx_2 = g_ecx;
							f0 = x87_pop();
							if (f0 < 0.04f)
							{
								MEM8(esi + 0x38u) = 1u;
								MEM32(esi + 0x30u) = vcGameTime + 0x9C4u;
							}
						}
					}
				}
				else
				{
					MEM32(g_esp) = MEM32(esi + 8u);
					MEM32(g_esp + 4u) = MEM32(esi + 0x14u);
					MEM32(g_esp + 8u) = MEM32(esi + 0x20u);
					eax = esi + 0x24u;
					stack_1FFFFC = float_to_bits((float)FLOAT_AT(((MEM32(esi + 0x34u) >> 4) & 0xFu) * 4u + CiviliansSlowSpeeds_VA));
					stack_24 = g_esp;
					stack_28 = eax;
					stack_30 = eax;
					ebx = stack_24;
					ecx_2 = stack_28;
					eax = stack_30;
					t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
					t5 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx_2));
					t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx_2 + 4u));
					MEMF(eax + 8u) = (float)x87_round(t4 + FLOAT_AT(ecx_2 + 8u));
					MEMF(eax) = (float)t5;
					MEMF(eax + 4u) = (float)t6;
					if (MEM32(esi + 0x30u) < vcGameTime)
					{
						g_ecx = ecx_2;
						x86_call(vcRandomCosmeticUnit_entry, 0x000D9738u, 0);
						ecx_2 = g_ecx;
						f0 = x87_pop();
						if (f0 < 0.15f)
						{
							x86_call(vcRandomCosmeticUnit_entry, 0x000D974Eu, 0);
							ecx_2 = g_ecx;
							f0 = x87_pop();
							if (!(f0 < 0.5))
							{
								MEM8(esi + 0x38u) = 0u;
								MEM32(esi + 0x30u) = vcGameTime + 0x5DCu;
							}
							else
							{
								MEM8(esi + 0x38u) = 2u;
								MEM32(esi + 0x30u) = vcGameTime + 0x7D0u;
							}
						}
					}
				}
			}
			else if (MEM32(esi + 0x30u) < vcGameTime)
			{
				g_ecx = ecx;
				x86_call(vcRandomCosmeticUnit_entry, 0x000D964Bu, 0);
				ecx = g_ecx;
				f0 = x87_pop();
				if (!(f0 < 0.25))
					MEM32(esi + 0x30u) = vcGameTime;
				else
				{
					x86_call(vcRandomCosmeticUnit_entry, 0x000D965Du, 0);
					ecx = g_ecx;
					f0 = x87_pop();
					if (!(f0 < 0.5))
					{
						MEM8(esi + 0x38u) = 1u;
						MEM32(esi + 0x30u) = vcGameTime + 0x9C4u;
						MEM32(esi + 0x30u) = vcGameTime;
					}
					else
					{
						MEM8(esi + 0x38u) = 2u;
						MEM32(esi + 0x30u) = vcGameTime + 0x7D0u;
						MEM32(esi + 0x30u) = vcGameTime;
					}
				}
			}
			edx = esi + 0x24u;
			ecx = 0u;
			if (FLOAT_AT(esi + 0x24u) < FLOAT_AT(edi))
				ecx = 1u;
			if (FLOAT_AT(edx) > FLOAT_AT(edi + 0xCu))
				ecx |= 2u;
			if (FLOAT_AT(edx + 8u) < FLOAT_AT(edi + 8u))
				ecx |= 4u;
			if (FLOAT_AT(edx + 8u) > FLOAT_AT(edi + 0x14u))
				ecx |= 8u;
			if (ecx != 0u)
			{
				eax_2 = MEM8(esi + 0x38u);
				if (eax_2 != 0u && eax_2 != 3u)
				{
					eax_2 = (uint8_t)MEM32(edi + 0x18u);
					stack_1FFFFC = float_to_bits((float)x87_round(x87_round(FLOAT_AT(edi + 0xCu) - FLOAT_AT(edi)) * 0.5));
					stack_30 = float_to_bits((float)x87_round(x87_round(FLOAT_AT(edi + 0x14u) - FLOAT_AT(edi + 8u)) * 0.5));
					if ((eax_2 & 4u) == 0u)
					{
						if ((eax_2 & 1u) != 0u)
						{
							centre = g_esp;
							box_2 = edi;
							x86_call(vcBoxCenter_entry, 0x000D991Eu, 2, box_2, centre);
							stack_28 = edx;
							stack = g_esp;
							stack_24 = g_esp;
							ebx = stack;
							ecx_2 = stack_28;
							eax = stack_24;
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx_2 + 4u));
							t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx_2 + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx_2));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t7;
							g_ecx = ecx_2;
							x86_call(vcRandomCosmeticUnit_entry, 0x000D9960u, 0);
							ecx_2 = g_ecx;
							f0 = x87_pop();
							if (!(f0 < 0.25))
							{
								if (!(f0 < 0.5))
								{
									if (!(f0 < 0.75))
									{
										g_ecx = ecx_2;
										x86_call(vcRandomCosmeticUnit_entry, 0x000D99CEu, 0);
										ecx_2 = g_ecx;
										f0 = x87_pop();
										f0 = x87_round(FLOAT_AT(g_esp) - x87_round(f0 * x87_float(stack_1FFFFC)));
									}
									else
									{
										g_ecx = ecx_2;
										x86_call(vcRandomCosmeticUnit_entry, 0x000D99BFu, 0);
										ecx_2 = g_ecx;
										f0 = x87_pop();
										f0 = x87_round(x87_round(f0 * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp));
									}
									MEMF(g_esp) = (float)f0;
									x86_call(vcRandomCosmeticUnit_entry, 0x000D99DFu, 0);
									ecx_2 = g_ecx;
									f0 = x87_pop();
									f0 = x87_round(FLOAT_AT(g_esp + 8u) - x87_round(f0 * x87_float(stack_30)));
								}
								else
								{
									g_ecx = ecx_2;
									x86_call(vcRandomCosmeticUnit_entry, 0x000D9992u, 0);
									ecx_2 = g_ecx;
									f0 = x87_pop();
									f0 = x87_round(FLOAT_AT(g_esp) - x87_round(f0 * x87_float(stack_1FFFFC)));
									MEMF(g_esp) = (float)f0;
									x86_call(vcRandomCosmeticUnit_entry, 0x000D99A3u, 0);
									ecx_2 = g_ecx;
									f0 = x87_pop();
									f0 = x87_round(x87_round(f0 * x87_float(stack_30)) + FLOAT_AT(g_esp + 8u));
								}
							}
							else
							{
								g_ecx = ecx_2;
								x86_call(vcRandomCosmeticUnit_entry, 0x000D9974u, 0);
								ecx_2 = g_ecx;
								f0 = x87_pop();
								f0 = x87_round(x87_round(f0 * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp));
								MEMF(g_esp) = (float)f0;
								x86_call(vcRandomCosmeticUnit_entry, 0x000D99A3u, 0);
								ecx_2 = g_ecx;
								f0 = x87_pop();
								f0 = x87_round(x87_round(f0 * x87_float(stack_30)) + FLOAT_AT(g_esp + 8u));
							}
							MEMF(g_esp + 8u) = (float)f0;
							vector = g_esp;
							MEM32(g_esp + 4u) = 0u;
							Vector3Normalize(vector);
							direction = g_esp;
							matrix = esi;
							OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ecx, &ebp);
						}
					}
					else
					{
						MEM32(g_esp) = MEM32(esi + 8u);
						MEM32(g_esp + 4u) = MEM32(esi + 0x14u);
						f0_2 = FLOAT_AT(esi + 0x20u);
						direction = g_esp;
						MEMF(g_esp) = (float)-FLOAT_AT(g_esp);
						matrix = esi;
						MEMF(g_esp + 4u) = (float)-FLOAT_AT(g_esp + 4u);
						MEMF(g_esp + 8u) = (float)-f0_2;
						OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ecx, &ebp);
					}
				}
			}
			eax = stack_2C;
			esi = MEM32(esi + 0x44u);
			if (eax != 0u)
			{
				saved_eax = eax;
				MEM32(edi + 0x48u) = MEM32(edi + 0x48u) - 1u;
				stack_48 = MEM32(ebp + 0x598u);
				handle = stack_48;
				node = saved_eax;
				ecx = CiviliansFreeUnit(handle, node);
				stack_2C = 0u;
			}
		}
	} while (esi != 0u);
	handle = MEM32(ebp + 0x598u);
	eax = CiviliansUpdateBoundingBox(handle);
	MEM32(ebp + 0x59Cu) = saved_time;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* Creates a civilian GameObject for the CiviliansNode entry at index ebx when its +0xF0 is set, naming
   it via vcFormat and initializing it with GameObjectSetCivilianKind and GameObjectSetPlacement. */
void CiviliansNodeCreateCivilian(uint32_t eax, uint32_t ebx, uint32_t flags, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t angle_delta = 0, eax_2 = 0, ebp_2 = 0, ecx = 0, edx = 0, entry_index = 0, esi_2 = 0, family = 0, ignored = 0, ignored_2 = 0, object_handle = 0, placed_handle = 0, position = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = flags;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	ecx = EditorModeOn;
	g_esp = g_esp - 0x90u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	if (ecx != 0u)
	{
		edx = ebx * 0x4Cu + eax;
		if (MEM32(edx + 0xF0u) != 0u)
		{
			MEM32(g_esp + 0xCu) = Node_position_BITS(eax)[0];
			ecx = Node_position_BITS(eax)[1];
			eax_2 = Node_position_BITS(eax)[2];
			MEM32(g_esp + 0x10u) = ecx;
			MEM32(g_esp + 0x14u) = eax_2;
			x86_rep_stos32(g_esp + 0x18u, 0u, 0x20u);
			ecx = MEM32(ebp_2 + 8u);
			MEM32(g_esp + 0x6Cu) = 0u;
			MEM32(g_esp + 0x70u) = 0u;
			MEM32(g_esp + 0x74u) = 0u;
			MEM32(g_esp + 0x7Cu) = 0u;
			MEM32(g_esp + 0x80u) = 0u;
			MEM32(g_esp + 0x84u) = 0u;
			eax_2 = g_esp + 0x5Cu;
			MEM32(g_esp + 0x58u) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx + 0xD8u;
			MEM32(g_esp + 0x70u) = 0x3F800000u;
			MEM32(g_esp + 0x80u) = 0x3F800000u;
			MEM32(g_esp + 0x90u) = 0x3F800000u;
			x86_call(vcBoxCenter_entry, 0x000D9B0Eu, 0);
			edx = MEM32(edx + 0xDCu);
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx + 1u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = CiviliansVolumeFormat_VA;
			MEM32(g_esp + 0x6Cu) = edx;
			eax_2 = x86_call(vcFormat_entry, 0x000D9B2Bu, 0);
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			ecx = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			x86_call(crt_strncpy, 0x000D9B39u, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x80u;
			edx = g_esp + 0x28u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xAu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xBu;
			family = MEM32(g_esp);
			type = MEM32(g_esp + 4u);
			start_data = MEM32(g_esp + 8u);
			start_data_size = MEM32(g_esp + 0xCu);
			GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
			esi_2 = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			object_handle = MEM32(g_esp);
			entry_index = MEM32(g_esp + 4u);
			GameObjectSetCivilianKind(object_handle, entry_index);
			g_esp = g_esp + 0x24u;
			if (esi_2 != 0u)
			{
				eax_2 = g_esp + 0x5Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax_2;
				ecx = g_esp + 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				MEM32(g_esp + 0x18u) = 0u;
				MEM32(g_esp + 0x1Cu) = 0u;
				MEM32(g_esp + 0x20u) = 0u;
				placed_handle = MEM32(g_esp);
				angle_delta = MEM32(g_esp + 4u);
				position = MEM32(g_esp + 8u);
				GameObjectSetPlacement(placed_handle, angle_delta, position);
				g_esp = g_esp + 0xCu;
			}
		}
	}
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Resolves two GameObjects with GameObjectFromHandle and updates the bounds of CiviliansNode entry arg2
   and entry arg2+3 using vcBoxCenter of the first object's box and the second object's position. */
void CiviliansNodeUpdateEntryBounds(uint32_t node_handle, uint32_t volume_handle, uint32_t entry_index)
{
	uint32_t box = 0, centre = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_entry_index = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = node_handle;
	stack_1FFFFC = volume_handle;
	saved_entry_index = entry_index;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = stack_1FFFFC;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ebp = saved_entry_index;
		esi = ebp * 0x4Cu + edi;
		centre = g_esp;
		edx = esi + 0xD8u;
		box = edx;
		x86_call(vcBoxCenter_entry, 0x000D9C01u, 2, box, centre);
		MEM32(g_esp + 4u) = MEM32(esi + 0xDCu);
		stack_1FFFFC = g_esp;
		stack = ebx + 0x7Cu;
		stack_200000 = g_esp;
		ebx = stack;
		ecx = stack_1FFFFC;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		stack_1FFFFC = g_esp;
		stack = edx;
		stack_200000 = edx;
		ebx = stack;
		ecx = stack_1FFFFC;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		eax = edi + (ebp + 3u) * 0x4Cu;
		stack_1FFFFC = g_esp;
		stack = eax;
		stack_200000 = eax;
		ebx = stack;
		ecx = stack_1FFFFC;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
	}
	g_esp = g_esp + 0xCu;
}

/* Initializes the CiviliansNode's 16-entry array and animation/motion tables through
   CiviliansInitUnitPool, CiviliansSetFadeDistances, ObjectSetIndexedRef, ObjectRefArraySetElement and
   CiviliansNodeMotions, seeds random cosmetic values, and sets the state handler at entry+8. */
void CiviliansNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, far_distance = 0, handle_2 = 0, index = 0, model_index = 0, motion_handle = 0, near_distance = 0, object_handle = 0, object_handle_2 = 0, swatch_index = 0, template = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	saved_entry = entry;
	template = data;
	object_handle_2 = handle;
	GameObjectCopyFromTemplate(object_handle_2, template);
	ebx = 0u;
	Node_flags(node) |= 0x100u;
	Node_state(node) = 1;
	CiviliansNode_range_BITS(node) = 0x437A0000u;
	CiviliansNode_object(node) = 0u;
	eax = node + 0xE0u;
	edx = 0x10u;
	ecx = 0xFF7FFFFFu;
	do
	{
		MEM32(eax + 4u) = ecx;
		MEM32(eax + 8u) = ecx;
		MEM32(eax + 0xCu) = ecx;
		MEM32(eax - 8u) = 0x7F7FFFFFu;
		MEM32(eax - 4u) = 0x7F7FFFFFu;
		MEM32(eax) = 0x7F7FFFFFu;
		MEM32(eax + 0x14u) = ebx;
		MEM32(eax + 0x18u) = ebx;
		MEM32(eax + 0x1Cu) = ebx;
		MEM32(eax + 0x10u) = ebx;
		MEM32(eax + 0x3Cu) = ebx;
		MEM32(eax + 0x20u) = 0x1Eu;
		MEM32(eax + 0x40u) = ebx;
		MEM32(eax + 0x24u) = 0x3F800000u;
		MEM32(eax + 0x28u) = ebx;
		MEM32(eax + 0x38u) = ebx;
		edi = 0u;
		ebp = eax + 0x2Cu;
		MEM32(ebp) = 0u;
		MEM32(ebp + 4u) = 0u;
		t1 = edx;
		edx = t1 - 1u;
		MEM32(ebp + 8u) = 0u;
		eax += 0x4Cu;
	} while (t1 != 1u);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansNode_updated_at(node) = ebx;
	CiviliansNode_next_spawn_time(node) = ebx;
	CiviliansNode_shortfall(node) = ebx;
	CiviliansInitUnitPool(handle_2);
	far_distance = CiviliansSceneFields_BITS(1);
	near_distance = CiviliansSceneFields_BITS(0);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansSetFadeDistances(handle_2, near_distance, far_distance);
	index = ebx;
	object_handle = CiviliansNodeModels(0);
	handle_2 = CiviliansNode_scene_object(node);
	ObjectSetIndexedRef(handle_2, object_handle, index);
	index = 1u;
	object_handle = CiviliansNodeModels(1);
	handle_2 = CiviliansNode_scene_object(node);
	ObjectSetIndexedRef(handle_2, object_handle, index);
	index = 2u;
	object_handle = CiviliansNodeModels(2);
	handle_2 = CiviliansNode_scene_object(node);
	ObjectSetIndexedRef(handle_2, object_handle, index);
	index = 3u;
	object_handle = CiviliansNodeModels(3);
	handle_2 = CiviliansNode_scene_object(node);
	ObjectSetIndexedRef(handle_2, object_handle, index);
	do
	{
		swatch_index = edi;
		model_index = ebx;
		object_handle = CiviliansNodeSwatches(edi);
		handle_2 = CiviliansNode_scene_object(node);
		ObjectRefArraySetElement(handle_2, object_handle, model_index, swatch_index);
		swatch_index = edi;
		model_index = 1u;
		object_handle = CiviliansNodeSwatches(edi);
		handle_2 = CiviliansNode_scene_object(node);
		ObjectRefArraySetElement(handle_2, object_handle, model_index, swatch_index);
		swatch_index = edi;
		model_index = 2u;
		object_handle = CiviliansNodeSwatches(edi);
		handle_2 = CiviliansNode_scene_object(node);
		ObjectRefArraySetElement(handle_2, object_handle, model_index, swatch_index);
		swatch_index = edi;
		model_index = 3u;
		object_handle = CiviliansNodeSwatches(edi);
		handle_2 = CiviliansNode_scene_object(node);
		ObjectRefArraySetElement(handle_2, object_handle, model_index, swatch_index);
		edi++;
	} while ((int32_t)edi < 4);
	index = ebx;
	motion_handle = CiviliansNodeMotions(0);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansSetMotion(handle_2, motion_handle, index);
	index = 1u;
	motion_handle = CiviliansNodeMotions(1);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansSetMotion(handle_2, motion_handle, index);
	index = 2u;
	motion_handle = CiviliansNodeMotions(2);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansSetMotion(handle_2, motion_handle, index);
	index = 3u;
	motion_handle = CiviliansNodeMotions(3);
	handle_2 = CiviliansNode_scene_object(node);
	CiviliansSetMotion(handle_2, motion_handle, index);
	eax = CiviliansNodeMale01Object;
	ecx = vcObjectCacheHandle;
	if (eax == ecx)
	{
		eax = vcObjectCacheData;
		object_handle = MEM32(eax + 0xBCu);
		handle_2 = CiviliansNode_scene_object(node);
		ecx = vcGeometryTrailSetMaterial(ecx, handle_2, object_handle);
		do
		{
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9F15u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9F38u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			ebx += 4u;
			MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)ebx < 0x14);
		MEM32(saved_entry + 8u) = 0xD93F0u;
		return;
	}
	if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		object_handle = MEM32(eax + 0xBCu);
		handle_2 = CiviliansNode_scene_object(node);
		ecx = vcGeometryTrailSetMaterial(ecx, handle_2, object_handle);
		do
		{
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9F15u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x000D9F38u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			ebx += 4u;
			MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)ebx < 0x14);
		MEM32(saved_entry + 8u) = 0xD93F0u;
		return;
	}
	edx = vcClassByType(((uint16_t)(CiviliansNodeMale01Object >> 16)));
	vcObjectCacheHandle = eax;
	ecx = MEM32(edx + 0x6Cu);
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
	vcObjectCacheData = eax;
	object_handle = MEM32(eax + 0xBCu);
	handle_2 = CiviliansNode_scene_object(node);
	ecx = vcGeometryTrailSetMaterial(ecx, handle_2, object_handle);
	do
	{
		g_ecx = ecx;
		x86_call(vcRandomCosmeticUnit_entry, 0x000D9F15u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
		g_ecx = ecx;
		x86_call(vcRandomCosmeticUnit_entry, 0x000D9F38u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		ebx += 4u;
		MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
	} while ((int32_t)ebx < 0x14);
	MEM32(saved_entry + 8u) = 0xD93F0u;
}

/* Hands the message to its children (GameObjectSendMessageToChildren), then draws two outlines with
   GameObjectDrawOrientedOutline: at the object of +0xD0 when there is one (colour 0xFF004080), otherwise
   at the first object of family 11 whose kind is 0x40000 (yellow, its direction swinging with the
   counter at 0x221864, which counts up when +0xC8 is 1). */
void CiviliansNodeDrawOutlines(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t own_handle, uint32_t node, uint32_t draw_data)
{
	uint32_t center = 0, color = 0, data = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node_handle = 0, object_handle = 0, object_handle_2 = 0, radius = 0, transform = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = own_handle;
	MEM32(g_esp + 0xCu) = node;
	MEM32(g_esp + 0x10u) = draw_data;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MEM32(ebp_2 - 0x14u) = 0u;
	MEM32(ebp_2 - 0x10u) = 0x3F800000u;
	MEM32(ebp_2 - 0xCu) = 0u;
	object_handle = MEM32(g_esp + 4u);
	data = MEM32(g_esp + 8u);
	GameObjectSendMessageToChildren(object_handle, data, &ignored, &ignored_2);
	ebx_2 = MEM32(ebp_2 + 0x10u);
	eax_2 = MEM32(ebx_2 + 0xD0u);
	g_esp = g_esp + 0xCu;
	if (eax_2 == 0u)
	{
		ebx_2 = MEM32(GameObjectFamilies(11) + 0x14u);
		ecx = MEM32(ebx_2 + 0x28u);
		edi_2 = 0u;
		MEM32(ebp_2 - 4u) = ecx;
		if ((int32_t)ecx <= 0)
		{
			if (MEM32(MEM32(ebp_2 + 0x10u) + 0xC8u) == 1u)
				CiviliansNodeOutlineTick = CiviliansNodeOutlineTick + 1u;
			g_esp = ebp_2;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x14u;
			return;
		}
		for (;;)
		{
			esi_2 = MEM32((MEM32(ebx_2) + 0x1Cu) * edi_2 + MEM32(ebx_2 + 0x24u));
			if ((int32_t)(esi_2 & 0x7F800000u) <= 0)
			{
				edi_2++;
				if ((int32_t)ecx <= (int32_t)edi_2)
					break;
				continue;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			node_handle = MEM32(g_esp);
			PlayerStandInEntityNodeGetObject(node_handle, &eax_2, &ignored_2);
			g_esp = g_esp + 4u;
			if ((eax_2 & 0x7C0000u) != 0x40000u)
			{
				ecx = MEM32(ebp_2 - 4u);
				edi_2++;
				if ((int32_t)ecx <= (int32_t)edi_2)
					break;
				continue;
			}
			if (esi_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax_2, &ignored_2, &ignored_3);
				esi_2 = eax_2;
				g_esp = g_esp + 4u;
			}
			else
				esi_2 = GameObjectLastObject;
			if (esi_2 == 0u)
				break;
			eax_2 = CiviliansNodeOutlineTick;
			MEM32(ebp_2 - 0xCu) = 0u;
			MEM32(ebp_2 - 4u) = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, 0xC8u);
			f0 = (double)(int32_t)MEM32(ebp_2 - 4u);
			MEM32(ebp_2 - 4u) = ebp_2 - 0x14u;
			f0 = x87_round(x87_round(f0 * 0.01f) - 1.001f);
			MEMF(ebp_2 - 0x14u) = (float)x87_round(1.0 - fabs(f0));
			MEMF(ebp_2 - 0x10u) = (float)f0;
			ebx_2 = MEM32(ebp_2 - 4u);
			t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
			f0 = x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
			if (!(0.0f >= f0))
			{
				f0 = x87_round(sqrt(f0));
				f1 = x87_round(1.0 / f0);
				f3 = f1;
				t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
				t3 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
				t4 = x87_round(f3 * FLOAT_AT(ebx_2));
				MEMF(ebx_2 + 8u) = (float)t2;
				MEMF(ebx_2 + 4u) = (float)t3;
				MEMF(ebx_2) = (float)t4;
				MEMF(ebp_2 - 8u) = (float)f0;
			}
			else
				MEMF(ebp_2 - 8u) = (float)f0;
			ebx_2 = MEM32(ebp_2 + 0x10u);
			ecx = MEM32(ebx_2 + 0xD4u);
			edi_2 = MEM32(ebp_2 + 0x14u);
			edx = MEM32(ebp_2 + 0xCu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFF00u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			esi_2 += 0x7Cu;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			object_handle_2 = MEM32(g_esp);
			center = MEM32(g_esp + 8u);
			radius = MEM32(g_esp + 0xCu);
			color = MEM32(g_esp + 0x10u);
			matrix = MEM32(g_esp + 0x14u);
			GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
			ecx = MEM32(ebx_2 + 0xD4u);
			edx = MEM32(ebp_2 + 0xCu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFF00u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(ebp_2 - 0x14u) = 0x3F800000u;
			MEM32(ebp_2 - 0x10u) = 0u;
			MEM32(ebp_2 - 0xCu) = 0u;
			object_handle_2 = MEM32(g_esp);
			center = MEM32(g_esp + 8u);
			radius = MEM32(g_esp + 0xCu);
			color = MEM32(g_esp + 0x10u);
			matrix = MEM32(g_esp + 0x14u);
			GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
			break;
		}
	}
	else
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		object_handle_2 = MEM32(g_esp);
		transform = MEM32(g_esp + 4u);
		GameObjectGetTransform(object_handle_2, transform);
		eax_2 = MEM32(ebx_2 + 0xD4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xFF004080u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object_handle_2 = MEM32(g_esp);
		center = MEM32(g_esp + 8u);
		radius = MEM32(g_esp + 0xCu);
		color = MEM32(g_esp + 0x10u);
		matrix = MEM32(g_esp + 0x14u);
		GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
		eax_2 = MEM32(ebx_2 + 0xD4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xFF004080u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		MEM32(ebp_2 - 0x10u) = 0u;
		MEM32(ebp_2 - 0xCu) = 0x3F800000u;
		object_handle_2 = MEM32(g_esp);
		center = MEM32(g_esp + 8u);
		radius = MEM32(g_esp + 0xCu);
		color = MEM32(g_esp + 0x10u);
		matrix = MEM32(g_esp + 0x14u);
		GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	}
	if (MEM32(MEM32(ebp_2 + 0x10u) + 0xC8u) == 1u)
		CiviliansNodeOutlineTick = CiviliansNodeOutlineTick + 1u;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
}

/* Toggles a state on the game object with NodeSetOrToggleState, sets or clears scene object flags with
   vcSceneObjectChangeFlags according to the node's 0xC8 flag, and stores the next state function pointer
   in the node's state slot. */
void CiviliansNodeSetState(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t clear = 0, data_2 = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, set = 0;

	data_2 = data;
	node_handle = handle;
	NodeSetOrToggleState(node_handle, data_2, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 1u)
	{
		clear = 0u;
		set = 4u;
		handle_2 = CiviliansNode_scene_object(node);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000DA1C0u, 3, handle_2, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		GameObjectEntry_update(entry) = 0u;
		return;
	}
	clear = 4u;
	set = 0u;
	handle_2 = CiviliansNode_scene_object(node);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DA1A5u, 3, handle_2, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	GameObjectEntry_update(entry) = 0xD93F0u;
}

/* The CiviliansNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CiviliansNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t clear = 0, data_2 = 0, draw_data = 0, eax = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, own_handle = 0, set = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	eax = GameObjectMessage_sender(edx);
	edi = entry;
	ecx = GameObjectEntry_handle(edi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		handle = CiviliansNodeScene;
		eax = x86_call(vcObjectClone_entry, 0x000DA202u, 1, handle);
		MEM32(saved_object + 0x598u) = eax;
		eax = 1u;
		return eax;
	}
	if (edx != 0xFFF9u)
	{
		if (edx == 0xFFFEu)
		{
			handle = CiviliansNode_scene_object(object);
			x86_call(vcObjectRelease_entry, 0x000DA256u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		if (edx != 0x2AF8u)
		{
			if (edx == 0x2AF9u)
			{
				eax = 1u;
				return eax;
			}
			if (edx == 0x2AFAu)
			{
				node = object;
				data_2 = data;
				CiviliansNodeSetState(data_2, ecx, node, edi);
				eax = 1u;
				return eax;
			}
			if (edx != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			node_handle = ecx;
			NodeDestroySubtree(node_handle, &ignored, &ignored_3);
			clear = 0u;
			set = 4u;
			handle = MEM32(saved_object + 0x598u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x000DA2DAu, 3, handle, set, clear);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		draw_data = data;
		node_2 = object;
		own_handle = ecx;
		entry = edi;
		CiviliansNodeDrawOutlines(eax, ebx, ebp, esi, edi, entry, own_handle, node_2, draw_data);
		eax = 1u;
		return eax;
	}
	node = object;
	data_2 = data;
	entry = edi;
	CiviliansNodeInitialize(data_2, ecx, node, entry);
	eax = 1u;
	return eax;
}

/* Reads an object of the CiviliansNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CiviliansNode_Load(uint32_t ebx, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t box = 0, buffer = 0, count = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, esi_2 = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, object_handle = 0, state = 0, to = 0;
	uint32_t saved_eax = 0, stack = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	ebp = version;
	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		stack_C = eax;
		esi_2 = eax;
	}
	else
	{
		esi_2 = GameObjectLastObject;
		stack_C = esi_2;
	}
	file = edi;
	GameObjectLoad(file, &eax, &ignored_2);
	to = esi_2 + 0xD4u;
	file = edi;
	MEM32(esi_2 + 0xD0u) = eax;
	x86_call(vcFileReadU32_entry, 0x000DA35Du, 2, file, to);
	ignored_2 = g_edx;
	esi_2 += 0xF0u;
	stack = 0x10u;
	do
	{
		if ((int32_t)ebp < 2)
		{
			ebx_2 = esi_2 + 0x10u;
			MEM32(ebx_2) = 0x1Eu;
		}
		else
		{
			box = esi_2 - 0x18u;
			file = edi;
			FileReadBox(file, box);
			to = esi_2;
			file = edi;
			x86_call(vcFileReadU32_entry, 0x000DA386u, 2, file, to);
			ignored_2 = g_edx;
			count = 1u;
			buffer = esi_2 + 4u;
			file = edi;
			FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
			ebx_2 = esi_2 + 0x10u;
			to = ebx_2;
			file = edi;
			x86_call(vcFileReadU32_entry, 0x000DA39Cu, 2, file, to);
			ignored_2 = g_edx;
			if ((int32_t)ebp >= 6)
			{
				to = esi_2 + 0x14u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x000DA3AEu, 2, file, to);
				ignored_2 = g_edx;
				to = esi_2 + 0x18u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x000DA3B8u, 2, file, to);
				ignored_2 = g_edx;
			}
			if ((int32_t)ebp >= 7)
			{
				to = esi_2 + 0x28u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x000DA3CAu, 2, file, to);
				ignored_2 = g_edx;
			}
		}
		if (MEM32(ebx_2) == 0u)
			MEM32(ebx_2) = 0x1Eu;
		esi_2 += 0x4Cu;
		t1 = stack;
		stack = t1 - 1u;
	} while (t1 != 1u);
	edi = stack_C;
	ebp = saved_eax;
	state = MEM32(edi + 0xC8u);
	object_handle = ebp;
	GameObjectSendSetOrToggleState(object_handle, state);
	ecx = 0u;
	ebx_2 = 0u;
	esi_2 = edi + 0xF4u;
	for (;;)
	{
		if (FLOAT_AT(esi_2) < 0.0001f && FLOAT_AT(esi_2) > -0.0001f && FLOAT_AT(esi_2 + 4u) < 0.0001f && FLOAT_AT(esi_2 + 4u) > -0.0001f && FLOAT_AT(esi_2 + 8u) < 0.0001f && FLOAT_AT(esi_2 + 8u) > -0.0001f)
		{
			f0 = x87_round(FLOAT_AT(esi_2 - 0x10u) - FLOAT_AT(esi_2 - 0x1Cu));
			f1 = x87_round(FLOAT_AT(esi_2 - 8u) - FLOAT_AT(esi_2 - 0x14u));
			MEM32(esi_2 + 4u) = ecx;
			if (!(f1 < f0))
			{
				MEM32(esi_2) = ecx;
				MEM32(esi_2 + 8u) = 0x3F800000u;
			}
			else
			{
				MEM32(esi_2) = 0x3F800000u;
				MEM32(esi_2 + 8u) = ecx;
			}
			x86_call(vcRandomCosmeticUnit_entry, 0x000DA4BBu, 0);
			ecx = g_ecx;
			f0_2 = x87_pop();
			if (f0_2 < 0.5)
				MEMF(esi_2) = (float)-FLOAT_AT(esi_2);
			MEMF(esi_2 + 4u) = (float)-FLOAT_AT(esi_2 + 4u);
			MEMF(esi_2 + 8u) = (float)-FLOAT_AT(esi_2 + 8u);
		}
		flags = ebp;
		eax = edi;
		CiviliansNodeCreateCivilian(eax, ebx_2, flags, &ebp, &esi_2, &edi);
		ebx_2++;
		esi_2 += 0x4Cu;
		if ((int32_t)ebx_2 >= 0x10)
			break;
		ecx = 0u;
	}
	eax = ebp;
	return eax;
}

/* Registers the CiviliansNode type (Node 24), the civilians Male01, Female01, Male02 and Female02: fills
   its GameObjectType and stores it in its family. */
void CiviliansNode_Register(uint32_t family)
{
	GameObjectType_size(CiviliansNodeType_VA) = 0x5A8u;
	GameObjectType_startup(CiviliansNodeType_VA) = 0xD91F0u;
	GameObjectType_shutdown(CiviliansNodeType_VA) = 0xD9300u;
	GameObjectType_state_machine(CiviliansNodeType_VA) = 0xDA1D0u;
	GameObjectType_load(CiviliansNodeType_VA) = 0xDA2F0u;
	GameObjectType_collect(CiviliansNodeType_VA) = 0x385E0u;
	GameObjectType_version(CiviliansNodeType_VA) = 7u;
	GameObjectType_flags(CiviliansNodeType_VA) = 0u;
	GameObjectFamily_types(family)[24] = CiviliansNodeType_VA;
}

/* The RawBlockNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RawBlockNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t message_data)
{
	uint32_t data = 0, eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	ecx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(message);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AFAu)
		{
			data = message_data;
			node_handle = ecx;
			NodeSetOrToggleState(node_handle, data, &ignored_2, &ignored_3, &ignored);
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AFBu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = ecx;
		NodeDestroySubtree(node_handle, &ignored_2, &ignored);
		eax = 1u;
		return eax;
	}
	template = message_data;
	object_handle = ecx;
	GameObjectCopyFromTemplate(object_handle, template);
	edx = saved_object;
	x86_rep_stos32(edx + 0xD0u, 0u, 0x40u);
	Node_flags(edx) |= 0x40000000u;
	eax = 1u;
	return eax;
}

/* Reads an object of the RawBlockNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t RawBlockNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t bytes = 0, eax = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		handle = esi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	bytes = 0x100u;
	to = eax + 0xD0u;
	file = edi;
	x86_call(vcFileReadBytes_entry, 0x000DA700u, 3, file, to, bytes);
	eax = esi_2;
	return eax;
}

/* Collects what an object of the RawBlockNode type refers to that has to be saved (GameObjectCollect). */
uint32_t RawBlockNode_Collect(uint32_t handle, uint32_t changed)
{
	return Node_Collect(handle, changed);
}

/* Registers the RawBlockNode type (Node 23), a Node of 0x1D0 bytes whose Load (RawBlockNode_Load) reads
   0x100 bytes of its file straight into +0xD0 and whose state machine only copies the template, clears
   that block and handles 0x2AFA (state) and 0xFFFA (destroy the subtree): no text, no draw, no level has
   one, nothing makes one; the block is all it holds: fills its GameObjectType and stores it in its
   family. */
void RawBlockNode_Register(uint32_t family)
{
	GameObjectType_version(RawBlockNodeType_VA) = 0u;
	GameObjectType_flags(RawBlockNodeType_VA) = 0u;
	GameObjectType_size(RawBlockNodeType_VA) = 0x1D0u;
	GameObjectType_startup(RawBlockNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(RawBlockNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(RawBlockNodeType_VA) = 0xDA610u;
	GameObjectType_load(RawBlockNodeType_VA) = 0xDA6B0u;
	GameObjectType_collect(RawBlockNodeType_VA) = 0xDA710u;
	GameObjectFamily_types(family)[23] = RawBlockNodeType_VA;
}

/* Formats a name with vcFormat from handle/node and the node's position field at edx+0xD0, creates a
   game object with GameObjectCreate and hands it to PointNodeSetControlPoint and GameObjectMoveTo
   together with that transform field. */
uint32_t NodeCreateChildGameObject(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t node)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, family = 0, ignored = 0, ignored_2 = 0, moved_handle = 0, node_handle = 0, owner = 0, position = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = node;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	edx = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 0x80u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (edx != 0u && EditorModeOn != 0u)
	{
		x86_rep_stos32(g_esp + 8u, 0u, 0x20u);
		ecx = MEM32(edx + 0xD0u);
		edi_2 = edx + 0xD0u;
		MEM32(g_esp + 0x48u) = MEM32(ebp_2 + 8u);
		eax = MEM32(edx + 0xD4u);
		MEM32(g_esp + 0x4Cu) = ecx;
		ecx = MEM32(edx + 0xD8u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ControlPointText_VA;
		MEM32(g_esp + 0x60u) = 0x3F800000u;
		MEM32(g_esp + 0x64u) = 0u;
		MEM32(g_esp + 0x68u) = 0u;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x70u) = 0x3F800000u;
		MEM32(g_esp + 0x74u) = 0u;
		MEM32(g_esp + 0x78u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0u;
		MEM32(g_esp + 0x80u) = 0x3F800000u;
		MEM32(g_esp + 0x58u) = eax;
		MEM32(g_esp + 0x5Cu) = ecx;
		eax = x86_call(vcFormat_entry, 0x000DA835u, 0);
		g_esp = g_esp + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		edx = g_esp + 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		x86_call(crt_strncpy, 0x000DA843u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		eax = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xAu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		node_handle = MEM32(g_esp);
		owner = MEM32(g_esp + 4u);
		PointNodeSetControlPoint(node_handle, owner);
		g_esp = g_esp + 0x24u;
		if (esi_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			moved_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			GameObjectMoveTo(ignored_2, moved_handle, position);
			g_esp = g_esp + 8u;
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return edi_2;
}

/* Sets the node's flags and state (0x40 |= 0x142, 0xC8 = 1, 0x100 = 0, 0x104 = 0xC8), copies the twelve
   floats at 0x7C-0xA8 into 0xD0-0xFC and calls NodeCreateChildGameObject to create the attached object. */
void NodeInit(uint32_t handle, uint32_t ebp, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0, node_2 = 0, object_handle = 0, template = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	Node_flags(node) |= 0x142u;
	Node_state(node) = 1;
	MEM32(saved_entry + 8u) = 0x59010u;
	if (NodeStart_argument(data) != 0xFFFFFFFFu)
	{
		edx = Node_position_BITS(node)[1];
		eax = Node_position_BITS(node)[2];
		OutlineNode_saved_position_BITS(node)[0] = Node_position_BITS(node)[0];
		ecx = Node_rotation_BITS(node)[0];
		OutlineNode_saved_position_BITS(node)[1] = edx;
		edx = Node_rotation_BITS(node)[1];
		OutlineNode_saved_position_BITS(node)[2] = eax;
		eax = Node_rotation_BITS(node)[2];
		OutlineNode_saved_rotation_BITS(node)[0] = ecx;
		ecx = Node_rotation_BITS(node)[3];
		OutlineNode_saved_rotation_BITS(node)[1] = edx;
		edx = Node_rotation_BITS(node)[4];
		OutlineNode_saved_rotation_BITS(node)[2] = eax;
		eax = Node_rotation_BITS(node)[5];
		OutlineNode_saved_rotation_BITS(node)[3] = ecx;
		ecx = Node_rotation_BITS(node)[6];
		OutlineNode_saved_rotation_BITS(node)[4] = edx;
		edx = Node_rotation_BITS(node)[7];
		OutlineNode_saved_rotation_BITS(node)[5] = eax;
		eax = Node_rotation_BITS(node)[8];
		node_2 = node;
		handle_2 = handle;
		OutlineNode_radius(node) = 0xC8;
		OutlineNode_flag(node) = 0;
		OutlineNode_saved_rotation_BITS(node)[6] = ecx;
		OutlineNode_saved_rotation_BITS(node)[7] = edx;
		OutlineNode_saved_rotation_BITS(node)[8] = eax;
		NodeCreateChildGameObject(ebp, node, data, handle_2, node_2);
	}
}

/* Draws the node twice with GameObjectDrawOrientedOutline using the constant 0xFF0000FF and the float at
   edi+0x104 over the position at edi+0xD0. */
void NodeRender(uint32_t ebx, uint32_t esi, uint32_t node)
{
	uint32_t center = 0, color = 0, data = 0, ebp = 0, ignored = 0, ignored_2 = 0, matrix = 0, object_handle = 0, object_handle_2 = 0, radius = 0;

	data = esi;
	object_handle = ebx;
	g_esp = g_esp - 0x18u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0x3F800000u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	GameObjectSendMessageToChildren(object_handle, data, &ignored, &ignored_2);
	matrix = g_esp;
	color = 0xFF0000FFu;
	radius = float_to_bits((float)(double)(int32_t)OutlineNode_radius(node));
	ebp = node + 0xD0u;
	center = ebp;
	object_handle_2 = ebx;
	GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	matrix = g_esp + 0xCu;
	color = 0xFF0000FFu;
	radius = float_to_bits((float)(double)(int32_t)OutlineNode_radius(node));
	center = ebp;
	object_handle_2 = ebx;
	GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* Copies the twelve floats at 0x7C-0xA8 into 0xD0-0xFC, saving the node's transform. */
void NodeTransformSave(uint32_t node)
{
	uint32_t ecx = 0, edx = 0;

	edx = Node_position_BITS(node)[1];
	OutlineNode_saved_position_BITS(node)[0] = Node_position_BITS(node)[0];
	ecx = Node_position_BITS(node)[2];
	OutlineNode_saved_position_BITS(node)[1] = edx;
	edx = Node_rotation_BITS(node)[0];
	OutlineNode_saved_position_BITS(node)[2] = ecx;
	ecx = Node_rotation_BITS(node)[1];
	OutlineNode_saved_rotation_BITS(node)[0] = edx;
	edx = Node_rotation_BITS(node)[2];
	OutlineNode_saved_rotation_BITS(node)[1] = ecx;
	ecx = Node_rotation_BITS(node)[3];
	OutlineNode_saved_rotation_BITS(node)[2] = edx;
	edx = Node_rotation_BITS(node)[4];
	OutlineNode_saved_rotation_BITS(node)[3] = ecx;
	ecx = Node_rotation_BITS(node)[5];
	OutlineNode_saved_rotation_BITS(node)[4] = edx;
	edx = Node_rotation_BITS(node)[6];
	OutlineNode_saved_rotation_BITS(node)[5] = ecx;
	ecx = Node_rotation_BITS(node)[7];
	OutlineNode_saved_rotation_BITS(node)[6] = edx;
	edx = Node_rotation_BITS(node)[8];
	OutlineNode_saved_rotation_BITS(node)[7] = ecx;
	OutlineNode_saved_rotation_BITS(node)[8] = edx;
}

/* Dispatches a node message: 0xFFF9 calls NodeInit, 0x2AF8 calls NodeRender, 0x2AF9 calls
   NodeTransformSave, 0x2AFA calls NodeSetOrToggleState, 0xFFFA calls NodeDestroySubtree, 0xFFFE/0xFFFF
   are no-ops, returning 1 when handled and 0 otherwise. */
uint32_t NodeHandleMessage(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0;

	edx = entry;
	ecx = message;
	ebx = GameObjectEntry_handle(edx);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	ecx = GameObjectMessage_id(ecx);
	if (ecx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (ecx != 0xFFF9u)
	{
		if (ecx == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (ecx == 0x2AF8u)
		{
			esi = data;
			node_2 = object;
			NodeRender(ebx, esi, node_2);
			eax = 1u;
			return eax;
		}
		if (ecx == 0x2AF9u)
		{
			node = object;
			NodeTransformSave(node);
			eax = 1u;
			return eax;
		}
		if (ecx == 0x2AFAu)
		{
			data_3 = data;
			node_handle = ebx;
			NodeSetOrToggleState(node_handle, data_3, &ignored, &ignored_2, &ignored_3);
			eax = 1u;
			return eax;
		}
		if (ecx != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = ebx;
		NodeDestroySubtree(node_handle, &ignored, &ignored_3);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	node_3 = object;
	entry = edx;
	NodeInit(ebx, ebp, node_3, data_2, entry);
	eax = 1u;
	return eax;
}

/* Reads the node's fields with FileReadTriples, vcFileReadU32 and FileReadMatrix, then calls
   NodeCreateChildGameObject to recreate the attached object. */
uint32_t NodeRead(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, node = 0, object_handle = 0, to = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		handle = edi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	count = 1u;
	buffer = esi_2 + 0xD0u;
	file = ebx;
	FileReadTriples(file, buffer, count, &ignored_3, &ignored_2);
	to = esi_2 + 0x100u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DABDFu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0x104u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DABECu, 2, file, to);
	ignored_2 = g_edx;
	buffer = esi_2 + 0xDCu;
	file = ebx;
	FileReadMatrix(file, buffer);
	object_handle = edi_2;
	GameObjectDestroyChildren(object_handle);
	node = esi_2;
	handle = edi_2;
	edi_2 = NodeCreateChildGameObject(ebp, esi_2, edi_2, handle, node);
	eax = edi_2;
	return eax;
}

/* Fills the class descriptor at 0x2218B0 (size 0x108, ids 0x59010, handler NodeHandleMessage, reader
   NodeRead) and stores its address at family+0x68. */
void NodeClassRegister(uint32_t family)
{
	GameObjectType_size(NodeClassType_VA) = 0x108u;
	GameObjectType_startup(NodeClassType_VA) = 0x59010u;
	GameObjectType_shutdown(NodeClassType_VA) = 0x59010u;
	GameObjectType_state_machine(NodeClassType_VA) = 0xDAA90u;
	GameObjectType_load(NodeClassType_VA) = 0xDAB80u;
	GameObjectType_collect(NodeClassType_VA) = 0x385E0u;
	GameObjectType_version(NodeClassType_VA) = 1u;
	GameObjectType_flags(NodeClassType_VA) = 0u;
	GameObjectFamily_types(family)[22] = NodeClassType_VA;
}

/* The CollisionVolumeNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CollisionVolumeNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t clear = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node_handle = 0, object_2 = 0, position = 0, set = 0, type = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	edi = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		if (MEM32(data + 0x7Cu) != 0u)
		{
			CollisionVolumeNode_volume(object) = 0u;
			eax = 1u;
			return eax;
		}
		type = 0x1Au;
		x86_call(vcObjectCreate_entry, 0x000DADB8u, 1, type);
		eax = g_eax;
		ignored = g_edx;
		clear = 0u;
		set = 0x10u;
		handle = eax;
		MEM32(saved_object + 0xD0u) = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000DADCCu, 3, handle, set, clear);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFF9u)
	{
		esi = object;
		eax = data;
		GameObjectSceneObjectSetBoundsAndUser(eax, esi, edi);
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFFEu)
	{
		handle = CollisionVolumeNode_volume(object);
		x86_call(vcObjectRelease_entry, 0x000DAE2Au, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		eax = 1u;
		return eax;
	}
	if (eax == 0x2AF8u)
	{
		object_2 = object;
		GameObjectDrawBoundsLines(object_2);
		eax = 1u;
		return eax;
	}
	if (eax != 0x2AF9u)
	{
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = edi;
		NodeDestroySubtree(node_handle, &ignored_2, &ignored);
		eax = 1u;
		return eax;
	}
	eax = object;
	position = eax + 0x7Cu;
	matrix = eax + 0x88u;
	handle = CollisionVolumeNode_volume(eax);
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	return eax;
}

/* Reads an object of the CollisionVolumeNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CollisionVolumeNode_Load(uint32_t ebp, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t clear = 0, eax = 0, ebp_2 = 0, ebx = 0, edi_2 = 0, esi = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, set = 0, to = 0, user = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;

	saved_version = version;
	ebx = file;
	esi = version;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x000DAEFBu, 1, file);
	MEM32(edi_2 + 0xD0u) = eax;
	if (eax != 0u)
	{
		clear = 0x10u;
		set = 0u;
		handle = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000DAF12u, 3, handle, set, clear);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if ((int32_t)esi < 1)
		{
			MEM32(edi_2 + 0xD4u) = 8u;
			user = ebp_2;
			handle = MEM32(edi_2 + 0xD0u);
			x86_call(vcSceneObjectSetUser_entry, 0x000DAF72u, 2, handle, user);
			groups = MEM32(edi_2 + 0xD4u);
			handle = MEM32(edi_2 + 0xD0u);
			vcSceneObjectSetCollisionGroups(handle, groups);
			eax = ebp_2;
			return eax;
		}
		esi = edi_2 + 0xD4u;
		to = esi;
		file = ebx;
		x86_call(vcFileReadU32_entry, 0x000DAF27u, 2, file, to);
		ignored_2 = g_edx;
		if (MEM32(esi) == 0u)
			MEM32(esi) = 8u;
		if ((int32_t)saved_version < 3)
		{
			eax = MEM32(esi);
			if (((eax >> 8) & 8u) != 0u)
				MEM32(esi) = eax | 0x400u;
			t1 = MEM32(esi) & 0x7FFu;
			MEM32(esi) = t1;
			if (t1 == 0u)
				MEM32(esi) = 0x400u;
		}
	}
	user = ebp_2;
	handle = MEM32(edi_2 + 0xD0u);
	x86_call(vcSceneObjectSetUser_entry, 0x000DAF72u, 2, handle, user);
	groups = MEM32(edi_2 + 0xD4u);
	handle = MEM32(edi_2 + 0xD0u);
	vcSceneObjectSetCollisionGroups(handle, groups);
	eax = ebp_2;
	return eax;
}

/* Registers the CollisionVolumeNode type (Node 21), the levels' "collsion volume", 521 of them, and
   "ceiling": fills its GameObjectType and stores it in its family. */
void CollisionVolumeNode_Register(uint32_t family)
{
	GameObjectType_size(CollisionVolumeNodeType_VA) = 0xD8u;
	GameObjectType_startup(CollisionVolumeNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(CollisionVolumeNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(CollisionVolumeNodeType_VA) = 0xDAD80u;
	GameObjectType_load(CollisionVolumeNodeType_VA) = 0xDAEB0u;
	GameObjectType_collect(CollisionVolumeNodeType_VA) = 0x385E0u;
	GameObjectType_version(CollisionVolumeNodeType_VA) = 5u;
	GameObjectType_flags(CollisionVolumeNodeType_VA) = 0u;
	GameObjectFamily_types(family)[21] = CollisionVolumeNodeType_VA;
}

/* Sets the object's size fields to 50 (0xEC/0xF0/0xF4), the corner bounds to -25..25 (0xD0..0xE4) and
   300 at 0xE8, sets bits in 0x40, and creates the two child text objects labelled from Point1WidthText
   and Point2BreadthText with GameObjectCreate, storing them at 0xFC and 0x100. */
void BoxVolumeNodeStart(uint32_t data, uint32_t handle, uint32_t ebp, uint32_t node, uint32_t edi)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, family = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, owner = 0, start_data = 0, start_data_size = 0, template = 0, type = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x84u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = data;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = handle;
	object_handle = MEM32(g_esp);
	template = MEM32(g_esp + 4u);
	GameObjectCopyFromTemplate(object_handle, template);
	MEM32(node + 0xECu) = 0x32u;
	MEM32(node + 0xF0u) = 0x32u;
	MEM32(node + 0xF4u) = 0x32u;
	BoxVolumeNode_corner_min_BITS(node)[0] = 0xC1C80000u;
	BoxVolumeNode_corner_min_BITS(node)[1] = 0xC1C80000u;
	BoxVolumeNode_corner_min_BITS(node)[2] = 0xC1C80000u;
	BoxVolumeNode_corner_max_BITS(node)[0] = 0x41C80000u;
	BoxVolumeNode_corner_max_BITS(node)[1] = 0x41C80000u;
	BoxVolumeNode_corner_max_BITS(node)[2] = 0x41C80000u;
	MEM32(node + 0x108u) = 0u;
	MEM32(node + 0xE8u) = 0x12Cu;
	MEM32(node + 0x104u) = 0u;
	edx = Node_flags(node) | 0x1004002u;
	g_esp = g_esp + 8u;
	x86_rep_stos32(g_esp + 8u, 0u, 0x20u);
	ecx = BoxVolumeNode_corner_min_BITS(node)[0];
	Node_flags(node) = edx;
	edx = BoxVolumeNode_corner_min_BITS(node)[1];
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(g_esp + 0x60u) = 0u;
	MEM32(g_esp + 0x64u) = 0u;
	MEM32(g_esp + 0x6Cu) = 0u;
	MEM32(g_esp + 0x70u) = 0u;
	MEM32(g_esp + 0x74u) = 0u;
	eax = BoxVolumeNode_corner_min_BITS(node)[2];
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = Point1WidthText_VA;
	MEM32(g_esp + 0x50u) = handle;
	MEM32(g_esp + 0x60u) = 0x3F800000u;
	MEM32(g_esp + 0x70u) = 0x3F800000u;
	MEM32(g_esp + 0x80u) = 0x3F800000u;
	MEM32(g_esp + 0x54u) = ecx;
	MEM32(g_esp + 0x58u) = edx;
	MEM32(g_esp + 0x5Cu) = eax;
	eax = x86_call(vcFormat_entry, 0x000DB0DCu, 0);
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ecx = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	x86_call(crt_strncpy, 0x000DB0EAu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x80u;
	edx = g_esp + 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xAu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBu;
	family = MEM32(g_esp);
	type = MEM32(g_esp + 4u);
	start_data = MEM32(g_esp + 8u);
	start_data_size = MEM32(g_esp + 0xCu);
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored_2, &ignored);
	edi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	node_handle = MEM32(g_esp);
	owner = MEM32(g_esp + 4u);
	PointNodeSetBoxCorner(node_handle, owner);
	eax = BoxVolumeNode_corner_max_BITS(node)[0];
	ecx = BoxVolumeNode_corner_max_BITS(node)[1];
	edx = BoxVolumeNode_corner_max_BITS(node)[2];
	g_esp = g_esp + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = Point2BreadthText_VA;
	BoxVolumeNode_min_point(node) = edi_2;
	MEM32(g_esp + 0x54u) = eax;
	MEM32(g_esp + 0x58u) = ecx;
	MEM32(g_esp + 0x5Cu) = edx;
	eax = x86_call(vcFormat_entry, 0x000DB13Au, 0);
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	eax = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(crt_strncpy, 0x000DB148u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x80u;
	ecx = g_esp + 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xAu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBu;
	family = MEM32(g_esp);
	type = MEM32(g_esp + 4u);
	start_data = MEM32(g_esp + 8u);
	start_data_size = MEM32(g_esp + 0xCu);
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored_2, &ignored);
	edi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	node_handle = MEM32(g_esp);
	owner = MEM32(g_esp + 4u);
	PointNodeSetBoxCorner(node_handle, owner);
	BoxVolumeNode_max_point(node) = edi_2;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
}

/* From the size triple at +0x1C/+0x20/+0x24, halves each value and writes the negated half extents at
   +0/+4/+8 and the positive half extents at +0xC/+0x10/+0x14, forming the box corners. */
void BoundsSetFromSize(uint32_t bounds)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_edi = 0, saved_eax = 0, saved_esi = 0, stack = 0;
	double f0 = 0;

	stack = bounds;
	ecx = stack;
	if (ecx != 0u)
	{
		eax = MEM32(ecx + 0x1Cu);
		esi = eax - ((int32_t)eax >> 31);
		eax = MEM32(ecx + 0x20u);
		edi = eax - ((int32_t)eax >> 31);
		eax = MEM32(ecx + 0x24u);
		esi = (int32_t)esi >> 1;
		saved_esi = esi;
		eax = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
		stack = 0u - esi;
		saved_eax = eax;
		f0 = (double)(int32_t)stack;
		edi = (int32_t)edi >> 1;
		stack = 0u - eax;
		saved_edi = edi;
		MEMF(ecx) = (float)f0;
		f0 = (double)(int32_t)stack;
		stack = 0u - edi;
		MEMF(ecx + 4u) = (float)f0;
		MEMF(ecx + 8u) = (float)(double)(int32_t)stack;
		MEMF(ecx + 0xCu) = (float)(double)(int32_t)saved_esi;
		MEMF(ecx + 0x10u) = (float)(double)(int32_t)saved_eax;
		MEMF(ecx + 0x14u) = (float)(double)(int32_t)saved_edi;
	}
}

/* Moves the box's two corner points to its corners and draws them and the box, as red lines
   (IndexedLineListDrawTransformed). */
void BoxVolumeNodeDraw(uint32_t node, uint32_t data, uint32_t node_handle)
{
	uint32_t data_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_box = 0, line_color = 0, moved_handle = 0, object_handle = 0, object_handle_2 = 0, position = 0, rotation = 0, translation = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, stack_1C = 0, saved_node_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	saved_node_handle = node_handle;
	esi = node;
	eax = MEM32(esi + 0x108u);
	if (eax != 0u)
	{
		data_2 = data;
		object_handle = eax;
		GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	}
	ebp = esi + 0x7Cu;
	stack_18 = esi + 0xDCu;
	stack = ebp;
	stack_1C = g_esp;
	ebx = stack;
	ecx = stack_18;
	eax = stack_1C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	position = g_esp;
	moved_handle = BoxVolumeNode_max_point(esi);
	GameObjectMoveTo(0u, moved_handle, position);
	object_handle_2 = BoxVolumeNode_max_point(esi);
	GameObjectSendRecursiveMessageResult(object_handle_2);
	eax = esi + 0xD0u;
	saved_eax = eax;
	stack_18 = eax;
	stack_1C = ebp;
	stack = g_esp;
	ebx = stack_1C;
	ecx = stack_18;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	position = g_esp;
	moved_handle = BoxVolumeNode_min_point(esi);
	GameObjectMoveTo(ignored_3, moved_handle, position);
	object_handle_2 = BoxVolumeNode_min_point(esi);
	GameObjectSendRecursiveMessageResult(object_handle_2);
	data_2 = data;
	object_handle = saved_node_handle;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	data_2 = data;
	object_handle = BoxVolumeNode_max_point(esi);
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	data_2 = data;
	object_handle = BoxVolumeNode_min_point(esi);
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	translation = ebp;
	rotation = esi + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = saved_eax;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0xCu;
}

/* The BoxVolumeNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BoxVolumeNode_StateMachine(uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ebx = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	ebx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFF9u)
	{
		node_2 = object;
		data_2 = data;
		BoxVolumeNodeStart(data_2, ebx, ebp, node_2, edi);
		eax = 1u;
		return eax;
	}
	if (eax == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0x2AF8u)
	{
		if (eax == 0x2AF9u)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle_2 = ebx;
		NodeDestroySubtree(node_handle_2, &ignored, &ignored_2);
		eax = saved_object;
		BoxVolumeNode_max_point(eax) = 0u;
		BoxVolumeNode_min_point(eax) = 0u;
		eax = 1u;
		return eax;
	}
	node = object;
	data_3 = data;
	node_handle = ebx;
	BoxVolumeNodeDraw(node, data_3, node_handle);
	eax = 1u;
	return eax;
}

/* Registers the BoxVolumeNode type (Node 20), a box in its own frame, 50 a side at first, with a
   PointNode at two of its corners, "Point1 - Width" and "Point2 - Breadth", which resize it when moved;
   drawn as red lines. No level places one and nothing makes one: fills its GameObjectType and stores it
   in its family. */
void BoxVolumeNode_Register(uint32_t family)
{
	GameObjectType_load(BoxVolumeNodeType_VA) = 0u;
	GameObjectType_flags(BoxVolumeNodeType_VA) = 0u;
	GameObjectType_size(BoxVolumeNodeType_VA) = 0x10Cu;
	GameObjectType_startup(BoxVolumeNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(BoxVolumeNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(BoxVolumeNodeType_VA) = 0xDB330u;
	GameObjectType_collect(BoxVolumeNodeType_VA) = 0x385E0u;
	GameObjectType_version(BoxVolumeNodeType_VA) = 1u;
	GameObjectFamily_types(family)[20] = BoxVolumeNodeType_VA;
}

/* A corner point of a box moved: with the box's +0x104 set the box takes a new size from where the point
   is (its width from point 0, its breadth from point 1) and is centred again (BoundsSetFromSize); else
   the box itself moves so that its corner is at the point. */
void BoxVolumeNodeCornerMoved(uint32_t box_handle, uint32_t point_handle, uint32_t corner)
{
	uint32_t a = 0, b = 0, bounds = 0, eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, out = 0;
	uint32_t saved_corner = 0, saved_point_handle = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	saved_point_handle = point_handle;
	saved_corner = corner;
	eax = box_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_point_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u || esi == 0u)
		return;
	t1 = MEM32(esi + 0x104u);
	ecx = saved_corner;
	if (t1 == 0u)
	{
		eax += 0x7Cu;
		if (ecx == 0u)
		{
			b = esi + 0x7Cu;
			a = esi + 0xD0u;
			out = eax;
			VectorAdd(out, a, b);
			return;
		}
		b = esi + 0x7Cu;
		a = esi + 0xDCu;
		out = eax;
		VectorAdd(out, a, b);
		return;
	}
	if (ecx != 0u)
		MEMF(esi + 0xE4u) = (float)x87_round((double)Node_position(eax)[2] - FLOAT_AT(esi + 0x84u));
	else
		MEMF(esi + 0xD0u) = (float)x87_round((double)Node_position(eax)[0] - FLOAT_AT(esi + 0x7Cu));
	f0 = x87_round(FLOAT_AT(esi + 0xE0u) - FLOAT_AT(esi + 0xD4u));
	MEM32(esi + 0xECu) = x87_ftol(x87_round(FLOAT_AT(esi + 0xDCu) - FLOAT_AT(esi + 0xD0u)));
	eax = x87_ftol(f0);
	f0 = x87_round(FLOAT_AT(esi + 0xE4u) - FLOAT_AT(esi + 0xD8u));
	MEM32(esi + 0xF4u) = eax;
	bounds = esi + 0xD0u;
	MEM32(esi + 0xF0u) = x87_ftol(f0);
	BoundsSetFromSize(bounds);
}

/* Reads an object of the SoundNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SoundNode_Load(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, edi_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, max_range = 0, min_range = 0, object_handle = 0, sound = 0, state = 0, to = 0;

	esi = file;
	load_file = esi;
	g_esp = g_esp - 8u;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (ebp_2 != GameObjectLastHandle)
	{
		handle = ebp_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	ebx_2 = edi_2 + 0xD4u;
	to = ebx_2;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x000DB5B7u, 2, file, to);
	ignored_2 = g_edx;
	to = edi_2 + 0xD8u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x000DB5C4u, 2, file, to);
	ignored_2 = g_edx;
	to = g_esp + 4u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x000DB5CFu, 2, file, to);
	ignored_2 = g_edx;
	to = g_esp;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x000DB5DAu, 2, file, to);
	ignored_2 = g_edx;
	file = esi;
	eax = x86_call(vcObjectLoad_entry, 0x000DB5E0u, 1, file);
	MEM32(edi_2 + 0xD0u) = eax;
	max_range = MEM32(g_esp);
	min_range = MEM32(g_esp + 4u);
	sound = eax;
	SoundObjectSetRange(sound, min_range, max_range);
	if (MEM32(ebx_2) != 0u)
	{
		state = MEM32(edi_2 + 0xC8u);
		object_handle = ebp_2;
		GameObjectSendSetOrToggleState(object_handle, state);
	}
	eax = ebp_2;
	g_esp = g_esp + 8u;
	return eax;
}

/* Draws the outline of a SoundNode (two colours, GameObjectDrawOrientedOutline) when its flag is set and
   its sound has a range (SoundObjectGetRange). */
void SoundNodeDrawRangeOutline(uint32_t node, uint32_t data, uint32_t node_handle)
{
	uint32_t center = 0, color = 0, data_2 = 0, eax = 0, ebp = 0, edi = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, matrix = 0, max_range = 0, min_range = 0, object_handle = 0, object_handle_2 = 0, radius = 0, rotation = 0, sound = 0, translation = 0;

	ebp = node_handle;
	data_2 = data;
	object_handle = ebp;
	g_esp = g_esp - 0x2Cu;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	edi = node + 0x7Cu;
	translation = edi;
	rotation = node + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = g_esp + 0x14u;
	MEM32(g_esp + 0x14u) = 0xC0400000u;
	MEM32(g_esp + 0x18u) = 0xC0400000u;
	MEM32(g_esp + 0x1Cu) = 0xC0400000u;
	MEM32(g_esp + 0x20u) = 0x40400000u;
	MEM32(g_esp + 0x24u) = 0x40400000u;
	MEM32(g_esp + 0x28u) = 0x40400000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	eax = SoundNode_sound(node);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return;
	}
	if (eax != vcObjectCacheHandle)
	{
		if ((eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	if ((MEM8(eax + 4u) & 1u) == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return;
	}
	max_range = g_esp + 4u;
	min_range = g_esp;
	sound = SoundNode_sound(node);
	SoundObjectGetRange(sound, min_range, max_range);
	if (FLOAT_AT(g_esp) > 0.0f)
	{
		matrix = g_esp + 8u;
		color = 0xFFFF0000u;
		radius = MEM32(g_esp);
		center = edi;
		object_handle_2 = ebp;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0x3F800000u;
		MEM32(g_esp + 0x10u) = 0u;
		GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
		matrix = g_esp + 8u;
		color = 0xFFFF0000u;
		radius = MEM32(g_esp);
		center = edi;
		object_handle_2 = ebp;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0x3F800000u;
		GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	}
	matrix = g_esp + 8u;
	color = 0xFF0000FFu;
	radius = MEM32(g_esp + 4u);
	center = edi;
	object_handle_2 = ebp;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0u;
	GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	matrix = g_esp + 8u;
	color = 0xFF0000FFu;
	radius = MEM32(g_esp + 4u);
	center = edi;
	object_handle_2 = ebp;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
	g_esp = g_esp + 0x2Cu;
}

/* Switches on esi+0xC8 (1 or 2) plus the cached vcObject's flag bit and esi+0xD4 to call
   SoundSlotPlayBuffer, SoundSlotPlayVoice, ObjectStopSoundChannelBuffer, vcSoundPlayAtPoint,
   vcSoundPlayAtPointHeld or ObjectRemoveFromQuadtree on the object at esi+0xD0. */
void SoundNodeApplyState(uint32_t data, uint32_t handle, uint32_t edx, uint32_t node)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, object_handle = 0, position = 0, sound_handle = 0;
	uint32_t stack = 0;
	uint8_t t2 = 0;
	uint32_t t1 = 0;

	data_2 = data;
	node_handle = handle;
	NodeSetOrToggleState(node_handle, data_2, &ignored, &ignored_2, &edx);
	eax = SoundNode_sound(node);
	if (eax == 0u)
		return;
	if (eax != vcObjectCacheHandle)
	{
		if ((eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	t1 = Node_state(node);
	ecx = t1 - 1u;
	if (t1 == 1u)
	{
		t2 = MEM8(eax + 4u) & 1u;
		eax = SoundNode_playing(node);
		if (t2 == 0u)
		{
			if (eax != 0u)
			{
				sound_handle = SoundNode_sound(node);
				SoundSlotPlayVoice(sound_handle);
				return;
			}
			stack = SoundNode_sound(node);
			sound_handle = stack;
			SoundSlotPlayBuffer(sound_handle);
			return;
		}
		if (eax == 0u)
		{
			position = node + 0x7Cu;
			sound_handle = SoundNode_sound(node);
			vcSoundPlayAtPoint(sound_handle, position);
			return;
		}
		position = node + 0x7Cu;
		sound_handle = SoundNode_sound(node);
		vcSoundPlayAtPointHeld(sound_handle, position);
		return;
	}
	if (ecx != 1u)
		return;
	if ((MEM8(eax + 4u) & 1u) == 0u)
	{
		object_handle = SoundNode_sound(node);
		ObjectStopSoundChannelBuffer(edx, object_handle);
		return;
	}
	object = SoundNode_sound(node);
	ObjectRemoveFromQuadtree(object);
}

/* The SoundNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SoundNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, object_2 = 0, object_handle = 0, position = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	ecx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFF9u)
	{
		esi = data;
		template = esi;
		object_handle = ecx;
		GameObjectCopyFromTemplate(object_handle, template);
		eax = MEM32(esi + 0x74u);
		esi = saved_object;
		if ((int32_t)eax > 0)
		{
			handle = eax;
			x86_call(vcObjectAddRef_entry, 0x000DB9B2u, 1, handle);
			eax = g_eax;
			ignored_2 = g_ecx;
			ignored = g_edx;
			SoundNode_sound(esi) = eax;
		}
		Node_flags(esi) |= 0x40u;
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0x2AF8u)
	{
		if (edx != 0x2AF9u)
		{
			if (edx == 0x2AFAu)
			{
				data_2 = data;
				node = object;
				SoundNodeApplyState(data_2, ecx, edx, node);
				eax = 1u;
				return eax;
			}
			if (edx == 0x2AFBu)
			{
				MEM32(data) = SoundNode_sound(object);
				eax = 1u;
				return eax;
			}
			if (edx != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			edx = time;
			object_2 = object;
			eax = ecx;
			GameObjectReleaseSceneObject(eax, edx, object_2);
			eax = 1u;
			return eax;
		}
		eax = object;
		position = eax + 0x7Cu;
		object_handle = SoundNode_sound(eax);
		ObjectSetPosition(object_handle, position);
		eax = 1u;
		return eax;
	}
	node_2 = object;
	node_handle = ecx;
	data_3 = data;
	SoundNodeDrawRangeOutline(node_2, data_3, node_handle);
	eax = 1u;
	return eax;
}

/* Registers the SoundNode type (Node 19), a sound placed in a level: jetloop_m.wav, jetignite.wav,
   heavy_missile_launch_m.wav: fills its GameObjectType and stores it in its family. */
void SoundNode_Register(uint32_t family)
{
	GameObjectType_version(SoundNodeType_VA) = 0u;
	GameObjectType_flags(SoundNodeType_VA) = 0u;
	GameObjectType_size(SoundNodeType_VA) = 0xDCu;
	GameObjectType_startup(SoundNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(SoundNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(SoundNodeType_VA) = 0xDB960u;
	GameObjectType_load(SoundNodeType_VA) = 0xDB560u;
	GameObjectType_collect(SoundNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[19] = SoundNodeType_VA;
}

/* Attaches the vcObject returned by GameObjectCopyFromTemplate to esi+0xD0 through vcObjectAddRef, then
   calls vcParticleSystemRestart and vcSceneObjectChangeFlags and sets flags 0x142 and esi+0xC8 = 1. */
void EffectNodeInitialize(uint32_t handle, uint32_t ebx, uint32_t ebp, uint32_t node, uint32_t data)
{
	uint32_t clear = 0, eax = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, template = 0;

	template = data;
	object_handle = handle;
	edx = GameObjectCopyFromTemplate(object_handle, template);
	eax = NodeStart_argument(data);
	if ((int32_t)eax > 0)
	{
		handle_2 = eax;
		g_edx = edx;
		x86_call(vcObjectAddRef_entry, 0x000DBB17u, 1, handle_2);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		handle_2 = eax;
		EffectNode_effect(node) = eax;
		vcParticleSystemRestart(edx, ebx, ebp, handle_2);
		clear = 4u;
		set = 0u;
		handle_2 = EffectNode_effect(node);
		x86_call(vcSceneObjectChangeFlags_entry, 0x000DBB33u, 3, handle_2, set, clear);
		ignored_2 = g_eax;
		ignored = g_ecx;
		ignored_3 = g_edx;
	}
	eax = Node_flags(node) | 0x142u;
	Node_state(node) = 1;
	Node_flags(node) = eax;
}

/* Resolves the vcObject handle at esi+0xD0, calls NodeSetOrToggleState, then for state 1 at esi+0xC8
   sets the object's element count from the object's +0x178 and unpauses it with ObjectSetPaused, and for
   state 2 pauses it and sets the same element count. */
void EffectNodeApplyState(uint32_t node, uint32_t handle, uint32_t data)
{
	uint32_t count = 0, data_2 = 0, eax = 0, edi = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, paused = 0;
	uint32_t t1 = 0;

	eax = EffectNode_effect(node);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	eax = handle;
	data_2 = data;
	node_handle = eax;
	NodeSetOrToggleState(node_handle, data_2, &ignored, &ignored_2, &ignored_3);
	t1 = Node_state(node);
	eax = t1 - 1u;
	if (t1 == 1u)
	{
		edx = EffectNode_effect(node);
		count = MEM32(edi + 0x178u);
		handle_2 = edx;
		EffectObjectSetElementCount(edx, handle_2, count);
		paused = 0u;
		handle_2 = EffectNode_effect(node);
		ObjectSetPaused(handle_2, paused);
		return;
	}
	if (eax != 1u)
		return;
	paused = 1u;
	handle_2 = EffectNode_effect(node);
	ObjectSetPaused(handle_2, paused);
	edx = MEM32(edi + 0x178u);
	count = edx;
	handle_2 = EffectNode_effect(node);
	EffectObjectSetElementCount(edx, handle_2, count);
}

/* The EffectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EffectNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, edi = 0, edx = 0, handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, node_handle = 0, node_handle_2 = 0, object_2 = 0, position = 0, source = 0, source_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	eax = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFF9u)
	{
		data_2 = data;
		node = object;
		EffectNodeInitialize(eax, ebx, ebp, node, data_2);
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0x2AF8u)
	{
		if (edx != 0x2AF9u)
		{
			if (edx != 0x2AFAu)
			{
				if (edx == 0x2AFBu)
				{
					MEM32(data) = EffectNode_effect(object);
					eax = 1u;
					return eax;
				}
				if (edx != 0x2AFCu)
				{
					if (edx == 0xF006u)
					{
						MEM32(data) = EffectNode_effect(object);
						eax = 1u;
						return eax;
					}
					if (edx != 0xFFFAu)
					{
						eax = 0u;
						return eax;
					}
					node_handle_2 = eax;
					NodeDestroySubtree(node_handle_2, &ignored, &ignored_2);
					handle_2 = MEM32(saved_object + 0xD0u);
					x86_call(vcObjectRelease_entry, 0x000DBF32u, 1, handle_2);
					ignored = g_eax;
					ignored_3 = g_ecx;
					ignored_2 = g_edx;
					eax = 1u;
					return eax;
				}
				edi = data;
				source_handle = eax;
				source = saved_object;
				GameObjectCloneSceneObject(source, ebx, edi, source_handle);
				eax = 1u;
				return eax;
			}
			data_3 = data;
			handle = eax;
			node = saved_object;
			EffectNodeApplyState(node, handle, data_3);
			eax = 1u;
			return eax;
		}
		eax = object;
		position = eax + 0x7Cu;
		matrix = eax + 0x88u;
		handle_2 = EffectNode_effect(eax);
		SceneObjectSetTransform(handle_2, matrix, position);
		eax = 1u;
		return eax;
	}
	edi = data;
	node_handle = eax;
	object_2 = saved_object;
	GameObjectUpdateBounds(object_2, edi, node_handle);
	eax = 1u;
	return eax;
}

/* Reads an object of the EffectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EffectNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t clear = 0, count = 0, eax = 0, ebx_2 = 0, edi = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file = 0, set = 0;

	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebx_2 = eax;
	if (ebx_2 == 0u)
		return eax;
	if (ebx_2 != GameObjectLastHandle)
	{
		handle = ebx_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	file = edi;
	eax = x86_call(vcObjectLoad_entry, 0x000DBF99u, 1, file);
	MEM32(esi_2 + 0xD0u) = eax;
	if (eax != 0u)
	{
		vcObjectCacheResolve(&eax, &ignored_2);
		edi = eax;
		if (edi != 0u)
		{
			clear = 4u;
			set = 0u;
			handle = MEM32(esi_2 + 0xD0u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x000DBFC1u, 3, handle, set, clear);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			handle = MEM32(esi_2 + 0xD0u);
			vcParticleSystemStartEmitting(handle, &ignored_2, &ebx_2, &ebp);
			edx = MEM32(edi + 0x178u);
			count = edx;
			handle = MEM32(esi_2 + 0xD0u);
			EffectObjectSetElementCount(edx, handle, count);
		}
	}
	eax = ebx_2;
	return eax;
}

/* Registers the EffectNode type (Node 12), an effect placed in a level: smoldering smoke, blast mark
   smolder, crater smoke, fx_fire: fills its GameObjectType and stores it in its family. */
void EffectNode_Register(uint32_t family)
{
	GameObjectType_version(EffectNodeType_VA) = 0u;
	GameObjectType_flags(EffectNodeType_VA) = 0u;
	GameObjectType_size(EffectNodeType_VA) = 0xD4u;
	GameObjectType_startup(EffectNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(EffectNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(EffectNodeType_VA) = 0xDBDD0u;
	GameObjectType_load(EffectNodeType_VA) = 0xDBF50u;
	GameObjectType_collect(EffectNodeType_VA) = 0x2DFE0u;
	GameObjectFamily_types(family)[12] = EffectNodeType_VA;
}

/* Reads an object of the PointNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PointNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		handle = edi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	to = esi_2 + 0xD0u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DC0A0u, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xD4u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DC0ADu, 2, file, to);
	ignored_2 = g_edx;
	to = esi_2 + 0xD8u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DC0BAu, 2, file, to);
	ignored_2 = g_edx;
	eax = edi_2;
	return eax;
}

/* Marks a PointNode as one of a spawn group's points: its kind (+0xD0) becomes 3 and +0xD4 the point's
   index in the group. SpawnGroupNodeCreatePoints calls it for each PointNode it makes, as
   PointNodeSetBoxCorner (kind 4) and PointNodeSetControlPoint (kind 5) do for theirs. */
void PointNodeSetSpawnGroupPoint(uint32_t object_handle, uint32_t point_index)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_point_index = 0;

	saved_point_index = point_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		PointNode_target_index(eax) = saved_point_index;
		PointNode_kind(eax) = 3;
		return;
	}
	eax = GameObjectLastObject;
	PointNode_target_index(eax) = point_index;
	PointNode_kind(eax) = 3;
}

/* Resolves node_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores owner at +0xD4 and sets the kind at +0xD0 to 4. */
void PointNodeSetBoxCorner(uint32_t node_handle, uint32_t owner)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_owner = 0;

	saved_owner = owner;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		PointNode_target_index(eax) = saved_owner;
		PointNode_kind(eax) = 4;
		return;
	}
	eax = GameObjectLastObject;
	PointNode_target_index(eax) = owner;
	PointNode_kind(eax) = 4;
}

/* Resolves node_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores owner at +0xD4 and sets the kind at +0xD0 to 5. */
void PointNodeSetControlPoint(uint32_t node_handle, uint32_t owner)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_owner = 0;

	saved_owner = owner;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		PointNode_target_index(eax) = saved_owner;
		PointNode_kind(eax) = 5;
		return;
	}
	eax = GameObjectLastObject;
	PointNode_target_index(eax) = owner;
	PointNode_kind(eax) = 5;
}

/* The PointNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PointNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_2 = 0, object_handle = 0, sender = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	ecx = GameObjectMessage_sender(eax);
	esi = entry;
	edx = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AF8u)
		{
			if (eax == 0x2AFAu)
			{
				data_2 = data;
				node_handle = edx;
				NodeSetOrToggleState(node_handle, data_2, &ignored_2, &ignored_3, &ignored);
				eax = 1u;
				return eax;
			}
			if (eax == 0x2AF9u)
			{
				object_2 = object;
				eax = edx;
				GameObjectDispatchStateTargetAction(eax, object_2);
				eax = 1u;
				return eax;
			}
			if (eax != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			node_handle = edx;
			NodeDestroySubtree(node_handle, &ignored_2, &ignored);
			eax = 1u;
			return eax;
		}
		edi = data;
		eax = object;
		sender = ecx;
		ecx = edx;
		GameObjectDrawDebugOverlay(eax, ecx, edi, sender);
		eax = 1u;
		return eax;
	}
	template = data;
	object_handle = edx;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = saved_object;
	edx = Node_flags(eax) | 0x20020000u;
	PointNode_kind(eax) = -1;
	Node_flags(eax) = edx;
	GameObjectEntry_timer(esi) = -1;
	eax = 1u;
	return eax;
}

/* Registers the PointNode type (Node 10), the levels' "multiplayer spawn point" and "control point"; a
   spline, a path and the civilians make them for their points: fills its GameObjectType and stores it in
   its family. */
void PointNode_Register(uint32_t family)
{
	GameObjectType_version(PointNodeType_VA) = 0u;
	GameObjectType_flags(PointNodeType_VA) = 0u;
	GameObjectType_size(PointNodeType_VA) = 0xDCu;
	GameObjectType_startup(PointNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(PointNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(PointNodeType_VA) = 0xDCD40u;
	GameObjectType_load(PointNodeType_VA) = 0xDC050u;
	GameObjectType_collect(PointNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[10] = PointNodeType_VA;
}

/* Sends the message to the node's children (GameObjectSendMessageToChildren), reads the scene object's
   bounds with vcSceneObjectGetBounds and draws them transformed as lines
   (IndexedLineListDrawTransformed): the node's outline. */
void SceneObjectNodeDrawBounds(uint32_t eax, uint32_t node, uint32_t data)
{
	uint32_t corners = 0, data_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, object_handle = 0, rotation = 0, translation = 0;

	data_2 = data;
	object_handle = eax;
	esi = node;
	g_esp = g_esp - 0x18u;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	corners = g_esp;
	handle = SceneObjectNode_scene_object(esi);
	x86_call(vcSceneObjectGetBounds_entry, 0x000DCEBFu, 2, handle, corners);
	translation = esi + 0x7Cu;
	rotation = esi + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* The SceneObjectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SceneObjectNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, node = 0, node_handle = 0, object_handle = 0, position = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	eax = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFF9u)
	{
		esi = data;
		template = esi;
		object_handle = eax;
		GameObjectCopyFromTemplate(object_handle, template);
		eax = MEM32(esi + 0x74u);
		esi = saved_object;
		if ((int32_t)eax > 0)
		{
			handle = eax;
			x86_call(vcObjectAddRef_entry, 0x000DCF42u, 1, handle);
			eax = g_eax;
			ignored_2 = g_ecx;
			ignored = g_edx;
			SceneObjectNode_scene_object(esi) = eax;
		}
		Node_flags(esi) |= 0x20000142u;
		eax = 1u;
		return eax;
	}
	if (edx == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (edx == 0x2AF8u)
	{
		data_3 = data;
		node = object;
		SceneObjectNodeDrawBounds(eax, node, data_3);
		eax = 1u;
		return eax;
	}
	if (edx != 0x2AF9u)
	{
		if (edx == 0x2AFAu)
		{
			data_2 = data;
			node_handle = eax;
			NodeSetOrToggleState(node_handle, data_2, &ignored_3, &ignored_2, &ignored);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AFBu || edx == 0xF006u)
		{
			MEM32(data) = SceneObjectNode_scene_object(object);
			eax = 1u;
			return eax;
		}
		if (edx != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = eax;
		NodeDestroySubtree(node_handle, &ignored_3, &ignored);
		handle = MEM32(saved_object + 0xD0u);
		x86_call(vcObjectRelease_entry, 0x000DD01Eu, 1, handle);
		ignored_3 = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		eax = 1u;
		return eax;
	}
	eax = object;
	position = eax + 0x7Cu;
	matrix = eax + 0x88u;
	handle = SceneObjectNode_scene_object(eax);
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	return eax;
}

/* Reads an object of the SceneObjectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SceneObjectNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		handle = edi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x000DD079u, 1, file);
	MEM32(esi_2 + 0xD0u) = eax;
	MEM32(esi_2 + 0x40u) = MEM32(esi_2 + 0x40u) | 0x20000000u;
	eax = edi_2;
	return eax;
}

/* Registers the SceneObjectNode type (Node 7), an object of a model node's scene: a ModelNode makes one
   for each object of class 7 of the scene it clones, with the object's name, place and handle (and a
   LightNode for each of class 3): fills its GameObjectType and stores it in its family. */
void SceneObjectNode_Register(uint32_t family)
{
	GameObjectType_version(SceneObjectNodeType_VA) = 0u;
	GameObjectType_flags(SceneObjectNodeType_VA) = 0u;
	GameObjectType_size(SceneObjectNodeType_VA) = 0xD4u;
	GameObjectType_startup(SceneObjectNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(SceneObjectNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(SceneObjectNodeType_VA) = 0xDCEF0u;
	GameObjectType_load(SceneObjectNodeType_VA) = 0xDD030u;
	GameObjectType_collect(SceneObjectNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[7] = SceneObjectNodeType_VA;
}

/* calls GameObjectCopyFromTemplate with the name at esi, and when that name is non-empty gets the
   vcObject with vcObjectGet(9, name), stores it at +0xD0 and sets the state at +0xC8 to 2. */
void NodeSetVCObjectFromName(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t eax = 0, name = 0, object_handle = 0, template = 0, type = 0;

	template = data;
	object_handle = handle;
	GameObjectCopyFromTemplate(object_handle, template);
	AnimationNode_object(node) = 0u;
	if (MEM8(NodeStart_name_VA(data)) != 0u)
	{
		name = data;
		type = 9u;
		eax = x86_call(vcObjectGet_entry, 0x000DD122u, 2, type, name);
		AnimationNode_object(node) = eax;
		if (eax != 0u)
			Node_state(node) = 2;
		return;
	}
	Node_state(node) = 2;
}

/* Applies a set-state message to the node: toggles the object's state with NodeSetOrToggleState, sends
   message 0xF00B to the object when the PlayerStandInMSONode handle at 0xB8 has the 0x80000 flag, and
   otherwise sets that PlayerStandInMSONode's state to the given object or to none with
   PlayerStandInMSONodeSetState. */
void MSONNodeApplySetStateMessage(uint32_t data, uint32_t node_handle, uint32_t node, uint32_t edi)
{
	uint32_t data_2 = 0, data_3 = 0, data_size = 0, eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_handle = 0, message_id = 0, node_handle_2 = 0, object_handle = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = node_handle;
	data_2 = data;
	node_handle_2 = edi;
	NodeSetOrToggleState(node_handle_2, data_2, &ignored, &ignored_2, &ignored_3);
	ecx = Node_parent(node);
	eax = ((int32_t)ecx >> 11) & 0x7Fu;
	if (eax != 3u)
	{
		if (eax == 1u)
		{
			node_handle_2 = ecx;
			PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_2);
			if ((eax & 0x7C0000u) != 0x80000u)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if ((uint32_t)Node_state(node) != 2u)
				MEM32(g_esp) = AnimationNode_object(node);
			else
				MEM32(g_esp) = 0u;
			data_size = 4u;
			data_3 = g_esp;
			receiver = eax;
			sender = edi;
			message_id = 0xF00Bu;
			x86_call(GameObjectSendMessage, 0x000DD1FEu, 5, message_id, sender, receiver, data_3, data_size);
		}
		g_esp = g_esp + 4u;
		return;
	}
	if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	if ((uint32_t)Node_state(node) != 2u)
	{
		linked_handle = edi;
		node_handle_2 = Node_parent(node);
		PlayerStandInMSONodeSetState(node_handle_2, linked_handle);
		g_esp = g_esp + 4u;
		return;
	}
	object_handle = Node_parent(node);
	GameObjectGetAttachedObject(object_handle, &eax, &ignored_2);
	if (eax != edi)
	{
		g_esp = g_esp + 4u;
		return;
	}
	linked_handle = 0u;
	node_handle_2 = Node_parent(node);
	PlayerStandInMSONodeSetState(node_handle_2, linked_handle);
	g_esp = g_esp + 4u;
}

/* The AnimationNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AnimationNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ecx = 0, edi = 0, handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, object_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	eax = message;
	ecx = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	eax = GameObjectMessage_id(eax);
	if (eax == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (eax == 0x2AF8u)
		{
			data_4 = data;
			object_handle = ecx;
			GameObjectSendMessageToChildren(object_handle, data_4, &ignored, &ignored_2);
			eax = 1u;
			return eax;
		}
		if (eax != 0x2AFAu)
		{
			if (eax == 0x2AFBu)
			{
				MEM32(data) = AnimationNode_object(object);
				eax = 1u;
				return eax;
			}
			if (eax != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			node_handle = ecx;
			NodeDestroySubtree(node_handle, &ignored, &ignored_3);
			handle_2 = MEM32(saved_object + 0xD0u);
			x86_call(vcObjectRelease_entry, 0x000DD2EFu, 1, handle_2);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			eax = 1u;
			return eax;
		}
		data_2 = data;
		node_2 = object;
		edi = ecx;
		MSONNodeApplySetStateMessage(data_2, ecx, node_2, edi);
		eax = 1u;
		return eax;
	}
	node = object;
	data_3 = data;
	handle = ecx;
	NodeSetVCObjectFromName(handle, data_3, node);
	eax = 1u;
	return eax;
}

/* Registers the AnimationNode type (Node 5), the levels name them by an animation: "vf-1sx fighter cine
   idle", "vf-1sx guardian hover", "male01 average 1 idle": fills its GameObjectType and stores it in its
   family. */
void AnimationNode_Register(uint32_t family)
{
	GameObjectType_version(AnimationNodeType_VA) = 0u;
	GameObjectType_flags(AnimationNodeType_VA) = 0u;
	GameObjectType_size(AnimationNodeType_VA) = 0xD4u;
	GameObjectType_startup(AnimationNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(AnimationNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(AnimationNodeType_VA) = 0xDD210u;
	GameObjectType_load(AnimationNodeType_VA) = 0xC80A0u;
	GameObjectType_collect(AnimationNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[5] = AnimationNodeType_VA;
}

/* Forwards the message to children with GameObjectSendMessageToChildren and, when the node has an object
   (0xD0) and a handle (0xD4), draws the node's indexed line list between its two transforms with
   IndexedLineListDrawTransformed. */
void MSONLineNodeDraw(uint32_t eax, uint32_t node, uint32_t data)
{
	uint32_t data_2 = 0, eax_2 = 0, ecx = 0, entry = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, index = 0, line_box = 0, line_color = 0, object_handle = 0, rotation = 0, translation = 0;

	data_2 = data;
	object_handle = eax;
	esi = node;
	g_esp = g_esp - 0x18u;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	eax_2 = HelperNode_entry(esi);
	if (eax_2 != 0xFFFFFFFFu)
	{
		ecx = HelperNode_object(esi);
		if (ecx != 0u)
		{
			entry = g_esp;
			index = eax_2;
			handle = ecx;
			ObjectGetAttachPointBox(handle, index, entry);
			translation = esi + 0x7Cu;
			rotation = esi + 0x88u;
			line_color = 0xFF00B400u;
			line_box = g_esp;
			IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
		}
	}
	g_esp = g_esp + 0x18u;
}

/* Reads the node's attached transform with SceneObjectGetAttachedTransform and then walks the node's
   child list at 0xBC, calling GameObjectSetPlacement for each child. */
void MSONLineNodeUpdateChildTransforms(uint32_t node)
{
	uint32_t angle_delta = 0, eax = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, placed_handle = 0, position = 0, position_2 = 0, slot = 0;
	uint32_t t1 = 0;

	esi = node;
	ecx = HelperNode_entry(esi);
	g_esp = g_esp - 0xCu;
	if (ecx != 0xFFFFFFFFu)
	{
		eax = HelperNode_object(esi);
		if (eax != 0u)
		{
			position = esi + 0x7Cu;
			matrix = esi + 0x88u;
			slot = ecx;
			handle = eax;
			SceneObjectGetAttachedTransform(handle, slot, matrix, position, &ignored, &ignored_2);
			esi = Node_first_child(esi);
			if (esi == 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			do
			{
				t1 = GameObjectLastHandle;
				MEM32(g_esp) = 0u;
				MEM32(g_esp + 4u) = 0u;
				MEM32(g_esp + 8u) = 0u;
				if (esi != t1)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
					edi = eax;
				}
				else
					edi = GameObjectLastObject;
				position_2 = g_esp;
				angle_delta = g_esp;
				placed_handle = esi;
				GameObjectSetPlacement(placed_handle, angle_delta, position_2);
				esi = MEM32(edi + 0xC0u);
			} while (esi != 0u);
		}
	}
	g_esp = g_esp + 0xCu;
}

/* The HelperNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HelperNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, object_handle = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	eax = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0xFFF9u)
	{
		if (edx == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AF8u)
		{
			data_3 = data;
			node = object;
			MSONLineNodeDraw(eax, node, data_3);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AF9u)
		{
			node_2 = object;
			MSONLineNodeUpdateChildTransforms(node_2);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AFAu)
		{
			data_2 = data;
			node_handle = eax;
			NodeSetOrToggleState(node_handle, data_2, &ignored_2, &ignored_3, &ignored);
			eax = 1u;
			return eax;
		}
		if (edx != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = eax;
		NodeDestroySubtree(node_handle, &ignored_2, &ignored);
		handle = MEM32(saved_object + 0xD0u);
		x86_call(vcObjectRelease_entry, 0x000DD564u, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		eax = 1u;
		return eax;
	}
	template = data;
	object_handle = eax;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = saved_object;
	ecx = Node_flags(eax) | 0x80100u;
	HelperNode_object(eax) = 0u;
	HelperNode_entry(eax) = -1;
	Node_flags(eax) = ecx;
	eax = 1u;
	return eax;
}

/* Reads an object of the HelperNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t HelperNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		handle = esi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	to = edi_2 + 0xD4u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DD5D0u, 2, file, to);
	ignored_2 = g_edx;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x000DD5D6u, 1, file);
	MEM32(edi_2 + 0xD0u) = eax;
	eax = esi_2;
	return eax;
}

/* The body of HelperNode_Load entered four bytes in (after its first argument load): loads the node with
   NodeLoad, reads the +0xD4 word and the vcObject at +0xD0. */
uint32_t HelperNode_LoadTail(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	ebx = file;
	load_file = ebx;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		handle = esi_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	to = edi_2 + 0xD4u;
	file = ebx;
	x86_call(vcFileReadU32_entry, 0x000DD5D0u, 2, file, to);
	ignored_2 = g_edx;
	file = ebx;
	eax = x86_call(vcObjectLoad_entry, 0x000DD5D6u, 1, file);
	MEM32(edi_2 + 0xD0u) = eax;
	eax = esi_2;
	return eax;
}

/* Registers the HelperNode type (Node 4), the levels' "Helper - ...", 1,499 of them: fills its
   GameObjectType and stores it in its family. */
void HelperNode_Register(uint32_t family)
{
	GameObjectType_version(HelperNodeType_VA) = 0u;
	GameObjectType_flags(HelperNodeType_VA) = 0u;
	GameObjectType_size(HelperNodeType_VA) = 0xD8u;
	GameObjectType_startup(HelperNodeType_VA) = 0x59010u;
	GameObjectType_shutdown(HelperNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(HelperNodeType_VA) = 0xDD460u;
	GameObjectType_load(HelperNodeType_VA) = 0xDD580u;
	GameObjectType_collect(HelperNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[4] = HelperNodeType_VA;
}

/* Add-refs arg1 with vcObjectAddRef, releases the old object at +0xD0 with vcObjectRelease, stores arg1
   at +0xD0 and arg2 at +0xD4, and calls GameObjectSendRecursiveMessageResult. */
void PlayerStandInMSONodeSetLinkedObject(uint32_t node_handle, uint32_t scene_object, uint32_t entry_index)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0;
	uint32_t saved_entry_index = 0, saved_scene_object = 0;

	saved_scene_object = scene_object;
	saved_entry_index = entry_index;
	ebx = node_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi != 0u)
	{
		edi = saved_scene_object;
		handle = edi;
		x86_call(vcObjectAddRef_entry, 0x000DD681u, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		handle = MEM32(esi + 0xD0u);
		x86_call(vcObjectRelease_entry, 0x000DD68Du, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		object_handle = ebx;
		MEM32(esi + 0xD0u) = edi;
		MEM32(esi + 0xD4u) = saved_entry_index;
		GameObjectSendRecursiveMessageResult(object_handle);
	}
}

/* Returns the object stored at +0xD0 and writes the +0xD4 value into *arg1. */
uint32_t PlayerStandInMSONodeGetLinkedObject(uint32_t node_handle, uint32_t entry_index)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry_index = 0;

	saved_entry_index = entry_index;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return eax;
	ecx = saved_entry_index;
	if (ecx != 0u)
		MEM32(ecx) = MEM32(eax + 0xD4u);
	eax = MEM32(eax + 0xD0u);
	return eax;
}

/* Probably unloads the node's linked object: when there is none and +0xC8 is 1 with +0xD8 set it calls
   GameObjectSendSetOrToggleState, otherwise it releases the +0xD0 object with LinkedObjectUnload and
   calls GameObjectSendRecursiveMessageResult for every sibling node of type 0x2000. */
uint32_t PlayerStandInMSONodeUnloadLinkedObject(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, object_handle = 0, state = 0;

	ecx = GameObjectEntry_handle(entry);
	esi = object;
	eax = PlayerStandInMSONode_scene_object(esi);
	if (eax == 0u)
	{
		if ((uint32_t)Node_state(esi) == 1u)
		{
			eax = PlayerStandInMSONode_linked(esi);
			if (eax != 0u)
			{
				state = 1u;
				object_handle = ecx;
				eax = GameObjectSendSetOrToggleState(object_handle, state);
			}
		}
		return eax;
	}
	handle = eax;
	LinkedObjectUnload(handle);
	eax = PlayerStandInMSONode_object(esi);
	if (eax == 0u)
		return eax;
	esi = Node_first_child(esi);
	if (esi == 0u)
		return eax;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if ((esi & 0x3F800u) == 0x2000u)
		{
			object_handle = esi;
			eax = GameObjectSendRecursiveMessageResult(object_handle);
		}
		esi = MEM32(edi + 0xC0u);
	} while (esi != 0u);
	return eax;
}

/* Releases the linked object at +0xD0 with vcObjectRelease and destroys the game object at +0x100 with
   ArmourPackWeaponSetVisible and GameObjectDestroy. */
void PlayerStandInMSONodeReleaseResources(uint32_t node_handle, uint32_t node)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle_2 = 0, object_handle = 0, visible = 0;

	node_handle_2 = node_handle;
	NodeDestroySubtree(node_handle_2, &ignored, &ignored_2);
	handle = PlayerStandInMSONode_scene_object(node);
	x86_call(vcObjectRelease_entry, 0x000DD7A2u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	eax = PlayerStandInMSONode_weapon(node);
	if (eax != 0u)
	{
		visible = 0u;
		object_handle = eax;
		ArmourPackWeaponSetVisible(object_handle, visible);
		handle = PlayerStandInMSONode_weapon(node);
		GameObjectDestroy(handle, &ignored, &ignored_3, &ignored_2);
		PlayerStandInMSONode_weapon(node) = 0u;
	}
}

/* Clears +0xD4 and calls GameObjectSendSetOrToggleState(0, 2) when the old state differs, then applies
   the new state to the object at +0xD0 through MotionListFindFreeSlot (flags 0x50, vcGameTime) or
   MotionListResetState/ObjectMotionStart (0x12C, 0x21, 0xA). */
void PlayerStandInMSONodeSetState(uint32_t node_handle, uint32_t linked_handle)
{
	uint32_t arg2 = 0, blend_ms = 0, eax = 0, edi = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, motion_handle = 0, object_handle = 0, priority = 0, state = 0;
	uint32_t saved_linked_handle = 0;

	saved_linked_handle = linked_handle;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
		return;
	eax = PlayerStandInMSONode_object(esi);
	edi = saved_linked_handle;
	if (eax != 0u && eax != edi)
	{
		state = 2u;
		object_handle = 0u;
		PlayerStandInMSONode_object(esi) = 0u;
		GameObjectSendSetOrToggleState(object_handle, state);
	}
	if (edi == 0u)
	{
		eax = PlayerStandInMSONode_scene_object(esi);
		if (eax == 0u)
			return;
		handle = eax;
		eax = MotionListFindFreeSlot(handle);
		if (eax != 0u)
		{
			MotionListEntry_flags(eax) |= 0x50u;
			MotionListEntry_fade_out_time(eax) = 0u;
			MotionListEntry_end_time(eax) = vcGameTime;
		}
		PlayerStandInMSONode_object(esi) = edi;
		return;
	}
	eax = PlayerStandInMSONode_scene_object(esi);
	if (eax == 0u)
	{
		eax = PlayerStandInMSONode_scene_object(esi);
		if (eax == 0u)
			return;
		handle = eax;
		eax = MotionListFindFreeSlot(handle);
		if (eax != 0u)
		{
			MotionListEntry_flags(eax) |= 0x50u;
			MotionListEntry_fade_out_time(eax) = 0u;
			MotionListEntry_end_time(eax) = vcGameTime;
		}
		PlayerStandInMSONode_object(esi) = edi;
		return;
	}
	handle = eax;
	MotionListResetState(handle);
	object_handle = edi;
	eax = GameObjectGetType(object_handle);
	motion_handle = eax;
	handle = PlayerStandInMSONode_scene_object(esi);
	arg2 = 0u;
	blend_ms = 0x12Cu;
	flags = 0x21u;
	priority = 0xAu;
	ObjectMotionStart(handle, motion_handle, arg2, blend_ms, flags, priority);
	PlayerStandInMSONode_object(esi) = edi;
}

/* Walks the sibling chain starting from the handle at arg1+0xBC, resolving each handle with
   GameObjectFromHandle, until it finds the node whose handle class bits (handle & 0x3F800) equal 0x2800,
   then calls PlayerStandInMSONodeSetState with arg1 and that node's handle. */
void PlayerStandInMSONodeSetStateOnClassChild(uint32_t esi, uint32_t own_handle, uint32_t node)
{
	uint32_t eax = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, linked_handle = 0, node_handle = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = own_handle;
	MEM32(g_esp + 8u) = node;
	eax = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(eax + 0xBCu);
	if (esi_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	while ((esi_2 & 0x3F800u) != 0x2800u)
	{
		esi_2 = MEM32(eax + 0xC0u);
		if (esi_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	edx = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	node_handle = MEM32(g_esp);
	linked_handle = MEM32(g_esp + 4u);
	PlayerStandInMSONodeSetState(node_handle, linked_handle);
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* Follows the handle chain from arg1+0xBC through each object's +0xC0, using GameObjectFromHandle, until
   it finds the object whose handle type is 0x2800 and whose field 0xC8 is 1, then calls
   PlayerStandInMSONodeSetState with arg1 and that object's handle, returning early if the chain runs
   out. */
void PlayerStandInMSONodeSetChildState(uint32_t esi, uint32_t own_handle, uint32_t node)
{
	uint32_t eax = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, linked_handle = 0, node_handle = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = own_handle;
	MEM32(g_esp + 8u) = node;
	eax = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(eax + 0xBCu);
	if (esi_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	while ((esi_2 & 0x3F800u) != 0x2800u || MEM32(eax + 0xC8u) != 1u)
	{
		esi_2 = MEM32(eax + 0xC0u);
		if (esi_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	edx = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	node_handle = MEM32(g_esp);
	linked_handle = MEM32(g_esp + 4u);
	PlayerStandInMSONodeSetState(node_handle, linked_handle);
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* Sets up a PlayerStandInMSO node: when the passed name (MEM8 of the register argument) is empty it
   copies PlayerStandInMSOText_VA into the node and sets its +0x40 flags, otherwise it resolves the name
   with vcMultiSubObjectCreateByName and creates one GameObject per entry through vcFormat, crt_strncpy,
   GameObjectCreate, ObjectFindEmbeddedChildIndex and PlayerStandInMSONodeSetLinkedObject, then stores
   the next-state callback 0xDD6F0 at +8 of the caller's struct. */
void PlayerStandInMSONodeInitialize(uint32_t data, uint32_t node, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t handle)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entry_index = 0, esi_2 = 0, family = 0, groups = 0, handle_2 = 0, ignored = 0, ignored_3 = 0, name = 0, name_2 = 0, node_handle = 0, object_handle = 0, scene_object = 0, start_data = 0, start_data_size = 0, template = 0, type = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = handle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x90u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = data;
	eax = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	object_handle = MEM32(g_esp);
	template = MEM32(g_esp + 4u);
	GameObjectCopyFromTemplate(object_handle, template);
	esi_2 = 0u;
	PlayerStandInMSONode_object(node) = 0u;
	g_esp = g_esp + 8u;
	if (MEM8(NodeStart_name_VA(edi_2)) == 0u)
	{
		x86_rep_movs32(node, PlayerStandInMSOText_VA, 5u);
		PlayerStandInMSONode_scene_object(node) = 0u;
		esi_2 = 0u;
		edx = MEM32(ebp_2 + 8u);
		PlayerStandInMSONode_linked(node) = esi_2;
		x86_rep_stos32(node + 0xDCu, 0u, 9u);
		eax = Node_flags(node) | 0x142u;
		PlayerStandInMSONode_weapon(node) = esi_2;
		Node_flags(node) = eax;
		MEM32(edx + 8u) = 0xDD6F0u;
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	name = MEM32(g_esp);
	eax = vcMultiSubObjectCreateByName(name);
	PlayerStandInMSONode_scene_object(node) = eax;
	g_esp = g_esp + 4u;
	if (eax == esi_2)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DD9FFu, 0);
	ecx = PlayerStandInMSONode_scene_object(node);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	handle_2 = MEM32(g_esp);
	groups = MEM32(g_esp + 4u);
	vcSceneObjectSetCollisionGroups(handle_2, groups);
	eax = PlayerStandInMSONode_scene_object(node);
	g_esp = g_esp + 0x14u;
	vcObjectCacheResolve(&eax, &ignored);
	eax = MEM32(eax + 0xBCu);
	vcObjectCacheResolve(&eax, &ignored);
	t1 = MEM32(eax + 8u);
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 0x10u) = esi_2;
	if ((int32_t)t1 <= (int32_t)esi_2)
	{
		edx = MEM32(ebp_2 + 8u);
		PlayerStandInMSONode_linked(node) = esi_2;
		x86_rep_stos32(node + 0xDCu, 0u, 9u);
		eax = Node_flags(node) | 0x142u;
		PlayerStandInMSONode_weapon(node) = esi_2;
		Node_flags(node) = eax;
		MEM32(edx + 8u) = 0xDD6F0u;
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	MEM32(g_esp + 0xCu) = eax + 0x18u;
	do
	{
		edx = MEM32(ebp_2 + 0xCu);
		x86_rep_stos32(g_esp + 0x18u, 0u, 0x20u);
		ecx = PlayerStandInMSONodeNamePrefix;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x70u) = 0u;
		MEM32(g_esp + 0x74u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0u;
		MEM32(g_esp + 0x80u) = 0u;
		MEM32(g_esp + 0x84u) = 0u;
		eax = MEM32(g_esp + 0xCu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = PlayerStandInMSONodeHelperNameFormat_VA;
		MEM32(g_esp + 0x68u) = edx;
		MEM32(g_esp + 0x78u) = 0x3F800000u;
		MEM32(g_esp + 0x88u) = 0x3F800000u;
		MEM32(g_esp + 0x98u) = 0x3F800000u;
		eax = x86_call(vcFormat_entry, 0x000DDAA8u, 0);
		g_esp = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		edx = g_esp + 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		x86_call(crt_strncpy, 0x000DDAB6u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		eax = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored_3, &ignored);
		esi_2 = eax;
		g_esp = g_esp + 0x1Cu;
		if (esi_2 != 0u)
		{
			ecx = MEM32(g_esp + 0xCu);
			edx = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			handle_2 = MEM32(g_esp);
			name_2 = MEM32(g_esp + 4u);
			eax = ObjectFindEmbeddedChildIndex(handle_2, name_2);
			g_esp = g_esp + 8u;
			if (eax == 0xFFFFFFFFu)
				eax = MEM32(g_esp + 0x10u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			node_handle = MEM32(g_esp);
			scene_object = MEM32(g_esp + 4u);
			entry_index = MEM32(g_esp + 8u);
			PlayerStandInMSONodeSetLinkedObject(node_handle, scene_object, entry_index);
			g_esp = g_esp + 0xCu;
		}
		edx = MEM32(MEM32(g_esp + 0x14u) + 8u);
		esi_2 = MEM32(g_esp + 0xCu) + 0x80u;
		eax = MEM32(g_esp + 0x10u) + 1u;
		MEM32(g_esp + 0x10u) = eax;
		MEM32(g_esp + 0xCu) = esi_2;
	} while ((int32_t)eax < (int32_t)edx);
	esi_2 = 0u;
	edx = MEM32(ebp_2 + 8u);
	PlayerStandInMSONode_linked(node) = esi_2;
	x86_rep_stos32(node + 0xDCu, 0u, 9u);
	eax = Node_flags(node) | 0x142u;
	PlayerStandInMSONode_weapon(node) = esi_2;
	Node_flags(node) = eax;
	MEM32(edx + 8u) = 0xDD6F0u;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* Calls GameObjectSendMessageToChildren with its two arguments, then either takes the node's bounds with
   vcSceneObjectGetBounds and draws them, or draws a fixed set of colored marker lines around the node
   with repeated IndexedLineListDrawTransformed calls. */
void PlayerStandInMSONodeDrawMarker(uint32_t eax, uint32_t node, uint32_t data)
{
	uint32_t corners = 0, data_2 = 0, eax_2 = 0, ebp = 0, ebx = 0, edi = 0, handle = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, object_handle = 0, rotation = 0, translation = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	data_2 = data;
	object_handle = eax;
	ebx = node;
	g_esp = g_esp - 0x30u;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	eax_2 = PlayerStandInMSONode_scene_object(ebx);
	if (eax_2 != 0u)
	{
		corners = g_esp + 0x18u;
		handle = eax_2;
		x86_call(vcSceneObjectGetBounds_entry, 0x000DDDA0u, 2, handle, corners);
		translation = ebx + 0x7Cu;
		rotation = ebx + 0x88u;
		line_color = 0xFFFF0000u;
		line_box = g_esp + 0x18u;
		IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
		g_esp = g_esp + 0x30u;
		return;
	}
	edi = ebx + 0x7Cu;
	translation = edi;
	ebp = ebx + 0x88u;
	rotation = ebp;
	line_color = 0xFFFF8040u;
	MEM32(g_esp + 4u) = eax_2;
	line_box = g_esp;
	MEM32(g_esp) = 0xC0400000u;
	MEM32(g_esp + 8u) = 0xC0400000u;
	MEM32(g_esp + 0xCu) = 0x40400000u;
	MEM32(g_esp + 0x10u) = 0x40C00000u;
	MEM32(g_esp + 0x14u) = 0x40400000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	stack = g_esp;
	stack_3C = g_esp;
	ebx = stack;
	eax_2 = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3F000000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3F000000u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3F000000u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	stack_3C = g_esp + 0xCu;
	stack_38 = g_esp + 0xCu;
	ebx = stack_3C;
	eax_2 = stack_38;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3F000000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3F000000u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3F000000u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t2;
	translation = edi;
	rotation = ebp;
	line_color = 0xFFFF8080u;
	MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) + 6.0);
	line_box = g_esp;
	MEM32(g_esp + 4u) = 0x40C00000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	translation = edi;
	rotation = ebp;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	stack_3C = float_to_bits((float)x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x10u) - FLOAT_AT(g_esp + 4u)) * 0.65f) + FLOAT_AT(g_esp + 4u)));
	MEM32(g_esp) = 0xBE000000u;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0x3E000000u;
	MEM32(g_esp + 0x14u) = 0x40000000u;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack_3C) - 0.75);
	f0 = x87_round(x87_float(stack_3C) + 0.25);
	stack_38 = float_to_bits((float)f0);
	MEMF(g_esp + 0x10u) = (float)x87_round(f0 - 0.75);
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	translation = edi;
	rotation = ebp;
	MEM32(g_esp) = 0xBF900000u;
	MEM32(g_esp + 4u) = stack_3C;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0xBF600000u;
	MEM32(g_esp + 0x10u) = stack_38;
	MEM32(g_esp + 0x14u) = 0x3FE00000u;
	line_color = 0xFF00FF40u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	translation = edi;
	rotation = ebp;
	line_color = 0xFF00FF40u;
	MEM32(g_esp + 4u) = stack_3C;
	line_box = g_esp;
	MEM32(g_esp) = 0x3F600000u;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0x3F900000u;
	MEM32(g_esp + 0x10u) = stack_38;
	MEM32(g_esp + 0x14u) = 0x3FE00000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0x30u;
}

/* Applies a PlayerStandInMSONode state: for state 1 it clones the node's source SceneObject
   (SceneObjectGetModel, vcObjectClone) into the node, removes and re-creates its children
   (MultiSubObjectRemoveChildren, SceneObjectSetTransform, vcSceneObjectSetCollisionGroups), links
   matching children found by name (crt_strstr, ObjectFindEmbeddedChildIndex,
   PlayerStandInMSONodeSetLinkedObject), creates a weapon (WeaponCreate) and applies skin text
   (SkinTextApplyToObject), then sets state on the class child
   (PlayerStandInMSONodeSetStateOnClassChild); for state 2 it clears the clone's flags
   (vcSceneObjectChangeFlags, ArmourPackWeaponSetVisible) and destroys the weapon object
   (GameObjectDestroy). */
void PlayerStandInMSONodeApplyState(uint32_t ebx, uint32_t ebp, uint32_t node, uint32_t edi, uint32_t entry, uint32_t node_handle, uint32_t data)
{
	uint8_t ecx = 0;
	uint32_t ammo = 0, data_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, entry_index = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, model = 0, name = 0, node_2 = 0, node_3 = 0, node_handle_2 = 0, object = 0, object_handle = 0, own_handle = 0, owner = 0, position = 0, scene_object = 0, shell_node = 0, skin_number = 0, type = 0, type_2 = 0, visible = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = node_handle;
	MEM32(g_esp + 0xCu) = data;
	eax = PlayerStandInMSONodeNamePrefix;
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	ecx_2 = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = eax - edx;
	eax = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	node_handle_2 = MEM32(g_esp);
	data_2 = MEM32(g_esp + 4u);
	NodeSetOrToggleState(node_handle_2, data_2, &ignored, &ecx_2, &ignored_2);
	t1 = Node_state(node);
	eax = t1 - 1u;
	g_esp = g_esp + 8u;
	if (t1 == 1u)
	{
		eax = PlayerStandInMSONode_linked(node);
		if (eax != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			object_handle = MEM32(g_esp);
			SceneObjectGetModel(object_handle, &eax, &ecx_2);
			g_esp = g_esp + 4u;
			if (eax >> 16 != 0xCu)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x10u;
				return;
			}
			eax = PlayerStandInMSONode_scene_object(node);
			if (eax != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_ecx = ecx_2;
				x86_call(vcObjectRelease_entry, 0x000DDE85u, 0);
				ecx_2 = g_ecx;
				g_esp = g_esp + 4u;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = PlayerStandInMSONode_linked(node);
			object_handle = MEM32(g_esp);
			SceneObjectGetModel(object_handle, &eax, &ecx_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = x86_call(vcObjectClone_entry, 0x000DDE9Au, 0);
			PlayerStandInMSONode_scene_object(node) = eax;
			g_esp = g_esp + 8u;
			if (eax == 0u)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x10u;
				return;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			handle = MEM32(g_esp);
			MultiSubObjectRemoveChildren(handle);
			eax = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = node + 0x7Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = node + 0x88u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			handle = MEM32(g_esp);
			matrix = MEM32(g_esp + 4u);
			position = MEM32(g_esp + 8u);
			SceneObjectSetTransform(handle, matrix, position);
			ecx_2 = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			x86_call(vcSceneObjectChangeFlags_entry, 0x000DDEDAu, 0);
			edx = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			handle = MEM32(g_esp);
			groups = MEM32(g_esp + 4u);
			vcSceneObjectSetCollisionGroups(handle, groups);
			ebx_2 = Node_first_child(node);
			g_esp = g_esp + 0x24u;
			if (ebx_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				edi_2 = eax;
				g_esp = g_esp + 4u;
			}
			else
				edi_2 = GameObjectLastObject;
			if (edi_2 != 0u)
			{
				do
				{
					if ((ebx_2 & 0x3F800u) == 0x2000u)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = PlayerStandInMSONodeNamePrefix;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						eax = x86_call(crt_strstr, 0x000DDF3Bu, 0);
						g_esp = g_esp + 8u;
						if (eax != 0u)
						{
							eax = edi_2;
							edx = eax + 1u;
							do
							{
								ecx = MEM8(eax);
								eax++;
							} while (ecx != 0u);
							if (ebp_2 < eax - edx)
							{
								eax = PlayerStandInMSONode_scene_object(node);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edi_2 + ebp_2;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								handle = MEM32(g_esp);
								name = MEM32(g_esp + 4u);
								eax = ObjectFindEmbeddedChildIndex(handle, name);
								g_esp = g_esp + 8u;
								if (eax != 0xFFFFFFFFu)
								{
									ecx_2 = PlayerStandInMSONode_scene_object(node);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx_2;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ebx_2;
									node_handle_2 = MEM32(g_esp);
									scene_object = MEM32(g_esp + 4u);
									entry_index = MEM32(g_esp + 8u);
									PlayerStandInMSONodeSetLinkedObject(node_handle_2, scene_object, entry_index);
									g_esp = g_esp + 0xCu;
								}
							}
						}
					}
					ebx_2 = MEM32(edi_2 + 0xC0u);
					if (ebx_2 != GameObjectLastHandle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebx_2;
						handle = MEM32(g_esp);
						GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
						edi_2 = eax;
						g_esp = g_esp + 4u;
					}
					else
						edi_2 = GameObjectLastObject;
				} while (edi_2 != 0u);
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = PlayerStandInMSONode_linked(node);
			node_handle_2 = MEM32(g_esp);
			PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_3);
			g_esp = g_esp + 4u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = PlayerStandInMSONode_linked(node);
				node_handle_2 = MEM32(g_esp);
				PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 8u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x44u);
			t2 = ((int32_t)eax >> 11) & 0x7Fu;
			edi_2 = t2;
			if (t2 != 0u && edi_2 != 0x1Au && edi_2 != 0x1Bu && edi_2 != 0x1Cu && edi_2 != 0x1Du && edi_2 != 0x38u && edi_2 != 0x39u && edi_2 != 0x3Au && edi_2 != 0x3Bu && edi_2 != 0x3Cu && edi_2 != 0x3Du && edi_2 != 0x3Eu && edi_2 != 0x3Fu)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				if (PlayerStandInMSONode_object(node) != 0u)
				{
					g_esp = g_esp + 4u;
					g_esp = g_esp + 0x10u;
					return;
				}
				ecx_2 = MEM32(g_esp + 0xCu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = node;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx_2;
				own_handle = MEM32(g_esp);
				node_2 = MEM32(g_esp + 4u);
				PlayerStandInMSONodeSetStateOnClassChild(node, own_handle, node_2);
				g_esp = g_esp + 8u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x10u;
				return;
			}
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				t3 = MEM32(eax + 0x180u);
				eax = t3 - 1u;
				if (t3 == 1u)
				{
					edx = PlayerStandInMSONode_scene_object(node);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xCu;
					type = MEM32(g_esp);
					owner = MEM32(g_esp + 4u);
					model = MEM32(g_esp + 8u);
					node_3 = MEM32(g_esp + 0xCu);
					shell_node = MEM32(g_esp + 0x10u);
					ammo = MEM32(g_esp + 0x14u);
					eax = WeaponCreate(type, owner, model, node_3, shell_node, ammo);
					PlayerStandInMSONode_weapon(node) = eax;
					g_esp = g_esp + 0x18u;
				}
				else if (eax == 1u)
				{
					ecx_2 = PlayerStandInMSONode_scene_object(node);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xDu;
					type = MEM32(g_esp);
					owner = MEM32(g_esp + 4u);
					model = MEM32(g_esp + 8u);
					node_3 = MEM32(g_esp + 0xCu);
					shell_node = MEM32(g_esp + 0x10u);
					ammo = MEM32(g_esp + 0x14u);
					eax = WeaponCreate(type, owner, model, node_3, shell_node, ammo);
					PlayerStandInMSONode_weapon(node) = eax;
					g_esp = g_esp + 0x18u;
				}
			}
			eax = PlayerChosenPaints(0);
			if (eax == 0xFFFFFFFFu)
			{
				eax = 0u;
				PlayerChosenPaints(0) = 0u;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			object = MEM32(g_esp);
			type_2 = MEM32(g_esp + 4u);
			skin_number = MEM32(g_esp + 8u);
			SkinTextApplyToObject(object, type_2, skin_number);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = PlayerStandInMSONode_linked(node);
			node_handle_2 = MEM32(g_esp);
			PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_3);
			g_esp = g_esp + 0x10u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = PlayerStandInMSONode_linked(node);
				node_handle_2 = MEM32(g_esp);
				PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 8u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x2E0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			handle = MEM32(g_esp);
			visible = MEM32(g_esp + 4u);
			vcShadowSetVisible(handle, visible);
			g_esp = g_esp + 8u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			if (PlayerStandInMSONode_object(node) == 0u)
			{
				ecx_2 = MEM32(g_esp + 0xCu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = node;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx_2;
				own_handle = MEM32(g_esp);
				node_2 = MEM32(g_esp + 4u);
				PlayerStandInMSONodeSetStateOnClassChild(node, own_handle, node_2);
				g_esp = g_esp + 8u;
			}
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return;
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return;
	}
	if (eax != 1u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return;
	}
	eax = PlayerStandInMSONode_scene_object(node);
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DDE1Eu, 0);
	eax = PlayerStandInMSONode_weapon(node);
	g_esp = g_esp + 0xCu;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	object_handle = MEM32(g_esp);
	visible = MEM32(g_esp + 4u);
	ArmourPackWeaponSetVisible(object_handle, visible);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = PlayerStandInMSONode_weapon(node);
	handle = MEM32(g_esp);
	GameObjectDestroy(handle, &ignored, &ignored_3, &ignored_2);
	PlayerStandInMSONode_weapon(node) = 0u;
	g_esp = g_esp + 0xCu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
}

/* The PlayerStandInMSONode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInMSONode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, data_4 = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, handle_2 = 0, matrix = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, position = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	esi = entry;
	eax = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0xFFF9u)
	{
		if (edx == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AF8u)
		{
			node = object;
			data_2 = data;
			PlayerStandInMSONodeDrawMarker(eax, node, data_2);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AF9u)
		{
			eax = object;
			ecx = PlayerStandInMSONode_scene_object(eax);
			if (ecx == 0u)
			{
				eax = 1u;
				return eax;
			}
			position = eax + 0x7Cu;
			matrix = eax + 0x88u;
			handle_2 = ecx;
			SceneObjectSetTransform(handle_2, matrix, position);
			eax = 1u;
			return eax;
		}
		if (edx != 0x2AFAu)
		{
			if (edx == 0x2AFBu || edx == 0xF006u)
			{
				MEM32(data) = PlayerStandInMSONode_scene_object(object);
				eax = 1u;
				return eax;
			}
			if (edx != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			node_2 = object;
			PlayerStandInMSONodeReleaseResources(eax, node_2);
			eax = 1u;
			return eax;
		}
		data_4 = data;
		node_handle = eax;
		entry = esi;
		node_2 = saved_object;
		PlayerStandInMSONodeApplyState(ebx, ebp, node_2, edi, entry, node_handle, data_4);
		eax = 1u;
		return eax;
	}
	node_3 = object;
	handle = eax;
	data_3 = data;
	entry = esi;
	PlayerStandInMSONodeInitialize(data_3, node_3, ebp, esi, edi, entry, handle);
	eax = 1u;
	return eax;
}

/* Reads an object of the PlayerStandInMSONode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PlayerStandInMSONode_Load(uint32_t ebx, uint32_t ebp, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t zero = 0;
	uint8_t ecx_2 = 0;
	uint32_t clear = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, entry_index = 0, entry_index_2 = 0, esi = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_handle = 0, load_file = 0, name = 0, node = 0, node_handle = 0, own_handle = 0, scene_object = 0, set = 0, string = 0, substring = 0;
	uint32_t saved_ebx = 0;
	uint32_t t1 = 0;

	esi = version;
	edi = file;
	load_file = edi;
	g_esp = g_esp - 8u;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	ebx_2 = eax;
	saved_ebx = ebx_2;
	if (ebx_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (ebx_2 != GameObjectLastHandle)
	{
		handle = ebx_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebp_2 = eax;
	}
	else
		ebp_2 = GameObjectLastObject;
	file = edi;
	GameObjectLoad(file, &eax, &ignored_2);
	file = edi;
	MEM32(ebp_2 + 0xD4u) = eax;
	eax = x86_call(vcObjectLoad_entry, 0x000DE2C1u, 1, file);
	MEM32(ebp_2 + 0xD0u) = eax;
	if ((int32_t)esi >= 1)
	{
		zero = esi - 1u == 0u;
		file = edi;
		ebx_2 = (zero == 0u) * 2u + 7u;
		GameObjectLoad(file, &eax, &ignored_2);
		MEM32(ebp_2 + 0xD8u) = eax;
		if ((int32_t)esi < 3 && (int32_t)ebx_2 > 0)
		{
			esi = ebp_2 + 0xDCu;
			do
			{
				file = edi;
				GameObjectLoad(file, &eax, &ignored_2);
				MEM32(esi) = eax;
				t1 = ebx_2;
				ebx_2 = t1 - 1u;
				esi += 4u;
			} while (t1 != 1u);
		}
		ebx_2 = saved_ebx;
	}
	eax = MEM32(ebp_2 + 0xD0u);
	if (eax != 0u)
	{
		clear = 0x14u;
		set = 0u;
		handle = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000DE329u, 3, handle, set, clear);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		groups = 8u;
		handle = MEM32(ebp_2 + 0xD0u);
		vcSceneObjectSetCollisionGroups(handle, groups);
	}
	if (MEM32(ebp_2 + 0xD0u) == 0u)
	{
		eax = MEM32(ebp_2 + 0xD4u);
		if (eax == 0u)
		{
			node = ebp_2;
			own_handle = ebx_2;
			PlayerStandInMSONodeSetChildState(esi, own_handle, node);
			eax = ebx_2;
			g_esp = g_esp + 8u;
			return eax;
		}
		linked_handle = eax;
		node_handle = ebx_2;
		PlayerStandInMSONodeSetState(node_handle, linked_handle);
		eax = ebx_2;
		g_esp = g_esp + 8u;
		return eax;
	}
	ebx_2 = MEM32(ebp_2 + 0xBCu);
	if (ebx_2 != GameObjectLastHandle)
	{
		handle = ebx_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		ebx_2 = saved_ebx;
		eax = MEM32(ebp_2 + 0xD4u);
		if (eax == 0u)
		{
			node = ebp_2;
			own_handle = ebx_2;
			PlayerStandInMSONodeSetChildState(esi, own_handle, node);
			eax = ebx_2;
			g_esp = g_esp + 8u;
			return eax;
		}
		linked_handle = eax;
		node_handle = ebx_2;
		PlayerStandInMSONodeSetState(node_handle, linked_handle);
		eax = ebx_2;
		g_esp = g_esp + 8u;
		return eax;
	}
	do
	{
		if ((ebx_2 & 0x3F800u) == 0x2000u)
		{
			entry_index = g_esp;
			node_handle = ebx_2;
			eax = PlayerStandInMSONodeGetLinkedObject(node_handle, entry_index);
			ecx = MEM32(ebp_2 + 0xD0u);
			MEM32(g_esp + 4u) = eax;
			if (eax == ecx)
			{
				edx = PlayerStandInMSONodeNamePrefix;
				eax = edx;
				edi = eax + 1u;
				do
				{
					ecx_2 = MEM8(eax);
					eax++;
				} while (ecx_2 != 0u);
				substring = edx;
				string = esi;
				edi = eax - edi;
				eax = x86_call(crt_strstr, 0x000DE3C2u, 2, string, substring);
				if (eax != 0u)
				{
					eax = esi;
					edx = eax + 1u;
					do
					{
						ecx_2 = MEM8(eax);
						eax++;
					} while (ecx_2 != 0u);
					if (edi < eax - edx)
					{
						name = edi + esi;
						handle = MEM32(ebp_2 + 0xD0u);
						eax = ObjectFindEmbeddedChildIndex(handle, name);
						if (eax == 0xFFFFFFFFu)
							eax = MEM32(g_esp);
						entry_index_2 = eax;
						scene_object = MEM32(g_esp + 4u);
						node_handle = ebx_2;
						PlayerStandInMSONodeSetLinkedObject(node_handle, scene_object, entry_index_2);
					}
				}
			}
		}
		ebx_2 = MEM32(esi + 0xC0u);
		if (ebx_2 != GameObjectLastHandle)
		{
			handle = ebx_2;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			esi = eax;
		}
		else
			esi = GameObjectLastObject;
	} while (esi != 0u);
	ebx_2 = saved_ebx;
	eax = MEM32(ebp_2 + 0xD4u);
	if (eax == 0u)
	{
		node = ebp_2;
		own_handle = ebx_2;
		PlayerStandInMSONodeSetChildState(esi, own_handle, node);
		eax = ebx_2;
		g_esp = g_esp + 8u;
		return eax;
	}
	linked_handle = eax;
	node_handle = ebx_2;
	PlayerStandInMSONodeSetState(node_handle, linked_handle);
	eax = ebx_2;
	g_esp = g_esp + 8u;
	return eax;
}

/* Registers the PlayerStandInMSONode type (Node 3), named "Player Stand-in MSO": fills its
   GameObjectType and stores it in its family. */
void PlayerStandInMSONode_Register(uint32_t family)
{
	GameObjectType_size(PlayerStandInMSONodeType_VA) = 0x104u;
	GameObjectType_startup(PlayerStandInMSONodeType_VA) = 0x59010u;
	GameObjectType_shutdown(PlayerStandInMSONodeType_VA) = 0x59010u;
	GameObjectType_state_machine(PlayerStandInMSONodeType_VA) = 0xDE120u;
	GameObjectType_load(PlayerStandInMSONodeType_VA) = 0xDE260u;
	GameObjectType_collect(PlayerStandInMSONodeType_VA) = 0x385E0u;
	GameObjectType_version(PlayerStandInMSONodeType_VA) = 4u;
	GameObjectType_flags(PlayerStandInMSONodeType_VA) = 0u;
	GameObjectFamily_types(family)[3] = PlayerStandInMSONodeType_VA;
}

/* Formats the door's status string with vcFormat and draws it twice with vcTextDraw (shadow then text)
   after vcTextSetFont, vcTextSetSize and vcTextSetScale. */
void FolderNodeDrawLabel(uint32_t eax, uint32_t data, uint32_t ebp, uint32_t edi)
{
	uint8_t ecx_2 = 0;
	uint32_t arg1 = 0, camera = 0, color = 0, data_2 = 0, eax_2 = 0, ecx = 0, edx = 0, element = 0, esi = 0, font = 0, format = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, scale = 0, screen_x = 0, screen_y = 0, size = 0, text = 0, world_point = 0, x = 0, x_2 = 0, y = 0, y_2 = 0;
	double f0 = 0;

	esi = data;
	data_2 = esi;
	object_handle = eax;
	g_esp = g_esp - 0xCu;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	screen_y = g_esp;
	screen_x = g_esp + 4u;
	world_point = edi + 0x7Cu;
	camera = MEM32(esi);
	CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
	ecx = MEM32(g_esp) - 8u;
	arg1 = edi;
	format = FolderNodeLabelFormat_VA;
	MEM32(g_esp + 4u) = MEM32(g_esp + 4u) - 4u;
	MEM32(g_esp) = ecx;
	eax_2 = x86_call(vcFormat_entry, 0x000DE515u, 2, format, arg1);
	esi = eax_2;
	font = NodeLabelFont;
	x86_call(vcTextSetFont_entry, 0x000DE522u, 1, font);
	size = 0x41100000u;
	eax_2 = x86_call(vcTextSetSize_entry, 0x000DE52Cu, 1, size);
	x87_pop();
	scale = 0x3F800000u;
	x86_call(vcTextSetScale_entry, 0x000DE538u, 1, scale);
	x87_pop();
	eax_2 = esi;
	edx = eax_2 + 1u;
	do
	{
		ecx_2 = MEM8(eax_2);
		eax_2++;
	} while (ecx_2 != 0u);
	eax_2 -= edx;
	MEM32(g_esp + 8u) = eax_2;
	f0 = (double)(int32_t)MEM32(g_esp + 8u);
	if ((int32_t)eax_2 < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	UiElement_height_BITS(FolderNodeLabelBox_VA) = 0x41300000u;
	UiElement_width(FolderNodeLabelBox_VA) = (float)x87_round(x87_round(f0 * 9.0) + 1.0);
	y = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
	x = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
	element = FolderNodeLabelBox_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	text = esi;
	color = 0xFF373737u;
	y_2 = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0));
	x_2 = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0));
	x86_call(vcTextDraw_entry, 0x000DE5C1u, 4, x_2, y_2, color, text);
	ignored = g_eax;
	ignored_2 = g_ecx;
	text = esi;
	color = 0xFFFFFFFFu;
	y_2 = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
	x_2 = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
	x86_call(vcTextDraw_entry, 0x000DE5DEu, 4, x_2, y_2, color, text);
	ignored = g_eax;
	ignored_2 = g_ecx;
	g_esp = g_esp + 0xCu;
}

/* The FolderNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FolderNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, template = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = message;
	esi = entry;
	eax = GameObjectEntry_handle(esi);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = GameObjectMessage_id(edx);
	if (edx == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (edx != 0xFFF9u)
	{
		if (edx == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AF8u)
		{
			edi = object;
			data_2 = data;
			FolderNodeDrawLabel(eax, data_2, ebp, edi);
			eax = 1u;
			return eax;
		}
		if (edx == 0x2AFAu)
		{
			data_3 = data;
			node_handle = eax;
			NodeSetOrToggleState(node_handle, data_3, &ignored_2, &ignored_3, &ignored);
			eax = 1u;
			return eax;
		}
		if (edx != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		node_handle = eax;
		NodeDestroySubtree(node_handle, &ignored_2, &ignored);
		eax = 1u;
		return eax;
	}
	template = data;
	object_handle = eax;
	GameObjectCopyFromTemplate(object_handle, template);
	eax = saved_object;
	ecx = MEM32(eax + 0x40u) | 0x20010u;
	MEM32(eax + 0xD0u) = 0u;
	MEM32(eax + 0x40u) = ecx;
	GameObjectEntry_timer(esi) = -1;
	eax = 1u;
	return eax;
}

/* Reads an object of the FolderNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t FolderNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, load_file = 0, to = 0;

	edi = file;
	load_file = edi;
	NodeLoad(load_file, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 == GameObjectLastHandle)
	{
		to = GameObjectLastObject + 0xD0u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x000DE710u, 2, file, to);
		ignored = g_edx;
		eax = esi_2;
		return eax;
	}
	handle = esi_2;
	GameObjectFromHandle(handle, &eax, &ignored_2, &ignored);
	to = eax + 0xD0u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x000DE72Du, 2, file, to);
	ignored = g_edx;
	eax = esi_2;
	return eax;
}

/* The FolderNode type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FolderNode_Startup(void)
{
	uint32_t color = 0, eax = 0, element = 0, height = 0, object = 0, width = 0;

	height = 0x41300000u;
	width = 0x41200000u;
	object = 0u;
	element = FolderNodeLabelBox_VA;
	UiElementInit(element, object, width, height);
	color = 0x80282850u;
	element = FolderNodeLabelBox_VA;
	eax = UiElementSetColor(element, color);
	return eax;
}

/* Registers the FolderNode type (Node 0), the levels' folders: "entities", "terrain and environment",
   "global lights", "camera shot" (tools/level_names.py): fills its GameObjectType and stores it in its
   family. */
void FolderNode_Register(uint32_t family)
{
	GameObjectType_version(FolderNodeType_VA) = 0u;
	GameObjectType_flags(FolderNodeType_VA) = 0u;
	GameObjectType_size(FolderNodeType_VA) = 0xD4u;
	GameObjectType_startup(FolderNodeType_VA) = 0xDE740u;
	GameObjectType_shutdown(FolderNodeType_VA) = 0x59010u;
	GameObjectType_state_machine(FolderNodeType_VA) = 0xDE5F0u;
	GameObjectType_load(FolderNodeType_VA) = 0xDE6D0u;
	GameObjectType_collect(FolderNodeType_VA) = 0x385E0u;
	GameObjectFamily_types(family)[0] = FolderNodeType_VA;
}

void CinemaNodeDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CinemaNodeDestroy(g_eax, g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaNode_Load(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNodeBegin_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CinemaNodeBegin(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNodeEnd_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaNodeEnd(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNodeEventListFromHandle_entry(void)
{
	g_eax = CinemaNodeEventListFromHandle(ARG32(0));
	g_esp += 4u;
}

void ReticleDrawElements_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ReticleDrawElements(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void CinemaNodeAnyFlagSet_entry(void)
{
	g_eax = CinemaNodeAnyFlagSet();
	g_esp += 4u;
}

void CinemaNodeUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaNodeUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNodeInit_entry(void)
{
	CinemaNodeInit(g_eax, g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void CinemaNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CinemaNode_Register_entry(void)
{
	CinemaNode_Register(ARG32(0));
	g_esp += 4u;
}

void TerrainNodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TerrainNodeInit(g_ebx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainNode_Load(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeCollectVcObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeCollectVcObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainNode_Register_entry(void)
{
	TerrainNode_Register(ARG32(0));
	g_esp += 4u;
}

void LevelTerrainDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelTerrainDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelTerrainGetHeight_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	double f0_out;
	LevelTerrainGetHeight(ARG32(0), &eax_out, &ebx_out, &ebp_out, &esi_out, &f0_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void LevelTerrainGetObject_entry(void)
{
	g_eax = LevelTerrainGetObject();
	g_esp += 4u;
}

void NodeFamilyRegister_entry(void)
{
	NodeFamilyRegister();
	g_esp += 4u;
}

void NodeFamilyShutdown_entry(void)
{
	NodeFamilyShutdown();
	g_esp += 4u;
}

void NodeSetOrToggleState_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	NodeSetOrToggleState(ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeGetState_entry(void)
{
	g_eax = NodeGetState(ARG32(0));
	g_esp += 4u;
}

void Node_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Node_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeUnlinkFromParent_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	NodeUnlinkFromParent(ARG32(0), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeDestroySubtree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	NodeDestroySubtree(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeDestroySubtreeReturn_entry(void)
{
	NodeDestroySubtreeReturn();
	g_esp += 4u;
}

void GameObjectCopyPlacement_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameObjectCopyPlacement(g_ebx, ARG32(0), ARG32(1), &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void NodeLoad_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	NodeLoad(ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void NodePathFollowUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodePathFollowUpdate(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodePathFollowIfActive_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodePathFollowIfActive(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNodeInitialize_entry(void)
{
	LinkNodeInitialize(g_eax, g_esi, g_edi, ARG32(0));
	g_esp += 4u;
}

void LinkNodeApplyState_entry(void)
{
	LinkNodeApplyState(g_eax, g_ecx, g_esi);
	g_esp += 4u;
}

void LinkNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNodeUpdateTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LinkNodeUpdateTransform(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNode_Load(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNode_Register_entry(void)
{
	LinkNode_Register(ARG32(0));
	g_esp += 4u;
}

void NodeAdvanceWrappedValue_entry(void)
{
	g_eax = NodeAdvanceWrappedValue(ARG32(1));
	g_esp += 4u;
}

void SplineNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SplineNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeResolveHandle_entry(void)
{
	g_eax = NodeResolveHandle(ARG32(0));
	g_esp += 4u;
}

void NodeResetWrappedValue_entry(void)
{
	NodeResetWrappedValue(ARG32(0));
	g_esp += 4u;
}

void SplineNodeCreateObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SplineNodeCreateObjects(g_edx, g_ebx, g_ebp, ARG32(0), &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void SplineNodeSpawn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeSpawn(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNodeStateMachineDrawSpline_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeStateMachineDrawSpline(g_eax, g_ebx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SplineNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SplineNode_Load(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNode_Register_entry(void)
{
	SplineNode_Register(ARG32(0));
	g_esp += 4u;
}

void NodePathFollowUpdatePosition_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodePathFollowUpdatePosition(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectAdvanceWrappedValue_entry(void)
{
	g_eax = ObjectAdvanceWrappedValue(g_eax, ARG32(1));
	g_esp += 4u;
}

void NodeGetOwnPart_entry(void)
{
	g_eax = NodeGetOwnPart(ARG32(0));
	g_esp += 4u;
}

void NodeFamilySavePreviousTransform_entry(void)
{
	NodeFamilySavePreviousTransform(ARG32(0));
	g_esp += 4u;
}

void PathNodeFormatMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = PathNodeFormatMessage(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNodeFormatMessageReturn_entry(void)
{
	PathNodeFormatMessageReturn();
	g_esp += 4u;
}

void GameObjectGetPathPointAtFraction_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameObjectGetPathPointAtFraction(g_eax, ARG32(0), ARG32(1), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PathGetDirectionAtDistance_entry(void)
{
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PathGetDirectionAtDistance(g_eax, g_ebx, g_ebp, ARG32(0), ARG32(1), &esi_out, &edi_out);
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PathNodeCreateObject_entry(void)
{
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PathNodeCreateObject(ARG32(0), ARG32(1), ARG32(2), &edx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PathRefreshNodeObjects_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	PathRefreshNodeObjects(g_ebp, &eax_out, &ebx_out, &edi_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PathInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathInitialize(g_eax, g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNodeBuildSegments_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNodeBuildSegments(g_eax, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNode_StateMachineTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNode_StateMachineTail(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNode_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNode_Register_entry(void)
{
	g_eax = PathNode_Register(ARG32(0));
	g_esp += 4u;
}

void PathNodeRegisterTail_entry(void)
{
	PathNodeRegisterTail(g_eax);
	g_esp += 4u;
}

void PathNodeAddPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t edx_out = g_edx;
	uint32_t ebp_out = g_ebp;
	PathNodeAddPoint(ARG32(0), ARG32(1), &edx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_edx = edx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void NodePathComputeTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodePathComputeTransform(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeFindNth_entry(void)
{
	g_eax = PlayerStandInEntityNodeFindNth(ARG32(0));
	g_esp += 4u;
}

void PlayerStandInEntityNodeCreateAtObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNodeCreateAtObject(g_eax, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_SendGameObjectMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNode_SendGameObjectMessage(g_ebx, g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNode_Load(g_esi, g_edi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeCreateObjectByKind_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeCreateObjectByKind(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeGetObject_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	PlayerStandInEntityNodeGetObject(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void PlayerStandInEntityNodeFindByEntity_entry(void)
{
	g_eax = PlayerStandInEntityNodeFindByEntity(ARG32(0));
	g_esp += 4u;
}

void PlayerStandInEntityNodeCreateGameObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeCreateGameObject(g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_ResolveTarget_entry(void)
{
	PlayerStandInEntityNode_ResolveTarget(g_edi);
	g_esp += 4u;
}

void PlayerStandInEntityNode_Update_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNode_Update(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_Initialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNode_Initialize(g_eax, g_ecx, g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_SyncGameObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNode_SyncGameObject(g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeDrawMarker_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeDrawMarker(g_eax, g_ecx, g_esi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNode_StateMachine(g_ebx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_Register_entry(void)
{
	PlayerStandInEntityNode_Register(ARG32(0));
	g_esp += 4u;
}

void SpawnGroupNodeSendStateToMembers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpawnGroupNodeSendStateToMembers(g_ebx, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EmitterGetAttachedEntity_entry(void)
{
	g_eax = EmitterGetAttachedEntity(ARG32(1));
	g_esp += 4u;
}

void SpawnGroupNodeHasSpawnedAll_entry(void)
{
	g_eax = SpawnGroupNodeHasSpawnedAll(ARG32(0));
	g_esp += 4u;
}

void SpawnGroupNodeHasNoneAlive_entry(void)
{
	g_eax = SpawnGroupNodeHasNoneAlive(ARG32(0));
	g_esp += 4u;
}

void SpawnGroupNodeCountAlive_entry(void)
{
	g_eax = SpawnGroupNodeCountAlive(ARG32(0));
	g_esp += 4u;
}

void SpawnGroupNodeCreatePoints_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	SpawnGroupNodeCreatePoints(g_ebx, g_esi, ARG32(0), &eax_out, &ebp_out, &edi_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void SpawnGroupNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNode_Load(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNodeUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNodeUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNodeUpdateFromHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNodeUpdateFromHandle(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpawnGroupNodeInitialize(g_eax, g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNode_Register_entry(void)
{
	SpawnGroupNode_Register(ARG32(0));
	g_esp += 4u;
}

void WaterNodeInitSounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeInitSounds();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyWaterNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SkyWaterNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNode_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeGetKind_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	WaterNodeGetKind(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void WaterPlayRandomSplash_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterPlayRandomSplash(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterPlayBulletHitSound_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterPlayBulletHitSound(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodesUpdateWithThunder_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNodesUpdateWithThunder(g_ecx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeFindObjectAtPoint_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	WaterNodeFindObjectAtPoint(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void WaterObjectsRebuild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterObjectsRebuild(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeSetSharedObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeSetSharedObjects(g_ebx, g_ebp, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeApplyState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeApplyState(g_eax, g_ebx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNode_Load(g_esi, g_edi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_Register_entry(void)
{
	WaterNode_Register(ARG32(0));
	g_esp += 4u;
}

void PathNodeCopy_entry(void)
{
	PathNodeCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathNodeSearchReset_entry(void)
{
	PathNodeSearchReset();
	g_esp += 4u;
}

void PathRouteCutAfterNode_entry(void)
{
	PathRouteCutAfterNode(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void NodeHasNoActiveNeighbor_entry(void)
{
	g_eax = NodeHasNoActiveNeighbor(ARG32(0));
	g_esp += 4u;
}

void NodeDistanceXZ_entry(void)
{
	x87_push(NodeDistanceXZ(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void NodeListComputeDistances_entry(void)
{
	NodeListComputeDistances(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeCompare_entry(void)
{
	g_eax = NodeCompare(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathAddNode_entry(void)
{
	g_eax = PathAddNode(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeGetPosition_entry(void)
{
	g_eax = NodeGetPosition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathNodeFindByObjectAndIndex_entry(void)
{
	g_eax = PathNodeFindByObjectAndIndex(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathFindRouteCopyToEntity_entry(void)
{
	PathFindRouteCopyToEntity(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathNodeReset_entry(void)
{
	PathNodeReset();
	g_esp += 4u;
}

void NearestNeighborIndexAdd_entry(void)
{
	NearestNeighborIndexAdd(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathNodeGraphBuild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PathNodeGraphBuild();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathRouteFindFirstNeighbourOf_entry(void)
{
	g_eax = PathRouteFindFirstNeighbourOf(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PathRouteShorten_entry(void)
{
	PathRouteShorten(ARG32(0));
	g_esp += 4u;
}

void PathFindNodeRoute_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathFindNodeRoute(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SkyNodeInitialize(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SkyNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SkyNode_Load(g_ebx, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkyNode_Register_entry(void)
{
	SkyNode_Register(ARG32(0));
	g_esp += 4u;
}

void SkyNodeRender_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	SkyNodeRender(g_ebx, ARG32(0), ARG32(1), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void SkyNodesRender_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SkyNodesRender(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNodeInitialize_entry(void)
{
	CameraNodeInitialize(g_eax, g_ecx, g_esi, ARG32(0));
	g_esp += 4u;
}

void CameraNodeSetState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraNodeSetState(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraNode_Load(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNode_Register_entry(void)
{
	CameraNode_Register(ARG32(0));
	g_esp += 4u;
}

void CameraNodesBuildWorldTransforms_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraNodesBuildWorldTransforms();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeLoadVcObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeLoadVcObject(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightNodeUpdateQuadtree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightNodeUpdateQuadtree(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LightNode_StateMachine(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightNode_Register_entry(void)
{
	LightNode_Register(ARG32(0));
	g_esp += 4u;
}

void SceneObjectSetChildrenVisibleFlag_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectSetChildrenVisibleFlag(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetChildrenCollisionFlag_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectSetChildrenCollisionFlag(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNodeCreateSceneNodes_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	ModelNodeCreateSceneNodes(g_ebp, g_edi, ARG32(0), ARG32(1), &ebx_out, &esi_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void ModelNodeSetScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelNodeSetScene(g_ebx, g_ebp, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNodeRecreateScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelNodeRecreateScene(g_eax, g_ebx, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNode_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNode_Load(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNode_Register_entry(void)
{
	ModelNode_Register(ARG32(0));
	g_esp += 4u;
}

void KeyValCountersNodeUpdate_entry(void)
{
	g_eax = KeyValCountersNodeUpdate(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void KeyValCountersNodeInitialize_entry(void)
{
	KeyValCountersNodeInitialize(g_eax, g_ecx, g_ebx, ARG32(0));
	g_esp += 4u;
}

void KeyValCountersNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = KeyValCountersNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KeyValCountersNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = KeyValCountersNode_Load(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void KeyValCountersNode_Register_entry(void)
{
	KeyValCountersNode_Register(ARG32(0));
	g_esp += 4u;
}

void CosmeticUnitCreate_entry(void)
{
	g_eax = CosmeticUnitCreate(g_eax, g_ecx, g_ebx, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CosmeticUnitSpawn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CosmeticUnitSpawn(g_eax, g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansNode_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansNode_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectChangeFlagsFromBool_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectChangeFlagsFromBool(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectUpdateCosmeticUnits_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectUpdateCosmeticUnits(g_ecx, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNodeCreateCivilian_entry(void)
{
	uint32_t ebx_kept = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	CiviliansNodeCreateCivilian(g_eax, g_ebx, ARG32(0), &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void CiviliansNodeUpdateEntryBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeUpdateEntryBounds(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeInitialize(g_eax, g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNodeDrawOutlines_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeDrawOutlines(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNodeSetState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeSetState(g_eax, g_ecx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansNode_StateMachine(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansNode_Load(g_ebx, g_esi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_Register_entry(void)
{
	CiviliansNode_Register(ARG32(0));
	g_esp += 4u;
}

void RawBlockNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RawBlockNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RawBlockNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RawBlockNode_Load(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RawBlockNode_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RawBlockNode_Collect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RawBlockNode_Register_entry(void)
{
	RawBlockNode_Register(ARG32(0));
	g_esp += 4u;
}

void NodeCreateChildGameObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	g_edi = NodeCreateChildGameObject(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_esp += 4u;
}

void NodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeInit(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeRender_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeRender(g_ebx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeTransformSave_entry(void)
{
	NodeTransformSave(g_eax);
	g_esp += 4u;
}

void NodeHandleMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeHandleMessage(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeRead_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeRead(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeClassRegister_entry(void)
{
	NodeClassRegister(ARG32(0));
	g_esp += 4u;
}

void CollisionVolumeNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CollisionVolumeNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionVolumeNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CollisionVolumeNode_Load(g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionVolumeNode_Register_entry(void)
{
	CollisionVolumeNode_Register(ARG32(0));
	g_esp += 4u;
}

void BoxVolumeNodeStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BoxVolumeNodeStart(g_eax, g_ebx, g_ebp, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoundsSetFromSize_entry(void)
{
	BoundsSetFromSize(ARG32(0));
	g_esp += 4u;
}

void BoxVolumeNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BoxVolumeNodeDraw(g_eax, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoxVolumeNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = BoxVolumeNode_StateMachine(g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoxVolumeNode_Register_entry(void)
{
	BoxVolumeNode_Register(ARG32(0));
	g_esp += 4u;
}

void BoxVolumeNodeCornerMoved_entry(void)
{
	BoxVolumeNodeCornerMoved(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SoundNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundNode_Load(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundNodeDrawRangeOutline_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundNodeDrawRangeOutline(g_ebx, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundNodeApplyState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundNodeApplyState(g_eax, g_ecx, g_edx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundNode_Register_entry(void)
{
	SoundNode_Register(ARG32(0));
	g_esp += 4u;
}

void EffectNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectNodeInitialize(g_eax, g_ebx, g_ebp, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNodeApplyState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectNodeApplyState(g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EffectNode_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EffectNode_Load(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNode_Register_entry(void)
{
	EffectNode_Register(ARG32(0));
	g_esp += 4u;
}

void PointNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PointNode_Load(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PointNodeSetSpawnGroupPoint_entry(void)
{
	PointNodeSetSpawnGroupPoint(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PointNodeSetBoxCorner_entry(void)
{
	PointNodeSetBoxCorner(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PointNodeSetControlPoint_entry(void)
{
	PointNodeSetControlPoint(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PointNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PointNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PointNode_Register_entry(void)
{
	PointNode_Register(ARG32(0));
	g_esp += 4u;
}

void SceneObjectNodeDrawBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectNodeDrawBounds(g_eax, g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectNode_Load(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectNode_Register_entry(void)
{
	SceneObjectNode_Register(ARG32(0));
	g_esp += 4u;
}

void NodeSetVCObjectFromName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeSetVCObjectFromName(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MSONNodeApplySetStateMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MSONNodeApplySetStateMessage(g_eax, g_ecx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AnimationNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AnimationNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AnimationNode_Register_entry(void)
{
	AnimationNode_Register(ARG32(0));
	g_esp += 4u;
}

void MSONLineNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MSONLineNodeDraw(g_eax, g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MSONLineNodeUpdateChildTransforms_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MSONLineNodeUpdateChildTransforms(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HelperNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HelperNode_Load(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_LoadTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HelperNode_LoadTail(g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_Register_entry(void)
{
	HelperNode_Register(ARG32(0));
	g_esp += 4u;
}

void PlayerStandInMSONodeSetLinkedObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeSetLinkedObject(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeGetLinkedObject_entry(void)
{
	g_eax = PlayerStandInMSONodeGetLinkedObject(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerStandInMSONodeUnloadLinkedObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONodeUnloadLinkedObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeReleaseResources_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeReleaseResources(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeSetState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeSetState(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeSetStateOnClassChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeSetStateOnClassChild(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeSetChildState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeSetChildState(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeInitialize(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeDrawMarker_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeDrawMarker(g_eax, g_edx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeApplyState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeApplyState(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONode_StateMachine(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONode_Load(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONode_Register_entry(void)
{
	PlayerStandInMSONode_Register(ARG32(0));
	g_esp += 4u;
}

void FolderNodeDrawLabel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FolderNodeDrawLabel(g_eax, g_edx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FolderNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FolderNode_Load(g_ebx, g_ebp, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FolderNode_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_Register_entry(void)
{
	FolderNode_Register(ARG32(0));
	g_esp += 4u;
}
