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

/* Destroys a CinemaNode: its subtree (NodeDestroySubtree) and its events, with the text a text event
   owns; no cinema is playing after (CinemaPlaying 0). */
void CinemaNodeDestroy(uint32_t eax, uint32_t edx, uint32_t node)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_node = 0;

	saved_node = node;
	NodeDestroySubtree(eax, &ignored, &edx);
	edi = saved_node + 0xD0u;
	ListGetFirst(edi, &eax_2, &ignored_2);
	esi = eax_2;
	if (esi == 0u)
	{
		ListClear(edx, edi);
		CinemaPlaying = 0u;
		return;
	}
	do
	{
		if (MEM32(esi) == 2u)
		{
			g_edx = edx;
			x86_call(crt_free, 0x00016BAFu, 1, MEM32(esi + 0x10u));
			edx = g_edx;
		}
		g_edx = edx;
		x86_call(crt_free, 0x00016BB8u, 1, esi);
		edx = g_edx;
		edx = ListRemoveCurrent(edx, edi);
		ListGetFirst(edi, &eax_2, &ignored_2);
		esi = eax_2;
	} while (esi != 0u);
	ListClear(edx, edi);
	CinemaPlaying = 0u;
}

/* Reads an object of the CinemaNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CinemaNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	ebx = version;
	edi = file;
	g_esp = g_esp - 0x1Cu;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	MEM32(g_esp + 0x14u) = esi_2;
	if (esi_2 == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	if (esi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi_2, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 4u) = eax;
		ebp_2 = eax;
	}
	else
		ebp_2 = GameObjectLastObject;
	vcFileReadU32(edi, ebp_2 + 0xE0u);
	vcFileReadU32(edi, ebp_2 + 0xE4u);
	vcFileReadU32(edi, ebp_2 + 0xE8u);
	vcFileReadU32(edi, ebp_2 + 0xECu);
	vcFileReadU32(edi, ebp_2 + 0xF4u);
	vcFileReadU32(edi, g_esp + 0x10u);
	edx = g_edx;
	eax = MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0xCu) = 0u;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x1Cu;
		return esi_2;
	}
	for (;;)
	{
		g_edx = edx;
		x86_call(crt_malloc, 0x00016CB7u, 1, 0x3Cu);
		eax = g_eax;
		edx = g_edx;
		esi_2 = eax;
		ListAppend(edx, ebp_2 + 0xD0u, esi_2);
		vcFileReadU32(edi, esi_2);
		eax = esi_2 + 4u;
		MEM32(g_esp + 8u) = eax;
		if ((int32_t)ebx < 4)
			MEM32(eax) = 0u;
		else
			vcFileReadU32(edi, eax);
		eax = esi_2 + 0x10u;
		MEM32(g_esp + 0x18u) = eax;
		vcFileReadU32(edi, eax);
		ebp_2 = esi_2 + 0x14u;
		vcFileReadU32(edi, ebp_2);
		vcFileReadU32(edi, esi_2 + 0x18u);
		vcFileReadU32(edi, esi_2 + 0x1Cu);
		vcFileReadU32(edi, esi_2 + 0x20u);
		vcFileReadU32(edi, esi_2 + 0x24u);
		MEM32(esi_2 + 0x28u) = 0u;
		GameObjectLoad(edi, &eax, &edx);
		MEM32(esi_2 + 8u) = eax;
		if ((int32_t)ebx <= 1)
			MEM32(esi_2 + 0xCu) = 0u;
		else
		{
			GameObjectLoad(edi, &eax, &edx);
			MEM32(esi_2 + 0xCu) = eax;
		}
		eax = MEM32(g_esp + 0x14u);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored, &edx);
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
			g_edx = edx;
			x86_call(crt_malloc, 0x00016D90u, 1, 0x120u);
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
					vcStringManagerGetText(eax, stack, &eax, &ignored, &ignored_2);
					if (eax == 0u)
						eax = g_esp + 3u;
					x86_call(crt_strncpy, 0x00016DDEu, 3, esi_2, eax, 0xFEu);
				}
				else
					vcFileReadBytes(edi, esi_2, 0xFFu);
				vcFileReadRect(edi, esi_2 + 0x100u);
				vcFileReadU32(edi, esi_2 + 0x110u);
				vcFileReadU32(edi, esi_2 + 0x114u);
				vcFileReadU32(edi, esi_2 + 0x118u);
				ebp_2 = esi_2 + 0x11Cu;
				vcFileReadU32(edi, ebp_2);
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
	g_esp = g_esp + 0x1Cu;
	return esi_2;
}

/* Collects what an object of the CinemaNode type refers to that has to be saved (GameObjectCollect). */
uint32_t CinemaNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &ignored, &ignored_2, &ignored_3);
	return Node_Collect(esi, saved_changed);
}

/* Starts a cinema: sets end_time to the latest of its events', clears the done of the actions its events
   run, time to 0 and playing to 1, makes it CinemaPlaying, stops the pads' rumble and vibration, and
   takes the first player's camera out of view modes 3 to 5. */
void CinemaNodeBegin(uint32_t cinema_handle)
{
	uint32_t cinema_node = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	ebx = cinema_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		cinema_node = eax;
	}
	else
		cinema_node = GameObjectLastObject;
	edi = cinema_node + 0xD0u;
	ebp = 0u;
	CinemaNode_end_time(cinema_node) = 0;
	ListGetFirst(edi, &eax, &ignored);
	if (eax != 0u)
	{
		do
		{
			ecx = MEM32(eax + 0x24u);
			if (CinemaNode_end_time(cinema_node) < (int32_t)ecx)
				CinemaNode_end_time(cinema_node) = ecx;
			if (MEM32(eax) == 4u)
				GameObjectResetFlagWord(MEM32(eax + 0xCu));
			ListGetNext(edi, &eax, &ignored);
		} while (eax != ebp);
	}
	CinemaNode_time(cinema_node) = ebp;
	CinemaNode_previous_time(cinema_node) = ebp;
	MEM32(cinema_node + 0xF0u) = ebp;
	CinemaNode_playing(cinema_node) = 1u;
	CinemaPlaying = ebx;
	vcPadRumbleStopAll(&ignored_3, &ignored_2);
	vcPadSetVibrationEnabled(ebp, &ignored_3, &ignored, &ignored_2);
	ecx = Players(0);
	if (ecx == ebp)
		return;
	if (ecx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ecx, &eax, &ignored, &ignored_2);
		ecx = Players(0);
	}
	else
		eax = GameObjectLastObject;
	if (eax == ebp)
		return;
	if (ecx != GameObjectLastHandle)
		GameObjectFromHandle(ecx, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	eax += 0x50u;
	if (eax != ebp)
	{
		ecx = MEM32(eax + 4u);
		if (ecx == 3u || ecx == 5u || ecx == 4u)
			PlayerCameraSetMode(eax, ebp, &ignored_3, &ebx, &ebp, &cinema_node, &edi);
	}
}

/* Ends a cinema that is playing: turns off the node of each event, puts the splines, paths and links
   among them back to their start, clears the actions' done and the events' active, and playing, time and
   CinemaPlaying; the pads vibrate again. */
uint32_t CinemaNodeEnd(uint32_t cinema_handle)
{
	uint32_t cinema_node = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = cinema_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &cinema_node, &ignored, &ignored_2);
	else
		cinema_node = GameObjectLastObject;
	ebp = 0u;
	if (CinemaNode_playing(cinema_node) == 0u)
		return cinema_node;
	ebx = cinema_node + 0xD0u;
	esi = CinemaNode_flags(cinema_node) & ~2u;
	CinemaNode_time(cinema_node) = ebp;
	CinemaNode_playing(cinema_node) = ebp;
	CinemaNode_flags(cinema_node) = esi;
	ListGetFirst(ebx, &eax, &ignored);
	edi = eax;
	if (edi == ebp)
	{
		ecx = VibrationOn;
		CinemaPlaying = ebp;
		vcPadSetVibrationEnabled(ecx, &eax, &ignored, &ignored_2);
		return eax;
	}
	do
	{
		eax = MEM32(edi);
		if (eax != 1u)
		{
			if (eax == 4u)
				GameObjectResetFlagWord(MEM32(edi + 0xCu));
		}
		else
		{
			esi = MEM32(edi + 8u);
			if (esi != ebp)
			{
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				if (MEM32(eax + 0xC8u) != 2u)
					GameObjectSendSetOrToggleState(esi, 2u, &ignored_3, &esi);
				eax = ((int32_t)esi >> 11) & 0x7Fu;
				if (eax != 0xEu)
				{
					if (eax != 9u)
					{
						if (eax == 0x12u)
							LinkNodeRestart(esi);
					}
					else
						SplineNodeRestart(esi);
				}
				else
					PathNodeRestart(esi);
			}
		}
		MEM32(edi + 0x28u) = ebp;
		ListGetNext(ebx, &eax, &ignored);
		edi = eax;
	} while (edi != ebp);
	ecx = VibrationOn;
	CinemaPlaying = ebp;
	vcPadSetVibrationEnabled(ecx, &eax, &ignored, &ignored_2);
	return eax;
}

/* Hands back a cinema's events (CinemaNode.events); the skip and the main loop read time and end_time
   from just after it. */
uint32_t CinemaNodeEventListFromHandle(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		eax += 0xD0u;
		return eax;
	}
	return GameObjectLastObject + 0xD0u;
}

/* Draws what the cinemas playing have on screen: for each active event, a text event's words in a strip
   60 pixels high at the bottom of the screen, and a fade or letterbox event's screen element. */
void CinemaNodesDraw(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			*p_ecx = MEM32(eax + 0xECu);
			if (*p_ecx != 0u)
			{
				edi = eax + 0xD0u;
				ListGetFirst(edi, &eax, p_ecx);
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
									ScreenElementSendDraw(MEM32(eax + 0x10u), 0u, &ignored_3, &esi);
							}
							else
							{
								esi = MEM32(eax + 0x10u);
								vcRectCopy(g_esp, vcScreenRect_VA);
								MEM32(g_esp + 4u) = MEM32(g_esp + 0xCu) - 0x3Cu;
								x86_call(vcTextSetSize_entry, 0x000171F2u, 1, float_to_bits((float)(double)(int32_t)MEM32(esi + 0x118u)));
								x87_pop();
								vcTextDrawInRect(g_esp, MEM32(esi + 0x11Cu), esi, 3u, 0u);
								x86_call(vcTextSetSize_entry, 0x00017214u, 1, 0xBF800000u);
								x87_pop();
							}
						}
						ListGetNext(edi, &eax, p_ecx);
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

/* Whether any CinemaNode is waiting to begin on its first update (flags bit 1), as an opening cinema
   does. */
uint32_t CinemaNodeAnyAutoStart(void)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = MEM32(GameObjectFamilies(11) + 0x54u);
	ebp = MEM32(esi + 0x28u);
	edi = 0u;
	if ((int32_t)ebp <= 0)
		return 0u;
	for (;;)
	{
		eax = MEM32((MEM32(esi) + 0x1Cu) * edi + MEM32(esi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if ((int8_t)(MEM8(eax + 0xF4u) & 1u) > 0)
				break;
		}
		edi++;
		if ((int32_t)ebp <= (int32_t)edi)
			return 0u;
	}
	return 1u;
}

/* A CinemaNode's update: begins it if its flags ask; while playing, time goes on 33 a frame and each
   event whose window it enters or leaves turns its node on or off, makes or destroys a ScreenFadeElement
   or LetterboxElement, or sends its action 9000 once. Past end_time it ends (CinemaNodeEnd). */
uint32_t CinemaNodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t cinema_node = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, time = 0;
	uint32_t stack = 0, stack_200000 = 0;

	g_esp = g_esp - 0x38u;
	stack_200000 = entry;
	cinema_node = object;
	esi = MEM32(stack_200000);
	stack_200000 = esi;
	if (EditorModeOn == 0u && (MEM8(CinemaNode_flags_VA(cinema_node)) & 1u) != 0u)
	{
		CinemaNodeRunning = 1u;
		CinemaNodeBegin(esi);
		CinemaNode_flags(cinema_node) &= ~1u;
	}
	eax = CinemaNode_playing(cinema_node);
	ecx = CinemaNode_time(cinema_node);
	CinemaNode_previous_time(cinema_node) = ecx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	ecx += 0x21u;
	CinemaNode_time(cinema_node) = ecx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	if (CinemaNode_end_time(cinema_node) < (int32_t)ecx)
	{
		if (eax == 0u)
		{
			g_esp = g_esp + 0x38u;
			return eax;
		}
		eax = CinemaNodeEnd(esi);
		CinemaNodeRunning = 0u;
		g_esp = g_esp + 0x38u;
		return eax;
	}
	edi = cinema_node + 0xD0u;
	ListGetFirst(edi, &eax, &ignored);
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x38u;
		return eax;
	}
	do
	{
		time = CinemaNode_time(cinema_node);
		eax = MEM32(esi + 0x28u);
		ebp = eax;
		if ((int32_t)time < (int32_t)MEM32(esi + 0x20u) || (int32_t)MEM32(esi + 0x24u) < (int32_t)time)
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
								GameObjectSendMessage(0x2328u, stack_200000, MEM32(esi + 0xCu), 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
						}
					}
					else if (ebp != eax)
					{
						if (ebp != 1u)
						{
							eax = MEM32(esi + 0x10u);
							if (eax != 0u)
								GameObjectDestroy(eax, &ignored_2, &ignored, &ignored_3);
							MEM32(esi + 0x10u) = 0u;
						}
						else
						{
							stack = g_esp + 0x1Cu;
							x86_rep_stos32(g_esp + 0x1Cu, 0u, 7u);
							vcRectCopy(stack, vcScreenRect_VA);
							GameObjectCreate(0xCu, 0x15u, g_esp + 0x1Cu, 0x1Cu, &eax, &ignored, &ignored_3);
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
							GameObjectDestroy(eax, &ignored_2, &ignored, &ignored_3);
						MEM32(esi + 0x10u) = 0u;
					}
					else
					{
						stack = g_esp;
						x86_rep_stos32(g_esp, 0u, 7u);
						vcRectCopy(stack, vcScreenRect_VA);
						GameObjectCreate(0xCu, 0x18u, g_esp, 0x1Cu, &eax, &ignored, &ignored_3);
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
						ScreenFadeElementSet(eax, MEM32(esi + 0x14u), MEM32(esi + 0x18u), MEM32(esi + 0x24u) - MEM32(esi + 0x20u));
					}
				}
			}
			else
			{
				ecx = MEM32(esi + 8u);
				if (ecx != 0u && ebp != eax)
				{
					if (ebp != 1u)
						GameObjectSendSetOrToggleState(ecx, 2u, &ignored_2, &esi);
					else
						GameObjectSendSetOrToggleState(ecx, ebp, &ignored_2, &esi);
				}
			}
			MEM32(esi + 0x28u) = ebp;
			edi = cinema_node + 0xD0u;
		}
		ListGetNext(edi, &eax, &ignored);
		esi = eax;
	} while (esi != 0u);
	g_esp = g_esp + 0x38u;
	return eax;
}

/* A CinemaNode's start: copies the template, empties its events, clears time, end_time, playing and
   flags, sets previous_time to -1 and installs CinemaNodeUpdate as its update. */
void CinemaNodeInit(uint32_t data, uint32_t handle, uint32_t object, uint32_t entry)
{
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
	ListInit(object + 0xD0u);
	CinemaNode_time(object) = 0;
	CinemaNode_end_time(object) = 0;
	CinemaNode_playing(object) = 0u;
	CinemaNode_flags(object) = 0u;
	CinemaNode_previous_time(object) = -1;
	MEM32(saved_entry + 8u) = CinemaNodeUpdate_VA;
	Node_flags(object) |= 0x100u;
}

/* The CinemaNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CinemaNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_handle = 0, saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
			return 1u;
		}
		if (id == 0x2AF9u)
			return 1u;
		if (id != 0x2AFAu)
		{
			if (id != 0xFFFAu)
				return 0u;
			CinemaNodeDestroy(handle, game_object_entry, object);
			return 1u;
		}
		NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
		saved_handle = handle;
		if (MEM32(saved_object + 0xC8u) != 1u)
		{
			CinemaNodeEnd(saved_handle);
			return 1u;
		}
		CinemaNodeBegin(saved_handle);
		return 1u;
	}
	CinemaNodeInit(data, handle, object, game_object_entry);
	return 1u;
}

/* Registers the CinemaNode type (Node 17), the levels' "new cinema", "opening cine", "closing cine":
   fills its GameObjectType and stores it in its family. */
void CinemaNode_Register(uint32_t family)
{
	GameObjectType_size(CinemaNodeType_VA) = 0xF8u;
	GameObjectType_startup(CinemaNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(CinemaNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(CinemaNodeType_VA) = CinemaNode_StateMachine_VA;
	GameObjectType_load(CinemaNodeType_VA) = CinemaNode_Load_VA;
	GameObjectType_collect(CinemaNodeType_VA) = CinemaNode_Collect_VA;
	GameObjectType_version(CinemaNodeType_VA) = 5u;
	GameObjectType_flags(CinemaNodeType_VA) = 0u;
	GameObjectFamily_types(family)[17] = CinemaNodeType_VA;
}

/* A TerrainNode's start: takes the terrain, makes it collidable as ground, records the node as the
   level's (LevelTerrainNode) and clears the decals. */
void TerrainNodeInit(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t argument = 0, eax = 0, terrain = 0;
	uint32_t saved_terrain = 0;

	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if ((int32_t)argument <= 0)
	{
		terrain = TerrainNode_terrain(node);
		if (terrain != 0u)
		{
			saved_terrain = terrain;
			TerrainDecalsReset(saved_terrain);
		}
		return;
	}
	eax = vcObjectAddRef(argument);
	TerrainNode_terrain(node) = eax;
	if (eax != 0u)
		vcSceneObjectSetCollisionGroups(eax, 2u);
	LevelTerrainNode = handle;
	terrain = TerrainNode_terrain(node);
	if (terrain != 0u)
	{
		saved_terrain = terrain;
		TerrainDecalsReset(saved_terrain);
	}
}

/* The TerrainNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TerrainNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, terrain_node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		TerrainNodeInit(handle, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF8u)
	{
		GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
		return 1u;
	}
	if (id == 0x2AFAu)
	{
		NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
		return 1u;
	}
	if (id == 0x2AFBu)
	{
		MEM32(data) = TerrainNode_terrain(object);
		return 1u;
	}
	if (id != 0x2AF9u)
	{
		if (id == 0xF006u)
		{
			MEM32(data) = TerrainNode_terrain(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_3);
		if (LevelTerrainNode == handle)
			LevelTerrainNode = 0u;
		vcObjectRelease(MEM32(saved_object + 0xD0u));
		return 1u;
	}
	terrain_node = object;
	SceneObjectSetTransform(TerrainNode_terrain(terrain_node), terrain_node + 0x88u, terrain_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the TerrainNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t TerrainNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 == GameObjectLastHandle)
	{
		esi_2 = GameObjectLastObject;
		eax = vcObjectLoad(ebx);
		MEM32(esi_2 + 0xD0u) = eax;
		vcSceneObjectChangeFlags(eax, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(MEM32(esi_2 + 0xD0u), 2u);
		esi_2 = MEM32(esi_2 + 0xD0u);
		LevelTerrainNode = edi_2;
		if (esi_2 != 0u)
			TerrainDecalsReset(esi_2);
		return edi_2;
	}
	GameObjectFromHandle(edi_2, &eax, &ignored, &ignored_2);
	esi_2 = eax;
	eax = vcObjectLoad(ebx);
	MEM32(esi_2 + 0xD0u) = eax;
	vcSceneObjectChangeFlags(eax, 0u, 0x14u);
	vcSceneObjectSetCollisionGroups(MEM32(esi_2 + 0xD0u), 2u);
	esi_2 = MEM32(esi_2 + 0xD0u);
	LevelTerrainNode = edi_2;
	if (esi_2 != 0u)
		TerrainDecalsReset(esi_2);
	return edi_2;
}

/* Collects a node (Node_Collect) and the vcObject it holds at +0xD0 (vcObjectCollectChanged), returning
   the two results ORed. The Collect of LightNode, TerrainNode and EffectNode. */
uint32_t NodeCollectVcObject(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_changed;
	eax = Node_Collect(edi, esi);
	edi = eax;
	eax = vcObjectCollectChanged(MEM32(ebx + 0xD0u), esi);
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
	GameObjectType_startup(TerrainNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(TerrainNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(TerrainNodeType_VA) = TerrainNode_StateMachine_VA;
	GameObjectType_load(TerrainNodeType_VA) = TerrainNode_Load_VA;
	GameObjectType_collect(TerrainNodeType_VA) = NodeCollectVcObject_VA;
	GameObjectFamily_types(family)[11] = TerrainNodeType_VA;
}

/* Draws the level's terrain (LevelTerrainNode), as a wireframe when asked. */
void LevelTerrainDraw(uint32_t draw_view, uint32_t use_flat_color, uint32_t draw_flags, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ignored = 0, ignored_2 = 0, terrain_node = 0;
	uint32_t saved_draw_flags = 0, saved_use_flat_color = 0, saved_draw_view = 0;

	saved_draw_view = draw_view;
	saved_use_flat_color = use_flat_color;
	saved_draw_flags = draw_flags;
	*p_eax = LevelTerrainNode;
	if (*p_eax == 0u)
	{
		return;
	}
	if (*p_eax != GameObjectLastHandle)
		GameObjectFromHandle(*p_eax, &terrain_node, &ignored, &ignored_2);
	else
		terrain_node = GameObjectLastObject;
	*p_eax = TerrainNode_terrain(terrain_node);
	if (*p_eax == 0u)
	{
		return;
	}
	if (saved_use_flat_color != 0u)
	{
		TerrainDrawWireframe(*p_esi, *p_eax, saved_draw_view, 0xFFF5F5F5u, p_eax, p_edi);
		return;
	}
	vcObjectDrawWithTrail(*p_eax, saved_draw_view, saved_draw_flags, p_eax, p_esi);
}

/* The height of the level's terrain under a point; the no-height value without a terrain. */
void LevelTerrainGetHeight(uint32_t point, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, double *p_f0)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, terrain_node = 0;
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
		GameObjectFromHandle(eax, &terrain_node, &ignored, &ignored_2);
	else
		terrain_node = GameObjectLastObject;
	if (terrain_node != 0u)
	{
		*p_eax = eax;
		*p_f0 = f0_2;
		TerrainGetHeightAtPoint(TerrainNode_terrain(terrain_node), saved_point, 0u, p_eax, p_ebx, p_ebp, p_esi, p_f0);
		return;
	}
	f0 = 0.0f;
	*p_eax = terrain_node;
	*p_f0 = f0;
}

/* The level's terrain itself (the vc object LevelTerrainNode holds); 0 when the level has none. */
uint32_t LevelTerrainGetObject(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, terrain_node = 0;

	eax = LevelTerrainNode;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &terrain_node, &ignored, &ignored_2);
	else
		terrain_node = GameObjectLastObject;
	if (terrain_node != 0u)
		return TerrainNode_terrain(terrain_node);
	return terrain_node;
}

/* Initializes the Node family and registers all its types and classes. */
void NodeFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(NodeFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(NodeFamily_VA) = NodeText_VA;
	GameObjectFamily_startup(NodeFamily_VA) = 0u;
	GameObjectFamily_shutdown(NodeFamily_VA) = 0u;
	GameObjectFamily_version(NodeFamily_VA) = 0u;
	GameObjectFamily_type_count(NodeFamily_VA) = 0x1Au;
	FolderNode_Register(NodeFamily_VA);
	PlayerStandInEntityNode_Register(NodeFamily_VA);
	LightNode_Register(NodeFamily_VA);
	PlayerStandInMSONode_Register(NodeFamily_VA);
	HelperNode_Register(NodeFamily_VA);
	AnimationNode_Register(NodeFamily_VA);
	ModelNode_Register(NodeFamily_VA);
	SceneObjectNode_Register(NodeFamily_VA);
	CameraNode_Register(NodeFamily_VA);
	SplineNode_Register(NodeFamily_VA);
	PointNode_Register(NodeFamily_VA);
	TerrainNode_Register(NodeFamily_VA);
	EffectNode_Register(NodeFamily_VA);
	SkyNode_Register(NodeFamily_VA);
	PathNode_Register(NodeFamily_VA);
	SpawnGroupNode_Register(NodeFamily_VA);
	WaterNode_Register(NodeFamily_VA);
	CinemaNode_Register(NodeFamily_VA);
	LinkNode_Register(NodeFamily_VA);
	SoundNode_Register(NodeFamily_VA);
	BoxVolumeNode_Register(NodeFamily_VA);
	CollisionVolumeNode_Register(NodeFamily_VA);
	NodeClassRegister(NodeFamily_VA);
	RawBlockNode_Register(NodeFamily_VA);
	CiviliansNode_Register(NodeFamily_VA);
	KeyValCountersNode_Register(NodeFamily_VA);
	GameObjectRegisterFamily(0xBu, NodeFamily_VA, &ignored, &ignored_2);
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

/* Sets a node's state (1 on, 2 off), or swaps it when given 0. */
void NodeSetOrToggleState(uint32_t node_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, ignored = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, p_eax, &ignored, p_edx);
	else
		*p_eax = GameObjectLastObject;
	*p_ecx = MEM32(saved_data);
	if (*p_ecx != 0u)
	{
		Node_state(*p_eax) = *p_ecx;
		return;
	}
	*p_ecx = Node_state(*p_eax);
	if (*p_ecx == 1u)
	{
		Node_state(*p_eax) = 2;
		return;
	}
	if (*p_ecx != 2u)
	{
		return;
	}
	Node_state(*p_eax) = 1;
}

/* The state of the node of a handle (Node.state, +0xC8: 1 on, 2 off, 0 until set), 0 when there is no
   node. SpawnActionApply, OrientSpawnActionSpawn and SpawnStateTriggerUpdate read the spawned node's
   with it. */
uint32_t NodeGetState(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, node = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node == 0u)
		return 0u;
	return Node_state(node);
}

/* Collects what a node refers to that has to be saved (GameObjectCollect), for 16 of the 26 node types. */
uint32_t Node_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	eax = node_handle;
	ebx = 0u;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		esi = Node_first_child(node);
		if (esi == 0u)
			return ebx;
		ebp = saved_changed;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				node_2 = eax;
			}
			else
				node_2 = GameObjectLastObject;
			eax = GameObjectCollect(esi, ebp);
			esi = Node_next_sibling(node_2);
			ebx |= eax;
		} while (esi != 0u);
	}
	return ebx;
}

/* Takes a node out of its parent's list of children (first_child, next_sibling, previous_sibling). */
void NodeUnlinkFromParent(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, previous_sibling = 0;

	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, p_edx);
		node_2 = eax;
	}
	else
		node_2 = GameObjectLastObject;
	node = Node_parent(node_2);
	if ((node & 0x7C0000u) != 0x2C0000u)
	{
		*p_eax = node;
		return;
	}
	if (node != GameObjectLastHandle)
		GameObjectFromHandle(node, &node, &ignored, p_edx);
	else
		node = GameObjectLastObject;
	if (Node_first_child(node) == edi)
	{
		ecx = Node_previous_sibling(node_2);
		if (ecx == 0u)
			ecx = Node_next_sibling(node_2);
		Node_first_child(node) = ecx;
	}
	previous_sibling = Node_previous_sibling(node_2);
	if (previous_sibling != 0u)
	{
		if (previous_sibling != GameObjectLastHandle)
			GameObjectFromHandle(previous_sibling, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		*p_edx = Node_next_sibling(node_2);
		Node_next_sibling(node) = *p_edx;
	}
	node = Node_next_sibling(node_2);
	if (node == 0u)
	{
		*p_eax = node;
		return;
	}
	if (node == GameObjectLastHandle)
	{
		node = GameObjectLastObject;
		Node_previous_sibling(node) = Node_previous_sibling(node_2);
		*p_eax = node;
		return;
	}
	GameObjectFromHandle(node, &node, &ignored, p_edx);
	Node_previous_sibling(node) = Node_previous_sibling(node_2);
	*p_eax = node;
}

/* What a node does when it is destroyed: destroys its children, takes itself out of its parent's list
   (NodeUnlinkFromParent) and clears its parent, child and sibling links. */
void NodeDestroySubtree(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, node = 0;

	ebx = node_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, p_eax, &ignored, p_edx);
		node = *p_eax;
	}
	else
		node = GameObjectLastObject;
	edi = 0u;
	if (Node_first_child(node) != 0u)
	{
		do
		{
			GameObjectDestroy(Node_first_child(node), &ignored_2, &ignored, p_edx);
		} while (Node_first_child(node) != edi);
	}
	NodeUnlinkFromParent(ebx, p_eax, p_edx);
	Node_parent(node) = edi;
	Node_next_sibling(node) = edi;
	Node_previous_sibling(node) = edi;
	Node_first_child(node) = edi;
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
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	NodeSendMovedToSubtree(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_3, &ignored_2);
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
	GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi_2);
	g_esp = g_esp + 0x1Cu;
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
}

/* Reads a node from a level file: its name, flags, place and rotation, then its children, which it loads
   and hangs under it. */
void NodeLoad(uint32_t load_file, uint32_t load_type, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
	FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	ecx = g_esp + 0x6Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadMatrix(MEM32(g_esp), MEM32(g_esp + 4u));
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
	eax = GameObjectCreateInFile(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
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
	FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x7Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x4Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	g_esp = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x88u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadMatrix(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadMatrix(MEM32(g_esp), MEM32(g_esp + 4u));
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
		GameObjectLoad(MEM32(g_esp), &eax, &ignored_2);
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
		GameObjectAttachChild(ignored_2, MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 8u;
		if (ebx_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			GameObjectFromHandle(MEM32(g_esp), &ignored, &ignored_3, &ignored_2);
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

/* A link's step: turns its parent by its spin, if it has one, and moves target_param on by the target's
   speed, placing the parent there on the SplineNode (LinkNodeMoveAlongSpline) or PathNode
   (LinkNodeMoveAlongPath). */
uint32_t LinkNodeStep(uint32_t eax, uint32_t node)
{
	uint32_t eax_2 = 0, ecx = 0, target_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f0_2 = 0, t1 = 0;

	ecx = node + 0xE4u;
	if (!((double)LinkNode_angle_step(node)[0] < 0.0001f) || !(FLOAT_AT(ecx) > -0.0001f) || !((double)LinkNode_angle_step(node)[1] < 0.0001f) || !((double)LinkNode_angle_step(node)[1] > -0.0001f) || !((double)LinkNode_angle_step(node)[2] < 0.0001f))
		eax = GameObjectSetPlacement(Node_parent(node), ecx, 0u);
	else
	{
		f0 = (double)LinkNode_angle_step(node)[2];
		t1 = -0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 > t1))
			eax = GameObjectSetPlacement(Node_parent(node), ecx, 0u);
	}
	target_2 = LinkNode_target(node);
	if (target_2 == 0u)
		return eax;
	eax = ((int32_t)target_2 >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		eax_2 = GameObjectWrapOffsetInRange(target_2, 1u - x87_ftol(x87_round((double)LinkNode_target_param(node) * -1e+04)));
		stack = eax_2;
		f0 = (double)(int32_t)stack;
		LinkNode_target_param(node) = (float)f0;
		if (f0 >= 1e+04)
			LinkNode_target_param_BITS(node) = 0x461C3C00u;
		eax = LinkNodeMoveAlongSpline(LinkNode_target(node), Node_parent(node), x87_ftol((double)LinkNode_target_param(node)));
		LinkNode_target_param(node) = (float)x87_round((double)LinkNode_target_param(node) * 0.0001f);
		return eax;
	}
	if (eax != 0xEu)
		return eax;
	f0_2 = PathNodeStepFraction(target_2, LinkNode_target_param_BITS(node));
	stack = float_to_bits((float)f0_2);
	LinkNode_target_param(node) = (float)f0_2;
	return LinkNodeMoveAlongPath(LinkNode_target(node), Node_parent(node), stack);
}

/* A LinkNode's update: while it is on and has a parent, LinkNodeStep. */
uint32_t LinkNodeUpdate(uint32_t eax, uint32_t entry, uint32_t object)
{
	uint32_t node = 0;

	node = object;
	if ((uint32_t)Node_state(node) == 1u)
	{
		eax = Node_parent(node);
		if (eax != 0u)
		{
			eax = entry;
			eax = LinkNodeStep(eax, node);
		}
	}
	return eax;
}

/* A LinkNode's start: copies the template, takes the target from the start record, clears target_param,
   the saved angles and the spin, and installs LinkNodeUpdate. */
void LinkNodeInitialize(uint32_t handle, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t argument = 0, ecx = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
	ecx = 0u;
	LinkNode_target(node) = 0u;
	argument = NodeStart_argument(data);
	if ((int32_t)argument > 0)
		LinkNode_target(node) = argument;
	LinkNode_angle_step_BITS(node)[0] = ecx;
	LinkNode_angle_step_BITS(node)[1] = ecx;
	LinkNode_angle_step_BITS(node)[2] = ecx;
	LinkNode_parent_angles_BITS(node)[0] = ecx;
	LinkNode_parent_angles_BITS(node)[1] = ecx;
	LinkNode_parent_angles_BITS(node)[2] = ecx;
	LinkNode_target_param_BITS(node) = ecx;
	MEM32(saved_entry + 8u) = LinkNodeUpdate_VA;
	Node_flags(node) |= 0x40u;
}

/* Turns a link on or off (NodeSetOrToggleState); turned on, it keeps its parent's angles for
   LinkNodeRestart. */
void LinkNodeApplyState(uint32_t data, uint32_t node_handle, uint32_t node)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, node_2 = 0, parent = 0;

	NodeSetOrToggleState(node_handle, data, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 1u)
		return;
	parent = Node_parent(node);
	if (parent != GameObjectLastHandle)
		GameObjectFromHandle(parent, &node_2, &ignored_2, &ignored_3);
	else
		node_2 = GameObjectLastObject;
	LinkNode_parent_angles_BITS(node)[0] = Node_rotation_angles_BITS(node_2)[0];
	LinkNode_parent_angles_BITS(node)[1] = Node_rotation_angles_BITS(node_2)[1];
	LinkNode_parent_angles_BITS(node)[2] = Node_rotation_angles_BITS(node_2)[2];
}

/* The LinkNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LinkNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
			return 1u;
		}
		if (id == 0x2AF9u)
			return 1u;
		if (id == 0x2AFAu)
		{
			LinkNodeApplyState(data, handle, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_3);
		MEM32(saved_object + 0xD0u) = 0u;
		return 1u;
	}
	entry = game_object_entry;
	LinkNodeInitialize(handle, object, data, entry);
	return 1u;
}

/* Collects what an object of the LinkNode type refers to that has to be saved (GameObjectCollect). */
uint32_t LinkNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, link_node = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		link_node = eax;
	}
	else
		link_node = GameObjectLastObject;
	esi = saved_changed;
	eax = Node_Collect(edi, esi);
	edi = eax;
	eax = Node_Collect(LinkNode_target(link_node), esi);
	eax |= edi;
	return eax;
}

/* Puts a link back to its start: target_param to the target's start; with no spin its parent is placed
   there (LinkNodeStep), with one the parent is turned back to the angles saved when the link was turned
   on. */
void LinkNodeRestart(uint32_t node)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, link_node = 0, parent_2 = 0, target = 0;
	uint32_t stack = 0, stack_14 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = node;
	edi = stack_200000;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		link_node = eax;
	}
	else
		link_node = GameObjectLastObject;
	if (link_node == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	target = LinkNode_target(link_node);
	eax = ((int32_t)target >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		eax = SplineNodeGetMotion(target);
		LinkNode_target_param(link_node) = (float)x87_round((double)(int32_t)MEM32(eax + 0xCu) * 0.0001f);
	}
	else if (eax == 0xEu)
	{
		eax = NodeGetOwnPart(target);
		LinkNode_target_param_BITS(link_node) = MEM32(eax + 0x14u);
	}
	if ((double)LinkNode_angle_step(link_node)[0] < 0.0001f && (double)LinkNode_angle_step(link_node)[0] > -0.0001f && (double)LinkNode_angle_step(link_node)[1] < 0.0001f && (double)LinkNode_angle_step(link_node)[1] > -0.0001f && (double)LinkNode_angle_step(link_node)[2] < 0.0001f && (double)LinkNode_angle_step(link_node)[2] > -0.0001f)
	{
		LinkNodeStep(eax, link_node);
		g_esp = g_esp + 0xCu;
		return;
	}
	parent_2 = Node_parent(link_node);
	if (parent_2 == GameObjectLastHandle)
	{
		eax = GameObjectLastObject;
		stack_14 = eax + 0xACu;
		stack = link_node + 0xD8u;
		stack_200000 = g_esp;
		ebx = stack;
		ecx = stack_14;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		GameObjectSetPlacement(Node_parent(link_node), g_esp, 0u);
		g_esp = g_esp + 0xCu;
		return;
	}
	GameObjectFromHandle(parent_2, &eax, &ignored, &ignored_2);
	stack_14 = eax + 0xACu;
	stack = link_node + 0xD8u;
	stack_200000 = g_esp;
	ebx = stack;
	ecx = stack_14;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	GameObjectSetPlacement(Node_parent(link_node), g_esp, 0u);
	g_esp = g_esp + 0xCu;
}

/* Reads an object of the LinkNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LinkNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	ebx = version;
	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	GameObjectLoad(edi, &eax, &ignored_2);
	MEM32(esi_2 + 0xD0u) = eax;
	if ((int32_t)ebx < 1)
		LinkNodeRestart(ebp_2);
	else
		vcFileReadU32(edi, esi_2 + 0xD4u);
	if ((int32_t)ebx >= 2)
		FileReadTriples(edi, esi_2 + 0xE4u, 1u, &ignored_3, &ignored_2);
	if ((int32_t)ebx >= 3)
		FileReadTriples(edi, esi_2 + 0xD8u, 1u, &ignored_3, &ignored_2);
	return ebp_2;
}

/* Registers the LinkNode type (Node 18), the levels' "link" and "node link": fills its GameObjectType
   and stores it in its family. */
void LinkNode_Register(uint32_t family)
{
	GameObjectType_size(LinkNodeType_VA) = 0xF0u;
	GameObjectType_startup(LinkNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(LinkNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(LinkNodeType_VA) = LinkNode_StateMachine_VA;
	GameObjectType_load(LinkNodeType_VA) = LinkNode_Load_VA;
	GameObjectType_collect(LinkNodeType_VA) = LinkNode_Collect_VA;
	GameObjectType_version(LinkNodeType_VA) = 3u;
	GameObjectType_flags(LinkNodeType_VA) = 0u;
	GameObjectFamily_types(family)[18] = LinkNodeType_VA;
}

/* A SplineNode's update while it is on: its position along the spline goes on by its speed and wraps
   within its start and end (0 to 10000). */
uint32_t SplineNodeAdvance(uint32_t object)
{
	uint32_t edx = 0, position = 0, position_max = 0, position_min = 0, spline_node = 0;

	spline_node = object;
	if ((uint32_t)Node_state(spline_node) != 1u)
		return spline_node;
	edx = (uint32_t)SplineNode_position(spline_node) + SplineNode_position_step(spline_node);
	position_max = SplineNode_position_max(spline_node);
	SplineNode_position(spline_node) = edx;
	if ((int32_t)position_max < (int32_t)edx)
		SplineNode_position(spline_node) = SplineNode_position_min(spline_node) - position_max + edx;
	position = SplineNode_position(spline_node);
	position_min = SplineNode_position_min(spline_node);
	if ((int32_t)position < (int32_t)position_min)
		SplineNode_position(spline_node) = position_max - position_min + position;
	return spline_node;
}

/* Collects what an object of the SplineNode type refers to that has to be saved (GameObjectCollect). */
uint32_t SplineNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, spline_node = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		spline_node = eax;
	}
	else
		spline_node = GameObjectLastObject;
	esi = saved_changed;
	eax = Node_Collect(edi, esi);
	edi = eax;
	eax = vcObjectCollectChanged(SplineNode_spline_object(spline_node), esi);
	edi |= eax;
	eax = vcObjectCollectChanged(SplineNode_spline(spline_node), esi);
	eax |= edi;
	return eax;
}

/* Hands back a SplineNode's motion words (look-ahead, range, start position, position, speed,
   direction), 0 for no object. */
uint32_t SplineNodeGetMotion(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	eax += 0xD8u;
	return eax;
}

/* Puts a SplineNode's position along its spline back to its start position (CinemaNodeEnd). */
void SplineNodeRestart(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, spline_node = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &spline_node, &ignored, &ignored_2);
		SplineNode_position(spline_node) = SplineNode_start_position(spline_node);
		return;
	}
	spline_node = GameObjectLastObject;
	SplineNode_position(spline_node) = SplineNode_start_position(spline_node);
}

/* Makes a spline's PointNodes: one for each control point and one for each of its two handles. */
void SplineNodeCreateObjects(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t node_handle, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	bool L_03A544 = false;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, spline = 0, spline_object = 0, spline_object_2 = 0;
	uint32_t t1 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = node_handle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	spline_object = SplineNode_spline_object(edx);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0xDCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (spline_object != ecx && spline_object != 0u && (spline_object & ~0xFFFFFFu) == 0u)
	{
		ecx = spline_object;
		esi_2 = vcClassByType(spline_object >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((spline_object & 0xFFFFu) * 0x4Cu + MEM32(esi_2 + 0x6Cu));
	}
	spline = SplineNode_spline(edx);
	if (spline == ecx)
	{
		esi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x28u) = esi_2;
		L_03A544 = true;
	}
	if (L_03A544 || (spline != 0u && (spline & ~0xFFFFFFu) == 0u))
	{
		if (!L_03A544)
		{
			vcObjectCacheHandle = spline;
			eax = MEM32((spline & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(spline >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x28u) = eax;
			esi_2 = eax;
		}
		if (esi_2 != 0u && (int32_t)MEM32(esi_2) <= 0x1E)
		{
			spline_object_2 = SplineNode_spline_object(edx);
			eax = g_esp + 0x30u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			ecx = g_esp + 0xC8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = spline_object_2;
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
						GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_2);
						esi_2 = eax;
						eax = MEM32(g_esp + 0x2Cu);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = esi_2;
						PointNodeSetSplinePoint(MEM32(g_esp), MEM32(g_esp + 4u));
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
							Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
							GameObjectMoveTo(edx_2, MEM32(g_esp), MEM32(g_esp + 4u));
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
							GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_2);
							edi_2 = eax;
							eax = MEM32(g_esp + 0x34u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edi_2;
							GameObjectSetSplineKindWithData(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
							ecx = MEM32(g_esp + 0x6Cu);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx + 0xCu;
							edx_2 = g_esp + 0xF8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2;
							eax = g_esp + 0x54u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
							GameObjectMoveTo(edx_2, MEM32(g_esp), MEM32(g_esp + 4u));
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
							GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_2);
							ecx = MEM32(g_esp + 0x34u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 1u;
							esi_2 = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							GameObjectSetSplineKindWithData(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
							edx_2 = MEM32(g_esp + 0x6Cu);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx_2 + 0x18u;
							eax = g_esp + 0xF8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							ecx = g_esp + 0x54u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
							GameObjectMoveTo(edx_2, MEM32(g_esp), MEM32(g_esp + 4u));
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

/* A SplineNode's start: makes the spline and its scene object, or shares the template's, installs the
   update that runs along it and, for a spline that has points, their PointNodes. */
void SplineNodeSpawn(uint32_t handle, uint32_t ebp, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t argument = 0, eax = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if (argument != 0u)
	{
		if ((int32_t)argument > 0)
		{
			eax = vcObjectAddRef(argument);
			SplineNode_spline_object(node) = eax;
			eax = SplineObjectGetSpline(eax);
			eax = vcObjectAddRef(eax);
			SplineNode_spline(node) = eax;
			MEM32(node + 0xF4u) = 0u;
			SplineNode_position_min(node) = 0;
			SplineNode_start_position(node) = 0;
			SplineNode_position_max(node) = 0x2710;
			SplineNode_position_step(node) = 0xA;
			MEM32(node + 0xF0u) = 1u;
			SplineNodeCreateObjects(node, handle, ebp, handle, &node, &data);
		}
	}
	else
	{
		eax = vcObjectCreate(5u);
		SplineNode_spline_object(node) = eax;
		eax = vcObjectGet(4u, data);
		SplineNode_spline(node) = eax;
		if (eax == 0u)
			return;
		SplineObjectSetSpline(SplineNode_spline_object(node), eax);
		vcObjectRelease(SplineNode_spline(node));
	}
	eax = MEM32(node + 0xD0u);
	if (eax != 0u && EditorModeOn != 0u)
		vcSceneObjectChangeFlags(eax, 0u, 4u);
	eax = MEM32(node + 0x40u) | 0x142u;
	MEM32(node + 0xC8u) = 1u;
	MEM32(node + 0x40u) = eax;
	MEM32(saved_entry + 8u) = SplineNodeAdvance_VA;
}

/* Draws a spline node in the editor: what is under it, its box in red and its curve. */
void SplineNodeDraw(uint32_t node, uint32_t data, uint32_t ebp, uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, spline = 0, spline_node = 0, spline_object = 0;

	ecx = vcObjectCacheHandle;
	spline_node = node;
	spline_object = SplineNode_spline_object(spline_node);
	g_esp = g_esp - 0x18u;
	if (spline_object != ecx)
	{
		if (spline_object == 0u || (spline_object & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = spline_object;
			edx = vcClassByType(spline_object >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((spline_object & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	spline = SplineNode_spline(spline_node);
	if (spline != ecx && spline != 0u && (spline & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = spline;
		vcObjectCacheData = MEM32((spline & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(spline >> 16) + 0x6Cu));
	}
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	vcSceneObjectGetBounds(SplineNode_spline_object(spline_node), g_esp);
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, spline_node + 0x88u, spline_node + 0x7Cu, &ignored, &ignored_2, &ebp);
	MEM32(esi + 0xC0u) = 0u;
	MEM32(esi + 0xC4u) = 0u;
	MEM32(esi + 0xC8u) = 0x3F800000u;
	g_esp = g_esp + 0x18u;
}

/* The SplineNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SplineNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, spline_node = 0, spline_node_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id != 0x2AF9u)
			{
				if (id == 0x2AFAu)
				{
					NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
					return 1u;
				}
				if (id == 0x2AFBu)
				{
					MEM32(data) = SplineNode_spline(object);
					return 1u;
				}
				if (id == 0xF006u)
				{
					MEM32(data) = SplineNode_spline_object(object);
					return 1u;
				}
				if (id != 0xFFFAu)
					return 0u;
				NodeDestroySubtree(handle, &ignored, &ignored_3);
				spline_node_2 = saved_object;
				vcObjectRelease(SplineNode_spline_object(spline_node_2));
				vcObjectRelease(SplineNode_spline(spline_node_2));
				SplineNode_spline_object(spline_node_2) = 0u;
				SplineNode_spline(spline_node_2) = 0u;
				return 1u;
			}
			spline_node = object;
			SceneObjectSetTransform(SplineNode_spline_object(spline_node), spline_node + 0x88u, spline_node + 0x7Cu);
			return 1u;
		}
		node = object;
		handle_2 = handle;
		SplineNodeDraw(node, data, ebp, handle_2);
		return 1u;
	}
	SplineNodeSpawn(handle, ebp, object, data, game_object_entry);
	return 1u;
}

/* Reads an object of the SplineNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SplineNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t ecx_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, saved_version = 0;

	saved_version = version;
	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	stack = ebx;
	stack_18 = ebp;
	vcFileReadU32(edi, esi_2 + 0xD8u);
	vcFileReadU32(edi, esi_2 + 0xDCu);
	ebx_2 = esi_2 + 0xE0u;
	vcFileReadU32(edi, ebx_2);
	ebp_2 = esi_2 + 0xE4u;
	vcFileReadU32(edi, ebp_2);
	vcFileReadU32(edi, esi_2 + 0xE8u);
	vcFileReadU32(edi, esi_2 + 0xECu);
	vcFileReadU32(edi, esi_2 + 0xF0u);
	vcFileReadU32(edi, esi_2 + 0xF4u);
	if ((int32_t)saved_version < 2)
	{
		edx = MEM32(ebp_2) * 5u;
		MEM32(ebx_2) = (MEM32(ebx_2) * 5u) << 1;
		ecx = (MEM32(esi_2 + 0xECu) * 5u) << 1;
		MEM32(ebp_2) = edx << 1;
		MEM32(esi_2 + 0xECu) = ecx;
	}
	eax = vcObjectLoad(edi);
	MEM32(esi_2 + 0xD0u) = eax;
	eax = vcObjectLoad(edi);
	handle = MEM32(esi_2 + 0xD0u);
	MEM32(esi_2 + 0xD4u) = eax;
	eax = vcObjectGetName(handle);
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
		eax = vcObjectGetName(MEM32(esi_2 + 0xD4u));
		eax = x86_call(vcFormat_entry, 0x0003AD85u, 3, SplineNodeObjectNameFormat_VA, eax, stack);
		vcObjectSetName(MEM32(esi_2 + 0xD0u), eax);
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
	vcSceneObjectChangeFlags(eax, stack_18, stack);
	if ((int32_t)saved_version < 1)
		GameObjectDestroyChildren(edi);
	SplineNodeCreateObjects(esi_2, ebx_2, ebp_2, edi, &esi_2, &edi);
	return edi;
}

/* Registers the SplineNode type (Node 9), its control points with their handles in and out: fills its
   GameObjectType and stores it in its family. */
void SplineNode_Register(uint32_t family)
{
	GameObjectType_size(SplineNodeType_VA) = 0xF8u;
	GameObjectType_startup(SplineNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SplineNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SplineNodeType_VA) = SplineNode_StateMachine_VA;
	GameObjectType_load(SplineNodeType_VA) = SplineNode_Load_VA;
	GameObjectType_collect(SplineNodeType_VA) = SplineNode_Collect_VA;
	GameObjectType_version(SplineNodeType_VA) = 2u;
	GameObjectType_flags(SplineNodeType_VA) = 0u;
	GameObjectFamily_types(family)[9] = SplineNodeType_VA;
}

/* Places an object at a position of a SplineNode's spline, on the ground and turned along it when the
   spline's flags ask, leaving the angles the node's flags 0x10 to 0x40 hold. */
uint32_t LinkNodeMoveAlongSpline(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_74 = 0, stack_78 = 0, saved_fraction = 0, saved_parent_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	saved_parent_handle = parent_handle;
	saved_fraction = fraction;
	eax = GameObjectLastHandle;
	esi = path_handle;
	if (esi != eax)
	{
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	ebx = saved_parent_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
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
	SplineObjectEvaluatePoint(MEM32(edi + 0xD0u), g_esp + 0x3Cu, float_to_bits((float)x87_round((double)(int32_t)saved_fraction * 0.0001f)), 1u, &ebx, &esi, &edi);
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u && (MEM32(eax + 0xF4u) & 2u) != 0u)
	{
		LevelTerrainGetHeight(g_esp + 0x3Cu, &ignored_3, &ebx, &ebp, &esi, &f0);
		if (f0 != -1.0)
			MEMF(g_esp + 0x40u) = (float)f0;
	}
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
		ebp = SplineGetDirection(ebx, ebp, esi, MEM32(edi + 0xD0u), g_esp + 0xCu, float_to_bits((float)x87_round((double)(int32_t)stack_78 * 0.0001f)));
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
		MEM32(g_esp + 0x64u) = edx;
		MEM32(g_esp + 0x68u) = eax;
		MatrixGetHeadingPitchRoll(g_esp + 0x48u, g_esp, g_esp + 4u, g_esp + 8u);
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
	eax = GameObjectSetPlacement(ebx, g_esp, g_esp + 0x3Cu);
	g_esp = g_esp + 0x6Cu;
	return eax;
}

/* A PathNode's update while it is on: its phase goes on by its speed and wraps within 0 to 1. */
uint32_t PathNodeAdvance(uint32_t eax, uint32_t object)
{
	uint32_t path_node = 0;
	double f0 = 0, fraction = 0, t1 = 0;

	path_node = object;
	if ((uint32_t)Node_state(path_node) != 1u)
		return eax;
	f0 = x87_round((double)PathNode_speed(path_node) + (double)PathNode_fraction(path_node));
	PathNode_fraction(path_node) = (float)f0;
	if (f0 > 1.0)
		PathNode_fraction(path_node) = (float)x87_round(f0 - 1.0);
	fraction = (double)PathNode_fraction(path_node);
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(fraction, t1, 0u);
	if (fraction < t1)
		PathNode_fraction(path_node) = (float)x87_round((double)PathNode_fraction(path_node) + 1.0);
	return eax;
}

/* The part of a node that its type adds after the Node header (a path's points, a spawn group's
   settings); 0 when the handle resolves to nothing. */
uint32_t NodeGetOwnPart(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	eax += 0xD0u;
	return eax;
}

/* Puts a PathNode's phase back to its start phase (CinemaNodeEnd). */
void PathNodeRestart(uint32_t node_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, path_node = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &path_node, &ignored, &ignored_2);
		PathNode_fraction_BITS(path_node) = PathNode_start_fraction_BITS(path_node);
		return;
	}
	path_node = GameObjectLastObject;
	PathNode_fraction_BITS(path_node) = PathNode_start_fraction_BITS(path_node);
}

/* In the editor, names a path's PointNode after its number ("Control Point 01"). */
uint32_t PathNodeNamePoint(uint32_t edx, uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, esi = 0;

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
			g_edx = edx;
			x86_call(vcFormat_entry, 0x0003B7F1u, 2, PathNodeControlPointFormat_VA, eax + 1u);
			eax = g_eax;
			edx = g_edx;
			edx = NodeSetName(edx, esi, eax);
			return edx;
		}
		g_edx = edx;
		x86_call(vcFormat_entry, 0x0003B7D9u, 2, PathNodeControlPoint0Format_VA, eax + 1u);
		eax = g_eax;
		edx = g_edx;
		edx = NodeSetName(edx, esi, eax);
		return edx;
	}
	g_edx = edx;
	x86_call(vcFormat_entry, 0x0003B7BCu, 2, PathNodeControlPoint00Format_VA, eax + 1u);
	eax = g_eax;
	edx = g_edx;
	edx = NodeSetName(edx, esi, eax);
	return edx;
}

/* Not a function: the return of PathNodeNamePoint, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void PathNodeFormatMessageReturn(void)
{
}

/* Writes the point a fraction of the way along a path, measured by its length. */
void GameObjectGetPathPointAtFraction(uint32_t eax, uint32_t position, uint32_t fraction, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax_2, &ignored, &ignored_2);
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

/* Writes the way a path heads at a fraction of its length, as a unit vector. */
void PathGetDirectionAtDistance(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t direction, uint32_t fraction, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax_2, &ignored, &ignored_2);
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

/* In the editor, makes the PointNode that marks one point of a path. */
void PathNodeCreatePointNode(uint32_t handle, uint32_t node, uint32_t index, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0;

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
		GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &edx);
		edi_2 = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		edx = PointNodeSetPathPoint(edx, MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 0x24u;
		if (edi_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0xCu) + 0xD8u) + esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			edx = GameObjectMoveTo(edx, MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			edx = PathNodeNamePoint(edx, MEM32(g_esp), MEM32(g_esp + 4u));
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

/* Makes the PointNodes of all of a path's points, in the editor or for a path hung under a player's or
   an entity's stand-in. */
void PathNodeCreatePointNodes(uint32_t ebp, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_path_node)
{
	uint32_t path_node = *p_path_node;
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;

	NodeFindSelfOrAncestorOfType(*p_ebx, 1u, &eax, p_ebx);
	esi = eax;
	if (esi != 0u)
	{
		PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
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
				PathNodeCreatePointNode(*p_ebx, path_node, esi, &ignored_2, p_ebx, &ebp, &esi, &path_node);
				eax = MEM32(path_node + 0xD0u);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
	}
	*p_eax = eax;
	*p_path_node = path_node;
}

/* A PathNode's start: installs its update and, unless the node comes from a file, gives it room for ten
   points, its default speed and width and its points' PointNodes. */
uint32_t PathInitialize(uint32_t node, uint32_t handle, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, path_node = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebx = handle;
	path_node = node;
	edx = NodeInitFromStart(ebx, data);
	ebp = 1u;
	Node_flags(path_node) |= 0x142u;
	Node_state(path_node) = 1;
	MEM32(saved_entry + 8u) = PathNodeAdvance_VA;
	eax = NodeStart_argument(data);
	if (eax == 0xFFFFFFFFu)
		return eax;
	PathNode_point_capacity(path_node) = 0xA;
	g_edx = edx;
	x86_call(crt_malloc, 0x0003BD93u, 1, 0x140u);
	eax = g_eax;
	PathNode_points(path_node) = eax;
	eax = 0u;
	PathNode_point_count(path_node) = 0;
	PathNode_speed_BITS(path_node) = 0x3BA3D70Au;
	MEM32(path_node + 0xECu) = 0x41F00000u;
	PathNode_start_fraction_BITS(path_node) = 0u;
	MEM32(path_node + 0xDCu) = ebp;
	PathNode_fraction_BITS(path_node) = 0u;
	MEM32(path_node + 0xF4u) = ebp;
	MEM32(path_node + 0xE8u) = 0u;
	PathNode_loaded_at(path_node) = vcGameTime;
	MEM32(path_node + 0x100u) = 0u;
	PathNode_width_BITS(path_node) = 0x41200000u;
	MEM32(path_node + 0x108u) = 0u;
	if (NodeStart_argument(data) != ebp)
	{
		PathNode_flags(path_node) = eax;
		PathNodeCreatePointNodes(ebp, &eax, &ebx, &path_node);
		return eax;
	}
	PathNode_flags(path_node) |= ebp;
	Node_position_BITS(path_node)[0] = eax;
	Node_position_BITS(path_node)[1] = eax;
	Node_position_BITS(path_node)[2] = eax;
	MEM32(path_node + 0x100u) = NodeStart_object(data);
	PathNodeCreatePointNodes(ebp, &eax, &ebx, &path_node);
	return eax;
}

/* Draws a path in the editor: what is under it, each of its stretches and, unless its flags say not, a
   line half its width to each side. */
uint32_t PathNodeDraw(uint32_t eax, uint32_t node, uint32_t draw_data)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, points = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, stack_58 = 0, stack_5C = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0;

	ebp = draw_data;
	g_esp = g_esp - 0x3Cu;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0x3F800000u;
	MEM32(g_esp + 0x2Cu) = 0u;
	GameObjectSendMessageToChildren(eax, ebp, &eax_2, &ignored);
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
			eax_2 = PathNode_points(node) + edi;
			LineVerticesDrawTransformed(eax_2, eax_2 + 0x20u, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored, &ebp);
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
				Vector3BuildBasis(g_esp + 0x30u, g_esp + 0x24u, g_esp + 0x18u);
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
				points = PathNode_points(node);
				eax_2 = points + edi;
				MEM32(g_esp) = MEM32(points + edi + 0x20u);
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
				LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored, &ebp);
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
				points = PathNode_points(node);
				eax_2 = points + edi;
				MEM32(g_esp) = MEM32(points + edi + 0x20u);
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
				LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored, &ebp);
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
	uint32_t eax = 0, edx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, path_node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id == 0x2AF9u)
				return 1u;
			if (id == 0x2AFAu)
			{
				NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			NodeDestroySubtree(handle, &ignored, &ignored_3);
			path_node = saved_object;
			edx = PathNode_points(path_node);
			g_edx = edx;
			x86_call(crt_free, 0x0003C21Eu, 1, edx);
			PathNode_points(path_node) = 0u;
			return 1u;
		}
		eax = handle;
		PathNodeDraw(eax, saved_object, data);
		return 1u;
	}
	node = object;
	entry = game_object_entry;
	PathInitialize(node, handle, data, entry);
	return 1u;
}

/* Not a function: the end of PathNode_StateMachine's switch: a return. Nothing calls it. */
uint32_t PathNode_StateMachineTail(uint32_t eax)
{
	return eax;
}

/* Reads an object of the PathNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PathNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t family_version, uint32_t version)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
	NodeLoad(MEM32(g_esp), MEM32(g_esp + 4u), &eax, &ebx, &ebp, &esi_2, &edi);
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored_2);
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
				GameObjectDestroyChildren(MEM32(g_esp));
				g_esp = g_esp + 4u;
			}
			ebx_2 = MEM32(g_esp + 0x14u);
			PathNodeCreatePointNodes(ebp_2, &ignored_3, &ebx_2, &edi_2);
			MEM32(edi_2 + 0xF8u) = vcGameTime;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			g_esp = g_esp + 0x14u;
			return ebx_2;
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
		GameObjectDestroyChildren(MEM32(g_esp));
		g_esp = g_esp + 4u;
	}
	ebx_2 = MEM32(g_esp + 0x14u);
	PathNodeCreatePointNodes(ebp_2, &ignored_3, &ebx_2, &edi_2);
	MEM32(edi_2 + 0xF8u) = vcGameTime;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x14u;
	return ebx_2;
}

/* Registers the PathNode type (Node 14), the levels' "new grid", "new waypath", "reentry pod path",
   "exit path": fills its GameObjectType and stores it in its family. */
uint32_t PathNode_Register(uint32_t family)
{
	uint32_t game_object_family = 0;

	game_object_family = family;
	GameObjectType_size(PathNodeType_VA) = 0x10Cu;
	GameObjectType_startup(PathNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PathNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PathNodeType_VA) = PathNode_StateMachine_VA;
	GameObjectType_load(PathNodeType_VA) = PathNode_Load_VA;
	GameObjectType_collect(PathNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(PathNodeType_VA) = 4u;
	GameObjectType_flags(PathNodeType_VA) = 0u;
	GameObjectFamily_types(game_object_family)[14] = PathNodeType_VA;
	return game_object_family;
}

/* PathNodeRegisterTail fills the global NodeFamily class descriptor's function pointers and count at
   0x1EB00C..0x1EB028 (without the size) and stores it in eax+0x48. */
void PathNodeRegisterTail(uint32_t family)
{
	GameObjectType_startup(PathNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PathNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PathNodeType_VA) = PathNode_StateMachine_VA;
	GameObjectType_load(PathNodeType_VA) = PathNode_Load_VA;
	GameObjectType_collect(PathNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(PathNodeType_VA) = 4u;
	GameObjectType_flags(PathNodeType_VA) = 0u;
	GameObjectFamily_types(family)[14] = PathNodeType_VA;
}

/* Adds a point to the end of a path, 999 at most, with speed and width factors of 1, and its PointNode
   in the editor. */
void PathNodeAddPoint(uint32_t node_handle, uint32_t position, uint32_t *p_edx, uint32_t *p_ebp)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, path_node = 0, point_capacity = 0, point_count = 0, points = 0, vector3 = 0;
	uint32_t saved_ebp = 0, saved_position = 0, saved_node_handle = 0;

	saved_node_handle = node_handle;
	saved_position = position;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &eax, &ignored, p_edx);
		path_node = eax;
	}
	else
		path_node = GameObjectLastObject;
	point_count = PathNode_point_count(path_node);
	if ((int32_t)point_count >= 0x3E7)
	{
		return;
	}
	point_capacity = PathNode_point_capacity(path_node);
	if ((int32_t)point_capacity <= (int32_t)point_count)
	{
		saved_ebp = *p_ebp;
		g_edx = *p_edx;
		x86_call(crt_malloc, 0x0003C53Cu, 1, (point_capacity + 5u) << 5);
		eax = g_eax;
		*p_edx = g_edx;
		points = PathNode_points(path_node);
		ecx = (uint32_t)PathNode_point_capacity(path_node) << 5;
		ebp = eax;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		edi = ebp;
		x86_rep_movs32(edi, points, ecx);
		x86_rep_movs8(edi + ecx * 4u, points + ecx * 4u, 0u);
		g_edx = *p_edx;
		x86_call(crt_free, 0x0003C569u, 1, PathNode_points(path_node));
		point_capacity = PathNode_point_capacity(path_node);
		esi = saved_node_handle;
		PathNode_points(path_node) = ebp;
		PathNode_point_capacity(path_node) = point_capacity + 5u;
		*p_ebp = saved_ebp;
	}
	vector3 = saved_position;
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node)) = Vector3_x_BITS(vector3);
	edi = Vector3_y_BITS(vector3);
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 4u) = edi;
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 8u) = Vector3_z_BITS(vector3);
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 0xCu) = 0x3F800000u;
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 0x10u) = 0x3F800000u;
	PathNodeCreatePointNode(esi, path_node, PathNode_point_count(path_node), p_edx, &path_node, p_ebp, &esi, &edi);
	MEM32(path_node + 0xD0u) = MEM32(path_node + 0xD0u) + 1u;
}

/* Places an object at a fraction of a PathNode's length, on the ground and turned along the path when
   the PathNode asks; nothing while the path node is off. */
uint32_t LinkNodeMoveAlongPath(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_fraction = 0, saved_parent_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x84u;
	saved_parent_handle = parent_handle;
	saved_fraction = fraction;
	ebp = path_handle;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_parent_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	GameObjectGetPathPointAtFraction(ebp, g_esp + 0x3Cu, ebx, &ebx, &ebp, &esi, &edi);
	if (MEM32(esi + 0xE8u) != 0u)
	{
		LevelTerrainGetHeight(g_esp + 0x3Cu, &ignored_3, &ebx, &ebp, &esi, &f0);
		if (f0 != -1.0)
			MEMF(g_esp + 0x40u) = (float)f0;
	}
	if (MEM32(esi + 0xDCu) == 0u)
	{
		MEMF(g_esp + 0x48u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(edi + 0xACu));
		MEMF(g_esp + 0x4Cu) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(edi + 0xB0u));
		MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(edi + 0xB4u));
		eax = GameObjectSetPlacement(saved_parent_handle, g_esp + 0x48u, g_esp + 0x3Cu);
		g_esp = g_esp + 0x84u;
		return eax;
	}
	PathGetDirectionAtDistance(ebp, ebx, ebp, g_esp + 0x18u, ebx, &esi, &edi);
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
	MEM32(g_esp + 0x7Cu) = eax;
	MEM32(g_esp + 0x80u) = ecx;
	MatrixGetHeadingPitchRoll(g_esp + 0x60u, g_esp + 8u, g_esp + 4u, g_esp);
	MEMF(g_esp + 0x48u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(edi + 0xACu));
	MEMF(g_esp + 0x4Cu) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(edi + 0xB0u));
	MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(edi + 0xB4u));
	eax = GameObjectSetPlacement(saved_parent_handle, g_esp + 0x48u, g_esp + 0x3Cu);
	g_esp = g_esp + 0x84u;
	return eax;
}

/* The index-th stand-in node that carries a Player; 0 for none. */
uint32_t PlayerStandInEntityNodeFindNthPlayer(uint32_t index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0;
	uint32_t stack = 0, saved_index = 0;

	saved_index = index;
	edi = MEM32(GameObjectFamilies(11) + 0x14u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	stack = 0u;
	if ((int32_t)ebp <= 0)
		return 0u;
	for (;;)
	{
		esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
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
			return 0u;
	}
	return esi;
}

/* Makes the Item a stand-in node carries, at its position and rotation_angles. */
uint32_t PlayerStandInEntityNodeCreateItem(uint32_t eax, uint32_t type)
{
	uint32_t eax_2 = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x1Cu;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		player_stand_in_entity_node = eax_2;
	}
	else
		player_stand_in_entity_node = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 7u);
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp) = Node_position_BITS(player_stand_in_entity_node)[0];
	MEM32(g_esp + 4u) = Node_position_BITS(player_stand_in_entity_node)[1];
	MEM32(g_esp + 8u) = Node_position_BITS(player_stand_in_entity_node)[2];
	MEM32(g_esp + 0xCu) = Node_rotation_angles_BITS(player_stand_in_entity_node)[0];
	MEM32(g_esp + 0x10u) = Node_rotation_angles_BITS(player_stand_in_entity_node)[1];
	MEM32(g_esp + 0x14u) = Node_rotation_angles_BITS(player_stand_in_entity_node)[2];
	GameObjectCreate(6u, saved_type, g_esp, 0x1Cu, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x1Cu;
	return eax_2;
}

/* Fills a copy of a stand-in node: gives it a copy of what the node carries (message 0xF004) and the
   node's name, place and state (GameObjectCopyPlacement). */
void PlayerStandInEntityNodeCopy(uint32_t ebx, uint32_t data, uint32_t arg1, uint32_t node)
{
	uint32_t eax = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_node = 0, saved_arg1 = 0;

	g_esp = g_esp - 8u;
	saved_arg1 = arg1;
	saved_node = node;
	eax = MEM32(data);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	ecx = MEM32(data);
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = ecx;
	GameObjectSendMessage(0xF004u, 0u, MEM32(saved_node + 0xD0u), g_esp, 8u, 0u, &eax, &ignored, &ignored_2, &data);
	if (eax != 0u)
		MEM32(edi + 0xD0u) = MEM32(g_esp + 4u);
	GameObjectCopyPlacement(ebx, saved_arg1, MEM32(data), &data, &edi);
	g_esp = g_esp + 8u;
}

/* Reads an object of the PlayerStandInEntityNode type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t PlayerStandInEntityNode_Load(uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	ebp = version;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	GameObjectLoad(ebx, &eax, &ignored_2);
	MEM32(esi_2 + 0xD0u) = eax;
	if ((int32_t)ebp >= 1)
	{
		GameObjectLoad(ebx, &eax, &ignored_2);
		MEM32(esi_2 + 0xD4u) = eax;
	}
	return edi_2;
}

/* Collects what an object of the PlayerStandInEntityNode type refers to that has to be saved
   (GameObjectCollect). */
uint32_t PlayerStandInEntityNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edi = node_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		player_stand_in_entity_node = eax;
	}
	else
		player_stand_in_entity_node = GameObjectLastObject;
	esi = saved_changed;
	eax = Node_Collect(edi, esi);
	edi = eax;
	eax = GameObjectCollect(PlayerStandInEntityNode_object(player_stand_in_entity_node), esi);
	eax |= edi;
	return eax;
}

/* Makes what a stand-in node carries, of the family given: a Player, an Entity, a Structure, an Item or
   a component; keeps its handle in object. */
void PlayerStandInEntityNodeCreateObjectByKind(uint32_t node_handle, uint32_t kind, uint32_t entity_type)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0;
	uint32_t saved_entity_type = 0, saved_kind = 0;

	saved_kind = kind;
	saved_entity_type = entity_type;
	esi = node_handle;
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		player_stand_in_entity_node = eax;
	}
	else
		player_stand_in_entity_node = GameObjectLastObject;
	edx = 0u;
	ecx = saved_kind - 1u;
	PlayerStandInEntityNode_object(player_stand_in_entity_node) = 0u;
	if (ecx > 6u)
		return;
	switch (ecx)
	{
	case 4:
		eax = esi;
		eax = GameObjectCreateAtSourceTransform(eax, saved_entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = eax;
		return;
	case 1:
		eax = GameObjectCreatePlacedAtSourceTransform(0u, saved_entity_type, esi, edx, edx);
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = eax;
		return;
	case 0:
		eax = esi;
		eax = PlayerStandInEntityNodeCreatePlayer(eax, saved_entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = eax;
		return;
	case 3:
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = edx;
		return;
	case 5:
		eax = esi;
		eax = PlayerStandInEntityNodeCreateItem(eax, saved_entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = eax;
		return;
	case 6:
		eax = GameObjectCreateWithString(esi, saved_entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node) = eax;
		return;
	case 2:
		return;
	}
}

/* What a stand-in node carries (PlayerStandInEntityNode.object); 0 with no node. */
void PlayerStandInEntityNodeGetObject(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ignored = 0, object = 0, player_stand_in_entity_node = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player_stand_in_entity_node, p_ecx, &ignored);
	else
		player_stand_in_entity_node = GameObjectLastObject;
	if (player_stand_in_entity_node == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	object = PlayerStandInEntityNode_object(player_stand_in_entity_node);
	*p_eax = object;
}

/* The stand-in node whose object is the one given. EntityProximityTrigger_Load uses it for files older
   than version 3, which saved the object and not the node's handle. */
uint32_t PlayerStandInEntityNodeFindByEntity(uint32_t entity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	edi = MEM32(GameObjectFamilies(11) + 0x14u);
	ebp = MEM32(edi + 0x28u);
	ebx = 0u;
	if ((int32_t)ebp <= 0)
		return 0u;
	for (;;)
	{
		esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
		if ((int32_t)(esi & 0x7F800000u) > 0)
		{
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
			return 0u;
	}
	return esi;
}

/* Gives the entity a stand-in node has made again an AI of its side (attention_radius 2000, battle_range
   and activity_radius 1000) and starts it (AIInitialize). */
void PlayerStandInEntityNodeCreateAI(uint32_t node, uint32_t handle)
{
	uint32_t eax = 0, ebx = 0, entity_ai = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ebx = node + 8u;
	eax = EntityAIAllocate(0u);
	Entity_ai(node) = eax;
	eax = EntityAIFromIndex(eax);
	entity_ai = eax;
	EntityAI_kind(entity_ai) = 1;
	EntityAI_attention_radius(entity_ai) = 0x7D0;
	EntityAI_battle_range(entity_ai) = 0x3E8;
	EntityAI_origin_BITS(entity_ai)[0] = MEM32(ebx);
	EntityAI_origin_BITS(entity_ai)[1] = Entity_position_BITS(node)[1];
	EntityAI_origin_BITS(entity_ai)[2] = Entity_position_BITS(node)[2];
	EntityAI_destination_BITS(entity_ai)[0] = MEM32(ebx);
	EntityAI_destination_BITS(entity_ai)[1] = Entity_position_BITS(node)[1];
	EntityAI_destination_BITS(entity_ai)[2] = Entity_position_BITS(node)[2];
	EntityAI_skill(entity_ai) = 3;
	AISetAimScatterFromSkill(entity_ai);
	EntityAISetSkillTier(entity_ai);
	EntityAI_activity_radius_BITS(entity_ai) = 0x447A0000u;
	EntityAI_team(entity_ai) = Entity_side(node);
	EntityAI_owner(entity_ai) = saved_handle;
	AIInitialize(entity_ai, node);
}

/* Keeps what a stand-in node's source carries: its entity_type, side, pack and whether it is a player's;
   drops a source that carries neither a Player nor an Entity. */
void PlayerStandInEntityNodeReadSource(uint32_t edi)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0, source = 0;

	source = PlayerStandInEntityNode_source(edi);
	if (source == 0u || EditorModeOn != 0u)
		return;
	ecx = GameObjectLastHandle;
	if (source != ecx)
	{
		GameObjectFromHandle(source, &player_stand_in_entity_node, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
	{
		edx = GameObjectLastObject;
		player_stand_in_entity_node = edx;
	}
	if (player_stand_in_entity_node == 0u)
		esi = 0u;
	else
		esi = PlayerStandInEntityNode_object(player_stand_in_entity_node);
	eax = ((int32_t)esi >> 18) & 0x1Fu;
	if (eax != 1u)
	{
		if (eax != 2u)
		{
			PlayerStandInEntityNode_source(edi) = 0u;
			return;
		}
		if (esi != ecx)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = edx;
	if (eax == 0u)
		return;
	PlayerStandInEntityNode_entity_type(edi) = ((int32_t)MEM32(eax + 0x44u) >> 11) & 0x7Fu;
	PlayerStandInEntityNode_side(edi) = 1;
	eax = MEM32(eax + 0x44u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	PlayerStandInEntityNode_pack(edi) = MEM32(eax + 0x180u);
	PlayerStandInEntityNode_player(edi) = 1u;
}

/* A stand-in node's update: one with a source, while on, has its object made again when gone; the node,
   with its children, follows what it carries (message 0xF003). It stops for a node with neither children
   nor source, or carrying a component. */
uint32_t PlayerStandInEntityNode_Update(uint32_t entry, uint32_t object)
{
	bool L_04CFBD = false;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player_stand_in_entity_node = 0;
	uint32_t stack = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x54u;
	stack_200000 = entry;
	stack_1FFFFC = object;
	ebx = stack_200000;
	ebp = MEM32(ebx);
	player_stand_in_entity_node = stack_1FFFFC;
	if (Node_first_child(player_stand_in_entity_node) == 0u)
	{
		eax = PlayerStandInEntityNode_source(player_stand_in_entity_node);
		if (eax == 0u)
		{
			MEM32(ebx + 8u) = 0u;
			g_esp = g_esp + 0x54u;
			return eax;
		}
	}
	if (ebp != GameObjectLastHandle)
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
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
	if (PlayerStandInEntityNode_source(player_stand_in_entity_node) != 0u && EditorModeOn == 0u)
	{
		if ((uint32_t)PlayerStandInEntityNode_entity_type(player_stand_in_entity_node) == 0xFFFFFFFFu)
			PlayerStandInEntityNodeReadSource(player_stand_in_entity_node);
		if (Node_first_child(player_stand_in_entity_node) == 0u)
			MEM32(ebx + 8u) = 0u;
		if ((uint32_t)Node_state(player_stand_in_entity_node) == 1u)
			GameObjectSendSetOrToggleState(ebp, 1u, &ignored_3, &player_stand_in_entity_node);
	}
	eax = MEM32(player_stand_in_entity_node + 0xD0u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x54u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x54u;
		return eax;
	}
	eax = MEM32(player_stand_in_entity_node + 0xD0u);
	L_04CFBD = (eax & 0x7C0000u) != 0x40000u;
	if (!L_04CFBD)
	{
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		ecx = GameObjectLastHandle;
		if (MEM32(eax + 0x44u) != ecx)
		{
			eax = MEM32(player_stand_in_entity_node + 0xD0u);
			if (eax != ecx)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		L_04CFBD = eax != 0u;
	}
	if (L_04CFBD)
	{
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xCu);
		GameObjectSendMessage(0xF003u, ebp, MEM32(player_stand_in_entity_node + 0xD0u), g_esp + 0x24u, 0x30u, 0u, &eax, &ignored, &ignored_2, &player_stand_in_entity_node);
		if (eax != 0u)
		{
			PlayerStandInEntityNodeSendTransform = 0u;
			MatrixGetHeadingPitchRoll(g_esp + 0x24u, g_esp, g_esp + 4u, g_esp + 8u);
			MatrixGetHeadingPitchRoll(player_stand_in_entity_node + 0x88u, g_esp + 0xCu, g_esp + 0x10u, g_esp + 0x14u);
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
			eax = GameObjectSetPlacement(ebp, g_esp + 0x18u, g_esp + 0x48u);
			PlayerStandInEntityNodeSendTransform = 1u;
		}
	}
	g_esp = g_esp + 0x54u;
	return eax;
}

/* A stand-in node's start: makes what the start record names (family and type), or takes the default
   name when it names nothing; clears source and installs PlayerStandInEntityNode_Update outside the
   editor. */
void PlayerStandInEntityNode_Initialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t argument = 0, ebp = 0, edi = 0, node_start = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	node_start = data;
	edi = handle;
	NodeInitFromStart(edi, node_start);
	argument = NodeStart_argument(node_start);
	ebp = 0u;
	if ((int32_t)argument <= 0)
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
		PlayerStandInEntityNodeCreateObjectByKind(edi, MEM16(NodeStart_argument_VA(node_start) + 0x2u), argument & 0xFFFFu);
		Node_flags(node) |= 0x10000000u;
	}
	PlayerStandInEntityNode_source(node) = ebp;
	PlayerStandInEntityNode_side(node) = ebp;
	PlayerStandInEntityNode_pack(node) = ebp;
	PlayerStandInEntityNode_player(node) = ebp;
	PlayerStandInEntityNode_entity_type(node) = -1;
	if (EditorModeOn == ebp)
		MEM32(saved_entry + 8u) = PlayerStandInEntityNode_Update_VA;
}

/* Turns a stand-in node on or off and passes it to what it carries. One with a source destroys its
   object when turned off and, turned on, makes a new entity (with its AI), telling the object group
   components and camera nodes to refer to it. */
void PlayerStandInEntityNodeSetState(uint32_t node, uint32_t node_handle, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;
	uint32_t saved_ecx = 0, saved_data = 0;

	g_esp = g_esp - 0x10u;
	saved_data = data;
	ebp = node_handle;
	edi = data;
	NodeSetOrToggleState(ebp, edi, &ignored, &ignored_2, &ignored_3);
	object = PlayerStandInEntityNode_object(node);
	if (object != 0u)
	{
		if (PlayerStandInEntityNode_source(node) != 0u && (uint32_t)Node_state(node) == 2u)
		{
			GameObjectDestroy(object, &ignored, &ignored_2, &ignored_3);
			PlayerStandInEntityNode_object(node) = 0u;
			g_esp = g_esp + 0x10u;
			return;
		}
		if (object != 0u)
		{
			GameObjectSendMessage(0x2AFAu, ebp, object, edi, 4u, 0u, &ignored, &ignored_2, &ignored_3, &node);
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
		PlayerStandInEntityNodeReadSource(node);
	eax = GameObjectCreatePlacedAtSourceTransform(PlayerStandInEntityNode_side(node), PlayerStandInEntityNode_entity_type(node), ebp, PlayerStandInEntityNode_pack(node), 1u);
	PlayerStandInEntityNode_object(node) = eax;
	GameObjectSendMessage(0x2AFAu, ebp, eax, saved_data, 4u, 0u, &ignored, &ignored_2, &ignored_3, &node);
	PlayerStandInEntityNodeGetObject(MEM32(node + 0xD4u), &eax, &ignored_2);
	ecx = MEM32(node + 0xD0u);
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
				GameObjectSendMessage(0xF009u, ebp, eax, g_esp, 0x10u, 0u, &ignored, &ignored_2, &ignored_3, &node);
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
				GameObjectSendMessage(0xF009u, ebp, eax, g_esp, 0x10u, 0u, &ignored, &ignored_2, &ignored_3, &node);
				ecx = saved_ecx;
			}
			ebx++;
		} while ((int32_t)ebx < (int32_t)ecx);
	}
	eax = MEM32(node + 0xD0u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored_2, &ignored_3);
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
	if (MEM32(node + 0xE4u) != 0u)
		MEM32(eax + 4u) = ecx | 0x80000u;
	PlayerStandInEntityNodeCreateAI(eax, MEM32(node + 0xD0u));
	g_esp = g_esp + 0x10u;
}

/* A stand-in node's draw: its arrow and name and, for an entity, circles for its AI's ranges with their
   labels and the bounds of its scene object. */
void PlayerStandInEntityNodeDrawMarker(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t arg2)
{
	bool L_04D7D5 = false, L_04D888 = false;
	uint32_t activity_radius = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	ebp = arg2;
	ebx = ecx;
	edi = eax;
	g_esp = g_esp - 0x6Cu;
	GameObjectSendMessageToChildren(ebx, esi, &ignored, &ecx);
	if (PlayerStandInEntityNode_object(edi) != 0u)
	{
		if (ebp == 0u)
			IndexedLineListDrawScaled(esi, edi + 0x88u, edi + 0x7Cu, 0x40000000u, &ecx, &ebp);
		object = PlayerStandInEntityNode_object(edi);
		if ((object & 0x7C0000u) == 0x40000u && (object & 0x3F800u) == 0u)
		{
			ebp = edi + 0x7Cu;
			MEM32(g_esp + 0x30u) = 0xC0200000u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0xC0200000u;
			MEM32(g_esp + 0x3Cu) = 0x40200000u;
			MEM32(g_esp + 0x40u) = 0x41400000u;
			MEM32(g_esp + 0x44u) = 0x40200000u;
			IndexedLineListDrawTransformed(g_esp + 0x30u, 0xFF00B400u, edi + 0x88u, ebp, &ignored, &ignored_2, &ebp);
			NodeDrawFacingArrow(ebx, g_esp + 0x30u, 0xFF00B400u);
			CameraProjectToScreen(MEM32(esi), ebp, g_esp, g_esp + 4u, &ignored, &ebp);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetSize_entry, 0x0004D624u, 1, 0x41200000u);
			x87_pop();
			x86_call(vcTextSetScale_entry, 0x0004D630u, 1, 0x3F800000u);
			x87_pop();
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0)), 0xFF373737u, edi);
			vcTextDraw(float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), 0xFFFFFFFFu, edi);
			ecx = g_ecx;
		}
		object = PlayerStandInEntityNode_object(edi);
		if ((object & 0x7C0000u) != 0x80000u)
		{
			NodeGetSceneObject(ebx, &eax_2, &ecx, &esi);
			edi = eax_2;
			if (edi != 0u)
			{
				vcSceneObjectGetBounds(edi, g_esp + 0x30u);
				vcSceneObjectGetTransform(edi, g_esp + 0x48u, g_esp + 0x18u);
				IndexedLineListDrawTransformed(g_esp + 0x30u, 0xFFFF0000u, g_esp + 0x48u, g_esp + 0x18u, &ignored, &ignored_2, &ebp);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
		if (object != GameObjectLastHandle)
			GameObjectFromHandle(object, &eax_2, &ignored_2, &ignored_3);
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
							eax_2 = EntityGetAI(eax_2);
							entity_ai = eax_2;
							if (entity_ai == 0u)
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
							MEMF(g_esp) = (float)(double)(int32_t)EntityAI_attention_radius(entity_ai);
							edi += 0x7Cu;
							NodeDrawCircle(ebx, edi, MEM32(g_esp), 0xFF0000FFu, g_esp + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(ebx, edi, MEM32(g_esp), 0xFF0000FFu, g_esp + 0x18u, &ignored, &ignored_2);
							activity_radius = EntityAI_activity_radius_BITS(entity_ai);
							MEM32(g_esp) = activity_radius;
							NodeDrawCircle(ebx, edi, activity_radius, 0xFF00FF00u, g_esp + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(ebx, edi, MEM32(g_esp), 0xFF00FF00u, g_esp + 0x18u, &ignored, &ignored_2);
							MEMF(g_esp) = (float)(double)(int32_t)EntityAI_battle_range(entity_ai);
							ebp = MEM32(g_esp);
							NodeDrawCircle(ebx, edi, ebp, 0xFFFF0000u, g_esp + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(ebx, edi, ebp, 0xFFFF0000u, g_esp + 0x18u, &ignored, &ecx);
							NodeGetSceneObject(ebx, &eax_2, &ecx, &esi);
							edi = eax_2;
							if (edi != 0u)
							{
								vcSceneObjectGetBounds(edi, g_esp + 0x30u);
								vcSceneObjectGetTransform(edi, g_esp + 0x48u, g_esp + 0x18u);
								IndexedLineListDrawTransformed(g_esp + 0x30u, 0xFFFF0000u, g_esp + 0x48u, g_esp + 0x18u, &ignored, &ignored_2, &ebp);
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
			MEM32(g_esp + 0x34u) = 0u;
			IndexedLineListDrawTransformed(g_esp + 0x30u, 0xFF00B400u, edi + 0x88u, ebp, &ignored, &ignored_2, &ebp);
			NodeDrawFacingArrow(ebx, g_esp + 0x30u, 0xFF0000B4u);
			CameraProjectToScreen(MEM32(esi), ebp, g_esp, g_esp + 4u, &ignored, &ebp);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetSize_entry, 0x0004D8E6u, 1, 0x41200000u);
			x87_pop();
			x86_call(vcTextSetScale_entry, 0x0004D8F2u, 1, 0x3F800000u);
			x87_pop();
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0)), 0xFF373737u, edi);
			vcTextDraw(float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), 0xFFFFFFFFu, edi);
			ecx = g_ecx;
			NodeGetSceneObject(ebx, &eax_2, &ecx, &esi);
			edi = eax_2;
			if (edi != 0u)
			{
				vcSceneObjectGetBounds(edi, g_esp + 0x30u);
				vcSceneObjectGetTransform(edi, g_esp + 0x48u, g_esp + 0x18u);
				IndexedLineListDrawTransformed(g_esp + 0x30u, 0xFFFF0000u, g_esp + 0x48u, g_esp + 0x18u, &ignored, &ignored_2, &ebp);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
	}
	ebp = edi + 0x7Cu;
	edi += 0x88u;
	MEM32(g_esp + 0x18u) = 0xC0400000u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0xC0400000u;
	MEM32(g_esp + 0x24u) = 0x40400000u;
	MEM32(g_esp + 0x28u) = 0x40C00000u;
	MEM32(g_esp + 0x2Cu) = 0x40400000u;
	IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFFFF8040u, edi, ebp, &ignored, &ignored_2, &ebp);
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
	MEMF(g_esp + 0x28u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 6.0);
	MEM32(g_esp + 0x1Cu) = 0x40C00000u;
	IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFFFF8080u, edi, ebp, &ignored, &ignored_2, &ebp);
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
	IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFFFF0000u, edi, ebp, &ignored, &ignored_2, &ebp);
	ecx_2 = MEM32(g_esp);
	edx = MEM32(g_esp + 4u);
	MEM32(g_esp + 0x18u) = 0xBF900000u;
	MEM32(g_esp + 0x1Cu) = ecx_2;
	MEM32(g_esp + 0x20u) = 0x3FC00000u;
	MEM32(g_esp + 0x24u) = 0xBF600000u;
	MEM32(g_esp + 0x28u) = edx;
	MEM32(g_esp + 0x2Cu) = 0x3FE00000u;
	IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFF00FF40u, edi, ebp, &ignored, &ignored_2, &ebp);
	eax_2 = MEM32(g_esp + 4u);
	MEM32(g_esp + 0x1Cu) = MEM32(g_esp);
	MEM32(g_esp + 0x18u) = 0x3F600000u;
	MEM32(g_esp + 0x20u) = 0x3FC00000u;
	MEM32(g_esp + 0x24u) = 0x3F900000u;
	MEM32(g_esp + 0x28u) = eax_2;
	MEM32(g_esp + 0x2Cu) = 0x3FE00000u;
	IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFF00FF40u, edi, ebp, &ignored, &ignored_2, &ebp);
	g_esp = g_esp + 0x6Cu;
}

/* The PlayerStandInEntityNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInEntityNode_StateMachine(uint32_t ebx, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg2 = 0, edx = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_3 = 0, object_2 = 0, player_stand_in_entity_node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	esi = GameObjectMessage_sender(game_object_message);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id == 0x2AF9u)
			{
				PlayerStandInEntityNodeSendPlacement(object, esi);
				return 1u;
			}
			if (id != 0x2AFCu)
			{
				if (id == 0xF001u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					edx = data;
					GameObjectSendMessage(0xF001u, handle, object_2, edx, 0x28u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
					return 1u;
				}
				if (id == 0xF006u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					edx = data;
					GameObjectSendMessage(0xF006u, handle, object_2, edx, 4u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
					return 1u;
				}
				if (id == 0xF009u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					edx = data;
					GameObjectSendMessage(0xF009u, handle, object_2, edx, 0x10u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
					return 1u;
				}
				if (id != 0x2AFAu)
				{
					if (id != 0xFFFAu)
						return 0u;
					NodeDestroySubtree(handle, &ignored, &ignored_3);
					player_stand_in_entity_node = saved_object;
					GameObjectDestroy(PlayerStandInEntityNode_object(player_stand_in_entity_node), &ignored, &ignored_2, &ignored_3);
					PlayerStandInEntityNode_object(player_stand_in_entity_node) = 0u;
					return 1u;
				}
				node = object;
				PlayerStandInEntityNodeSetState(node, handle, data);
				return 1u;
			}
			node_3 = object;
			PlayerStandInEntityNodeCopy(ebx, data, handle, node_3);
			return 1u;
		}
		arg2 = esi;
		PlayerStandInEntityNodeDrawMarker(saved_object, handle, data, arg2);
		return 1u;
	}
	PlayerStandInEntityNode_Initialize(data, handle, object, game_object_entry);
	return 1u;
}

/* Registers the PlayerStandInEntityNode type (Node 1), named "Player Stand-in Entity": fills its
   GameObjectType and stores it in its family. */
void PlayerStandInEntityNode_Register(uint32_t family)
{
	GameObjectType_size(PlayerStandInEntityNodeType_VA) = 0xE8u;
	GameObjectType_startup(PlayerStandInEntityNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PlayerStandInEntityNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PlayerStandInEntityNodeType_VA) = PlayerStandInEntityNode_StateMachine_VA;
	GameObjectType_load(PlayerStandInEntityNodeType_VA) = PlayerStandInEntityNode_Load_VA;
	GameObjectType_collect(PlayerStandInEntityNodeType_VA) = PlayerStandInEntityNode_Collect_VA;
	GameObjectType_version(PlayerStandInEntityNodeType_VA) = 1u;
	GameObjectType_flags(PlayerStandInEntityNodeType_VA) = 0u;
	GameObjectFamily_types(family)[1] = PlayerStandInEntityNodeType_VA;
}

/* Turns a spawn group on or off, and each entity it has made with it (message 0x2AFA). */
void SpawnGroupNodeSendStateToMembers(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t eax = 0, ebp = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_node = 0;
	uint32_t t1 = 0;

	saved_node = node;
	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
	esi = saved_node + 0xE8u;
	ebp = 0x64u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
			GameObjectSendMessage(0x2AFAu, handle, eax, data, 4u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
		esi += 4u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

/* The entity a spawn group rides: what its parent carries, when the parent is a stand-in node with an
   Entity; else 0. */
uint32_t EmitterGetAttachedEntity(uint32_t emitter)
{
	uint32_t eax = 0, ignored = 0, parent = 0;

	parent = Node_parent(emitter);
	if (parent != 0u && (parent & 0x7C0000u) == 0x2C0000u && (parent & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(parent, &eax, &ignored);
		if ((eax & 0x7C0000u) != 0x80000u)
			eax = 0u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Whether a spawn group has made all it will: members_made has reached member_limit. */
uint32_t SpawnGroupNodeHasSpawnedAll(uint32_t node_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0x420u);
	esi = MEM32(eax + 0x418u);
	overflow = x86_overflow_sub32(ecx, esi, 0u);
	negative = (ecx - esi) >> 31;
	return (negative ^ overflow) == 0u;
}

/* Whether none of the entities a spawn group has made is alive (alive). */
uint32_t SpawnGroupNodeHasNoneAlive(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edx = MEM32(eax + 0x420u);
	ecx = 0u;
	if ((int32_t)edx <= 0)
		return 1u;
	eax += 0x27Cu;
	while (MEM32(eax) == 0u)
	{
		ecx++;
		eax += 4u;
		if ((int32_t)edx <= (int32_t)ecx)
			return 1u;
	}
	return 0u;
}

/* How many of the entities a spawn group has made are alive (alive). */
uint32_t SpawnGroupNodeCountAlive(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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

/* In the editor (EditorModeOn), makes a PointNode for each of a spawn group's points, turned as the
   point is. */
void SpawnGroupNodeCreatePoints(uint32_t ebx, uint32_t node, uint32_t parent, uint32_t *p_eax, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, points = 0;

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
			points = SpawnGroupNode_points(node);
			MEM32(g_esp + 0x80u) = MEM32(ebp_2 + 8u);
			eax = points + edx;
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
			GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_2);
			edi_2 = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			PointNodeSetSpawnGroupPoint(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 0x24u;
			if (edi_2 != 0u)
			{
				if (edi_2 != GameObjectLastHandle)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					GameObjectFromHandle(MEM32(g_esp), &ignored_3, &ignored, &ignored_2);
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
				points = SpawnGroupNode_points(node);
				eax = g_esp + 0x1Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				MEM32(g_esp + 0x40u) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = points + ebx_2 + 0xCu;
				eax = g_esp + 0xCCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				MEM32(g_esp + 0x18u) = 0u;
				MEM32(g_esp + 0x1Cu) = 0u;
				MEM32(g_esp + 0x20u) = 0u;
				Matrix3x3Multiply(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
				MatrixGetHeadingPitchRoll(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = SpawnGroupNode_points(node) + ebx_2;
				eax = g_esp + 0x2Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				GameObjectSetPlacement(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 8u;
	saved_version = version;
	edi = spawn_file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	MEM32(g_esp) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	vcFileReadU32(edi, esi_2 + 0x42Cu);
	vcFileReadU32(edi, esi_2 + 0x438u);
	vcFileReadU32(edi, esi_2 + 0x474u);
	vcFileReadU32(edi, esi_2 + 0x444u);
	vcFileReadU32(edi, esi_2 + 0x448u);
	vcFileReadU32(edi, esi_2 + 0x44Cu);
	vcFileReadU32(edi, esi_2 + 0x468u);
	vcFileReadU32(edi, esi_2 + 0x46Cu);
	vcFileReadU32(edi, esi_2 + 0x470u);
	vcFileReadU32(edi, esi_2 + 0x450u);
	vcFileReadU32(edi, esi_2 + 0x454u);
	vcFileReadU32(edi, esi_2 + 0x458u);
	vcFileReadU32(edi, esi_2 + 0x45Cu);
	vcFileReadU32(edi, esi_2 + 0x460u);
	vcFileReadU32(edi, esi_2 + 0x464u);
	vcFileReadU32(edi, esi_2 + 0x478u);
	vcFileReadU32(edi, esi_2 + 0x47Cu);
	vcFileReadU32(edi, esi_2 + 0x434u);
	vcFileReadU32(edi, esi_2 + 0x43Cu);
	vcFileReadU32(edi, esi_2 + 0x440u);
	vcFileReadU32(edi, esi_2 + 0x418u);
	vcFileReadU32(edi, esi_2 + 0x420u);
	vcFileReadU32(edi, esi_2 + 0x488u);
	vcFileReadU32(edi, esi_2 + 0x424u);
	vcFileReadU32(edi, esi_2 + 0x428u);
	ebx_2 = esi_2 + 0xD0u;
	vcFileReadU32(edi, ebx_2);
	ebp_2 = esi_2 + 0xD4u;
	vcFileReadU32(edi, ebp_2);
	edx = g_edx;
	eax = MEM32(esi_2 + 0xD8u);
	if (eax != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0009F686u, 1, eax);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_malloc, 0x0009F698u, 1, (MEM32(ebp_2) * 3u) << 4);
	eax = g_eax;
	MEM32(esi_2 + 0xD8u) = eax;
	ebp_2 = 0u;
	if ((int32_t)MEM32(ebx_2) > 0)
	{
		ebx_2 = 0u;
		do
		{
			FileReadTriples(edi, MEM32(esi_2 + 0xD8u) + ebx_2, 1u, &ignored_3, &ignored_2);
			FileReadMatrix(edi, ebx_2 + MEM32(esi_2 + 0xD8u) + 0xCu);
			ebx_2 += 0x30u;
			ebp_2++;
		} while ((int32_t)ebp_2 < (int32_t)MEM32(esi_2 + 0xD0u));
	}
	vcFileReadU32(edi, esi_2 + 0x48Cu);
	vcFileReadU32(edi, esi_2 + 0x490u);
	vcFileReadU32(edi, esi_2 + 0x41Cu);
	vcFileReadU32(edi, esi_2 + 0x480u);
	vcFileReadU32(edi, esi_2 + 0x498u);
	vcFileReadU32(edi, esi_2 + 0x410u);
	vcFileReadU32(edi, esi_2 + 0x4A0u);
	vcFileReadU32(edi, esi_2 + 0x4A4u);
	vcFileReadU32(edi, esi_2 + 0x4A8u);
	vcFileReadU32(edi, esi_2 + 0x4ACu);
	vcFileReadU32(edi, esi_2 + 0x4B0u);
	vcFileReadU32(edi, esi_2 + 0x430u);
	vcFileReadU32(edi, esi_2 + 0xE0u);
	ebx_2 = saved_version;
	ebp_2 = 0u;
	MEM32(esi_2 + 0x4B8u) = 0u;
	if ((int32_t)ebx_2 >= 1)
	{
		vcFileReadU32(edi, g_esp + 4u);
		vcFileReadU32(edi, esi_2 + 0x4BCu);
		vcFileReadU32(edi, esi_2 + 0x4C0u);
		vcFileReadU32(edi, esi_2 + 0x4C4u);
	}
	MEM32(esi_2 + 0x4D0u) = ebp_2;
	if ((int32_t)ebx_2 >= 2)
	{
		GameObjectLoad(edi, &eax, &ignored_2);
		MEM32(esi_2 + 0x4B8u) = eax;
		GameObjectLoad(edi, &eax, &ignored_2);
		MEM32(esi_2 + 0x4D0u) = eax;
	}
	if ((int32_t)ebx_2 > 3)
		vcFileReadU32(edi, esi_2 + 0xE4u);
	if ((int32_t)ebx_2 <= 4)
		MEM32(esi_2 + 0xDCu) = 1u;
	else
		vcFileReadU32(edi, esi_2 + 0xDCu);
	if ((int32_t)ebx_2 > 5)
		vcFileReadU32(edi, esi_2 + 0x4C8u);
	if ((int32_t)ebx_2 > 8)
		vcFileReadU32(edi, esi_2 + 0x4D4u);
	if ((int32_t)ebx_2 > 9 && (int32_t)ebx_2 < 0xE)
	{
		vcFileReadU32(edi, g_esp + 4u);
		if (MEM32(g_esp + 4u) == ebp_2)
			f0 = 0.0f;
		else
			f0 = 1.0;
		MEMF(esi_2 + 0x4DCu) = (float)f0;
	}
	if ((int32_t)ebx_2 > 0xA)
		vcFileReadU32(edi, esi_2 + 0x484u);
	if ((int32_t)ebx_2 > 0xB)
		vcFileReadU32(edi, esi_2 + 0x4D8u);
	if ((int32_t)ebx_2 > 0xC)
		vcFileReadU32(edi, esi_2 + 0x4CCu);
	if ((int32_t)ebx_2 > 0xD)
		vcFileReadU32(edi, esi_2 + 0x4DCu);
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
		GameObjectDestroyChildren(edi);
	SpawnGroupNodeCreatePoints(ebx_2, esi_2, edi, &ignored_3, &ebp_2, &edi);
	MEM32(esi_2 + 0x4B4u) = x87_ftol(FLOAT_AT(esi_2 + 0x428u));
	if ((int32_t)ebp_2 < (int32_t)MEM32(esi_2 + 0x41Cu))
	{
		eax = vcRandom();
		MEM32(esi_2 + 0x4B4u) = MEM32(esi_2 + 0x4B4u) + x86_urem64(0u, eax, MEM32(esi_2 + 0x41Cu));
	}
	g_esp = g_esp + 8u;
	return edi;
}

/* A spawn group's update: when spawn_mode, the interval and the quota say so, makes a batch of its
   entity_types at one of its points (placement), each with its AI (theme, target, path), and keeps them
   in members; a group riding an entity stops when that entity is gone. */
uint32_t SpawnGroupNodeUpdate(uint32_t group_handle)
{
	bool L_09FC6F = false, L_09FCFE = false, L_09FD13 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launching = 0, owner = 0, player = 0, points = 0, quota_jitter = 0, spawn_group_node = 0, state = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	ebp = group_handle;
	g_esp = g_esp - 0xA8u;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		spawn_group_node = eax;
	}
	else
		spawn_group_node = GameObjectLastObject;
	ebx = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	state = Node_state(spawn_group_node);
	eax = 2u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp) = 0xFFFFFFFFu;
	MEM32(g_esp + 0x90u) = 0u;
	MEM32(g_esp + 0x94u) = 2u;
	MEM32(g_esp + 0x98u) = 4u;
	MEM32(g_esp + 0x1Cu) = 0u;
	if (state == 2u || EditorModeOn != ebx || (uint32_t)SpawnGroupNode_active(spawn_group_node) == ebx)
	{
		g_esp = g_esp + 0xA8u;
		return eax;
	}
	launching = SpawnGroupNode_launching(spawn_group_node);
	if (launching != ebx)
	{
		if (launching != GameObjectLastHandle)
		{
			GameObjectFromHandle(launching, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi != ebx)
		{
			PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node), &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node), &eax, &ignored);
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == ebx)
			{
				vcSceneObjectChangeFlags(MEM32(edi + 0x194u), ebx, 0x10u);
				eax = vcSceneObjectSetCollisionGroups(MEM32(edi + 0x194u), 0x1010u);
				SpawnGroupNode_launching(spawn_group_node) = ebx;
				SpawnGroupNode_active(spawn_group_node) = ebx;
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			MEM32(g_esp + 4u) = MEM32(MEM32(MEM32(eax) + 0x30u));
			VectorSubtract(g_esp + 0x9Cu, edi + 8u, eax + 8u);
			eax = g_esp + 0x9Cu;
			f0 = Vector3DotProduct(eax, g_esp + 0x9Cu);
			f1 = x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(g_esp + 4u));
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f1, f0, 0u);
			if (!(f1 <= f0))
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			vcSceneObjectChangeFlags(MEM32(edi + 0x194u), ebx, 0x10u);
			vcSceneObjectSetCollisionGroups(MEM32(edi + 0x194u), 0x1010u);
		}
		SpawnGroupNode_launching(spawn_group_node) = ebx;
	}
	eax = SpawnGroupNodeHasSpawnedAll(ebp);
	if (eax != 0u)
	{
		Node_state(spawn_group_node) = 2;
		g_esp = g_esp + 0xA8u;
		return eax;
	}
	eax = SpawnGroupNode_spawn_mode(spawn_group_node);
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
										eax = SpawnGroupNodeCountAlive(eax);
										MEM32(g_esp + 4u) = MEM32(g_esp + 4u) + eax;
									}
									ebp++;
								} while ((int32_t)ebp < (int32_t)ebx);
							}
							eax = MEM32(g_esp + 4u);
							if (SpawnGroupNode_quota(spawn_group_node) <= (int32_t)eax)
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							SpawnGroupNode_quota(spawn_group_node) = x87_ftol(FLOAT_AT(spawn_group_node + 0x428u));
							quota_jitter = SpawnGroupNode_quota_jitter(spawn_group_node);
							overflow = 0u;
							zero = quota_jitter == 0u;
							negative = quota_jitter >> 31;
						}
						L_09FCFE = false;
						L_09FD13 = (negative ^ overflow) | zero;
						if (!L_09FD13)
						{
							eax = vcRandom();
							SpawnGroupNode_quota(spawn_group_node) += x86_urem64(0u, eax, (uint32_t)SpawnGroupNode_quota_jitter(spawn_group_node));
							L_09FD13 = true;
						}
					}
					if (!L_09FD13)
					{
						if (!L_09FD13)
						{
							eax = SpawnGroupNode_spawned(spawn_group_node);
							if (SpawnGroupNode_quota(spawn_group_node) <= (int32_t)eax)
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							eax = vcGameTime;
							if (eax < SpawnGroupNode_next_time(spawn_group_node))
							{
								g_esp = g_esp + 0xA8u;
								return eax;
							}
							f0_2 = (double)(int32_t)SpawnGroupNode_interval_jitter(spawn_group_node);
							SpawnGroupNode_next_time(spawn_group_node) = SpawnGroupNode_interval(spawn_group_node) * 0x3E8u + eax;
							if (f0_2 > 0.0f)
							{
								eax = vcRandom();
								SpawnGroupNode_next_time(spawn_group_node) += x86_urem64(0u, eax, SpawnGroupNode_interval_jitter(spawn_group_node) * 0x3E8u);
							}
							L_09FC6F = true;
						}
					}
				}
				else
				{
					if (SpawnGroupNode_quota(spawn_group_node) <= SpawnGroupNode_spawned(spawn_group_node))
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
					SpawnGroupNode_quota(spawn_group_node) = x87_ftol(FLOAT_AT(spawn_group_node + 0x428u));
					t1 = SpawnGroupNode_quota_jitter(spawn_group_node);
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
				if (eax < SpawnGroupNode_next_time(spawn_group_node))
				{
					g_esp = g_esp + 0xA8u;
					return eax;
				}
				f0_2 = (double)(int32_t)SpawnGroupNode_interval_jitter(spawn_group_node);
				SpawnGroupNode_next_time(spawn_group_node) = SpawnGroupNode_interval(spawn_group_node) * 0x3E8u + eax;
				L_09FD13 = !(f0_2 > 0.0f);
				if (!L_09FD13)
				{
					eax = vcRandom();
					SpawnGroupNode_next_time(spawn_group_node) += x86_urem64(0u, eax, SpawnGroupNode_interval_jitter(spawn_group_node) * 0x3E8u);
					L_09FD13 = true;
				}
			}
		}
	}
	if (L_09FD13)
	{
		eax = EmitterGetAttachedEntity(spawn_group_node);
		if (eax != 0u)
		{
			PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node), &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			eax = 0u;
			ebx = 1u;
			MEM32(g_esp + 0x1Cu) = 1u;
			if (edi == 0u)
			{
				SpawnGroupNode_launching(spawn_group_node) = eax;
				SpawnGroupNode_active(spawn_group_node) = eax;
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			eax = ObjectFindEmbeddedChildIndex(MEM32(edi + 0x194u), SpawnText_VA);
			points = SpawnGroupNode_points(spawn_group_node);
			SceneObjectGetAttachedTransform(MEM32(edi + 0x194u), eax, points + 0xCu, points, &ignored_3, &ignored);
			SpawnGroupNode_point_count(spawn_group_node) = ebx;
		}
		if ((uint32_t)SpawnGroupNode_placement(spawn_group_node) == 0u)
		{
			ObjectHandleIsAlive(Players(0), &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				eax = Players(0);
				if (eax != GameObjectLastHandle)
					GameObjectFromHandle(eax, &player, &ignored, &ignored_2);
				else
					player = GameObjectLastObject;
				entity = Player_entity(player);
				if (entity != GameObjectLastHandle)
					GameObjectFromHandle(entity, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				ebp = 0u;
				if (SpawnGroupNode_point_count(spawn_group_node) <= 0)
					SpawnGroupNode_point(spawn_group_node) = (int16_t)MEM16(g_esp + 0x18u);
				else
				{
					ecx = 0u;
					ebx = eax + 8u;
					do
					{
						edi = (ecx * 3u) << 4;
						f0 = VectorDistance(ebx, SpawnGroupNode_points(spawn_group_node) + edi);
						if (f0 > FLOAT_AT(g_esp + 0x14u))
						{
							MEMF(g_esp + 0x14u) = (float)f0;
							MEM32(g_esp + 0x18u) = ebp;
						}
						SceneRaycastIsClear(ebx, SpawnGroupNode_points(spawn_group_node) + edi, &eax, &ebp);
						if (eax == 0u)
							MEM32(g_esp) = ebp;
						ebp++;
						ecx = (int16_t)ebp;
					} while ((int32_t)ecx < SpawnGroupNode_point_count(spawn_group_node));
					if (MEM16(g_esp) != 0xFFFFu)
						SpawnGroupNode_point(spawn_group_node) = (int16_t)MEM16(g_esp);
					else
						SpawnGroupNode_point(spawn_group_node) = (int16_t)MEM16(g_esp + 0x18u);
				}
			}
		}
		eax = MEM32(g_esp + 0x1Cu);
		ebp = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		if (eax == 0u)
		{
			eax = (uint32_t)SpawnGroupNode_counts(spawn_group_node)[2] + SpawnGroupNode_counts(spawn_group_node)[1] + SpawnGroupNode_counts(spawn_group_node)[0];
			if ((int32_t)eax <= (int32_t)ebp)
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			ebx = spawn_group_node + 0x454u;
			MEM32(g_esp + 4u) = ebx;
		}
		else
		{
			ebx = spawn_group_node + 0x454u;
			eax = 1u;
			MEM32(g_esp + 4u) = ebx;
		}
		for (;;)
		{
			ecx = MEM32(spawn_group_node + 0x420u);
			edx = 0u;
			eax--;
			MEM32(g_esp + 0x14u) = eax;
			if ((int32_t)MEM32(spawn_group_node + 0x418u) <= (int32_t)ecx)
				break;
			if (MEM32(spawn_group_node + 0x410u) == 1u)
			{
				t3 = MEM32(spawn_group_node + 0x414u) + 1u;
				eax = t3;
				MEM32(spawn_group_node + 0x414u) = eax;
				if ((int32_t)t3 < 0 || (int32_t)MEM32(spawn_group_node + 0xD0u) <= (int32_t)eax)
					MEM32(spawn_group_node + 0x414u) = edx;
			}
			MEMF(g_esp + 8u) = (float)FLOAT_AT(((MEM32(spawn_group_node + 0x414u) * 3u) << 4) + MEM32(spawn_group_node + 0xD8u));
			MEMF(g_esp + 0xCu) = (float)FLOAT_AT(((MEM32(spawn_group_node + 0x414u) * 3u) << 4) + MEM32(spawn_group_node + 0xD8u) + 4u);
			MEMF(g_esp + 0x10u) = (float)FLOAT_AT(((MEM32(spawn_group_node + 0x414u) * 3u) << 4) + MEM32(spawn_group_node + 0xD8u) + 8u);
			x86_rep_stos32(g_esp + 0x34u, 0u, 0x17u);
			ecx = MEM32(g_esp + 0xCu);
			MEM32(g_esp + 0x68u) = 0u;
			MEM32(g_esp + 0x40u) = 0u;
			MEM32(g_esp + 0x44u) = 0u;
			MEM32(g_esp + 0x48u) = 0u;
			MEM32(g_esp + 0x34u) = MEM32(g_esp + 8u);
			MEM32(g_esp + 0x3Cu) = MEM32(g_esp + 0x10u);
			t4 = MEM32(spawn_group_node + 0x410u);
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
			MatrixGetHeadingPitchRoll(((MEM32(spawn_group_node + 0x414u) * 3u) << 4) + MEM32(spawn_group_node + 0xD8u) + 0xCu, g_esp + 0x24u, g_esp + 0x28u, g_esp + 0x2Cu);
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
			eax = MEM32(spawn_group_node + 0x47Cu);
			MEM32(g_esp + 0x20u) = ebp + 1u;
			MEM32(g_esp + 0x78u) = 0xFFFFFFFFu;
			if (eax != 2u)
				MEM32(g_esp + 0x78u) = eax;
			GameObjectCreate(2u, MEM32(ebx - 0x10u), g_esp + 0x34u, 0x5Cu, &eax, &ignored, &ignored_2);
			edi = eax;
			MEM32(g_esp + 0x30u) = edi;
			if (edi == 0u)
				break;
			if (edi != GameObjectLastHandle)
			{
				GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
				ebp = eax;
			}
			else
				ebp = GameObjectLastObject;
			MEM32(ebp + 0x240u) = MEM32(spawn_group_node + 0x4D8u);
			eax = MEM32(g_esp + 0x1Cu);
			MEM32(ebp + 0x260u) = MEM32(spawn_group_node + 0x4DCu);
			if (eax != 0u)
			{
				vcSceneObjectChangeFlags(MEM32(ebp + 0x194u), 0x10u, 0u);
				vcSceneObjectSetCollisionGroups(MEM32(ebp + 0x194u), 0x1010u);
				MEM32(spawn_group_node + 0x278u) = edi;
			}
			if (MEM32(MEM32(MEM32(ebp) + 0xE8u)) != 0u)
			{
				LevelTerrainGetHeight(ebp + 8u, &ignored_3, &ebx, &ebp, &spawn_group_node, &f0);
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
			eax = EntityAIAllocate(MEM32(ebx + 8u));
			MEM32(ebp + 0x198u) = eax;
			eax = EntityAIFromIndex(eax);
			entity_ai = eax;
			EntityAI_behaviour_instance(entity_ai) = -1;
			EntityAI_kind(entity_ai) = 1;
			EntityAI_attention_radius(entity_ai) = MEM32(spawn_group_node + 0x42Cu);
			eax = MEM32(spawn_group_node + 0x430u);
			EntityAI_battle_range(entity_ai) = eax;
			if (eax == 0u)
				EntityAI_battle_range(entity_ai) = 0x3E8;
			eax = MEM32(g_esp + 4u);
			EntityAI_group_limit(entity_ai) = MEM32(eax + 0x14u);
			MEM32(entity_ai + 0x30u) = MEM32(spawn_group_node + 0x434u);
			EntityAI_behaviour(entity_ai) = MEM32(eax + 8u);
			EntityAI_origin_BITS(entity_ai)[0] = MEM32(g_esp + 8u);
			EntityAI_origin_BITS(entity_ai)[1] = MEM32(g_esp + 0xCu);
			EntityAI_origin_BITS(entity_ai)[2] = MEM32(g_esp + 0x10u);
			EntityAI_destination_BITS(entity_ai)[0] = MEM32(g_esp + 8u);
			EntityAI_destination_BITS(entity_ai)[1] = MEM32(g_esp + 0xCu);
			EntityAI_destination_BITS(entity_ai)[2] = MEM32(g_esp + 0x10u);
			EntityAI_transform(entity_ai) = MEM32(spawn_group_node + 0x480u);
			EntityAI_start_mode(entity_ai) = MEM32(spawn_group_node + 0x484u);
			EntityAI_skill(entity_ai) = MEM32(spawn_group_node + 0x438u);
			EntityAI_skill_tier(entity_ai) = MEM32(spawn_group_node + 0x43Cu);
			AISetAimScatterFromSkill(entity_ai);
			EntityAISetSkillTier(entity_ai);
			EntityAI_group_mode(entity_ai) = MEM32(spawn_group_node + 0x4A0u);
			EntityAI_group_spacing(entity_ai) = MEM32(spawn_group_node + 0x4A4u);
			EntityAI_formation(entity_ai) = MEM32(spawn_group_node + 0x4A8u);
			EntityAI_activity_radius_BITS(entity_ai) = MEM32(spawn_group_node + 0x474u);
			EntityAI_group_id(entity_ai) = MEM32(spawn_group_node + 0x4B0u);
			EntityAI_group_refresh(entity_ai) = MEM32(spawn_group_node + 0x4ACu);
			EntityAI_channels(entity_ai) = MEM32(spawn_group_node + 0xDCu);
			EntityAISetKind(eax, EntityAIs_VA, ebp, MEM32(MEM32(ebp) + 0xFCu));
			EntityAI_assigned_target(entity_ai) = MEM32(spawn_group_node + 0x4B8u);
			EntityAI_target_type(entity_ai) = MEM32(spawn_group_node + 0x4D4u);
			ebx = entity_ai + 8u;
			FlagsSetMask(ebx, 1u, MEM32(spawn_group_node + 0x4BCu));
			FlagsSetMask(ebx, 4u, MEM32(spawn_group_node + 0x4C0u));
			FlagsSetMask(ebx, 2u, MEM32(spawn_group_node + 0x4C4u));
			FlagsSetMask(ebx, 8u, MEM32(spawn_group_node + 0x4C8u));
			FlagsSetMask(ebx, 0x20u, MEM32(spawn_group_node + 0x4CCu));
			FlagsSetMask(entity_ai, 8u, MEM32(spawn_group_node + 0xE0u) & 8u);
			FlagsSetMask(entity_ai, 0x10u, MEM32(spawn_group_node + 0xE0u) & 0x10u);
			FlagsSetMask(entity_ai, 0x20u, MEM32(spawn_group_node + 0xE0u) & 0x20u);
			FlagsSetMask(entity_ai, 0x100u, MEM32(spawn_group_node + 0xE0u) & 0x100u);
			EntityAI_flags(entity_ai) |= 4u;
			eax = MEM32(spawn_group_node + 0x47Cu);
			if (eax != 2u)
			{
				MEM32(ebp + 0x184u) = eax;
				EntityAI_team(entity_ai) = MEM32(spawn_group_node + 0x47Cu);
			}
			else
			{
				MEM32(ebp + 0x184u) = 0xFFFFFFFFu;
				EntityAI_team(entity_ai) = -1;
			}
			ebx = MEM32(g_esp + 0x30u);
			EntityAI_owner(entity_ai) = ebx;
			eax = MEM32(spawn_group_node + 0x498u);
			if (eax != 0xFFFFFFFFu)
				AISetTheme(entity_ai, eax);
			owner = EntityAI_owner(entity_ai);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			AIInitialize(entity_ai, eax);
			MEM32(spawn_group_node + MEM32(spawn_group_node + 0x420u) * 4u + 0xE8u) = ebx;
			MEM32(spawn_group_node + MEM32(spawn_group_node + 0x420u) * 4u + 0x27Cu) = 1u;
			eax = MEM32(spawn_group_node + 0x4D0u);
			edx = MEM32(spawn_group_node + 0x420u) + 1u;
			MEM32(spawn_group_node + 0x40Cu) = MEM32(spawn_group_node + 0x40Cu) + 1u;
			MEM32(spawn_group_node + 0x420u) = edx;
			if (eax != 0u && (eax & 0x3F800u) == 0x7000u)
			{
				AILeavePath(entity_ai);
				edx = MEM32(spawn_group_node + 0x4D0u);
				if ((edx & 0x3F800u) == 0x7000u)
				{
					eax = MEM32(spawn_group_node + 0xE4u);
					ecx = 1u;
					if (((eax >> 8) & 2u) != 0u)
						ecx = 0xFFFFFFFFu;
					AIAssignPath(entity_ai, edx, ecx, eax);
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

/* A spawn group's update as installed: SpawnGroupNodeUpdate with its handle. */
uint32_t SpawnGroupNodeUpdateFromHandle(uint32_t entry)
{
	uint32_t stack = 0;

	stack = GameObjectEntry_handle(entry);
	return SpawnGroupNodeUpdate(stack);
}

/* A SpawnGroupNode's start: copies the template, makes room for three points, no members, the spawn
   settings at their defaults, installs its update and makes the points' PointNodes. */
void SpawnGroupNodeInitialize(uint32_t data, uint32_t node, uint32_t entry, uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, node_start = 0, spawn_group_node = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;

	saved_entry = entry;
	ebp = handle;
	node_start = data;
	spawn_group_node = node;
	edx = NodeInitFromStart(ebp, node_start);
	Node_flags(spawn_group_node) |= 0x142u;
	MEM32(saved_entry + 8u) = SpawnGroupNodeUpdateFromHandle_VA;
	edi = 0u;
	if ((int32_t)NodeStart_argument(node_start) < 0)
		return;
	ebx = 3u;
	SpawnGroupNode_point_capacity(spawn_group_node) = 3;
	g_edx = edx;
	x86_call(crt_malloc, 0x000A067Fu, 1, 0x90u);
	eax = g_eax;
	SpawnGroupNode_points(spawn_group_node) = eax;
	SpawnGroupNode_point_count(spawn_group_node) = edi;
	SpawnGroupNode_next_time(spawn_group_node) = vcGameTime;
	SpawnGroupNode_entity_types(spawn_group_node)[1] = -1;
	SpawnGroupNode_entity_types(spawn_group_node)[2] = -1;
	SpawnGroupNode_theme(spawn_group_node) = -1;
	SpawnGroupNode_point(spawn_group_node) = -1;
	SpawnGroupNode_active(spawn_group_node) = 1;
	SpawnGroupNode_ai_channels(spawn_group_node) = 1u;
	SpawnGroupNode_target_type(spawn_group_node) = -1;
	SpawnGroupNode_attention_radius(spawn_group_node) = edi;
	SpawnGroupNode_battle_range(spawn_group_node) = edi;
	SpawnGroupNode_entity_types(spawn_group_node)[0] = 4;
	SpawnGroupNode_counts(spawn_group_node)[0] = edi;
	SpawnGroupNode_counts(spawn_group_node)[1] = edi;
	SpawnGroupNode_counts(spawn_group_node)[2] = edi;
	SpawnGroupNode_skill(spawn_group_node) = 3;
	SpawnGroupNode_activity_radius_BITS(spawn_group_node) = edi;
	SpawnGroupNode_group_limits(spawn_group_node)[0] = edi;
	SpawnGroupNode_group_limits(spawn_group_node)[1] = edi;
	SpawnGroupNode_group_limits(spawn_group_node)[2] = edi;
	MEM32(spawn_group_node + 0x488u) = edi;
	MEM32(spawn_group_node + 0x478u) = edi;
	SpawnGroupNode_side(spawn_group_node) = edi;
	MEM32(spawn_group_node + 0x434u) = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[0] = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[1] = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[2] = edi;
	SpawnGroupNode_skill_tier(spawn_group_node) = edi;
	SpawnGroupNode_interval(spawn_group_node) = edi;
	MEM32(spawn_group_node + 0x440u) = edi;
	SpawnGroupNode_member_limit(spawn_group_node) = edi;
	SpawnGroupNode_spawn_mode(spawn_group_node) = edi;
	SpawnGroupNode_members_made(spawn_group_node) = edi;
	SpawnGroupNode_ai_transform(spawn_group_node) = edi;
	SpawnGroupNode_ai_start_mode(spawn_group_node) = edi;
	MEM32(spawn_group_node + 0x428u) = edi;
	SpawnGroupNode_quota(spawn_group_node) = edi;
	SpawnGroupNode_placement(spawn_group_node) = edi;
	SpawnGroupNode_group_mode(spawn_group_node) = edi;
	SpawnGroupNode_group_spacing(spawn_group_node) = edi;
	SpawnGroupNode_formation(spawn_group_node) = edi;
	SpawnGroupNode_group_refresh(spawn_group_node) = edi;
	SpawnGroupNode_group_id(spawn_group_node) = edi;
	SpawnGroupNode_spawned(spawn_group_node) = edi;
	SpawnGroupNode_ai_flags(spawn_group_node) = edi;
	SpawnGroupNode_target(spawn_group_node) = edi;
	SpawnGroupNode_ai_flag_settings(spawn_group_node)[0] = edi;
	SpawnGroupNode_ai_flag_settings(spawn_group_node)[1] = edi;
	SpawnGroupNode_ai_flag_settings(spawn_group_node)[2] = edi;
	SpawnGroupNode_ai_flag_settings(spawn_group_node)[3] = edi;
	SpawnGroupNode_ai_flag_settings(spawn_group_node)[4] = edi;
	SpawnGroupNode_path(spawn_group_node) = edi;
	SpawnGroupNode_path_options(spawn_group_node) = edi;
	SpawnGroupNode_launching(spawn_group_node) = edi;
	SpawnGroupNode_friendly_reticle(spawn_group_node) = edi;
	SpawnGroupNode_launch_speed_BITS(spawn_group_node) = edi;
	eax = spawn_group_node + 0x27Cu;
	ecx = 0x64u;
	do
	{
		MEM32(eax - 0x194u) = edi;
		MEM32(eax) = edi;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 4u;
	} while (t1 != 1u);
	SpawnGroupNodeCreatePoints(ebx, spawn_group_node, ebp, &ignored, &ebp, &edi);
}

/* The SpawnGroupNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnGroupNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, object_2 = 0, spawn_group_node = 0;
	uint32_t saved_object = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id == 0x2AF9u)
				return 1u;
			if (id == 0x2AFAu)
			{
				SpawnGroupNodeSendStateToMembers(handle, data, object);
				return 1u;
			}
			if (id != 0xF001u)
			{
				if (id != 0x2B8Eu)
				{
					if (id != 0x3F1u)
					{
						if (id != 0x3EDu)
						{
							if (id == 0xF003u)
							{
								EntityFindNearestObject(data, object);
								return 1u;
							}
							if (id != 0xFFFAu)
								return 0u;
							NodeDestroySubtree(handle, &ignored, &game_object_entry);
							spawn_group_node = saved_object;
							g_edx = game_object_entry;
							x86_call(crt_free, 0x000A0A21u, 1, SpawnGroupNode_points(spawn_group_node));
							SpawnGroupNode_points(spawn_group_node) = 0u;
							return 1u;
						}
						edi = data;
						esi = object + 0xE8u;
						ebp = 0x64u;
						do
						{
							eax = MEM32(esi);
							if (eax != 0u)
								GameObjectSendMessage(0x3EDu, handle, eax, edi, 4u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
							esi += 4u;
							t1 = ebp;
							ebp = t1 - 1u;
						} while (t1 != 1u);
						return 1u;
					}
					edi = data;
					esi = object + 0xE8u;
					ebp = 0x64u;
					do
					{
						eax = MEM32(esi);
						if (eax != 0u)
							GameObjectSendMessage(0x3F1u, handle, eax, edi, 4u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
						esi += 4u;
						t2 = ebp;
						ebp = t2 - 1u;
					} while (t2 != 1u);
					return 1u;
				}
				spawn_group_node = object;
				Node_state(spawn_group_node) = 1;
				SpawnGroupNodeUpdate(handle);
				Node_state(spawn_group_node) = 2;
				return 1u;
			}
			edi = data;
			esi = object + 0xE8u;
			ebp = 0x64u;
			do
			{
				eax = MEM32(esi);
				if (eax != 0u)
					GameObjectSendMessage(0xF001u, handle, eax, edi, 0x28u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
				esi += 4u;
				t3 = ebp;
				ebp = t3 - 1u;
			} while (t3 != 1u);
			return 1u;
		}
		object_2 = object;
		SpawnGroupNodeDraw(handle, object_2, data);
		return 1u;
	}
	node = object;
	SpawnGroupNodeInitialize(data, node, game_object_entry, handle);
	return 1u;
}

/* Registers the SpawnGroupNode type (Node 15), the levels' "spawn group", "battle pods", "pod spawn":
   fills its GameObjectType and stores it in its family. */
void SpawnGroupNode_Register(uint32_t family)
{
	GameObjectType_size(SpawnGroupNodeType_VA) = 0x4E0u;
	GameObjectType_startup(SpawnGroupNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SpawnGroupNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SpawnGroupNodeType_VA) = SpawnGroupNode_StateMachine_VA;
	GameObjectType_load(SpawnGroupNodeType_VA) = SpawnGroupNode_Load_VA;
	GameObjectType_collect(SpawnGroupNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(SpawnGroupNodeType_VA) = 0xEu;
	GameObjectType_flags(SpawnGroupNodeType_VA) = 0u;
	GameObjectFamily_types(family)[15] = SpawnGroupNodeType_VA;
}

/* Loads, once, the three splash sounds and the sound of a bullet hitting water. */
void WaterNodeInitSounds(void)
{
	if ((uint32_t)WaterSoundsMade == 0u)
	{
		vcObjectListCreate(WaterSplashSounds_VA, 1u, Splash1MWavText_VA, 0x41A00000u, 0x43340000u);
		vcObjectListCreate(WaterSplashSounds(1), 1u, Splash2MWavText_VA, 0x41A00000u, 0x43340000u);
		vcObjectListCreate(WaterSplashSounds(2), 1u, Splash3MWavText_VA, 0x41A00000u, 0x43340000u);
		vcObjectListCreate(WaterBulletHitSounds_VA, 2u, BulletHitsWaterMWavText_VA, 0x42C80000u, 0x447A0000u);
	}
	WaterSoundsMade = 1u;
}

/* Collects a node (Node_Collect) and the vcObject it holds at +0xD4 (vcObjectCollectChanged), returning
   the two results ORed. The Collect of SkyNode and WaterNode. */
uint32_t SkyWaterNode_Collect(uint32_t object_handle, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	esi = saved_list;
	eax = Node_Collect(edi, esi);
	edi = eax;
	eax = vcObjectCollectChanged(MEM32(ebx + 0xD4u), esi);
	eax |= edi;
	return eax;
}

/* The WaterNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t WaterNode_Shutdown(void)
{
	uint32_t eax = 0, esi = 0;

	eax = WaterSecondaryScene;
	esi = 0u;
	if (eax != 0u)
	{
		vcObjectRelease(eax);
		WaterSecondaryScene = esi;
	}
	eax = WaterPrimaryScene;
	if (eax != esi)
	{
		vcObjectRelease(eax);
		WaterPrimaryScene = esi;
	}
	if ((uint32_t)WaterSoundsMade != esi)
	{
		vcObjectListRelease(WaterSplashSounds_VA);
		vcObjectListRelease(WaterSplashSounds(1));
		vcObjectListRelease(WaterSplashSounds(2));
		vcObjectListRelease(WaterBulletHitSounds_VA);
	}
	eax = WaterThunderSound;
	WaterSoundsMade = esi;
	if (eax != esi)
	{
		g_eax = eax;
		eax = vcObjectRelease(eax);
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
	uint32_t eax = 0, ignored = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, p_ecx, &ignored);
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

/* Plays one of the three splash sounds, picked at random, at a point. */
uint32_t WaterPlayRandomSplash(uint32_t point)
{
	uint32_t eax = 0;
	uint32_t stack = 0, saved_point = 0;

	saved_point = point;
	eax = WaterSoundsMade;
	if (eax != 0u)
	{
		eax = vcRandomCosmetic();
		stack = saved_point;
		eax = vcObjectListGetNext(x86_urem64(0u, eax, 3u) * 9u * 8u + WaterSplashSounds_VA);
		eax = vcSoundPlayAtPoint(eax, stack);
	}
	return eax;
}

/* When the water sounds are loaded, plays the BulletHitsWaterMWavText sound at 0x20F248 at point through
   vcObjectListGetNext and vcSoundPlayAtPoint. */
uint32_t WaterPlayBulletHitSound(uint32_t point)
{
	uint32_t eax = 0;
	uint32_t saved_point = 0;

	eax = WaterSoundsMade;
	if (eax != 0u)
	{
		saved_point = point;
		eax = vcObjectListGetNext(WaterBulletHitSounds_VA);
		eax = vcSoundPlayAtPoint(eax, saved_point);
	}
	return eax;
}

/* Each frame, draws the rain or dust of the water nodes of kind 1 and, every 9 to 29 seconds outside the
   editor, rolls thunder from a random place high above. */
uint32_t WaterNodesUpdateWithThunder(uint32_t ecx, uint32_t camera)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, sound_handle = 0;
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
				GameObjectFromHandle(eax, &eax, &ecx, &ignored);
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
					f0 = vcRandomCosmeticSpread();
					MEM32(g_esp + 4u) = 0x447A0000u;
					MEMF(g_esp) = (float)x87_round(f0 * 6e+03);
					f0 = vcRandomCosmeticSpread();
					sound_handle = WaterThunderSound;
					MEMF(g_esp + 8u) = (float)x87_round(f0 * 6e+03);
					vcSoundPlayAtPoint(sound_handle, g_esp);
					eax = vcRandomCosmetic();
					WaterThunderTime = x86_urem64(0u, eax, 0x4E20u) + vcGameTime + 0x251Cu;
				}
				vcLineEffectDraw(esi, MEM32(esi + 0xD4u), ebp, 0u, 0u, 0u, &ecx, &ebx, &ebp, &edi);
			}
		}
		eax = saved_eax;
		ebx++;
	} while ((int32_t)ebx < (int32_t)eax);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The water that a point lies over, by x and z, among the water nodes of kind 0; 0 for none. */
void WaterNodeFindObjectAtPoint(uint32_t point, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0;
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
				GameObjectFromHandle(eax, &eax, p_ecx, &ignored);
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
							*p_ecx = BoundingBoxTransformByMatrix(g_esp, eax + 0x60u, eax, eax + 0x24u);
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
						*p_ecx = BoundingBoxTransformByMatrix(g_esp, eax + 0x60u, eax, eax + 0x24u);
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

/* Loads anew the two particle systems the water nodes share, the ripples' and the splashes' (the two
   names given); when reregister is set it first takes them off every water node and then gives the new
   ones back. */
void WaterObjectsRebuild(uint32_t primary_name, uint32_t secondary_name, uint32_t reregister)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
						GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
						esi = eax;
					}
					else
						esi = GameObjectLastObject;
					if (MEM32(esi + 0xD0u) == 0u)
					{
						WaterSetRippleParticles(MEM32(esi + 0xD4u), 0u, &ebx, &ebp);
						ObjectSetSecondarySceneObject(MEM32(esi + 0xD4u), 0u, &ebx, &ebp);
					}
					esi = 0u;
				}
				ebp++;
			} while ((int32_t)ebp < (int32_t)ebx);
		}
		eax = WaterSecondaryScene;
		if (eax != esi)
		{
			vcObjectRelease(eax);
			WaterSecondaryScene = esi;
		}
		eax = WaterPrimaryScene;
		if (eax != esi)
		{
			vcObjectRelease(eax);
			WaterPrimaryScene = esi;
		}
	}
	eax = saved_secondary_name;
	if (MEM8(eax) != 0u && WaterSecondaryScene == esi)
	{
		eax = vcObjectGet(0xBu, eax);
		WaterSecondaryScene = eax;
		if (eax != esi)
		{
			vcSceneObjectChangeFlags(eax, esi, 0x14u);
			eax = WaterSecondaryScene;
			vcObjectCacheResolve(&eax, &ignored_2);
			MEM32(eax + 0x104u) = esi;
			MEM32(eax + 0x100u) = esi;
		}
	}
	eax = saved_primary_name;
	if (MEM8(eax) != 0u && WaterPrimaryScene == esi)
	{
		eax = vcObjectGet(0xBu, eax);
		WaterPrimaryScene = eax;
		if (eax != esi)
		{
			vcSceneObjectChangeFlags(eax, esi, 0x14u);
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
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
					esi = eax;
				}
				else
					esi = GameObjectLastObject;
				if (MEM32(esi + 0xD0u) == 0u)
				{
					WaterSetRippleParticles(MEM32(esi + 0xD4u), WaterPrimaryScene, &ebx, &ebp);
					ObjectSetSecondarySceneObject(MEM32(esi + 0xD4u), WaterSecondaryScene, &ebx, &ebp);
				}
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)ebx);
	}
}

/* Gives a water node's water the shared ripple and splash particle systems, loading them first if they
   are not there (WaterObjectsRebuild). */
void WaterNodeSetSharedObjects(uint32_t ebx, uint32_t ebp, uint32_t node)
{
	uint32_t eax = 0;

	eax = WaterPrimaryScene;
	if (eax == 0u || WaterSecondaryScene == 0u)
	{
		WaterObjectsRebuild(WaterRippleParticlesText_VA, WaterNodeSplashParticlesText_VA, 0u);
		eax = WaterPrimaryScene;
	}
	if (eax != 0u)
		WaterSetRippleParticles(WaterNode_object(node), eax, &ebx, &ebp);
	eax = WaterSecondaryScene;
	if (eax != 0u)
		ObjectSetSecondarySceneObject(WaterNode_object(node), eax, &ebx, &ebp);
}

/* A WaterNode's start: copies the template, takes the water of its kind and, for water, shows it, makes
   it collidable and gives it the shared ripples and splashes. */
void WaterNodeInitialize(uint32_t node, uint32_t handle, uint32_t ebp, uint32_t data)
{
	uint32_t argument = 0, eax = 0, object = 0, water_node = 0;

	water_node = node;
	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	WaterNode_kind(water_node) = argument;
	if (argument == 0u)
	{
		eax = vcObjectAddRef(NodeStart_object(data));
		WaterNode_object(water_node) = eax;
		vcSceneObjectChangeFlags(eax, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(WaterNode_object(water_node), 4u);
		WaterNodeSetSharedObjects(handle, ebp, water_node);
	}
	else if ((int32_t)argument <= 0 || (int32_t)argument > 2)
		WaterNode_object(water_node) = 0u;
	else
	{
		eax = vcObjectAddRef(NodeStart_object(data));
		WaterNode_object(water_node) = eax;
	}
	if ((uint32_t)WaterNode_kind(water_node) != 2u)
	{
		Node_state(water_node) = 1;
		return;
	}
	object = WaterNode_object(water_node);
	if (object == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x14Cu) = 0x1CFE1u;
		Node_state(water_node) = 1;
		return;
	}
	if (object == 0u || (object & ~0xFFFFFFu) != 0u)
	{
		Node_state(water_node) = 1;
		return;
	}
	vcObjectCacheHandle = object;
	eax = MEM32((object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(object >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x14Cu) = 0x1CFE1u;
	Node_state(water_node) = 1;
}

/* The WaterNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t WaterNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_3 = 0, water_node = 0, water_node_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		WaterNodeInitialize(object, handle, ebp, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF9u)
	{
		water_node = object;
		object_3 = WaterNode_object(water_node);
		if (object_3 == 0u || (uint32_t)WaterNode_kind(water_node) != 0u)
			return 1u;
		SceneObjectSetTransform(object_3, water_node + 0x88u, water_node + 0x7Cu);
		return 1u;
	}
	if (id == 0x2AF8u)
	{
		GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
		return 1u;
	}
	if (id == 0x2AFBu)
	{
		MEM32(data) = WaterNode_object(object);
		return 1u;
	}
	if (id == 0x2AFCu)
	{
		WaterNodeCopy(saved_object, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	NodeDestroySubtree(handle, &ignored, &ignored_3);
	water_node_2 = saved_object;
	vcObjectRelease(WaterNode_object(water_node_2));
	WaterNode_object(water_node_2) = 0u;
	return 1u;
}

/* Reads an object of the WaterNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t WaterNode_Load(uint32_t esi, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	ebx = version;
	ebp = file;
	g_esp = g_esp - 0x80u;
	NodeLoad(ebp, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x80u;
		return eax;
	}
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	edi_2 = esi_2 + 0xD0u;
	vcFileReadU32(ebp, edi_2);
	eax = vcObjectLoad(ebp);
	edi_2 = MEM32(edi_2);
	MEM32(esi_2 + 0xD4u) = eax;
	if (edi_2 != 0u || eax == 0u)
	{
		if (edi_2 == 2u)
		{
			vcObjectCacheResolve(&eax, &ignored_2);
			if (eax == 0u)
			{
				g_esp = g_esp + 0x80u;
				return saved_eax;
			}
			MEM32(eax + 0x14Cu) = 0x1CFE1u;
			g_esp = g_esp + 0x80u;
			return saved_eax;
		}
		if (edi_2 != 1u)
		{
			g_esp = g_esp + 0x80u;
			return saved_eax;
		}
		vcObjectCacheResolve(&eax, &ignored_2);
		if (MEM32(eax) != edi_2)
		{
			g_esp = g_esp + 0x80u;
			return saved_eax;
		}
		eax = LevelObjectGetTypeFlags();
		if ((eax & 1u) == 0u || WaterThunderSound != 0u)
		{
			g_esp = g_esp + 0x80u;
			return saved_eax;
		}
		eax = vcObjectCreate(0x1Du);
		WaterThunderSound = eax;
		eax = vcObjectGet(0xFu, RollingThunderLoopMWavText_VA);
		esi_2 = eax;
		SoundSlotSetObject(WaterThunderSound, esi_2);
		SoundObjectSetRange(WaterThunderSound, 0x44FA0000u, 0x469C4000u);
		vcObjectRelease(esi_2);
		eax = vcRandomCosmetic();
		WaterThunderTime = x86_urem64(0u, eax, 0x2710u) + vcGameTime;
		g_esp = g_esp + 0x80u;
		return saved_eax;
	}
	vcSceneObjectChangeFlags(eax, edi_2, 0x14u);
	vcSceneObjectSetCollisionGroups(MEM32(esi_2 + 0xD4u), 4u);
	if ((int32_t)ebx < 1)
	{
		WaterNodeSetSharedObjects(ebx, ebp, esi_2);
		g_esp = g_esp + 0x80u;
		return saved_eax;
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
	vcFileReadBytes(ebp, g_esp + 0x40u, 0x40u);
	vcFileReadBytes(ebp, g_esp, 0x40u);
	if (WaterPrimaryScene == 0u || WaterSecondaryScene == 0u)
		WaterObjectsRebuild(g_esp + 0x40u, g_esp, 1u);
	WaterNodeInitSounds();
	WaterNodeSetSharedObjects(ebx, ebp, esi_2);
	g_esp = g_esp + 0x80u;
	return saved_eax;
}

/* Registers the WaterNode type (Node 16), its assets fx_water_splash01 and the splash sounds: fills its
   GameObjectType and stores it in its family. */
void WaterNode_Register(uint32_t family)
{
	GameObjectType_size(WaterNodeType_VA) = 0xD8u;
	GameObjectType_startup(WaterNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(WaterNodeType_VA) = WaterNode_Shutdown_VA;
	GameObjectType_state_machine(WaterNodeType_VA) = WaterNode_StateMachine_VA;
	GameObjectType_load(WaterNodeType_VA) = WaterNode_Load_VA;
	GameObjectType_collect(WaterNodeType_VA) = SkyWaterNode_Collect_VA;
	GameObjectType_version(WaterNodeType_VA) = 1u;
	GameObjectType_flags(WaterNodeType_VA) = 0u;
	GameObjectFamily_types(family)[16] = WaterNodeType_VA;
}

/* Copies one node of the path graph (PathGraphNode). */
void PathNodeCopy(uint32_t destination, uint32_t source)
{
	uint32_t path_graph_node = 0, path_graph_node_2 = 0;

	path_graph_node = source;
	path_graph_node_2 = destination;
	PathGraphNode_open(path_graph_node_2) = PathGraphNode_open(path_graph_node);
	PathGraphNode_dead_end(path_graph_node_2) = PathGraphNode_dead_end(path_graph_node);
	PathGraphNode_index(path_graph_node_2) = PathGraphNode_index(path_graph_node);
	PathGraphNode_object(path_graph_node_2) = PathGraphNode_object(path_graph_node);
	PathGraphNode_position_BITS(path_graph_node_2)[0] = PathGraphNode_position_BITS(path_graph_node)[0];
	PathGraphNode_position_BITS(path_graph_node_2)[1] = PathGraphNode_position_BITS(path_graph_node)[1];
	PathGraphNode_position_BITS(path_graph_node_2)[2] = PathGraphNode_position_BITS(path_graph_node)[2];
	PathGraphNode_neighbour_count(path_graph_node_2) = PathGraphNode_neighbour_count(path_graph_node);
	PathGraphNode_link_range(path_graph_node_2) = PathGraphNode_link_range(path_graph_node);
	PathGraphNode_neighbours(path_graph_node_2)[0] = PathGraphNode_neighbours(path_graph_node)[0];
	PathGraphNode_neighbours(path_graph_node_2)[1] = PathGraphNode_neighbours(path_graph_node)[1];
	PathGraphNode_neighbours(path_graph_node_2)[2] = PathGraphNode_neighbours(path_graph_node)[2];
	PathGraphNode_neighbours(path_graph_node_2)[3] = PathGraphNode_neighbours(path_graph_node)[3];
	PathGraphNode_neighbours(path_graph_node_2)[4] = PathGraphNode_neighbours(path_graph_node)[4];
	PathGraphNode_neighbours(path_graph_node_2)[5] = PathGraphNode_neighbours(path_graph_node)[5];
	PathGraphNode_neighbours(path_graph_node_2)[6] = PathGraphNode_neighbours(path_graph_node)[6];
	PathGraphNode_neighbours(path_graph_node_2)[7] = PathGraphNode_neighbours(path_graph_node)[7];
	PathGraphNode_neighbours(path_graph_node_2)[8] = PathGraphNode_neighbours(path_graph_node)[8];
	PathGraphNode_neighbours(path_graph_node_2)[9] = PathGraphNode_neighbours(path_graph_node)[9];
}

/* Makes every node of the path graph ready for a new route search: open, no dead end, its two distances
   zero. */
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

/* Takes out of a route the nodes between the first place a node appears and a later place: the detour
   back to it. */
void PathRouteCutAfterNode(uint32_t route, uint32_t count, uint32_t value)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, path_route = 0;
	uint32_t t1 = 0;

	eax = count;
	ebx = 0u;
	if ((int32_t)eax <= 0)
		return;
	path_route = route;
	edx = PathRoute_count(path_route) - 1u;
	if ((int32_t)edx < (int32_t)eax)
		eax = edx;
	edx = 0u;
	if ((int32_t)eax > 0)
	{
		edi = value;
		esi = path_route + 0xCu;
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
	edi = path_route + esi * 4u + 0xCu;
	ebx = eax - esi;
	do
	{
		MEM32(edi) = 0u;
		eax = esi;
		if ((int32_t)esi < PathRoute_count(path_route))
		{
			edx = edi;
			do
			{
				eax++;
				if (PathRoute_count(path_route) <= (int32_t)eax)
					MEM32(edx) = 0u;
				else
					MEM32(edx) = MEM32(edx + 4u);
				edx += 4u;
			} while ((int32_t)eax < PathRoute_count(path_route));
		}
		t1 = ebx;
		ebx = t1 - 1u;
		PathRoute_count(path_route)--;
	} while (t1 != 1u);
}

/* Whether none of a path graph node's neighbours is still open to the route search. */
uint32_t PathGraphNodeIsDeadEnd(uint32_t node)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, neighbour_count = 0, path_graph_node = 0;

	path_graph_node = node;
	neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
	ecx = 0u;
	if ((int32_t)neighbour_count <= 0)
		return 1u;
	edi = PathNodeCount;
	edx = path_graph_node + 0x18u;
	for (;;)
	{
		eax = MEM32(edx);
		if ((int32_t)eax >= 0 && (int32_t)eax < (int32_t)edi && PathGraphNode_open(PathNodes(eax)) != 0u)
			break;
		ecx++;
		edx += 4u;
		if ((int32_t)neighbour_count <= (int32_t)ecx)
			return 1u;
	}
	return 0u;
}

/* How far a path graph node is from a point, as the larger of the differences in x and in z. */
double PathGraphNodeDistance(uint32_t node_index, uint32_t position)
{
	uint32_t eax = 0, vector3 = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = node_index;
	eax = stack;
	if (PathNodeCount <= (int32_t)eax)
	{
		f0 = -1.0;
		return f0;
	}
	vector3 = position;
	eax = eax * 0x54u;
	f0 = fabs(x87_round((double)Vector3_x(vector3) - FLOAT_AT(eax + PathGraphNode_position_VA(PathNodes_VA))));
	stack = float_to_bits((float)fabs(x87_round((double)Vector3_z(vector3) - FLOAT_AT(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u)))));
	if (!(f0 > x87_float(stack)))
		f0 = x87_float(stack);
	return f0;
}

/* Writes in every node of the path graph its distance from the route's first node and to its last. */
void PathGraphComputeDistances(uint32_t first_index, uint32_t second_index)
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

/* Orders the entries PathGraphNodeSortNeighbours sorts: the empty ones last, those still open first,
   then by distance to the goal. */
uint32_t NodeCompare(uint32_t first, uint32_t second)
{
	uint32_t eax = 0, index = 0, path_graph_node = 0, path_graph_node_2 = 0;

	path_graph_node = first;
	index = PathGraphNode_index(path_graph_node);
	path_graph_node_2 = second;
	if (index == 0xFFFFFFFFu)
	{
		if ((uint32_t)PathGraphNode_index(path_graph_node_2) == 0xFFFFFFFFu)
			return 0u;
		if (index == 0xFFFFFFFFu)
			return 1u;
	}
	if ((uint32_t)PathGraphNode_index(path_graph_node_2) == 0xFFFFFFFFu)
		return 0xFFFFFFFFu;
	eax = PathGraphNode_position_BITS(path_graph_node)[0];
	if (eax != 0u)
	{
		if (PathGraphNode_position_BITS(path_graph_node_2)[0] != 0u)
			return 0u;
		if (eax != 0u)
			return 1u;
	}
	if (PathGraphNode_position_BITS(path_graph_node_2)[0] != 0u)
		return 0xFFFFFFFFu;
	if (FLOAT_AT(path_graph_node) > FLOAT_AT(path_graph_node_2))
		return 1u;
	if (!(FLOAT_AT(path_graph_node) < FLOAT_AT(path_graph_node_2)))
		return 0u;
	return 0xFFFFFFFFu;
}

/* Adds a node to the end of a route, 100 at most, and the distance to it to the route's cost. */
uint32_t PathRouteAddNode(uint32_t path, uint32_t node_index)
{
	uint32_t count = 0, count_2 = 0, ecx = 0, path_route = 0;
	double f0 = 0;

	path_route = path;
	count = PathRoute_count(path_route);
	if ((int32_t)count >= 0x64)
		return 0u;
	ecx = node_index;
	MEM32(path_route + count * 4u + 0xCu) = ecx;
	count_2 = PathRoute_count(path_route);
	if ((int32_t)count_2 <= 0)
	{
		PathRoute_cost_BITS(path_route) = PathGraphNode_distance_from_start_BITS(PathNodes(MEM32(path_route + count_2 * 4u + 0xCu)));
		PathRoute_count(path_route) = count_2 + 1u;
		return 1u;
	}
	f0 = PathGraphNodeDistance(ecx, PathGraphNode_position_VA(PathNodes(MEM32(path_route + count_2 * 4u + 8u))));
	f0 = x87_round(f0 + (double)PathRoute_cost(path_route));
	PathRoute_count(path_route) = count_2 + 1u;
	PathRoute_cost(path_route) = (float)f0;
	return 1u;
}

/* Writes where a node of the path graph is; 0 when there is no such number. */
uint32_t PathGraphNodeGetPosition(uint32_t node_index, uint32_t position)
{
	uint32_t eax = 0, vector3 = 0;

	eax = node_index;
	if ((int32_t)eax < 0 || PathNodeCount <= (int32_t)eax)
		return 0u;
	vector3 = position;
	eax = eax * 0x54u;
	Vector3_x_BITS(vector3) = MEM32(eax + PathGraphNode_position_VA(PathNodes_VA));
	Vector3_y_BITS(vector3) = MEM32(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x4u));
	Vector3_z_BITS(vector3) = MEM32(eax + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u));
	return 1u;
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
	return 0u;
}

/* Copies the route PathFindNodeRoute built into an AI's route (route_start, route_nodes, route_count,
   route_cost, route_found). */
void PathFindRouteCopyToEntity(uint32_t route, uint32_t entity)
{
	uint32_t edi = 0, edx = 0, entity_route = 0, esi = 0, path_route = 0;

	path_route = route;
	entity_route = entity;
	EntityRoute_found(entity_route) = PathRoute_found(path_route);
	EntityRoute_cost_BITS(entity_route) = PathRoute_cost_BITS(path_route);
	EntityRoute_index(entity_route) = PathRoute_index(path_route);
	EntityRoute_count(entity_route) = PathRoute_count(path_route);
	EntityRoute_start_BITS(entity_route)[0] = PathRoute_start_BITS(path_route)[0];
	EntityRoute_start_BITS(entity_route)[1] = PathRoute_start_BITS(path_route)[1];
	EntityRoute_start_BITS(entity_route)[2] = PathRoute_start_BITS(path_route)[2];
	esi = 0u;
	if (PathRoute_count(path_route) <= 0)
		return;
	edx = entity_route + 0xCu;
	edi = path_route - entity_route;
	do
	{
		MEM32(edx) = MEM32(edi + edx);
		esi++;
		edx += 4u;
	} while ((int32_t)esi < PathRoute_count(path_route));
}

/* Empties the path graph: no nodes, every record cleared. */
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

/* Adds a node to another's neighbours in the path graph; once ten are listed it takes the place of the
   farthest, if it is nearer. */
void PathGraphNodeAddNeighbour(uint32_t node_index, uint32_t neighbor_index)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
				esi = edi + 8u;
				f0 = VectorDistance(esi, PathGraphNode_position_VA(PathNodes(ebp)));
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

/* Builds the level's path graph: a node for each point of each path, linked to the nearest ten it can
   see within the path's range. */
void PathNodeGraphBuild(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
				eax = NodeGetOwnPart(edi);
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
									PathNodeCopy(PathNodes(ecx), g_esp);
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
						SceneRaycastIsClear(edx, edi, &eax, &ebp);
						if (eax != 0u)
							PathGraphNodeAddNeighbour(ebp, esi);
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

/* The first node, among a route's first ones, that has the node given as a neighbour; -1 for none. */
uint32_t PathRouteFindFirstNeighbourOf(uint32_t route, uint32_t handle, uint32_t count)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	ebx = count;
	if ((int32_t)ebx <= 0)
		return 0xFFFFFFFFu;
	edi = route;
	eax = PathRoute_count(edi) - 1u;
	if ((int32_t)eax < (int32_t)ebx)
		ebx = eax;
	esi = 0u;
	if ((int32_t)ebx <= 0)
		return 0xFFFFFFFFu;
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
						return MEM32(route + esi * 4u + 0xCu);
					ecx++;
					eax += 4u;
				} while ((int32_t)ecx < (int32_t)edx);
			}
		}
		esi++;
		edi += 4u;
		if ((int32_t)ebx <= (int32_t)esi)
			return 0xFFFFFFFFu;
	}
}

/* Straightens a route: from its end back, where an earlier node of the route neighbours a later one, the
   nodes between are cut out. */
void PathRouteShorten(uint32_t route)
{
	uint32_t eax = 0, esi = 0, path_route = 0;

	path_route = route;
	esi = PathRoute_count(path_route) - 1u;
	if ((int32_t)esi <= 0)
		return;
	do
	{
		eax = PathRouteFindFirstNeighbourOf(path_route, MEM32(path_route + esi * 4u + 0xCu), esi - 1u);
		if (eax != 0xFFFFFFFFu && (int32_t)eax < PathNodeCount)
		{
			PathRouteCutAfterNode(path_route, esi, eax);
			esi = PathRoute_count(path_route);
		}
		esi--;
	} while ((int32_t)esi > 0);
}

/* Searches the path graph for a route from one node to another, backing out of dead ends, and
   straightens what it finds; 0 when there is no way. */
uint32_t PathFindNodeRoute(uint32_t route_list, uint32_t start_node, uint32_t goal_node)
{
	bool L_0AA2B2 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, path_route = 0, path_route_2 = 0;
	uint32_t saved_route_list = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_route_list = route_list;
	eax = PathNodeCount;
	ebx = 0u;
	if (eax == 0u)
		return 0u;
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
					return 0u;
				if (esi == ebp)
				{
					path_route = route_list;
					if (PathRoute_found(path_route) == ebx)
						PathRouteAddBestNeighbour(PathNodes(esi), path_route);
					return 1u;
				}
				PathNodeSearchReset();
				PathGraphComputeDistances(esi, ebp);
				path_route_2 = saved_route_list;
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
								return 0u;
							eax = PathGraphNode_open_VA(PathNodes_VA);
							for (;;)
							{
								if ((int32_t)eax >= 0x26E2A4)
									return 0u;
								if (MEM32(eax) != ebx)
									break;
								eax += 0x54u;
								ecx++;
								if ((int32_t)ecx < (int32_t)edx)
									continue;
								return 0u;
							}
							eax = MEM32(esi + 0x40u);
							MEM32(esi + 0x44u) = ebx;
							if ((int32_t)eax <= (int32_t)ebx)
								return 0u;
							if ((int32_t)eax > 1)
								PathGraphNodeSortNeighbours(esi);
							eax = MEM32(esi + 0x18u);
							if (PathGraphNode_open(PathNodes(eax)) == ebx)
								return 0u;
							eax = PathRouteAddNode(path_route_2, eax);
							if (eax == ebx)
								return 0u;
							count = PathRoute_count(path_route_2);
							L_0AA2B2 = (int32_t)count <= (int32_t)ebx;
							if (L_0AA2B2)
								break;
							edx = PathNodeCount;
						} while ((int32_t)edx < (int32_t)count);
					} while (L_0AA2B2);
					if (MEM32(path_route_2 + count * 4u + 8u) == ebp)
					{
						PathRouteShorten(path_route_2);
						return 1u;
					}
					do
					{
						esi = PathNodes(MEM32(path_route_2 + count * 4u + 8u));
						eax = PathGraphNodeIsDeadEnd(esi);
						MEM32(esi + 0x48u) = eax;
						if (eax != ebx)
						{
							MEM32(esi + 0x44u) = ebx;
							MEM32(path_route_2 + PathRoute_count(path_route_2) * 4u + 8u) = ebx;
							PathRoute_count(path_route_2)--;
						}
						if (MEM32(esi + 0x48u) == ebx)
							break;
						count = PathRoute_count(path_route_2);
					} while ((int32_t)(count - 1u) >= 0);
				}
			}
		}
	}
	return 0u;
}

/* A SkyNode's start: by its kind takes or makes what it draws, a model sky, a space scene with its
   stars, or a sky scene. */
void SkyNodeInitialize(uint32_t handle, uint32_t node, uint32_t data)
{
	uint32_t eax = 0, ecx = 0, object = 0;
	uint32_t t1 = 0, t2 = 0;

	NodeInitFromStart(handle, data);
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
		eax = vcObjectGet(0x11u, data);
		SkyNode_object(node) = eax;
		MEM32(node + 0xD8u) = 1u;
		Node_state(node) = 1;
		return;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		eax = vcObjectCreate(0x15u);
		SkyNode_object(node) = eax;
		vcSpaceSceneSetMaterial(eax, StarmaterialText_VA);
		vcObjectSetName(SkyNode_object(node), data);
		Node_state(node) = 1;
		return;
	}
	if (eax != 1u)
	{
		SkyNode_object(node) = ecx;
		Node_state(node) = 1;
		return;
	}
	object = NodeStart_object(data);
	if (object != ecx)
	{
		eax = vcObjectAddRef(object);
		SkyNode_object(node) = eax;
		Node_state(node) = 1;
		return;
	}
	eax = vcObjectGet(0x17u, data);
	SkyNode_object(node) = eax;
	Node_state(node) = 1;
}

/* The SkyNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SkyNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sky_node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		SkyNodeInitialize(handle, object, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF8u)
	{
		GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
		return 1u;
	}
	if (id == 0x2AFBu)
	{
		MEM32(data) = SkyNode_object(object);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	NodeDestroySubtree(handle, &ignored, &ignored_3);
	sky_node = saved_object;
	vcObjectRelease(SkyNode_object(sky_node));
	SkyNode_object(sky_node) = 0u;
	return 1u;
}

/* Reads an object of the SkyNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SkyNode_Load(uint32_t ebx, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	ebp = version;
	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	ebx_2 = esi_2 + 0xD0u;
	vcFileReadU32(edi, ebx_2);
	eax = vcObjectLoad(edi);
	MEM32(esi_2 + 0xD4u) = eax;
	if ((int32_t)ebp > 0)
	{
		eax = vcObjectLoad(edi);
		MEM32(esi_2 + 0xE4u) = eax;
	}
	if ((int32_t)ebp < 2)
	{
		ebx_2 = MEM32(ebx_2);
		if (ebx_2 == 0u || ebx_2 == 1u)
			MEM32(esi_2 + 0xD8u) = 1u;
		return saved_eax;
	}
	vcFileReadU32(edi, esi_2 + 0xD8u);
	vcFileReadU32(edi, esi_2 + 0xE0u);
	vcFileReadU32(edi, esi_2 + 0xDCu);
	return saved_eax;
}

/* Registers the SkyNode type (Node 13), the levels' sky_m..., star field, sun_m, space_nebula, clouds:
   fills its GameObjectType and stores it in its family. */
void SkyNode_Register(uint32_t family)
{
	GameObjectType_size(SkyNodeType_VA) = 0xE8u;
	GameObjectType_startup(SkyNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SkyNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SkyNodeType_VA) = SkyNode_StateMachine_VA;
	GameObjectType_load(SkyNodeType_VA) = SkyNode_Load_VA;
	GameObjectType_collect(SkyNodeType_VA) = SkyWaterNode_Collect_VA;
	GameObjectType_version(SkyNodeType_VA) = 2u;
	GameObjectType_flags(SkyNodeType_VA) = 0u;
	GameObjectFamily_types(family)[13] = SkyNodeType_VA;
}

/* Draws a sky node by its kind (models, space scene or sky scene) around a camera, and clears the depth
   after when the node says so. */
void SkyNodeRender(uint32_t ebx, uint32_t node_handle, uint32_t camera, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t camera_2 = 0, camera_3 = 0, eax = 0, ebx_2 = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sky_node = 0;
	uint32_t stack = 0, stack_2C = 0, saved_camera = 0, stack_200000 = 0;
	uint32_t t1 = 0, t4 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = node_handle;
	saved_camera = camera;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		sky_node = eax;
	}
	else
		sky_node = GameObjectLastObject;
	t1 = SkyNode_kind(sky_node);
	eax = t1;
	camera_2 = saved_camera;
	if (t1 == 0u)
	{
		edx = Camera_position_BITS(camera_2)[0];
		if ((double)SkyNode_parallax_scale(sky_node) != 0.0f)
		{
			eax = Camera_position_BITS(camera_2)[2];
			ecx = g_esp;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 8u) = eax;
			MEM32(g_esp + 4u) = 0u;
			VectorNormalize(ecx, ecx, &ignored_3, &ebx, p_ebp, &f0);
			stack = g_esp;
			stack_2C = g_esp + 0x18u;
			stack_200000 = float_to_bits((float)-x87_round(x87_round(f0 / (double)SkyNode_parallax_scale(sky_node)) * f0));
			ebx_2 = stack;
			eax = stack_2C;
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * x87_float(stack_200000));
			t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * x87_float(stack_200000));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * x87_float(stack_200000));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			stack = g_esp + 0x18u;
			stack_200000 = g_esp + 0xCu;
			camera_3 = saved_camera;
			ecx = stack;
			eax = stack_200000;
			f1 = x87_round((double)Camera_position(camera_3)[1] + FLOAT_AT(ecx + 4u));
			t3 = x87_round((double)Camera_position(camera_3)[2] + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round((double)Camera_position(camera_3)[0] + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
		}
		else
		{
			eax = Camera_position_BITS(camera_2)[1];
			ecx = Camera_position_BITS(camera_2)[2];
			MEM32(g_esp + 0xCu) = edx;
			MEM32(g_esp + 0x10u) = eax;
			MEM32(g_esp + 0x14u) = ecx;
		}
		SkyNodeDrawModels(SkyNode_object(sky_node), camera_2, g_esp + 0xCu);
	}
	else
	{
		t4 = eax;
		eax = t4 - 1u;
		if (t4 == 1u)
		{
			*p_ebp = SpaceSceneDraw(*p_ebp, SkyNode_object(sky_node), camera_2);
			eax = SkyNode_clear_depth(sky_node);
			if (eax != 0u)
				eax = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, camera_2 + 0x2C0u, 0x3F800000u);
			g_esp = g_esp + 0x24u;
			*p_eax = eax;
			return;
		}
		if (eax == 1u)
			vcSkySceneDraw(SkyNode_object(sky_node), camera_2);
	}
	eax = SkyNode_clear_depth(sky_node);
	if (eax != 0u)
		eax = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, camera_2 + 0x2C0u, 0x3F800000u);
	g_esp = g_esp + 0x24u;
	*p_eax = eax;
}

/* Draws the level's sky nodes in two passes: those marked to go first, then the rest, sky scenes always
   among the rest. */
uint32_t SkyNodesRender(uint32_t camera)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				if (MEM32(eax + 0xD8u) != 0u)
				{
					eax = MEM32(eax + 0xD0u);
					if (eax == 0u || eax == 1u)
						SkyNodeRender(ebx, esi, saved_camera, &ignored_3, &ebp);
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
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			ecx = MEM32(eax + 0xD0u);
			if (ecx != 2u)
			{
				if (MEM32(eax + 0xD8u) == 0u && (ecx == 0u || ecx == 1u))
				{
					stack = saved_camera;
					SkyNodeRender(ebx, esi, stack, &eax, &ebp);
				}
			}
			else
			{
				stack = saved_camera;
				SkyNodeRender(ebx, esi, stack, &eax, &ebp);
			}
		}
		ebx++;
	} while ((int32_t)ebx < (int32_t)ebp);
	return eax;
}

/* A CameraNode's start: copies the template, clears target, target_offset, follow_player, letterbox and
   its update. */
void CameraNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t ecx = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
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

/* Turns a camera node on or off: on, it becomes CameraNodeCurrent (the one before is turned off), makes
   the letterbox if letterbox is set and takes the first player's camera out of view modes 3 to 5; off,
   no camera node is current, the letterbox goes and so does its update. */
void CameraNodeSetState(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t node_handle, uint32_t node, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, letterbox = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeSetOrToggleState(node_handle, data, &ignored, &ignored_2, &ignored_3);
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
				GameObjectSendSetOrToggleState(eax, 2u, &ignored, &node_handle);
		}
		CameraNodeActive = 1u;
		letterbox = CameraNode_letterbox(node);
		CameraNodeCurrent = node_handle;
		if (letterbox != 0u)
			LetterboxCreate();
		eax = Players(0);
		if (eax == 0u)
			return;
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored_2, &ignored_3);
		else
			eax = GameObjectLastObject;
		eax += 0x50u;
		if (eax != 0u)
		{
			ecx = MEM32(eax + 4u);
			if (ecx == 3u || ecx == 5u || ecx == 4u)
			{
				PlayerCameraSetMode(eax, 0u, &ignored, &ebx, &ebp, &node_handle, &node);
				return;
			}
		}
	}
}

/* The CameraNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CameraNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t camera_node = 0, camera_node_2 = 0, eax = 0, ecx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, object_2 = 0, sender = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id == 0xF009u)
			{
				eax = data;
				if (eax != 0u)
				{
					camera_node = object;
					if (CameraNode_target(camera_node) == MEM32(eax + 8u))
					{
						CameraNode_target(camera_node) = MEM32(eax + 0xCu);
						return 1u;
					}
				}
				return 1u;
			}
			if (id == 0x2AF9u)
			{
				CameraNodeCopyTransform(object);
				return 1u;
			}
			if (id != 0x2AFAu)
			{
				if (id != 0xFFFAu)
					return 0u;
				NodeDestroySubtree(handle, &ignored, &ignored_2);
				ecx = 0u;
				if (CameraNodeCurrent == handle)
				{
					CameraNodeCurrent = ecx;
					CameraNodeActive = ecx;
				}
				camera_node_2 = saved_object;
				if (CameraNode_letterbox(camera_node_2) == ecx || (uint32_t)Node_state(camera_node_2) != 1u)
					return 1u;
				LetterboxDestroy();
				return 1u;
			}
			CameraNodeSetState(data, handle, ebp, handle, object, game_object_entry);
			return 1u;
		}
		object_2 = object;
		CameraNodeDraw(object_2, data, handle, sender);
		return 1u;
	}
	entry = game_object_entry;
	CameraNodeInitialize(data, handle, object, entry);
	return 1u;
}

/* Reads an object of the CameraNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CameraNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, state = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;

	saved_version = version;
	ebx = file;
	edi = version;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	FileReadTriples(ebx, esi_2 + 0xD4u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(ebx, esi_2 + 0xE0u);
	t1 = edi;
	edi = esi_2 + 0xE4u;
	if ((int32_t)t1 <= 0)
		MEM32(edi) = 0u;
	else
		vcFileReadU32(ebx, edi);
	if ((int32_t)saved_version < 2)
		MEM32(edi) = 0u;
	GameObjectLoad(ebx, &eax, &ignored_2);
	state = MEM32(esi_2 + 0xC8u);
	MEM32(esi_2 + 0xD0u) = eax;
	GameObjectSendSetOrToggleState(ebp_2, state, &ignored_3, &esi_2);
	return ebp_2;
}

/* Registers the CameraNode type (Node 8), the levels' "camera shot" and "new camera": fills its
   GameObjectType and stores it in its family. */
void CameraNode_Register(uint32_t family)
{
	GameObjectType_size(CameraNodeType_VA) = 0xE8u;
	GameObjectType_startup(CameraNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(CameraNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(CameraNodeType_VA) = CameraNode_StateMachine_VA;
	GameObjectType_load(CameraNodeType_VA) = CameraNode_Load_VA;
	GameObjectType_collect(CameraNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(CameraNodeType_VA) = 2u;
	GameObjectType_flags(CameraNodeType_VA) = 0u;
	GameObjectFamily_types(family)[8] = CameraNodeType_VA;
}

/* For each CameraNode that is on, builds CameraNodeTransform (CameraNodeBuildTransform); the player
   camera's update calls it. */
void CameraNodesBuildWorldTransforms(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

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
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (MEM32(eax + 0xC8u) == 1u)
				CameraNodeBuildTransform(eax, ebp, esi);
		}
		ebx++;
	} while ((int32_t)ebx < (int32_t)ebp);
}

/* Reads a node with NodeLoad, then the vcObject it holds (vcObjectLoad) into +0xD0. Hands back its
   handle. The Load of LightNode and AnimationNode. */
uint32_t NodeLoadVcObject(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi_2, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	eax = vcObjectLoad(ebx);
	MEM32(edi_2 + 0xD0u) = eax;
	return esi_2;
}

/* A LightNode was moved: moves its light in the lights' quadtree, an omni light to the node's position,
   a directional one (flag 8) with the node's offset from its parent turned by its matrix. */
void LightNodeUpdateQuadtree(uint32_t ebx, uint32_t ebp, uint32_t node)
{
	uint32_t eax = 0, light = 0;

	light = LightNode_light(node);
	g_esp = g_esp - 0xCu;
	if (light == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			Matrix3x3MultiplyVector(g_esp, node + 0x88u, node + 0x4Cu);
			QuadtreeObjectInsert(ebx, ebp, LightNode_light(node), g_esp);
			g_esp = g_esp + 0xCu;
			return;
		}
		QuadtreeObjectMove(ebp, LightNode_light(node), node + 0x7Cu, 0xBF800000u);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (light == 0u || (light & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			Matrix3x3MultiplyVector(g_esp, node + 0x88u, node + 0x4Cu);
			QuadtreeObjectInsert(ebx, ebp, LightNode_light(node), g_esp);
			g_esp = g_esp + 0xCu;
			return;
		}
		QuadtreeObjectMove(ebp, LightNode_light(node), node + 0x7Cu, 0xBF800000u);
		g_esp = g_esp + 0xCu;
		return;
	}
	vcObjectCacheHandle = light;
	eax = MEM32((light & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(light >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if ((MEM8(eax + 0x24u) & 8u) != 0u)
	{
		Matrix3x3MultiplyVector(g_esp, node + 0x88u, node + 0x4Cu);
		QuadtreeObjectInsert(ebx, ebp, LightNode_light(node), g_esp);
		g_esp = g_esp + 0xCu;
		return;
	}
	QuadtreeObjectMove(ebp, LightNode_light(node), node + 0x7Cu, 0xBF800000u);
	g_esp = g_esp + 0xCu;
}

/* The LightNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LightNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg0 = 0, draw_data = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, light_node = 0, sender = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		LightNodeInit(handle, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0x2AF8u)
	{
		if (id == 0x2AF9u)
		{
			LightNodeUpdateQuadtree(ebx, ebp, object);
			return 1u;
		}
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
			return 1u;
		}
		if (id == 0x2AFBu)
		{
			MEM32(data) = LightNode_light(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_3);
		light_node = saved_object;
		QuadtreeObjectSetEnabled(LightNode_light(light_node), 0u);
		vcObjectRelease(LightNode_light(light_node));
		return 1u;
	}
	draw_data = handle;
	arg0 = game_object_entry;
	LightNodeDraw(saved_object, sender, ebx, ebp, data, edi, arg0, draw_data);
	return 1u;
}

/* Registers the LightNode type (Node 2), the levels' "omni", "direct", "default directional light",
   "sun": fills its GameObjectType and stores it in its family. */
void LightNode_Register(uint32_t family)
{
	GameObjectType_version(LightNodeType_VA) = 0u;
	GameObjectType_flags(LightNodeType_VA) = 0u;
	GameObjectType_size(LightNodeType_VA) = 0xD4u;
	GameObjectType_startup(LightNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(LightNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(LightNodeType_VA) = LightNode_StateMachine_VA;
	GameObjectType_load(LightNodeType_VA) = NodeLoadVcObject_VA;
	GameObjectType_collect(LightNodeType_VA) = NodeCollectVcObject_VA;
	GameObjectFamily_types(family)[2] = LightNodeType_VA;
}

/* Shows or hides the scene objects of a ModelNode's children (NodeSetVisible). */
uint32_t ModelNodeSetVisible(uint32_t object_handle, uint32_t set_flag)
{
	uint32_t eax = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0;
	uint32_t stack = 0, stack_14 = 0, saved_set_flag = 0;

	saved_set_flag = set_flag;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	esi = Node_first_child(node);
	if (esi == 0u)
		return node;
	ebx = saved_set_flag;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			node_2 = eax;
		}
		else
			node_2 = GameObjectLastObject;
		node = esi & 0x3F800u;
		if (node == 0x3800u)
		{
			node = NodeGetVcObject(esi);
			if (node != 0u)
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
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D82BAu, 3, node, stack_14, stack);
				node = g_eax;
			}
		}
		esi = Node_next_sibling(node_2);
	} while (esi != 0u);
	return node;
}

/* Turns collision on or off for the scene objects of a ModelNode's children (NodeSetCollidable). */
uint32_t ModelNodeSetCollidable(uint32_t object_handle, uint32_t set_flag)
{
	uint32_t eax = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0;
	uint32_t stack = 0, stack_14 = 0, saved_set_flag = 0;

	saved_set_flag = set_flag;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	esi = Node_first_child(node);
	if (esi == 0u)
		return node;
	ebx = saved_set_flag;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			node_2 = eax;
		}
		else
			node_2 = GameObjectLastObject;
		node = esi & 0x3F800u;
		if (node == 0x3800u)
		{
			node = NodeGetVcObject(esi);
			if (node != 0u)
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
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D834Au, 3, node, stack_14, stack);
				node = g_eax;
			}
		}
		esi = Node_next_sibling(node_2);
	} while (esi != 0u);
	return node;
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_3 = 0;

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
							GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_3);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x80000u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							NodeChangeFlags(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							SceneObjectInsertIntoTrees(MEM32(g_esp), &ebx_2, &ebp_2);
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
					vcSceneObjectSetCollisionGroups(MEM32(g_esp), MEM32(g_esp + 4u));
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
					GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_3);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					edi_2 = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0x80000u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					NodeChangeFlags(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
					vcSceneObjectSetCollisionGroups(MEM32(g_esp), MEM32(g_esp + 4u));
					g_esp = g_esp + 0x30u;
					if (edi_2 != GameObjectLastHandle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_3);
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
	uint32_t eax = 0, edi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	eax = vcObjectGet(8u, name);
	edi = eax;
	if (edi != 0u)
	{
		eax = vcObjectClone(edi);
		ModelNode_scene(node) = eax;
		vcObjectRelease(edi);
		ModelNodeCreateSceneNodes(ebp, edi, saved_handle, node, &name, &node);
		x86_call(crt_strncpy, 0x000D87BEu, 3, node + 0xD4u, name, 0x40u);
	}
	MEM32(node + 0x40u) = MEM32(node + 0x40u) | 0x142u;
}

/* Message 0x2AFC of a ModelNode: replaces its scene with a new clone of the model named at +0xD4
   (vcObjectGet class 8, vcObjectClone), releasing the old, makes its scene nodes
   (ModelNodeCreateSceneNodes), copies the name back and sets the node's flags 0x142. */
void ModelNodeRecreateScene(uint32_t eax, uint32_t ebx, uint32_t arg1, uint32_t arg2)
{
	uint32_t eax_2 = 0, ebp = 0, ebx_2 = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0;

	saved_arg1 = arg1;
	saved_arg2 = arg2;
	edi = eax;
	eax_2 = MEM32(edi);
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	GameObjectCopyPlacement(ebx, saved_arg1, MEM32(edi), &esi, &edi);
	ebp = MEM32(edi);
	ebx_2 = saved_arg2 + 0xD4u;
	eax_2 = vcObjectGet(8u, ebx_2);
	edi = eax_2;
	if (edi != 0u)
	{
		eax_2 = vcObjectClone(edi);
		MEM32(esi + 0xD0u) = eax_2;
		vcObjectRelease(edi);
		ModelNodeCreateSceneNodes(ebp, edi, ebp, esi, &ebx_2, &esi);
		x86_call(crt_strncpy, 0x000D8847u, 3, esi + 0xD4u, ebx_2, 0x40u);
	}
	MEM32(esi + 0x40u) = MEM32(esi + 0x40u) | 0x142u;
}

/* The ModelNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ModelNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg2 = 0, ebx_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model_node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		ebx_2 = data;
		NodeInitFromStart(handle, ebx_2);
		model_node = saved_object;
		ModelNode_collision_flags(model_node) = 8u;
		if (MEM8(ebx_2) == 0u)
			return 1u;
		ModelNodeSetScene(ebx_2, ebp, model_node, handle);
		return 1u;
	}
	if (id == 0xFFFEu || id == 0x2AF9u)
		return 1u;
	if (id == 0x2AF8u)
	{
		GameObjectSendMessageToChildren(handle, data, &ignored_2, &ignored_3);
		return 1u;
	}
	if (id == 0x2AFAu)
	{
		NodeSetOrToggleState(handle, data, &ignored_2, &ignored_3, &ignored);
		return 1u;
	}
	if (id == 0x2AFBu)
	{
		MEM32(data) = ModelNode_scene(object);
		return 1u;
	}
	if (id != 0x2AFCu)
	{
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		vcObjectRelease(MEM32(saved_object + 0xD0u));
		return 1u;
	}
	arg2 = object;
	ModelNodeRecreateScene(data, ebx, handle, arg2);
	return 1u;
}

/* Reads an object of the ModelNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ModelNode_Load(uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebp = 0;

	ebx = file;
	edi = version;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	saved_ebp = ebp_2;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	if ((int32_t)edi < 1)
	{
		MEM32(esi_2 + 0x114u) = 8u;
		eax = vcObjectLoad(ebx);
		MEM32(esi_2 + 0xD0u) = eax;
		do
		{
			eax_2 = MEM8(esi_2);
			MEM8(esi_2 + 0xD4u) = eax_2;
			esi_2++;
		} while (eax_2 != 0u);
		return ebp_2;
	}
	ebp_2 = esi_2 + 0xD4u;
	vcFileReadBytes(ebx, ebp_2, 0x40u);
	if ((int32_t)edi < 2)
		MEM32(esi_2 + 0x114u) = 8u;
	else
	{
		edi = esi_2 + 0x114u;
		vcFileReadU32(ebx, edi);
		if (MEM32(edi) == 0u)
			MEM32(edi) = 8u;
	}
	ModelNodeSetScene(ebp_2, ebp_2, esi_2, saved_ebp);
	return saved_ebp;
}

/* Registers the ModelNode type (Node 6), a model placed in a level, 6,353 of them:
   small_rock_formations, wasteland_rockform, factory_fence, bldg_...: fills its GameObjectType and
   stores it in its family. */
void ModelNode_Register(uint32_t family)
{
	GameObjectType_size(ModelNodeType_VA) = 0x118u;
	GameObjectType_startup(ModelNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ModelNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ModelNodeType_VA) = ModelNode_StateMachine_VA;
	GameObjectType_load(ModelNodeType_VA) = ModelNode_Load_VA;
	GameObjectType_collect(ModelNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(ModelNodeType_VA) = 2u;
	GameObjectType_flags(ModelNodeType_VA) = 0u;
	GameObjectFamily_types(family)[6] = ModelNodeType_VA;
}

/* Every 150 ms, sets stats 60 to 64 to how much each of the node's five counted keys has grown since the
   node's first update. */
uint32_t KeyValCountersNodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t count = 0, eax = 0, ecx = 0, edi = 0, esi = 0, game_object_entry = 0, key_val_counters_node = 0, stat_entry = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	key_val_counters_node = object;
	if (KeyValCountersNode_started(key_val_counters_node) == 0u)
	{
		edi = 0u;
		esi = key_val_counters_node + 0xD0u;
		do
		{
			eax = MEM32(esi);
			if (eax != 0xFFFFFFFFu)
			{
				stat_entry = StatsAllocSlot(eax);
				if (stat_entry != 0u)
					MEM32(esi + 0x18u) = StatEntry_count(stat_entry);
				StatsSetValue(edi + 0x3Cu, 0u, 0u);
			}
			edi++;
			esi += 4u;
		} while ((int32_t)edi < 5);
		KeyValCountersNode_started(key_val_counters_node) = 1u;
	}
	edi = 0u;
	esi = key_val_counters_node + 0xE8u;
	do
	{
		eax = MEM32(esi - 0x18u);
		if (eax != 0xFFFFFFFFu)
		{
			stat_entry = StatsAllocSlot(eax);
			if (stat_entry != 0u)
			{
				count = StatEntry_count(stat_entry);
				ecx = MEM32(esi);
				if ((int32_t)ecx < (int32_t)count)
					StatsSetValue(edi + 0x3Cu, 0u, count - ecx);
			}
		}
		edi++;
		esi += 4u;
	} while ((int32_t)edi < 5);
	game_object_entry = saved_entry;
	GameObjectEntry_timer(game_object_entry) = 0x96;
	return game_object_entry;
}

/* A KeyValCounters node's start: no key in any of its five counters, their shown values zeroed, and its
   update installed outside the editor. */
void KeyValCountersNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t zero = 0;
	uint32_t edi = 0, esi = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
	Node_flags(node) |= 0x100u;
	Node_state(node) = 1;
	esi = 0u;
	edi = node + 0xE8u;
	do
	{
		MEM32(edi - 0x18u) = 0xFFFFFFFFu;
		MEM32(edi) = 0u;
		StatsSetValue(esi + 0x3Cu, 0u, 0u);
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
	uint32_t game_object_entry = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_2);
		return 1u;
	}
	KeyValCountersNodeInitialize(data, handle, object, game_object_entry);
	return 1u;
}

/* Reads an object of the KeyValCountersNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t KeyValCountersNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_eax = 0;
	uint32_t t1 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	esi_2 = eax + 0xD0u;
	edi_2 = 5u;
	do
	{
		vcFileReadU32(ebx, esi_2);
		esi_2 += 4u;
		t1 = edi_2;
		edi_2 = t1 - 1u;
	} while (t1 != 1u);
	GameObjectSendSetOrToggleState(ebp_2, MEM32(saved_eax + 0xC8u), &ignored_3, &esi_2);
	return ebp_2;
}

/* Registers the KeyValCountersNode type (Node 25), the levels' "level keyval counters", one a level:
   fills its GameObjectType and stores it in its family. */
void KeyValCountersNode_Register(uint32_t family)
{
	GameObjectType_version(KeyValCountersNodeType_VA) = 0u;
	GameObjectType_flags(KeyValCountersNodeType_VA) = 0u;
	GameObjectType_size(KeyValCountersNodeType_VA) = 0xFCu;
	GameObjectType_startup(KeyValCountersNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(KeyValCountersNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(KeyValCountersNodeType_VA) = KeyValCountersNode_StateMachine_VA;
	GameObjectType_load(KeyValCountersNodeType_VA) = KeyValCountersNode_Load_VA;
	GameObjectType_collect(KeyValCountersNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[25] = KeyValCountersNodeType_VA;
}

/* Takes a civilian from the pool and gives it its place, heading, model, swatch, state, lane and speed;
   0 when the pool is empty or one of those is not loaded. */
uint32_t CosmeticUnitCreate(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t edi, uint32_t model_index, uint32_t motion_index, uint32_t lane_speed)
{
	uint32_t cosmetic_unit = 0, ecx_2 = 0, edx = 0, esi = 0, z = 0;
	uint32_t saved_lane_speed = 0, saved_motion_index = 0, saved_model_index = 0;

	saved_model_index = model_index;
	saved_motion_index = motion_index;
	saved_lane_speed = lane_speed;
	esi = ecx;
	cosmetic_unit = CiviliansAllocUnit(eax);
	if (cosmetic_unit == 0u)
		return 0u;
	edx = saved_model_index;
	if (CiviliansNodeModels(edx) == 0u || CiviliansNodeSwatches(ebx) == 0u)
		return 0u;
	ecx_2 = saved_motion_index;
	if (CiviliansNodeMotions(ecx_2) == 0u)
		return 0u;
	CosmeticUnit_rotation_BITS(cosmetic_unit)[0] = MEM32(esi);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[1] = MEM32(esi + 4u);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[2] = MEM32(esi + 8u);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[3] = MEM32(esi + 0xCu);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[4] = MEM32(esi + 0x10u);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[5] = MEM32(esi + 0x14u);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[6] = MEM32(esi + 0x18u);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[7] = MEM32(esi + 0x1Cu);
	CosmeticUnit_rotation_BITS(cosmetic_unit)[8] = MEM32(esi + 0x20u);
	CosmeticUnit_position_BITS(cosmetic_unit)[0] = Vector3_x_BITS(edi);
	CosmeticUnit_position_BITS(cosmetic_unit)[1] = Vector3_y_BITS(edi);
	z = Vector3_z_BITS(edi);
	CosmeticUnit_state(cosmetic_unit) = ecx_2;
	CosmeticUnit_position_BITS(cosmetic_unit)[2] = z;
	CosmeticUnit_model_index(cosmetic_unit) = edx;
	CosmeticUnit_swatch_index(cosmetic_unit) = ebx;
	CosmeticUnit_lane_speed(cosmetic_unit) = saved_lane_speed;
	CosmeticUnit_state_time(cosmetic_unit) = vcGameTime;
	return 1u;
}

/* Makes up to the number asked of civilians at random places in one lane's box, each with a random
   model, swatch and heading, and returns how many it made. */
uint32_t CosmeticUnitSpawn(uint32_t eax, uint32_t ecx, uint32_t node, uint32_t motion_index)
{
	uint8_t eax_3 = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, lane_speed = 0, model_index = 0;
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
		g_esp = g_esp + 0x3Cu;
		return 0u;
	}
	if ((int32_t)ecx <= 0)
	{
		g_esp = g_esp + 0x3Cu;
		return stack_48;
	}
	stack = (eax + 3u) * 0x4Cu + edx;
	ebp = eax & 0xFu;
	stack_44 = ecx;
	do
	{
		ecx_2 = stack;
		stack_50 = MEM32(esi + 0xD8u);
		stack_4C = MEM32(ecx_2);
		f0 = vcRandomCosmeticUnit();
		ecx_2 = MEM32(esi + 0xE0u);
		edx = MEM32(esi + 0xECu);
		f0 = x87_round(f0 * x87_round(x87_float(stack_4C) - x87_float(stack_50)));
		MEM32(g_esp + 0x10u) = MEM32(esi + 0xDCu);
		stack_4C = edx;
		f0 = x87_round(f0 + x87_float(stack_50));
		stack_50 = ecx_2;
		MEMF(g_esp + 0xCu) = (float)f0;
		f0 = vcRandomCosmeticUnit();
		MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(f0 * x87_round(x87_float(stack_4C) - x87_float(stack_50))) + x87_float(stack_50));
		f0 = vcRandomCosmeticUnit();
		if ((int32_t)x87_ftol(x87_round(f0 * 4.0)) >= 3)
			edi = 3u;
		else
		{
			f0 = vcRandomCosmeticUnit();
			edi = x87_ftol(x87_round(f0 * 4.0));
		}
		if (MEM32(esi + 0x118u) == 0u)
		{
			eax_2 = vcRandomCosmetic();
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
			f0 = vcRandomCosmeticUnit();
			MatrixSetHeadingPitch(g_esp + 0x18u, float_to_bits((float)x87_round(f0 * 359.9f)), 0u, &ignored_2, &ignored);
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
			OrthonormalBasisBuildFromDirection(g_esp + 0x18u, g_esp, &ignored_2, &ignored, &ebp);
		}
		f0 = vcRandomCosmeticUnit();
		if ((uint32_t)x87_ftol(x87_round(f0 * 5.0)) >= 4u)
			eax_3 = 4u;
		else
		{
			f0 = vcRandomCosmeticUnit();
			eax_3 = (uint8_t)x87_ftol(x87_round(f0 * 5.0));
		}
		lane_speed = ((eax_3 & 0xFu) << 4) | ebp;
		eax_2 = MEM32(saved_node + 0x598u);
		model_index = edi;
		eax_2 = CosmeticUnitCreate(eax_2, g_esp + 0x18u, ebx, g_esp + 0xCu, model_index, saved_motion_index, lane_speed);
		if (eax_2 != 0u)
		{
			MEM32(esi + 0x120u) = MEM32(esi + 0x120u) + 1u;
			stack_48 = stack_48 + 1u;
		}
		t1 = stack_44;
		stack_44 = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 0x3Cu;
	return stack_48;
}

/* The CiviliansNode type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CiviliansNode_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectCreate(0x30u);
	CiviliansNodeScene = eax;
	vcSceneObjectChangeFlags(eax, 0x1014u, 0u);
	eax = vcObjectGet(6u, Male01Average140Text_VA);
	CiviliansNodeModels(0) = eax;
	eax = vcObjectGet(6u, Female01Average150Text_VA);
	CiviliansNodeModels(1) = eax;
	eax = vcObjectGet(6u, Male02PhattBoy140Text_VA);
	CiviliansNodeModels(2) = eax;
	eax = vcObjectGet(6u, Female02ShortSkirt177Text_VA);
	CiviliansNodeModels(3) = eax;
	eax = vcObjectGet(2u, PeopleSwatches01Text_VA);
	CiviliansNodeSwatches(0) = eax;
	eax = vcObjectGet(2u, PeopleSwatches02Text_VA);
	CiviliansNodeSwatches(1) = eax;
	eax = vcObjectGet(2u, PeopleSwatches03Text_VA);
	CiviliansNodeSwatches(2) = eax;
	eax = vcObjectGet(2u, PeopleRdfSwatches01Text_VA);
	CiviliansNodeSwatches(3) = eax;
	eax = vcObjectGet(9u, CiviliansNodePhIdleText_VA);
	CiviliansNodeMotions(0) = eax;
	eax = vcObjectGet(9u, PhWalkText_VA);
	CiviliansNodeMotions(1) = eax;
	eax = vcObjectGet(9u, PhRunText_VA);
	CiviliansNodeMotions(2) = eax;
	eax = vcObjectGet(9u, PhDieText_VA);
	CiviliansNodeMotions(3) = eax;
	eax = vcMultiSubObjectCreateByName(Male01Text_VA);
	CiviliansNodeMale01Object = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D92F4u, 3, eax, 0x1014u, 0u);
	eax = g_eax;
	return eax;
}

/* The CiviliansNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t CiviliansNode_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0;

	vcObjectRelease(CiviliansNodeScene);
	handle = CiviliansNodeMale01Object;
	CiviliansNodeScene = 0u;
	vcObjectRelease(handle);
	CiviliansNodeMale01Object = 0u;
	esi = CiviliansNodeModels_VA;
	do
	{
		vcObjectRelease(MEM32(esi));
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221844);
	esi = CiviliansNodeMotions_VA;
	do
	{
		eax = MEM32(esi);
		g_eax = eax;
		eax = vcObjectRelease(eax);
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221854);
	esi = CiviliansNodeSwatches_VA;
	do
	{
		g_eax = eax;
		eax = vcObjectRelease(MEM32(esi));
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x221864);
	return eax;
}

/* Shows or hides a CiviliansNode's scene_object, which draws its civilians. */
void CiviliansNodeSetVisible(uint32_t node_handle, uint32_t visible)
{
	uint32_t zero = 0, carry = 0;
	uint32_t civilians_node = 0, eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_visible = 0;

	saved_visible = visible;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &civilians_node, &ignored, &ignored_2);
	else
		civilians_node = GameObjectLastObject;
	if (civilians_node != 0u)
	{
		ecx = saved_visible;
		edx = ecx;
		carry = edx != 0u;
		edx = 0u - edx;
		zero = ecx == 0u;
		vcSceneObjectChangeFlags(CiviliansNode_scene_object(civilians_node), ((zero == 0u) - 1u) & 4u, (edx - edx - carry) & 4u);
	}
}

/* A civilians node's update: fills with civilians the lanes within range of the object it watches
   (player 1's entity unless set), and has each one stand, walk or run, turning at its lane's edge. */
uint32_t SceneObjectUpdateCosmeticUnits(uint32_t ecx, uint32_t node, uint32_t time)
{
	bool L_0D9630 = false;
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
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
				GameObjectFromHandle(eax, &player, &ignored, &ignored_2);
			else
				player = GameObjectLastObject;
			if (player != esi)
				MEM32(ebp + 0xD0u) = Player_entity(player);
		}
		x86_call(vcSceneObjectChangeFlags_entry, 0x000D9453u, 3, MEM32(ebp + 0x598u), esi, 4u);
		eax = g_eax;
		ecx = g_ecx;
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
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
				CiviliansLaneTrackEntity(ebx, 0u);
				eax = SphereIntersectsBox(g_esp + 0xCu, ebx);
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
							eax = CosmeticUnitSpawn(eax, ebx, ebp, edi);
							edi = eax;
							eax = esi - ebx;
							esi = eax - ((int32_t)eax >> 31);
							eax = stack_1FFFFC;
							esi = (int32_t)esi >> 1;
							eax = CosmeticUnitSpawn(eax, esi, ebp, 2u);
							edi += eax;
						}
						eax = stack_1FFFFC;
						eax = CosmeticUnitSpawn(eax, esi, ebp, 1u);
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
	vcPhysiqueManagerGetFirstUnit(MEM32(ebp + 0x598u), &eax, &ecx);
	esi = eax;
	stack_2C = 0u;
	if (esi == 0u)
	{
		eax = CiviliansUpdateBoundingBox(MEM32(ebp + 0x598u));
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
				ecx = CiviliansFreeUnit(stack_48, saved_eax);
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
							f0 = vcRandomCosmeticUnit();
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
						f0 = vcRandomCosmeticUnit();
						if (f0 < 0.15f)
						{
							f0 = vcRandomCosmeticUnit();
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
				f0 = vcRandomCosmeticUnit();
				if (!(f0 < 0.25))
					MEM32(esi + 0x30u) = vcGameTime;
				else
				{
					f0 = vcRandomCosmeticUnit();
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
							vcBoxCenter(edi, g_esp);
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
							f0 = vcRandomCosmeticUnit();
							if (!(f0 < 0.25))
							{
								if (!(f0 < 0.5))
								{
									if (!(f0 < 0.75))
									{
										f0 = vcRandomCosmeticUnit();
										f0 = x87_round(FLOAT_AT(g_esp) - x87_round(f0 * x87_float(stack_1FFFFC)));
									}
									else
									{
										f0 = vcRandomCosmeticUnit();
										f0 = x87_round(x87_round(f0 * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp));
									}
									MEMF(g_esp) = (float)f0;
									f0 = vcRandomCosmeticUnit();
									f0 = x87_round(FLOAT_AT(g_esp + 8u) - x87_round(f0 * x87_float(stack_30)));
								}
								else
								{
									f0 = vcRandomCosmeticUnit();
									f0 = x87_round(FLOAT_AT(g_esp) - x87_round(f0 * x87_float(stack_1FFFFC)));
									MEMF(g_esp) = (float)f0;
									f0 = vcRandomCosmeticUnit();
									f0 = x87_round(x87_round(f0 * x87_float(stack_30)) + FLOAT_AT(g_esp + 8u));
								}
							}
							else
							{
								f0 = vcRandomCosmeticUnit();
								f0 = x87_round(x87_round(f0 * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp));
								MEMF(g_esp) = (float)f0;
								f0 = vcRandomCosmeticUnit();
								f0 = x87_round(x87_round(f0 * x87_float(stack_30)) + FLOAT_AT(g_esp + 8u));
							}
							MEMF(g_esp + 8u) = (float)f0;
							MEM32(g_esp + 4u) = 0u;
							Vector3Normalize(g_esp);
							OrthonormalBasisBuildFromDirection(esi, g_esp, &ignored_3, &ecx, &ebp);
						}
					}
					else
					{
						MEM32(g_esp) = MEM32(esi + 8u);
						MEM32(g_esp + 4u) = MEM32(esi + 0x14u);
						f0_2 = FLOAT_AT(esi + 0x20u);
						MEMF(g_esp) = (float)-FLOAT_AT(g_esp);
						MEMF(g_esp + 4u) = (float)-FLOAT_AT(g_esp + 4u);
						MEMF(g_esp + 8u) = (float)-f0_2;
						OrthonormalBasisBuildFromDirection(esi, g_esp, &ignored_3, &ecx, &ebp);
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
				ecx = CiviliansFreeUnit(stack_48, saved_eax);
				stack_2C = 0u;
			}
		}
	} while (esi != 0u);
	eax = CiviliansUpdateBoundingBox(MEM32(ebp + 0x598u));
	MEM32(ebp + 0x59Cu) = saved_time;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* In the editor, makes the PointNode that marks one lane of a civilians node, at the middle of the
   lane's box. */
void CiviliansNodeCreateLanePoint(uint32_t eax, uint32_t ebx, uint32_t flags, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax_2 = 0, ebp_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
			GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax_2, &ignored, &ignored_2);
			esi_2 = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			PointNodeSetCivilianLane(MEM32(g_esp), MEM32(g_esp + 4u));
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
				GameObjectSetPlacement(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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

/* A civilians lane's marker was moved (in the editor, EditorModeOn): moves the lane's box so that the
   middle of its base is at the marker. */
void CiviliansNodeUpdateEntryBounds(uint32_t node_handle, uint32_t volume_handle, uint32_t entry_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_entry_index = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = node_handle;
	stack_1FFFFC = volume_handle;
	saved_entry_index = entry_index;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = stack_1FFFFC;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ebp = saved_entry_index;
		esi = ebp * 0x4Cu + edi;
		edx = esi + 0xD8u;
		vcBoxCenter(edx, g_esp);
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

/* A CiviliansNode's start: sixteen empty lanes, the civilians' pool with its models, swatches and
   motions, random walking and running speeds, and the update installed. */
void CiviliansNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, scene_object = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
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
	scene_object = CiviliansNode_scene_object(node);
	CiviliansNode_updated_at(node) = ebx;
	CiviliansNode_next_spawn_time(node) = ebx;
	CiviliansNode_shortfall(node) = ebx;
	CiviliansInitUnitPool(scene_object);
	CiviliansSetFadeDistances(CiviliansNode_scene_object(node), CiviliansSceneFields_BITS(0), CiviliansSceneFields_BITS(1));
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(0), ebx);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(1), 1u);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(2), 2u);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(3), 3u);
	do
	{
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(edi), ebx, edi);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(edi), 1u, edi);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(edi), 2u, edi);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(edi), 3u, edi);
		edi++;
	} while ((int32_t)edi < 4);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(0), ebx);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(1), 1u);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(2), 2u);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(3), 3u);
	eax = CiviliansNodeMale01Object;
	ecx = vcObjectCacheHandle;
	if (eax == ecx)
	{
		eax = vcObjectCacheData;
		ecx = vcGeometryTrailSetMaterial(ecx, CiviliansNode_scene_object(node), MEM32(eax + 0xBCu));
		do
		{
			f0 = vcRandomCosmeticUnit();
			MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
			f0 = vcRandomCosmeticUnit();
			ebx += 4u;
			MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)ebx < 0x14);
		MEM32(saved_entry + 8u) = SceneObjectUpdateCosmeticUnits_VA;
		return;
	}
	if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		ecx = vcGeometryTrailSetMaterial(ecx, CiviliansNode_scene_object(node), MEM32(eax + 0xBCu));
		do
		{
			f0 = vcRandomCosmeticUnit();
			MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
			f0 = vcRandomCosmeticUnit();
			ebx += 4u;
			MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)ebx < 0x14);
		MEM32(saved_entry + 8u) = SceneObjectUpdateCosmeticUnits_VA;
		return;
	}
	edx = vcClassByType(((uint16_t)(CiviliansNodeMale01Object >> 16)));
	vcObjectCacheHandle = eax;
	ecx = MEM32(edx + 0x6Cu);
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
	vcObjectCacheData = eax;
	ecx = vcGeometryTrailSetMaterial(ecx, CiviliansNode_scene_object(node), MEM32(eax + 0xBCu));
	do
	{
		f0 = vcRandomCosmeticUnit();
		MEMF(ebx + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 0.5) * 0.01f) + 1.0) * 0.033f);
		f0 = vcRandomCosmeticUnit();
		ebx += 4u;
		MEMF(ebx + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(f0 * 1.5) * 0.01f) + 4.0) * 0.033f);
	} while ((int32_t)ebx < 0x14);
	MEM32(saved_entry + 8u) = SceneObjectUpdateCosmeticUnits_VA;
}

/* Draws a civilians node in the editor: what is under it, and circles of its range around the object it
   is given, or turning in yellow around a stand-in entity. */
void CiviliansNodeDrawOutlines(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t own_handle, uint32_t node, uint32_t draw_data)
{
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
	GameObjectSendMessageToChildren(MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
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
			PlayerStandInEntityNodeGetObject(MEM32(g_esp), &eax_2, &ignored_2);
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
				GameObjectFromHandle(MEM32(g_esp), &eax_2, &ignored_2, &ignored_3);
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
			NodeDrawCircle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2);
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
			NodeDrawCircle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2);
			break;
		}
	}
	else
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		EntityGetTransform(MEM32(g_esp), MEM32(g_esp + 4u));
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
		NodeDrawCircle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2);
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
		NodeDrawCircle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2);
	}
	if (MEM32(MEM32(ebp_2 + 0x10u) + 0xC8u) == 1u)
		CiviliansNodeOutlineTick = CiviliansNodeOutlineTick + 1u;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
}

/* A civilians node told to be on or off: shows its civilians and runs their update, or hides them and
   stops it. */
void CiviliansNodeSetState(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 1u)
	{
		vcSceneObjectChangeFlags(CiviliansNode_scene_object(node), 4u, 0u);
		GameObjectEntry_update(entry) = 0u;
		return;
	}
	vcSceneObjectChangeFlags(CiviliansNode_scene_object(node), 0u, 4u);
	GameObjectEntry_update(entry) = SceneObjectUpdateCosmeticUnits_VA;
}

/* The CiviliansNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CiviliansNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_3 = 0, node = 0, sender = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = vcObjectClone(CiviliansNodeScene);
		MEM32(saved_object + 0x598u) = eax;
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			vcObjectRelease(CiviliansNode_scene_object(object));
			return 1u;
		}
		if (id != 0x2AF8u)
		{
			if (id == 0x2AF9u)
				return 1u;
			if (id == 0x2AFAu)
			{
				CiviliansNodeSetState(data, handle, object, game_object_entry);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			NodeDestroySubtree(handle, &ignored, &ignored_3);
			vcSceneObjectChangeFlags(MEM32(saved_object + 0x598u), 4u, 0u);
			return 1u;
		}
		node = object;
		CiviliansNodeDrawOutlines(sender, ebx, ebp, esi, game_object_entry, game_object_entry, handle, node, data);
		return 1u;
	}
	CiviliansNodeInitialize(data, handle, object, game_object_entry);
	return 1u;
}

/* Reads an object of the CiviliansNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CiviliansNode_Load(uint32_t ebx, uint32_t esi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	ebp = version;
	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		stack_C = eax;
		esi_2 = eax;
	}
	else
	{
		esi_2 = GameObjectLastObject;
		stack_C = esi_2;
	}
	GameObjectLoad(edi, &eax, &ignored_2);
	MEM32(esi_2 + 0xD0u) = eax;
	vcFileReadU32(edi, esi_2 + 0xD4u);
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
			FileReadBox(edi, esi_2 - 0x18u);
			vcFileReadU32(edi, esi_2);
			FileReadTriples(edi, esi_2 + 4u, 1u, &ignored_3, &ignored_2);
			ebx_2 = esi_2 + 0x10u;
			vcFileReadU32(edi, ebx_2);
			if ((int32_t)ebp >= 6)
			{
				vcFileReadU32(edi, esi_2 + 0x14u);
				vcFileReadU32(edi, esi_2 + 0x18u);
			}
			if ((int32_t)ebp >= 7)
				vcFileReadU32(edi, esi_2 + 0x28u);
		}
		if (MEM32(ebx_2) == 0u)
			MEM32(ebx_2) = 0x1Eu;
		esi_2 += 0x4Cu;
		t1 = stack;
		stack = t1 - 1u;
	} while (t1 != 1u);
	edi = stack_C;
	ebp = saved_eax;
	GameObjectSendSetOrToggleState(ebp, MEM32(edi + 0xC8u), &ignored_3, &esi_2);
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
			f0_2 = vcRandomCosmeticUnit();
			if (f0_2 < 0.5)
				MEMF(esi_2) = (float)-FLOAT_AT(esi_2);
			MEMF(esi_2 + 4u) = (float)-FLOAT_AT(esi_2 + 4u);
			MEMF(esi_2 + 8u) = (float)-FLOAT_AT(esi_2 + 8u);
		}
		CiviliansNodeCreateLanePoint(edi, ebx_2, ebp, &ebp, &esi_2, &edi);
		ebx_2++;
		esi_2 += 0x4Cu;
		if ((int32_t)ebx_2 >= 0x10)
			break;
		ecx = 0u;
	}
	return ebp;
}

/* Registers the CiviliansNode type (Node 24), the civilians Male01, Female01, Male02 and Female02: fills
   its GameObjectType and stores it in its family. */
void CiviliansNode_Register(uint32_t family)
{
	GameObjectType_size(CiviliansNodeType_VA) = 0x5A8u;
	GameObjectType_startup(CiviliansNodeType_VA) = CiviliansNode_Startup_VA;
	GameObjectType_shutdown(CiviliansNodeType_VA) = CiviliansNode_Shutdown_VA;
	GameObjectType_state_machine(CiviliansNodeType_VA) = CiviliansNode_StateMachine_VA;
	GameObjectType_load(CiviliansNodeType_VA) = CiviliansNode_Load_VA;
	GameObjectType_collect(CiviliansNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(CiviliansNodeType_VA) = 7u;
	GameObjectType_flags(CiviliansNodeType_VA) = 0u;
	GameObjectFamily_types(family)[24] = CiviliansNodeType_VA;
}

/* The RawBlockNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RawBlockNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t message_data)
{
	uint32_t handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, message_data, &ignored_2, &ignored_3, &ignored);
			return 1u;
		}
		if (id == 0x2AFBu)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		return 1u;
	}
	NodeInitFromStart(handle, message_data);
	node = saved_object;
	x86_rep_stos32(node + 0xD0u, 0u, 0x40u);
	Node_flags(node) |= 0x40000000u;
	return 1u;
}

/* Reads an object of the RawBlockNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t RawBlockNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
		GameObjectFromHandle(esi_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	vcFileReadBytes(edi, eax + 0xD0u, 0x100u);
	return esi_2;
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
	GameObjectType_startup(RawBlockNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(RawBlockNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(RawBlockNodeType_VA) = RawBlockNode_StateMachine_VA;
	GameObjectType_load(RawBlockNodeType_VA) = RawBlockNode_Load_VA;
	GameObjectType_collect(RawBlockNodeType_VA) = RawBlockNode_Collect_VA;
	GameObjectFamily_types(family)[23] = RawBlockNodeType_VA;
}

/* In the editor (EditorModeOn): makes a Node 22's "Control Point", a PointNode of kind 5 at its
   saved_position. */
uint32_t NodeCreateChildGameObject(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t node)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
		GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		PointNodeSetControlPoint(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 0x24u;
		if (esi_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			GameObjectMoveTo(ignored_2, MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 8u;
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return edi_2;
}

/* Node 22's start (OutlineNode): copies the template and, unless the start record says none, saves its
   position and matrix, sets radius to 200 and makes its "Control Point" PointNode
   (NodeCreateChildGameObject). */
void OutlineNodeInit(uint32_t handle, uint32_t ebp, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	NodeInitFromStart(handle, data);
	Node_flags(node) |= 0x142u;
	Node_state(node) = 1;
	MEM32(saved_entry + 8u) = DoNothing_VA;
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
		OutlineNode_radius(node) = 0xC8;
		OutlineNode_flag(node) = 0;
		OutlineNode_saved_rotation_BITS(node)[6] = ecx;
		OutlineNode_saved_rotation_BITS(node)[7] = edx;
		OutlineNode_saved_rotation_BITS(node)[8] = eax;
		NodeCreateChildGameObject(ebp, node, data, handle, node);
	}
}

/* Node 22's draw: passes the message on to its children and draws two blue circles of radius radius at
   saved_position. */
void OutlineNodeDraw(uint32_t ebx, uint32_t esi, uint32_t node)
{
	uint32_t ebp = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0x3F800000u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	GameObjectSendMessageToChildren(ebx, esi, &ignored, &ignored_2);
	ebp = node + 0xD0u;
	NodeDrawCircle(ebx, ebp, float_to_bits((float)(double)(int32_t)OutlineNode_radius(node)), 0xFF0000FFu, g_esp, &ignored, &ignored_2);
	NodeDrawCircle(ebx, ebp, float_to_bits((float)(double)(int32_t)OutlineNode_radius(node)), 0xFF0000FFu, g_esp + 0xCu, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* Node 22's answer to being moved: copies its position and matrix into saved_position and
   saved_rotation. */
void OutlineNodeSaveTransform(uint32_t node)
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

/* Node 22's state machine: start (OutlineNodeInit), draw (OutlineNodeDraw), moved
   (OutlineNodeSaveTransform), on or off (NodeSetOrToggleState) and destroy (NodeDestroySubtree). */
uint32_t NodeHandleMessage(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			OutlineNodeDraw(handle, data, object);
			return 1u;
		}
		if (id == 0x2AF9u)
		{
			OutlineNodeSaveTransform(object);
			return 1u;
		}
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_3);
		return 1u;
	}
	OutlineNodeInit(handle, ebp, object, data, game_object_entry);
	return 1u;
}

/* Node 22's load: the node (NodeLoad), then saved_position, flag, radius and saved_rotation, and its
   "Control Point" made again. */
uint32_t NodeRead(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	FileReadTriples(ebx, esi_2 + 0xD0u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(ebx, esi_2 + 0x100u);
	vcFileReadU32(ebx, esi_2 + 0x104u);
	FileReadMatrix(ebx, esi_2 + 0xDCu);
	GameObjectDestroyChildren(edi_2);
	edi_2 = NodeCreateChildGameObject(ebp, esi_2, edi_2, edi_2, esi_2);
	return edi_2;
}

/* Registers Node 22 (the OutlineNode, 0x108 bytes): fills its GameObjectType and stores it in the Node
   family. */
void NodeClassRegister(uint32_t family)
{
	GameObjectType_size(NodeClassType_VA) = 0x108u;
	GameObjectType_startup(NodeClassType_VA) = DoNothing_VA;
	GameObjectType_shutdown(NodeClassType_VA) = DoNothing_VA;
	GameObjectType_state_machine(NodeClassType_VA) = NodeHandleMessage_VA;
	GameObjectType_load(NodeClassType_VA) = NodeRead_VA;
	GameObjectType_collect(NodeClassType_VA) = Node_Collect_VA;
	GameObjectType_version(NodeClassType_VA) = 1u;
	GameObjectType_flags(NodeClassType_VA) = 0u;
	GameObjectFamily_types(family)[22] = NodeClassType_VA;
}

/* The CollisionVolumeNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CollisionVolumeNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t collision_volume_node = 0, eax = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		if (MEM32(data + 0x7Cu) != 0u)
		{
			CollisionVolumeNode_volume(object) = 0u;
			return 1u;
		}
		eax = vcObjectCreate(0x1Au);
		MEM32(saved_object + 0xD0u) = eax;
		vcSceneObjectChangeFlags(eax, 0x10u, 0u);
		return 1u;
	}
	if (id == 0xFFF9u)
	{
		GameObjectSceneObjectSetBoundsAndUser(data, object, handle);
		return 1u;
	}
	if (id == 0xFFFEu)
	{
		vcObjectRelease(CollisionVolumeNode_volume(object));
		return 1u;
	}
	if (id == 0x2AF8u)
	{
		CollisionVolumeNodeDraw(object, ebp);
		return 1u;
	}
	if (id != 0x2AF9u)
	{
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		return 1u;
	}
	collision_volume_node = object;
	SceneObjectSetTransform(CollisionVolumeNode_volume(collision_volume_node), collision_volume_node + 0x88u, collision_volume_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the CollisionVolumeNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CollisionVolumeNode_Load(uint32_t ebp, uint32_t edi, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, edi_2 = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_version = 0;
	uint32_t t1 = 0;

	saved_version = version;
	ebx = file;
	esi = version;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
		return eax;
	if (ebp_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	eax = vcObjectLoad(ebx);
	MEM32(edi_2 + 0xD0u) = eax;
	if (eax != 0u)
	{
		vcSceneObjectChangeFlags(eax, 0u, 0x10u);
		if ((int32_t)esi < 1)
		{
			MEM32(edi_2 + 0xD4u) = 8u;
			vcSceneObjectSetUser(MEM32(edi_2 + 0xD0u), ebp_2);
			vcSceneObjectSetCollisionGroups(MEM32(edi_2 + 0xD0u), MEM32(edi_2 + 0xD4u));
			return ebp_2;
		}
		esi = edi_2 + 0xD4u;
		vcFileReadU32(ebx, esi);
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
	vcSceneObjectSetUser(MEM32(edi_2 + 0xD0u), ebp_2);
	vcSceneObjectSetCollisionGroups(MEM32(edi_2 + 0xD0u), MEM32(edi_2 + 0xD4u));
	return ebp_2;
}

/* Registers the CollisionVolumeNode type (Node 21), the levels' "collsion volume", 521 of them, and
   "ceiling": fills its GameObjectType and stores it in its family. */
void CollisionVolumeNode_Register(uint32_t family)
{
	GameObjectType_size(CollisionVolumeNodeType_VA) = 0xD8u;
	GameObjectType_startup(CollisionVolumeNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(CollisionVolumeNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(CollisionVolumeNodeType_VA) = CollisionVolumeNode_StateMachine_VA;
	GameObjectType_load(CollisionVolumeNodeType_VA) = CollisionVolumeNode_Load_VA;
	GameObjectType_collect(CollisionVolumeNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(CollisionVolumeNodeType_VA) = 5u;
	GameObjectType_flags(CollisionVolumeNodeType_VA) = 0u;
	GameObjectFamily_types(family)[21] = CollisionVolumeNodeType_VA;
}

/* A BoxVolumeNode's start: a box 50 on a side centred on it, and the PointNodes at two of its corners,
   "Point1 - Width" and "Point2 - Breadth". */
void BoxVolumeNodeStart(uint32_t data, uint32_t handle, uint32_t ebp, uint32_t node, uint32_t edi)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0;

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
	NodeInitFromStart(MEM32(g_esp), MEM32(g_esp + 4u));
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
	GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored_2, &ignored);
	edi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	PointNodeSetBoxCorner(MEM32(g_esp), MEM32(g_esp + 4u));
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
	GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored_2, &ignored);
	edi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	PointNodeSetBoxCorner(MEM32(g_esp), MEM32(g_esp + 4u));
	BoxVolumeNode_max_point(node) = edi_2;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
}

/* Makes a box volume's bounds, centred on the node, from its width, breadth and height. */
void BoxVolumeNodeSetBounds(uint32_t bounds)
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
	uint32_t box_volume_node = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, stack_1C = 0, saved_node_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	saved_node_handle = node_handle;
	box_volume_node = node;
	eax = MEM32(box_volume_node + 0x108u);
	if (eax != 0u)
		GameObjectSendMessageToChildren(eax, data, &ignored, &ignored_2);
	ebp = box_volume_node + 0x7Cu;
	stack_18 = box_volume_node + 0xDCu;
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
	GameObjectMoveTo(0u, BoxVolumeNode_max_point(box_volume_node), g_esp);
	NodeSendMoved(BoxVolumeNode_max_point(box_volume_node));
	eax = box_volume_node + 0xD0u;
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
	GameObjectMoveTo(ignored_3, BoxVolumeNode_min_point(box_volume_node), g_esp);
	NodeSendMoved(BoxVolumeNode_min_point(box_volume_node));
	GameObjectSendMessageToChildren(saved_node_handle, data, &ignored, &ignored_2);
	GameObjectSendMessageToChildren(BoxVolumeNode_max_point(box_volume_node), data, &ignored, &ignored_2);
	GameObjectSendMessageToChildren(BoxVolumeNode_min_point(box_volume_node), data, &ignored, &ignored_2);
	IndexedLineListDrawTransformed(saved_eax, 0xFFFF0000u, box_volume_node + 0x88u, ebp, &ignored, &ignored_2, &ebp);
	g_esp = g_esp + 0xCu;
}

/* The BoxVolumeNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BoxVolumeNode_StateMachine(uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t box_volume_node = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, node = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		BoxVolumeNodeStart(data, handle, ebp, object, edi);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0x2AF8u)
	{
		if (id == 0x2AF9u)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored, &ignored_2);
		box_volume_node = saved_object;
		BoxVolumeNode_max_point(box_volume_node) = 0u;
		BoxVolumeNode_min_point(box_volume_node) = 0u;
		return 1u;
	}
	node = object;
	BoxVolumeNodeDraw(node, data, handle);
	return 1u;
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
	GameObjectType_startup(BoxVolumeNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(BoxVolumeNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(BoxVolumeNodeType_VA) = BoxVolumeNode_StateMachine_VA;
	GameObjectType_collect(BoxVolumeNodeType_VA) = Node_Collect_VA;
	GameObjectType_version(BoxVolumeNodeType_VA) = 1u;
	GameObjectFamily_types(family)[20] = BoxVolumeNodeType_VA;
}

/* A corner point of a box volume moved: with the box set to resize, its width (point 0) or breadth
   (point 1) follows the point and it is centred again (BoxVolumeNodeSetBounds); otherwise the whole box
   moves so that its corner is at the point. */
void BoxVolumeNodeCornerMoved(uint32_t box_handle, uint32_t point_handle, uint32_t corner)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_corner = 0, saved_point_handle = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	saved_point_handle = point_handle;
	saved_corner = corner;
	eax = box_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_point_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
			VectorAdd(eax, esi + 0xD0u, esi + 0x7Cu);
			return;
		}
		VectorAdd(eax, esi + 0xDCu, esi + 0x7Cu);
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
	MEM32(esi + 0xF0u) = x87_ftol(f0);
	BoxVolumeNodeSetBounds(esi + 0xD0u);
}

/* Reads an object of the SoundNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SoundNode_Load(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, edi_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	esi = file;
	g_esp = g_esp - 8u;
	NodeLoad(esi, type, &eax, &ebx, &ebp, &esi, &edi);
	ebp_2 = eax;
	if (ebp_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (ebp_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp_2, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	ebx_2 = edi_2 + 0xD4u;
	vcFileReadU32(esi, ebx_2);
	vcFileReadU32(esi, edi_2 + 0xD8u);
	vcFileReadU32(esi, g_esp + 4u);
	vcFileReadU32(esi, g_esp);
	eax = vcObjectLoad(esi);
	MEM32(edi_2 + 0xD0u) = eax;
	SoundObjectSetRange(eax, MEM32(g_esp + 4u), MEM32(g_esp));
	if (MEM32(ebx_2) != 0u)
		GameObjectSendSetOrToggleState(ebp_2, MEM32(edi_2 + 0xC8u), &ignored_3, &esi);
	g_esp = g_esp + 8u;
	return ebp_2;
}

/* Draws a sound node in the editor: what is under it, a small red box and, for a positional sound,
   circles of its ranges. */
void SoundNodeDrawRangeOutline(uint32_t node, uint32_t data, uint32_t node_handle)
{
	uint32_t eax = 0, ebp = 0, edi = 0, ignored = 0, ignored_2 = 0, radius = 0, sound = 0;

	ebp = node_handle;
	g_esp = g_esp - 0x2Cu;
	GameObjectSendMessageToChildren(ebp, data, &ignored, &ignored_2);
	edi = node + 0x7Cu;
	MEM32(g_esp + 0x14u) = 0xC0400000u;
	MEM32(g_esp + 0x18u) = 0xC0400000u;
	MEM32(g_esp + 0x1Cu) = 0xC0400000u;
	MEM32(g_esp + 0x20u) = 0x40400000u;
	MEM32(g_esp + 0x24u) = 0x40400000u;
	MEM32(g_esp + 0x28u) = 0x40400000u;
	IndexedLineListDrawTransformed(g_esp + 0x14u, 0xFFFF0000u, node + 0x88u, edi, &ignored, &ignored_2, &ebp);
	sound = SoundNode_sound(node);
	if (sound == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return;
	}
	if (sound != vcObjectCacheHandle)
	{
		if ((sound & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = sound;
			eax = MEM32((sound & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(sound >> 16) + 0x6Cu));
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
	SoundObjectGetRange(SoundNode_sound(node), g_esp, g_esp + 4u);
	if (FLOAT_AT(g_esp) > 0.0f)
	{
		radius = MEM32(g_esp);
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0x3F800000u;
		MEM32(g_esp + 0x10u) = 0u;
		NodeDrawCircle(ebp, edi, radius, 0xFFFF0000u, g_esp + 8u, &ignored, &ignored_2);
		radius = MEM32(g_esp);
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0x3F800000u;
		NodeDrawCircle(ebp, edi, radius, 0xFFFF0000u, g_esp + 8u, &ignored, &ignored_2);
	}
	radius = MEM32(g_esp + 4u);
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0u;
	NodeDrawCircle(ebp, edi, radius, 0xFF0000FFu, g_esp + 8u, &ignored, &ignored_2);
	radius = MEM32(g_esp + 4u);
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	NodeDrawCircle(ebp, edi, radius, 0xFF0000FFu, g_esp + 8u, &ignored, &ignored_2);
	g_esp = g_esp + 0x2Cu;
}

/* A sound node told to be on or off: plays its sound, at its place when it is a positional one, or stops
   it. */
void SoundNodeApplyState(uint32_t data, uint32_t handle, uint32_t edx, uint32_t node)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, playing = 0, sound_2 = 0;
	uint32_t stack = 0;
	uint8_t t2 = 0;
	uint32_t t1 = 0;

	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &edx);
	sound_2 = SoundNode_sound(node);
	if (sound_2 == 0u)
		return;
	if (sound_2 != vcObjectCacheHandle)
	{
		if ((sound_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			edx = MEM32(vcClassByType(sound_2 >> 16) + 0x6Cu);
			eax = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + edx);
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
		playing = SoundNode_playing(node);
		if (t2 == 0u)
		{
			if (playing != 0u)
			{
				SoundSlotPlayVoice(SoundNode_sound(node));
				return;
			}
			stack = SoundNode_sound(node);
			SoundSlotPlayBuffer(stack);
			return;
		}
		if (playing == 0u)
		{
			vcSoundPlayAtPoint(SoundNode_sound(node), node + 0x7Cu);
			return;
		}
		vcSoundPlayAtPointHeld(SoundNode_sound(node), node + 0x7Cu);
		return;
	}
	if (ecx != 1u)
		return;
	if ((MEM8(eax + 4u) & 1u) == 0u)
	{
		ObjectStopSoundChannelBuffer(edx, SoundNode_sound(node));
		return;
	}
	ObjectRemoveFromQuadtree(SoundNode_sound(node));
}

/* The SoundNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SoundNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, esi = 0, game_object_message = 0, handle = 0, id = 0, node = 0, sound_node = 0, sound_node_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		esi = data;
		NodeInitFromStart(handle, esi);
		eax = MEM32(esi + 0x74u);
		sound_node_2 = saved_object;
		if ((int32_t)eax > 0)
		{
			eax = vcObjectAddRef(eax);
			SoundNode_sound(sound_node_2) = eax;
		}
		Node_flags(sound_node_2) |= 0x40u;
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0x2AF8u)
	{
		if (id != 0x2AF9u)
		{
			if (id == 0x2AFAu)
			{
				SoundNodeApplyState(data, handle, id, object);
				return 1u;
			}
			if (id == 0x2AFBu)
			{
				MEM32(data) = SoundNode_sound(object);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			GameObjectReleaseSceneObject(handle, time, object);
			return 1u;
		}
		sound_node = object;
		ObjectSetPosition(SoundNode_sound(sound_node), sound_node + 0x7Cu);
		return 1u;
	}
	node = object;
	SoundNodeDrawRangeOutline(node, data, handle);
	return 1u;
}

/* Registers the SoundNode type (Node 19), a sound placed in a level: jetloop_m.wav, jetignite.wav,
   heavy_missile_launch_m.wav: fills its GameObjectType and stores it in its family. */
void SoundNode_Register(uint32_t family)
{
	GameObjectType_version(SoundNodeType_VA) = 0u;
	GameObjectType_flags(SoundNodeType_VA) = 0u;
	GameObjectType_size(SoundNodeType_VA) = 0xDCu;
	GameObjectType_startup(SoundNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SoundNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SoundNodeType_VA) = SoundNode_StateMachine_VA;
	GameObjectType_load(SoundNodeType_VA) = SoundNode_Load_VA;
	GameObjectType_collect(SoundNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[19] = SoundNodeType_VA;
}

/* An EffectNode's start: copies the template, takes its particle system, restarts and shows it. */
void EffectNodeInitialize(uint32_t handle, uint32_t ebx, uint32_t ebp, uint32_t node, uint32_t data)
{
	uint32_t argument = 0, eax = 0, edx = 0;

	edx = NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if ((int32_t)argument > 0)
	{
		eax = vcObjectAddRef(argument);
		EffectNode_effect(node) = eax;
		vcParticleSystemRestart(edx, ebx, ebp, eax);
		vcSceneObjectChangeFlags(EffectNode_effect(node), 0u, 4u);
	}
	eax = Node_flags(node) | 0x142u;
	Node_state(node) = 1;
	Node_flags(node) = eax;
}

/* An effect node told to be on or off: runs or pauses its particle system and sets what it emits by
   that. */
void EffectNodeApplyState(uint32_t node, uint32_t handle, uint32_t data)
{
	uint32_t eax = 0, edi = 0, edx = 0, effect = 0, effect_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0;

	effect = EffectNode_effect(node);
	if (effect != vcObjectCacheHandle)
	{
		if (effect == 0u || (effect & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = effect;
			eax = MEM32((effect & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(effect >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	eax = handle;
	NodeSetOrToggleState(eax, data, &ignored, &ignored_2, &ignored_3);
	t1 = Node_state(node);
	eax = t1 - 1u;
	if (t1 == 1u)
	{
		effect_3 = EffectNode_effect(node);
		vcParticleSystemSetCount(effect_3, effect_3, MEM32(edi + 0x178u));
		vcParticleSystemSetPaused(EffectNode_effect(node), 0u);
		return;
	}
	if (eax != 1u)
		return;
	vcParticleSystemSetPaused(EffectNode_effect(node), 1u);
	edx = MEM32(edi + 0x178u);
	vcParticleSystemSetCount(edx, EffectNode_effect(node), edx);
}

/* The EffectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EffectNode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t effect_node = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, source_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		EffectNodeInitialize(handle, ebx, ebp, object, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0x2AF8u)
	{
		if (id != 0x2AF9u)
		{
			if (id != 0x2AFAu)
			{
				if (id == 0x2AFBu)
				{
					MEM32(data) = EffectNode_effect(object);
					return 1u;
				}
				if (id != 0x2AFCu)
				{
					if (id == 0xF006u)
					{
						MEM32(data) = EffectNode_effect(object);
						return 1u;
					}
					if (id != 0xFFFAu)
						return 0u;
					NodeDestroySubtree(handle, &ignored, &ignored_2);
					vcObjectRelease(MEM32(saved_object + 0xD0u));
					return 1u;
				}
				source_handle = handle;
				GameObjectCloneSceneObject(saved_object, ebx, data, source_handle);
				return 1u;
			}
			EffectNodeApplyState(saved_object, handle, data);
			return 1u;
		}
		effect_node = object;
		SceneObjectSetTransform(EffectNode_effect(effect_node), effect_node + 0x88u, effect_node + 0x7Cu);
		return 1u;
	}
	EffectNodeDraw(saved_object, data, handle);
	return 1u;
}

/* Reads an object of the EffectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EffectNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx_2 = 0, edi = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	ebx_2 = eax;
	if (ebx_2 == 0u)
		return eax;
	if (ebx_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	eax = vcObjectLoad(edi);
	MEM32(esi_2 + 0xD0u) = eax;
	if (eax != 0u)
	{
		vcObjectCacheResolve(&eax, &ignored_2);
		edi = eax;
		if (edi != 0u)
		{
			vcSceneObjectChangeFlags(MEM32(esi_2 + 0xD0u), 0u, 4u);
			vcParticleSystemStartEmitting(MEM32(esi_2 + 0xD0u), &ignored_2, &ebx_2, &ebp);
			edx = MEM32(edi + 0x178u);
			vcParticleSystemSetCount(edx, MEM32(esi_2 + 0xD0u), edx);
		}
	}
	return ebx_2;
}

/* Registers the EffectNode type (Node 12), an effect placed in a level: smoldering smoke, blast mark
   smolder, crater smoke, fx_fire: fills its GameObjectType and stores it in its family. */
void EffectNode_Register(uint32_t family)
{
	GameObjectType_version(EffectNodeType_VA) = 0u;
	GameObjectType_flags(EffectNodeType_VA) = 0u;
	GameObjectType_size(EffectNodeType_VA) = 0xD4u;
	GameObjectType_startup(EffectNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(EffectNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(EffectNodeType_VA) = EffectNode_StateMachine_VA;
	GameObjectType_load(EffectNodeType_VA) = EffectNode_Load_VA;
	GameObjectType_collect(EffectNodeType_VA) = NodeCollectVcObject_VA;
	GameObjectFamily_types(family)[12] = EffectNodeType_VA;
}

/* Reads an object of the PointNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PointNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	vcFileReadU32(ebx, esi_2 + 0xD0u);
	vcFileReadU32(ebx, esi_2 + 0xD4u);
	vcFileReadU32(ebx, esi_2 + 0xD8u);
	return edi_2;
}

/* Makes a PointNode one of a spawn group's points: kind 3, index which point. */
void PointNodeSetSpawnGroupPoint(uint32_t object_handle, uint32_t point_index)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, point_node = 0;
	uint32_t saved_point_index = 0;

	saved_point_index = point_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = saved_point_index;
		PointNode_kind(point_node) = 3;
		return;
	}
	point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = point_index;
	PointNode_kind(point_node) = 3;
}

/* Makes a PointNode one of a box volume's two corner points: kind 4, index which corner (0 the width's,
   1 the breadth's). */
void PointNodeSetBoxCorner(uint32_t node_handle, uint32_t owner)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, point_node = 0;
	uint32_t saved_owner = 0;

	saved_owner = owner;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = saved_owner;
		PointNode_kind(point_node) = 4;
		return;
	}
	point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = owner;
	PointNode_kind(point_node) = 4;
}

/* Makes a PointNode the "Control Point" of a Node 22 (OutlineNode): kind 5. */
void PointNodeSetControlPoint(uint32_t node_handle, uint32_t owner)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, point_node = 0;
	uint32_t saved_owner = 0;

	saved_owner = owner;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = saved_owner;
		PointNode_kind(point_node) = 5;
		return;
	}
	point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = owner;
	PointNode_kind(point_node) = 5;
}

/* The PointNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PointNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t edx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, point_node = 0, sender = 0, sender_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x2AF8u)
		{
			if (id == 0x2AFAu)
			{
				NodeSetOrToggleState(handle, data, &ignored_2, &ignored_3, &ignored);
				return 1u;
			}
			if (id == 0x2AF9u)
			{
				GameObjectDispatchStateTargetAction(handle, object);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			NodeDestroySubtree(handle, &ignored_2, &ignored);
			return 1u;
		}
		sender_2 = sender;
		PointNodeDraw(object, handle, data, sender_2);
		return 1u;
	}
	NodeInitFromStart(handle, data);
	point_node = saved_object;
	edx = Node_flags(point_node) | 0x20020000u;
	PointNode_kind(point_node) = -1;
	Node_flags(point_node) = edx;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the PointNode type (Node 10), the levels' "multiplayer spawn point" and "control point"; a
   spline, a path and the civilians make them for their points: fills its GameObjectType and stores it in
   its family. */
void PointNode_Register(uint32_t family)
{
	GameObjectType_version(PointNodeType_VA) = 0u;
	GameObjectType_flags(PointNodeType_VA) = 0u;
	GameObjectType_size(PointNodeType_VA) = 0xDCu;
	GameObjectType_startup(PointNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PointNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PointNodeType_VA) = PointNode_StateMachine_VA;
	GameObjectType_load(PointNodeType_VA) = PointNode_Load_VA;
	GameObjectType_collect(PointNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[10] = PointNodeType_VA;
}

/* Draws a scene object node in the editor: what is under it and its object's box. */
void SceneObjectNodeDrawBounds(uint32_t eax, uint32_t node, uint32_t ebp, uint32_t data)
{
	uint32_t ignored = 0, ignored_2 = 0, scene_object_node = 0;

	scene_object_node = node;
	g_esp = g_esp - 0x18u;
	GameObjectSendMessageToChildren(eax, data, &ignored, &ignored_2);
	vcSceneObjectGetBounds(SceneObjectNode_scene_object(scene_object_node), g_esp);
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, scene_object_node + 0x88u, scene_object_node + 0x7Cu, &ignored, &ignored_2, &ebp);
	g_esp = g_esp + 0x18u;
}

/* The SceneObjectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SceneObjectNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, esi = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scene_object_node = 0, scene_object_node_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		esi = data;
		NodeInitFromStart(handle, esi);
		eax = MEM32(esi + 0x74u);
		scene_object_node_2 = saved_object;
		if ((int32_t)eax > 0)
		{
			eax = vcObjectAddRef(eax);
			SceneObjectNode_scene_object(scene_object_node_2) = eax;
		}
		Node_flags(scene_object_node_2) |= 0x20000142u;
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF8u)
	{
		SceneObjectNodeDrawBounds(handle, object, ebp, data);
		return 1u;
	}
	if (id != 0x2AF9u)
	{
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, data, &ignored_3, &ignored_2, &ignored);
			return 1u;
		}
		if (id == 0x2AFBu || id == 0xF006u)
		{
			MEM32(data) = SceneObjectNode_scene_object(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_3, &ignored);
		vcObjectRelease(MEM32(saved_object + 0xD0u));
		return 1u;
	}
	scene_object_node = object;
	SceneObjectSetTransform(SceneObjectNode_scene_object(scene_object_node), scene_object_node + 0x88u, scene_object_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the SceneObjectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SceneObjectNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	edi_2 = eax;
	if (edi_2 == 0u)
		return eax;
	if (edi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi_2, &eax, &ignored, &ignored_2);
		esi_2 = eax;
	}
	else
		esi_2 = GameObjectLastObject;
	eax = vcObjectLoad(ebx);
	MEM32(esi_2 + 0xD0u) = eax;
	MEM32(esi_2 + 0x40u) = MEM32(esi_2 + 0x40u) | 0x20000000u;
	return edi_2;
}

/* Registers the SceneObjectNode type (Node 7), an object of a model node's scene: a ModelNode makes one
   for each object of class 7 of the scene it clones, with the object's name, place and handle (and a
   LightNode for each of class 3): fills its GameObjectType and stores it in its family. */
void SceneObjectNode_Register(uint32_t family)
{
	GameObjectType_version(SceneObjectNodeType_VA) = 0u;
	GameObjectType_flags(SceneObjectNodeType_VA) = 0u;
	GameObjectType_size(SceneObjectNodeType_VA) = 0xD4u;
	GameObjectType_startup(SceneObjectNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(SceneObjectNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(SceneObjectNodeType_VA) = SceneObjectNode_StateMachine_VA;
	GameObjectType_load(SceneObjectNodeType_VA) = SceneObjectNode_Load_VA;
	GameObjectType_collect(SceneObjectNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[7] = SceneObjectNodeType_VA;
}

/* An AnimationNode's start: copies the template, gets the motion the node is named after and leaves it
   off. */
void AnimationNodeInit(uint32_t handle, uint32_t data, uint32_t node)
{
	uint32_t eax = 0;

	NodeInitFromStart(handle, data);
	AnimationNode_object(node) = 0u;
	if (MEM8(NodeStart_name_VA(data)) != 0u)
	{
		eax = vcObjectGet(9u, data);
		AnimationNode_object(node) = eax;
		if (eax != 0u)
			Node_state(node) = 2;
		return;
	}
	Node_state(node) = 2;
}

/* Turns an AnimationNode on or off: under a MSO stand-in it has that play or stop its motion; under a
   stand-in node with an Entity it sends the entity the motion, or none (message 0xF00B). */
void AnimationNodeSetState(uint32_t data, uint32_t node_handle, uint32_t node, uint32_t edi)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = node_handle;
	NodeSetOrToggleState(edi, data, &ignored, &ignored_2, &ignored_3);
	parent = Node_parent(node);
	eax = ((int32_t)parent >> 11) & 0x7Fu;
	if (eax != 3u)
	{
		if (eax == 1u)
		{
			PlayerStandInEntityNodeGetObject(parent, &eax, &ignored_2);
			if ((eax & 0x7C0000u) != 0x80000u)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if ((uint32_t)Node_state(node) != 2u)
				MEM32(g_esp) = AnimationNode_object(node);
			else
				MEM32(g_esp) = 0u;
			GameObjectSendMessage(0xF00Bu, edi, eax, g_esp, 4u, 0u, &ignored, &ignored_2, &ignored_3, &node);
		}
		g_esp = g_esp + 4u;
		return;
	}
	if (parent != GameObjectLastHandle)
		GameObjectFromHandle(parent, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 2u)
	{
		PlayerStandInMSONodePlayAnimation(Node_parent(node), edi);
		g_esp = g_esp + 4u;
		return;
	}
	GameObjectGetAttachedObject(Node_parent(node), &eax, &ignored_2);
	if (eax != edi)
	{
		g_esp = g_esp + 4u;
		return;
	}
	PlayerStandInMSONodePlayAnimation(Node_parent(node), 0u);
	g_esp = g_esp + 4u;
}

/* The AnimationNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t AnimationNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
			return 1u;
		}
		if (id != 0x2AFAu)
		{
			if (id == 0x2AFBu)
			{
				MEM32(data) = AnimationNode_object(object);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			NodeDestroySubtree(handle, &ignored, &ignored_3);
			vcObjectRelease(MEM32(saved_object + 0xD0u));
			return 1u;
		}
		AnimationNodeSetState(data, handle, object, handle);
		return 1u;
	}
	AnimationNodeInit(handle, data, object);
	return 1u;
}

/* Registers the AnimationNode type (Node 5), the levels name them by an animation: "vf-1sx fighter cine
   idle", "vf-1sx guardian hover", "male01 average 1 idle": fills its GameObjectType and stores it in its
   family. */
void AnimationNode_Register(uint32_t family)
{
	GameObjectType_version(AnimationNodeType_VA) = 0u;
	GameObjectType_flags(AnimationNodeType_VA) = 0u;
	GameObjectType_size(AnimationNodeType_VA) = 0xD4u;
	GameObjectType_startup(AnimationNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(AnimationNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(AnimationNodeType_VA) = AnimationNode_StateMachine_VA;
	GameObjectType_load(AnimationNodeType_VA) = NodeLoadVcObject_VA;
	GameObjectType_collect(AnimationNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[5] = AnimationNodeType_VA;
}

/* A HelperNode's draw: its children, then the box of the model part it stands for, in green. */
void HelperNodeDraw(uint32_t eax, uint32_t node, uint32_t ebp, uint32_t data)
{
	uint32_t entry = 0, helper_node = 0, ignored = 0, ignored_2 = 0, object = 0;

	helper_node = node;
	g_esp = g_esp - 0x18u;
	GameObjectSendMessageToChildren(eax, data, &ignored, &ignored_2);
	entry = HelperNode_entry(helper_node);
	if (entry != 0xFFFFFFFFu)
	{
		object = HelperNode_object(helper_node);
		if (object != 0u)
		{
			ObjectGetAttachPointBox(object, entry, g_esp);
			IndexedLineListDrawTransformed(g_esp, 0xFF00B400u, helper_node + 0x88u, helper_node + 0x7Cu, &ignored, &ignored_2, &ebp);
		}
	}
	g_esp = g_esp + 0x18u;
}

/* A HelperNode was moved: takes the place of the model part it stands for and puts its children on it. */
void HelperNodeFollowPart(uint32_t node)
{
	uint32_t eax = 0, edi = 0, entry = 0, esi = 0, helper_node = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;
	uint32_t t1 = 0;

	helper_node = node;
	entry = HelperNode_entry(helper_node);
	g_esp = g_esp - 0xCu;
	if (entry != 0xFFFFFFFFu)
	{
		object = HelperNode_object(helper_node);
		if (object != 0u)
		{
			SceneObjectGetAttachedTransform(object, entry, helper_node + 0x88u, helper_node + 0x7Cu, &ignored, &ignored_2);
			esi = Node_first_child(helper_node);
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
					GameObjectFromHandle(esi, &eax, &ignored_2, &ignored_3);
					edi = eax;
				}
				else
					edi = GameObjectLastObject;
				GameObjectSetPlacement(esi, g_esp, g_esp);
				esi = MEM32(edi + 0xC0u);
			} while (esi != 0u);
		}
	}
	g_esp = g_esp + 0xCu;
}

/* The HelperNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HelperNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, game_object_message = 0, handle = 0, helper_node = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			HelperNodeDraw(handle, object, ebp, data);
			return 1u;
		}
		if (id == 0x2AF9u)
		{
			HelperNodeFollowPart(object);
			return 1u;
		}
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, data, &ignored_2, &ignored_3, &ignored);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		vcObjectRelease(MEM32(saved_object + 0xD0u));
		return 1u;
	}
	NodeInitFromStart(handle, data);
	helper_node = saved_object;
	ecx = Node_flags(helper_node) | 0x80100u;
	HelperNode_object(helper_node) = 0u;
	HelperNode_entry(helper_node) = -1;
	Node_flags(helper_node) = ecx;
	return 1u;
}

/* Reads an object of the HelperNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t HelperNode_Load(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi_2, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	vcFileReadU32(ebx, edi_2 + 0xD4u);
	eax = vcObjectLoad(ebx);
	MEM32(edi_2 + 0xD0u) = eax;
	return esi_2;
}

/* The body of HelperNode_Load entered four bytes in (after its first argument load): loads the node with
   NodeLoad, reads the +0xD4 word and the vcObject at +0xD0. */
uint32_t HelperNode_LoadTail(uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, ebx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	ebx = file;
	NodeLoad(ebx, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi_2, &eax, &ignored, &ignored_2);
		edi_2 = eax;
	}
	else
		edi_2 = GameObjectLastObject;
	vcFileReadU32(ebx, edi_2 + 0xD4u);
	eax = vcObjectLoad(ebx);
	MEM32(edi_2 + 0xD0u) = eax;
	return esi_2;
}

/* Registers the HelperNode type (Node 4), the levels' "Helper - ...", 1,499 of them: fills its
   GameObjectType and stores it in its family. */
void HelperNode_Register(uint32_t family)
{
	GameObjectType_version(HelperNodeType_VA) = 0u;
	GameObjectType_flags(HelperNodeType_VA) = 0u;
	GameObjectType_size(HelperNodeType_VA) = 0xD8u;
	GameObjectType_startup(HelperNodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(HelperNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(HelperNodeType_VA) = HelperNode_StateMachine_VA;
	GameObjectType_load(HelperNodeType_VA) = HelperNode_Load_VA;
	GameObjectType_collect(HelperNodeType_VA) = Node_Collect_VA;
	GameObjectFamily_types(family)[4] = HelperNodeType_VA;
}

/* Points a HelperNode at a part of a model: object the multi-sub-object, entry which part; then tells it
   it moved. */
void HelperNodeSetPart(uint32_t node_handle, uint32_t scene_object, uint32_t entry_index)
{
	uint32_t eax = 0, ebx = 0, edi = 0, helper_node = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry_index = 0, saved_scene_object = 0;

	saved_scene_object = scene_object;
	saved_entry_index = entry_index;
	ebx = node_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		helper_node = eax;
	}
	else
		helper_node = GameObjectLastObject;
	if (helper_node != 0u)
	{
		edi = saved_scene_object;
		vcObjectAddRef(edi);
		vcObjectRelease(HelperNode_object(helper_node));
		HelperNode_object(helper_node) = edi;
		HelperNode_entry(helper_node) = saved_entry_index;
		NodeSendMoved(ebx);
	}
}

/* A HelperNode's model and, in entry, which part of it it stands for; 0 with no node. */
uint32_t HelperNodeGetPart(uint32_t node_handle, uint32_t entry_index)
{
	uint32_t eax = 0, ecx = 0, helper_node = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry_index = 0;

	saved_entry_index = entry_index;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &helper_node, &ignored, &ignored_2);
	else
		helper_node = GameObjectLastObject;
	if (helper_node == 0u)
		return helper_node;
	ecx = saved_entry_index;
	if (ecx != 0u)
		MEM32(ecx) = HelperNode_entry(helper_node);
	return HelperNode_object(helper_node);
}

/* A MSO stand-in's update: with no model yet, while on and with a source, turns itself on again; with
   one, runs its motions (MotionListUpdate) and, while playing an animation, has its HelperNodes follow
   their parts. */
uint32_t PlayerStandInMSONodeUpdate(uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, player_stand_in_mso_node = 0;

	handle = GameObjectEntry_handle(entry);
	player_stand_in_mso_node = object;
	eax = PlayerStandInMSONode_scene_object(player_stand_in_mso_node);
	if (eax == 0u)
	{
		if ((uint32_t)Node_state(player_stand_in_mso_node) == 1u)
		{
			eax = PlayerStandInMSONode_linked(player_stand_in_mso_node);
			if (eax != 0u)
				GameObjectSendSetOrToggleState(handle, 1u, &eax, &player_stand_in_mso_node);
		}
		return eax;
	}
	LinkedObjectUnload(edi, eax, &ignored, &ebp);
	eax = PlayerStandInMSONode_object(player_stand_in_mso_node);
	if (eax == 0u)
		return eax;
	esi = Node_first_child(player_stand_in_mso_node);
	if (esi == 0u)
		return eax;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored_2, &ignored_3);
			node = eax;
		}
		else
			node = GameObjectLastObject;
		if ((esi & 0x3F800u) == 0x2000u)
			eax = NodeSendMoved(esi);
		esi = Node_next_sibling(node);
	} while (esi != 0u);
	return eax;
}

/* A MSO stand-in's destroy: its subtree, its model and the armour pack weapon it holds. */
void PlayerStandInMSONodeReleaseResources(uint32_t node_handle, uint32_t node)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, weapon_2 = 0;

	NodeDestroySubtree(node_handle, &ignored, &ignored_2);
	vcObjectRelease(PlayerStandInMSONode_scene_object(node));
	weapon_2 = PlayerStandInMSONode_weapon(node);
	if (weapon_2 != 0u)
	{
		ArmourPackWeaponSetVisible(weapon_2, 0u);
		GameObjectDestroy(PlayerStandInMSONode_weapon(node), &ignored, &ignored_3, &ignored_2);
		PlayerStandInMSONode_weapon(node) = 0u;
	}
}

/* Plays an AnimationNode's motion on a MSO stand-in's model, blending in over 300 ms and turning off the
   one it played before; given 0, it lets the motion go. */
void PlayerStandInMSONodePlayAnimation(uint32_t node_handle, uint32_t linked_handle)
{
	uint32_t eax = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, motion_list_entry = 0, object = 0, player_stand_in_mso_node = 0;
	uint32_t saved_linked_handle = 0;

	saved_linked_handle = linked_handle;
	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		player_stand_in_mso_node = eax;
	}
	else
		player_stand_in_mso_node = GameObjectLastObject;
	if (player_stand_in_mso_node == 0u)
		return;
	object = PlayerStandInMSONode_object(player_stand_in_mso_node);
	edi = saved_linked_handle;
	if (object != 0u && object != edi)
	{
		PlayerStandInMSONode_object(player_stand_in_mso_node) = 0u;
		GameObjectSendSetOrToggleState(0u, 2u, &ignored_3, &player_stand_in_mso_node);
	}
	if (edi == 0u)
	{
		eax = MEM32(player_stand_in_mso_node + 0xD0u);
		if (eax == 0u)
			return;
		motion_list_entry = MotionListFindFreeSlot(eax);
		if (motion_list_entry != 0u)
		{
			MotionListEntry_flags(motion_list_entry) |= 0x50u;
			MotionListEntry_fade_out_time(motion_list_entry) = 0u;
			MotionListEntry_end_time(motion_list_entry) = vcGameTime;
		}
		MEM32(player_stand_in_mso_node + 0xD4u) = edi;
		return;
	}
	eax = MEM32(player_stand_in_mso_node + 0xD0u);
	if (eax == 0u)
	{
		eax = MEM32(player_stand_in_mso_node + 0xD0u);
		if (eax == 0u)
			return;
		motion_list_entry = MotionListFindFreeSlot(eax);
		if (motion_list_entry != 0u)
		{
			MotionListEntry_flags(motion_list_entry) |= 0x50u;
			MotionListEntry_fade_out_time(motion_list_entry) = 0u;
			MotionListEntry_end_time(motion_list_entry) = vcGameTime;
		}
		MEM32(player_stand_in_mso_node + 0xD4u) = edi;
		return;
	}
	MotionListResetState(eax);
	eax = NodeGetVcObject(edi);
	ObjectMotionStart(MEM32(player_stand_in_mso_node + 0xD0u), eax, 0u, 0x12Cu, 0x21u, 0xAu);
	MEM32(player_stand_in_mso_node + 0xD4u) = edi;
}

/* Plays on a MSO stand-in the first AnimationNode among a node's children. */
void PlayerStandInMSONodePlayFirstAnimation(uint32_t esi, uint32_t own_handle, uint32_t node)
{
	uint32_t eax = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	PlayerStandInMSONodePlayAnimation(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* Plays on a MSO stand-in the first AnimationNode among a node's children that is on. */
void PlayerStandInMSONodePlayActiveAnimation(uint32_t esi, uint32_t own_handle, uint32_t node)
{
	uint32_t eax = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	PlayerStandInMSONodePlayAnimation(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* A MSO stand-in's start: copies the template; named after a multi-sub-object, it makes that model and a
   HelperNode for each part, else it takes the default name; clears its linked objects and installs
   PlayerStandInMSONodeUpdate. */
void PlayerStandInMSONodeInitialize(uint32_t data, uint32_t node, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t handle)
{
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_3 = 0, node_start = 0, scene_object = 0, scene_object_3 = 0;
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
	node_start = data;
	eax = MEM32(ebp_2 + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = node_start;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	NodeInitFromStart(MEM32(g_esp), MEM32(g_esp + 4u));
	esi_2 = 0u;
	PlayerStandInMSONode_object(node) = 0u;
	g_esp = g_esp + 8u;
	if (MEM8(NodeStart_name_VA(node_start)) == 0u)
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
		MEM32(edx + 8u) = PlayerStandInMSONodeUpdate_VA;
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = node_start;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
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
	scene_object_3 = PlayerStandInMSONode_scene_object(node);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = scene_object_3;
	vcSceneObjectSetCollisionGroups(MEM32(g_esp), MEM32(g_esp + 4u));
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
		MEM32(edx + 8u) = PlayerStandInMSONodeUpdate_VA;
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
		GameObjectCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, &ignored_3, &ignored);
		esi_2 = eax;
		g_esp = g_esp + 0x1Cu;
		if (esi_2 != 0u)
		{
			ecx = MEM32(g_esp + 0xCu);
			scene_object = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = scene_object;
			eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 8u;
			if (eax == 0xFFFFFFFFu)
				eax = MEM32(g_esp + 0x10u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = PlayerStandInMSONode_scene_object(node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			HelperNodeSetPart(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
	MEM32(edx + 8u) = PlayerStandInMSONodeUpdate_VA;
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
}

/* A MSO stand-in's draw: its children, then its model's bounds, or with no model a figure of coloured
   boxes. */
void PlayerStandInMSONodeDrawMarker(uint32_t eax, uint32_t node, uint32_t ebp, uint32_t data)
{
	uint32_t eax_2 = 0, ebp_2 = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, player_stand_in_mso_node = 0, scene_object = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	player_stand_in_mso_node = node;
	g_esp = g_esp - 0x30u;
	GameObjectSendMessageToChildren(eax, data, &ignored, &ignored_2);
	scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node);
	if (scene_object != 0u)
	{
		vcSceneObjectGetBounds(scene_object, g_esp + 0x18u);
		IndexedLineListDrawTransformed(g_esp + 0x18u, 0xFFFF0000u, player_stand_in_mso_node + 0x88u, player_stand_in_mso_node + 0x7Cu, &ignored, &ignored_2, &ebp);
		g_esp = g_esp + 0x30u;
		return;
	}
	edi = player_stand_in_mso_node + 0x7Cu;
	ebp_2 = player_stand_in_mso_node + 0x88u;
	MEM32(g_esp + 4u) = scene_object;
	MEM32(g_esp) = 0xC0400000u;
	MEM32(g_esp + 8u) = 0xC0400000u;
	MEM32(g_esp + 0xCu) = 0x40400000u;
	MEM32(g_esp + 0x10u) = 0x40C00000u;
	MEM32(g_esp + 0x14u) = 0x40400000u;
	IndexedLineListDrawTransformed(g_esp, 0xFFFF8040u, ebp_2, edi, &ignored, &ignored_2, &ebp_2);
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
	MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) + 6.0);
	MEM32(g_esp + 4u) = 0x40C00000u;
	IndexedLineListDrawTransformed(g_esp, 0xFFFF8080u, ebp_2, edi, &ignored, &ignored_2, &ebp_2);
	stack_3C = float_to_bits((float)x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x10u) - FLOAT_AT(g_esp + 4u)) * 0.65f) + FLOAT_AT(g_esp + 4u)));
	MEM32(g_esp) = 0xBE000000u;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0x3E000000u;
	MEM32(g_esp + 0x14u) = 0x40000000u;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack_3C) - 0.75);
	f0 = x87_round(x87_float(stack_3C) + 0.25);
	stack_38 = float_to_bits((float)f0);
	MEMF(g_esp + 0x10u) = (float)x87_round(f0 - 0.75);
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, ebp_2, edi, &ignored, &ignored_2, &ebp_2);
	MEM32(g_esp) = 0xBF900000u;
	MEM32(g_esp + 4u) = stack_3C;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0xBF600000u;
	MEM32(g_esp + 0x10u) = stack_38;
	MEM32(g_esp + 0x14u) = 0x3FE00000u;
	IndexedLineListDrawTransformed(g_esp, 0xFF00FF40u, ebp_2, edi, &ignored, &ignored_2, &ebp_2);
	MEM32(g_esp + 4u) = stack_3C;
	MEM32(g_esp) = 0x3F600000u;
	MEM32(g_esp + 8u) = 0x3FC00000u;
	MEM32(g_esp + 0xCu) = 0x3F900000u;
	MEM32(g_esp + 0x10u) = stack_38;
	MEM32(g_esp + 0x14u) = 0x3FE00000u;
	IndexedLineListDrawTransformed(g_esp, 0xFF00FF40u, ebp_2, edi, &ignored, &ignored_2, &ebp_2);
	g_esp = g_esp + 0x30u;
}

/* Turns a MSO stand-in on or off. On, it clones the model of its source, points its HelperNodes at the
   parts by name, gives a veritech's armour pack its weapon and plays its animation; off, it hides the
   model and destroys the weapon. */
void PlayerStandInMSONodeApplyState(uint32_t ebx, uint32_t ebp, uint32_t node, uint32_t edi, uint32_t entry, uint32_t node_handle, uint32_t data)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked = 0, scene_object = 0, weapon = 0;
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
	NodeSetOrToggleState(MEM32(g_esp), MEM32(g_esp + 4u), &ignored, &ecx_2, &ignored_2);
	t1 = Node_state(node);
	eax = t1 - 1u;
	g_esp = g_esp + 8u;
	if (t1 == 1u)
	{
		linked = PlayerStandInMSONode_linked(node);
		if (linked != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = linked;
			NodeGetSceneObject(MEM32(g_esp), &eax, &ecx_2, &node);
			g_esp = g_esp + 4u;
			if (eax >> 16 != 0xCu)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x10u;
				return;
			}
			eax = MEM32(node + 0xD0u);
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
			MEM32(g_esp) = MEM32(node + 0xD8u);
			NodeGetSceneObject(MEM32(g_esp), &eax, &ecx_2, &node);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = x86_call(vcObjectClone_entry, 0x000DDE9Au, 0);
			MEM32(node + 0xD0u) = eax;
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
			MultiSubObjectRemoveChildren(MEM32(g_esp));
			eax = MEM32(node + 0xD0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = node + 0x7Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = node + 0x88u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			SceneObjectSetTransform(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			ecx_2 = MEM32(node + 0xD0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			x86_call(vcSceneObjectChangeFlags_entry, 0x000DDEDAu, 0);
			edx = MEM32(node + 0xD0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			vcSceneObjectSetCollisionGroups(MEM32(g_esp), MEM32(g_esp + 4u));
			ebx_2 = MEM32(node + 0xBCu);
			g_esp = g_esp + 0x24u;
			if (ebx_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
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
								eax = MEM32(node + 0xD0u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edi_2 + ebp_2;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
								g_esp = g_esp + 8u;
								if (eax != 0xFFFFFFFFu)
								{
									ecx_2 = MEM32(node + 0xD0u);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx_2;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ebx_2;
									HelperNodeSetPart(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
						GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
						edi_2 = eax;
						g_esp = g_esp + 4u;
					}
					else
						edi_2 = GameObjectLastObject;
				} while (edi_2 != 0u);
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(node + 0xD8u);
			PlayerStandInEntityNodeGetObject(MEM32(g_esp), &eax, &ignored_3);
			g_esp = g_esp + 4u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(node + 0xD8u);
				PlayerStandInEntityNodeGetObject(MEM32(g_esp), &eax, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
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
				if (MEM32(node + 0xD4u) != 0u)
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
				PlayerStandInMSONodePlayFirstAnimation(node, MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp + 8u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x10u;
				return;
			}
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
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
					edx = MEM32(node + 0xD0u);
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
					eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
					MEM32(node + 0x100u) = eax;
					g_esp = g_esp + 0x18u;
				}
				else if (eax == 1u)
				{
					ecx_2 = MEM32(node + 0xD0u);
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
					eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
					MEM32(node + 0x100u) = eax;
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
			eax = MEM32(node + 0xD0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			SkinTextApplyToObject(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(node + 0xD8u);
			PlayerStandInEntityNodeGetObject(MEM32(g_esp), &eax, &ignored_3);
			g_esp = g_esp + 0x10u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(node + 0xD8u);
				PlayerStandInEntityNodeGetObject(MEM32(g_esp), &eax, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 8u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_3, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x2E0u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			vcShadowSetVisible(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 8u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			if (MEM32(node + 0xD4u) == 0u)
			{
				ecx_2 = MEM32(g_esp + 0xCu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = node;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx_2;
				PlayerStandInMSONodePlayFirstAnimation(node, MEM32(g_esp), MEM32(g_esp + 4u));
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
	scene_object = PlayerStandInMSONode_scene_object(node);
	if (scene_object == 0u)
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
	MEM32(g_esp) = scene_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DDE1Eu, 0);
	weapon = PlayerStandInMSONode_weapon(node);
	g_esp = g_esp + 0xCu;
	if (weapon == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = weapon;
	ArmourPackWeaponSetVisible(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = PlayerStandInMSONode_weapon(node);
	GameObjectDestroy(MEM32(g_esp), &ignored, &ignored_3, &ignored_2);
	PlayerStandInMSONode_weapon(node) = 0u;
	g_esp = g_esp + 0xCu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
}

/* The PlayerStandInMSONode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInMSONode_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, node = 0, player_stand_in_mso_node = 0, scene_object = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			PlayerStandInMSONodeDrawMarker(handle, object, ebp, data);
			return 1u;
		}
		if (id == 0x2AF9u)
		{
			player_stand_in_mso_node = object;
			scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node);
			if (scene_object == 0u)
				return 1u;
			SceneObjectSetTransform(scene_object, player_stand_in_mso_node + 0x88u, player_stand_in_mso_node + 0x7Cu);
			return 1u;
		}
		if (id != 0x2AFAu)
		{
			if (id == 0x2AFBu || id == 0xF006u)
			{
				MEM32(data) = PlayerStandInMSONode_scene_object(object);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			PlayerStandInMSONodeReleaseResources(handle, object);
			return 1u;
		}
		entry = game_object_entry;
		PlayerStandInMSONodeApplyState(ebx, ebp, saved_object, edi, entry, handle, data);
		return 1u;
	}
	node = object;
	handle_2 = handle;
	PlayerStandInMSONodeInitialize(data, node, ebp, game_object_entry, edi, game_object_entry, handle_2);
	return 1u;
}

/* Reads an object of the PlayerStandInMSONode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PlayerStandInMSONode_Load(uint32_t ebx, uint32_t ebp, uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t zero = 0;
	uint8_t ecx_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebx = 0;
	uint32_t t1 = 0;

	esi = version;
	edi = file;
	g_esp = g_esp - 8u;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	ebx_2 = eax;
	saved_ebx = ebx_2;
	if (ebx_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return eax;
	}
	if (ebx_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx_2, &eax, &ignored, &ignored_2);
		ebp_2 = eax;
	}
	else
		ebp_2 = GameObjectLastObject;
	GameObjectLoad(edi, &eax, &ignored_2);
	MEM32(ebp_2 + 0xD4u) = eax;
	eax = vcObjectLoad(edi);
	MEM32(ebp_2 + 0xD0u) = eax;
	if ((int32_t)esi >= 1)
	{
		zero = esi - 1u == 0u;
		ebx_2 = (zero == 0u) * 2u + 7u;
		GameObjectLoad(edi, &eax, &ignored_2);
		MEM32(ebp_2 + 0xD8u) = eax;
		if ((int32_t)esi < 3 && (int32_t)ebx_2 > 0)
		{
			esi = ebp_2 + 0xDCu;
			do
			{
				GameObjectLoad(edi, &eax, &ignored_2);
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
		vcSceneObjectChangeFlags(eax, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(MEM32(ebp_2 + 0xD0u), 8u);
	}
	if (MEM32(ebp_2 + 0xD0u) == 0u)
	{
		eax = MEM32(ebp_2 + 0xD4u);
		if (eax == 0u)
		{
			PlayerStandInMSONodePlayActiveAnimation(esi, ebx_2, ebp_2);
			g_esp = g_esp + 8u;
			return ebx_2;
		}
		PlayerStandInMSONodePlayAnimation(ebx_2, eax);
		g_esp = g_esp + 8u;
		return ebx_2;
	}
	ebx_2 = MEM32(ebp_2 + 0xBCu);
	if (ebx_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx_2, &eax, &ignored, &ignored_2);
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
			PlayerStandInMSONodePlayActiveAnimation(esi, ebx_2, ebp_2);
			g_esp = g_esp + 8u;
			return ebx_2;
		}
		PlayerStandInMSONodePlayAnimation(ebx_2, eax);
		g_esp = g_esp + 8u;
		return ebx_2;
	}
	do
	{
		if ((ebx_2 & 0x3F800u) == 0x2000u)
		{
			eax = HelperNodeGetPart(ebx_2, g_esp);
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
				edi = eax - edi;
				eax = x86_call(crt_strstr, 0x000DE3C2u, 2, esi, edx);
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
						eax = ObjectFindEmbeddedChildIndex(MEM32(ebp_2 + 0xD0u), edi + esi);
						if (eax == 0xFFFFFFFFu)
							eax = MEM32(g_esp);
						HelperNodeSetPart(ebx_2, MEM32(g_esp + 4u), eax);
					}
				}
			}
		}
		ebx_2 = MEM32(esi + 0xC0u);
		if (ebx_2 != GameObjectLastHandle)
		{
			GameObjectFromHandle(ebx_2, &eax, &ignored, &ignored_2);
			esi = eax;
		}
		else
			esi = GameObjectLastObject;
	} while (esi != 0u);
	ebx_2 = saved_ebx;
	eax = MEM32(ebp_2 + 0xD4u);
	if (eax == 0u)
	{
		PlayerStandInMSONodePlayActiveAnimation(esi, ebx_2, ebp_2);
		g_esp = g_esp + 8u;
		return ebx_2;
	}
	PlayerStandInMSONodePlayAnimation(ebx_2, eax);
	g_esp = g_esp + 8u;
	return ebx_2;
}

/* Registers the PlayerStandInMSONode type (Node 3), named "Player Stand-in MSO": fills its
   GameObjectType and stores it in its family. */
void PlayerStandInMSONode_Register(uint32_t family)
{
	GameObjectType_size(PlayerStandInMSONodeType_VA) = 0x104u;
	GameObjectType_startup(PlayerStandInMSONodeType_VA) = DoNothing_VA;
	GameObjectType_shutdown(PlayerStandInMSONodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(PlayerStandInMSONodeType_VA) = PlayerStandInMSONode_StateMachine_VA;
	GameObjectType_load(PlayerStandInMSONodeType_VA) = PlayerStandInMSONode_Load_VA;
	GameObjectType_collect(PlayerStandInMSONodeType_VA) = Node_Collect_VA;
	GameObjectType_version(PlayerStandInMSONodeType_VA) = 4u;
	GameObjectType_flags(PlayerStandInMSONodeType_VA) = 0u;
	GameObjectFamily_types(family)[3] = PlayerStandInMSONodeType_VA;
}

/* Draws a folder node in the editor: what is under it, and its name after a dot, on a small box at its
   place on screen. */
void FolderNodeDrawLabel(uint32_t eax, uint32_t data, uint32_t ebp, uint32_t edi)
{
	uint8_t ecx_2 = 0;
	uint32_t eax_2 = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	double f0 = 0;

	esi = data;
	g_esp = g_esp - 0xCu;
	GameObjectSendMessageToChildren(eax, esi, &ignored, &ignored_2);
	CameraProjectToScreen(MEM32(esi), edi + 0x7Cu, g_esp + 4u, g_esp, &ignored, &ebp);
	ecx = MEM32(g_esp) - 8u;
	MEM32(g_esp + 4u) = MEM32(g_esp + 4u) - 4u;
	MEM32(g_esp) = ecx;
	eax_2 = x86_call(vcFormat_entry, 0x000DE515u, 2, FolderNodeLabelFormat_VA, edi);
	esi = eax_2;
	vcTextSetFont(NodeLabelFont);
	x86_call(vcTextSetSize_entry, 0x000DE52Cu, 1, 0x41100000u);
	x87_pop();
	x86_call(vcTextSetScale_entry, 0x000DE538u, 1, 0x3F800000u);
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
	QuadDrawClipped(FolderNodeLabelBox_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), float_to_bits((float)(double)(int32_t)MEM32(g_esp)), &ignored, &ignored_2, &ignored_3);
	vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 1.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 1.0)), 0xFF373737u, esi);
	vcTextDraw(float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), float_to_bits((float)(double)(int32_t)MEM32(g_esp)), 0xFFFFFFFFu, esi);
	g_esp = g_esp + 0xCu;
}

/* The FolderNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FolderNode_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, ecx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2AF8u)
		{
			FolderNodeDrawLabel(handle, data, ebp, object);
			return 1u;
		}
		if (id == 0x2AFAu)
		{
			NodeSetOrToggleState(handle, data, &ignored_2, &ignored_3, &ignored);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		return 1u;
	}
	NodeInitFromStart(handle, data);
	eax = saved_object;
	ecx = MEM32(eax + 0x40u) | 0x20010u;
	MEM32(eax + 0xD0u) = 0u;
	MEM32(eax + 0x40u) = ecx;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an object of the FolderNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t FolderNode_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t file, uint32_t type)
{
	uint32_t eax = 0, edi = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	edi = file;
	NodeLoad(edi, type, &eax, &ebx, &ebp, &esi, &edi);
	esi_2 = eax;
	if (esi_2 == 0u)
		return eax;
	if (esi_2 == GameObjectLastHandle)
	{
		vcFileReadU32(edi, GameObjectLastObject + 0xD0u);
		return esi_2;
	}
	GameObjectFromHandle(esi_2, &eax, &ignored_2, &ignored);
	vcFileReadU32(edi, eax + 0xD0u);
	return esi_2;
}

/* The FolderNode type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FolderNode_Startup(void)
{
	UiElementInit(FolderNodeLabelBox_VA, 0u, 0x41200000u, 0x41300000u);
	return UiElementSetColor(FolderNodeLabelBox_VA, 0x80282850u);
}

/* Registers the FolderNode type (Node 0), the levels' folders: "entities", "terrain and environment",
   "global lights", "camera shot" (tools/level_names.py): fills its GameObjectType and stores it in its
   family. */
void FolderNode_Register(uint32_t family)
{
	GameObjectType_version(FolderNodeType_VA) = 0u;
	GameObjectType_flags(FolderNodeType_VA) = 0u;
	GameObjectType_size(FolderNodeType_VA) = 0xD4u;
	GameObjectType_startup(FolderNodeType_VA) = FolderNode_Startup_VA;
	GameObjectType_shutdown(FolderNodeType_VA) = DoNothing_VA;
	GameObjectType_state_machine(FolderNodeType_VA) = FolderNode_StateMachine_VA;
	GameObjectType_load(FolderNodeType_VA) = FolderNode_Load_VA;
	GameObjectType_collect(FolderNodeType_VA) = Node_Collect_VA;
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

void CinemaNodesDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	CinemaNodesDraw(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void CinemaNodeAnyAutoStart_entry(void)
{
	g_eax = CinemaNodeAnyAutoStart();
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	LevelTerrainDraw(ARG32(0), ARG32(1), ARG32(2), &eax_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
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

void LinkNodeStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNodeStep(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkNodeUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNodeUpdate(g_eax, ARG32(0), ARG32(1));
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

void LinkNodeRestart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LinkNodeRestart(ARG32(0));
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

void SplineNodeAdvance_entry(void)
{
	g_eax = SplineNodeAdvance(ARG32(1));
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

void SplineNodeGetMotion_entry(void)
{
	g_eax = SplineNodeGetMotion(ARG32(0));
	g_esp += 4u;
}

void SplineNodeRestart_entry(void)
{
	SplineNodeRestart(ARG32(0));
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

void SplineNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeDraw(g_eax, g_ebx, g_ebp, ARG32(1));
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

void LinkNodeMoveAlongSpline_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNodeMoveAlongSpline(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNodeAdvance_entry(void)
{
	g_eax = PathNodeAdvance(g_eax, ARG32(1));
	g_esp += 4u;
}

void NodeGetOwnPart_entry(void)
{
	g_eax = NodeGetOwnPart(ARG32(0));
	g_esp += 4u;
}

void PathNodeRestart_entry(void)
{
	PathNodeRestart(ARG32(0));
	g_esp += 4u;
}

void PathNodeNamePoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = PathNodeNamePoint(g_edx, ARG32(0), ARG32(1));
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

void PathNodeCreatePointNode_entry(void)
{
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PathNodeCreatePointNode(ARG32(0), ARG32(1), ARG32(2), &edx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PathNodeCreatePointNodes_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	PathNodeCreatePointNodes(g_ebp, &eax_out, &ebx_out, &edi_out);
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

void PathNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNodeDraw(g_eax, g_esi, ARG32(1));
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

void LinkNodeMoveAlongPath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkNodeMoveAlongPath(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeFindNthPlayer_entry(void)
{
	g_eax = PlayerStandInEntityNodeFindNthPlayer(ARG32(0));
	g_esp += 4u;
}

void PlayerStandInEntityNodeCreateItem_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNodeCreateItem(g_eax, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeCopy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeCopy(g_ebx, g_esi, ARG32(1), ARG32(2));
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

void PlayerStandInEntityNodeCreateAI_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeCreateAI(g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeReadSource_entry(void)
{
	PlayerStandInEntityNodeReadSource(g_edi);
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

void PlayerStandInEntityNodeSetState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeSetState(g_esi, ARG32(1), ARG32(2));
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

void WaterNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeInitialize(g_eax, g_ebx, g_ebp, g_edi);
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

void PathGraphNodeIsDeadEnd_entry(void)
{
	g_eax = PathGraphNodeIsDeadEnd(ARG32(0));
	g_esp += 4u;
}

void PathGraphNodeDistance_entry(void)
{
	x87_push(PathGraphNodeDistance(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void PathGraphComputeDistances_entry(void)
{
	PathGraphComputeDistances(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeCompare_entry(void)
{
	g_eax = NodeCompare(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathRouteAddNode_entry(void)
{
	g_eax = PathRouteAddNode(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathGraphNodeGetPosition_entry(void)
{
	g_eax = PathGraphNodeGetPosition(ARG32(0), ARG32(1));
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

void PathGraphNodeAddNeighbour_entry(void)
{
	PathGraphNodeAddNeighbour(ARG32(0), ARG32(1));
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
	LightNodeUpdateQuadtree(g_ebx, g_ebp, g_esi);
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

void ModelNodeSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNodeSetVisible(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNodeSetCollidable_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNodeSetCollidable(ARG32(0), ARG32(1));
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

void CiviliansNodeSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeSetVisible(ARG32(0), ARG32(1));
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

void CiviliansNodeCreateLanePoint_entry(void)
{
	uint32_t ebx_kept = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	CiviliansNodeCreateLanePoint(g_eax, g_ebx, ARG32(0), &ebp_out, &esi_out, &edi_out);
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

void OutlineNodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OutlineNodeInit(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OutlineNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OutlineNodeDraw(g_ebx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OutlineNodeSaveTransform_entry(void)
{
	OutlineNodeSaveTransform(g_eax);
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
	g_eax = CollisionVolumeNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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

void BoxVolumeNodeSetBounds_entry(void)
{
	BoxVolumeNodeSetBounds(ARG32(0));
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
	SceneObjectNodeDrawBounds(g_eax, g_edx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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

void AnimationNodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AnimationNodeInit(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AnimationNodeSetState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AnimationNodeSetState(g_eax, g_ecx, g_esi, g_edi);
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

void HelperNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HelperNodeDraw(g_eax, g_edx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNodeFollowPart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HelperNodeFollowPart(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HelperNode_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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

void HelperNodeSetPart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HelperNodeSetPart(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNodeGetPart_entry(void)
{
	g_eax = HelperNodeGetPart(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerStandInMSONodeUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONodeUpdate(g_ebp, g_edi, ARG32(0), ARG32(1));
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

void PlayerStandInMSONodePlayAnimation_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodePlayAnimation(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodePlayFirstAnimation_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodePlayFirstAnimation(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodePlayActiveAnimation_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodePlayActiveAnimation(g_esi, ARG32(0), ARG32(1));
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
	PlayerStandInMSONodeDrawMarker(g_eax, g_edx, g_ebp, g_esi);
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
