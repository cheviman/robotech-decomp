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
void CinemaNodeDestroy(uint32_t handle, uint32_t edx, uint32_t node)
{
	uint32_t event = 0, events = 0, ignored = 0, ignored_2 = 0, item = 0;
	uint32_t node_2 = 0;

	node_2 = node;
	NodeDestroySubtree(handle, &ignored, &edx);
	events = node_2 + 0xD0u;
	ListGetFirst(events, &item, &ignored_2);
	event = item;
	if (event == 0u)
	{
		ListClear(edx, events);
		CinemaPlaying = 0u;
		return;
	}
	do
	{
		if (MEM32(event) == 2u)
		{
			g_edx = edx;
			x86_call(crt_free, 0x00016BAFu, 1, MEM32(event + 0x10u));
			edx = g_edx;
		}
		g_edx = edx;
		x86_call(crt_free, 0x00016BB8u, 1, event);
		edx = g_edx;
		edx = ListRemoveCurrent(edx, events);
		ListGetFirst(events, &item, &ignored_2);
		event = item;
	} while (event != 0u);
	ListClear(edx, events);
	CinemaPlaying = 0u;
}

typedef volatile struct
{
	uint8_t gap_0[3];
	uint8_t at_3;
	uint32_t at_4;
	uint32_t flags_ptr;    /* into CinemaEvent, at 0x4 */
	uint32_t event_index;
	uint32_t at_10;
	uint32_t cinema_handle;
	uint32_t element_ptr;    /* into CinemaEvent, at 0x10 */
} CinemaNode_Load_Locals;

/* Reads an object of the CinemaNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CinemaNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	CinemaNode_Load_Locals *local = NULL;
	uint32_t action_handle = 0, allocation = 0, cinema = 0, cinema_handle = 0, cinema_node = 0, color_ptr = 0, count = 0, edx = 0, element_ptr = 0, event = 0, event_count = 0, event_index = 0, event_kind = 0, fade_a_ptr = 0, file_2 = 0, flags_ptr = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, string = 0, string_table = 0, text = 0, version_2 = 0;
	uint32_t number = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (CinemaNode_Load_Locals *)XBOX_PTR(frame);
	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	cinema_handle = node_handle;
	local->cinema_handle = cinema_handle;
	if (cinema_handle == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return node_handle;
	}
	if (cinema_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(cinema_handle, &object, &ignored, &ignored_2);
		local->at_4 = object;
		cinema_node = object;
	}
	else
		cinema_node = GameObjectLastObject;
	vcFileReadU32(file_2, cinema_node + 0xE0u);
	vcFileReadU32(file_2, cinema_node + 0xE4u);
	vcFileReadU32(file_2, cinema_node + 0xE8u);
	vcFileReadU32(file_2, cinema_node + 0xECu);
	vcFileReadU32(file_2, cinema_node + 0xF4u);
	vcFileReadU32(file_2, frame + 0x10u);
	edx = g_edx;
	event_count = local->at_10;
	local->event_index = 0u;
	if ((int32_t)event_count <= 0)
	{
		g_esp = g_esp + 0x1Cu;
		return cinema_handle;
	}
	for (;;)
	{
		g_edx = edx;
		x86_call(crt_malloc, 0x00016CB7u, 1, 0x3Cu);
		allocation = g_eax;
		edx = g_edx;
		event = allocation;
		ListAppend(edx, cinema_node + 0xD0u, event);
		vcFileReadU32(file_2, event);
		flags_ptr = event + 4u;
		local->flags_ptr = flags_ptr;
		if ((int32_t)version_2 < 4)
			MEM32(flags_ptr) = 0u;
		else
			vcFileReadU32(file_2, flags_ptr);
		element_ptr = event + 0x10u;
		local->element_ptr = element_ptr;
		vcFileReadU32(file_2, element_ptr);
		fade_a_ptr = event + 0x14u;
		vcFileReadU32(file_2, fade_a_ptr);
		vcFileReadU32(file_2, event + 0x18u);
		vcFileReadU32(file_2, event + 0x1Cu);
		vcFileReadU32(file_2, event + 0x20u);
		vcFileReadU32(file_2, event + 0x24u);
		CinemaEvent_active(event) = 0;
		GameObjectLoad(file_2, &object, &edx);
		CinemaEvent_object(event) = object;
		if ((int32_t)version_2 <= 1)
			CinemaEvent_action_handle(event) = 0u;
		else
		{
			GameObjectLoad(file_2, &action_handle, &edx);
			CinemaEvent_action_handle(event) = action_handle;
		}
		handle_2 = local->cinema_handle;
		if (handle_2 != GameObjectLastHandle)
			GameObjectFromHandle(handle_2, &cinema, &ignored, &edx);
		else
			cinema = GameObjectLastObject;
		event_kind = CinemaEvent_kind(event);
		local->at_4 = cinema;
		if (event_kind != 2u)
		{
			if (event_kind == 3u && (int32_t)version_2 < 5)
				MEM32(fade_a_ptr) = 0u;
		}
		else
		{
			g_edx = edx;
			x86_call(crt_malloc, 0x00016D90u, 1, 0x120u);
			allocation = g_eax;
			edx = g_edx;
			text = allocation;
			if (text != 0u)
			{
				MEM8(text) = 0u;
				if ((int32_t)version_2 > 2)
				{
					number = MEM32(fade_a_ptr);
					local->at_3 = 0u;
					string_table = StringTableGet();
					vcStringManagerGetText(string_table, number, &string, &ignored, &ignored_2);
					if (string == 0u)
						string = frame + 3u;
					x86_call(crt_strncpy, 0x00016DDEu, 3, text, string, 0xFEu);
				}
				else
					vcFileReadBytes(file_2, text, 0xFFu);
				vcFileReadRect(file_2, text + 0x100u);
				vcFileReadU32(file_2, text + 0x110u);
				vcFileReadU32(file_2, text + 0x114u);
				vcFileReadU32(file_2, text + 0x118u);
				color_ptr = text + 0x11Cu;
				vcFileReadU32(file_2, color_ptr);
				edx = g_edx;
				if ((int32_t)version_2 <= 3)
					MEM32(color_ptr) = 0xFFFFFFFFu;
				MEM32(local->element_ptr) = text;
				flags_ptr = local->flags_ptr;
				MEM32(flags_ptr) = MEM32(flags_ptr) | 1u;
			}
		}
		count = local->at_10;
		event_index = local->event_index + 1u;
		local->event_index = event_index;
		if ((int32_t)count <= (int32_t)event_index)
			break;
		cinema_node = local->at_4;
	}
	cinema_handle = local->cinema_handle;
	g_esp = g_esp + 0x1Cu;
	return cinema_handle;
}

/* Collects what an object of the CinemaNode type refers to that has to be saved (GameObjectCollect). */
uint32_t CinemaNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t cinema_node_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	cinema_node_handle = node_handle;
	if (cinema_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(cinema_node_handle, &ignored, &ignored_2, &ignored_3);
	return Node_Collect(cinema_node_handle, changed);
}

/* Starts a cinema: sets end_time to the latest of its events', clears the done of the actions its events
   run, time to 0 and playing to 1, makes it CinemaPlaying, stops the pads' rumble and vibration, and
   takes the first player's camera out of view modes 3 to 5. */
void CinemaNodeBegin(uint32_t cinema_handle)
{
	uint32_t cinema_node = 0, cinema_node_2 = 0, cinema_node_handle = 0, ebp = 0, end_time = 0, events = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, player = 0, player_handle = 0, view = 0, view_mode = 0;

	cinema_node_handle = cinema_handle;
	if (cinema_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(cinema_node_handle, &cinema_node, &ignored, &ignored_2);
		cinema_node_2 = cinema_node;
	}
	else
		cinema_node_2 = GameObjectLastObject;
	events = cinema_node_2 + 0xD0u;
	ebp = 0u;
	CinemaNode_end_time(cinema_node_2) = 0;
	ListGetFirst(events, &item, &ignored);
	if (item != 0u)
	{
		do
		{
			end_time = MEM32(item + 0x24u);
			if (CinemaNode_end_time(cinema_node_2) < (int32_t)end_time)
				CinemaNode_end_time(cinema_node_2) = end_time;
			if (MEM32(item) == 4u)
				GameObjectResetFlagWord(MEM32(item + 0xCu));
			ListGetNext(events, &item, &ignored);
		} while (item != ebp);
	}
	CinemaNode_time(cinema_node_2) = ebp;
	CinemaNode_previous_time(cinema_node_2) = ebp;
	MEM32(cinema_node_2 + 0xF0u) = ebp;
	CinemaNode_playing(cinema_node_2) = 1u;
	CinemaPlaying = cinema_node_handle;
	vcPadRumbleStopAll(&ignored_3, &ignored_2);
	vcPadSetVibrationEnabled(ebp, &ignored_3, &ignored, &ignored_2);
	player_handle = Players(0);
	if (player_handle == ebp)
		return;
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_handle = Players(0);
	}
	else
		player = GameObjectLastObject;
	if (player == ebp)
		return;
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &view, &ignored, &ignored_2);
	else
		view = GameObjectLastObject;
	view += 0x50u;
	if (view != ebp)
	{
		view_mode = PlayerView_mode(view);
		if (view_mode == 3u || view_mode == 5u || view_mode == 4u)
			PlayerCameraSetMode(view, ebp);
	}
}

/* Ends a cinema that is playing: turns off the node of each event, puts the splines, paths and links
   among them back to their start, clears the actions' done and the events' active, and playing, time and
   CinemaPlaying; the pads vibrate again. */
uint32_t CinemaNodeEnd(uint32_t cinema_handle)
{
	uint32_t cinema_node = 0, cinema_node_handle = 0, ebp = 0, event = 0, events = 0, flags = 0, ignored = 0, ignored_2 = 0, item = 0, kind = 0, result = 0, target = 0, target_handle = 0, target_type = 0, vibration = 0;

	cinema_node_handle = cinema_handle;
	if (cinema_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(cinema_node_handle, &cinema_node, &ignored, &ignored_2);
	else
		cinema_node = GameObjectLastObject;
	ebp = 0u;
	if (CinemaNode_playing(cinema_node) == 0u)
		return cinema_node;
	events = cinema_node + 0xD0u;
	flags = CinemaNode_flags(cinema_node) & ~2u;
	CinemaNode_time(cinema_node) = ebp;
	CinemaNode_playing(cinema_node) = ebp;
	CinemaNode_flags(cinema_node) = flags;
	ListGetFirst(events, &item, &ignored);
	event = item;
	if (event == ebp)
	{
		vibration = VibrationOn;
		CinemaPlaying = ebp;
		vcPadSetVibrationEnabled(vibration, &result, &ignored, &ignored_2);
		return result;
	}
	do
	{
		kind = MEM32(event);
		if (kind != 1u)
		{
			if (kind == 4u)
				GameObjectResetFlagWord(MEM32(event + 0xCu));
		}
		else
		{
			target_handle = MEM32(event + 8u);
			if (target_handle != ebp)
			{
				if (target_handle != GameObjectLastHandle)
					GameObjectFromHandle(target_handle, &target, &ignored, &ignored_2);
				else
					target = GameObjectLastObject;
				if (MEM32(target + 0xC8u) != 2u)
					GameObjectSendSetOrToggleState(target_handle, 2u);
				target_type = ((int32_t)target_handle >> 11) & 0x7Fu;
				if (target_type != 0xEu)
				{
					if (target_type != 9u)
					{
						if (target_type == 0x12u)
							LinkNodeRestart(target_handle);
					}
					else
						SplineNodeRestart(target_handle);
				}
				else
					PathNodeRestart(target_handle);
			}
		}
		MEM32(event + 0x28u) = ebp;
		ListGetNext(events, &item, &ignored);
		event = item;
	} while (event != ebp);
	vibration = VibrationOn;
	CinemaPlaying = ebp;
	vcPadSetVibrationEnabled(vibration, &result, &ignored, &ignored_2);
	return result;
}

/* Hands back a cinema's events (CinemaNode.events); the skip and the main loop read time and end_time
   from just after it. */
uint32_t CinemaNodeEventListFromHandle(uint32_t node_handle)
{
	uint32_t cinema_node_handle = 0, events = 0, ignored = 0, ignored_2 = 0;

	cinema_node_handle = node_handle;
	if (cinema_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(cinema_node_handle, &events, &ignored, &ignored_2);
		events += 0xD0u;
		return events;
	}
	return GameObjectLastObject + 0xD0u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
	uint8_t gap_8[4];
	uint32_t at_C;
} CinemaNodesDraw_Locals;

/* Draws what the cinemas playing have on screen: for each active event, a text event's words in a strip
   60 pixels high at the bottom of the screen, and a fade or letterbox event's screen element. */
void CinemaNodesDraw(uint32_t *p_eax, uint32_t *p_ecx)
{
	CinemaNodesDraw_Locals *local = NULL;
	uint32_t cinema_family = 0, events = 0, family_count = 0, frame = 0, game_object_family = 0, i = 0, ignored = 0, ignored_2 = 0, kind = 0, text = 0;
	uint32_t family_count_2 = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (CinemaNodesDraw_Locals *)XBOX_PTR(frame);
	game_object_family = GameObjectFamilies(11);
	cinema_family = GameObjectFamily_types(game_object_family)[17];
	family_count = GameObjectType_entries_made(cinema_family);
	i = 0u;
	family_count_2 = family_count;
	if ((int32_t)family_count <= 0)
	{
		g_esp = g_esp + 0x10u;
		*p_eax = game_object_family;
		return;
	}
	do
	{
		game_object_family = MEM32((GameObjectType_size(cinema_family) + 0x1Cu) * i + GameObjectType_entries(cinema_family));
		if ((int32_t)(game_object_family & 0x7F800000u) > 0)
		{
			if (game_object_family != GameObjectLastHandle)
				GameObjectFromHandle(game_object_family, &game_object_family, &ignored, &ignored_2);
			else
				game_object_family = GameObjectLastObject;
			*p_ecx = MEM32(game_object_family + 0xECu);
			if (*p_ecx != 0u)
			{
				events = game_object_family + 0xD0u;
				ListGetFirst(events, &game_object_family, p_ecx);
				if (game_object_family != 0u)
				{
					do
					{
						if (MEM32(game_object_family + 0x28u) == 1u)
						{
							kind = MEM32(game_object_family);
							if (kind != 2u)
							{
								if (kind == 3u || kind == 5u)
									ScreenElementSendDraw(MEM32(game_object_family + 0x10u), 0u);
							}
							else
							{
								text = MEM32(game_object_family + 0x10u);
								vcRectCopy(frame, vcScreenRect_VA);
								local->at_4 = local->at_C - 0x3Cu;
								ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)MEM32(text + 0x118u)));
								vcTextDrawInRect(frame, MEM32(text + 0x11Cu), text, 3u, 0u);
								ignored64 = vcTextSetSize(0xBF800000u);
							}
						}
						ListGetNext(events, &game_object_family, p_ecx);
					} while (game_object_family != 0u);
					family_count = family_count_2;
				}
			}
		}
		i++;
	} while ((int32_t)i < (int32_t)family_count);
	g_esp = g_esp + 0x10u;
	*p_eax = game_object_family;
}

/* Whether any CinemaNode is waiting to begin on its first update (flags bit 1), as an opening cinema
   does. */
uint32_t CinemaNodeAnyAutoStart(void)
{
	uint32_t cinema = 0, cinema_family = 0, cinema_handle = 0, family_count = 0, i = 0, ignored = 0, ignored_2 = 0;

	cinema_family = GameObjectFamily_types(GameObjectFamilies(11))[17];
	family_count = GameObjectType_entries_made(cinema_family);
	i = 0u;
	if ((int32_t)family_count <= 0)
		return 0u;
	for (;;)
	{
		cinema_handle = MEM32((GameObjectType_size(cinema_family) + 0x1Cu) * i + GameObjectType_entries(cinema_family));
		if ((int32_t)(cinema_handle & 0x7F800000u) > 0)
		{
			if (cinema_handle != GameObjectLastHandle)
				GameObjectFromHandle(cinema_handle, &cinema, &ignored, &ignored_2);
			else
				cinema = GameObjectLastObject;
			if ((int8_t)(MEM8(cinema + 0xF4u) & 1u) > 0)
				break;
		}
		i++;
		if ((int32_t)family_count <= (int32_t)i)
			return 0u;
	}
	return 1u;
}

/* A CinemaNode's update: begins it if its flags ask; while playing, time goes on 33 a frame and each
   event whose window it enters or leaves turns its node on or off, makes or destroys a ScreenFadeElement
   or LetterboxElement, or sends its action 9000 once. Past end_time it ends (CinemaNodeEnd). */
uint32_t CinemaNodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t active = 0, cinema_node = 0, element = 0, end_time = 0, event = 0, events = 0, first_time = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, kind = 0, last_time = 0, new_time = 0, result = 0, start_time = 0, target_handle = 0, time = 0, was_active = 0;
	uint32_t handle_3 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	cinema_node = object;
	handle = GameObjectEntry_handle(entry);
	handle_3 = handle;
	if (EditorModeOn == 0u && (((uint8_t)CinemaNode_flags(cinema_node)) & 1u) != 0u)
	{
		CinemaNodeRunning = 1u;
		CinemaNodeBegin(handle);
		CinemaNode_flags(cinema_node) &= ~1u;
	}
	result = CinemaNode_playing(cinema_node);
	new_time = CinemaNode_time(cinema_node);
	CinemaNode_previous_time(cinema_node) = new_time;
	if (result == 0u)
	{
		g_esp = g_esp + 0x38u;
		return result;
	}
	new_time += 0x21u;
	CinemaNode_time(cinema_node) = new_time;
	if (result == 0u)
	{
		g_esp = g_esp + 0x38u;
		return result;
	}
	if (CinemaNode_end_time(cinema_node) < (int32_t)new_time)
	{
		if (result == 0u)
		{
			g_esp = g_esp + 0x38u;
			return result;
		}
		result = CinemaNodeEnd(handle);
		CinemaNodeRunning = 0u;
		g_esp = g_esp + 0x38u;
		return result;
	}
	events = cinema_node + 0xD0u;
	ListGetFirst(events, &result, &ignored);
	event = result;
	if (event == 0u)
	{
		g_esp = g_esp + 0x38u;
		return result;
	}
	do
	{
		time = CinemaNode_time(cinema_node);
		was_active = CinemaEvent_active(event);
		active = was_active;
		if ((int32_t)time < CinemaEvent_start_time(event) || CinemaEvent_end_time(event) < (int32_t)time)
		{
			if (was_active == 1u)
				active = 0u;
		}
		else if (was_active == 0u)
			active = 1u;
		if (active != was_active || (active != 0u && (((uint8_t)CinemaEvent_flags(event)) & 1u) != 0u))
		{
			kind = CinemaEvent_kind(event);
			if (kind != 1u)
			{
				if (kind != 3u)
				{
					if (kind != 5u)
					{
						if (kind == 4u && was_active == 0u)
						{
							CinemaEvent_active(event) = 1;
							if (EditorModeOn == 0u)
								GameObjectSendMessage(0x2328u, handle_3, CinemaEvent_action_handle(event), 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
						}
					}
					else if (active != was_active)
					{
						if (active != 1u)
						{
							element = CinemaEvent_element(event);
							if (element != 0u)
								GameObjectDestroy(element, &ignored_2, &ignored, &ignored_3);
							CinemaEvent_element(event) = 0u;
						}
						else
						{
							x86_rep_stos32(frame + 0x1Cu, 0u, 7u);
							vcRectCopy(frame + 0x1Cu, vcScreenRect_VA);
							GameObjectCreate(0xCu, 0x15u, frame + 0x1Cu, 0x1Cu, &element, &ignored, &ignored_3);
							CinemaEvent_element(event) = element;
						}
					}
				}
				else if (active != was_active)
				{
					if (active != 1u)
					{
						element = CinemaEvent_element(event);
						if (element != 0u)
							GameObjectDestroy(element, &ignored_2, &ignored, &ignored_3);
						CinemaEvent_element(event) = 0u;
					}
					else
					{
						x86_rep_stos32(frame, 0u, 7u);
						vcRectCopy(frame, vcScreenRect_VA);
						GameObjectCreate(0xCu, 0x18u, frame, 0x1Cu, &element, &ignored, &ignored_3);
						end_time = CinemaEvent_end_time(event);
						start_time = CinemaEvent_start_time(event);
						CinemaEvent_element(event) = element;
						if ((int32_t)end_time < (int32_t)start_time)
						{
							end_time ^= start_time;
							first_time = start_time ^ end_time;
							CinemaEvent_end_time(event) = end_time;
							last_time = CinemaEvent_end_time(event) ^ first_time;
							CinemaEvent_start_time(event) = first_time;
							CinemaEvent_end_time(event) = last_time;
						}
						ScreenFadeElementSet(element, CinemaEvent_fade_a(event), CinemaEvent_fade_b(event), (uint32_t)CinemaEvent_end_time(event) - CinemaEvent_start_time(event));
					}
				}
			}
			else
			{
				target_handle = CinemaEvent_object(event);
				if (target_handle != 0u && active != was_active)
				{
					if (active != 1u)
						GameObjectSendSetOrToggleState(target_handle, 2u);
					else
						GameObjectSendSetOrToggleState(target_handle, active);
				}
			}
			CinemaEvent_active(event) = active;
			events = cinema_node + 0xD0u;
		}
		ListGetNext(events, &item, &ignored);
		event = item;
	} while (event != 0u);
	g_esp = g_esp + 0x38u;
	return item;
}

/* A CinemaNode's start: copies the template, empties its events, clears time, end_time, playing and
   flags, sets previous_time to -1 and installs CinemaNodeUpdate as its update. */
void CinemaNodeInit(uint32_t data, uint32_t handle, uint32_t object, uint32_t entry)
{
	uint32_t entry_2 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	ListInit(object + 0xD0u);
	CinemaNode_time(object) = 0;
	CinemaNode_end_time(object) = 0;
	CinemaNode_playing(object) = 0u;
	CinemaNode_flags(object) = 0u;
	CinemaNode_previous_time(object) = -1;
	GameObjectEntry_update(entry_2) = CinemaNodeUpdate_VA;
	Node_flags(object) |= 0x100u;
}

/* The CinemaNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CinemaNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t handle_4 = 0, object_2 = 0;

	object_2 = object;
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
		handle_4 = handle;
		if ((uint32_t)Node_state(object_2) != 1u)
		{
			CinemaNodeEnd(handle_4);
			return 1u;
		}
		CinemaNodeBegin(handle_4);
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
	uint32_t argument = 0, terrain = 0;

	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if ((int32_t)argument <= 0)
	{
		terrain = TerrainNode_terrain(node);
		if (terrain != 0u)
			TerrainDecalsReset(terrain);
		return;
	}
	terrain = vcObjectAddRef(argument);
	TerrainNode_terrain(node) = terrain;
	if (terrain != 0u)
		vcSceneObjectSetCollisionGroups(terrain, 2u);
	LevelTerrainNode = handle;
	terrain = TerrainNode_terrain(node);
	if (terrain != 0u)
		TerrainDecalsReset(terrain);
}

/* The TerrainNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TerrainNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, terrain_node = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
		vcObjectRelease(TerrainNode_terrain(object_2));
		return 1u;
	}
	terrain_node = object;
	SceneObjectSetTransform(TerrainNode_terrain(terrain_node), terrain_node + 0x88u, terrain_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the TerrainNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t TerrainNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, terrain = 0, terrain_3 = 0, terrain_node = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 == GameObjectLastHandle)
	{
		terrain_node = GameObjectLastObject;
		terrain = vcObjectLoad(file_2);
		TerrainNode_terrain(terrain_node) = terrain;
		vcSceneObjectChangeFlags(terrain, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(TerrainNode_terrain(terrain_node), 2u);
		terrain_3 = TerrainNode_terrain(terrain_node);
		LevelTerrainNode = node_handle_2;
		if (terrain_3 != 0u)
			TerrainDecalsReset(terrain_3);
		return node_handle_2;
	}
	GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
	terrain_node = object;
	terrain = vcObjectLoad(file_2);
	TerrainNode_terrain(terrain_node) = terrain;
	vcSceneObjectChangeFlags(terrain, 0u, 0x14u);
	vcSceneObjectSetCollisionGroups(TerrainNode_terrain(terrain_node), 2u);
	terrain_3 = TerrainNode_terrain(terrain_node);
	LevelTerrainNode = node_handle_2;
	if (terrain_3 != 0u)
		TerrainDecalsReset(terrain_3);
	return node_handle_2;
}

/* Collects a node (Node_Collect) and the vcObject it holds at +0xD0 (vcObjectCollectChanged), returning
   the two results ORed. The Collect of LightNode, TerrainNode and EffectNode. */
uint32_t NodeCollectVcObject(uint32_t node_handle, uint32_t changed)
{
	uint32_t changed_2 = 0, collect_changed = 0, collect_changed_2 = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle_2 = 0, result = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	changed_2 = changed;
	collect_changed_2 = Node_Collect(node_handle_2, changed_2);
	collect_changed = collect_changed_2;
	result = vcObjectCollectChanged(MEM32(node_2 + 0xD0u), changed_2);
	result |= collect_changed;
	return result;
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
uint32_t LevelTerrainDraw(uint32_t draw_view, uint32_t use_flat_color, uint8_t draw_flags)
{
	uint32_t ignored = 0, ignored_2 = 0, terrain = 0, terrain_node = 0;
	uint32_t draw_view_2 = 0;

	draw_view_2 = draw_view;
	terrain = LevelTerrainNode;
	if (terrain == 0u)
		return terrain;
	if (terrain != GameObjectLastHandle)
		GameObjectFromHandle(terrain, &terrain_node, &ignored, &ignored_2);
	else
		terrain_node = GameObjectLastObject;
	terrain = TerrainNode_terrain(terrain_node);
	if (terrain == 0u)
		return terrain;
	if (use_flat_color != 0u)
		return TerrainDrawWireframe(terrain, draw_view_2, 0xFFF5F5F5u);
	draw_flags = (uint8_t)draw_flags;
	return vcObjectDrawWithTrail(terrain, draw_view_2, draw_flags);
}

/* The height of the level's terrain under a point; the no-height value without a terrain. */
void LevelTerrainGetHeight(uint32_t point, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_esi, double *p_height)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, terrain_node = 0, terrain_node_handle = 0;
	uint32_t point_3 = 0;
	double f0 = 0, height = 0;

	point_3 = point;
	terrain_node_handle = LevelTerrainNode;
	if (terrain_node_handle == 0u)
	{
		f0 = -1.0;
		*p_eax = terrain_node_handle;
		*p_height = f0;
		return;
	}
	if (terrain_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(terrain_node_handle, &terrain_node, &ignored, &ignored_2);
	else
		terrain_node = GameObjectLastObject;
	if (terrain_node != 0u)
	{
		*p_eax = eax;
		*p_height = height;
		TerrainGetHeightAtPoint(TerrainNode_terrain(terrain_node), point_3, 0u, p_eax, p_ebx, p_esi, p_height);
		return;
	}
	f0 = 0.0f;
	*p_eax = terrain_node;
	*p_height = f0;
}

/* The level's terrain itself (the vc object LevelTerrainNode holds); 0 when the level has none. */
uint32_t LevelTerrainGetObject(void)
{
	uint32_t ignored = 0, ignored_2 = 0, terrain_node = 0, terrain_node_handle = 0;

	terrain_node_handle = LevelTerrainNode;
	if (terrain_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(terrain_node_handle, &terrain_node, &ignored, &ignored_2);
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
void NodeSetOrToggleState(uint32_t node_handle, uint32_t data, uint32_t *p_node, uint32_t *p_state, uint32_t *p_edx)
{
	uint32_t ignored = 0, node_handle_2 = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, p_node, &ignored, p_edx);
	else
		*p_node = GameObjectLastObject;
	*p_state = MEM32(data);
	if (*p_state != 0u)
	{
		Node_state(*p_node) = *p_state;
		return;
	}
	*p_state = Node_state(*p_node);
	if (*p_state == 1u)
	{
		Node_state(*p_node) = 2;
		return;
	}
	if (*p_state != 2u)
	{
		return;
	}
	Node_state(*p_node) = 1;
}

/* The state of the node of a handle (Node.state, +0xC8: 1 on, 2 off, 0 until set), 0 when there is no
   node. SpawnActionApply, OrientSpawnActionSpawn and SpawnStateTriggerUpdate read the spawned node's
   with it. */
uint32_t NodeGetState(uint32_t node_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle_2 = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node == 0u)
		return 0u;
	return Node_state(node);
}

/* Collects what a node refers to that has to be saved (GameObjectCollect), for 16 of the 26 node types. */
uint32_t Node_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t any_changed = 0, changed_2 = 0, changed_3 = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle_2 = 0, node_handle_3 = 0;

	node_handle_2 = node_handle;
	any_changed = 0u;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		node_handle_3 = Node_first_child(node);
		if (node_handle_3 == 0u)
			return any_changed;
		changed_3 = changed;
		do
		{
			if (node_handle_3 != GameObjectLastHandle)
			{
				GameObjectFromHandle(node_handle_3, &node, &ignored, &ignored_2);
				node_2 = node;
			}
			else
				node_2 = GameObjectLastObject;
			changed_2 = GameObjectCollect(node_handle_3, changed_3);
			node_handle_3 = Node_next_sibling(node_2);
			any_changed |= changed_2;
		} while (node_handle_3 != 0u);
	}
	return any_changed;
}

/* Takes a node out of its parent's list of children (first_child, next_sibling, previous_sibling). */
void NodeUnlinkFromParent(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle_2 = 0, node_handle_3 = 0, previous_sibling = 0, relative = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &node, &ignored, p_edx);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	relative = Node_parent(node_2);
	if ((relative & 0x7C0000u) != 0x2C0000u)
	{
		*p_eax = relative;
		return;
	}
	if (relative != GameObjectLastHandle)
		GameObjectFromHandle(relative, &node, &ignored, p_edx);
	else
		node = GameObjectLastObject;
	if (Node_first_child(node) == node_handle_2)
	{
		node_handle_3 = Node_previous_sibling(node_2);
		if (node_handle_3 == 0u)
			node_handle_3 = Node_next_sibling(node_2);
		Node_first_child(node) = node_handle_3;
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
	relative = Node_next_sibling(node_2);
	if (relative == 0u)
	{
		*p_eax = relative;
		return;
	}
	if (relative == GameObjectLastHandle)
	{
		node = GameObjectLastObject;
		Node_previous_sibling(node) = Node_previous_sibling(node_2);
		*p_eax = node;
		return;
	}
	GameObjectFromHandle(relative, &relative, &ignored, p_edx);
	Node_previous_sibling(relative) = Node_previous_sibling(node_2);
	*p_eax = relative;
}

/* What a node does when it is destroyed: destroys its children, takes itself out of its parent's list
   (NodeUnlinkFromParent) and clears its parent, child and sibling links. */
void NodeDestroySubtree(uint32_t node_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edi = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle_2 = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &node, &ignored, p_edx);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	edi = 0u;
	if (Node_first_child(node_2) != 0u)
	{
		do
		{
			GameObjectDestroy(Node_first_child(node_2), &ignored_2, &ignored, p_edx);
		} while (Node_first_child(node_2) != edi);
	}
	NodeUnlinkFromParent(node_handle_2, p_eax, p_edx);
	Node_parent(node_2) = edi;
	Node_next_sibling(node_2) = edi;
	Node_previous_sibling(node_2) = edi;
	Node_first_child(node_2) = edi;
}

/* Not a function: the return of NodeDestroySubtree, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void NodeDestroySubtreeReturn(void)
{
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t target_handle;    /* the handle of a Node */
} GameObjectCopyPlacement_Locals;

/* Copies one object's placement (position, orientation, scale fields +0x4C to +0xB4), its name and its
   +0x40 and +0x44 words onto another, then sends it message 0x2AFA with the source's +0xC8 and the
   recursive message. */
void GameObjectCopyPlacement(uint32_t source_handle, uint32_t target_handle)
{
	GameObjectCopyPlacement_Locals *local = NULL;
	uint8_t character = 0;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_offset = 0, node = 0, node_2 = 0, node_handle = 0, source_name = 0, target_handle_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (GameObjectCopyPlacement_Locals *)XBOX_PTR(frame);
	local->at_0 = source_handle;
	local->target_handle = target_handle;
	node_handle = local->at_0;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	target_handle_2 = local->target_handle;
	if (target_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(target_handle_2, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node_2 == 0u || node == 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	Node_position_in_parent(node)[0] = Node_position_in_parent(node_2)[0];
	Node_position_in_parent(node)[1] = Node_position_in_parent(node_2)[1];
	Node_position_in_parent(node)[2] = Node_position_in_parent(node_2)[2];
	Node_rotation_angles(node)[0] = Node_rotation_angles(node_2)[0];
	Node_rotation_angles(node)[1] = Node_rotation_angles(node_2)[1];
	Node_rotation_angles(node)[2] = Node_rotation_angles(node_2)[2];
	Node_position(node)[0] = Node_position(node_2)[0];
	Node_position(node)[1] = Node_position(node_2)[1];
	Node_position(node)[2] = Node_position(node_2)[2];
	Node_rotation(node)[0] = Node_rotation(node_2)[0];
	Node_rotation(node)[1] = Node_rotation(node_2)[1];
	Node_rotation(node)[2] = Node_rotation(node_2)[2];
	Node_rotation(node)[3] = Node_rotation(node_2)[3];
	Node_rotation(node)[4] = Node_rotation(node_2)[4];
	Node_rotation(node)[5] = Node_rotation(node_2)[5];
	Node_rotation(node)[6] = Node_rotation(node_2)[6];
	Node_rotation(node)[7] = Node_rotation(node_2)[7];
	Node_rotation(node)[8] = Node_rotation(node_2)[8];
	Node_rotation_in_parent(node)[0] = Node_rotation_in_parent(node_2)[0];
	Node_rotation_in_parent(node)[1] = Node_rotation_in_parent(node_2)[1];
	Node_rotation_in_parent(node)[2] = Node_rotation_in_parent(node_2)[2];
	Node_rotation_in_parent(node)[3] = Node_rotation_in_parent(node_2)[3];
	Node_rotation_in_parent(node)[4] = Node_rotation_in_parent(node_2)[4];
	Node_rotation_in_parent(node)[5] = Node_rotation_in_parent(node_2)[5];
	Node_rotation_in_parent(node)[6] = Node_rotation_in_parent(node_2)[6];
	Node_rotation_in_parent(node)[7] = Node_rotation_in_parent(node_2)[7];
	Node_rotation_in_parent(node)[8] = Node_rotation_in_parent(node_2)[8];
	source_name = node_2;
	name_offset = node - node_2;
	do
	{
		character = MEM8(source_name);
		MEM8(name_offset + source_name) = character;
		source_name++;
	} while (character != 0u);
	Node_flags(node) = Node_flags(node_2);
	MEM32(node + 0x44u) = MEM32(node_2 + 0x44u);
	NodeSendMovedToSubtree(0u, target_handle_2, &ignored_3, &ignored_2);
	local->at_0 = Node_state(node_2);
	GameObjectSendMessage(0x2AFAu, 0u, target_handle_2, frame, 4u, 0u, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 8u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[64];
	uint32_t at_44;
	uint8_t gap_48[48];
	uint32_t at_78;
	uint8_t gap_7C[4];
	uint32_t at_80;
} NodeLoad_Locals;

/* Reads a node from a level file: its name, flags, place and rotation, then its children, which it loads
   and hangs under it. */
uint32_t NodeLoad(uint32_t load_file, uint32_t load_type)
{
	NodeLoad_Locals *local = NULL;
	uint32_t frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_file_2 = 0, node = 0, object = 0, object_handle = 0, object_handle_2 = 0;
	uint32_t load_type_2 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	local = (NodeLoad_Locals *)XBOX_PTR(frame);
	load_type_2 = load_type;
	load_file_2 = load_file;
	x86_rep_stos32(frame + 4u, 0u, 0x20u);
	FileReadTriples(load_file_2, frame + 0x48u, 1u, &ignored, &ignored_2);
	FileReadMatrix(load_file_2, frame + 0x54u);
	local->at_44 = 0u;
	local->at_78 = 0xFFFFFFFFu;
	local->at_80 = 1u;
	object_handle = GameObjectCreateInFile(load_file_2, 0xBu, load_type_2, frame + 4u, 0x80u);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		g_esp = g_esp + 0x88u;
		return 0u;
	}
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored_3, &ignored_2);
		node = object;
	}
	else
		node = GameObjectLastObject;
	vcFileReadBytes(load_file_2, node, 0x40u);
	vcFileReadU32(load_file_2, node + 0x40u);
	vcFileReadU32(load_file_2, node + 0x44u);
	vcFileReadU32(load_file_2, node + 0x48u);
	FileReadTriples(load_file_2, node + 0xACu, 1u, &ignored, &ignored_2);
	FileReadTriples(load_file_2, node + 0x7Cu, 1u, &ignored, &ignored_2);
	FileReadTriples(load_file_2, node + 0x4Cu, 1u, &ignored, &ignored_2);
	FileReadMatrix(load_file_2, node + 0x88u);
	FileReadMatrix(load_file_2, node + 0x58u);
	vcFileReadU32(load_file_2, node + 0xC8u);
	vcFileReadU32(load_file_2, frame);
	i = 0u;
	if ((int32_t)local->at_0 <= 0)
	{
		g_esp = g_esp + 0x88u;
		return object_handle_2;
	}
	do
	{
		GameObjectLoad(load_file_2, &object_handle, &ignored_2);
		if (object_handle == 0u)
		{
			g_esp = g_esp + 0x88u;
			return 0u;
		}
		GameObjectAttachChild(ignored_2, object_handle_2, object_handle);
		if (object_handle_2 != GameObjectLastHandle)
			GameObjectFromHandle(object_handle_2, &ignored, &ignored_3, &ignored_2);
		i++;
	} while ((int32_t)i < (int32_t)local->at_0);
	g_esp = g_esp + 0x88u;
	return object_handle_2;
}

/* A link's step: turns its parent by its spin, if it has one, and moves target_param on by the target's
   speed, placing the parent there on the SplineNode (LinkNodeMoveAlongSpline) or PathNode
   (LinkNodeMoveAlongPath). */
uint32_t LinkNodeStep(uint32_t eax, uint32_t node)
{
	uint32_t angle_step = 0, target_2 = 0, wrapped = 0;
	double f0 = 0, target_param_2 = 0, target_param_3 = 0, t1 = 0;

	angle_step = node + 0xE4u;
	if (!((double)LinkNode_angle_step(node)[0] < 0.0001f) || !(FLOAT_AT(angle_step) > -0.0001f) || !((double)LinkNode_angle_step(node)[1] < 0.0001f) || !((double)LinkNode_angle_step(node)[1] > -0.0001f) || !((double)LinkNode_angle_step(node)[2] < 0.0001f))
		eax = GameObjectSetPlacement(Node_parent(node), angle_step, 0u);
	else
	{
		f0 = (double)LinkNode_angle_step(node)[2];
		t1 = -0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 > t1))
			eax = GameObjectSetPlacement(Node_parent(node), angle_step, 0u);
	}
	target_2 = LinkNode_target(node);
	if (target_2 == 0u)
		return eax;
	eax = ((int32_t)target_2 >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		wrapped = GameObjectWrapOffsetInRange(target_2, 1u - x87_ftol(x87_round((double)LinkNode_target_param(node) * -1e+04)));
		target_param_3 = (double)(int32_t)wrapped;
		LinkNode_target_param(node) = (float)target_param_3;
		if (target_param_3 >= 1e+04)
			LinkNode_target_param(node) = 9999.0;
		eax = LinkNodeMoveAlongSpline(LinkNode_target(node), Node_parent(node), x87_ftol((double)LinkNode_target_param(node)));
		LinkNode_target_param(node) = (float)x87_round((double)LinkNode_target_param(node) * 0.0001f);
		return eax;
	}
	if (eax != 0xEu)
		return eax;
	target_param_2 = PathNodeStepFraction(target_2, LinkNode_target_param_BITS(node));
	LinkNode_target_param(node) = (float)target_param_2;
	return LinkNodeMoveAlongPath(LinkNode_target(node), Node_parent(node), float_to_bits((float)target_param_2));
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
	uint32_t argument = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	LinkNode_target(node) = 0u;
	argument = NodeStart_argument(data);
	if ((int32_t)argument > 0)
		LinkNode_target(node) = argument;
	LinkNode_angle_step(node)[0] = 0.0f;
	LinkNode_angle_step(node)[1] = 0.0f;
	LinkNode_angle_step(node)[2] = 0.0f;
	LinkNode_parent_angles(node)[0] = 0.0f;
	LinkNode_parent_angles(node)[1] = 0.0f;
	LinkNode_parent_angles(node)[2] = 0.0f;
	LinkNode_target_param(node) = 0.0f;
	GameObjectEntry_update(entry_2) = LinkNodeUpdate_VA;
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
	LinkNode_parent_angles(node)[0] = Node_rotation_angles(node_2)[0];
	LinkNode_parent_angles(node)[1] = Node_rotation_angles(node_2)[1];
	LinkNode_parent_angles(node)[2] = Node_rotation_angles(node_2)[2];
}

/* The LinkNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LinkNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
		LinkNode_target(object_2) = 0u;
		return 1u;
	}
	game_object_entry_2 = game_object_entry;
	LinkNodeInitialize(handle, object, data, game_object_entry_2);
	return 1u;
}

/* Collects what an object of the LinkNode type refers to that has to be saved (GameObjectCollect). */
uint32_t LinkNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t changed_2 = 0, collect_changed = 0, collect_changed_2 = 0, ignored = 0, ignored_2 = 0, link_node = 0, link_node_2 = 0, link_node_handle = 0, result = 0;

	link_node_handle = node_handle;
	if (link_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(link_node_handle, &link_node, &ignored, &ignored_2);
		link_node_2 = link_node;
	}
	else
		link_node_2 = GameObjectLastObject;
	changed_2 = changed;
	collect_changed_2 = Node_Collect(link_node_handle, changed_2);
	collect_changed = collect_changed_2;
	result = Node_Collect(LinkNode_target(link_node_2), changed_2);
	result |= collect_changed;
	return result;
}

/* Puts a link back to its start: target_param to the target's start; with no spin its parent is placed
   there (LinkNodeStep), with one the parent is turned back to the angles saved when the link was turned
   on. */
void LinkNodeRestart(uint32_t node_handle)
{
	uint32_t difference = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, link_node = 0, link_node_2 = 0, link_node_handle = 0, node = 0, parent_2 = 0, parent_angles = 0, rotation_angles = 0, target = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	link_node_handle = node_handle;
	if (link_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(link_node_handle, &link_node, &ignored, &ignored_2);
		link_node_2 = link_node;
	}
	else
		link_node_2 = GameObjectLastObject;
	if (link_node_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	target = LinkNode_target(link_node_2);
	eax = ((int32_t)target >> 11) & 0x7Fu;
	if (eax == 9u)
	{
		eax = SplineNodeGetMotion(target);
		LinkNode_target_param(link_node_2) = (float)x87_round((double)(int32_t)MEM32(eax + 0xCu) * 0.0001f);
	}
	else if (eax == 0xEu)
	{
		eax = NodeGetOwnPart(target);
		LinkNode_target_param(link_node_2) = MEMF(eax + 0x14u);
	}
	if ((double)LinkNode_angle_step(link_node_2)[0] < 0.0001f && (double)LinkNode_angle_step(link_node_2)[0] > -0.0001f && (double)LinkNode_angle_step(link_node_2)[1] < 0.0001f && (double)LinkNode_angle_step(link_node_2)[1] > -0.0001f && (double)LinkNode_angle_step(link_node_2)[2] < 0.0001f && (double)LinkNode_angle_step(link_node_2)[2] > -0.0001f)
	{
		LinkNodeStep(eax, link_node_2);
		g_esp = g_esp + 0xCu;
		return;
	}
	parent_2 = Node_parent(link_node_2);
	if (parent_2 != GameObjectLastHandle)
		GameObjectFromHandle(parent_2, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	parent_angles = link_node_2 + 0xD8u;
	rotation_angles = node + 0xACu;
	difference = frame;
	y = x87_round((double)Vector3_y(parent_angles) - (double)Vector3_y(rotation_angles));
	t1 = x87_round((double)Vector3_z(parent_angles) - (double)Vector3_z(rotation_angles));
	Vector3_x(difference) = (float)x87_round((double)Vector3_x(parent_angles) - (double)Vector3_x(rotation_angles));
	Vector3_y(difference) = (float)y;
	Vector3_z(difference) = (float)t1;
	GameObjectSetPlacement(Node_parent(link_node_2), frame, 0u);
	g_esp = g_esp + 0xCu;
}

/* Reads an object of the LinkNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t LinkNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, link_node = 0, node_handle = 0, node_handle_3 = 0, object = 0, target = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_3 = node_handle;
	if (node_handle_3 == 0u)
		return node_handle;
	if (node_handle_3 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_3, &object, &ignored, &ignored_2);
		link_node = object;
	}
	else
		link_node = GameObjectLastObject;
	GameObjectLoad(file_2, &target, &ignored_2);
	LinkNode_target(link_node) = target;
	if ((int32_t)version_2 < 1)
		LinkNodeRestart(node_handle_3);
	else
		vcFileReadU32(file_2, link_node + 0xD4u);
	if ((int32_t)version_2 >= 2)
		FileReadTriples(file_2, link_node + 0xE4u, 1u, &ignored_3, &ignored_2);
	if ((int32_t)version_2 >= 3)
		FileReadTriples(file_2, link_node + 0xD8u, 1u, &ignored_3, &ignored_2);
	return node_handle_3;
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
	uint32_t position = 0, position_max = 0, position_min = 0, spline_node = 0;

	spline_node = object;
	if ((uint32_t)Node_state(spline_node) != 1u)
		return spline_node;
	position = (uint32_t)SplineNode_position(spline_node) + SplineNode_position_step(spline_node);
	position_max = SplineNode_position_max(spline_node);
	SplineNode_position(spline_node) = position;
	if ((int32_t)position_max < (int32_t)position)
		SplineNode_position(spline_node) = SplineNode_position_min(spline_node) - position_max + position;
	position = SplineNode_position(spline_node);
	position_min = SplineNode_position_min(spline_node);
	if ((int32_t)position < (int32_t)position_min)
		SplineNode_position(spline_node) = position_max - position_min + position;
	return spline_node;
}

/* Collects what an object of the SplineNode type refers to that has to be saved (GameObjectCollect). */
uint32_t SplineNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t any_changed = 0, changed_2 = 0, changed_3 = 0, collect_changed = 0, ignored = 0, ignored_2 = 0, result = 0, spline_node = 0, spline_node_2 = 0, spline_node_handle = 0;

	spline_node_handle = node_handle;
	if (spline_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spline_node_handle, &spline_node, &ignored, &ignored_2);
		spline_node_2 = spline_node;
	}
	else
		spline_node_2 = GameObjectLastObject;
	changed_3 = changed;
	collect_changed = Node_Collect(spline_node_handle, changed_3);
	any_changed = collect_changed;
	changed_2 = vcObjectCollectChanged(SplineNode_spline_object(spline_node_2), changed_3);
	any_changed |= changed_2;
	result = vcObjectCollectChanged(SplineNode_spline(spline_node_2), changed_3);
	result |= any_changed;
	return result;
}

/* Hands back a SplineNode's motion words (look-ahead, range, start position, position, speed,
   direction), 0 for no object. */
uint32_t SplineNodeGetMotion(uint32_t node_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, motion = 0, spline_node_handle = 0;

	spline_node_handle = node_handle;
	if (spline_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(spline_node_handle, &motion, &ignored, &ignored_2);
	else
		motion = GameObjectLastObject;
	if (motion == 0u)
		return 0u;
	motion += 0xD8u;
	return motion;
}

/* Puts a SplineNode's position along its spline back to its start position (CinemaNodeEnd). */
void SplineNodeRestart(uint32_t node_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, spline_node = 0, spline_node_handle = 0;

	spline_node_handle = node_handle;
	if (spline_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spline_node_handle, &spline_node, &ignored, &ignored_2);
		SplineNode_position(spline_node) = SplineNode_start_position(spline_node);
		return;
	}
	spline_node = GameObjectLastObject;
	SplineNode_position(spline_node) = SplineNode_start_position(spline_node);
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[2];
	uint8_t gap_14[12];
	uint32_t at_20;
	uint8_t gap_24[64];
	uint32_t at_64;
	uint8_t gap_68[12];
	uint32_t at_74[9];
} SplineNodeCreateObjects_Locals;

/* Makes a spline's PointNodes: one for each control point and one for each of its two handles. */
void SplineNodeCreateObjects(uint32_t spline_node, uint32_t node_handle)
{
	SplineNodeCreateObjects_Locals *local = NULL;
	uint32_t cache_handle = 0, frame = 0, ignored = 0, ignored_3 = 0, object_handle = 0, object_handle_2 = 0, object_handle_4 = 0, placed = 0, point = 0, point_count = 0, point_index = 0, point_name = 0, rotated = 0, spline = 0, spline_data = 0, spline_object = 0, translation = 0, vc_class = 0, vc_spline = 0;
	uint32_t stack_DC = 0, node_handle_2 = 0;
	uint32_t t1 = 0;
	double y = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xD0u;
	frame = g_esp;
	local = (SplineNodeCreateObjects_Locals *)XBOX_PTR(frame);
	node_handle_2 = node_handle;
	spline_object = SplineNode_spline_object(spline_node);
	cache_handle = vcObjectCacheHandle;
	if (spline_object != cache_handle && spline_object != 0u && (spline_object & ~0xFFFFFFu) == 0u)
	{
		cache_handle = spline_object;
		vc_class = vcClassByType(spline_object >> 16);
		vcObjectCacheHandle = cache_handle;
		vcObjectCacheData = MEM32((spline_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	spline = SplineNode_spline(spline_node);
	if (spline != cache_handle)
	{
		if (spline == 0u || (spline & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0xD0u;
			return;
		}
		vcObjectCacheHandle = spline;
		vc_spline = MEM32((spline & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(spline >> 16)));
		vcObjectCacheData = vc_spline;
		local->at_C[0] = vc_spline;
		spline_data = vc_spline;
	}
	else
	{
		spline_data = vcObjectCacheData;
		local->at_C[0] = spline_data;
	}
	if (spline_data != 0u && vcSpline_node_count(spline_data) <= 0x1E)
	{
		vcSceneObjectGetTransform(SplineNode_spline_object(spline_node), frame + 0xA8u, frame + 0x14u);
		point_index = 0u;
		stack_DC = 0u;
		if (vcSpline_node_count(spline_data) <= 0)
		{
			g_esp = g_esp + 0xD0u;
			return;
		}
		local->at_C[1] = point_index;
		do
		{
			t1 = vcSpline_nodes(spline_data) + local->at_C[1];
			point = t1;
			local->at_20 = point;
			if (t1 != 0u)
			{
				x86_rep_stos32(frame + 0x24u, 0u, 0x20u);
				local->at_64 = node_handle_2;
				local->at_74[0] = 0x3F800000u;
				local->at_74[1] = 0u;
				local->at_74[2] = 0u;
				local->at_74[3] = 0u;
				local->at_74[4] = 0x3F800000u;
				local->at_74[5] = 0u;
				local->at_74[6] = 0u;
				local->at_74[7] = 0u;
				local->at_74[8] = 0x3F800000u;
				point_name = x86_call(vcFormat_entry, 0x0003A61Eu, 2, PathNodeControlPointFormat_VA, point_index + 1u);
				x86_call(crt_strncpy, 0x0003A62Cu, 3, frame + 0x24u, point_name, 0x40u);
				GameObjectCreate(0xBu, 0xAu, frame + 0x24u, 0x80u, &object_handle, &ignored, &ignored_3);
				object_handle_2 = object_handle;
				PointNodeSetSplinePoint(object_handle_2, stack_DC);
				if (object_handle_2 != 0u)
				{
					Matrix3x3MultiplyVector(frame, frame + 0xA8u, point);
					rotated = frame;
					translation = frame + 0x14u;
					placed = frame;
					y = x87_round((double)Vector3_y(rotated) + (double)Vector3_y(translation));
					t2 = x87_round((double)Vector3_z(rotated) + (double)Vector3_z(translation));
					Vector3_x(placed) = (float)x87_round((double)Vector3_x(rotated) + (double)Vector3_x(translation));
					Vector3_y(placed) = (float)y;
					Vector3_z(placed) = (float)t2;
					GameObjectMoveTo(ignored_3, object_handle_2, frame);
					x86_rep_stos32(frame + 0x24u, 0u, 0x20u);
					local->at_64 = object_handle_2;
					local->at_74[0] = 0x3F800000u;
					local->at_74[1] = 0u;
					local->at_74[2] = 0u;
					local->at_74[3] = 0u;
					local->at_74[4] = 0x3F800000u;
					local->at_74[5] = 0u;
					local->at_74[6] = 0u;
					local->at_74[7] = 0u;
					local->at_74[8] = 0x3F800000u;
					x86_call(crt_strncpy, 0x0003A726u, 3, frame + 0x24u, SplineHandleInText_VA, 0x40u);
					GameObjectCreate(0xBu, 0xAu, frame + 0x24u, 0x80u, &object_handle, &ignored, &ignored_3);
					object_handle_4 = object_handle;
					GameObjectSetSplineKindWithData(object_handle_4, stack_DC, 0u);
					Matrix3x3MultiplyVector(frame, frame + 0xA8u, local->at_20 + 0xCu);
					rotated = frame;
					translation = frame + 0x14u;
					placed = frame;
					y = x87_round((double)Vector3_y(rotated) + (double)Vector3_y(translation));
					t3 = x87_round((double)Vector3_z(rotated) + (double)Vector3_z(translation));
					Vector3_x(placed) = (float)x87_round((double)Vector3_x(rotated) + (double)Vector3_x(translation));
					Vector3_y(placed) = (float)y;
					Vector3_z(placed) = (float)t3;
					GameObjectMoveTo(ignored_3, object_handle_4, frame);
					x86_rep_stos32(frame + 0x24u, 0u, 0x20u);
					local->at_64 = object_handle_2;
					local->at_74[0] = 0x3F800000u;
					local->at_74[1] = 0u;
					local->at_74[2] = 0u;
					local->at_74[3] = 0u;
					local->at_74[4] = 0x3F800000u;
					local->at_74[5] = 0u;
					local->at_74[6] = 0u;
					local->at_74[7] = 0u;
					local->at_74[8] = 0x3F800000u;
					x86_call(crt_strncpy, 0x0003A81Eu, 3, frame + 0x24u, SplineHandleOutText_VA, 0x40u);
					GameObjectCreate(0xBu, 0xAu, frame + 0x24u, 0x80u, &object_handle, &ignored, &ignored_3);
					object_handle_2 = object_handle;
					GameObjectSetSplineKindWithData(object_handle_2, stack_DC, 1u);
					Matrix3x3MultiplyVector(frame, frame + 0xA8u, local->at_20 + 0x18u);
					rotated = frame;
					translation = frame + 0x14u;
					placed = frame;
					y = x87_round((double)Vector3_y(rotated) + (double)Vector3_y(translation));
					t4 = x87_round((double)Vector3_z(rotated) + (double)Vector3_z(translation));
					Vector3_x(placed) = (float)x87_round((double)Vector3_x(rotated) + (double)Vector3_x(translation));
					Vector3_y(placed) = (float)y;
					Vector3_z(placed) = (float)t4;
					GameObjectMoveTo(ignored_3, object_handle_2, frame);
				}
				spline_data = local->at_C[0];
			}
			point_count = vcSpline_node_count(spline_data);
			point_index = stack_DC + 1u;
			stack_DC = point_index;
			local->at_C[1] = local->at_C[1] + 0x2Cu;
		} while ((int32_t)point_index < (int32_t)point_count);
	}
	g_esp = g_esp + 0xD0u;
}

/* A SplineNode's start: makes the spline and its scene object, or shares the template's, installs the
   update that runs along it and, for a spline that has points, their PointNodes. */
void SplineNodeSpawn(uint32_t handle, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t argument = 0, flags = 0, spline_3 = 0, spline_object = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if (argument != 0u)
	{
		if ((int32_t)argument > 0)
		{
			spline_object = vcObjectAddRef(argument);
			SplineNode_spline_object(node) = spline_object;
			spline_3 = SplineObjectGetSpline(spline_object);
			spline_3 = vcObjectAddRef(spline_3);
			SplineNode_spline(node) = spline_3;
			SplineNode_spline_flags(node) = 0u;
			SplineNode_position_min(node) = 0;
			SplineNode_start_position(node) = 0;
			SplineNode_position_max(node) = 0x2710;
			SplineNode_position_step(node) = 0xA;
			SplineNode_direction(node) = 1;
			SplineNodeCreateObjects(node, handle);
		}
	}
	else
	{
		spline_object = vcObjectCreate(5u);
		SplineNode_spline_object(node) = spline_object;
		spline_3 = vcObjectGet(4u, data);
		SplineNode_spline(node) = spline_3;
		if (spline_3 == 0u)
			return;
		SplineObjectSetSpline(SplineNode_spline_object(node), spline_3);
		vcObjectRelease(SplineNode_spline(node));
	}
	spline_object = SplineNode_spline_object(node);
	if (spline_object != 0u && EditorModeOn != 0u)
		vcSceneObjectChangeFlags(spline_object, 0u, 4u);
	flags = Node_flags(node) | 0x142u;
	Node_state(node) = 1;
	Node_flags(node) = flags;
	GameObjectEntry_update(entry_2) = SplineNodeAdvance_VA;
}

/* Draws a spline node in the editor: what is under it, its box in red and its curve. */
void SplineNodeDraw(uint32_t node, uint32_t data, uint32_t handle)
{
	uint32_t cache_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, spline = 0, spline_node = 0, spline_object = 0, vc_class = 0, vc_spline_object = 0, vc_spline_object_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	cache_handle = vcObjectCacheHandle;
	spline_node = node;
	spline_object = SplineNode_spline_object(spline_node);
	if (spline_object != cache_handle)
	{
		if (spline_object == 0u || (spline_object & ~0xFFFFFFu) != 0u)
			vc_spline_object_2 = 0u;
		else
		{
			cache_handle = spline_object;
			vc_class = vcClassByType(spline_object >> 16);
			vcObjectCacheHandle = cache_handle;
			vc_spline_object = MEM32((spline_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_spline_object;
			vc_spline_object_2 = vc_spline_object;
		}
	}
	else
		vc_spline_object_2 = vcObjectCacheData;
	spline = SplineNode_spline(spline_node);
	if (spline != cache_handle && spline != 0u && (spline & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = spline;
		vcObjectCacheData = MEM32((spline & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(spline >> 16)));
	}
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	vcSceneObjectGetBounds(SplineNode_spline_object(spline_node), frame);
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, spline_node + 0x88u, spline_node + 0x7Cu, &ignored, &ignored_2);
	MEM32(vc_spline_object_2 + 0xC0u) = 0u;
	MEM32(vc_spline_object_2 + 0xC4u) = 0u;
	MEM32(vc_spline_object_2 + 0xC8u) = 0x3F800000u;
	g_esp = g_esp + 0x18u;
}

/* The SplineNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SplineNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, spline_node = 0, spline_node_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
				spline_node_2 = object_2;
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
		spline_node = object;
		handle_2 = handle;
		SplineNodeDraw(spline_node, data, handle_2);
		return 1u;
	}
	SplineNodeSpawn(handle, object, data, game_object_entry);
	return 1u;
}

/* Reads an object of the SplineNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SplineNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t character = 0;
	uint32_t file_2 = 0, handle_bits = 0, ignored = 0, ignored_2 = 0, max_ptr = 0, name_char = 0, name_end = 0, node_handle = 0, object = 0, object_label = 0, object_name = 0, scaled_start = 0, scaled_step = 0, spline = 0, spline_node = 0, spline_object = 0, spline_object_2 = 0, start_ptr = 0;
	uint32_t node_handle_3 = 0, clear = 0, set = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_3 = node_handle;
	if (node_handle == 0u)
		return node_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		spline_node = object;
	}
	else
		spline_node = GameObjectLastObject;
	vcFileReadU32(file_2, spline_node + 0xD8u);
	vcFileReadU32(file_2, spline_node + 0xDCu);
	max_ptr = spline_node + 0xE0u;
	vcFileReadU32(file_2, max_ptr);
	start_ptr = spline_node + 0xE4u;
	vcFileReadU32(file_2, start_ptr);
	vcFileReadU32(file_2, spline_node + 0xE8u);
	vcFileReadU32(file_2, spline_node + 0xECu);
	vcFileReadU32(file_2, spline_node + 0xF0u);
	vcFileReadU32(file_2, spline_node + 0xF4u);
	if ((int32_t)version_2 < 2)
	{
		scaled_start = MEM32(start_ptr) * 5u;
		MEM32(max_ptr) = (MEM32(max_ptr) * 5u) << 1;
		scaled_step = (SplineNode_position_step(spline_node) * 5u) << 1;
		MEM32(start_ptr) = scaled_start << 1;
		SplineNode_position_step(spline_node) = scaled_step;
	}
	spline_object_2 = vcObjectLoad(file_2);
	SplineNode_spline_object(spline_node) = spline_object_2;
	spline = vcObjectLoad(file_2);
	spline_object = SplineNode_spline_object(spline_node);
	SplineNode_spline(spline_node) = spline;
	name_char = vcObjectGetName(spline_object);
	name_end = name_char + 1u;
	do
	{
		character = MEM8(name_char);
		name_char++;
	} while (character != 0u);
	handle_bits = node_handle_3;
	if (name_char == name_end)
	{
		object_name = vcObjectGetName(SplineNode_spline(spline_node));
		object_label = x86_call(vcFormat_entry, 0x0003AD85u, 3, SplineNodeObjectNameFormat_VA, object_name, handle_bits & 0x7FFu);
		vcObjectSetName(SplineNode_spline_object(spline_node), object_label);
	}
	spline_object_2 = SplineNode_spline_object(spline_node);
	if (spline_object_2 == 0u || EditorModeOn == 0u)
	{
		clear = 0u;
		set = 4u;
	}
	else
	{
		clear = 4u;
		set = 0u;
	}
	vcSceneObjectChangeFlags(spline_object_2, set, clear);
	if ((int32_t)version_2 < 1)
		GameObjectDestroyChildren(handle_bits);
	SplineNodeCreateObjects(spline_node, handle_bits);
	return handle_bits;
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

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	union { uint32_t u; float f; } at_4;
	union { uint32_t u; float f; } at_8;
	uint32_t at_C[3];
	uint32_t at_18[3];
	uint32_t at_24[3];
	uint32_t at_30[3];
	uint8_t gap_3C[4];
	float height;
	uint8_t gap_44[4];
	uint32_t at_48;
	uint32_t normal_x;
	uint32_t tangent_x;
	uint32_t right_y;
	uint32_t normal_y;
	uint32_t tangent_y;
	uint32_t right_z;
	uint32_t normal_z;
	uint32_t tangent_z;
} LinkNodeMoveAlongSpline_Locals;

/* Places an object at a position of a SplineNode's spline, on the ground and turned along it when the
   spline's flags ask, leaving the angles the node's flags 0x10 to 0x40 hold. */
uint32_t LinkNodeMoveAlongSpline(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	LinkNodeMoveAlongSpline_Locals *local = NULL;
	uint32_t ahead = 0, direction = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, moved = 0, normal = 0, normal_x = 0, normal_y = 0, normal_z = 0, parent = 0, parent_object = 0, path_handle_2 = 0, result = 0, reversed = 0, right = 0, right_2 = 0, right_y = 0, right_z = 0, spline_node = 0, spline_node_2 = 0, tangent = 0, tangent_2 = 0, tangent_x = 0, tangent_y = 0, tangent_z = 0, up = 0;
	uint32_t stack = 0, fraction_2 = 0, parent_handle_2 = 0;
	double height = 0, x = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (LinkNodeMoveAlongSpline_Locals *)XBOX_PTR(frame);
	parent_handle_2 = parent_handle;
	fraction_2 = fraction;
	result = GameObjectLastHandle;
	path_handle_2 = path_handle;
	if (path_handle_2 != result)
	{
		GameObjectFromHandle(path_handle_2, &result, &ignored, &ignored_2);
		spline_node_2 = result;
	}
	else
		spline_node_2 = GameObjectLastObject;
	parent = parent_handle;
	if (parent != GameObjectLastHandle)
	{
		GameObjectFromHandle(parent, &result, &ignored, &ignored_2);
		parent_object = result;
	}
	else
		parent_object = GameObjectLastObject;
	local->at_0.u = 0u;
	local->at_4.u = 0u;
	local->at_8.u = 0u;
	if (parent_object == 0u)
	{
		g_esp = g_esp + 0x6Cu;
		return result;
	}
	fraction = float_to_bits((float)x87_round((double)(int32_t)fraction * 0.0001f));
	SplineObjectEvaluatePoint(SplineNode_spline_object(spline_node_2), frame + 0x3Cu, fraction, 1u, &parent, &path_handle_2);
	if (path_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(path_handle_2, &spline_node, &ignored, &ignored_2);
	else
		spline_node = GameObjectLastObject;
	if (spline_node != 0u && (SplineNode_spline_flags(spline_node) & 2u) != 0u)
	{
		LevelTerrainGetHeight(frame + 0x3Cu, &ignored_3, &parent, &path_handle_2, &height);
		if (height != -1.0)
			local->height = (float)height;
	}
	if (path_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(path_handle_2, &spline_node, &ignored, &ignored_2);
	else
		spline_node = GameObjectLastObject;
	if (spline_node != 0u && (SplineNode_spline_flags(spline_node) & 1u) != 0u)
	{
		moved = fraction_2;
		ahead = SplineNode_look_ahead(spline_node_2) + moved;
		stack = ahead;
		if ((int32_t)ahead > 0x2710)
		{
			ahead = moved;
			stack = ahead;
		}
		if ((int32_t)ahead < 0)
			stack = moved;
		SplineGetDirection(parent, path_handle_2, SplineNode_spline_object(spline_node_2), frame + 0xCu, float_to_bits((float)x87_round((double)(int32_t)stack * 0.0001f)));
		direction = SplineNode_direction(spline_node_2);
		local->at_24[0] = 0u;
		local->at_24[1] = 0x3F800000u;
		local->at_24[2] = 0u;
		if (direction == 0xFFFFFFFFu)
		{
			tangent_2 = frame + 0xCu;
			reversed = frame + 0xCu;
			y = x87_round((double)Vector3_y(tangent_2) * x87_float(0xBF800000u));
			t1 = x87_round((double)Vector3_z(tangent_2) * x87_float(0xBF800000u));
			Vector3_x(reversed) = (float)x87_round((double)Vector3_x(tangent_2) * x87_float(0xBF800000u));
			Vector3_y(reversed) = (float)y;
			Vector3_z(reversed) = (float)t1;
		}
		tangent_2 = frame + 0xCu;
		up = frame + 0x24u;
		right = frame + 0x18u;
		x = x87_round(x87_round((double)Vector3_y(tangent_2) * (double)Vector3_z(up)) - x87_round((double)Vector3_z(tangent_2) * (double)Vector3_y(up)));
		y = x87_round(x87_round((double)Vector3_z(tangent_2) * (double)Vector3_x(up)) - x87_round((double)Vector3_x(tangent_2) * (double)Vector3_z(up)));
		Vector3_z(right) = (float)x87_round(x87_round((double)Vector3_x(tangent_2) * (double)Vector3_y(up)) - x87_round((double)Vector3_y(tangent_2) * (double)Vector3_x(up)));
		Vector3_y(right) = (float)y;
		Vector3_x(right) = (float)x;
		right_2 = frame + 0x18u;
		tangent = frame + 0xCu;
		normal = frame + 0x30u;
		x = x87_round(x87_round((double)Vector3_y(right_2) * (double)Vector3_z(tangent)) - x87_round((double)Vector3_z(right_2) * (double)Vector3_y(tangent)));
		y = x87_round(x87_round((double)Vector3_z(right_2) * (double)Vector3_x(tangent)) - x87_round((double)Vector3_x(right_2) * (double)Vector3_z(tangent)));
		Vector3_z(normal) = (float)x87_round(x87_round((double)Vector3_x(right_2) * (double)Vector3_y(tangent)) - x87_round((double)Vector3_y(right_2) * (double)Vector3_x(tangent)));
		Vector3_y(normal) = (float)y;
		Vector3_x(normal) = (float)x;
		normal_x = local->at_30[0];
		tangent_x = local->at_C[0];
		local->at_48 = local->at_18[0];
		right_y = local->at_18[1];
		local->normal_x = normal_x;
		normal_y = local->at_30[1];
		local->right_y = right_y;
		right_z = local->at_18[2];
		local->tangent_x = tangent_x;
		tangent_y = local->at_C[1];
		local->normal_y = normal_y;
		normal_z = local->at_30[2];
		local->right_z = right_z;
		local->tangent_y = tangent_y;
		tangent_z = local->at_C[2];
		local->normal_z = normal_z;
		local->tangent_z = tangent_z;
		MatrixGetHeadingPitchRoll(frame + 0x48u, frame, frame + 4u, frame + 8u);
		parent = parent_handle_2;
	}
	local->at_0.f = (float)x87_round(x87_float(local->at_0.u) - (double)Node_rotation_angles(parent_object)[0]);
	if ((((uint8_t)Node_flags(spline_node_2)) & 0x10u) != 0u)
		local->at_0.u = 0u;
	local->at_4.f = (float)x87_round(x87_float(local->at_4.u) - (double)Node_rotation_angles(parent_object)[1]);
	if ((((uint8_t)Node_flags(spline_node_2)) & 0x20u) != 0u)
		local->at_4.u = 0u;
	local->at_8.f = (float)x87_round(x87_float(local->at_8.u) - (double)Node_rotation_angles(parent_object)[2]);
	if ((((uint8_t)Node_flags(spline_node_2)) & 0x40u) != 0u)
		local->at_8.u = 0u;
	result = GameObjectSetPlacement(parent, frame, frame + 0x3Cu);
	g_esp = g_esp + 0x6Cu;
	return result;
}

/* A PathNode's update while it is on: its phase goes on by its speed and wraps within 0 to 1. */
uint32_t PathNodeAdvance(uint32_t eax, uint32_t object)
{
	uint32_t path_node = 0;
	double fraction = 0, t1 = 0;

	path_node = object;
	if ((uint32_t)Node_state(path_node) != 1u)
		return eax;
	fraction = x87_round((double)PathNode_speed(path_node) + (double)PathNode_fraction(path_node));
	PathNode_fraction(path_node) = (float)fraction;
	if (fraction > 1.0)
		PathNode_fraction(path_node) = (float)x87_round(fraction - 1.0);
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
	uint32_t ignored = 0, ignored_2 = 0, node_handle_2 = 0, own_part_ptr = 0;

	node_handle_2 = node_handle;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, &own_part_ptr, &ignored, &ignored_2);
	else
		own_part_ptr = GameObjectLastObject;
	if (own_part_ptr == 0u)
		return 0u;
	own_part_ptr += 0xD0u;
	return own_part_ptr;
}

/* Puts a PathNode's phase back to its start phase (CinemaNodeEnd). */
void PathNodeRestart(uint32_t node_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, path_node = 0, path_node_handle = 0;

	path_node_handle = node_handle;
	if (path_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_node_handle, &path_node, &ignored, &ignored_2);
		PathNode_fraction(path_node) = PathNode_start_fraction(path_node);
		return;
	}
	path_node = GameObjectLastObject;
	PathNode_fraction(path_node) = PathNode_start_fraction(path_node);
}

/* In the editor, names a path's PointNode after its number ("Control Point 01"). */
uint32_t PathNodeNamePoint(uint32_t edx, uint32_t handle, uint32_t index)
{
	uint32_t handle_2 = 0, index_2 = 0, point_name = 0;

	handle_2 = handle;
	if (handle_2 == 0u)
		return edx;
	index_2 = index;
	if ((int32_t)index_2 < 0 || EditorModeOn == 0u)
		return edx;
	if ((int32_t)index_2 >= 9)
	{
		if ((int32_t)index_2 >= 0x63)
		{
			g_edx = edx;
			x86_call(vcFormat_entry, 0x0003B7F1u, 2, PathNodeControlPointFormat_VA, index_2 + 1u);
			point_name = g_eax;
			edx = g_edx;
			edx = NodeSetName(edx, handle_2, point_name);
			return edx;
		}
		g_edx = edx;
		x86_call(vcFormat_entry, 0x0003B7D9u, 2, PathNodeControlPoint0Format_VA, index_2 + 1u);
		point_name = g_eax;
		edx = g_edx;
		edx = NodeSetName(edx, handle_2, point_name);
		return edx;
	}
	g_edx = edx;
	x86_call(vcFormat_entry, 0x0003B7BCu, 2, PathNodeControlPoint00Format_VA, index_2 + 1u);
	point_name = g_eax;
	edx = g_edx;
	edx = NodeSetName(edx, handle_2, point_name);
	return edx;
}

/* Not a function: the return of PathNodeNamePoint, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void PathNodeFormatMessageReturn(void)
{
}

typedef volatile struct
{
	uint8_t gap_0[12];
	union { uint32_t u; float f; } at_C[2];
	uint32_t at_14;
	union { uint32_t u; float f; } at_18[2];
} GameObjectGetPathPointAtFraction_Locals;

/* Writes the point a fraction of the way along a path, measured by its length. */
void GameObjectGetPathPointAtFraction(uint32_t path_handle, uint32_t position, uint32_t fraction)
{
	GameObjectGetPathPointAtFraction_Locals *local = NULL;
	uint32_t delta = 0, delta_2 = 0, direction = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, last_index = 0, last_index_2 = 0, next_point = 0, next_point_2 = 0, path_node = 0, path_node_2 = 0, point_count = 0, point_offset = 0, segment = 0, segment_start = 0, segment_start_2 = 0, this_point = 0, this_point_2 = 0, vector3 = 0;
	uint32_t position_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (GameObjectGetPathPointAtFraction_Locals *)XBOX_PTR(frame);
	position_2 = position;
	if (path_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_handle, &path_node, &ignored, &ignored_2);
		path_node_2 = path_node;
	}
	else
		path_node_2 = GameObjectLastObject;
	if (path_node_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	i = 0u;
	last_index = PathNode_point_count(path_node_2) - 1u;
	local->at_18[1].u = 0u;
	if ((int32_t)last_index > 0)
	{
		point_offset = 0u;
		do
		{
			segment_start = PathNode_points(path_node_2) + point_offset;
			local->at_18[0].u = segment_start + 0x20u;
			local->at_14 = segment_start;
			this_point_2 = local->at_14;
			next_point = local->at_18[0].u;
			f0 = x87_round((double)Vector3_x(this_point_2) - (double)Vector3_x(next_point));
			f1 = x87_round((double)Vector3_y(this_point_2) - (double)Vector3_y(next_point));
			f2 = x87_round((double)Vector3_z(this_point_2) - (double)Vector3_z(next_point));
			local->at_C[1].f = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
			i++;
			point_offset += 0x20u;
			last_index = PathNode_point_count(path_node_2) - 1u;
			local->at_18[1].f = (float)x87_round(x87_float(local->at_C[1].u) + x87_float(local->at_18[1].u));
		} while ((int32_t)i < (int32_t)last_index);
	}
	segment = 0u;
	last_index_2 = PathNode_point_count(path_node_2) - 1u;
	local->at_18[0].f = (float)x87_round(x87_float(local->at_18[1].u) * x87_float(fraction));
	local->at_18[1].u = 0u;
	if ((int32_t)last_index_2 <= 0)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	point_offset = 0u;
	for (;;)
	{
		segment_start = PathNode_points(path_node_2) + point_offset;
		local->at_C[1].u = segment_start + 0x20u;
		local->at_14 = segment_start;
		this_point_2 = local->at_14;
		next_point = local->at_C[1].u;
		f0 = x87_round((double)Vector3_x(this_point_2) - (double)Vector3_x(next_point));
		f1 = x87_round((double)Vector3_y(this_point_2) - (double)Vector3_y(next_point));
		f2 = x87_round((double)Vector3_z(this_point_2) - (double)Vector3_z(next_point));
		local->at_C[0].f = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		f0 = x87_round(x87_float(local->at_C[0].u) + x87_float(local->at_18[1].u));
		if (f0 > x87_float(local->at_18[0].u))
			break;
		point_count = PathNode_point_count(path_node_2);
		local->at_18[1].f = (float)f0;
		segment++;
		point_offset += 0x20u;
		if ((int32_t)(point_count - 1u) <= (int32_t)segment)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
	}
	segment = segment << 5;
	segment_start = PathNode_points(path_node_2) + segment;
	local->at_C[1].u = segment_start;
	local->at_14 = segment_start + 0x20u;
	local->at_C[0].u = frame;
	next_point_2 = local->at_14;
	this_point = local->at_C[1].u;
	delta = local->at_C[0].u;
	y = x87_round((double)Vector3_y(next_point_2) - (double)Vector3_y(this_point));
	t1 = x87_round((double)Vector3_z(next_point_2) - (double)Vector3_z(this_point));
	Vector3_x(delta) = (float)x87_round((double)Vector3_x(next_point_2) - (double)Vector3_x(this_point));
	Vector3_y(delta) = (float)y;
	Vector3_z(delta) = (float)t1;
	local->at_C[0].u = frame;
	delta_2 = local->at_C[0].u;
	t2 = x87_round((double)Vector3_z(delta_2) * (double)Vector3_z(delta_2));
	f0 = x87_round(t2 + x87_round(x87_round((double)Vector3_y(delta_2) * (double)Vector3_y(delta_2)) + x87_round((double)Vector3_x(delta_2) * (double)Vector3_x(delta_2))));
	if (0.0f >= f0)
	{
		local->at_C[1].f = (float)f0;
		segment_start_2 = PathNode_points(path_node_2) + segment;
		local->at_C[0].f = (float)x87_round(x87_float(local->at_18[0].u) - x87_float(local->at_18[1].u));
		local->at_14 = frame;
		local->at_C[1].u = segment_start_2;
		direction = local->at_14;
		segment_start_2 = local->at_C[1].u;
		vector3 = position_2;
		t3 = x87_round((double)Vector3_z(direction) * x87_float(local->at_C[0].u));
		t4 = x87_round(x87_round((double)Vector3_x(direction) * x87_float(local->at_C[0].u)) + (double)Vector3_x(PathPoint_position_VA(segment_start_2)));
		t5 = x87_round(x87_round((double)Vector3_y(direction) * x87_float(local->at_C[0].u)) + (double)Vector3_y(PathPoint_position_VA(segment_start_2)));
		Vector3_z(vector3) = (float)x87_round(t3 + (double)Vector3_z(PathPoint_position_VA(segment_start_2)));
		Vector3_x(vector3) = (float)t4;
		Vector3_y(vector3) = (float)t5;
		g_esp = g_esp + 0x24u;
		return;
	}
	f0 = x87_round(sqrt(f0));
	f1 = x87_round(1.0 / f0);
	f3 = f1;
	t6 = x87_round((double)Vector3_z(delta_2) * f3);
	t7 = x87_round((double)Vector3_y(delta_2) * f1);
	t8 = x87_round(f3 * (double)Vector3_x(delta_2));
	Vector3_z(delta_2) = (float)t6;
	Vector3_y(delta_2) = (float)t7;
	Vector3_x(delta_2) = (float)t8;
	local->at_C[1].f = (float)f0;
	segment_start_2 = PathNode_points(path_node_2) + segment;
	local->at_C[0].f = (float)x87_round(x87_float(local->at_18[0].u) - x87_float(local->at_18[1].u));
	local->at_14 = frame;
	local->at_C[1].u = segment_start_2;
	direction = local->at_14;
	segment_start_2 = local->at_C[1].u;
	vector3 = position_2;
	t3 = x87_round((double)Vector3_z(direction) * x87_float(local->at_C[0].u));
	t4 = x87_round(x87_round((double)Vector3_x(direction) * x87_float(local->at_C[0].u)) + (double)Vector3_x(PathPoint_position_VA(segment_start_2)));
	t5 = x87_round(x87_round((double)Vector3_y(direction) * x87_float(local->at_C[0].u)) + (double)Vector3_y(PathPoint_position_VA(segment_start_2)));
	Vector3_z(vector3) = (float)x87_round(t3 + (double)Vector3_z(PathPoint_position_VA(segment_start_2)));
	Vector3_x(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t5;
	g_esp = g_esp + 0x24u;
}

/* Writes the way a path heads at a fraction of its length, as a unit vector. */
void PathGetDirectionAtDistance(uint32_t path_handle, uint32_t direction, uint32_t fraction)
{
	uint32_t i = 0, ignored = 0, ignored_2 = 0, next_point = 0, next_point_2 = 0, path_node = 0, path_node_2 = 0, point = 0, point_2 = 0, point_3 = 0, point_offset = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, direction_2 = 0;
	float stack_C = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	direction_2 = direction;
	if (path_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_handle, &path_node, &ignored, &ignored_2);
		path_node_2 = path_node;
	}
	else
		path_node_2 = GameObjectLastObject;
	i = 0u;
	stack = 0u;
	if ((int32_t)(PathNode_point_count(path_node_2) - 1u) > 0)
	{
		point_offset = 0u;
		do
		{
			point = PathNode_points(path_node_2) + point_offset;
			point_3 = point;
			next_point = point + 0x20u;
			f0 = x87_round((double)Vector3_x(PathPoint_position_VA(point_3)) - (double)Vector3_x(next_point));
			f1 = x87_round((double)Vector3_y(PathPoint_position_VA(point_3)) - (double)Vector3_y(next_point));
			f2 = x87_round((double)Vector3_z(PathPoint_position_VA(point_3)) - (double)Vector3_z(next_point));
			point_offset += 0x20u;
			i++;
			stack = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) + x87_float(stack)));
		} while ((int32_t)i < (int32_t)(PathNode_point_count(path_node_2) - 1u));
	}
	i = 0u;
	stack_C = (float)x87_round(x87_float(stack) * x87_float(fraction));
	stack = 0u;
	if ((int32_t)(PathNode_point_count(path_node_2) - 1u) <= 0)
		return;
	point_offset = 0u;
	for (;;)
	{
		point = PathNode_points(path_node_2) + point_offset;
		point_3 = point;
		next_point = point + 0x20u;
		f0 = x87_round((double)Vector3_x(PathPoint_position_VA(point_3)) - (double)Vector3_x(next_point));
		f1 = x87_round((double)Vector3_y(PathPoint_position_VA(point_3)) - (double)Vector3_y(next_point));
		f2 = x87_round((double)Vector3_z(PathPoint_position_VA(point_3)) - (double)Vector3_z(next_point));
		f0 = x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) + x87_float(stack));
		if (f0 > stack_C)
			break;
		stack = float_to_bits((float)f0);
		point_offset += 0x20u;
		i++;
		if ((int32_t)(PathNode_point_count(path_node_2) - 1u) <= (int32_t)i)
			return;
	}
	point = (i << 5) + PathNode_points(path_node_2);
	next_point_2 = point + 0x20u;
	point_2 = point;
	vector3 = direction_2;
	y = x87_round((double)Vector3_y(next_point_2) - (double)Vector3_y(PathPoint_position_VA(point_2)));
	t1 = x87_round((double)Vector3_z(next_point_2) - (double)Vector3_z(PathPoint_position_VA(point_2)));
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(next_point_2) - (double)Vector3_x(PathPoint_position_VA(point_2)));
	Vector3_y(vector3) = (float)y;
	Vector3_z(vector3) = (float)t1;
	vector3_2 = direction_2;
	f0 = x87_round(x87_round((double)Vector3_z(vector3_2) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3_2) * (double)Vector3_x(vector3_2))));
	if (!(0.0f >= f0))
	{
		f1 = x87_round(1.0 / x87_round(sqrt(f0)));
		f3 = f1;
		t2 = x87_round((double)Vector3_y(vector3_2) * f1);
		t3 = x87_round(f3 * (double)Vector3_x(vector3_2));
		Vector3_z(vector3_2) = (float)x87_round((double)Vector3_z(vector3_2) * f3);
		Vector3_y(vector3_2) = (float)t2;
		Vector3_x(vector3_2) = (float)t3;
	}
}

typedef volatile struct
{
	uint8_t gap_0[64];
	uint32_t handle;
	uint32_t at_44;
	float at_48[2];
	uint32_t at_50[9];
} PathNodeCreatePointNode_Locals;

/* In the editor, makes the PointNode that marks one point of a path. */
uint32_t PathNodeCreatePointNode(uint32_t handle, uint32_t node, uint32_t index)
{
	PathNodeCreatePointNode_Locals *local = NULL;
	uint32_t edx = 0, frame = 0, ignored = 0, index_2 = 0, object_handle = 0, object_handle_3 = 0, point = 0, point_name = 0, point_offset = 0, points = 0;
	uint32_t node_2 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (PathNodeCreatePointNode_Locals *)XBOX_PTR(frame);
	node_2 = node;
	edx = node;
	if (edx != 0u && EditorModeOn != 0u)
	{
		index_2 = index;
		x86_rep_stos32(frame, 0u, 0x20u);
		points = MEM32(edx + 0xD8u);
		local->handle = handle;
		local->at_50[0] = 0x3F800000u;
		local->at_50[1] = 0u;
		local->at_50[2] = 0u;
		local->at_50[3] = 0u;
		local->at_50[4] = 0x3F800000u;
		local->at_50[5] = 0u;
		local->at_50[6] = 0u;
		local->at_50[7] = 0u;
		local->at_50[8] = 0x3F800000u;
		point_offset = index_2 << 5;
		point = points + point_offset;
		local->at_44 = MEM32(points + point_offset);
		local->at_48[0] = Vector3_y(PathPoint_position_VA(point));
		local->at_48[1] = Vector3_z(PathPoint_position_VA(point));
		point_name = x86_call(vcFormat_entry, 0x0003BC8Cu, 2, PathNodeControlPointFormat_VA, index_2 + 1u);
		x86_call(crt_strncpy, 0x0003BC9Au, 3, frame, point_name, 0x40u);
		GameObjectCreate(0xBu, 0xAu, frame, 0x80u, &object_handle, &ignored, &edx);
		object_handle_3 = object_handle;
		edx = PointNodeSetPathPoint(edx, object_handle_3, index_2);
		if (object_handle_3 != 0u)
		{
			edx = GameObjectMoveTo(edx, object_handle_3, MEM32(node_2 + 0xD8u) + point_offset);
			edx = PathNodeNamePoint(edx, object_handle_3, index_2);
		}
	}
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Makes the PointNodes of all of a path's points, in the editor or for a path hung under a player's or
   an entity's stand-in. */
uint32_t PathNodeCreatePointNodes(uint32_t handle, uint32_t path_node)
{
	uint32_t i = 0, ignored = 0, node_handle = 0, node_handle_3 = 0, result = 0, target_class = 0;

	node_handle = NodeFindSelfOrAncestorOfType(handle, 1u);
	node_handle_3 = node_handle;
	if (node_handle_3 != 0u)
	{
		PlayerStandInEntityNodeGetObject(node_handle_3, &target_class, &ignored);
		target_class = ((int32_t)target_class >> 18) & 0x1Fu;
		if (target_class != 2u && target_class != 1u)
			node_handle_3 = 0u;
	}
	result = EditorModeOn;
	if (result != 0u || node_handle_3 != 0u)
	{
		result = PathNode_point_count(path_node);
		i = 0u;
		if ((int32_t)result > 0)
		{
			do
			{
				PathNodeCreatePointNode(handle, path_node, i);
				result = PathNode_point_count(path_node);
				i++;
			} while ((int32_t)i < (int32_t)result);
		}
	}
	return result;
}

/* A PathNode's start: installs its update and, unless the node comes from a file, gives it room for ten
   points, its default speed and width and its points' PointNodes. */
uint32_t PathInitialize(uint32_t node, uint32_t handle, uint32_t data, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, edx = 0, handle_2 = 0, path_node = 0, points = 0, result = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	handle_2 = handle;
	path_node = node;
	edx = NodeInitFromStart(handle_2, data);
	ebp = 1u;
	Node_flags(path_node) |= 0x142u;
	Node_state(path_node) = 1;
	GameObjectEntry_update(entry_2) = PathNodeAdvance_VA;
	result = NodeStart_argument(data);
	if (result == 0xFFFFFFFFu)
		return result;
	PathNode_point_capacity(path_node) = 0xA;
	g_edx = edx;
	x86_call(crt_malloc, 0x0003BD93u, 1, 0x140u);
	points = g_eax;
	PathNode_points(path_node) = points;
	eax = 0u;
	PathNode_point_count(path_node) = 0;
	PathNode_speed(path_node) = 0.005f;
	MEM32(path_node + 0xECu) = 0x41F00000u;
	PathNode_start_fraction(path_node) = 0.0f;
	PathNode_turn_along(path_node) = ebp;
	PathNode_fraction(path_node) = 0.0f;
	PathNode_direction(path_node) = ebp;
	PathNode_follow_terrain(path_node) = 0u;
	PathNode_loaded_at(path_node) = vcGameTime;
	PathNode_unused_word_100(path_node) = 0u;
	PathNode_width(path_node) = 1e+01;
	PathNode_unused_word_108(path_node) = 0u;
	if (NodeStart_argument(data) != ebp)
	{
		PathNode_flags(path_node) = eax;
		result = PathNodeCreatePointNodes(handle_2, path_node);
		return result;
	}
	PathNode_flags(path_node) |= ebp;
	Node_position(path_node)[0] = 0.0f;
	Node_position(path_node)[1] = 0.0f;
	Node_position(path_node)[2] = 0.0f;
	PathNode_unused_word_100(path_node) = NodeStart_object(data);
	return PathNodeCreatePointNodes(handle_2, path_node);
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C;
	float at_10[2];
	uint8_t gap_18[12];
	uint32_t at_24[3];
} PathNodeDraw_Locals;

/* Draws a path in the editor: what is under it, each of its stretches and, unless its flags say not, a
   line half its width to each side. */
uint32_t PathNodeDraw(uint32_t object_handle, uint32_t node, uint32_t draw_data)
{
	PathNodeDraw_Locals *local = NULL;
	uint32_t centre = 0, data = 0, edge = 0, frame = 0, ignored = 0, ignored_2 = 0, next_centre = 0, next_edge = 0, point = 0, point_offset = 0, point_ptr = 0, point_record = 0, point_x = 0, points = 0, result = 0, segment = 0, segment_end = 0, segment_start = 0, segment_start_2 = 0, side = 0;
	uint32_t stack_58 = 0;
	float stack = 0, stack_4C = 0, stack_5C = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (PathNodeDraw_Locals *)XBOX_PTR(frame);
	data = draw_data;
	local->at_24[0] = 0u;
	local->at_24[1] = 0x3F800000u;
	local->at_24[2] = 0u;
	GameObjectSendMessageToChildren(object_handle, data, &result, &ignored);
	result = (result & ~0xFFu) | ((uint8_t)PathNode_flags(node));
	if ((result & 1u) == 0u)
	{
		point_offset = 0u;
		stack_5C = (float)x87_round((double)PathNode_width(node) * 0.5);
		stack_58 = 0u;
		if ((int32_t)(PathNode_point_count(node) - 1u) <= 0)
		{
			g_esp = g_esp + 0x3Cu;
			return result;
		}
		do
		{
			point = PathNode_points(node) + point_offset;
			LineVerticesDrawTransformed(point, point + 0x20u, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored);
			if (stack_5C > 0.0f)
			{
				segment_start = PathNode_points(node) + point_offset;
				segment_start_2 = segment_start;
				segment_end = segment_start + 0x20u;
				segment = frame + 0x30u;
				y = x87_round((double)Vector3_y(PathPoint_position_VA(segment_start_2)) - (double)Vector3_y(segment_end));
				t1 = x87_round((double)Vector3_z(PathPoint_position_VA(segment_start_2)) - (double)Vector3_z(segment_end));
				Vector3_x(segment) = (float)x87_round((double)Vector3_x(PathPoint_position_VA(segment_start_2)) - (double)Vector3_x(segment_end));
				Vector3_y(segment) = (float)y;
				Vector3_z(segment) = (float)t1;
				Vector3BuildBasis(frame + 0x30u, frame + 0x24u, frame + 0x18u);
				point_ptr = PathNode_points(node);
				point_x = MEM32(point_ptr + point_offset);
				point_ptr += point_offset;
				local->at_C = point_x;
				local->at_10[0] = Vector3_y(PathPoint_position_VA(point_ptr));
				local->at_10[1] = Vector3_z(PathPoint_position_VA(point_ptr));
				side = frame + 0x18u;
				centre = frame + 0xCu;
				edge = frame + 0xCu;
				t2 = x87_round(x87_round((double)Vector3_x(side) * stack_5C) + (double)Vector3_x(centre));
				t3 = x87_round(x87_round((double)Vector3_y(side) * stack_5C) + (double)Vector3_y(centre));
				Vector3_z(edge) = (float)x87_round(x87_round((double)Vector3_z(side) * stack_5C) + (double)Vector3_z(centre));
				Vector3_x(edge) = (float)t2;
				Vector3_y(edge) = (float)t3;
				points = PathNode_points(node);
				point_record = points + point_offset;
				local->at_0[0] = MEM32(points + point_offset + 0x20u);
				local->at_0[1] = MEM32(point_record + 0x24u);
				local->at_0[2] = MEM32(point_record + 0x28u);
				side = frame + 0x18u;
				next_centre = frame;
				next_edge = frame;
				t4 = x87_round(x87_round((double)Vector3_x(side) * stack_5C) + (double)Vector3_x(next_centre));
				t5 = x87_round(x87_round((double)Vector3_y(side) * stack_5C) + (double)Vector3_y(next_centre));
				Vector3_z(next_edge) = (float)x87_round(x87_round((double)Vector3_z(side) * stack_5C) + (double)Vector3_z(next_centre));
				Vector3_x(next_edge) = (float)t4;
				Vector3_y(next_edge) = (float)t5;
				LineVerticesDrawTransformed(frame + 0xCu, frame, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored);
				point_ptr = PathNode_points(node);
				f0 = -stack_5C;
				point_x = MEM32(point_ptr + point_offset);
				stack_4C = (float)f0;
				point_ptr += point_offset;
				local->at_C = point_x;
				local->at_10[0] = Vector3_y(PathPoint_position_VA(point_ptr));
				local->at_10[1] = Vector3_z(PathPoint_position_VA(point_ptr));
				side = frame + 0x18u;
				centre = frame + 0xCu;
				edge = frame + 0xCu;
				t6 = x87_round(x87_round((double)Vector3_x(side) * stack_4C) + (double)Vector3_x(centre));
				t7 = x87_round(x87_round((double)Vector3_y(side) * stack_4C) + (double)Vector3_y(centre));
				Vector3_z(edge) = (float)x87_round(x87_round((double)Vector3_z(side) * stack_4C) + (double)Vector3_z(centre));
				Vector3_x(edge) = (float)t6;
				Vector3_y(edge) = (float)t7;
				points = PathNode_points(node);
				point_record = points + point_offset;
				local->at_0[0] = MEM32(points + point_offset + 0x20u);
				local->at_0[1] = MEM32(point_record + 0x24u);
				local->at_0[2] = MEM32(point_record + 0x28u);
				stack = (float)f0;
				side = frame + 0x18u;
				next_centre = frame;
				next_edge = frame;
				t8 = x87_round(x87_round((double)Vector3_x(side) * stack) + (double)Vector3_x(next_centre));
				t9 = x87_round(x87_round((double)Vector3_y(side) * stack) + (double)Vector3_y(next_centre));
				Vector3_z(next_edge) = (float)x87_round(x87_round((double)Vector3_z(side) * stack) + (double)Vector3_z(next_centre));
				Vector3_x(next_edge) = (float)t8;
				Vector3_y(next_edge) = (float)t9;
				LineVerticesDrawTransformed(frame + 0xCu, frame, 0xFF00B400u, 0u, 0u, &ignored_2, &ignored);
			}
			result = stack_58 + 1u;
			point_offset += 0x20u;
			stack_58 = result;
		} while ((int32_t)result < (int32_t)(PathNode_point_count(node) - 1u));
	}
	g_esp = g_esp + 0x3Cu;
	return result;
}

/* The PathNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PathNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, object_handle = 0, path_node = 0, points = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
			path_node = object_2;
			points = PathNode_points(path_node);
			g_edx = points;
			x86_call(crt_free, 0x0003C21Eu, 1, points);
			PathNode_points(path_node) = 0u;
			return 1u;
		}
		object_handle = handle;
		PathNodeDraw(object_handle, object_2, data);
		return 1u;
	}
	node = object;
	game_object_entry_2 = game_object_entry;
	PathInitialize(node, handle, data, game_object_entry_2);
	return 1u;
}

/* Not a function: the end of PathNode_StateMachine's switch: a return. Nothing calls it. */
uint32_t PathNode_StateMachineTail(uint32_t eax)
{
	return eax;
}

/* Reads an object of the PathNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PathNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t capacity_ptr = 0, count_ptr = 0, edx = 0, file_2 = 0, handle_3 = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, new_points = 0, node_handle = 0, object = 0, old_points = 0, path_node = 0, point_count = 0, point_offset = 0, point_offset_2 = 0, version_2 = 0;
	uint32_t node_handle_2 = 0, stack = 0, version_3 = 0;

	version_3 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle == 0u)
		return node_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		path_node = object;
	}
	else
		path_node = GameObjectLastObject;
	count_ptr = path_node + 0xD0u;
	vcFileReadU32(file_2, count_ptr);
	capacity_ptr = path_node + 0xD4u;
	vcFileReadU32(file_2, capacity_ptr);
	edx = g_edx;
	old_points = PathNode_points(path_node);
	if (old_points != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0003C2B8u, 1, old_points);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_malloc, 0x0003C2C6u, 1, MEM32(capacity_ptr) << 5);
	new_points = g_eax;
	PathNode_points(path_node) = new_points;
	i_2 = 0u;
	if ((int32_t)MEM32(count_ptr) > 0)
	{
		stack = i_2;
		do
		{
			FileReadTriples(file_2, PathNode_points(path_node) + stack, 1u, &ignored_3, &ignored_2);
			i_2++;
			stack = stack + 0x20u;
		} while ((int32_t)i_2 < (int32_t)MEM32(count_ptr));
	}
	vcFileReadU32(file_2, path_node + 0xDCu);
	vcFileReadU32(file_2, path_node + 0xE8u);
	vcFileReadU32(file_2, path_node + 0xE0u);
	vcFileReadU32(file_2, path_node + 0xE4u);
	vcFileReadU32(file_2, path_node + 0xECu);
	vcFileReadU32(file_2, path_node + 0xF0u);
	vcFileReadU32(file_2, path_node + 0xF4u);
	version_2 = version_3;
	if ((int32_t)version_2 > 1)
		vcFileReadU32(file_2, path_node + 0xFCu);
	if ((int32_t)version_2 <= 2)
		PathNode_unused_word_100(path_node) = 0x96u;
	else
		vcFileReadU32(file_2, path_node + 0x100u);
	if ((int32_t)version_2 <= 3)
	{
		point_count = MEM32(count_ptr);
		i = 0u;
		PathNode_width(path_node) = 1e+02;
		if ((int32_t)point_count <= 0)
		{
			if ((int32_t)version_2 < 1)
				GameObjectDestroyChildren(node_handle_2);
			handle_3 = node_handle_2;
			PathNodeCreatePointNodes(handle_3, path_node);
			PathNode_loaded_at(path_node) = vcGameTime;
			return handle_3;
		}
		point_offset = 0u;
		edx = 0x3F800000u;
		do
		{
			MEM32(point_offset + PathNode_points(path_node) + 0xCu) = edx;
			MEM32(point_offset + PathNode_points(path_node) + 0x10u) = edx;
			point_offset += 0x20u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(count_ptr));
	}
	else
	{
		vcFileReadU32(file_2, path_node + 0x104u);
		point_offset_2 = 0u;
		stack = 0u;
		if ((int32_t)MEM32(count_ptr) > 0)
		{
			do
			{
				vcFileReadU32(file_2, point_offset_2 + PathNode_points(path_node) + 0xCu);
				vcFileReadU32(file_2, point_offset_2 + PathNode_points(path_node) + 0x10u);
				point_offset_2 += 0x20u;
				index = stack + 1u;
				stack = index;
			} while ((int32_t)index < (int32_t)MEM32(count_ptr));
		}
		version_2 = version_3;
	}
	if ((int32_t)version_2 < 1)
		GameObjectDestroyChildren(node_handle_2);
	handle_3 = node_handle_2;
	PathNodeCreatePointNodes(handle_3, path_node);
	PathNode_loaded_at(path_node) = vcGameTime;
	return handle_3;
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
uint32_t PathNodeAddPoint(uint32_t edx, uint32_t node_handle, uint32_t position)
{
	uint8_t capacity_words = 0;
	uint32_t capacity_words_2 = 0, current = 0, grown = 0, grown_2 = 0, grown_3 = 0, ignored = 0, path_node = 0, path_node_handle = 0, point_capacity = 0, point_count = 0, points = 0, vector3 = 0;
	uint32_t node_handle_2 = 0;

	node_handle_2 = node_handle;
	path_node_handle = node_handle;
	if (path_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_node_handle, &current, &ignored, &edx);
		path_node = current;
	}
	else
		path_node = GameObjectLastObject;
	point_count = PathNode_point_count(path_node);
	if ((int32_t)point_count >= 0x3E7)
		return edx;
	point_capacity = PathNode_point_capacity(path_node);
	if ((int32_t)point_capacity <= (int32_t)point_count)
	{
		g_edx = edx;
		x86_call(crt_malloc, 0x0003C53Cu, 1, (point_capacity + 5u) << 5);
		grown = g_eax;
		edx = g_edx;
		points = PathNode_points(path_node);
		capacity_words_2 = (uint32_t)PathNode_point_capacity(path_node) << 5;
		grown_2 = grown;
		capacity_words = (uint8_t)capacity_words_2;
		capacity_words_2 = capacity_words_2 >> 2;
		grown_3 = grown_2;
		x86_rep_movs32(grown_3, points, capacity_words_2);
		x86_rep_movs8(grown_3 + capacity_words_2 * 4u, points + capacity_words_2 * 4u, 0u);
		g_edx = edx;
		x86_call(crt_free, 0x0003C569u, 1, PathNode_points(path_node));
		point_capacity = PathNode_point_capacity(path_node);
		path_node_handle = node_handle_2;
		PathNode_points(path_node) = grown_2;
		PathNode_point_capacity(path_node) = point_capacity + 5u;
	}
	vector3 = position;
	MEMF(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node)) = Vector3_x(vector3);
	MEMF(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 4u) = Vector3_y(vector3);
	MEMF(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 8u) = Vector3_z(vector3);
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 0xCu) = 0x3F800000u;
	MEM32(((uint32_t)PathNode_point_count(path_node) << 5) + PathNode_points(path_node) + 0x10u) = 0x3F800000u;
	edx = PathNodeCreatePointNode(path_node_handle, path_node, PathNode_point_count(path_node));
	PathNode_point_count(path_node)++;
	return edx;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8[4];
	uint32_t at_18[3];
	uint32_t at_24[3];
	uint32_t at_30[3];
	uint8_t gap_3C[4];
	float height;
	uint8_t gap_44[4];
	float at_48[3];
	uint32_t at_54[3];
	uint32_t at_60;
	uint32_t normal_x;
	uint32_t tangent_x;
	uint32_t right_y;
	uint32_t normal_y;
	uint32_t tangent_y;
	uint32_t right_z;
	uint32_t normal_z;
	uint32_t tangent_z;
} LinkNodeMoveAlongPath_Locals;

/* Places an object at a fraction of a PathNode's length, on the ground and turned along the path when
   the PathNode asks; nothing while the path node is off. */
uint32_t LinkNodeMoveAlongPath(uint32_t path_handle, uint32_t parent_handle, uint32_t fraction)
{
	LinkNodeMoveAlongPath_Locals *local = NULL;
	uint32_t direction = 0, fraction_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, normal = 0, normal_x = 0, normal_y = 0, normal_z = 0, path_node = 0, path_node_2 = 0, path_node_handle = 0, result = 0, reversed = 0, right = 0, right_2 = 0, right_y = 0, right_z = 0, tangent = 0, tangent_2 = 0, tangent_x = 0, tangent_y = 0, tangent_z = 0, up = 0;
	uint32_t parent_handle_2 = 0;
	double height = 0, x = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (LinkNodeMoveAlongPath_Locals *)XBOX_PTR(frame);
	parent_handle_2 = parent_handle;
	path_node_handle = path_handle;
	if (path_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_node_handle, &path_node, &ignored, &ignored_2);
		path_node_2 = path_node;
	}
	else
		path_node_2 = GameObjectLastObject;
	result = parent_handle;
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		node = result;
	}
	else
		node = GameObjectLastObject;
	local->at_8[0] = 0u;
	local->at_4 = 0u;
	local->at_0 = 0u;
	if (node == 0u)
	{
		g_esp = g_esp + 0x84u;
		return result;
	}
	if ((uint32_t)Node_state(path_node_2) == 2u)
	{
		result = EditorModeOn;
		if (result == 0u)
		{
			g_esp = g_esp + 0x84u;
			return result;
		}
	}
	fraction_2 = fraction;
	GameObjectGetPathPointAtFraction(path_node_handle, frame + 0x3Cu, fraction_2);
	if (PathNode_follow_terrain(path_node_2) != 0u)
	{
		LevelTerrainGetHeight(frame + 0x3Cu, &ignored_3, &fraction_2, &path_node_2, &height);
		if (height != -1.0)
			local->height = (float)height;
	}
	if (PathNode_turn_along(path_node_2) == 0u)
	{
		local->at_48[0] = (float)x87_round(x87_float(local->at_8[0]) - (double)Node_rotation_angles(node)[0]);
		local->at_48[1] = (float)x87_round(x87_float(local->at_4) - (double)Node_rotation_angles(node)[1]);
		local->at_48[2] = (float)x87_round(x87_float(local->at_0) - (double)Node_rotation_angles(node)[2]);
		result = GameObjectSetPlacement(parent_handle_2, frame + 0x48u, frame + 0x3Cu);
		g_esp = g_esp + 0x84u;
		return result;
	}
	PathGetDirectionAtDistance(path_node_handle, frame + 0x18u, fraction_2);
	direction = PathNode_direction(path_node_2);
	local->at_54[0] = 0u;
	local->at_54[1] = 0x3F800000u;
	local->at_54[2] = 0u;
	if (direction == 0xFFFFFFFFu)
	{
		local->at_8[1] = 0xBF800000u;
		local->at_8[3] = frame + 0x18u;
		local->at_8[2] = frame + 0x18u;
		tangent_2 = local->at_8[3];
		reversed = local->at_8[2];
		y = x87_round((double)Vector3_y(tangent_2) * x87_float(local->at_8[1]));
		t1 = x87_round((double)Vector3_z(tangent_2) * x87_float(local->at_8[1]));
		Vector3_x(reversed) = (float)x87_round((double)Vector3_x(tangent_2) * x87_float(local->at_8[1]));
		Vector3_y(reversed) = (float)y;
		Vector3_z(reversed) = (float)t1;
	}
	local->at_8[2] = frame + 0x54u;
	local->at_8[1] = frame + 0x18u;
	local->at_8[3] = frame + 0x24u;
	tangent_2 = local->at_8[1];
	up = local->at_8[2];
	right = local->at_8[3];
	x = x87_round(x87_round((double)Vector3_y(tangent_2) * (double)Vector3_z(up)) - x87_round((double)Vector3_z(tangent_2) * (double)Vector3_y(up)));
	y = x87_round(x87_round((double)Vector3_z(tangent_2) * (double)Vector3_x(up)) - x87_round((double)Vector3_x(tangent_2) * (double)Vector3_z(up)));
	Vector3_z(right) = (float)x87_round(x87_round((double)Vector3_x(tangent_2) * (double)Vector3_y(up)) - x87_round((double)Vector3_y(tangent_2) * (double)Vector3_x(up)));
	Vector3_y(right) = (float)y;
	Vector3_x(right) = (float)x;
	local->at_8[2] = frame + 0x18u;
	local->at_8[1] = frame + 0x24u;
	local->at_8[3] = frame + 0x30u;
	right_2 = local->at_8[1];
	tangent = local->at_8[2];
	normal = local->at_8[3];
	x = x87_round(x87_round((double)Vector3_y(right_2) * (double)Vector3_z(tangent)) - x87_round((double)Vector3_z(right_2) * (double)Vector3_y(tangent)));
	y = x87_round(x87_round((double)Vector3_z(right_2) * (double)Vector3_x(tangent)) - x87_round((double)Vector3_x(right_2) * (double)Vector3_z(tangent)));
	Vector3_z(normal) = (float)x87_round(x87_round((double)Vector3_x(right_2) * (double)Vector3_y(tangent)) - x87_round((double)Vector3_y(right_2) * (double)Vector3_x(tangent)));
	Vector3_y(normal) = (float)y;
	Vector3_x(normal) = (float)x;
	normal_x = local->at_30[0];
	tangent_x = local->at_18[0];
	local->at_60 = local->at_24[0];
	right_y = local->at_24[1];
	local->normal_x = normal_x;
	normal_y = local->at_30[1];
	local->right_y = right_y;
	right_z = local->at_24[2];
	local->tangent_x = tangent_x;
	tangent_y = local->at_18[1];
	local->normal_y = normal_y;
	normal_z = local->at_30[2];
	local->right_z = right_z;
	local->tangent_y = tangent_y;
	tangent_z = local->at_18[2];
	local->normal_z = normal_z;
	local->tangent_z = tangent_z;
	MatrixGetHeadingPitchRoll(frame + 0x60u, frame + 8u, frame + 4u, frame);
	local->at_48[0] = (float)x87_round(x87_float(local->at_8[0]) - (double)Node_rotation_angles(node)[0]);
	local->at_48[1] = (float)x87_round(x87_float(local->at_4) - (double)Node_rotation_angles(node)[1]);
	local->at_48[2] = (float)x87_round(x87_float(local->at_0) - (double)Node_rotation_angles(node)[2]);
	result = GameObjectSetPlacement(parent_handle_2, frame + 0x48u, frame + 0x3Cu);
	g_esp = g_esp + 0x84u;
	return result;
}

/* The index-th stand-in node that carries a Player; 0 for none. */
uint32_t PlayerStandInEntityNodeFindNthPlayer(uint32_t index)
{
	uint32_t carried_object = 0, family_count = 0, i = 0, ignored = 0, players_found = 0, stand_in = 0, stand_in_family = 0;
	uint32_t players_found_2 = 0, index_2 = 0;

	index_2 = index;
	stand_in_family = GameObjectFamily_types(GameObjectFamilies(11))[1];
	family_count = GameObjectType_entries_made(stand_in_family);
	i = 0u;
	players_found_2 = 0u;
	if ((int32_t)family_count <= 0)
		return 0u;
	for (;;)
	{
		stand_in = MEM32((GameObjectType_size(stand_in_family) + 0x1Cu) * i + GameObjectType_entries(stand_in_family));
		if ((int32_t)(stand_in & 0x7F800000u) > 0)
		{
			PlayerStandInEntityNodeGetObject(stand_in, &carried_object, &ignored);
			if ((carried_object & 0x7C0000u) == 0x40000u)
			{
				players_found = players_found_2;
				if (players_found == index_2)
					break;
				players_found_2 = players_found + 1u;
			}
		}
		i++;
		if ((int32_t)family_count <= (int32_t)i)
			return 0u;
	}
	return stand_in;
}

typedef volatile struct
{
	float at_0[3];
	float rotation_angles[3];
	uint32_t at_18;
} PlayerStandInEntityNodeCreateItem_Locals;

/* Makes the Item a stand-in node carries, at its position and rotation_angles. */
uint32_t PlayerStandInEntityNodeCreateItem(uint32_t handle, uint32_t type)
{
	PlayerStandInEntityNodeCreateItem_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (PlayerStandInEntityNodeCreateItem_Locals *)XBOX_PTR(frame);
	if (handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(frame, 0u, 7u);
	local->at_18 = 0u;
	local->at_0[0] = Node_position(player_stand_in_entity_node_2)[0];
	local->at_0[1] = Node_position(player_stand_in_entity_node_2)[1];
	local->at_0[2] = Node_position(player_stand_in_entity_node_2)[2];
	local->rotation_angles[0] = Node_rotation_angles(player_stand_in_entity_node_2)[0];
	local->rotation_angles[1] = Node_rotation_angles(player_stand_in_entity_node_2)[1];
	local->rotation_angles[2] = Node_rotation_angles(player_stand_in_entity_node_2)[2];
	GameObjectCreate(6u, type, frame, 0x1Cu, &object_handle, &ignored, &ignored_2);
	g_esp = g_esp + 0x1Cu;
	return object_handle;
}

typedef volatile struct
{
	uint32_t at_0[2];
} PlayerStandInEntityNodeCopy_Locals;

/* Fills a copy of a stand-in node: gives it a copy of what the node carries (message 0xF004) and the
   node's name, place and state (GameObjectCopyPlacement). */
void PlayerStandInEntityNodeCopy(uint32_t data, uint32_t handle, uint32_t node)
{
	PlayerStandInEntityNodeCopy_Locals *local = NULL;
	uint32_t answered = 0, copy_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, target = 0, target_handle = 0;
	uint32_t handle_3 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (PlayerStandInEntityNodeCopy_Locals *)XBOX_PTR(frame);
	handle_3 = handle;
	target_handle = MEM32(data);
	if (target_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle, &object, &ignored, &ignored_2);
		target = object;
	}
	else
		target = GameObjectLastObject;
	copy_handle = MEM32(data);
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[0] = copy_handle;
	GameObjectSendMessage(0xF004u, 0u, PlayerStandInEntityNode_object(node), frame, 8u, 0u, &answered, &ignored, &ignored_2);
	if (answered != 0u)
		PlayerStandInEntityNode_object(target) = local->at_0[1];
	GameObjectCopyPlacement(handle_3, MEM32(data));
	g_esp = g_esp + 8u;
}

/* Reads an object of the PlayerStandInEntityNode type from a file (GameObjectLoad). Hands back its
   handle. */
uint32_t PlayerStandInEntityNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, source = 0, stand_in = 0, version_2 = 0;

	file_2 = file;
	version_2 = version;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		stand_in = object;
	}
	else
		stand_in = GameObjectLastObject;
	GameObjectLoad(file_2, &object, &ignored_2);
	PlayerStandInEntityNode_object(stand_in) = object;
	if ((int32_t)version_2 >= 1)
	{
		GameObjectLoad(file_2, &source, &ignored_2);
		PlayerStandInEntityNode_source(stand_in) = source;
	}
	return node_handle_2;
}

/* Collects what an object of the PlayerStandInEntityNode type refers to that has to be saved
   (GameObjectCollect). */
uint32_t PlayerStandInEntityNode_Collect(uint32_t node_handle, uint32_t changed)
{
	uint32_t changed_2 = 0, collect_changed = 0, collect_changed_2 = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0, result = 0;

	player_stand_in_entity_node_handle = node_handle;
	if (player_stand_in_entity_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	changed_2 = changed;
	collect_changed_2 = Node_Collect(player_stand_in_entity_node_handle, changed_2);
	collect_changed = collect_changed_2;
	result = GameObjectCollect(PlayerStandInEntityNode_object(player_stand_in_entity_node_2), changed_2);
	result |= collect_changed;
	return result;
}

/* Makes what a stand-in node carries, of the family given: a Player, an Entity, a Structure, an Item or
   a component; keeps its handle in object. */
void PlayerStandInEntityNodeCreateObjectByKind(uint32_t node_handle, uint32_t kind, uint32_t entity_type)
{
	uint32_t created = 0, edx = 0, entity_type_2 = 0, fixed_specs = 0, ignored = 0, ignored_2 = 0, kind_index = 0, object = 0, pack = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0;

	player_stand_in_entity_node_handle = node_handle;
	if (player_stand_in_entity_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	edx = 0u;
	kind_index = kind - 1u;
	PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = 0u;
	if (kind_index > 6u)
		return;
	switch (kind_index)
	{
	case 4:
		created = player_stand_in_entity_node_handle;
		created = GameObjectCreateAtSourceTransform(created, entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = created;
		return;
	case 1:
		fixed_specs = edx;
		pack = edx;
		entity_type_2 = entity_type;
		object = GameObjectCreatePlacedAtSourceTransform(0u, entity_type_2, player_stand_in_entity_node_handle, pack, fixed_specs);
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = object;
		return;
	case 0:
		created = player_stand_in_entity_node_handle;
		created = PlayerStandInEntityNodeCreatePlayer(created, entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = created;
		return;
	case 3:
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = edx;
		return;
	case 5:
		created = player_stand_in_entity_node_handle;
		created = PlayerStandInEntityNodeCreateItem(created, entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = created;
		return;
	case 6:
		object = GameObjectCreateWithString(player_stand_in_entity_node_handle, entity_type);
		PlayerStandInEntityNode_object(player_stand_in_entity_node_2) = object;
		return;
	case 2:
		return;
	}
}

/* What a stand-in node carries (PlayerStandInEntityNode.object); 0 with no node. */
void PlayerStandInEntityNodeGetObject(uint32_t node_handle, uint32_t *p_carried_object, uint32_t *p_ecx)
{
	uint32_t ignored = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_handle = 0;

	player_stand_in_entity_node_handle = node_handle;
	if (player_stand_in_entity_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, p_ecx, &ignored);
	else
		player_stand_in_entity_node = GameObjectLastObject;
	if (player_stand_in_entity_node == 0u)
	{
		*p_carried_object = 0u;
		return;
	}
	*p_carried_object = PlayerStandInEntityNode_object(player_stand_in_entity_node);
}

/* The stand-in node whose object is the one given. EntityProximityTrigger_Load uses it for files older
   than version 3, which saved the object and not the node's handle. */
uint32_t PlayerStandInEntityNodeFindByEntity(uint32_t entity)
{
	uint32_t family_count = 0, i = 0, ignored = 0, ignored_2 = 0, node = 0, stand_in = 0, stand_in_family = 0, stand_in_object = 0;
	uint32_t entity_2 = 0;

	entity_2 = entity;
	stand_in_family = GameObjectFamily_types(GameObjectFamilies(11))[1];
	family_count = GameObjectType_entries_made(stand_in_family);
	i = 0u;
	if ((int32_t)family_count <= 0)
		return 0u;
	for (;;)
	{
		stand_in = MEM32((GameObjectType_size(stand_in_family) + 0x1Cu) * i + GameObjectType_entries(stand_in_family));
		if ((int32_t)(stand_in & 0x7F800000u) > 0)
		{
			if (stand_in != GameObjectLastHandle)
				GameObjectFromHandle(stand_in, &node, &ignored, &ignored_2);
			else
				node = GameObjectLastObject;
			if (node == 0u)
				stand_in_object = 0u;
			else
				stand_in_object = PlayerStandInEntityNode_object(node);
			if (stand_in_object == entity_2)
				break;
		}
		i++;
		if ((int32_t)family_count <= (int32_t)i)
			return 0u;
	}
	return stand_in;
}

/* Gives the entity a stand-in node has made again an AI of its side (attention_radius 2000, battle_range
   and activity_radius 1000) and starts it (AIInitialize). */
void PlayerStandInEntityNodeCreateAI(uint32_t node, uint32_t handle)
{
	uint32_t entity_ai = 0, entity_ai_3 = 0, position = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	position = node + 8u;
	entity_ai = EntityAIAllocate(0u);
	Entity_ai(node) = entity_ai;
	entity_ai = EntityAIFromIndex(entity_ai);
	entity_ai_3 = entity_ai;
	EntityAI_kind(entity_ai_3) = 1;
	EntityAI_attention_radius(entity_ai_3) = 0x7D0;
	EntityAI_battle_range(entity_ai_3) = 0x3E8;
	EntityAI_origin(entity_ai_3)[0] = MEMF(position);
	EntityAI_origin(entity_ai_3)[1] = Entity_position(node)[1];
	EntityAI_origin(entity_ai_3)[2] = Entity_position(node)[2];
	EntityAI_destination(entity_ai_3)[0] = MEMF(position);
	EntityAI_destination(entity_ai_3)[1] = Entity_position(node)[1];
	EntityAI_destination(entity_ai_3)[2] = Entity_position(node)[2];
	EntityAI_skill(entity_ai_3) = 3;
	AISetAimScatterFromSkill(entity_ai_3);
	EntityAISetSkillTier(entity_ai_3);
	EntityAI_activity_radius(entity_ai_3) = 1e+03;
	EntityAI_team(entity_ai_3) = Entity_side(node);
	EntityAI_owner(entity_ai_3) = handle_2;
	AIInitialize(entity_ai_3, node);
}

/* Keeps what a stand-in node's source carries: its entity_type, side, pack and whether it is a player's;
   drops a source that carries neither a Player nor an Entity. */
void PlayerStandInEntityNodeReadSource(uint32_t player_stand_in_entity_node)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, last_handle = 0, object = 0, object_group = 0, player_object = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_3 = 0, source = 0;

	source = PlayerStandInEntityNode_source(player_stand_in_entity_node);
	if (source == 0u || EditorModeOn != 0u)
		return;
	last_handle = GameObjectLastHandle;
	if (source != last_handle)
	{
		GameObjectFromHandle(source, &player_stand_in_entity_node_2, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_stand_in_entity_node_3 = GameObjectLastObject;
	}
	else
	{
		player_stand_in_entity_node_3 = GameObjectLastObject;
		player_stand_in_entity_node_2 = player_stand_in_entity_node_3;
	}
	if (player_stand_in_entity_node_2 == 0u)
		object = 0u;
	else
		object = PlayerStandInEntityNode_object(player_stand_in_entity_node_2);
	object_group = ((int32_t)object >> 18) & 0x1Fu;
	if (object_group != 1u)
	{
		if (object_group != 2u)
		{
			PlayerStandInEntityNode_source(player_stand_in_entity_node) = 0u;
			return;
		}
		if (object != last_handle)
			GameObjectFromHandle(object, &entity, &ignored, &ignored_2);
		else
			entity = player_stand_in_entity_node_3;
		PlayerStandInEntityNode_entity_type(player_stand_in_entity_node) = ((int32_t)object >> 11) & 0x7Fu;
		if (entity == 0u)
			return;
		PlayerStandInEntityNode_side(player_stand_in_entity_node) = MEM32(entity + 0x184u);
		PlayerStandInEntityNode_pack(player_stand_in_entity_node) = MEM32(entity + 0x180u);
		return;
	}
	if (object != last_handle)
		GameObjectFromHandle(object, &player_object, &ignored, &ignored_2);
	else
		player_object = player_stand_in_entity_node_3;
	if (player_object == 0u)
		return;
	PlayerStandInEntityNode_entity_type(player_stand_in_entity_node) = ((int32_t)MEM32(player_object + 0x44u) >> 11) & 0x7Fu;
	PlayerStandInEntityNode_side(player_stand_in_entity_node) = 1;
	entity_handle = MEM32(player_object + 0x44u);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	PlayerStandInEntityNode_pack(player_stand_in_entity_node) = MEM32(entity + 0x180u);
	PlayerStandInEntityNode_player(player_stand_in_entity_node) = 1u;
}

/* A stand-in node's update: one with a source, while on, has its object made again when gone; the node,
   with its children, follows what it carries (message 0xF003). It stops for a node with neither children
   nor source, or carrying a component. */
uint32_t PlayerStandInEntityNode_Update(uint32_t entry, uint32_t object)
{
	bool L_04CFBD = false;
	uint32_t angles = 0, carried = 0, carrier = 0, entry_2 = 0, entry_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, last_handle = 0, node_angles = 0, object_2 = 0, player_stand_in_entity_node = 0, result = 0, source_object = 0, turn = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	entry_2 = entry;
	entry_handle = MEM32(entry_2);
	player_stand_in_entity_node = object;
	if (Node_first_child(player_stand_in_entity_node) == 0u)
	{
		result = PlayerStandInEntityNode_source(player_stand_in_entity_node);
		if (result == 0u)
		{
			MEM32(entry_2 + 8u) = 0u;
			g_esp = g_esp + 0x54u;
			return result;
		}
	}
	if (entry_handle != GameObjectLastHandle)
		GameObjectFromHandle(entry_handle, &source_object, &ignored, &ignored_2);
	else
		source_object = GameObjectLastObject;
	if (source_object == 0u)
		result = 0u;
	else
		result = MEM32(source_object + 0xD0u);
	result &= 0x7C0000u;
	if (result == 0x1C0000u)
	{
		MEM32(entry_2 + 8u) = 0u;
		g_esp = g_esp + 0x54u;
		return result;
	}
	if (PlayerStandInEntityNode_source(player_stand_in_entity_node) != 0u && EditorModeOn == 0u)
	{
		if ((uint32_t)PlayerStandInEntityNode_entity_type(player_stand_in_entity_node) == 0xFFFFFFFFu)
			PlayerStandInEntityNodeReadSource(player_stand_in_entity_node);
		if (Node_first_child(player_stand_in_entity_node) == 0u)
			MEM32(entry_2 + 8u) = 0u;
		if ((uint32_t)Node_state(player_stand_in_entity_node) == 1u)
			GameObjectSendSetOrToggleState(entry_handle, 1u);
	}
	result = PlayerStandInEntityNode_object(player_stand_in_entity_node);
	if (result == 0u)
	{
		g_esp = g_esp + 0x54u;
		return result;
	}
	if (result != GameObjectLastHandle)
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	if (result == 0u)
	{
		g_esp = g_esp + 0x54u;
		return result;
	}
	object_2 = PlayerStandInEntityNode_object(player_stand_in_entity_node);
	L_04CFBD = (object_2 & 0x7C0000u) != 0x40000u;
	if (!L_04CFBD)
	{
		if (object_2 != GameObjectLastHandle)
			GameObjectFromHandle(object_2, &carried, &ignored, &ignored_2);
		else
			carried = GameObjectLastObject;
		last_handle = GameObjectLastHandle;
		if (MEM32(carried + 0x44u) != last_handle)
		{
			object_2 = PlayerStandInEntityNode_object(player_stand_in_entity_node);
			if (object_2 != last_handle)
				GameObjectFromHandle(object_2, &carrier, &ignored, &ignored_2);
			else
				carrier = GameObjectLastObject;
			GameObjectFromHandle(MEM32(carrier + 0x44u), &result, &ignored, &ignored_2);
		}
		else
			result = GameObjectLastObject;
		L_04CFBD = result != 0u;
	}
	if (L_04CFBD)
	{
		x86_rep_stos32(frame + 0x24u, 0u, 0xCu);
		GameObjectSendMessage(0xF003u, entry_handle, PlayerStandInEntityNode_object(player_stand_in_entity_node), frame + 0x24u, 0x30u, 0u, &result, &ignored, &ignored_2);
		if (result != 0u)
		{
			PlayerStandInEntityNodeSendTransform = 0u;
			MatrixGetHeadingPitchRoll(frame + 0x24u, frame, frame + 4u, frame + 8u);
			MatrixGetHeadingPitchRoll(player_stand_in_entity_node + 0x88u, frame + 0xCu, frame + 0x10u, frame + 0x14u);
			angles = frame;
			node_angles = frame + 0xCu;
			turn = frame + 0x18u;
			y = x87_round((double)Vector3_y(angles) - (double)Vector3_y(node_angles));
			t1 = x87_round((double)Vector3_z(angles) - (double)Vector3_z(node_angles));
			Vector3_x(turn) = (float)x87_round((double)Vector3_x(angles) - (double)Vector3_x(node_angles));
			Vector3_y(turn) = (float)y;
			Vector3_z(turn) = (float)t1;
			result = GameObjectSetPlacement(entry_handle, frame + 0x18u, frame + 0x48u);
			PlayerStandInEntityNodeSendTransform = 1u;
		}
	}
	g_esp = g_esp + 0x54u;
	return result;
}

/* A stand-in node's start: makes what the start record names (family and type), or takes the default
   name when it names nothing; clears source and installs PlayerStandInEntityNode_Update outside the
   editor. */
void PlayerStandInEntityNode_Initialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t argument = 0, ebp = 0, name_ptr = 0, node_start = 0, player_stand_in_entity_node_handle = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	node_start = data;
	player_stand_in_entity_node_handle = handle;
	NodeInitFromStart(player_stand_in_entity_node_handle, node_start);
	argument = NodeStart_argument(node_start);
	ebp = 0u;
	if ((int32_t)argument <= 0)
	{
		name_ptr = node;
		x86_rep_movs32(name_ptr, PlayerStandInEntityText_VA, 5u);
		name_ptr += 0x14u;
		MEM16(name_ptr) = MEM16(PlayerStandInEntityText_VA + 0x14u);
		MEM8(name_ptr + 2u) = MEM8(PlayerStandInEntityText_VA + 0x16u);
		PlayerStandInEntityNode_object(node) = ebp;
	}
	else
	{
		PlayerStandInEntityNodeCreateObjectByKind(player_stand_in_entity_node_handle, ((uint16_t)(NodeStart_argument(node_start) >> 16)), argument & 0xFFFFu);
		Node_flags(node) |= 0x10000000u;
	}
	PlayerStandInEntityNode_source(node) = ebp;
	PlayerStandInEntityNode_side(node) = ebp;
	PlayerStandInEntityNode_pack(node) = ebp;
	PlayerStandInEntityNode_player(node) = ebp;
	PlayerStandInEntityNode_entity_type(node) = -1;
	if (EditorModeOn == ebp)
		GameObjectEntry_update(entry_2) = PlayerStandInEntityNode_Update_VA;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t object;
	uint32_t player_stand_in_entity_node_handle;    /* the handle of a PlayerStandInEntityNode */
	uint32_t player_stand_in_entity_node_handle_2;    /* the handle of a PlayerStandInEntityNode */
} PlayerStandInEntityNodeSetState_Locals;

/* Turns a stand-in node on or off and passes it to what it carries. One with a source destroys its
   object when turned off and, turned on, makes a new entity (with its AI), telling the object group
   components and camera nodes to refer to it. */
void PlayerStandInEntityNodeSetState(uint32_t node, uint32_t node_handle, uint32_t data)
{
	PlayerStandInEntityNodeSetState_Locals *local = NULL;
	uint32_t carried_object = 0, data_2 = 0, family_count = 0, flagged = 0, flags = 0, frame = 0, fx_family = 0, game_object_family = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, object_2 = 0, object_3 = 0, path_family = 0, player_stand_in_entity_node_handle = 0, spawned = 0;
	uint32_t family_count_2 = 0, data_5 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (PlayerStandInEntityNodeSetState_Locals *)XBOX_PTR(frame);
	data_5 = data;
	player_stand_in_entity_node_handle = node_handle;
	data_2 = data;
	NodeSetOrToggleState(player_stand_in_entity_node_handle, data_2, &ignored, &ignored_2, &ignored_3);
	object_2 = PlayerStandInEntityNode_object(node);
	if (object_2 != 0u)
	{
		if (PlayerStandInEntityNode_source(node) != 0u && (uint32_t)Node_state(node) == 2u)
		{
			GameObjectDestroy(object_2, &ignored, &ignored_2, &ignored_3);
			PlayerStandInEntityNode_object(node) = 0u;
			g_esp = g_esp + 0x10u;
			return;
		}
		if (object_2 != 0u)
		{
			GameObjectSendMessage(0x2AFAu, player_stand_in_entity_node_handle, object_2, data_2, 4u, 0u, &ignored, &ignored_2, &ignored_3);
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
	object_2 = GameObjectCreatePlacedAtSourceTransform(PlayerStandInEntityNode_side(node), PlayerStandInEntityNode_entity_type(node), player_stand_in_entity_node_handle, PlayerStandInEntityNode_pack(node), 1u);
	PlayerStandInEntityNode_object(node) = object_2;
	GameObjectSendMessage(0x2AFAu, player_stand_in_entity_node_handle, object_2, data_5, 4u, 0u, &ignored, &ignored_2, &ignored_3);
	PlayerStandInEntityNodeGetObject(PlayerStandInEntityNode_source(node), &carried_object, &ignored_2);
	object_3 = PlayerStandInEntityNode_object(node);
	game_object_family = GameObjectFamilies(7);
	local->at_0 = carried_object;
	local->object = object_3;
	local->player_stand_in_entity_node_handle = player_stand_in_entity_node_handle;
	local->player_stand_in_entity_node_handle_2 = player_stand_in_entity_node_handle;
	fx_family = GameObjectFamily_types(game_object_family)[0];
	family_count = GameObjectType_entries_made(fx_family);
	i = 0u;
	family_count_2 = family_count;
	if ((int32_t)family_count > 0)
	{
		do
		{
			member = MEM32((GameObjectType_size(fx_family) + 0x1Cu) * i + GameObjectType_entries(fx_family));
			if ((int32_t)(member & 0x7F800000u) > 0)
			{
				GameObjectSendMessage(0xF009u, player_stand_in_entity_node_handle, member, frame, 0x10u, 0u, &ignored, &ignored_2, &ignored_3);
				family_count = family_count_2;
			}
			i++;
		} while ((int32_t)i < (int32_t)family_count);
	}
	path_family = GameObjectFamily_types(GameObjectFamilies(11))[8];
	family_count = GameObjectType_entries_made(path_family);
	i = 0u;
	family_count_2 = family_count;
	if ((int32_t)family_count > 0)
	{
		do
		{
			member = MEM32((GameObjectType_size(path_family) + 0x1Cu) * i + GameObjectType_entries(path_family));
			if ((int32_t)(member & 0x7F800000u) > 0)
			{
				GameObjectSendMessage(0xF009u, player_stand_in_entity_node_handle, member, frame, 0x10u, 0u, &ignored, &ignored_2, &ignored_3);
				family_count = family_count_2;
			}
			i++;
		} while ((int32_t)i < (int32_t)family_count);
	}
	object_2 = PlayerStandInEntityNode_object(node);
	if (object_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_2, &spawned, &ignored_2, &ignored_3);
	else
		spawned = GameObjectLastObject;
	if (spawned == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	flagged = MEM32(spawned + 4u) | 0x40000u;
	MEM32(spawned + 4u) = flagged;
	flags = flagged;
	if (PlayerStandInEntityNode_player(node) != 0u)
		MEM32(spawned + 4u) = flags | 0x80000u;
	PlayerStandInEntityNodeCreateAI(spawned, PlayerStandInEntityNode_object(node));
	g_esp = g_esp + 0x10u;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	uint32_t at_C[3];
	uint32_t at_18;
	union { uint32_t u; float f; } at_1C;
	uint32_t at_20;
	uint32_t at_24;
	union { uint32_t u; float f; } at_28;
	uint32_t at_2C;
	uint32_t at_30[6];
} PlayerStandInEntityNodeDrawMarker_Locals;

/* A stand-in node's draw: its arrow and name and, for an entity, circles for its AI's ranges with their
   labels and the bounds of its scene object. */
void PlayerStandInEntityNodeDrawMarker(uint32_t player_stand_in_entity_node, uint32_t handle, uint32_t data, uint32_t sender)
{
	PlayerStandInEntityNodeDrawMarker_Locals *local = NULL;
	bool L_04D7D5 = false, L_04D888 = false;
	uint32_t activity_radius = 0, battle_range = 0, direction = 0, entity_ai = 0, entity_ai_2 = 0, entity_object = 0, entity_type = 0, far_width = 0, far_width_2 = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, near_width = 0, object = 0, position = 0, scaled = 0, scene_object = 0, scene_object_2 = 0, sender_2 = 0, stand_in = 0;
	double f0 = 0, ignored64 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (PlayerStandInEntityNodeDrawMarker_Locals *)XBOX_PTR(frame);
	sender_2 = sender;
	handle_2 = handle;
	stand_in = player_stand_in_entity_node;
	GameObjectSendMessageToChildren(handle_2, data, &ignored, &handle);
	if (PlayerStandInEntityNode_object(stand_in) != 0u)
	{
		if (sender_2 == 0u)
			handle = IndexedLineListDrawScaled(data, stand_in + 0x88u, stand_in + 0x7Cu, 0x40000000u);
		object = PlayerStandInEntityNode_object(stand_in);
		if ((object & 0x7C0000u) == 0x40000u && (object & 0x3F800u) == 0u)
		{
			position = stand_in + 0x7Cu;
			local->at_30[0] = 0xC0200000u;
			local->at_30[1] = 0u;
			local->at_30[2] = 0xC0200000u;
			local->at_30[3] = 0x40200000u;
			local->at_30[4] = 0x41400000u;
			local->at_30[5] = 0x40200000u;
			IndexedLineListDrawTransformed(frame + 0x30u, 0xFF00B400u, stand_in + 0x88u, position, &ignored, &ignored_2);
			NodeDrawFacingArrow(handle_2, frame + 0x30u, 0xFF00B400u);
			CameraProjectToScreen(MEM32(data), position, frame, frame + 4u);
			vcTextSetFont(NodeLabelFont);
			ignored64 = vcTextSetSize(0x41200000u);
			x86_call(vcTextSetScale_entry, 0x0004D630u, 1, 0x3F800000u);
			x87_pop();
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_0.u + 1.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_4.u + 1.0)), 0xFF373737u, stand_in);
			vcTextDraw(float_to_bits((float)(double)(int32_t)local->at_0.u), float_to_bits((float)(double)(int32_t)local->at_4.u), 0xFFFFFFFFu, stand_in);
			handle = g_ecx;
		}
		object = PlayerStandInEntityNode_object(stand_in);
		if ((object & 0x7C0000u) != 0x80000u)
		{
			NodeGetSceneObject(handle_2, &scene_object_2, &handle);
			scene_object = scene_object_2;
			if (scene_object != 0u)
			{
				vcSceneObjectGetBounds(scene_object, frame + 0x30u);
				vcSceneObjectGetTransform(scene_object, frame + 0x48u, frame + 0x18u);
				IndexedLineListDrawTransformed(frame + 0x30u, 0xFFFF0000u, frame + 0x48u, frame + 0x18u, &ignored, &ignored_2);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
		if (object != GameObjectLastHandle)
			GameObjectFromHandle(object, &entity_object, &ignored_2, &ignored_3);
		else
			entity_object = GameObjectLastObject;
		entity_type = ((int32_t)PlayerStandInEntityNode_object(stand_in) >> 11) & 0x7Fu;
		if (entity_type == 0x22u)
			L_04D7D5 = true;
		else
		{
			if (entity_type == 0x31u || entity_type == 0x32u || entity_type == 0x33u)
			{
				if (entity_type != 0x22u)
				{
					if (entity_type != 0x31u)
					{
						if (entity_type != 0x32u)
						{
							local->at_30[0] = 0xC2820000u;
							local->at_30[2] = 0xC2F00000u;
							local->at_30[3] = 0x42820000u;
							local->at_30[4] = 0x43A28000u;
							local->at_30[5] = 0x42BE0000u;
							L_04D888 = true;
						}
						if (!L_04D888)
						{
							local->at_30[0] = 0xC1A00000u;
							local->at_30[2] = 0xC2480000u;
							local->at_30[3] = 0x41A00000u;
							local->at_30[4] = 0x420C0000u;
							local->at_30[5] = 0x42480000u;
							L_04D888 = true;
						}
					}
					if (!L_04D888)
					{
						if (!L_04D888)
						{
							local->at_30[0] = 0xC1700000u;
							local->at_30[2] = 0xC1200000u;
							local->at_30[3] = 0x41700000u;
							local->at_30[4] = 0x41200000u;
							local->at_30[5] = 0x41C80000u;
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
							entity_ai_2 = EntityGetAI(entity_object);
							entity_ai = entity_ai_2;
							if (entity_ai == 0u)
							{
								g_esp = g_esp + 0x6Cu;
								return;
							}
							local->at_C[0] = 0u;
							local->at_C[1] = 0x3F800000u;
							local->at_C[2] = 0u;
							local->at_18 = 0x3F800000u;
							local->at_1C.u = 0u;
							local->at_20 = 0u;
							local->at_0.f = (float)(double)(int32_t)EntityAI_attention_radius(entity_ai);
							stand_in += 0x7Cu;
							NodeDrawCircle(handle_2, stand_in, local->at_0.u, 0xFF0000FFu, frame + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(handle_2, stand_in, local->at_0.u, 0xFF0000FFu, frame + 0x18u, &ignored, &ignored_2);
							activity_radius = EntityAI_activity_radius_BITS(entity_ai);
							local->at_0.u = activity_radius;
							NodeDrawCircle(handle_2, stand_in, activity_radius, 0xFF00FF00u, frame + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(handle_2, stand_in, local->at_0.u, 0xFF00FF00u, frame + 0x18u, &ignored, &ignored_2);
							local->at_0.f = (float)(double)(int32_t)EntityAI_battle_range(entity_ai);
							battle_range = local->at_0.u;
							NodeDrawCircle(handle_2, stand_in, battle_range, 0xFFFF0000u, frame + 0xCu, &ignored, &ignored_2);
							NodeDrawCircle(handle_2, stand_in, battle_range, 0xFFFF0000u, frame + 0x18u, &ignored, &handle);
							NodeGetSceneObject(handle_2, &scene_object_2, &handle);
							scene_object = scene_object_2;
							if (scene_object != 0u)
							{
								vcSceneObjectGetBounds(scene_object, frame + 0x30u);
								vcSceneObjectGetTransform(scene_object, frame + 0x48u, frame + 0x18u);
								IndexedLineListDrawTransformed(frame + 0x30u, 0xFFFF0000u, frame + 0x48u, frame + 0x18u, &ignored, &ignored_2);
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
						local->at_30[0] = 0xC2A00000u;
						local->at_30[2] = 0xC2A00000u;
						local->at_30[3] = 0x42A00000u;
						local->at_30[4] = 0x42480000u;
						local->at_30[5] = 0x42A00000u;
					}
				}
			}
			position = stand_in + 0x7Cu;
			local->at_30[1] = 0u;
			IndexedLineListDrawTransformed(frame + 0x30u, 0xFF00B400u, stand_in + 0x88u, position, &ignored, &ignored_2);
			NodeDrawFacingArrow(handle_2, frame + 0x30u, 0xFF0000B4u);
			CameraProjectToScreen(MEM32(data), position, frame, frame + 4u);
			vcTextSetFont(NodeLabelFont);
			ignored64 = vcTextSetSize(0x41200000u);
			x86_call(vcTextSetScale_entry, 0x0004D8F2u, 1, 0x3F800000u);
			x87_pop();
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_0.u + 1.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_4.u + 1.0)), 0xFF373737u, stand_in);
			vcTextDraw(float_to_bits((float)(double)(int32_t)local->at_0.u), float_to_bits((float)(double)(int32_t)local->at_4.u), 0xFFFFFFFFu, stand_in);
			handle = g_ecx;
			NodeGetSceneObject(handle_2, &scene_object_2, &handle);
			scene_object = scene_object_2;
			if (scene_object != 0u)
			{
				vcSceneObjectGetBounds(scene_object, frame + 0x30u);
				vcSceneObjectGetTransform(scene_object, frame + 0x48u, frame + 0x18u);
				IndexedLineListDrawTransformed(frame + 0x30u, 0xFFFF0000u, frame + 0x48u, frame + 0x18u, &ignored, &ignored_2);
			}
			g_esp = g_esp + 0x6Cu;
			return;
		}
	}
	position = stand_in + 0x7Cu;
	stand_in += 0x88u;
	local->at_18 = 0xC0400000u;
	local->at_1C.u = 0u;
	local->at_20 = 0xC0400000u;
	local->at_24 = 0x40400000u;
	local->at_28.u = 0x40C00000u;
	local->at_2C = 0x40400000u;
	IndexedLineListDrawTransformed(frame + 0x18u, 0xFFFF8040u, stand_in, position, &ignored, &ignored_2);
	local->at_4.u = 0x3F000000u;
	local->at_8 = frame + 0x18u;
	local->at_0.u = frame + 0x18u;
	direction = local->at_8;
	scaled = local->at_0.u;
	y = x87_round((double)Vector3_y(direction) * x87_float(local->at_4.u));
	t1 = x87_round((double)Vector3_z(direction) * x87_float(local->at_4.u));
	Vector3_x(scaled) = (float)x87_round((double)Vector3_x(direction) * x87_float(local->at_4.u));
	Vector3_y(scaled) = (float)y;
	Vector3_z(scaled) = (float)t1;
	local->at_8 = 0x3F000000u;
	local->at_0.u = frame + 0x24u;
	local->at_4.u = frame + 0x24u;
	direction = local->at_0.u;
	scaled = local->at_4.u;
	y = x87_round((double)Vector3_y(direction) * x87_float(local->at_8));
	t2 = x87_round((double)Vector3_z(direction) * x87_float(local->at_8));
	Vector3_x(scaled) = (float)x87_round((double)Vector3_x(direction) * x87_float(local->at_8));
	Vector3_y(scaled) = (float)y;
	Vector3_z(scaled) = (float)t2;
	local->at_28.f = (float)x87_round(x87_float(local->at_28.u) + 6.0);
	local->at_1C.u = 0x40C00000u;
	IndexedLineListDrawTransformed(frame + 0x18u, 0xFFFF8080u, stand_in, position, &ignored, &ignored_2);
	local->at_0.f = (float)x87_round(x87_round(x87_round(x87_float(local->at_28.u) - x87_float(local->at_1C.u)) * 0.65f) + x87_float(local->at_1C.u));
	local->at_18 = 0xBE000000u;
	f0 = x87_float(local->at_0.u);
	local->at_20 = 0x3FC00000u;
	local->at_24 = 0x3E000000u;
	local->at_2C = 0x40000000u;
	local->at_1C.f = (float)x87_round(f0 - 0.75);
	f0 = x87_round(x87_float(local->at_0.u) + 0.25);
	local->at_4.f = (float)f0;
	local->at_28.f = (float)x87_round(f0 - 0.75);
	IndexedLineListDrawTransformed(frame + 0x18u, 0xFFFF0000u, stand_in, position, &ignored, &ignored_2);
	near_width = local->at_0.u;
	far_width_2 = local->at_4.u;
	local->at_18 = 0xBF900000u;
	local->at_1C.u = near_width;
	local->at_20 = 0x3FC00000u;
	local->at_24 = 0xBF600000u;
	local->at_28.u = far_width_2;
	local->at_2C = 0x3FE00000u;
	IndexedLineListDrawTransformed(frame + 0x18u, 0xFF00FF40u, stand_in, position, &ignored, &ignored_2);
	far_width = local->at_4.u;
	local->at_1C.u = local->at_0.u;
	local->at_18 = 0x3F600000u;
	local->at_20 = 0x3FC00000u;
	local->at_24 = 0x3F900000u;
	local->at_28.u = far_width;
	local->at_2C = 0x3FE00000u;
	IndexedLineListDrawTransformed(frame + 0x18u, 0xFF00FF40u, stand_in, position, &ignored, &ignored_2);
	g_esp = g_esp + 0x6Cu;
}

/* The PlayerStandInEntityNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInEntityNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_4 = 0, sender = 0, sender_2 = 0;
	uint32_t object_4 = 0;

	object_4 = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	sender = GameObjectMessage_sender(game_object_message);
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
				PlayerStandInEntityNodeSendPlacement(object);
				return 1u;
			}
			if (id != 0x2AFCu)
			{
				if (id == 0xF001u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					data_2 = data;
					GameObjectSendMessage(0xF001u, handle, object_2, data_2, 0x28u, 0u, &ignored, &ignored_2, &ignored_3);
					return 1u;
				}
				if (id == 0xF006u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					data_2 = data;
					GameObjectSendMessage(0xF006u, handle, object_2, data_2, 4u, 0u, &ignored, &ignored_2, &ignored_3);
					return 1u;
				}
				if (id == 0xF009u)
				{
					object_2 = PlayerStandInEntityNode_object(object);
					if (object_2 == 0u)
						return 1u;
					data_2 = data;
					GameObjectSendMessage(0xF009u, handle, object_2, data_2, 0x10u, 0u, &ignored, &ignored_2, &ignored_3);
					return 1u;
				}
				if (id != 0x2AFAu)
				{
					if (id != 0xFFFAu)
						return 0u;
					NodeDestroySubtree(handle, &ignored, &ignored_3);
					player_stand_in_entity_node = object_4;
					GameObjectDestroy(PlayerStandInEntityNode_object(player_stand_in_entity_node), &ignored, &ignored_2, &ignored_3);
					PlayerStandInEntityNode_object(player_stand_in_entity_node) = 0u;
					return 1u;
				}
				player_stand_in_entity_node = object;
				PlayerStandInEntityNodeSetState(player_stand_in_entity_node, handle, data);
				return 1u;
			}
			player_stand_in_entity_node_4 = object;
			PlayerStandInEntityNodeCopy(data, handle, player_stand_in_entity_node_4);
			return 1u;
		}
		sender_2 = sender;
		PlayerStandInEntityNodeDrawMarker(object_4, handle, data, sender_2);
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
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, member_ptr = 0, remaining = 0;
	uint32_t node_2 = 0;
	uint32_t t1 = 0;

	node_2 = node;
	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
	member_ptr = node_2 + 0xE8u;
	remaining = 0x64u;
	do
	{
		member = MEM32(member_ptr);
		if (member != 0u)
			GameObjectSendMessage(0x2AFAu, handle, member, data, 4u, 0u, &ignored, &ignored_2, &ignored_3);
		member_ptr += 4u;
		t1 = remaining;
		remaining = t1 - 1u;
	} while (t1 != 1u);
}

/* The entity a spawn group rides: what its parent carries, when the parent is a stand-in node with an
   Entity; else 0. */
uint32_t EmitterGetAttachedEntity(uint32_t emitter)
{
	uint32_t carried_object = 0, ignored = 0, parent = 0;

	parent = Node_parent(emitter);
	if (parent != 0u && (parent & 0x7C0000u) == 0x2C0000u && (parent & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(parent, &carried_object, &ignored);
		if ((carried_object & 0x7C0000u) != 0x80000u)
			carried_object = 0u;
		return carried_object;
	}
	carried_object = 0u;
	return carried_object;
}

/* Whether a spawn group has made all it will: members_made has reached member_limit. */
uint32_t SpawnGroupNodeHasSpawnedAll(uint32_t node_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t ignored = 0, ignored_2 = 0, member_limit = 0, members_made = 0, spawn_group_node = 0, spawn_group_node_handle = 0;

	spawn_group_node_handle = node_handle;
	if (spawn_group_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(spawn_group_node_handle, &spawn_group_node, &ignored, &ignored_2);
	else
		spawn_group_node = GameObjectLastObject;
	members_made = SpawnGroupNode_members_made(spawn_group_node);
	member_limit = SpawnGroupNode_member_limit(spawn_group_node);
	overflow = x86_overflow_sub32(members_made, member_limit, 0u);
	negative = (members_made - member_limit) >> 31;
	return (negative ^ overflow) == 0u;
}

/* Whether none of the entities a spawn group has made is alive (alive). */
uint32_t SpawnGroupNodeHasNoneAlive(uint32_t node_handle)
{
	uint32_t alive_ptr = 0, i = 0, ignored = 0, ignored_2 = 0, members_made = 0, spawn_group_node_handle = 0;

	spawn_group_node_handle = node_handle;
	if (spawn_group_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(spawn_group_node_handle, &alive_ptr, &ignored, &ignored_2);
	else
		alive_ptr = GameObjectLastObject;
	members_made = SpawnGroupNode_members_made(alive_ptr);
	i = 0u;
	if ((int32_t)members_made <= 0)
		return 1u;
	alive_ptr += 0x27Cu;
	while (MEM32(alive_ptr) == 0u)
	{
		i++;
		alive_ptr += 4u;
		if ((int32_t)members_made <= (int32_t)i)
			return 1u;
	}
	return 0u;
}

/* How many of the entities a spawn group has made are alive (alive). */
uint32_t SpawnGroupNodeCountAlive(uint32_t node_handle)
{
	uint32_t alive_count = 0, alive_ptr = 0, ignored = 0, ignored_2 = 0, remaining = 0, spawn_group_node = 0, spawn_group_node_handle = 0;
	uint32_t t1 = 0;

	spawn_group_node_handle = node_handle;
	if (spawn_group_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spawn_group_node_handle, &spawn_group_node, &ignored, &ignored_2);
		alive_ptr = spawn_group_node;
	}
	else
		alive_ptr = GameObjectLastObject;
	remaining = SpawnGroupNode_members_made(alive_ptr);
	alive_count = 0u;
	if ((int32_t)remaining <= 0)
		return alive_count;
	alive_ptr += 0x27Cu;
	do
	{
		if (MEM32(alive_ptr) != 0u)
			alive_count++;
		alive_ptr += 4u;
		t1 = remaining;
		remaining = t1 - 1u;
	} while (t1 != 1u);
	return alive_count;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	uint32_t point_number;
	float at_10;
	float rotation_3;
	float rotation_6;
	float rotation_1;
	float rotation_4;
	float rotation_7;
	float rotation_2;
	float rotation_5;
	uint32_t rotation_8;
	uint8_t gap_34[64];
	uint32_t at_74;
	float at_78[3];
	uint32_t at_84[9];
} SpawnGroupNodeCreatePoints_Locals;

/* In the editor (EditorModeOn), makes a PointNode for each of a spawn group's points, turned as the
   point is. */
uint32_t SpawnGroupNodeCreatePoints(uint32_t node, uint32_t parent)
{
	SpawnGroupNodeCreatePoints_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, object_handle_3 = 0, point = 0, point_index = 0, point_name = 0, point_number = 0, point_offset = 0, points = 0, result = 0, rotation_8 = 0;
	uint32_t stack_E4 = 0, parent_2 = 0;
	float rotation = 0, rotation_2 = 0, rotation_3 = 0, rotation_4 = 0, rotation_5 = 0, rotation_6 = 0, rotation_7 = 0;

	g_esp = g_esp - 0xE0u;
	frame = g_esp;
	local = (SpawnGroupNodeCreatePoints_Locals *)XBOX_PTR(frame);
	parent_2 = parent;
	result = EditorModeOn;
	point_index = 0u;
	if (result == 0u || SpawnGroupNode_point_count(node) <= (int32_t)point_index)
	{
		g_esp = g_esp + 0xE0u;
		return result;
	}
	stack_E4 = point_index;
	do
	{
		x86_rep_stos32(frame + 0x34u, 0u, 0x20u);
		points = SpawnGroupNode_points(node);
		local->at_74 = parent_2;
		point = points + stack_E4;
		local->at_84[0] = 0x3F800000u;
		local->at_84[1] = 0u;
		local->at_84[2] = 0u;
		local->at_84[3] = 0u;
		local->at_84[4] = 0x3F800000u;
		local->at_84[5] = 0u;
		local->at_84[6] = 0u;
		local->at_84[7] = 0u;
		local->at_84[8] = 0x3F800000u;
		local->at_78[0] = Vector3_x(SpawnPoint_position_VA(point));
		local->at_78[1] = Vector3_y(SpawnPoint_position_VA(point));
		local->at_78[2] = Vector3_z(SpawnPoint_position_VA(point));
		point_number = point_index + 1u;
		local->point_number = point_number;
		point_name = x86_call(vcFormat_entry, 0x0009F258u, 2, SpawnGroupNodePointFormat_VA, point_number);
		x86_call(crt_strncpy, 0x0009F266u, 3, frame + 0x34u, point_name, 0x40u);
		GameObjectCreate(0xBu, 0xAu, frame + 0x34u, 0x80u, &object_handle, &ignored, &rotation_8);
		object_handle_3 = object_handle;
		PointNodeSetSpawnGroupPoint(object_handle_3, point_index);
		if (object_handle_3 != 0u)
		{
			if (object_handle_3 != GameObjectLastHandle)
				GameObjectFromHandle(object_handle_3, &ignored_2, &ignored, &ignored_3);
			rotation_3 = Node_rotation(node)[3];
			rotation_6 = Node_rotation(node)[6];
			point_offset = stack_E4;
			local->at_10 = Node_rotation(node)[0];
			rotation = Node_rotation(node)[1];
			local->rotation_3 = rotation_3;
			rotation_4 = Node_rotation(node)[4];
			local->rotation_6 = rotation_6;
			rotation_7 = Node_rotation(node)[7];
			local->rotation_1 = rotation;
			rotation_2 = Node_rotation(node)[2];
			local->rotation_4 = rotation_4;
			rotation_5 = Node_rotation(node)[5];
			local->rotation_7 = rotation_7;
			rotation_8 = Node_rotation_BITS(node)[8];
			local->rotation_2 = rotation_2;
			local->rotation_5 = rotation_5;
			points = SpawnGroupNode_points(node);
			local->rotation_8 = rotation_8;
			local->at_0 = 0u;
			local->at_4 = 0u;
			local->at_8 = 0u;
			Matrix3x3Multiply(frame + 0xB8u, points + point_offset + 0xCu, frame + 0x10u);
			MatrixGetHeadingPitchRoll(frame + 0xB8u, frame, frame + 4u, frame + 8u);
			GameObjectSetPlacement(object_handle_3, frame, SpawnGroupNode_points(node) + point_offset);
		}
		point_index = local->point_number;
		result = SpawnGroupNode_point_count(node);
		stack_E4 = stack_E4 + 0x30u;
	} while ((int32_t)point_index < (int32_t)result);
	g_esp = g_esp + 0xE0u;
	return result;
}

typedef volatile struct
{
	uint32_t node_handle;
	uint32_t at_4;
} SpawnGroupNode_Load_Locals;

/* Reads an object of the SpawnGroupNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SpawnGroupNode_Load(uint32_t spawn_file, uint32_t type, uint32_t version)
{
	SpawnGroupNode_Load_Locals *local = NULL;
	uint32_t capacity_ptr = 0, count_ptr = 0, ebp = 0, edx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member_ptr = 0, new_points = 0, node_handle = 0, node_handle_2 = 0, object = 0, old_points = 0, path = 0, point_offset = 0, random_number = 0, remaining = 0, spawn_file_2 = 0, spawn_group_node = 0, target = 0, version_2 = 0;
	uint32_t version_3 = 0;
	uint32_t t1 = 0;
	double launch_speed = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (SpawnGroupNode_Load_Locals *)XBOX_PTR(frame);
	version_3 = version;
	spawn_file_2 = spawn_file;
	node_handle_2 = NodeLoad(spawn_file_2, type);
	local->node_handle = node_handle_2;
	if (node_handle_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return node_handle_2;
	}
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		spawn_group_node = object;
	}
	else
		spawn_group_node = GameObjectLastObject;
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x42Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x438u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x474u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x444u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x448u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x44Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x468u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x46Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x470u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x450u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x454u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x458u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x45Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x460u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x464u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x478u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x47Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x434u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x43Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x440u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x418u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x420u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x488u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x424u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x428u);
	count_ptr = spawn_group_node + 0xD0u;
	vcFileReadU32(spawn_file_2, count_ptr);
	capacity_ptr = spawn_group_node + 0xD4u;
	vcFileReadU32(spawn_file_2, capacity_ptr);
	edx = g_edx;
	old_points = SpawnGroupNode_points(spawn_group_node);
	if (old_points != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0009F686u, 1, old_points);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_malloc, 0x0009F698u, 1, (MEM32(capacity_ptr) * 3u) << 4);
	new_points = g_eax;
	SpawnGroupNode_points(spawn_group_node) = new_points;
	i = 0u;
	if ((int32_t)MEM32(count_ptr) > 0)
	{
		point_offset = 0u;
		do
		{
			FileReadTriples(spawn_file_2, SpawnGroupNode_points(spawn_group_node) + point_offset, 1u, &ignored_3, &ignored_2);
			FileReadMatrix(spawn_file_2, point_offset + SpawnGroupNode_points(spawn_group_node) + 0xCu);
			point_offset += 0x30u;
			i++;
		} while ((int32_t)i < SpawnGroupNode_point_count(spawn_group_node));
	}
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x48Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x490u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x41Cu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x480u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x498u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x410u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x4A0u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x4A4u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x4A8u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x4ACu);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x4B0u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0x430u);
	vcFileReadU32(spawn_file_2, spawn_group_node + 0xE0u);
	version_2 = version_3;
	ebp = 0u;
	SpawnGroupNode_target(spawn_group_node) = 0u;
	if ((int32_t)version_2 >= 1)
	{
		vcFileReadU32(spawn_file_2, frame + 4u);
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4BCu);
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4C0u);
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4C4u);
	}
	SpawnGroupNode_path(spawn_group_node) = ebp;
	if ((int32_t)version_2 >= 2)
	{
		GameObjectLoad(spawn_file_2, &target, &ignored_2);
		SpawnGroupNode_target(spawn_group_node) = target;
		GameObjectLoad(spawn_file_2, &path, &ignored_2);
		SpawnGroupNode_path(spawn_group_node) = path;
	}
	if ((int32_t)version_2 > 3)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0xE4u);
	if ((int32_t)version_2 <= 4)
		SpawnGroupNode_ai_channels(spawn_group_node) = 1u;
	else
		vcFileReadU32(spawn_file_2, spawn_group_node + 0xDCu);
	if ((int32_t)version_2 > 5)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4C8u);
	if ((int32_t)version_2 > 8)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4D4u);
	if ((int32_t)version_2 > 9 && (int32_t)version_2 < 0xE)
	{
		vcFileReadU32(spawn_file_2, frame + 4u);
		if (local->at_4 == ebp)
			launch_speed = 0.0f;
		else
			launch_speed = 1.0;
		SpawnGroupNode_launch_speed(spawn_group_node) = (float)launch_speed;
	}
	if ((int32_t)version_2 > 0xA)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x484u);
	if ((int32_t)version_2 > 0xB)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4D8u);
	if ((int32_t)version_2 > 0xC)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4CCu);
	if ((int32_t)version_2 > 0xD)
		vcFileReadU32(spawn_file_2, spawn_group_node + 0x4DCu);
	member_ptr = spawn_group_node + 0x27Cu;
	remaining = 0x64u;
	do
	{
		MEM32(member_ptr - 0x194u) = ebp;
		MEM32(member_ptr) = ebp;
		t1 = remaining;
		remaining = t1 - 1u;
		member_ptr += 4u;
	} while (t1 != 1u);
	node_handle = local->node_handle;
	Node_flags(spawn_group_node) |= 0x142u;
	SpawnGroupNode_next_time(spawn_group_node) = vcGameTime;
	SpawnGroupNode_point(spawn_group_node) = -1;
	SpawnGroupNode_active(spawn_group_node) = 1;
	SpawnGroupNode_spawned(spawn_group_node) = ebp;
	if ((int32_t)version_2 < 3)
		GameObjectDestroyChildren(node_handle);
	SpawnGroupNodeCreatePoints(spawn_group_node, node_handle);
	SpawnGroupNode_quota(spawn_group_node) = x87_ftol((double)SpawnGroupNode_quota_base(spawn_group_node));
	if ((int32_t)ebp < SpawnGroupNode_quota_jitter(spawn_group_node))
	{
		random_number = vcRandom();
		SpawnGroupNode_quota(spawn_group_node) += x86_urem64(0u, random_number, (uint32_t)SpawnGroupNode_quota_jitter(spawn_group_node));
	}
	g_esp = g_esp + 8u;
	return node_handle;
}

/* A spawn group's update: when spawn_mode, the interval and the quota say so, makes a batch of its
   entity_types at one of its points (placement), each with its AI (theme, target, path), and keeps them
   in members; a group riding an entity stops when that entity is gone. */
uint32_t SpawnGroupNodeUpdate(uint32_t group_handle)
{
	bool L_09FC6F = false, L_09FCFE = false, L_09FD13 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t alive = 0, alive_count = 0, attached_entity = 0, battle_range = 0, carried = 0, carried_2 = 0, carried_object = 0, direction = 0, eax = 0, ebx = 0, edx = 0, embedded_child_index = 0, entity = 0, entity_ai = 0, entity_ai_3 = 0, entity_handle = 0, family_count = 0, frame = 0, groups_result = 0, heading = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launching = 0, launching_object = 0, member = 0, member_type = 0, members_made = 0, members_made_2 = 0, next_point = 0, number = 0, number_high = 0, object = 0, on_carrier = 0, other_group = 0, owner = 0, path = 0, path_2 = 0, path_options = 0, pitch = 0, player = 0, player_handle = 0, point_count = 0, point_index = 0, point_offset = 0, point_short = 0, points = 0, position = 0, quota_jitter = 0, random_number = 0, ray_clear = 0, result = 0, result_2 = 0, result_3 = 0, side = 0, spawn_group_family = 0, spawn_group_node = 0, spawn_group_node_2 = 0, spawn_group_node_handle = 0, spawn_y = 0, spawned_all = 0, state = 0, target_flags_ptr = 0, theme = 0, type_index = 0, type_ptr = 0, type_ptr_2 = 0, type_spawned = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;
	double distance = 0, dot = 0, f0 = 0, f1 = 0, height = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	spawn_group_node_handle = group_handle;
	if (spawn_group_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spawn_group_node_handle, &spawn_group_node, &ignored, &ignored_2);
		spawn_group_node_2 = spawn_group_node;
	}
	else
		spawn_group_node_2 = GameObjectLastObject;
	ebx = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	state = Node_state(spawn_group_node_2);
	result = 2u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0u;
	MEM32(frame) = 0xFFFFFFFFu;
	MEM32(frame + 0x90u) = 0u;
	MEM32(frame + 0x94u) = 2u;
	MEM32(frame + 0x98u) = 4u;
	MEM32(frame + 0x1Cu) = 0u;
	if (state == 2u || EditorModeOn != ebx || (uint32_t)SpawnGroupNode_active(spawn_group_node_2) == ebx)
	{
		g_esp = g_esp + 0xA8u;
		return result;
	}
	launching = SpawnGroupNode_launching(spawn_group_node_2);
	if (launching != ebx)
	{
		if (launching != GameObjectLastHandle)
		{
			GameObjectFromHandle(launching, &object, &ignored, &ignored_2);
			launching_object = object;
		}
		else
			launching_object = GameObjectLastObject;
		if (launching_object != ebx)
		{
			PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node_2), &carried_object, &ignored);
			if (carried_object != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node_2), &carried_object, &ignored);
				GameObjectFromHandle(carried_object, &carried, &ignored, &ignored_2);
			}
			else
				carried = GameObjectLastObject;
			if (carried == ebx)
			{
				vcSceneObjectChangeFlags(Entity_model(launching_object), ebx, 0x10u);
				groups_result = vcSceneObjectSetCollisionGroups(Entity_model(launching_object), 0x1010u);
				SpawnGroupNode_launching(spawn_group_node_2) = ebx;
				SpawnGroupNode_active(spawn_group_node_2) = ebx;
				g_esp = g_esp + 0xA8u;
				return groups_result;
			}
			MEM32(frame + 4u) = MEM32(MEM32(MEM32(carried) + 0x30u));
			VectorSubtract(frame + 0x9Cu, launching_object + 8u, carried + 8u);
			result = frame + 0x9Cu;
			dot = Vector3DotProduct(result, frame + 0x9Cu);
			f1 = x87_round(FLOAT_AT(frame + 4u) * FLOAT_AT(frame + 4u));
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f1, dot, 0u);
			if (!(f1 <= dot))
			{
				g_esp = g_esp + 0xA8u;
				return result;
			}
			vcSceneObjectChangeFlags(Entity_model(launching_object), ebx, 0x10u);
			vcSceneObjectSetCollisionGroups(Entity_model(launching_object), 0x1010u);
		}
		SpawnGroupNode_launching(spawn_group_node_2) = ebx;
	}
	spawned_all = SpawnGroupNodeHasSpawnedAll(spawn_group_node_handle);
	if (spawned_all != 0u)
	{
		Node_state(spawn_group_node_2) = 2;
		g_esp = g_esp + 0xA8u;
		return spawned_all;
	}
	result = SpawnGroupNode_spawn_mode(spawn_group_node_2);
	if (result == 1u || result == 5u)
		L_09FD13 = true;
	else
	{
		if (result != 3u)
		{
			do
			{
				if (L_09FCFE || result != 2u)
				{
					if (L_09FCFE || result != 4u)
					{
						if (!L_09FCFE)
						{
							if (result != 6u)
							{
								g_esp = g_esp + 0xA8u;
								return result;
							}
							spawn_group_family = GameObjectFamily_types(GameObjectFamilies(11))[15];
							family_count = GameObjectType_entries_made(spawn_group_family);
							i = 0u;
							MEM32(frame + 4u) = 0u;
							if ((int32_t)family_count > 0)
							{
								do
								{
									other_group = MEM32((GameObjectType_size(spawn_group_family) + 0x1Cu) * i + GameObjectType_entries(spawn_group_family));
									if ((int32_t)(other_group & 0x7F800000u) > 0)
									{
										alive_count = SpawnGroupNodeCountAlive(other_group);
										MEM32(frame + 4u) = MEM32(frame + 4u) + alive_count;
									}
									i++;
								} while ((int32_t)i < (int32_t)family_count);
							}
							result = MEM32(frame + 4u);
							if (SpawnGroupNode_quota(spawn_group_node_2) <= (int32_t)result)
							{
								g_esp = g_esp + 0xA8u;
								return result;
							}
							SpawnGroupNode_quota(spawn_group_node_2) = x87_ftol((double)SpawnGroupNode_quota_base(spawn_group_node_2));
							quota_jitter = SpawnGroupNode_quota_jitter(spawn_group_node_2);
							overflow = 0u;
							zero = quota_jitter == 0u;
							negative = quota_jitter >> 31;
						}
						L_09FCFE = false;
						L_09FD13 = (negative ^ overflow) | zero;
						if (!L_09FD13)
						{
							random_number = vcRandom();
							SpawnGroupNode_quota(spawn_group_node_2) += x86_urem64(0u, random_number, (uint32_t)SpawnGroupNode_quota_jitter(spawn_group_node_2));
							L_09FD13 = true;
						}
					}
					if (!L_09FD13)
					{
						if (!L_09FD13)
						{
							result = SpawnGroupNode_spawned(spawn_group_node_2);
							if (SpawnGroupNode_quota(spawn_group_node_2) <= (int32_t)result)
							{
								g_esp = g_esp + 0xA8u;
								return result;
							}
							result = vcGameTime;
							if (result < SpawnGroupNode_next_time(spawn_group_node_2))
							{
								g_esp = g_esp + 0xA8u;
								return result;
							}
							f0 = (double)(int32_t)SpawnGroupNode_interval_jitter(spawn_group_node_2);
							SpawnGroupNode_next_time(spawn_group_node_2) = SpawnGroupNode_interval(spawn_group_node_2) * 0x3E8u + result;
							if (f0 > 0.0f)
							{
								random_number = vcRandom();
								SpawnGroupNode_next_time(spawn_group_node_2) += x86_urem64(0u, random_number, SpawnGroupNode_interval_jitter(spawn_group_node_2) * 0x3E8u);
							}
							L_09FC6F = true;
						}
					}
				}
				else
				{
					if (SpawnGroupNode_quota(spawn_group_node_2) <= SpawnGroupNode_spawned(spawn_group_node_2))
					{
						g_esp = g_esp + 0xA8u;
						return result;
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
					SpawnGroupNode_quota(spawn_group_node_2) = x87_ftol((double)SpawnGroupNode_quota_base(spawn_group_node_2));
					t1 = SpawnGroupNode_quota_jitter(spawn_group_node_2);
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
				result = vcGameTime;
				if (result < SpawnGroupNode_next_time(spawn_group_node_2))
				{
					g_esp = g_esp + 0xA8u;
					return result;
				}
				f0 = (double)(int32_t)SpawnGroupNode_interval_jitter(spawn_group_node_2);
				SpawnGroupNode_next_time(spawn_group_node_2) = SpawnGroupNode_interval(spawn_group_node_2) * 0x3E8u + result;
				L_09FD13 = !(f0 > 0.0f);
				if (!L_09FD13)
				{
					random_number = vcRandom();
					SpawnGroupNode_next_time(spawn_group_node_2) += x86_urem64(0u, random_number, SpawnGroupNode_interval_jitter(spawn_group_node_2) * 0x3E8u);
					L_09FD13 = true;
				}
			}
		}
	}
	if (L_09FD13)
	{
		attached_entity = EmitterGetAttachedEntity(spawn_group_node_2);
		if (attached_entity != 0u)
		{
			PlayerStandInEntityNodeGetObject(Node_parent(spawn_group_node_2), &carried_object, &ignored);
			if (carried_object != GameObjectLastHandle)
			{
				GameObjectFromHandle(carried_object, &object, &ignored, &ignored_2);
				carried_2 = object;
			}
			else
				carried_2 = GameObjectLastObject;
			eax = 0u;
			point_count = 1u;
			MEM32(frame + 0x1Cu) = 1u;
			if (carried_2 == 0u)
			{
				SpawnGroupNode_launching(spawn_group_node_2) = eax;
				SpawnGroupNode_active(spawn_group_node_2) = eax;
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			embedded_child_index = ObjectFindEmbeddedChildIndex(MEM32(carried_2 + 0x194u), SpawnText_VA);
			points = SpawnGroupNode_points(spawn_group_node_2);
			SceneObjectGetAttachedTransform(MEM32(carried_2 + 0x194u), embedded_child_index, points + 0xCu, points, &ignored_3, &ignored);
			SpawnGroupNode_point_count(spawn_group_node_2) = point_count;
		}
		if ((uint32_t)SpawnGroupNode_placement(spawn_group_node_2) == 0u)
		{
			ObjectHandleIsAlive(Players(0), &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				player_handle = Players(0);
				if (player_handle != GameObjectLastHandle)
					GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				else
					player = GameObjectLastObject;
				entity_handle = Player_entity_handle(player);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				point_index = 0u;
				if (SpawnGroupNode_point_count(spawn_group_node_2) <= 0)
					SpawnGroupNode_point(spawn_group_node_2) = (int16_t)MEM16(frame + 0x18u);
				else
				{
					point_short = 0u;
					position = entity + 8u;
					do
					{
						point_offset = (point_short * 3u) << 4;
						distance = VectorDistance(position, SpawnGroupNode_points(spawn_group_node_2) + point_offset);
						if (distance > FLOAT_AT(frame + 0x14u))
						{
							MEMF(frame + 0x14u) = (float)distance;
							MEM32(frame + 0x18u) = point_index;
						}
						ray_clear = SceneRaycastIsClear(position, SpawnGroupNode_points(spawn_group_node_2) + point_offset);
						if (ray_clear == 0u)
							MEM32(frame) = point_index;
						point_index++;
						point_short = (int16_t)point_index;
					} while ((int32_t)point_short < SpawnGroupNode_point_count(spawn_group_node_2));
					if (MEM16(frame) != 0xFFFFu)
						SpawnGroupNode_point(spawn_group_node_2) = (int16_t)MEM16(frame);
					else
						SpawnGroupNode_point(spawn_group_node_2) = (int16_t)MEM16(frame + 0x18u);
				}
			}
		}
		on_carrier = MEM32(frame + 0x1Cu);
		type_spawned = 0u;
		MEM32(frame + 0x18u) = 0u;
		if (on_carrier == 0u)
		{
			result = (uint32_t)SpawnGroupNode_counts(spawn_group_node_2)[2] + SpawnGroupNode_counts(spawn_group_node_2)[1] + SpawnGroupNode_counts(spawn_group_node_2)[0];
			if ((int32_t)result <= (int32_t)type_spawned)
			{
				g_esp = g_esp + 0xA8u;
				return result;
			}
			type_ptr_2 = spawn_group_node_2 + 0x454u;
			MEM32(frame + 4u) = type_ptr_2;
		}
		else
		{
			type_ptr_2 = spawn_group_node_2 + 0x454u;
			result = 1u;
			MEM32(frame + 4u) = type_ptr_2;
		}
		for (;;)
		{
			members_made = SpawnGroupNode_members_made(spawn_group_node_2);
			edx = 0u;
			result--;
			MEM32(frame + 0x14u) = result;
			if (SpawnGroupNode_member_limit(spawn_group_node_2) <= (int32_t)members_made)
				break;
			if ((uint32_t)SpawnGroupNode_placement(spawn_group_node_2) == 1u)
			{
				t3 = SpawnGroupNode_point(spawn_group_node_2) + 1u;
				next_point = t3;
				SpawnGroupNode_point(spawn_group_node_2) = next_point;
				if ((int32_t)t3 < 0 || SpawnGroupNode_point_count(spawn_group_node_2) <= (int32_t)next_point)
					SpawnGroupNode_point(spawn_group_node_2) = edx;
			}
			MEMF(frame + 8u) = (float)FLOAT_AT(((SpawnGroupNode_point(spawn_group_node_2) * 3u) << 4) + SpawnGroupNode_points(spawn_group_node_2));
			MEMF(frame + 0xCu) = (float)FLOAT_AT(((SpawnGroupNode_point(spawn_group_node_2) * 3u) << 4) + SpawnGroupNode_points(spawn_group_node_2) + 4u);
			MEMF(frame + 0x10u) = (float)FLOAT_AT(((SpawnGroupNode_point(spawn_group_node_2) * 3u) << 4) + SpawnGroupNode_points(spawn_group_node_2) + 8u);
			x86_rep_stos32(frame + 0x34u, 0u, 0x17u);
			spawn_y = MEM32(frame + 0xCu);
			MEM32(frame + 0x68u) = 0u;
			MEM32(frame + 0x40u) = 0u;
			MEM32(frame + 0x44u) = 0u;
			MEM32(frame + 0x48u) = 0u;
			MEM32(frame + 0x34u) = MEM32(frame + 8u);
			MEM32(frame + 0x3Cu) = MEM32(frame + 0x10u);
			t4 = SpawnGroupNode_placement(spawn_group_node_2);
			MEM32(frame + 0x70u) = edx;
			MEM32(frame + 0x74u) = edx;
			MEM32(frame + 0x38u) = spawn_y;
			if (t4 == edx)
			{
				number = type_spawned;
				number_high = (int32_t)number >> 31;
				t5 = x86_srem64(number_high, number, 3u);
				MEM32(frame) = (MEM32(frame + 0x90u + t5 * 4u) * 5u) << 2;
				f0 = (double)(int32_t)MEM32(frame);
				MEM32(frame) = (x86_sdiv64(number_high, number, 3u) * 5u) << 3;
				MEMF(frame + 0x34u) = (float)x87_round(f0 + FLOAT_AT(frame + 8u));
				MEMF(frame + 0x3Cu) = (float)x87_round((double)(int32_t)MEM32(frame) + FLOAT_AT(frame + 0x10u));
			}
			if ((double)LevelBoundsMax(0) < FLOAT_AT(frame + 0x34u))
				MEMF(frame + 0x34u) = LevelBoundsMax(0);
			if ((double)LevelBoundsMin(0) > FLOAT_AT(frame + 0x34u))
				MEMF(frame + 0x34u) = LevelBoundsMin(0);
			if ((double)LevelBoundsMax(1) < FLOAT_AT(frame + 0xCu))
				MEMF(frame + 0x38u) = LevelBoundsMax(1);
			if ((double)LevelBoundsMin(1) > FLOAT_AT(frame + 0x38u))
				MEMF(frame + 0x38u) = LevelBoundsMin(1);
			if ((double)LevelBoundsMax(2) < FLOAT_AT(frame + 0x3Cu))
				MEMF(frame + 0x3Cu) = LevelBoundsMax(2);
			if ((double)LevelBoundsMin(2) > FLOAT_AT(frame + 0x3Cu))
				MEMF(frame + 0x3Cu) = LevelBoundsMin(2);
			MatrixGetHeadingPitchRoll(((SpawnGroupNode_point(spawn_group_node_2) * 3u) << 4) + SpawnGroupNode_points(spawn_group_node_2) + 0xCu, frame + 0x24u, frame + 0x28u, frame + 0x2Cu);
			heading = MEM32(frame + 0x24u);
			pitch = MEM32(frame + 0x28u);
			MEM32(frame + 0x48u) = MEM32(frame + 0x2Cu);
			type_index = MEM32(frame + 0x18u);
			MEM32(frame + 0x40u) = heading;
			MEM32(frame + 0x44u) = pitch;
			MEM32(frame + 0x4Cu) = 0u;
			MEM32(frame + 0x50u) = 0u;
			MEM32(frame + 0x54u) = 0u;
			if ((int32_t)type_index >= 0 && (int32_t)type_index < 2 && (int32_t)MEM32(type_ptr_2 - 4u) <= (int32_t)type_spawned)
			{
				type_spawned = 0u;
				if ((int32_t)MEM32(type_ptr_2) > 0 && (int32_t)MEM32(type_ptr_2 - 0xCu) > 0)
				{
					type_ptr_2 += 4u;
					MEM32(frame + 0x18u) = type_index + 1u;
					MEM32(frame + 4u) = type_ptr_2;
				}
			}
			side = SpawnGroupNode_side(spawn_group_node_2);
			MEM32(frame + 0x20u) = type_spawned + 1u;
			MEM32(frame + 0x78u) = 0xFFFFFFFFu;
			if (side != 2u)
				MEM32(frame + 0x78u) = side;
			GameObjectCreate(2u, MEM32(type_ptr_2 - 0x10u), frame + 0x34u, 0x5Cu, &result, &ignored, &ignored_2);
			result_3 = result;
			MEM32(frame + 0x30u) = result_3;
			if (result_3 == 0u)
				break;
			if (result_3 != GameObjectLastHandle)
			{
				GameObjectFromHandle(result_3, &object, &ignored, &ignored_2);
				member = object;
			}
			else
				member = GameObjectLastObject;
			Entity_friendly_reticle(member) = SpawnGroupNode_friendly_reticle(spawn_group_node_2);
			on_carrier = MEM32(frame + 0x1Cu);
			Entity_launch_speed(member) = SpawnGroupNode_launch_speed(spawn_group_node_2);
			if (on_carrier != 0u)
			{
				vcSceneObjectChangeFlags(Entity_model(member), 0x10u, 0u);
				vcSceneObjectSetCollisionGroups(Entity_model(member), 0x1010u);
				SpawnGroupNode_launching(spawn_group_node_2) = result_3;
			}
			if (MEM32(EntitySpec_walks(Entity_spec(member))) != 0u)
			{
				LevelTerrainGetHeight(member + 8u, &ignored_3, &type_ptr_2, &spawn_group_node_2, &height);
				MEMF(frame) = (float)height;
				if (height != -1.0)
				{
					member_type = Entity_spec(member);
					if (member_type == 0u)
						f0 = 2e+01;
					else
						f0 = FLOAT_AT(EntitySpec_radius(member_type));
					if (x87_round((double)Entity_position(member)[1] - f0) < FLOAT_AT(frame))
						Entity_position(member)[1] = (float)x87_round(f0 + FLOAT_AT(frame));
				}
			}
			entity_ai = EntityAIAllocate(MEM32(type_ptr_2 + 8u));
			Entity_ai(member) = entity_ai;
			entity_ai = EntityAIFromIndex(entity_ai);
			entity_ai_3 = entity_ai;
			EntityAI_behaviour_instance(entity_ai_3) = -1;
			EntityAI_kind(entity_ai_3) = 1;
			EntityAI_attention_radius(entity_ai_3) = SpawnGroupNode_attention_radius(spawn_group_node_2);
			battle_range = SpawnGroupNode_battle_range(spawn_group_node_2);
			EntityAI_battle_range(entity_ai_3) = battle_range;
			if (battle_range == 0u)
				EntityAI_battle_range(entity_ai_3) = 0x3E8;
			type_ptr = MEM32(frame + 4u);
			EntityAI_group_limit(entity_ai_3) = MEM32(type_ptr + 0x14u);
			EntityAI_unused_after_group_limit(entity_ai_3) = SpawnGroupNode_unused_after_group_limit(spawn_group_node_2);
			EntityAI_behaviour(entity_ai_3) = MEM32(type_ptr + 8u);
			EntityAI_origin(entity_ai_3)[0] = MEMF(frame + 8u);
			EntityAI_origin(entity_ai_3)[1] = MEMF(frame + 0xCu);
			EntityAI_origin(entity_ai_3)[2] = MEMF(frame + 0x10u);
			EntityAI_destination(entity_ai_3)[0] = MEMF(frame + 8u);
			EntityAI_destination(entity_ai_3)[1] = MEMF(frame + 0xCu);
			EntityAI_destination(entity_ai_3)[2] = MEMF(frame + 0x10u);
			EntityAI_transform(entity_ai_3) = SpawnGroupNode_ai_transform(spawn_group_node_2);
			EntityAI_start_mode(entity_ai_3) = SpawnGroupNode_ai_start_mode(spawn_group_node_2);
			EntityAI_skill(entity_ai_3) = SpawnGroupNode_skill(spawn_group_node_2);
			EntityAI_skill_tier(entity_ai_3) = SpawnGroupNode_skill_tier(spawn_group_node_2);
			AISetAimScatterFromSkill(entity_ai_3);
			EntityAISetSkillTier(entity_ai_3);
			EntityAI_group_mode(entity_ai_3) = SpawnGroupNode_group_mode(spawn_group_node_2);
			EntityAI_group_spacing(entity_ai_3) = SpawnGroupNode_group_spacing(spawn_group_node_2);
			EntityAI_formation(entity_ai_3) = SpawnGroupNode_formation(spawn_group_node_2);
			EntityAI_activity_radius(entity_ai_3) = SpawnGroupNode_activity_radius(spawn_group_node_2);
			EntityAI_group_id(entity_ai_3) = SpawnGroupNode_group_id(spawn_group_node_2);
			EntityAI_group_refresh(entity_ai_3) = SpawnGroupNode_group_refresh(spawn_group_node_2);
			EntityAI_channels(entity_ai_3) = SpawnGroupNode_ai_channels(spawn_group_node_2);
			EntityAISetKind(type_ptr, EntityAIs_VA, member, EntitySpec_ai_flags(Entity_spec(member)));
			EntityAI_assigned_target(entity_ai_3) = SpawnGroupNode_target(spawn_group_node_2);
			EntityAI_target_type(entity_ai_3) = SpawnGroupNode_target_type(spawn_group_node_2);
			target_flags_ptr = entity_ai_3 + 8u;
			FlagsSetMask(target_flags_ptr, 1u, SpawnGroupNode_ai_flag_settings(spawn_group_node_2)[0]);
			FlagsSetMask(target_flags_ptr, 4u, SpawnGroupNode_ai_flag_settings(spawn_group_node_2)[1]);
			FlagsSetMask(target_flags_ptr, 2u, SpawnGroupNode_ai_flag_settings(spawn_group_node_2)[2]);
			FlagsSetMask(target_flags_ptr, 8u, SpawnGroupNode_ai_flag_settings(spawn_group_node_2)[3]);
			FlagsSetMask(target_flags_ptr, 0x20u, SpawnGroupNode_ai_flag_settings(spawn_group_node_2)[4]);
			FlagsSetMask(entity_ai_3, 8u, SpawnGroupNode_ai_flags(spawn_group_node_2) & 8u);
			FlagsSetMask(entity_ai_3, 0x10u, SpawnGroupNode_ai_flags(spawn_group_node_2) & 0x10u);
			FlagsSetMask(entity_ai_3, 0x20u, SpawnGroupNode_ai_flags(spawn_group_node_2) & 0x20u);
			FlagsSetMask(entity_ai_3, 0x100u, SpawnGroupNode_ai_flags(spawn_group_node_2) & 0x100u);
			EntityAI_flags(entity_ai_3) |= 4u;
			side = SpawnGroupNode_side(spawn_group_node_2);
			if (side != 2u)
			{
				Entity_side(member) = side;
				EntityAI_team(entity_ai_3) = SpawnGroupNode_side(spawn_group_node_2);
			}
			else
			{
				Entity_side(member) = -1;
				EntityAI_team(entity_ai_3) = -1;
			}
			result_2 = MEM32(frame + 0x30u);
			EntityAI_owner(entity_ai_3) = result_2;
			theme = SpawnGroupNode_theme(spawn_group_node_2);
			if (theme != 0xFFFFFFFFu)
				AISetTheme(entity_ai_3, theme);
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			AIInitialize(entity_ai_3, entity);
			SpawnGroupNode_members(spawn_group_node_2)[(int32_t)((uint32_t)SpawnGroupNode_members_made(spawn_group_node_2))] = result_2;
			SpawnGroupNode_alive(spawn_group_node_2)[(int32_t)((uint32_t)SpawnGroupNode_members_made(spawn_group_node_2))] = 1u;
			path = SpawnGroupNode_path(spawn_group_node_2);
			members_made_2 = SpawnGroupNode_members_made(spawn_group_node_2) + 1u;
			SpawnGroupNode_spawned(spawn_group_node_2)++;
			SpawnGroupNode_members_made(spawn_group_node_2) = members_made_2;
			if (path != 0u && (path & 0x3F800u) == 0x7000u)
			{
				AILeavePath(entity_ai_3);
				path_2 = SpawnGroupNode_path(spawn_group_node_2);
				if ((path_2 & 0x3F800u) == 0x7000u)
				{
					path_options = SpawnGroupNode_path_options(spawn_group_node_2);
					direction = 1u;
					if (((path_options >> 8) & 2u) != 0u)
						direction = 0xFFFFFFFFu;
					AIAssignPath(entity_ai_3, path_2, direction, path_options);
				}
			}
			result = MEM32(frame + 0x14u);
			if ((int32_t)result <= 0)
				break;
			result = MEM32(frame + 0x14u);
			type_spawned = MEM32(frame + 0x20u);
			type_ptr_2 = MEM32(frame + 4u);
		}
		g_esp = g_esp + 0xA8u;
		return result;
	}
}

/* A spawn group's update as installed: SpawnGroupNodeUpdate with its handle. */
uint32_t SpawnGroupNodeUpdateFromHandle(uint32_t entry)
{
	return SpawnGroupNodeUpdate(GameObjectEntry_handle(entry));
}

/* A SpawnGroupNode's start: copies the template, makes room for three points, no members, the spawn
   settings at their defaults, installs its update and makes the points' PointNodes. */
void SpawnGroupNodeInitialize(uint32_t data, uint32_t node, uint32_t entry, uint32_t handle)
{
	uint32_t edi = 0, edx = 0, member_ptr = 0, node_start = 0, points = 0, remaining = 0, spawn_group_node = 0, spawn_group_node_handle = 0;
	uint32_t entry_2 = 0;
	uint32_t t1 = 0;

	entry_2 = entry;
	spawn_group_node_handle = handle;
	node_start = data;
	spawn_group_node = node;
	edx = NodeInitFromStart(spawn_group_node_handle, node_start);
	Node_flags(spawn_group_node) |= 0x142u;
	GameObjectEntry_update(entry_2) = SpawnGroupNodeUpdateFromHandle_VA;
	edi = 0u;
	if ((int32_t)NodeStart_argument(node_start) < 0)
		return;
	SpawnGroupNode_point_capacity(spawn_group_node) = 3;
	g_edx = edx;
	x86_call(crt_malloc, 0x000A067Fu, 1, 0x90u);
	points = g_eax;
	SpawnGroupNode_points(spawn_group_node) = points;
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
	SpawnGroupNode_activity_radius(spawn_group_node) = 0.0f;
	SpawnGroupNode_group_limits(spawn_group_node)[0] = edi;
	SpawnGroupNode_group_limits(spawn_group_node)[1] = edi;
	SpawnGroupNode_group_limits(spawn_group_node)[2] = edi;
	SpawnGroupNode_unused_word_488(spawn_group_node) = edi;
	SpawnGroupNode_unused_word_478(spawn_group_node) = edi;
	SpawnGroupNode_side(spawn_group_node) = edi;
	SpawnGroupNode_unused_after_group_limit(spawn_group_node) = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[0] = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[1] = edi;
	SpawnGroupNode_behaviours(spawn_group_node)[2] = edi;
	SpawnGroupNode_skill_tier(spawn_group_node) = edi;
	SpawnGroupNode_interval(spawn_group_node) = edi;
	SpawnGroupNode_unused_word_440(spawn_group_node) = edi;
	SpawnGroupNode_member_limit(spawn_group_node) = edi;
	SpawnGroupNode_spawn_mode(spawn_group_node) = edi;
	SpawnGroupNode_members_made(spawn_group_node) = edi;
	SpawnGroupNode_ai_transform(spawn_group_node) = edi;
	SpawnGroupNode_ai_start_mode(spawn_group_node) = edi;
	SpawnGroupNode_quota_base(spawn_group_node) = 0.0f;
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
	SpawnGroupNode_launch_speed(spawn_group_node) = 0.0f;
	member_ptr = spawn_group_node + 0x27Cu;
	remaining = 0x64u;
	do
	{
		MEM32(member_ptr - 0x194u) = edi;
		MEM32(member_ptr) = edi;
		t1 = remaining;
		remaining = t1 - 1u;
		member_ptr += 4u;
	} while (t1 != 1u);
	SpawnGroupNodeCreatePoints(spawn_group_node, spawn_group_node_handle);
}

/* The SpawnGroupNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SpawnGroupNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_4 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, member_ptr = 0, remaining = 0, spawn_group_node = 0, spawn_group_node_2 = 0;
	uint32_t object_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	object_2 = object;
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
							spawn_group_node_2 = object_2;
							g_edx = game_object_entry;
							x86_call(crt_free, 0x000A0A21u, 1, SpawnGroupNode_points(spawn_group_node_2));
							SpawnGroupNode_points(spawn_group_node_2) = 0u;
							return 1u;
						}
						data_4 = data;
						member_ptr = object + 0xE8u;
						remaining = 0x64u;
						do
						{
							member = MEM32(member_ptr);
							if (member != 0u)
								GameObjectSendMessage(0x3EDu, handle, member, data_4, 4u, 0u, &ignored, &ignored_2, &ignored_3);
							member_ptr += 4u;
							t1 = remaining;
							remaining = t1 - 1u;
						} while (t1 != 1u);
						return 1u;
					}
					data_4 = data;
					member_ptr = object + 0xE8u;
					remaining = 0x64u;
					do
					{
						member = MEM32(member_ptr);
						if (member != 0u)
							GameObjectSendMessage(0x3F1u, handle, member, data_4, 4u, 0u, &ignored, &ignored_2, &ignored_3);
						member_ptr += 4u;
						t2 = remaining;
						remaining = t2 - 1u;
					} while (t2 != 1u);
					return 1u;
				}
				spawn_group_node_2 = object;
				Node_state(spawn_group_node_2) = 1;
				SpawnGroupNodeUpdate(handle);
				Node_state(spawn_group_node_2) = 2;
				return 1u;
			}
			data_4 = data;
			member_ptr = object + 0xE8u;
			remaining = 0x64u;
			do
			{
				member = MEM32(member_ptr);
				if (member != 0u)
					GameObjectSendMessage(0xF001u, handle, member, data_4, 0x28u, 0u, &ignored, &ignored_2, &ignored_3);
				member_ptr += 4u;
				t3 = remaining;
				remaining = t3 - 1u;
			} while (t3 != 1u);
			return 1u;
		}
		spawn_group_node_2 = object;
		SpawnGroupNodeDraw(handle, spawn_group_node_2, data);
		return 1u;
	}
	spawn_group_node = object;
	SpawnGroupNodeInitialize(data, spawn_group_node, game_object_entry, handle);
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
	uint32_t collect_changed = 0, collect_changed_2 = 0, ignored = 0, ignored_2 = 0, list_2 = 0, object = 0, object_handle_2 = 0, result = 0, sky_water_node = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		sky_water_node = object;
	}
	else
		sky_water_node = GameObjectLastObject;
	list_2 = list;
	collect_changed_2 = Node_Collect(object_handle_2, list_2);
	collect_changed = collect_changed_2;
	result = vcObjectCollectChanged(MEM32(sky_water_node + 0xD4u), list_2);
	result |= collect_changed;
	return result;
}

/* The WaterNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t WaterNode_Shutdown(void)
{
	uint32_t esi = 0, secondary_scene = 0, vc_particle_system_handle = 0, vc_sound_handle = 0;

	secondary_scene = WaterSecondaryScene;
	esi = 0u;
	if (secondary_scene != 0u)
	{
		vcObjectRelease(secondary_scene);
		WaterSecondaryScene = esi;
	}
	vc_particle_system_handle = WaterPrimaryScene;
	if (vc_particle_system_handle != esi)
	{
		vcObjectRelease(vc_particle_system_handle);
		WaterPrimaryScene = esi;
	}
	if ((uint32_t)WaterSoundsMade != esi)
	{
		vcObjectListRelease(WaterSplashSounds_VA);
		vcObjectListRelease(WaterSplashSounds(1));
		vcObjectListRelease(WaterSplashSounds(2));
		vcObjectListRelease(WaterBulletHitSounds_VA);
	}
	vc_sound_handle = WaterThunderSound;
	WaterSoundsMade = esi;
	if (vc_sound_handle != esi)
	{
		g_eax = vc_sound_handle;
		vc_sound_handle = vcObjectRelease(vc_sound_handle);
		WaterThunderSound = esi;
		WaterThunderTime = esi;
	}
	return vc_sound_handle;
}

/* Hands back the word at +0xD0 of the node a handle names (the first word of its type's own record: a
   Node's base record is 0xD0 long), or -1 when the handle names none. It means something else in each
   type (SkyNode.kind, ...); PlayerViewRender and GameFrameProcess draw the screen quads of the nodes
   where it is 2. */
void WaterNodeGetKind(uint32_t node_handle, uint32_t *p_node_kind, uint32_t *p_ecx)
{
	uint32_t ignored = 0, water_node = 0, water_node_handle = 0;

	water_node_handle = node_handle;
	if (water_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(water_node_handle, &water_node, p_ecx, &ignored);
	else
		water_node = GameObjectLastObject;
	if (water_node != 0u)
	{
		*p_node_kind = WaterNode_kind(water_node);
		return;
	}
	*p_node_kind = 0xFFFFFFFFu;
}

/* Plays one of the three splash sounds, picked at random, at a point. */
uint32_t WaterPlayRandomSplash(uint32_t point)
{
	uint32_t object_handle = 0, random_number = 0, result = 0;
	uint32_t point_2 = 0;

	result = WaterSoundsMade;
	if (result != 0u)
	{
		random_number = vcRandomCosmetic();
		point_2 = point;
		object_handle = vcObjectListGetNext(x86_urem64(0u, random_number, 3u) * 9u * 8u + WaterSplashSounds_VA);
		result = vcSoundPlayAtPoint(object_handle, point_2);
	}
	return result;
}

/* When the water sounds are loaded, plays the BulletHitsWaterMWavText sound at 0x20F248 at point through
   vcObjectListGetNext and vcSoundPlayAtPoint. */
uint32_t WaterPlayBulletHitSound(uint32_t point)
{
	uint32_t object_handle = 0, result = 0;
	uint32_t point_2 = 0;

	result = WaterSoundsMade;
	if (result != 0u)
	{
		point_2 = point;
		object_handle = vcObjectListGetNext(WaterBulletHitSounds_VA);
		result = vcSoundPlayAtPoint(object_handle, point_2);
	}
	return result;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	uint32_t at_4;
	union { uint32_t u; float f; } at_8;
} WaterNodesUpdateWithThunder_Locals;

/* Each frame, draws the rain or dust of the water nodes of kind 1 and, every 9 to 29 seconds outside the
   editor, rolls thunder from a random place high above. */
uint32_t WaterNodesUpdateWithThunder(uint32_t ecx, uint32_t camera)
{
	WaterNodesUpdateWithThunder_Locals *local = NULL;
	uint32_t cache_data = 0, camera_2 = 0, family_count = 0, frame = 0, i = 0, ignored = 0, object = 0, random_number = 0, vc_object_cache_handle = 0, vc_sound_handle = 0, water_family = 0, water_handle = 0, water_node = 0;
	uint32_t family_count_2 = 0;
	double random_spread = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (WaterNodesUpdateWithThunder_Locals *)XBOX_PTR(frame);
	water_family = GameObjectFamily_types(GameObjectFamilies(11))[16];
	family_count = GameObjectType_entries_made(water_family);
	i = 0u;
	family_count_2 = family_count;
	if ((int32_t)family_count <= 0)
	{
		g_esp = g_esp + 0xCu;
		return family_count;
	}
	camera_2 = camera;
	do
	{
		water_handle = MEM32((GameObjectType_size(water_family) + 0x1Cu) * i + GameObjectType_entries(water_family));
		if ((int32_t)(water_handle & 0x7F800000u) > 0)
		{
			if (water_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(water_handle, &object, &ecx, &ignored);
				water_node = object;
			}
			else
				water_node = GameObjectLastObject;
			if (MEM32(water_node + 0xD0u) == 1u)
			{
				vc_object_cache_handle = MEM32(water_node + 0xD4u);
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
						cache_data = 0u;
					else
					{
						vcObjectCacheHandle = vc_object_cache_handle;
						ecx = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
						cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + ecx);
						vcObjectCacheData = cache_data;
					}
				}
				else
					cache_data = vcObjectCacheData;
				if (MEM32(cache_data) == 1u && WaterThunderSound != 0u && (uint32_t)WaterThunderTime < vcGameTime && EditorModeOn == 0u)
				{
					local->at_0.u = 0u;
					local->at_4 = 0u;
					local->at_8.u = 0u;
					random_spread = vcRandomCosmeticSpread();
					local->at_4 = 0x447A0000u;
					local->at_0.f = (float)x87_round(random_spread * 6e+03);
					random_spread = vcRandomCosmeticSpread();
					vc_sound_handle = WaterThunderSound;
					local->at_8.f = (float)x87_round(random_spread * 6e+03);
					vcSoundPlayAtPoint(vc_sound_handle, frame);
					random_number = vcRandomCosmetic();
					WaterThunderTime = x86_urem64(0u, random_number, 0x4E20u) + vcGameTime + 0x251Cu;
				}
				ecx = vcLineEffectDraw(MEM32(water_node + 0xD4u), camera_2, 0u, 0u, 0u);
			}
		}
		family_count = family_count_2;
		i++;
	} while ((int32_t)i < (int32_t)family_count);
	g_esp = g_esp + 0xCu;
	return family_count;
}

typedef volatile struct
{
	float at_0;
	uint8_t gap_4[4];
	float at_8[2];
	uint8_t gap_10[4];
	float at_14;
} WaterNodeFindObjectAtPoint_Locals;

/* The water that a point lies over, by x and z, among the water nodes of kind 0; 0 for none. */
void WaterNodeFindObjectAtPoint(uint32_t point, uint32_t *p_water_handle, uint32_t *p_ecx)
{
	WaterNodeFindObjectAtPoint_Locals *local = NULL;
	uint32_t cache_data = 0, family_count = 0, frame = 0, i = 0, ignored = 0, object = 0, vc_object_cache_handle = 0, vector3 = 0, water_family = 0, water_handle = 0, water_node = 0;
	uint32_t family_count_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (WaterNodeFindObjectAtPoint_Locals *)XBOX_PTR(frame);
	water_family = GameObjectFamily_types(GameObjectFamilies(11))[16];
	family_count = GameObjectType_entries_made(water_family);
	i = 0u;
	family_count_2 = family_count;
	if ((int32_t)family_count <= 0)
	{
		*p_water_handle = 0u;
		g_esp = g_esp + 0x18u;
		return;
	}
	vector3 = point;
	for (;;)
	{
		water_handle = MEM32((GameObjectType_size(water_family) + 0x1Cu) * i + GameObjectType_entries(water_family));
		if ((int32_t)(water_handle & 0x7F800000u) > 0)
		{
			if (water_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(water_handle, &object, p_ecx, &ignored);
				water_node = object;
			}
			else
				water_node = GameObjectLastObject;
			if (MEM32(water_node + 0xD0u) == 0u)
			{
				vc_object_cache_handle = MEM32(water_node + 0xD4u);
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u)
					{
						vcObjectCacheHandle = vc_object_cache_handle;
						*p_ecx = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
						cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + *p_ecx);
						vcObjectCacheData = cache_data;
						if (cache_data != 0u)
						{
							*p_ecx = BoundingBoxTransformByMatrix(frame, cache_data + 0x60u, cache_data, cache_data + 0x24u);
							if ((double)Vector3_x(vector3) >= (double)local->at_0 && (double)Vector3_x(vector3) <= (double)local->at_8[1] && (double)Vector3_z(vector3) >= (double)local->at_8[0] && (double)Vector3_z(vector3) <= (double)local->at_14)
								break;
						}
					}
				}
				else
				{
					cache_data = vcObjectCacheData;
					if (cache_data != 0u)
					{
						*p_ecx = BoundingBoxTransformByMatrix(frame, cache_data + 0x60u, cache_data, cache_data + 0x24u);
						if ((double)Vector3_x(vector3) >= (double)local->at_0 && (double)Vector3_x(vector3) <= (double)local->at_8[1] && (double)Vector3_z(vector3) >= (double)local->at_8[0] && (double)Vector3_z(vector3) <= (double)local->at_14)
							break;
					}
				}
			}
		}
		i++;
		if ((int32_t)family_count_2 <= (int32_t)i)
		{
			*p_water_handle = 0u;
			g_esp = g_esp + 0x18u;
			return;
		}
	}
	*p_water_handle = MEM32(water_node + 0xD4u);
	g_esp = g_esp + 0x18u;
}

/* Loads anew the two particle systems the water nodes share, the ripples' and the splashes' (the two
   names given); when reregister is set it first takes them off every water node and then gives the new
   ones back. */
void WaterObjectsRebuild(uint32_t primary_name, uint32_t secondary_name, uint32_t reregister)
{
	uint32_t esi = 0, family_count = 0, i = 0, ignored = 0, ignored_2 = 0, name_ptr = 0, object = 0, scene_data = 0, secondary_scene = 0, vc_particle_system_handle = 0, water_family = 0, water_handle = 0, water_node = 0, water_primary_scene = 0, water_secondary_scene = 0;
	uint32_t reregister_2 = 0, secondary_name_2 = 0, primary_name_2 = 0;

	primary_name_2 = primary_name;
	secondary_name_2 = secondary_name;
	reregister_2 = reregister;
	esi = 0u;
	if (reregister != 0u)
	{
		water_family = GameObjectFamily_types(GameObjectFamilies(11))[16];
		family_count = GameObjectType_entries_made(water_family);
		i = 0u;
		if ((int32_t)esi < (int32_t)family_count)
		{
			do
			{
				water_handle = MEM32((GameObjectType_size(water_family) + 0x1Cu) * i + GameObjectType_entries(water_family));
				if ((int32_t)(water_handle & 0x7F800000u) > 0)
				{
					if (water_handle != GameObjectLastHandle)
					{
						GameObjectFromHandle(water_handle, &object, &ignored, &ignored_2);
						water_node = object;
					}
					else
						water_node = GameObjectLastObject;
					if (MEM32(water_node + 0xD0u) == 0u)
					{
						WaterSetRippleParticles(MEM32(water_node + 0xD4u), 0u);
						ObjectSetSecondarySceneObject(MEM32(water_node + 0xD4u), 0u);
					}
					esi = 0u;
				}
				i++;
			} while ((int32_t)i < (int32_t)family_count);
		}
		secondary_scene = WaterSecondaryScene;
		if (secondary_scene != esi)
		{
			vcObjectRelease(secondary_scene);
			WaterSecondaryScene = esi;
		}
		vc_particle_system_handle = WaterPrimaryScene;
		if (vc_particle_system_handle != esi)
		{
			vcObjectRelease(vc_particle_system_handle);
			WaterPrimaryScene = esi;
		}
	}
	name_ptr = secondary_name_2;
	if (MEM8(name_ptr) != 0u && WaterSecondaryScene == esi)
	{
		water_secondary_scene = vcObjectGet(0xBu, name_ptr);
		WaterSecondaryScene = water_secondary_scene;
		if (water_secondary_scene != esi)
		{
			vcSceneObjectChangeFlags(water_secondary_scene, esi, 0x14u);
			scene_data = WaterSecondaryScene;
			vcObjectCacheResolve(&scene_data, &ignored_2);
			MEM32(scene_data + 0x104u) = esi;
			MEM32(scene_data + 0x100u) = esi;
		}
	}
	name_ptr = primary_name_2;
	if (MEM8(name_ptr) != 0u && WaterPrimaryScene == esi)
	{
		water_primary_scene = vcObjectGet(0xBu, name_ptr);
		WaterPrimaryScene = water_primary_scene;
		if (water_primary_scene != esi)
		{
			vcSceneObjectChangeFlags(water_primary_scene, esi, 0x14u);
			scene_data = WaterPrimaryScene;
			vcObjectCacheResolve(&scene_data, &ignored_2);
			MEM32(scene_data + 0x104u) = esi;
			MEM32(scene_data + 0x100u) = esi;
		}
	}
	if (reregister_2 != esi)
	{
		water_family = GameObjectFamily_types(GameObjectFamilies(11))[16];
		family_count = GameObjectType_entries_made(water_family);
		i = 0u;
		if ((int32_t)family_count <= (int32_t)esi)
			return;
		do
		{
			water_handle = MEM32((GameObjectType_size(water_family) + 0x1Cu) * i + GameObjectType_entries(water_family));
			if ((int32_t)(water_handle & 0x7F800000u) > 0)
			{
				if (water_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(water_handle, &object, &ignored, &ignored_2);
					water_node = object;
				}
				else
					water_node = GameObjectLastObject;
				if (MEM32(water_node + 0xD0u) == 0u)
				{
					WaterSetRippleParticles(MEM32(water_node + 0xD4u), WaterPrimaryScene);
					ObjectSetSecondarySceneObject(MEM32(water_node + 0xD4u), WaterSecondaryScene);
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)family_count);
	}
}

/* Gives a water node's water the shared ripple and splash particle systems, loading them first if they
   are not there (WaterObjectsRebuild). */
void WaterNodeSetSharedObjects(uint32_t node)
{
	uint32_t secondary_scene = 0, vc_particle_system_handle = 0;

	vc_particle_system_handle = WaterPrimaryScene;
	if (vc_particle_system_handle == 0u || WaterSecondaryScene == 0u)
	{
		WaterObjectsRebuild(WaterRippleParticlesText_VA, WaterNodeSplashParticlesText_VA, 0u);
		vc_particle_system_handle = WaterPrimaryScene;
	}
	if (vc_particle_system_handle != 0u)
		WaterSetRippleParticles(WaterNode_object(node), vc_particle_system_handle);
	secondary_scene = WaterSecondaryScene;
	if (secondary_scene != 0u)
		ObjectSetSecondarySceneObject(WaterNode_object(node), secondary_scene);
}

/* A WaterNode's start: copies the template, takes the water of its kind and, for water, shows it, makes
   it collidable and gives it the shared ripples and splashes. */
void WaterNodeInitialize(uint32_t node, uint32_t handle, uint32_t data)
{
	uint32_t argument = 0, cache_data = 0, object = 0, water_node = 0;

	water_node = node;
	NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	WaterNode_kind(water_node) = argument;
	if (argument == 0u)
	{
		object = vcObjectAddRef(NodeStart_object(data));
		WaterNode_object(water_node) = object;
		vcSceneObjectChangeFlags(object, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(WaterNode_object(water_node), 4u);
		WaterNodeSetSharedObjects(water_node);
	}
	else if ((int32_t)argument <= 0 || (int32_t)argument > 2)
		WaterNode_object(water_node) = 0u;
	else
	{
		object = vcObjectAddRef(NodeStart_object(data));
		WaterNode_object(water_node) = object;
	}
	if ((uint32_t)WaterNode_kind(water_node) != 2u)
	{
		Node_state(water_node) = 1;
		return;
	}
	object = WaterNode_object(water_node);
	if (object == vcObjectCacheHandle)
	{
		cache_data = vcObjectCacheData;
		if (cache_data != 0u)
			MEM32(cache_data + 0x14Cu) = 0x1CFE1u;
		Node_state(water_node) = 1;
		return;
	}
	if (object == 0u || (object & ~0xFFFFFFu) != 0u)
	{
		Node_state(water_node) = 1;
		return;
	}
	vcObjectCacheHandle = object;
	cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
	vcObjectCacheData = cache_data;
	if (cache_data != 0u)
		MEM32(cache_data + 0x14Cu) = 0x1CFE1u;
	Node_state(water_node) = 1;
}

/* The WaterNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t WaterNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, water_node = 0, water_node_3 = 0;
	uint32_t object_4 = 0;

	object_4 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		WaterNodeInitialize(object, handle, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF9u)
	{
		water_node = object;
		object_2 = WaterNode_object(water_node);
		if (object_2 == 0u || (uint32_t)WaterNode_kind(water_node) != 0u)
			return 1u;
		SceneObjectSetTransform(object_2, water_node + 0x88u, water_node + 0x7Cu);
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
		WaterNodeCopy(object_4, data);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	NodeDestroySubtree(handle, &ignored, &ignored_3);
	water_node_3 = object_4;
	vcObjectRelease(WaterNode_object(water_node_3));
	WaterNode_object(water_node_3) = 0u;
	return 1u;
}

typedef volatile struct
{
	uint8_t at_0;
	uint8_t gap_1[63];
	uint8_t at_40;
} WaterNode_Load_Locals;

/* Reads an object of the WaterNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t WaterNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	WaterNode_Load_Locals *local = NULL;
	uint32_t file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, kind = 0, kind_ptr = 0, loaded = 0, name_fill = 0, node_handle = 0, object = 0, object_handle = 0, object_handle_2 = 0, random_number = 0, type_flags = 0, version_2 = 0, water_node = 0, water_thunder_sound = 0;
	uint32_t node_handle_2 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (WaterNode_Load_Locals *)XBOX_PTR(frame);
	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle == 0u)
	{
		g_esp = g_esp + 0x80u;
		return node_handle;
	}
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		water_node = object;
	}
	else
		water_node = GameObjectLastObject;
	kind_ptr = water_node + 0xD0u;
	vcFileReadU32(file_2, kind_ptr);
	loaded = vcObjectLoad(file_2);
	kind = MEM32(kind_ptr);
	MEM32(water_node + 0xD4u) = loaded;
	if (kind != 0u || loaded == 0u)
	{
		if (kind == 2u)
		{
			vcObjectCacheResolve(&loaded, &ignored_2);
			if (loaded == 0u)
			{
				g_esp = g_esp + 0x80u;
				return node_handle_2;
			}
			MEM32(loaded + 0x14Cu) = 0x1CFE1u;
			g_esp = g_esp + 0x80u;
			return node_handle_2;
		}
		if (kind != 1u)
		{
			g_esp = g_esp + 0x80u;
			return node_handle_2;
		}
		vcObjectCacheResolve(&loaded, &ignored_2);
		if (MEM32(loaded) != kind)
		{
			g_esp = g_esp + 0x80u;
			return node_handle_2;
		}
		type_flags = LevelObjectGetTypeFlags();
		if ((type_flags & 1u) == 0u || WaterThunderSound != 0u)
		{
			g_esp = g_esp + 0x80u;
			return node_handle_2;
		}
		water_thunder_sound = vcObjectCreate(0x1Du);
		WaterThunderSound = water_thunder_sound;
		object_handle = vcObjectGet(0xFu, RollingThunderLoopMWavText_VA);
		object_handle_2 = object_handle;
		SoundSlotSetObject(WaterThunderSound, object_handle_2);
		SoundObjectSetRange(WaterThunderSound, 0x44FA0000u, 0x469C4000u);
		vcObjectRelease(object_handle_2);
		random_number = vcRandomCosmetic();
		WaterThunderTime = x86_urem64(0u, random_number, 0x2710u) + vcGameTime;
		g_esp = g_esp + 0x80u;
		return node_handle_2;
	}
	vcSceneObjectChangeFlags(loaded, kind, 0x14u);
	vcSceneObjectSetCollisionGroups(MEM32(water_node + 0xD4u), 4u);
	if ((int32_t)version_2 < 1)
	{
		WaterNodeSetSharedObjects(water_node);
		g_esp = g_esp + 0x80u;
		return node_handle_2;
	}
	local->at_40 = 0u;
	name_fill = frame + 0x41u;
	x86_rep_stos32(name_fill, 0u, 0xFu);
	name_fill += 0x3Cu;
	MEM16(name_fill) = 0u;
	MEM8(name_fill + 2u) = 0u;
	local->at_0 = 0u;
	name_fill = frame + 1u;
	x86_rep_stos32(name_fill, 0u, 0xFu);
	name_fill += 0x3Cu;
	MEM16(name_fill) = 0u;
	MEM8(name_fill + 2u) = 0u;
	vcFileReadBytes(file_2, frame + 0x40u, 0x40u);
	vcFileReadBytes(file_2, frame, 0x40u);
	if (WaterPrimaryScene == 0u || WaterSecondaryScene == 0u)
		WaterObjectsRebuild(frame + 0x40u, frame, 1u);
	WaterNodeInitSounds();
	WaterNodeSetSharedObjects(water_node);
	g_esp = g_esp + 0x80u;
	return node_handle_2;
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
	PathGraphNode_position(path_graph_node_2)[0] = PathGraphNode_position(path_graph_node)[0];
	PathGraphNode_position(path_graph_node_2)[1] = PathGraphNode_position(path_graph_node)[1];
	PathGraphNode_position(path_graph_node_2)[2] = PathGraphNode_position(path_graph_node)[2];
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
	uint32_t edx = 0, i = 0, path_graph_node_dead_end_ptr = 0;

	edx = 0u;
	i = 0u;
	if (PathNodeCount <= 0)
		return;
	path_graph_node_dead_end_ptr = PathGraphNode_dead_end_VA(PathNodes_VA);
	do
	{
		if ((int32_t)path_graph_node_dead_end_ptr >= 0x26E2A8)
			break;
		MEM32(path_graph_node_dead_end_ptr - 4u) = 1u;
		MEM32(path_graph_node_dead_end_ptr) = edx;
		MEM32(path_graph_node_dead_end_ptr + 8u) = edx;
		MEM32(path_graph_node_dead_end_ptr + 4u) = edx;
		path_graph_node_dead_end_ptr += 0x54u;
		i++;
	} while ((int32_t)i < PathNodeCount);
}

/* Takes out of a route the nodes between the first place a node appears and a later place: the detour
   back to it. */
void PathRouteCutAfterNode(uint32_t route, uint32_t count, uint32_t value)
{
	uint32_t cut_ptr = 0, i = 0, i_2 = 0, i_3 = 0, last_index = 0, limit = 0, next_index = 0, node_ptr = 0, path_route = 0, remaining = 0, shift_ptr = 0, value_2 = 0;
	uint32_t t1 = 0;

	limit = count;
	i_2 = 0u;
	if ((int32_t)limit <= 0)
		return;
	path_route = route;
	last_index = PathRoute_count(path_route) - 1u;
	if ((int32_t)last_index < (int32_t)limit)
		limit = last_index;
	i_3 = 0u;
	if ((int32_t)limit > 0)
	{
		value_2 = value;
		node_ptr = path_route + 0xCu;
		do
		{
			if (MEM32(node_ptr) == value_2)
			{
				i_2 = i_3;
				break;
			}
			i_3++;
			node_ptr += 4u;
		} while ((int32_t)i_3 < (int32_t)limit);
	}
	next_index = i_2 + 1u;
	if ((int32_t)limit <= (int32_t)next_index)
		return;
	cut_ptr = path_route + next_index * 4u + 0xCu;
	remaining = limit - next_index;
	do
	{
		MEM32(cut_ptr) = 0u;
		i = next_index;
		if ((int32_t)next_index < PathRoute_count(path_route))
		{
			shift_ptr = cut_ptr;
			do
			{
				i++;
				if (PathRoute_count(path_route) <= (int32_t)i)
					MEM32(shift_ptr) = 0u;
				else
					MEM32(shift_ptr) = MEM32(shift_ptr + 4u);
				shift_ptr += 4u;
			} while ((int32_t)i < PathRoute_count(path_route));
		}
		t1 = remaining;
		remaining = t1 - 1u;
		PathRoute_count(path_route)--;
	} while (t1 != 1u);
}

/* Whether none of a path graph node's neighbours is still open to the route search. */
uint32_t PathGraphNodeIsDeadEnd(uint32_t node)
{
	uint32_t i = 0, neighbour_count = 0, neighbour_ptr = 0, node_count = 0, path_graph_node = 0, path_node_index = 0;

	path_graph_node = node;
	neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
	i = 0u;
	if ((int32_t)neighbour_count <= 0)
		return 1u;
	node_count = PathNodeCount;
	neighbour_ptr = path_graph_node + 0x18u;
	for (;;)
	{
		path_node_index = MEM32(neighbour_ptr);
		if ((int32_t)path_node_index >= 0 && (int32_t)path_node_index < (int32_t)node_count && PathGraphNode_open(PathNodes(path_node_index)) != 0u)
			break;
		i++;
		neighbour_ptr += 4u;
		if ((int32_t)neighbour_count <= (int32_t)i)
			return 1u;
	}
	return 0u;
}

/* How far a path graph node is from a point, as the larger of the differences in x and in z. */
double PathGraphNodeDistance(uint32_t node_index, uint32_t position)
{
	uint32_t node_offset = 0, vector3 = 0;
	float stack = 0;
	double f0 = 0;

	node_offset = node_index;
	if (PathNodeCount <= (int32_t)node_offset)
	{
		f0 = -1.0;
		return f0;
	}
	vector3 = position;
	node_offset = node_offset * 0x54u;
	f0 = fabs(x87_round((double)Vector3_x(vector3) - FLOAT_AT(node_offset + PathGraphNode_position_VA(PathNodes_VA))));
	stack = (float)fabs(x87_round((double)Vector3_z(vector3) - FLOAT_AT(node_offset + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u))));
	if (!(f0 > stack))
		f0 = stack;
	return f0;
}

/* Writes in every node of the path graph its distance from the route's first node and to its last. */
void PathGraphComputeDistances(uint32_t first_index, uint32_t second_index)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t first_index_2 = 0, i = 0, last_index = 0, node_count = 0, path_graph_node_position_ptr = 0, position = 0, second_index_2 = 0;
	float stack = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0;

	first_index_2 = first_index;
	if ((int32_t)first_index_2 >= 0)
	{
		node_count = PathNodeCount;
		last_index = node_count - 1u;
		t1 = first_index_2 - last_index;
		overflow = x86_overflow_sub32(first_index_2, last_index, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != 0u)
		{
			second_index_2 = second_index;
			if ((int32_t)second_index_2 >= 0)
			{
				t2 = second_index_2 - last_index;
				overflow = x86_overflow_sub32(second_index_2, last_index, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) != 0u)
				{
					i = 0u;
					if ((int32_t)node_count <= 0)
						return;
					path_graph_node_position_ptr = PathGraphNode_position_VA(PathNodes_VA);
					do
					{
						if ((int32_t)path_graph_node_position_ptr >= 0x26E268)
							break;
						position = PathGraphNode_position_VA(PathNodes(first_index_2));
						if ((int32_t)i < (int32_t)node_count)
						{
							f0 = fabs(x87_round((double)Vector3_x(position) - FLOAT_AT(path_graph_node_position_ptr)));
							stack = (float)fabs(x87_round((double)Vector3_z(position) - FLOAT_AT(path_graph_node_position_ptr + 8u)));
							if (!(f0 > stack))
								f0 = stack;
						}
						else
							f0 = -1.0;
						MEMF(path_graph_node_position_ptr + 0x48u) = (float)f0;
						position = PathGraphNode_position_VA(PathNodes(second_index_2));
						if ((int32_t)i < PathNodeCount)
						{
							f0 = fabs(x87_round((double)Vector3_x(position) - FLOAT_AT(path_graph_node_position_ptr)));
							stack = (float)fabs(x87_round((double)Vector3_z(position) - FLOAT_AT(path_graph_node_position_ptr + 8u)));
							if (!(f0 > stack))
								f0 = stack;
						}
						else
							f0 = -1.0;
						MEMF(path_graph_node_position_ptr + 0x44u) = (float)f0;
						node_count = PathNodeCount;
						path_graph_node_position_ptr += 0x54u;
						i++;
					} while ((int32_t)i < (int32_t)node_count);
				}
			}
		}
	}
}

/* Orders the entries PathGraphNodeSortNeighbours sorts: the empty ones last, those still open first,
   then by distance to the goal. */
uint32_t NodeCompare(uint32_t first, uint32_t second)
{
	uint32_t index = 0, path_graph_node = 0, path_graph_node_2 = 0, x_bits = 0;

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
	x_bits = PathGraphNode_position_BITS(path_graph_node)[0];
	if (x_bits != 0u)
	{
		if (PathGraphNode_position_BITS(path_graph_node_2)[0] != 0u)
			return 0u;
		if (x_bits != 0u)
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
	uint32_t count = 0, count_2 = 0, node_index_2 = 0, path_route = 0;
	double f0 = 0;

	path_route = path;
	count = PathRoute_count(path_route);
	if ((int32_t)count >= 0x64)
		return 0u;
	node_index_2 = node_index;
	PathRoute_nodes(path_route)[(int32_t)count] = node_index_2;
	count_2 = PathRoute_count(path_route);
	if ((int32_t)count_2 <= 0)
	{
		PathRoute_cost(path_route) = PathGraphNode_distance_from_start(PathNodes((uint32_t)PathRoute_nodes(path_route)[(int32_t)count_2]));
		PathRoute_count(path_route) = count_2 + 1u;
		return 1u;
	}
	f0 = PathGraphNodeDistance(node_index_2, PathGraphNode_position_VA(PathNodes((uint32_t)PathRoute_nodes(path_route)[(int32_t)(count_2 - 1)])));
	f0 = x87_round(f0 + (double)PathRoute_cost(path_route));
	PathRoute_count(path_route) = count_2 + 1u;
	PathRoute_cost(path_route) = (float)f0;
	return 1u;
}

/* Writes where a node of the path graph is; 0 when there is no such number. */
uint32_t PathGraphNodeGetPosition(uint32_t node_index, uint32_t position)
{
	uint32_t node_offset = 0, vector3 = 0;

	node_offset = node_index;
	if ((int32_t)node_offset < 0 || PathNodeCount <= (int32_t)node_offset)
		return 0u;
	vector3 = position;
	node_offset = node_offset * 0x54u;
	Vector3_x(vector3) = MEMF(node_offset + PathGraphNode_position_VA(PathNodes_VA));
	Vector3_y(vector3) = MEMF(node_offset + (PathGraphNode_position_VA(PathNodes_VA) + 0x4u));
	Vector3_z(vector3) = MEMF(node_offset + (PathGraphNode_position_VA(PathNodes_VA) + 0x8u));
	return 1u;
}

/* Looks up the path node that PathNodeGraphBuild made for a PointNode's handle (handle) and the index of
   one of its points (index) in the table at 0x259A40, and returns it, or 0. */
uint32_t PathNodeFindByObjectAndIndex(uint32_t handle, uint32_t index)
{
	uint32_t handle_2 = 0, index_2 = 0, node_count = 0, path_graph_node_index_ptr = 0, path_node_index = 0;

	index_2 = index;
	handle_2 = handle;
	node_count = PathNodeCount;
	path_node_index = 0u;
	path_graph_node_index_ptr = PathGraphNode_index_VA(PathNodes_VA);
	do
	{
		if ((int32_t)node_count <= (int32_t)path_node_index)
			break;
		if (MEM32(path_graph_node_index_ptr - 4u) == handle_2 && MEM32(path_graph_node_index_ptr) == index_2)
		{
			path_node_index = PathNodes(path_node_index);
			return path_node_index;
		}
		path_graph_node_index_ptr += 0x54u;
		path_node_index++;
	} while ((int32_t)path_graph_node_index_ptr < 0x26E264);
	return 0u;
}

/* Copies the route PathFindNodeRoute built into an AI's route (route_start, route_nodes, route_count,
   route_cost, route_found). */
void PathFindRouteCopyToEntity(uint32_t route, uint32_t entity)
{
	uint32_t entity_route = 0, i = 0, node_ptr = 0, path_route = 0, route_offset = 0;

	path_route = route;
	entity_route = entity;
	EntityRoute_found(entity_route) = PathRoute_found(path_route);
	EntityRoute_cost(entity_route) = PathRoute_cost(path_route);
	EntityRoute_index(entity_route) = PathRoute_index(path_route);
	EntityRoute_count(entity_route) = PathRoute_count(path_route);
	EntityRoute_start(entity_route)[0] = PathRoute_start(path_route)[0];
	EntityRoute_start(entity_route)[1] = PathRoute_start(path_route)[1];
	EntityRoute_start(entity_route)[2] = PathRoute_start(path_route)[2];
	i = 0u;
	if (PathRoute_count(path_route) <= 0)
		return;
	node_ptr = entity_route + 0xCu;
	route_offset = path_route - entity_route;
	do
	{
		MEM32(node_ptr) = MEM32(route_offset + node_ptr);
		i++;
		node_ptr += 4u;
	} while ((int32_t)i < PathRoute_count(path_route));
}

/* Empties the path graph: no nodes, every record cleared. */
void PathNodeReset(void)
{
	uint32_t esi = 0, node_start = 0, path_graph_node_dead_end_ptr = 0;

	esi = 0u;
	PathNodeCount = 0u;
	path_graph_node_dead_end_ptr = PathGraphNode_dead_end_VA(PathNodes_VA);
	do
	{
		MEM32(path_graph_node_dead_end_ptr - 4u) = 1u;
		MEM32(path_graph_node_dead_end_ptr) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x44u) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x48u) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x40u) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x3Cu) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x38u) = esi;
		MEM32(path_graph_node_dead_end_ptr - 8u) = esi;
		MEM32(path_graph_node_dead_end_ptr + 4u) = esi;
		MEM32(path_graph_node_dead_end_ptr + 8u) = esi;
		MEM32(path_graph_node_dead_end_ptr - 0x34u) = esi;
		node_start = path_graph_node_dead_end_ptr - 0x30u;
		path_graph_node_dead_end_ptr += 0x54u;
		x86_rep_stos32(node_start, 0u, 0xAu);
	} while ((int32_t)path_graph_node_dead_end_ptr < 0x26E2A8);
}

/* Adds a node to another's neighbours in the path graph; once ten are listed it takes the place of the
   farthest, if it is nearer. */
void PathGraphNodeAddNeighbour(uint32_t node_index, uint32_t neighbor_index)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t farthest = 0, i = 0, last_index = 0, neighbor_index_2 = 0, neighbour_count = 0, neighbour_position = 0, neighbour_ptr = 0, node_index_2 = 0, own_position = 0, path_graph_node = 0, position = 0, replaced = 0;
	uint32_t position_2 = 0, farthest_2 = 0, stack_14 = 0;
	float stack = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0;
	double distance = 0, f0 = 0, f1 = 0, f2 = 0;

	node_index_2 = node_index;
	replaced = 0u;
	stack_14 = 0u;
	farthest_2 = 0xFFFFFFFFu;
	if ((int32_t)node_index_2 >= 0)
	{
		last_index = PathNodeCount - 1u;
		t1 = node_index_2 - last_index;
		overflow = x86_overflow_sub32(node_index_2, last_index, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != 0u)
		{
			neighbor_index_2 = neighbor_index;
			if ((int32_t)neighbor_index_2 >= 0)
			{
				t2 = neighbor_index_2 - last_index;
				overflow = x86_overflow_sub32(neighbor_index_2, last_index, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) == 0u)
					return;
				path_graph_node = PathNodes(node_index_2);
				neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
				if ((int32_t)neighbour_count < 0xA)
				{
					PathGraphNode_neighbours(path_graph_node)[(int32_t)neighbour_count] = neighbor_index_2;
					if (replaced != 0u)
						return;
					PathGraphNode_neighbour_count(path_graph_node)++;
					return;
				}
				position = path_graph_node + 8u;
				distance = VectorDistance(position, PathGraphNode_position_VA(PathNodes(neighbor_index_2)));
				position_2 = position;
				stack = (float)distance;
				i = 0u;
				neighbour_ptr = path_graph_node + 0x18u;
				do
				{
					own_position = position_2;
					neighbour_position = PathGraphNode_position_VA(PathNodes(MEM32(neighbour_ptr)));
					f0 = x87_round((double)Vector3_x(own_position) - (double)Vector3_x(neighbour_position));
					f1 = x87_round((double)Vector3_y(own_position) - (double)Vector3_y(neighbour_position));
					f2 = x87_round((double)Vector3_z(own_position) - (double)Vector3_z(neighbour_position));
					stack_200000 = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack_200000 > x87_float(stack_14))
					{
						stack_14 = float_to_bits(stack_200000);
						farthest_2 = i;
					}
					neighbour_ptr += 4u;
					i++;
				} while ((int32_t)i < 0xA);
				farthest = farthest_2;
				if ((int32_t)farthest >= 0 && x87_float(stack_14) > stack)
				{
					neighbour_count = farthest;
					replaced = 1u;
					PathGraphNode_neighbours(path_graph_node)[(int32_t)neighbour_count] = neighbor_index_2;
					if (replaced == 0u)
						PathGraphNode_neighbour_count(path_graph_node)++;
					return;
				}
			}
		}
	}
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t j;
	uint32_t at_8;
	uint32_t point_y;
	uint32_t point_z;
	uint32_t link_range;
	uint8_t gap_18[40];
	uint32_t at_40[5];
} PathNodeGraphBuild_Locals;

/* Builds the level's path graph: a node for each point of each path, linked to the nearest ten it can
   see within the path's range. */
void PathNodeGraphBuild(void)
{
	PathNodeGraphBuild_Locals *local = NULL;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t family_count = 0, frame = 0, from = 0, i = 0, i_2 = 0, is_clear = 0, j = 0, j_2 = 0, link_range = 0, own_part = 0, own_part_2 = 0, path_family = 0, path_handle = 0, path_node_index = 0, point = 0, point_count = 0, point_offset = 0, point_y = 0, point_z = 0, position_a = 0, position_b = 0, to = 0;
	uint32_t family_count_2 = 0, stack = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (PathNodeGraphBuild_Locals *)XBOX_PTR(frame);
	PathNodeReset();
	i = 0u;
	local->at_40[1] = 1u;
	local->at_40[2] = 0u;
	local->j = 0u;
	local->at_0 = 0u;
	local->at_8 = 0u;
	local->point_y = 0u;
	local->point_z = 0u;
	local->at_40[0] = 0u;
	local->at_40[3] = 0u;
	local->at_40[4] = 0u;
	local->link_range = 0u;
	x86_rep_stos32(frame + 0x18u, 0u, 0xAu);
	path_family = GameObjectFamily_types(GameObjectFamilies(11))[14];
	family_count = GameObjectType_entries_made(path_family);
	path_node_index = PathNodeCount;
	family_count_2 = family_count;
	stack = 0u;
	if ((int32_t)family_count > 0)
	{
		do
		{
			path_handle = MEM32((GameObjectType_size(path_family) + 0x1Cu) * i + GameObjectType_entries(path_family));
			if ((int32_t)(path_handle & 0x7F800000u) > 0)
			{
				own_part = NodeGetOwnPart(path_handle);
				own_part_2 = own_part;
				if (own_part_2 == 0u || (MEM8(own_part_2 + 0x2Cu) & 1u) == 0u)
					path_node_index = PathNodeCount;
				else
				{
					point_count = MEM32(own_part_2);
					local->at_0 = path_handle;
					j = 0u;
					if ((int32_t)point_count <= 0)
						path_node_index = PathNodeCount;
					else
					{
						path_node_index = PathNodeCount;
						point_offset = 0u;
						do
						{
							point = MEM32(own_part_2 + 8u) + point_offset;
							local->at_8 = MEM32(point);
							point_y = MEM32(point + 4u);
							point_z = MEM32(point + 8u);
							local->point_y = point_y;
							link_range = MEM32(own_part_2 + 0x30u);
							local->j = j;
							local->point_z = point_z;
							local->link_range = link_range;
							if ((int32_t)path_node_index >= 0)
							{
								t1 = path_node_index - 0x3E7u;
								overflow = x86_overflow_sub32(path_node_index, 0x3E7u, 0u);
								zero = t1 == 0u;
								negative = t1 >> 31;
								if (((negative ^ overflow) | zero) != 0u)
								{
									PathNodeCopy(PathNodes(path_node_index), frame);
									path_node_index = PathNodeCount + 1u;
									PathNodeCount = path_node_index;
								}
							}
							j++;
							point_offset += 0x20u;
						} while ((int32_t)j < (int32_t)MEM32(own_part_2));
						i = stack;
					}
				}
			}
			i++;
			stack = i;
		} while ((int32_t)i < (int32_t)family_count_2);
		i = 0u;
	}
	i_2 = 0u;
	if ((int32_t)path_node_index <= (int32_t)i)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	position_a = PathGraphNode_position_VA(PathNodes_VA);
	stack = PathGraphNode_position_VA(PathNodes_VA);
	do
	{
		if ((int32_t)position_a >= 0x26E268)
			break;
		j_2 = 0u;
		if ((int32_t)path_node_index > 0)
		{
			position_b = PathGraphNode_position_VA(PathNodes_VA);
			do
			{
				if ((int32_t)position_b >= 0x26E268)
					break;
				if (i_2 != j_2)
				{
					from = position_a;
					to = position_b;
					f0 = x87_round((double)Vector3_x(from) - (double)Vector3_x(to));
					f1 = x87_round((double)Vector3_y(from) - (double)Vector3_y(to));
					f2 = x87_round((double)Vector3_z(from) - (double)Vector3_z(to));
					if ((double)(int32_t)MEM32(position_a + 0xCu) >= (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))))
					{
						is_clear = SceneRaycastIsClear(position_a, position_b);
						if (is_clear != 0u)
							PathGraphNodeAddNeighbour(i_2, j_2);
						position_a = stack;
					}
					path_node_index = PathNodeCount;
				}
				j_2++;
				position_b += 0x54u;
			} while ((int32_t)j_2 < (int32_t)path_node_index);
		}
		i_2++;
		position_a += 0x54u;
		stack = position_a;
	} while ((int32_t)i_2 < (int32_t)path_node_index);
	g_esp = g_esp + 0x54u;
}

/* The first node, among a route's first ones, that has the node given as a neighbour; -1 for none. */
uint32_t PathRouteFindFirstNeighbourOf(uint32_t route, uint32_t handle, uint32_t count)
{
	uint32_t handle_2 = 0, j = 0, last_index = 0, limit = 0, neighbour_count = 0, node_index = 0, node_ptr = 0, path_node_index = 0;

	limit = count;
	if ((int32_t)limit <= 0)
		return 0xFFFFFFFFu;
	node_ptr = route;
	last_index = PathRoute_count(node_ptr) - 1u;
	if ((int32_t)last_index < (int32_t)limit)
		limit = last_index;
	node_index = 0u;
	if ((int32_t)limit <= 0)
		return 0xFFFFFFFFu;
	handle_2 = handle;
	node_ptr += 0xCu;
	for (;;)
	{
		path_node_index = MEM32(node_ptr);
		if ((int32_t)path_node_index >= 0 && (int32_t)path_node_index < PathNodeCount)
		{
			path_node_index = PathNodes(path_node_index);
			neighbour_count = PathGraphNode_neighbour_count(path_node_index);
			j = 0u;
			if ((int32_t)neighbour_count > 0)
			{
				path_node_index += 0x18u;
				do
				{
					if (MEM32(path_node_index) == handle_2)
						return PathRoute_nodes(route)[(int32_t)node_index];
					j++;
					path_node_index += 4u;
				} while ((int32_t)j < (int32_t)neighbour_count);
			}
		}
		node_index++;
		node_ptr += 4u;
		if ((int32_t)limit <= (int32_t)node_index)
			return 0xFFFFFFFFu;
	}
}

/* Straightens a route: from its end back, where an earlier node of the route neighbours a later one, the
   nodes between are cut out. */
void PathRouteShorten(uint32_t route)
{
	uint32_t node_index = 0, node_index_2 = 0, path_route = 0;

	path_route = route;
	node_index = PathRoute_count(path_route) - 1u;
	if ((int32_t)node_index <= 0)
		return;
	do
	{
		node_index_2 = PathRouteFindFirstNeighbourOf(path_route, PathRoute_nodes(path_route)[(int32_t)node_index], node_index - 1u);
		if (node_index_2 != 0xFFFFFFFFu && (int32_t)node_index_2 < PathNodeCount)
		{
			PathRouteCutAfterNode(path_route, node_index, node_index_2);
			node_index = PathRoute_count(path_route);
		}
		node_index--;
	} while ((int32_t)node_index > 0);
}

/* Searches the path graph for a route from one node to another, backing out of dead ends, and
   straightens what it finds; 0 when there is no way. */
uint32_t PathFindNodeRoute(uint32_t route_list, uint32_t start_node, uint32_t goal_node)
{
	bool L_0AA2B2 = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t added = 0, count = 0, dead_end = 0, ebx = 0, goal_node_2 = 0, i = 0, last_index = 0, neighbour_count = 0, node_count = 0, path_graph_node = 0, path_graph_node_open_ptr = 0, path_node_index = 0, path_route = 0, path_route_4 = 0;
	uint32_t route_list_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	route_list_2 = route_list;
	last_index = PathNodeCount;
	ebx = 0u;
	if (last_index == 0u)
		return 0u;
	path_graph_node = start_node;
	if ((int32_t)ebx <= (int32_t)path_graph_node)
	{
		last_index--;
		t1 = path_graph_node - last_index;
		overflow = x86_overflow_sub32(path_graph_node, last_index, 0u);
		zero = t1 == 0u;
		negative = t1 >> 31;
		if (((negative ^ overflow) | zero) != ebx)
		{
			goal_node_2 = goal_node;
			if ((int32_t)ebx <= (int32_t)goal_node_2)
			{
				t2 = goal_node_2 - last_index;
				overflow = x86_overflow_sub32(goal_node_2, last_index, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				if (((negative ^ overflow) | zero) == ebx)
					return 0u;
				if (path_graph_node == goal_node_2)
				{
					path_route = route_list;
					if (PathRoute_found(path_route) == ebx)
						PathRouteAddBestNeighbour(PathNodes(path_graph_node), path_route);
					return 1u;
				}
				PathNodeSearchReset();
				PathGraphComputeDistances(path_graph_node, goal_node_2);
				path_route_4 = route_list_2;
				path_graph_node = PathNodes(path_graph_node);
				for (;;)
				{
					do
					{
						node_count = PathNodeCount;
						do
						{
							i = 0u;
							if ((int32_t)node_count <= (int32_t)ebx)
								return 0u;
							path_graph_node_open_ptr = PathGraphNode_open_VA(PathNodes_VA);
							for (;;)
							{
								if ((int32_t)path_graph_node_open_ptr >= 0x26E2A4)
									return 0u;
								if (MEM32(path_graph_node_open_ptr) != ebx)
									break;
								path_graph_node_open_ptr += 0x54u;
								i++;
								if ((int32_t)i < (int32_t)node_count)
									continue;
								return 0u;
							}
							neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
							PathGraphNode_open(path_graph_node) = ebx;
							if ((int32_t)neighbour_count <= (int32_t)ebx)
								return 0u;
							if ((int32_t)neighbour_count > 1)
								PathGraphNodeSortNeighbours(path_graph_node);
							path_node_index = PathGraphNode_neighbours(path_graph_node)[0];
							if (PathGraphNode_open(PathNodes(path_node_index)) == ebx)
								return 0u;
							added = PathRouteAddNode(path_route_4, path_node_index);
							if (added == ebx)
								return 0u;
							count = PathRoute_count(path_route_4);
							L_0AA2B2 = (int32_t)count <= (int32_t)ebx;
							if (L_0AA2B2)
								break;
							node_count = PathNodeCount;
						} while ((int32_t)node_count < (int32_t)count);
					} while (L_0AA2B2);
					if ((uint32_t)PathRoute_nodes(path_route_4)[(int32_t)(count - 1)] == goal_node_2)
					{
						PathRouteShorten(path_route_4);
						return 1u;
					}
					do
					{
						path_graph_node = PathNodes((uint32_t)PathRoute_nodes(path_route_4)[(int32_t)(count - 1)]);
						dead_end = PathGraphNodeIsDeadEnd(path_graph_node);
						PathGraphNode_dead_end(path_graph_node) = dead_end;
						if (dead_end != ebx)
						{
							PathGraphNode_open(path_graph_node) = ebx;
							PathRoute_nodes(path_route_4)[(int32_t)(((uint32_t)PathRoute_count(path_route_4)) - 1)] = ebx;
							PathRoute_count(path_route_4)--;
						}
						if (PathGraphNode_dead_end(path_graph_node) == ebx)
							break;
						count = PathRoute_count(path_route_4);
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
	uint32_t ecx = 0, kind_left = 0, object = 0;
	uint32_t t1 = 0, t2 = 0;

	NodeInitFromStart(handle, data);
	SkyNode_kind(node) = NodeStart_argument(data);
	ecx = 0u;
	t1 = SkyNode_kind(node);
	kind_left = t1;
	SkyNode_second_object(node) = 0u;
	SkyNode_draw_first(node) = 0u;
	SkyNode_parallax_scale(node) = 0.0f;
	SkyNode_clear_depth(node) = 0u;
	if (t1 == 0u)
	{
		object = vcObjectGet(0x11u, data);
		SkyNode_object(node) = object;
		SkyNode_draw_first(node) = 1u;
		Node_state(node) = 1;
		return;
	}
	t2 = kind_left;
	kind_left = t2 - 1u;
	if (t2 == 1u)
	{
		object = vcObjectCreate(0x15u);
		SkyNode_object(node) = object;
		vcSpaceSceneSetMaterial(object, StarmaterialText_VA);
		vcObjectSetName(SkyNode_object(node), data);
		Node_state(node) = 1;
		return;
	}
	if (kind_left != 1u)
	{
		SkyNode_object(node) = ecx;
		Node_state(node) = 1;
		return;
	}
	object = NodeStart_object(data);
	if (object != ecx)
	{
		object = vcObjectAddRef(object);
		SkyNode_object(node) = object;
		Node_state(node) = 1;
		return;
	}
	object = vcObjectGet(0x17u, data);
	SkyNode_object(node) = object;
	Node_state(node) = 1;
}

/* The SkyNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SkyNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sky_node = 0;
	uint32_t object_3 = 0;

	object_3 = object;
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
	sky_node = object_3;
	vcObjectRelease(SkyNode_object(sky_node));
	SkyNode_object(sky_node) = 0u;
	return 1u;
}

/* Reads an object of the SkyNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SkyNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, kind = 0, kind_ptr = 0, node_handle = 0, object = 0, second_object = 0, sky_node = 0, version_2 = 0;
	uint32_t node_handle_2 = 0;

	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle == 0u)
		return node_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		sky_node = object;
	}
	else
		sky_node = GameObjectLastObject;
	kind_ptr = sky_node + 0xD0u;
	vcFileReadU32(file_2, kind_ptr);
	object = vcObjectLoad(file_2);
	SkyNode_object(sky_node) = object;
	if ((int32_t)version_2 > 0)
	{
		second_object = vcObjectLoad(file_2);
		SkyNode_second_object(sky_node) = second_object;
	}
	if ((int32_t)version_2 < 2)
	{
		kind = MEM32(kind_ptr);
		if (kind == 0u || kind == 1u)
			SkyNode_draw_first(sky_node) = 1u;
		return node_handle_2;
	}
	vcFileReadU32(file_2, sky_node + 0xD8u);
	vcFileReadU32(file_2, sky_node + 0xE0u);
	vcFileReadU32(file_2, sky_node + 0xDCu);
	return node_handle_2;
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

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float camera_z;
	float at_C;
	float camera_y;
	float camera_z_2;
} SkyNodeRender_Locals;

/* Draws a sky node by its kind (models, space scene or sky scene) around a camera, and clears the depth
   after when the node says so. */
uint32_t SkyNodeRender(uint32_t node_handle, uint32_t camera)
{
	SkyNodeRender_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, depth_result = 0, direction = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind_left = 0, offset = 0, offset_2 = 0, place = 0, sky_node = 0, sky_node_2 = 0, sky_node_handle = 0;
	float stack = 0;
	uint32_t t1 = 0, t4 = 0;
	float camera_x = 0, camera_y = 0, camera_z = 0, camera_z_2 = 0;
	double length = 0, y = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (SkyNodeRender_Locals *)XBOX_PTR(frame);
	sky_node_handle = node_handle;
	if (sky_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(sky_node_handle, &sky_node, &ignored, &ignored_2);
		sky_node_2 = sky_node;
	}
	else
		sky_node_2 = GameObjectLastObject;
	t1 = SkyNode_kind(sky_node_2);
	kind_left = t1;
	camera_2 = camera;
	if (t1 == 0u)
	{
		camera_x = Camera_position(camera_2)[0];
		if ((double)SkyNode_parallax_scale(sky_node_2) != 0.0f)
		{
			camera_z = Camera_position(camera_2)[2];
			local->at_0 = camera_x;
			local->camera_z = camera_z;
			local->at_4 = 0u;
			VectorNormalize(frame, &ignored_3, &length);
			stack = (float)-x87_round(x87_round(length / (double)SkyNode_parallax_scale(sky_node_2)) * length);
			direction = frame;
			offset = frame + 0x18u;
			y = x87_round((double)Vector3_y(direction) * stack);
			t2 = x87_round((double)Vector3_z(direction) * stack);
			Vector3_x(offset) = (float)x87_round((double)Vector3_x(direction) * stack);
			Vector3_y(offset) = (float)y;
			Vector3_z(offset) = (float)t2;
			camera_3 = camera;
			offset_2 = frame + 0x18u;
			place = frame + 0xCu;
			y = x87_round((double)Camera_position(camera_3)[1] + (double)Vector3_y(offset_2));
			t3 = x87_round((double)Camera_position(camera_3)[2] + (double)Vector3_z(offset_2));
			Vector3_x(place) = (float)x87_round((double)Camera_position(camera_3)[0] + (double)Vector3_x(offset_2));
			Vector3_y(place) = (float)y;
			Vector3_z(place) = (float)t3;
		}
		else
		{
			camera_y = Camera_position(camera_2)[1];
			camera_z_2 = Camera_position(camera_2)[2];
			local->at_C = camera_x;
			local->camera_y = camera_y;
			local->camera_z_2 = camera_z_2;
		}
		SkyNodeDrawModels(SkyNode_object(sky_node_2), camera_2, frame + 0xCu);
	}
	else
	{
		t4 = kind_left;
		kind_left = t4 - 1u;
		if (t4 == 1u)
		{
			SpaceSceneDraw(SkyNode_object(sky_node_2), camera_2);
			depth_result = SkyNode_clear_depth(sky_node_2);
			if (depth_result != 0u)
				depth_result = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, camera_2 + 0x2C0u, 0x3F800000u);
			g_esp = g_esp + 0x24u;
			return depth_result;
		}
		if (kind_left == 1u)
			vcSkySceneDraw(SkyNode_object(sky_node_2), camera_2);
	}
	depth_result = SkyNode_clear_depth(sky_node_2);
	if (depth_result != 0u)
		depth_result = x86_call(vcScreenClearDepth_entry, 0x000ACEDAu, 2, camera_2 + 0x2C0u, 0x3F800000u);
	g_esp = g_esp + 0x24u;
	return depth_result;
}

/* Draws the level's sky nodes in two passes: those marked to go first, then the rest, sky scenes always
   among the rest. */
uint32_t SkyNodesRender(uint32_t camera)
{
	uint32_t family_count = 0, handles = 0, i = 0, ignored = 0, ignored_2 = 0, kind = 0, kind_2 = 0, result = 0, sky_family = 0, sky_handle = 0, sky_node = 0;
	uint32_t camera_4 = 0, camera_3 = 0;

	camera_3 = camera;
	sky_family = GameObjectFamily_types(GameObjectFamilies(11))[13];
	family_count = GameObjectType_entries_made(sky_family);
	i = 0u;
	if ((int32_t)family_count > 0)
	{
		do
		{
			sky_handle = MEM32((GameObjectType_size(sky_family) + 0x1Cu) * i + GameObjectType_entries(sky_family));
			if ((int32_t)(sky_handle & 0x7F800000u) > 0)
			{
				if (sky_handle != GameObjectLastHandle)
					GameObjectFromHandle(sky_handle, &sky_node, &ignored, &ignored_2);
				else
					sky_node = GameObjectLastObject;
				if (SkyNode_draw_first(sky_node) != 0u)
				{
					kind = SkyNode_kind(sky_node);
					if (kind == 0u || kind == 1u)
						SkyNodeRender(sky_handle, camera_3);
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)family_count);
	}
	result = GameObjectFamilies(11);
	sky_family = GameObjectFamily_types(result)[13];
	family_count = GameObjectType_entries_made(sky_family);
	i = 0u;
	if ((int32_t)family_count <= 0)
		return result;
	do
	{
		handles = GameObjectType_entries(sky_family);
		result = (GameObjectType_size(sky_family) + 0x1Cu) * i;
		sky_handle = MEM32(result + handles);
		result += handles;
		if ((int32_t)(sky_handle & 0x7F800000u) > 0)
		{
			if (sky_handle != GameObjectLastHandle)
				GameObjectFromHandle(sky_handle, &result, &ignored, &ignored_2);
			else
				result = GameObjectLastObject;
			kind_2 = MEM32(result + 0xD0u);
			if (kind_2 != 2u)
			{
				if (MEM32(result + 0xD8u) == 0u && (kind_2 == 0u || kind_2 == 1u))
				{
					camera_4 = camera_3;
					result = SkyNodeRender(sky_handle, camera_4);
				}
			}
			else
			{
				camera_4 = camera_3;
				result = SkyNodeRender(sky_handle, camera_4);
			}
		}
		i++;
	} while ((int32_t)i < (int32_t)family_count);
	return result;
}

/* A CameraNode's start: copies the template, clears target, target_offset, follow_player, letterbox and
   its update. */
void CameraNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t flags = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	flags = Node_flags(node) | 0x142u;
	CameraNode_follow_player(node) = 0u;
	CameraNode_target(node) = 0u;
	CameraNode_target_offset(node)[0] = 0.0f;
	CameraNode_target_offset(node)[1] = 0.0f;
	CameraNode_target_offset(node)[2] = 0.0f;
	CameraNode_letterbox(node) = 0u;
	Node_flags(node) = flags;
	GameObjectEntry_update(entry_2) = 0u;
}

/* Turns a camera node on or off: on, it becomes CameraNodeCurrent (the one before is turned off), makes
   the letterbox if letterbox is set and takes the first player's camera out of view modes 3 to 5; off,
   no camera node is current, the letterbox goes and so does its update. */
void CameraNodeSetState(uint32_t data, uint32_t node_handle, uint32_t node, uint32_t entry)
{
	uint32_t camera_node_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, letterbox = 0, player_handle = 0, view = 0, view_mode = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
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
		GameObjectEntry_update(entry_2) = 0u;
	}
	else
	{
		if ((uint32_t)CameraNodeActive != 0u)
		{
			camera_node_handle = CameraNodeCurrent;
			if (camera_node_handle != node_handle)
				GameObjectSendSetOrToggleState(camera_node_handle, 2u);
		}
		CameraNodeActive = 1u;
		letterbox = CameraNode_letterbox(node);
		CameraNodeCurrent = node_handle;
		if (letterbox != 0u)
			LetterboxCreate();
		player_handle = Players(0);
		if (player_handle == 0u)
			return;
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &view, &ignored_2, &ignored_3);
		else
			view = GameObjectLastObject;
		view += 0x50u;
		if (view != 0u)
		{
			view_mode = PlayerView_mode(view);
			if (view_mode == 3u || view_mode == 5u || view_mode == 4u)
			{
				PlayerCameraSetMode(view, 0u);
				return;
			}
		}
	}
}

/* The CameraNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t CameraNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t camera_node = 0, camera_node_2 = 0, data_2 = 0, ecx = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, sender = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
				data_2 = data;
				if (data_2 != 0u)
				{
					camera_node = object;
					if (CameraNode_target(camera_node) == MEM32(data_2 + 8u))
					{
						CameraNode_target(camera_node) = MEM32(data_2 + 0xCu);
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
				camera_node_2 = object_2;
				if (CameraNode_letterbox(camera_node_2) == ecx || (uint32_t)Node_state(camera_node_2) != 1u)
					return 1u;
				LetterboxDestroy();
				return 1u;
			}
			CameraNodeSetState(data, handle, object, game_object_entry);
			return 1u;
		}
		camera_node_2 = object;
		CameraNodeDraw(camera_node_2, data, handle, sender);
		return 1u;
	}
	game_object_entry_2 = game_object_entry;
	CameraNodeInitialize(data, handle, object, game_object_entry_2);
	return 1u;
}

/* Reads an object of the CameraNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CameraNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t camera_node = 0, file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, letterbox_ptr = 0, node_handle = 0, node_handle_2 = 0, object = 0, object_handle = 0, state = 0, version_2 = 0;
	uint32_t version_3 = 0;
	uint32_t t1 = 0;

	version_3 = version;
	file_2 = file;
	version_2 = version;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		camera_node = object;
	}
	else
		camera_node = GameObjectLastObject;
	FileReadTriples(file_2, camera_node + 0xD4u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(file_2, camera_node + 0xE0u);
	t1 = version_2;
	letterbox_ptr = camera_node + 0xE4u;
	if ((int32_t)t1 <= 0)
		MEM32(letterbox_ptr) = 0u;
	else
		vcFileReadU32(file_2, letterbox_ptr);
	if ((int32_t)version_3 < 2)
		MEM32(letterbox_ptr) = 0u;
	GameObjectLoad(file_2, &object_handle, &ignored_2);
	state = MEM32(camera_node + 0xC8u);
	MEM32(camera_node + 0xD0u) = object_handle;
	GameObjectSendSetOrToggleState(node_handle_2, state);
	return node_handle_2;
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
	uint32_t camera_family = 0, camera_handle = 0, family_count = 0, i = 0, ignored = 0, ignored_2 = 0, result = 0;

	camera_family = GameObjectFamily_types(GameObjectFamilies(11))[8];
	family_count = GameObjectType_entries_made(camera_family);
	i = 0u;
	if ((int32_t)family_count <= 0)
		return;
	do
	{
		camera_handle = MEM32((GameObjectType_size(camera_family) + 0x1Cu) * i + GameObjectType_entries(camera_family));
		if ((int32_t)(camera_handle & 0x7F800000u) > 0)
		{
			if (camera_handle != GameObjectLastHandle)
				GameObjectFromHandle(camera_handle, &result, &ignored, &ignored_2);
			else
				result = GameObjectLastObject;
			if (MEM32(result + 0xC8u) == 1u)
				CameraNodeBuildTransform(result, camera_handle);
		}
		i++;
	} while ((int32_t)i < (int32_t)family_count);
}

/* Reads a node with NodeLoad, then the vcObject it holds (vcObjectLoad) into +0xD0. Hands back its
   handle. The Load of LightNode and AnimationNode. */
uint32_t NodeLoadVcObject(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, node_handle_2 = 0, object = 0, object_handle = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		node = object;
	}
	else
		node = GameObjectLastObject;
	object_handle = vcObjectLoad(file_2);
	MEM32(node + 0xD0u) = object_handle;
	return node_handle_2;
}

/* A LightNode was moved: moves its light in the lights' quadtree, an omni light to the node's position,
   a directional one (flag 8) with the node's offset from its parent turned by its matrix. */
void LightNodeUpdateQuadtree(uint32_t node)
{
	uint32_t frame = 0, light = 0, vc_light = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	light = LightNode_light(node);
	if (light == vcObjectCacheHandle)
	{
		vc_light = vcObjectCacheData;
		if ((((uint8_t)vcLight_flags(vc_light)) & 8u) != 0u)
		{
			Matrix3x3MultiplyVector(frame, node + 0x88u, node + 0x4Cu);
			QuadtreeObjectInsert(LightNode_light(node), frame);
			g_esp = g_esp + 0xCu;
			return;
		}
		QuadtreeObjectMove(LightNode_light(node), node + 0x7Cu, 0xBF800000u);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (light == 0u || (light & ~0xFFFFFFu) != 0u)
	{
		vc_light = 0u;
		if ((((uint8_t)vcLight_flags(vc_light)) & 8u) != 0u)
		{
			Matrix3x3MultiplyVector(frame, node + 0x88u, node + 0x4Cu);
			QuadtreeObjectInsert(LightNode_light(node), frame);
			g_esp = g_esp + 0xCu;
			return;
		}
		QuadtreeObjectMove(LightNode_light(node), node + 0x7Cu, 0xBF800000u);
		g_esp = g_esp + 0xCu;
		return;
	}
	vcObjectCacheHandle = light;
	vc_light = MEM32((light & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(light >> 16)));
	vcObjectCacheData = vc_light;
	if ((((uint8_t)vcLight_flags(vc_light)) & 8u) != 0u)
	{
		Matrix3x3MultiplyVector(frame, node + 0x88u, node + 0x4Cu);
		QuadtreeObjectInsert(LightNode_light(node), frame);
		g_esp = g_esp + 0xCu;
		return;
	}
	QuadtreeObjectMove(LightNode_light(node), node + 0x7Cu, 0xBF800000u);
	g_esp = g_esp + 0xCu;
}

/* The LightNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LightNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t draw_data = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, light_node = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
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
			LightNodeUpdateQuadtree(object);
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
		light_node = object_2;
		QuadtreeObjectSetEnabled(LightNode_light(light_node), 0u);
		vcObjectRelease(LightNode_light(light_node));
		return 1u;
	}
	draw_data = handle;
	LightNodeDraw(object_2, data, draw_data);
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
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_3 = 0, set_flag_2 = 0;
	uint32_t clear = 0, set = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	node_handle_3 = Node_first_child(node);
	if (node_handle_3 == 0u)
		return node;
	set_flag_2 = set_flag;
	do
	{
		if (node_handle_3 != GameObjectLastHandle)
		{
			GameObjectFromHandle(node_handle_3, &node, &ignored, &ignored_2);
			node_2 = node;
		}
		else
			node_2 = GameObjectLastObject;
		node = node_handle_3 & 0x3F800u;
		if (node == 0x3800u)
		{
			node = NodeGetVcObject(node_handle_3);
			if (node != 0u)
			{
				if (set_flag_2 == 0u)
				{
					clear = 0u;
					set = 4u;
				}
				else
				{
					clear = 4u;
					set = 0u;
				}
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D82BAu, 3, node, set, clear);
				node = g_eax;
			}
		}
		node_handle_3 = Node_next_sibling(node_2);
	} while (node_handle_3 != 0u);
	return node;
}

/* Turns collision on or off for the scene objects of a ModelNode's children (NodeSetCollidable). */
uint32_t ModelNodeSetCollidable(uint32_t object_handle, uint32_t set_flag)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_3 = 0, set_flag_2 = 0;
	uint32_t clear = 0, set = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	node_handle_3 = Node_first_child(node);
	if (node_handle_3 == 0u)
		return node;
	set_flag_2 = set_flag;
	do
	{
		if (node_handle_3 != GameObjectLastHandle)
		{
			GameObjectFromHandle(node_handle_3, &node, &ignored, &ignored_2);
			node_2 = node;
		}
		else
			node_2 = GameObjectLastObject;
		node = node_handle_3 & 0x3F800u;
		if (node == 0x3800u)
		{
			node = NodeGetVcObject(node_handle_3);
			if (node != 0u)
			{
				if (set_flag_2 == 0u)
				{
					clear = 0u;
					set = 0x10u;
				}
				else
				{
					clear = 0x10u;
					set = 0u;
				}
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D834Au, 3, node, set, clear);
				node = g_eax;
			}
		}
		node_handle_3 = Node_next_sibling(node_2);
	} while (node_handle_3 != 0u);
	return node;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[9];
	uint8_t gap_30[64];
	uint32_t at_70;
	float position_x;
	float position_y;
	float position_z;
	float rotation_0;
	float rotation_1;
	float rotation_2;
	float rotation_3;
	float rotation_4;
	float rotation_5;
	float rotation_6;
	float rotation_7;
	float rotation_8;
	uint32_t scene_object;
	uint8_t gap_A8[72];
	uint32_t at_F0;
	uint32_t position_x_2;
	uint32_t position_y_2;
	uint32_t position_z_2;
	uint32_t at_100[9];
	uint32_t scene_object_2;
} ModelNodeCreateSceneNodes_Locals;

/* For each object of a model node's scene (the vcObject at its +0xD0): of class 7, a SceneObjectNode
   with the object's name, position, rotation and handle, the object put in the scene; of class 3, a
   LightNode with its name and position. */
void ModelNodeCreateSceneNodes(uint32_t node_handle, uint32_t node)
{
	ModelNodeCreateSceneNodes_Locals *local = NULL;
	uint8_t letter = 0;
	uint16_t part_kind = 0;
	uint32_t cache_data = 0, cached_handle = 0, frame = 0, handle = 0, ignored = 0, ignored_3 = 0, model_data = 0, object = 0, object_data = 0, object_handle = 0, object_handle_3 = 0, part = 0, part_count = 0, part_index = 0, part_node = 0, position_x = 0, position_y = 0, position_z = 0, resolved = 0, scene = 0, scene_object = 0, source_name = 0, target_name = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_scene_object = 0;
	uint32_t part_count_2 = 0, stack_13C = 0, stack = 0, node_2 = 0, node_handle_2 = 0;
	float position_2 = 0, position_3 = 0, rotation_0 = 0, rotation_1 = 0, rotation_2 = 0, rotation_3 = 0, rotation_4 = 0, rotation_5 = 0, rotation_6 = 0, rotation_7 = 0, rotation_8 = 0;

	g_esp = g_esp - 0x134u;
	frame = g_esp;
	local = (ModelNodeCreateSceneNodes_Locals *)XBOX_PTR(frame);
	node_handle_2 = node_handle;
	node_2 = node;
	scene = ModelNode_scene(node);
	if (scene == 0u)
	{
		g_esp = g_esp + 0x134u;
		return;
	}
	if (scene != vcObjectCacheHandle)
	{
		if ((scene & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = scene;
			vc_scene_object = MEM32((scene & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(scene >> 16)));
			vcObjectCacheData = vc_scene_object;
			stack = vc_scene_object;
		}
	}
	else
		stack = vcObjectCacheData;
	part_count = MEM32(stack + 0x104u);
	part_index = 0u;
	part_count_2 = part_count;
	stack_13C = 0u;
	if ((int32_t)part_count <= 0)
	{
		g_esp = g_esp + 0x134u;
		return;
	}
	for (;;)
	{
		part = MEM32(stack + 0x108u) + part_index * 8u;
		if (part == 0u)
		{
			part_index = stack_13C + 1u;
			stack_13C = part_index;
			if ((int32_t)part_count_2 <= (int32_t)part_index)
				break;
			continue;
		}
		part_kind = MEM16(part + 2u);
		if (part_kind != 7u)
		{
			if (part_kind != 5u && part_kind == 3u)
			{
				scene_object = MEM32(part);
				resolved = scene_object;
				vcObjectCacheResolve(&resolved, &ignored_3);
				object_data = resolved;
				if (object_data != 0u)
				{
					x86_rep_stos32(frame + 0xB0u, 0u, 0x20u);
					position_x = MEM32(object_data + 0xCu);
					local->at_F0 = node_handle_2;
					position_y = MEM32(object_data + 0x10u);
					local->position_x_2 = position_x;
					position_z = MEM32(object_data + 0x14u);
					handle = MEM32(part);
					local->scene_object_2 = scene_object;
					local->position_y_2 = position_y;
					local->position_z_2 = position_z;
					local->at_100[0] = 0x3F800000u;
					local->at_100[1] = 0u;
					local->at_100[2] = 0u;
					local->at_100[3] = 0u;
					local->at_100[4] = 0x3F800000u;
					local->at_100[5] = 0u;
					local->at_100[6] = 0u;
					local->at_100[7] = 0u;
					local->at_100[8] = 0x3F800000u;
					source_name = vcObjectGetName(handle);
					target_name = frame + 0xB0u;
					do
					{
						letter = MEM8(source_name);
						MEM8(target_name) = letter;
						target_name++;
						source_name++;
					} while (letter != 0u);
					GameObjectCreate(0xBu, 2u, frame + 0xB0u, 0x80u, &object_handle, &ignored, &ignored_3);
					NodeChangeFlags(object_handle, 0x80000u, 0u);
					SceneObjectInsertIntoTrees(scene_object);
				}
			}
		}
		else
		{
			scene_object = MEM32(part);
			vcSceneObjectChangeFlags(scene_object, 0u, 0x14u);
			vcSceneObjectSetCollisionGroups(scene_object, ModelNode_collision_flags(node_2));
			cached_handle = vcObjectCacheHandle;
			if (scene_object != cached_handle)
			{
				if (scene_object == 0u || (scene_object & ~0xFFFFFFu) != 0u)
				{
					cache_data = vcObjectCacheData;
					model_data = 0u;
				}
				else
				{
					vc_class = vcClassByType(scene_object >> 16);
					cached_handle = scene_object;
					vcObjectCacheHandle = cached_handle;
					cache_data = MEM32((scene_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
					vcObjectCacheData = cache_data;
					model_data = cache_data;
				}
			}
			else
			{
				cache_data = vcObjectCacheData;
				model_data = cache_data;
			}
			vc_object_cache_handle = MEM32(model_data + 0xBCu);
			if (vc_object_cache_handle != cached_handle)
			{
				if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
				{
					part_index = stack_13C + 1u;
					stack_13C = part_index;
					if ((int32_t)part_count_2 <= (int32_t)part_index)
						break;
					continue;
				}
				vcObjectCacheHandle = vc_object_cache_handle;
				vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = vc_object_cache_data;
				cache_data = vc_object_cache_data;
			}
			if (cache_data == 0u)
			{
				part_index = stack_13C + 1u;
				stack_13C = part_index;
				if ((int32_t)part_count_2 <= (int32_t)part_index)
					break;
				continue;
			}
			x86_rep_stos32(frame + 0x30u, 0u, 0x20u);
			position_2 = vcSceneObject_position(model_data)[0];
			local->at_70 = node_handle_2;
			position_3 = vcSceneObject_position(model_data)[1];
			local->position_x = position_2;
			position_2 = vcSceneObject_position(model_data)[2];
			local->position_y = position_3;
			rotation_0 = vcSceneObject_rotation(model_data)[0];
			local->position_z = position_2;
			rotation_1 = vcSceneObject_rotation(model_data)[1];
			local->rotation_0 = rotation_0;
			rotation_2 = vcSceneObject_rotation(model_data)[2];
			local->rotation_1 = rotation_1;
			rotation_3 = vcSceneObject_rotation(model_data)[3];
			local->rotation_2 = rotation_2;
			rotation_4 = vcSceneObject_rotation(model_data)[4];
			local->rotation_3 = rotation_3;
			rotation_5 = vcSceneObject_rotation(model_data)[5];
			local->rotation_4 = rotation_4;
			rotation_6 = vcSceneObject_rotation(model_data)[6];
			local->rotation_5 = rotation_5;
			rotation_7 = vcSceneObject_rotation(model_data)[7];
			rotation_8 = vcSceneObject_rotation(model_data)[8];
			local->rotation_6 = rotation_6;
			handle = MEM32(part);
			local->scene_object = scene_object;
			local->rotation_7 = rotation_7;
			local->rotation_8 = rotation_8;
			source_name = vcObjectGetName(handle);
			target_name = frame + 0x30u;
			do
			{
				letter = MEM8(source_name);
				MEM8(target_name) = letter;
				target_name++;
				source_name++;
			} while (letter != 0u);
			GameObjectCreate(0xBu, 7u, frame + 0x30u, 0x80u, &object_handle, &ignored, &ignored_3);
			object_handle_3 = object_handle;
			NodeChangeFlags(object_handle_3, 0x80000u, 0u);
			vcSceneObjectChangeFlags(scene_object, 0u, 0x14u);
			vcSceneObjectSetCollisionGroups(scene_object, ModelNode_collision_flags(node_2));
			if (object_handle_3 != GameObjectLastHandle)
			{
				GameObjectFromHandle(object_handle_3, &object, &ignored, &ignored_3);
				part_node = object;
			}
			else
				part_node = GameObjectLastObject;
			vcSceneObjectGetTransform(scene_object, frame + 0xCu, frame);
			Node_position_in_parent(part_node)[0] = local->at_0[0];
			Node_position_in_parent(part_node)[1] = local->at_0[1];
			Node_position_in_parent(part_node)[2] = local->at_0[2];
			Node_rotation_in_parent(part_node)[0] = local->at_C[0];
			Node_rotation_in_parent(part_node)[1] = local->at_C[1];
			Node_rotation_in_parent(part_node)[2] = local->at_C[2];
			Node_rotation_in_parent(part_node)[3] = local->at_C[3];
			Node_rotation_in_parent(part_node)[4] = local->at_C[4];
			Node_rotation_in_parent(part_node)[5] = local->at_C[5];
			Node_rotation_in_parent(part_node)[6] = local->at_C[6];
			Node_rotation_in_parent(part_node)[7] = local->at_C[7];
			Node_rotation_in_parent(part_node)[8] = local->at_C[8];
		}
		part_index = stack_13C + 1u;
		stack_13C = part_index;
		if ((int32_t)part_count_2 <= (int32_t)part_index)
			break;
	}
	g_esp = g_esp + 0x134u;
}

/* Gives a model node the scene of a name (class 8): a clone of it at +0xD0, a node for each of its
   objects (ModelNodeCreateSceneNodes) and the name at +0xD4. */
void ModelNodeSetScene(uint32_t name, uint32_t node, uint32_t handle)
{
	uint32_t object_handle = 0, object_handle_2 = 0, scene = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	object_handle = vcObjectGet(8u, name);
	object_handle_2 = object_handle;
	if (object_handle_2 != 0u)
	{
		scene = vcObjectClone(object_handle_2);
		ModelNode_scene(node) = scene;
		vcObjectRelease(object_handle_2);
		ModelNodeCreateSceneNodes(handle_2, node);
		x86_call(crt_strncpy, 0x000D87BEu, 3, node + 0xD4u, name, 0x40u);
	}
	Node_flags(node) |= 0x142u;
}

/* Message 0x2AFC of a ModelNode: replaces its scene with a new clone of the model named at +0xD4
   (vcObjectGet class 8, vcObjectClone), releasing the old, makes its scene nodes
   (ModelNodeCreateSceneNodes), copies the name back and sets the node's flags 0x142. */
void ModelNodeRecreateScene(uint32_t data, uint32_t handle, uint32_t model_node)
{
	uint32_t copy_handle = 0, data_2 = 0, handle_3 = 0, ignored = 0, ignored_2 = 0, model_name = 0, object = 0, object_handle = 0, object_handle_2 = 0, scene = 0, target = 0, target_handle = 0;
	uint32_t model_node_3 = 0;

	model_node_3 = model_node;
	data_2 = data;
	target_handle = MEM32(data_2);
	if (target_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle, &object, &ignored, &ignored_2);
		target = object;
	}
	else
		target = GameObjectLastObject;
	handle_3 = handle;
	GameObjectCopyPlacement(handle_3, MEM32(data_2));
	copy_handle = MEM32(data_2);
	model_name = model_node_3 + 0xD4u;
	object_handle_2 = vcObjectGet(8u, model_name);
	object_handle = object_handle_2;
	if (object_handle != 0u)
	{
		scene = vcObjectClone(object_handle);
		ModelNode_scene(target) = scene;
		vcObjectRelease(object_handle);
		ModelNodeCreateSceneNodes(copy_handle, target);
		x86_call(crt_strncpy, 0x000D8847u, 3, target + 0xD4u, model_name, 0x40u);
	}
	Node_flags(target) |= 0x142u;
}

/* The ModelNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ModelNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_3 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model_node = 0, model_node_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		data_3 = data;
		NodeInitFromStart(handle, data_3);
		model_node = object_2;
		ModelNode_collision_flags(model_node) = 8u;
		if (MEM8(data_3) == 0u)
			return 1u;
		ModelNodeSetScene(data_3, model_node, handle);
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
		vcObjectRelease(ModelNode_scene(object_2));
		return 1u;
	}
	model_node_2 = object;
	ModelNodeRecreateScene(data, handle, model_node_2);
	return 1u;
}

/* Reads an object of the ModelNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t ModelNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint8_t letter = 0;
	uint32_t collision_ptr = 0, file_2 = 0, ignored = 0, ignored_2 = 0, model_name = 0, model_node = 0, node_handle = 0, node_handle_2 = 0, object = 0, object_handle = 0, version_2 = 0;
	uint32_t node_handle_3 = 0;

	file_2 = file;
	version_2 = version;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	node_handle_3 = node_handle_2;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		model_node = object;
	}
	else
		model_node = GameObjectLastObject;
	if ((int32_t)version_2 < 1)
	{
		MEM32(model_node + 0x114u) = 8u;
		object_handle = vcObjectLoad(file_2);
		MEM32(model_node + 0xD0u) = object_handle;
		do
		{
			letter = MEM8(model_node);
			MEM8(model_node + 0xD4u) = letter;
			model_node++;
		} while (letter != 0u);
		return node_handle_2;
	}
	model_name = model_node + 0xD4u;
	vcFileReadBytes(file_2, model_name, 0x40u);
	if ((int32_t)version_2 < 2)
		MEM32(model_node + 0x114u) = 8u;
	else
	{
		collision_ptr = model_node + 0x114u;
		vcFileReadU32(file_2, collision_ptr);
		if (MEM32(collision_ptr) == 0u)
			MEM32(collision_ptr) = 8u;
	}
	ModelNodeSetScene(model_name, model_node, node_handle_3);
	return node_handle_3;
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
	uint32_t baseline = 0, baseline_ptr = 0, count = 0, counter_ptr = 0, game_object_entry = 0, i = 0, key_val_counters_node = 0, stat = 0, stat_entry = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	key_val_counters_node = object;
	if (KeyValCountersNode_started(key_val_counters_node) == 0u)
	{
		i = 0u;
		counter_ptr = key_val_counters_node + 0xD0u;
		do
		{
			stat = MEM32(counter_ptr);
			if (stat != 0xFFFFFFFFu)
			{
				stat_entry = StatsAllocSlot(stat);
				if (stat_entry != 0u)
					MEM32(counter_ptr + 0x18u) = StatEntry_count(stat_entry);
				StatsSetValue(i + 0x3Cu, 0u, 0u);
			}
			i++;
			counter_ptr += 4u;
		} while ((int32_t)i < 5);
		KeyValCountersNode_started(key_val_counters_node) = 1u;
	}
	i = 0u;
	baseline_ptr = key_val_counters_node + 0xE8u;
	do
	{
		stat = MEM32(baseline_ptr - 0x18u);
		if (stat != 0xFFFFFFFFu)
		{
			stat_entry = StatsAllocSlot(stat);
			if (stat_entry != 0u)
			{
				count = StatEntry_count(stat_entry);
				baseline = MEM32(baseline_ptr);
				if ((int32_t)baseline < (int32_t)count)
					StatsSetValue(i + 0x3Cu, 0u, count - baseline);
			}
		}
		i++;
		baseline_ptr += 4u;
	} while ((int32_t)i < 5);
	game_object_entry = entry_2;
	GameObjectEntry_timer(game_object_entry) = 0x96;
	return game_object_entry;
}

/* A KeyValCounters node's start: no key in any of its five counters, their shown values zeroed, and its
   update installed outside the editor. */
void KeyValCountersNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t zero = 0;
	uint32_t baseline_ptr = 0, i = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	Node_flags(node) |= 0x100u;
	Node_state(node) = 1;
	i = 0u;
	baseline_ptr = node + 0xE8u;
	do
	{
		MEM32(baseline_ptr - 0x18u) = 0xFFFFFFFFu;
		MEM32(baseline_ptr) = 0u;
		StatsSetValue(i + 0x3Cu, 0u, 0u);
		baseline_ptr += 4u;
		i++;
	} while ((int32_t)i < 5);
	KeyValCountersNode_started(node) = 0u;
	zero = EditorModeOn == 0u;
	GameObjectEntry_update(entry_2) = ((zero == 0u) - 1u) & 0xD8AE0u;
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
uint32_t KeyValCountersNode_Load(uint32_t file, uint32_t type)
{
	uint32_t counter_ptr = 0, counters_node = 0, file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, remaining = 0;
	uint32_t counters_node_2 = 0;
	uint32_t t1 = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, &counters_node, &ignored, &ignored_2);
	else
		counters_node = GameObjectLastObject;
	counters_node_2 = counters_node;
	counter_ptr = counters_node + 0xD0u;
	remaining = 5u;
	do
	{
		vcFileReadU32(file_2, counter_ptr);
		counter_ptr += 4u;
		t1 = remaining;
		remaining = t1 - 1u;
	} while (t1 != 1u);
	GameObjectSendSetOrToggleState(node_handle_2, MEM32(counters_node_2 + 0xC8u));
	return node_handle_2;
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
uint32_t CosmeticUnitCreate(uint32_t handle, uint32_t rotation, uint32_t swatch_index, uint32_t vector3, uint32_t model_index, uint32_t motion_index, uint32_t lane_speed)
{
	uint32_t civilians_node_model_index = 0, cosmetic_unit = 0, matrix3x3 = 0, motion_index_2 = 0;
	uint32_t model_index_2 = 0;
	float z = 0;

	model_index_2 = model_index;
	matrix3x3 = rotation;
	cosmetic_unit = CiviliansAllocUnit(handle);
	if (cosmetic_unit == 0u)
		return 0u;
	civilians_node_model_index = model_index_2;
	if (CiviliansNodeModels(civilians_node_model_index) == 0u || CiviliansNodeSwatches(swatch_index) == 0u)
		return 0u;
	motion_index_2 = motion_index;
	if (CiviliansNodeMotions(motion_index_2) == 0u)
		return 0u;
	CosmeticUnit_rotation(cosmetic_unit)[0] = Matrix3x3_xx(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[1] = Matrix3x3_xy(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[2] = Matrix3x3_xz(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[3] = Matrix3x3_yx(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[4] = Matrix3x3_yy(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[5] = Matrix3x3_yz(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[6] = Matrix3x3_zx(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[7] = Matrix3x3_zy(matrix3x3);
	CosmeticUnit_rotation(cosmetic_unit)[8] = Matrix3x3_zz(matrix3x3);
	CosmeticUnit_position(cosmetic_unit)[0] = Vector3_x(vector3);
	CosmeticUnit_position(cosmetic_unit)[1] = Vector3_y(vector3);
	z = Vector3_z(vector3);
	CosmeticUnit_state(cosmetic_unit) = motion_index_2;
	CosmeticUnit_position(cosmetic_unit)[2] = z;
	CosmeticUnit_model_index(cosmetic_unit) = civilians_node_model_index;
	CosmeticUnit_swatch_index(cosmetic_unit) = swatch_index;
	CosmeticUnit_lane_speed(cosmetic_unit) = lane_speed;
	CosmeticUnit_state_time(cosmetic_unit) = vcGameTime;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t direction_y;
	uint32_t direction_z;
	float at_C;
	uint32_t at_10;
	float at_14;
	uint32_t at_18[9];
} CosmeticUnitSpawn_Locals;

/* Makes up to the number asked of civilians at random places in one lane's box, each with a random
   model, swatch and heading, and returns how many it made. */
uint32_t CosmeticUnitSpawn(uint32_t lane_index, uint32_t count, uint32_t node, uint32_t motion_index)
{
	CosmeticUnitSpawn_Locals *local = NULL;
	uint8_t speed_index = 0;
	uint32_t box_max_ptr = 0, civilians_node = 0, direction_y = 0, direction_z = 0, frame = 0, ignored = 0, lane = 0, lane_number = 0, lane_speed = 0, max_z = 0, min_z = 0, model_index = 0, model_number = 0, random_number = 0, rotation = 0, swatch_index = 0, unit = 0;
	uint32_t box_max_ptr_2 = 0, stack = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, motion_index_2 = 0, node_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, random_unit = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (CosmeticUnitSpawn_Locals *)XBOX_PTR(frame);
	node_2 = node;
	motion_index_2 = motion_index;
	civilians_node = node;
	lane = lane_index * 0x4Cu + civilians_node;
	stack_48 = 0u;
	if (MEM32(lane + 0xF0u) == 0u)
	{
		g_esp = g_esp + 0x3Cu;
		return 0u;
	}
	if ((int32_t)count <= 0)
	{
		g_esp = g_esp + 0x3Cu;
		return stack_48;
	}
	box_max_ptr_2 = (lane_index + 3u) * 0x4Cu + civilians_node;
	lane_number = lane_index & 0xFu;
	stack = count;
	do
	{
		box_max_ptr = box_max_ptr_2;
		stack_50 = MEM32(lane + 0xD8u);
		stack_4C = MEM32(box_max_ptr);
		f0 = vcRandomCosmeticUnit();
		min_z = MEM32(lane + 0xE0u);
		max_z = MEM32(lane + 0xECu);
		f0 = x87_round(f0 * x87_round(x87_float(stack_4C) - x87_float(stack_50)));
		local->at_10 = MEM32(lane + 0xDCu);
		stack_4C = max_z;
		f0 = x87_round(f0 + x87_float(stack_50));
		stack_50 = min_z;
		local->at_C = (float)f0;
		random_unit = vcRandomCosmeticUnit();
		local->at_14 = (float)x87_round(x87_round(random_unit * x87_round(x87_float(stack_4C) - x87_float(stack_50))) + x87_float(stack_50));
		random_unit = vcRandomCosmeticUnit();
		if ((int32_t)x87_ftol(x87_round(random_unit * 4.0)) >= 3)
			model_number = 3u;
		else
		{
			random_unit = vcRandomCosmeticUnit();
			model_number = x87_ftol(x87_round(random_unit * 4.0));
		}
		if (MEM32(lane + 0x118u) == 0u)
		{
			random_number = vcRandomCosmetic();
			min_z = 3u;
			swatch_index = x86_urem64(0u, random_number, 3u);
		}
		else
			swatch_index = 3u;
		if ((MEM8(lane + 0xF0u) & 4u) == 0u)
		{
			local->at_18[0] = 0x3F800000u;
			local->at_18[1] = 0u;
			local->at_18[2] = 0u;
			local->at_18[3] = 0u;
			local->at_18[4] = 0x3F800000u;
			local->at_18[5] = 0u;
			local->at_18[6] = 0u;
			local->at_18[7] = 0u;
			local->at_18[8] = 0x3F800000u;
			random_unit = vcRandomCosmeticUnit();
			MatrixSetHeadingPitch(frame + 0x18u, float_to_bits((float)x87_round(random_unit * 359.9f)), 0u, &ignored, &rotation);
		}
		else
		{
			direction_y = MEM32(lane + 0xF8u);
			direction_z = MEM32(lane + 0xFCu);
			local->at_0 = MEM32(lane + 0xF4u);
			f0_2 = x87_float(local->at_0);
			local->direction_y = direction_y;
			local->direction_z = direction_z;
			if (f0_2 < 0.0001f && x87_float(local->at_0) > -0.0001f && x87_float(local->direction_y) < 0.0001f && x87_float(local->direction_y) > -0.0001f && x87_float(local->direction_z) < 0.0001f && x87_float(local->direction_z) > -0.0001f)
			{
				local->at_0 = 0x3F800000u;
				MEM32(lane + 0xF4u) = 0x3F800000u;
			}
			OrthonormalBasisBuildFromDirection(frame + 0x18u, frame, &ignored, &rotation);
		}
		random_unit = vcRandomCosmeticUnit();
		if ((uint32_t)x87_ftol(x87_round(random_unit * 5.0)) >= 4u)
			speed_index = 4u;
		else
		{
			random_unit = vcRandomCosmeticUnit();
			speed_index = (uint8_t)x87_ftol(x87_round(random_unit * 5.0));
		}
		lane_speed = ((speed_index & 0xFu) << 4) | lane_number;
		unit = CiviliansNode_scene_object(node_2);
		model_index = model_number;
		unit = CosmeticUnitCreate(unit, frame + 0x18u, swatch_index, frame + 0xCu, model_index, motion_index_2, lane_speed);
		if (unit != 0u)
		{
			MEM32(lane + 0x120u) = MEM32(lane + 0x120u) + 1u;
			stack_48 = stack_48 + 1u;
		}
		t1 = stack;
		stack = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 0x3Cu;
	return stack_48;
}

/* The CiviliansNode type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t CiviliansNode_Startup(void)
{
	uint32_t civilians_node_male01_object = 0, civilians_node_scene = 0, object_handle = 0, result = 0;

	civilians_node_scene = vcObjectCreate(0x30u);
	CiviliansNodeScene = civilians_node_scene;
	vcSceneObjectChangeFlags(civilians_node_scene, 0x1014u, 0u);
	object_handle = vcObjectGet(6u, Male01Average140Text_VA);
	CiviliansNodeModels(0) = object_handle;
	object_handle = vcObjectGet(6u, Female01Average150Text_VA);
	CiviliansNodeModels(1) = object_handle;
	object_handle = vcObjectGet(6u, Male02PhattBoy140Text_VA);
	CiviliansNodeModels(2) = object_handle;
	object_handle = vcObjectGet(6u, Female02ShortSkirt177Text_VA);
	CiviliansNodeModels(3) = object_handle;
	object_handle = vcObjectGet(2u, PeopleSwatches01Text_VA);
	CiviliansNodeSwatches(0) = object_handle;
	object_handle = vcObjectGet(2u, PeopleSwatches02Text_VA);
	CiviliansNodeSwatches(1) = object_handle;
	object_handle = vcObjectGet(2u, PeopleSwatches03Text_VA);
	CiviliansNodeSwatches(2) = object_handle;
	object_handle = vcObjectGet(2u, PeopleRdfSwatches01Text_VA);
	CiviliansNodeSwatches(3) = object_handle;
	object_handle = vcObjectGet(9u, CiviliansNodePhIdleText_VA);
	CiviliansNodeMotions(0) = object_handle;
	object_handle = vcObjectGet(9u, PhWalkText_VA);
	CiviliansNodeMotions(1) = object_handle;
	object_handle = vcObjectGet(9u, PhRunText_VA);
	CiviliansNodeMotions(2) = object_handle;
	object_handle = vcObjectGet(9u, PhDieText_VA);
	CiviliansNodeMotions(3) = object_handle;
	civilians_node_male01_object = vcMultiSubObjectCreateByName(Male01Text_VA);
	CiviliansNodeMale01Object = civilians_node_male01_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D92F4u, 3, civilians_node_male01_object, 0x1014u, 0u);
	result = g_eax;
	return result;
}

/* The CiviliansNode type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t CiviliansNode_Shutdown(void)
{
	uint32_t civilians_node_model_entry = 0, civilians_node_motion_entry = 0, civilians_node_swatch_entry = 0, handle = 0, released = 0;

	vcObjectRelease(CiviliansNodeScene);
	handle = CiviliansNodeMale01Object;
	CiviliansNodeScene = 0u;
	vcObjectRelease(handle);
	CiviliansNodeMale01Object = 0u;
	civilians_node_model_entry = CiviliansNodeModels_VA;
	do
	{
		vcObjectRelease(MEM32(civilians_node_model_entry));
		MEM32(civilians_node_model_entry) = 0u;
		civilians_node_model_entry += 4u;
	} while ((int32_t)civilians_node_model_entry < 0x221844);
	civilians_node_motion_entry = CiviliansNodeMotions_VA;
	do
	{
		released = MEM32(civilians_node_motion_entry);
		g_eax = released;
		released = vcObjectRelease(released);
		MEM32(civilians_node_motion_entry) = 0u;
		civilians_node_motion_entry += 4u;
	} while ((int32_t)civilians_node_motion_entry < 0x221854);
	civilians_node_swatch_entry = CiviliansNodeSwatches_VA;
	do
	{
		g_eax = released;
		released = vcObjectRelease(MEM32(civilians_node_swatch_entry));
		MEM32(civilians_node_swatch_entry) = 0u;
		civilians_node_swatch_entry += 4u;
	} while ((int32_t)civilians_node_swatch_entry < 0x221864);
	return released;
}

/* Shows or hides a CiviliansNode's scene_object, which draws its civilians. */
void CiviliansNodeSetVisible(uint32_t node_handle, uint32_t visible)
{
	uint32_t zero = 0, carry = 0;
	uint32_t civilians_node = 0, civilians_node_handle = 0, ignored = 0, ignored_2 = 0, negated = 0, visible_2 = 0;

	civilians_node_handle = node_handle;
	if (civilians_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(civilians_node_handle, &civilians_node, &ignored, &ignored_2);
	else
		civilians_node = GameObjectLastObject;
	if (civilians_node != 0u)
	{
		visible_2 = visible;
		negated = visible_2;
		carry = negated != 0u;
		negated = 0u - negated;
		zero = visible_2 == 0u;
		vcSceneObjectChangeFlags(CiviliansNode_scene_object(civilians_node), ((zero == 0u) - 1u) & 4u, (negated - negated - carry) & 4u);
	}
}

typedef volatile struct
{
	float at_0;
	union { uint32_t u; float f; } at_4;
	float at_8;
	uint32_t at_C[3];
	float range;
} SceneObjectUpdateCosmeticUnits_Locals;

/* A civilians node's update: fills with civilians the lanes within range of the object it watches
   (player 1's entity unless set), and has each one stand, walk or run, turning at its lane's edge. */
uint32_t SceneObjectUpdateCosmeticUnits(uint32_t ecx, uint32_t node, uint32_t time)
{
	SceneObjectUpdateCosmeticUnits_Locals *local = NULL;
	bool L_0D9630 = false;
	uint8_t lane_flags = 0, state = 0;
	uint32_t civilians_node = 0, cosmetic_unit = 0, cosmetic_unit_2 = 0, current = 0, dead_unit = 0, difference = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, in_range = 0, lane_ptr = 0, lane_then_spawned = 0, live_count = 0, next_lane = 0, now = 0, object = 0, player = 0, player_handle = 0, position = 0, position_from = 0, position_ptr = 0, quotient_high = 0, rest = 0, result = 0, scene_object = 0, spawned = 0, step = 0, target = 0, third = 0, to_spawn = 0, unit_lane = 0;
	uint32_t stack_2C = 0, stack = 0, node_2 = 0, scene_object_3 = 0, time_2 = 0, stack_1FFFFC = 0;
	double f0 = 0, f0_2 = 0, random_unit = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (SceneObjectUpdateCosmeticUnits_Locals *)XBOX_PTR(frame);
	time_2 = time;
	result = EditorModeOn;
	esi = 0u;
	if (result != 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return result;
	}
	civilians_node = node;
	if (CiviliansNode_updated_at(civilians_node) == esi)
	{
		if (CiviliansNode_object(civilians_node) == esi)
		{
			player_handle = Players(0);
			if (player_handle != GameObjectLastHandle)
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			else
				player = GameObjectLastObject;
			if (player != esi)
				CiviliansNode_object(civilians_node) = Player_entity_handle(player);
		}
		x86_call(vcSceneObjectChangeFlags_entry, 0x000D9453u, 3, CiviliansNode_scene_object(civilians_node), esi, 4u);
		result = g_eax;
		ecx = g_ecx;
		CiviliansNode_updated_at(civilians_node) = time_2;
	}
	if ((uint32_t)Node_state(civilians_node) != 1u)
	{
		g_esp = g_esp + 0x1Cu;
		return result;
	}
	if (CiviliansNode_next_spawn_time(civilians_node) < time_2)
	{
		object = CiviliansNode_object(civilians_node);
		local->range = CiviliansNode_range(civilians_node);
		CiviliansNode_shortfall(civilians_node) = esi;
		lane_ptr = civilians_node + 0xD8u;
		stack = lane_ptr;
		if (object != GameObjectLastHandle)
			GameObjectFromHandle(object, &result, &ignored, &ignored_2);
		else
			result = GameObjectLastObject;
		if (result == esi)
		{
			g_esp = g_esp + 0x1Cu;
			return result;
		}
		local->at_C[0] = MEM32(result + 8u);
		local->at_C[1] = MEM32(result + 0xCu);
		local->at_C[2] = MEM32(result + 0x10u);
		stack_1FFFFC = esi;
		stack_2C = civilians_node + 0xF0u;
		do
		{
			if (CiviliansLane_active(lane_ptr) != 0u)
			{
				CiviliansLaneTrackEntity(lane_ptr, 0u);
				in_range = SphereIntersectsBox(frame + 0xCu, lane_ptr);
				if (in_range != 0u)
				{
					live_count = CiviliansLane_live_count(lane_ptr);
					to_spawn = CiviliansLane_count(lane_ptr);
					CiviliansLane_in_range(lane_ptr) = 1u;
					if ((int32_t)live_count < (int32_t)to_spawn)
					{
						to_spawn -= live_count;
						spawned = 0u;
						if ((MEM8(stack_2C) & 4u) == 0u)
						{
							quotient_high = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)to_spawn) >> 32;
							lane_then_spawned = stack_1FFFFC;
							third = quotient_high + (quotient_high >> 31);
							lane_then_spawned = CosmeticUnitSpawn(lane_then_spawned, third, civilians_node, spawned);
							spawned = lane_then_spawned;
							rest = to_spawn - third;
							to_spawn = rest - ((int32_t)rest >> 31);
							lane_then_spawned = stack_1FFFFC;
							to_spawn = (int32_t)to_spawn >> 1;
							lane_then_spawned = CosmeticUnitSpawn(lane_then_spawned, to_spawn, civilians_node, 2u);
							spawned += lane_then_spawned;
						}
						lane_then_spawned = stack_1FFFFC;
						lane_then_spawned = CosmeticUnitSpawn(lane_then_spawned, to_spawn, civilians_node, 1u);
						lane_ptr = stack;
						spawned += lane_then_spawned;
						if ((int32_t)spawned < (int32_t)to_spawn)
							CiviliansNode_shortfall(civilians_node) += to_spawn - spawned;
					}
				}
				else
					CiviliansLane_in_range(lane_ptr) = in_range;
			}
			next_lane = stack_1FFFFC + 1u;
			lane_ptr += 0x4Cu;
			stack_1FFFFC = next_lane;
			stack_2C = stack_2C + 0x4Cu;
			stack = lane_ptr;
		} while ((int32_t)next_lane < 0x10);
		ecx = time_2 + 0x64u;
		CiviliansNode_next_spawn_time(civilians_node) = ecx;
	}
	vcPhysiqueManagerGetFirstUnit(CiviliansNode_scene_object(civilians_node), &cosmetic_unit, &ecx);
	cosmetic_unit_2 = cosmetic_unit;
	stack_2C = 0u;
	if (cosmetic_unit_2 == 0u)
	{
		result = CiviliansUpdateBoundingBox(CiviliansNode_scene_object(civilians_node));
		CiviliansNode_updated_at(civilians_node) = time_2;
		g_esp = g_esp + 0x1Cu;
		return result;
	}
	do
	{
		unit_lane = (CosmeticUnit_lane_speed(cosmetic_unit_2) & 0xFu) * 0x4Cu + civilians_node + 0xD8u;
		L_0D9630 = (uint32_t)CiviliansNode_shortfall(civilians_node) == 0u || CiviliansLane_in_range(unit_lane) != 0u;
		if (!L_0D9630)
		{
			ecx = CiviliansLane_live_count(unit_lane);
			L_0D9630 = ecx == 0u;
			if (!L_0D9630)
			{
				cosmetic_unit = cosmetic_unit_2;
				cosmetic_unit_2 = CosmeticUnit_next(cosmetic_unit_2);
				CiviliansLane_live_count(unit_lane) = ecx - 1u;
				scene_object = CiviliansNode_scene_object(civilians_node);
				node_2 = cosmetic_unit;
				CiviliansNode_shortfall(civilians_node)--;
				scene_object_3 = scene_object;
				ecx = CiviliansFreeUnit(scene_object_3, node_2);
				stack_2C = 0u;
			}
		}
		if (L_0D9630)
		{
			state = CosmeticUnit_state(cosmetic_unit_2);
			if (state != 0u)
			{
				if (state != 1u)
				{
					if (state != 2u)
					{
						if (state == 3u && CosmeticUnit_state_time(cosmetic_unit_2) < vcGameTime)
							stack_2C = cosmetic_unit_2;
					}
					else
					{
						local->at_0 = CosmeticUnit_rotation(cosmetic_unit_2)[2];
						local->at_4.f = CosmeticUnit_rotation(cosmetic_unit_2)[5];
						local->at_8 = CosmeticUnit_rotation(cosmetic_unit_2)[8];
						position_ptr = cosmetic_unit_2 + 0x24u;
						stack_1FFFFC = float_to_bits((float)FLOAT_AT(((CosmeticUnit_lane_speed(cosmetic_unit_2) >> 4) & 0xFu) * 4u + CiviliansFastSpeeds_VA));
						step = frame;
						position_from = position_ptr;
						t1 = x87_round(x87_round((double)Vector3_x(step) * x87_float(stack_1FFFFC)) + (double)Vector3_x(position_from));
						t2 = x87_round(x87_round((double)Vector3_y(step) * x87_float(stack_1FFFFC)) + (double)Vector3_y(position_from));
						Vector3_z(position_ptr) = (float)x87_round(x87_round((double)Vector3_z(step) * x87_float(stack_1FFFFC)) + (double)Vector3_z(position_from));
						Vector3_x(position_ptr) = (float)t1;
						Vector3_y(position_ptr) = (float)t2;
						now = vcGameTime;
						if (CosmeticUnit_state_time(cosmetic_unit_2) < now)
						{
							random_unit = vcRandomCosmeticUnit();
							if (random_unit < 0.04f)
							{
								CosmeticUnit_state(cosmetic_unit_2) = 1u;
								CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime + 0x9C4u;
							}
						}
					}
				}
				else
				{
					local->at_0 = CosmeticUnit_rotation(cosmetic_unit_2)[2];
					local->at_4.f = CosmeticUnit_rotation(cosmetic_unit_2)[5];
					local->at_8 = CosmeticUnit_rotation(cosmetic_unit_2)[8];
					position_ptr = cosmetic_unit_2 + 0x24u;
					stack_1FFFFC = float_to_bits((float)FLOAT_AT(((CosmeticUnit_lane_speed(cosmetic_unit_2) >> 4) & 0xFu) * 4u + CiviliansSlowSpeeds_VA));
					step = frame;
					position_from = position_ptr;
					t3 = x87_round(x87_round((double)Vector3_x(step) * x87_float(stack_1FFFFC)) + (double)Vector3_x(position_from));
					t4 = x87_round(x87_round((double)Vector3_y(step) * x87_float(stack_1FFFFC)) + (double)Vector3_y(position_from));
					Vector3_z(position_ptr) = (float)x87_round(x87_round((double)Vector3_z(step) * x87_float(stack_1FFFFC)) + (double)Vector3_z(position_from));
					Vector3_x(position_ptr) = (float)t3;
					Vector3_y(position_ptr) = (float)t4;
					if (CosmeticUnit_state_time(cosmetic_unit_2) < vcGameTime)
					{
						random_unit = vcRandomCosmeticUnit();
						if (random_unit < 0.15f)
						{
							random_unit = vcRandomCosmeticUnit();
							if (!(random_unit < 0.5))
							{
								CosmeticUnit_state(cosmetic_unit_2) = 0u;
								CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime + 0x5DCu;
							}
							else
							{
								CosmeticUnit_state(cosmetic_unit_2) = 2u;
								CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime + 0x7D0u;
							}
						}
					}
				}
			}
			else if (CosmeticUnit_state_time(cosmetic_unit_2) < vcGameTime)
			{
				random_unit = vcRandomCosmeticUnit();
				if (!(random_unit < 0.25))
					CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime;
				else
				{
					random_unit = vcRandomCosmeticUnit();
					if (!(random_unit < 0.5))
					{
						CosmeticUnit_state(cosmetic_unit_2) = 1u;
						CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime + 0x9C4u;
						CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime;
					}
					else
					{
						CosmeticUnit_state(cosmetic_unit_2) = 2u;
						CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime + 0x7D0u;
						CosmeticUnit_state_time(cosmetic_unit_2) = vcGameTime;
					}
				}
			}
			position = cosmetic_unit_2 + 0x24u;
			ecx = 0u;
			if ((double)CosmeticUnit_position(cosmetic_unit_2)[0] < (double)CiviliansLane_box_min(unit_lane)[0])
				ecx = 1u;
			if ((double)Vector3_x(position) > (double)CiviliansLane_box_max(unit_lane)[0])
				ecx |= 2u;
			if ((double)Vector3_z(position) < (double)CiviliansLane_box_min(unit_lane)[2])
				ecx |= 4u;
			if ((double)Vector3_z(position) > (double)CiviliansLane_box_max(unit_lane)[2])
				ecx |= 8u;
			if (ecx != 0u)
			{
				state = CosmeticUnit_state(cosmetic_unit_2);
				if (state != 0u && state != 3u)
				{
					lane_flags = (uint8_t)CiviliansLane_active(unit_lane);
					stack_1FFFFC = float_to_bits((float)x87_round(x87_round((double)CiviliansLane_box_max(unit_lane)[0] - (double)CiviliansLane_box_min(unit_lane)[0]) * 0.5));
					stack = float_to_bits((float)x87_round(x87_round((double)CiviliansLane_box_max(unit_lane)[2] - (double)CiviliansLane_box_min(unit_lane)[2]) * 0.5));
					if ((lane_flags & 4u) == 0u)
					{
						if ((lane_flags & 1u) != 0u)
						{
							vcBoxCenter(unit_lane, frame);
							target = frame;
							current = position;
							difference = frame;
							y = x87_round((double)Vector3_y(target) - (double)Vector3_y(current));
							t5 = x87_round((double)Vector3_z(target) - (double)Vector3_z(current));
							Vector3_x(difference) = (float)x87_round((double)Vector3_x(target) - (double)Vector3_x(current));
							Vector3_y(difference) = (float)y;
							Vector3_z(difference) = (float)t5;
							random_unit = vcRandomCosmeticUnit();
							if (!(random_unit < 0.25))
							{
								if (!(random_unit < 0.5))
								{
									if (!(random_unit < 0.75))
									{
										f0_2 = vcRandomCosmeticUnit();
										f0_2 = x87_round((double)local->at_0 - x87_round(f0_2 * x87_float(stack_1FFFFC)));
									}
									else
									{
										f0_2 = vcRandomCosmeticUnit();
										f0_2 = x87_round(x87_round(f0_2 * x87_float(stack_1FFFFC)) + (double)local->at_0);
									}
									local->at_0 = (float)f0_2;
									f0_2 = vcRandomCosmeticUnit();
									f0_2 = x87_round((double)local->at_8 - x87_round(f0_2 * x87_float(stack)));
								}
								else
								{
									f0_2 = vcRandomCosmeticUnit();
									f0_2 = x87_round((double)local->at_0 - x87_round(f0_2 * x87_float(stack_1FFFFC)));
									local->at_0 = (float)f0_2;
									f0_2 = vcRandomCosmeticUnit();
									f0_2 = x87_round(x87_round(f0_2 * x87_float(stack)) + (double)local->at_8);
								}
							}
							else
							{
								f0_2 = vcRandomCosmeticUnit();
								f0_2 = x87_round(x87_round(f0_2 * x87_float(stack_1FFFFC)) + (double)local->at_0);
								local->at_0 = (float)f0_2;
								f0_2 = vcRandomCosmeticUnit();
								f0_2 = x87_round(x87_round(f0_2 * x87_float(stack)) + (double)local->at_8);
							}
							local->at_8 = (float)f0_2;
							local->at_4.u = 0u;
							Vector3Normalize(frame);
							OrthonormalBasisBuildFromDirection(cosmetic_unit_2, frame, &ignored_3, &ecx);
						}
					}
					else
					{
						local->at_0 = CosmeticUnit_rotation(cosmetic_unit_2)[2];
						local->at_4.f = CosmeticUnit_rotation(cosmetic_unit_2)[5];
						f0 = (double)CosmeticUnit_rotation(cosmetic_unit_2)[8];
						local->at_0 = (float)-(double)local->at_0;
						local->at_4.f = (float)-x87_float(local->at_4.u);
						local->at_8 = (float)-f0;
						OrthonormalBasisBuildFromDirection(cosmetic_unit_2, frame, &ignored_3, &ecx);
					}
				}
			}
			dead_unit = stack_2C;
			cosmetic_unit_2 = CosmeticUnit_next(cosmetic_unit_2);
			if (dead_unit != 0u)
			{
				node_2 = dead_unit;
				CiviliansLane_live_count(unit_lane)--;
				scene_object_3 = CiviliansNode_scene_object(civilians_node);
				ecx = CiviliansFreeUnit(scene_object_3, node_2);
				stack_2C = 0u;
			}
		}
	} while (cosmetic_unit_2 != 0u);
	result = CiviliansUpdateBoundingBox(CiviliansNode_scene_object(civilians_node));
	CiviliansNode_updated_at(civilians_node) = time_2;
	g_esp = g_esp + 0x1Cu;
	return result;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	union { uint32_t u; float f; } position_y;
	union { uint32_t u; float f; } position_z;
	uint8_t gap_C[64];
	uint32_t flags;
	uint8_t gap_50[4];
	uint32_t at_54;
	uint8_t gap_58[4];
	uint32_t at_5C[9];
} CiviliansNodeCreateLanePoint_Locals;

/* In the editor, makes the PointNode that marks one lane of a civilians node, at the middle of the
   lane's box. */
void CiviliansNodeCreateLanePoint(uint32_t node, uint32_t entry_index, uint32_t flags)
{
	CiviliansNodeCreateLanePoint_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, lane = 0, lane_name = 0, object_handle = 0, object_handle_3 = 0;
	float position_y = 0, position_z = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (CiviliansNodeCreateLanePoint_Locals *)XBOX_PTR(frame);
	if (EditorModeOn != 0u)
	{
		lane = entry_index * 0x4Cu + node;
		if (MEM32(lane + 0xF0u) != 0u)
		{
			local->at_0.f = Node_position(node)[0];
			position_y = Node_position(node)[1];
			position_z = Node_position(node)[2];
			local->position_y.f = position_y;
			local->position_z.f = position_z;
			x86_rep_stos32(frame + 0xCu, 0u, 0x20u);
			local->at_5C[1] = 0u;
			local->at_5C[2] = 0u;
			local->at_5C[3] = 0u;
			local->at_5C[5] = 0u;
			local->at_5C[6] = 0u;
			local->at_5C[7] = 0u;
			local->flags = flags;
			local->at_5C[0] = 0x3F800000u;
			local->at_5C[4] = 0x3F800000u;
			local->at_5C[8] = 0x3F800000u;
			vcBoxCenter(lane + 0xD8u, frame + 0x50u);
			local->at_54 = MEM32(lane + 0xDCu);
			lane_name = x86_call(vcFormat_entry, 0x000D9B2Bu, 2, CiviliansVolumeFormat_VA, entry_index + 1u);
			x86_call(crt_strncpy, 0x000D9B39u, 3, frame + 0xCu, lane_name, 0x40u);
			GameObjectCreate(0xBu, 0xAu, frame + 0xCu, 0x80u, &object_handle, &ignored, &ignored_2);
			object_handle_3 = object_handle;
			PointNodeSetCivilianLane(object_handle_3, entry_index);
			if (object_handle_3 != 0u)
			{
				local->at_0.u = 0u;
				local->position_y.u = 0u;
				local->position_z.u = 0u;
				GameObjectSetPlacement(object_handle_3, frame, frame + 0x50u);
			}
		}
	}
	g_esp = g_esp + 0x90u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} CiviliansNodeUpdateEntryBounds_Locals;

/* A civilians lane's marker was moved (in the editor, EditorModeOn): moves the lane's box so that the
   middle of its base is at the marker. */
void CiviliansNodeUpdateEntryBounds(uint32_t node_handle, uint32_t volume_handle, uint32_t entry_index)
{
	CiviliansNodeUpdateEntryBounds_Locals *local = NULL;
	uint32_t box_max_ptr = 0, box_min_ptr = 0, box_min_ptr_2 = 0, box_min_ptr_3 = 0, centre = 0, civilians_node = 0, civilians_node_2 = 0, civilians_node_handle = 0, entry_index_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, lane_base = 0, offset = 0, offset_2 = 0, point_node = 0, point_node_handle = 0, point_position = 0, result = 0;
	double f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (CiviliansNodeUpdateEntryBounds_Locals *)XBOX_PTR(frame);
	civilians_node_handle = node_handle;
	if (civilians_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(civilians_node_handle, &civilians_node, &ignored, &ignored_2);
		civilians_node_2 = civilians_node;
	}
	else
		civilians_node_2 = GameObjectLastObject;
	point_node_handle = volume_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		point_position = point_node;
	}
	else
		point_position = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		entry_index_2 = entry_index;
		lane_base = entry_index_2 * 0x4Cu + civilians_node_2;
		box_min_ptr_2 = lane_base + 0xD8u;
		vcBoxCenter(box_min_ptr_2, frame);
		local->at_4 = MEM32(lane_base + 0xDCu);
		point_position += 0x7Cu;
		centre = frame;
		offset = frame;
		y = x87_round(FLOAT_AT(point_position + 4u) - (double)Vector3_y(centre));
		t1 = x87_round(FLOAT_AT(point_position + 8u) - (double)Vector3_z(centre));
		Vector3_x(offset) = (float)x87_round(FLOAT_AT(point_position) - (double)Vector3_x(centre));
		Vector3_y(offset) = (float)y;
		Vector3_z(offset) = (float)t1;
		box_min_ptr_3 = box_min_ptr_2;
		offset_2 = frame;
		box_min_ptr = box_min_ptr_2;
		y = x87_round((double)Vector3_y(box_min_ptr_3) + (double)Vector3_y(offset_2));
		t2 = x87_round((double)Vector3_z(box_min_ptr_3) + (double)Vector3_z(offset_2));
		Vector3_x(box_min_ptr) = (float)x87_round((double)Vector3_x(box_min_ptr_3) + (double)Vector3_x(offset_2));
		Vector3_y(box_min_ptr) = (float)y;
		Vector3_z(box_min_ptr) = (float)t2;
		result = civilians_node_2 + (entry_index_2 + 3u) * 0x4Cu;
		box_max_ptr = result;
		offset_2 = frame;
		f1 = x87_round(FLOAT_AT(box_max_ptr + 4u) + (double)Vector3_y(offset_2));
		t3 = x87_round(FLOAT_AT(box_max_ptr + 8u) + (double)Vector3_z(offset_2));
		MEMF(result) = (float)x87_round(FLOAT_AT(box_max_ptr) + (double)Vector3_x(offset_2));
		MEMF(result + 4u) = (float)f1;
		MEMF(result + 8u) = (float)t3;
	}
	g_esp = g_esp + 0xCu;
}

/* A CiviliansNode's start: sixteen empty lanes, the civilians' pool with its models, swatches and
   motions, random walking and running speeds, and the update installed. */
void CiviliansNodeInitialize(uint32_t data, uint32_t handle, uint32_t node, uint32_t entry)
{
	uint32_t civilians_node_swatch_index = 0, ecx = 0, inside_ptr = 0, lane_ptr = 0, model_data = 0, offset = 0, remaining = 0, scene_object = 0, vc_class = 0, vc_instance = 0, vc_object_cache_handle = 0;
	uint32_t entry_2 = 0;
	uint32_t t1 = 0;
	double random_unit = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	offset = 0u;
	Node_flags(node) |= 0x100u;
	Node_state(node) = 1;
	CiviliansNode_range(node) = 2.5e+02;
	CiviliansNode_object(node) = 0u;
	lane_ptr = node + 0xE0u;
	remaining = 0x10u;
	ecx = 0xFF7FFFFFu;
	do
	{
		MEM32(lane_ptr + 4u) = ecx;
		MEM32(lane_ptr + 8u) = ecx;
		MEM32(lane_ptr + 0xCu) = ecx;
		MEM32(lane_ptr - 8u) = 0x7F7FFFFFu;
		MEM32(lane_ptr - 4u) = 0x7F7FFFFFu;
		MEM32(lane_ptr) = 0x7F7FFFFFu;
		MEM32(lane_ptr + 0x14u) = offset;
		MEM32(lane_ptr + 0x18u) = offset;
		MEM32(lane_ptr + 0x1Cu) = offset;
		MEM32(lane_ptr + 0x10u) = offset;
		MEM32(lane_ptr + 0x3Cu) = offset;
		MEM32(lane_ptr + 0x20u) = 0x1Eu;
		MEM32(lane_ptr + 0x40u) = offset;
		MEM32(lane_ptr + 0x24u) = 0x3F800000u;
		MEM32(lane_ptr + 0x28u) = offset;
		MEM32(lane_ptr + 0x38u) = offset;
		civilians_node_swatch_index = 0u;
		inside_ptr = lane_ptr + 0x2Cu;
		MEM32(inside_ptr) = 0u;
		MEM32(inside_ptr + 4u) = 0u;
		t1 = remaining;
		remaining = t1 - 1u;
		MEM32(inside_ptr + 8u) = 0u;
		lane_ptr += 0x4Cu;
	} while (t1 != 1u);
	scene_object = CiviliansNode_scene_object(node);
	CiviliansNode_updated_at(node) = offset;
	CiviliansNode_next_spawn_time(node) = offset;
	CiviliansNode_shortfall(node) = offset;
	CiviliansInitUnitPool(scene_object);
	CiviliansSetFadeDistances(CiviliansNode_scene_object(node), CiviliansSceneFields_BITS(0), CiviliansSceneFields_BITS(1));
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(0), offset);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(1), 1u);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(2), 2u);
	ObjectSetIndexedRef(CiviliansNode_scene_object(node), CiviliansNodeModels(3), 3u);
	do
	{
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(civilians_node_swatch_index), offset, civilians_node_swatch_index);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(civilians_node_swatch_index), 1u, civilians_node_swatch_index);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(civilians_node_swatch_index), 2u, civilians_node_swatch_index);
		ObjectRefArraySetElement(CiviliansNode_scene_object(node), CiviliansNodeSwatches(civilians_node_swatch_index), 3u, civilians_node_swatch_index);
		civilians_node_swatch_index++;
	} while ((int32_t)civilians_node_swatch_index < 4);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(0), offset);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(1), 1u);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(2), 2u);
	CiviliansSetMotion(CiviliansNode_scene_object(node), CiviliansNodeMotions(3), 3u);
	vc_object_cache_handle = CiviliansNodeMale01Object;
	vc_instance = vcObjectCacheHandle;
	if (vc_object_cache_handle == vc_instance)
	{
		model_data = vcObjectCacheData;
		vc_instance = vcGeometryTrailSetMaterial(vc_instance, CiviliansNode_scene_object(node), MEM32(model_data + 0xBCu));
		do
		{
			random_unit = vcRandomCosmeticUnit();
			MEMF(offset + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 0.5) * 0.01f) + 1.0) * 0.033f);
			random_unit = vcRandomCosmeticUnit();
			offset += 4u;
			MEMF(offset + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)offset < 0x14);
		GameObjectEntry_update(entry_2) = SceneObjectUpdateCosmeticUnits_VA;
		return;
	}
	if (vc_object_cache_handle == offset || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		model_data = 0u;
		vc_instance = vcGeometryTrailSetMaterial(vc_instance, CiviliansNode_scene_object(node), MEM32(model_data + 0xBCu));
		do
		{
			random_unit = vcRandomCosmeticUnit();
			MEMF(offset + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 0.5) * 0.01f) + 1.0) * 0.033f);
			random_unit = vcRandomCosmeticUnit();
			offset += 4u;
			MEMF(offset + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 1.5) * 0.01f) + 4.0) * 0.033f);
		} while ((int32_t)offset < 0x14);
		GameObjectEntry_update(entry_2) = SceneObjectUpdateCosmeticUnits_VA;
		return;
	}
	vc_class = vcClassByType(((uint16_t)(CiviliansNodeMale01Object >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	vc_instance = vcClass_instances(vc_class);
	model_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vc_instance);
	vcObjectCacheData = model_data;
	vc_instance = vcGeometryTrailSetMaterial(vc_instance, CiviliansNode_scene_object(node), MEM32(model_data + 0xBCu));
	do
	{
		random_unit = vcRandomCosmeticUnit();
		MEMF(offset + CiviliansSlowSpeeds_VA) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 0.5) * 0.01f) + 1.0) * 0.033f);
		random_unit = vcRandomCosmeticUnit();
		offset += 4u;
		MEMF(offset + GameObjectType_pool_limit_VA(CiviliansNodeType_VA)) = (float)x87_round(x87_round(x87_round(x87_round(random_unit * 1.5) * 0.01f) + 4.0) * 0.033f);
	} while ((int32_t)offset < 0x14);
	GameObjectEntry_update(entry_2) = SceneObjectUpdateCosmeticUnits_VA;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	union { uint32_t u; float f; } at_30[2];
	uint32_t at_38;
	float at_3C;
	uint32_t at_40;
} CiviliansNodeDrawOutlines_Locals;

/* Draws a civilians node in the editor: what is under it, and circles of its range around the object it
   is given, or turning in yellow around a stand-in entity. */
void CiviliansNodeDrawOutlines(uint32_t own_handle, uint32_t node, uint32_t draw_data)
{
	CiviliansNodeDrawOutlines_Locals *local = NULL;
	uint32_t axis = 0, carried_object = 0, civilians_node = 0, family_count = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, own_handle_2 = 0, player_node = 0, range = 0, stand_in = 0, stand_in_family = 0, tick = 0;
	uint32_t node_2 = 0, own_handle_3 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (CiviliansNodeDrawOutlines_Locals *)XBOX_PTR(frame);
	own_handle_3 = own_handle;
	node_2 = node;
	own_handle_2 = own_handle;
	local->at_30[0].u = 0u;
	local->at_30[1].u = 0x3F800000u;
	local->at_38 = 0u;
	GameObjectSendMessageToChildren(own_handle_2, draw_data, &ignored, &ignored_2);
	civilians_node = node_2;
	object = CiviliansNode_object(civilians_node);
	if (object == 0u)
	{
		stand_in_family = GameObjectFamily_types(GameObjectFamilies(11))[1];
		family_count = GameObjectType_entries_made(stand_in_family);
		i = 0u;
		local->at_40 = family_count;
		if ((int32_t)family_count <= 0)
		{
			if ((uint32_t)Node_state(node_2) == 1u)
				CiviliansNodeOutlineTick = CiviliansNodeOutlineTick + 1u;
			g_esp = g_esp + 0x48u;
			return;
		}
		for (;;)
		{
			stand_in = MEM32((GameObjectType_size(stand_in_family) + 0x1Cu) * i + GameObjectType_entries(stand_in_family));
			if ((int32_t)(stand_in & 0x7F800000u) <= 0)
			{
				i++;
				if ((int32_t)family_count <= (int32_t)i)
					break;
				continue;
			}
			PlayerStandInEntityNodeGetObject(stand_in, &carried_object, &ignored_2);
			if ((carried_object & 0x7C0000u) != 0x40000u)
			{
				family_count = local->at_40;
				i++;
				if ((int32_t)family_count <= (int32_t)i)
					break;
				continue;
			}
			if (stand_in != GameObjectLastHandle)
			{
				GameObjectFromHandle(stand_in, &object, &ignored_2, &ignored_3);
				player_node = object;
			}
			else
				player_node = GameObjectLastObject;
			if (player_node == 0u)
				break;
			tick = CiviliansNodeOutlineTick;
			local->at_38 = 0u;
			local->at_40 = x86_srem64((uint32_t)((int32_t)tick >> 31), tick, 0xC8u);
			f0 = (double)(int32_t)local->at_40;
			local->at_40 = frame + 0x30u;
			f0 = x87_round(x87_round(f0 * 0.01f) - 1.001f);
			local->at_30[0].f = (float)x87_round(1.0 - fabs(f0));
			local->at_30[1].f = (float)f0;
			axis = local->at_40;
			t1 = x87_round((double)Vector3_z(axis) * (double)Vector3_z(axis));
			f0 = x87_round(t1 + x87_round(x87_round((double)Vector3_y(axis) * (double)Vector3_y(axis)) + x87_round((double)Vector3_x(axis) * (double)Vector3_x(axis))));
			if (!(0.0f >= f0))
			{
				f0 = x87_round(sqrt(f0));
				f1 = x87_round(1.0 / f0);
				f3 = f1;
				t2 = x87_round((double)Vector3_z(axis) * f3);
				t3 = x87_round((double)Vector3_y(axis) * f1);
				t4 = x87_round(f3 * (double)Vector3_x(axis));
				Vector3_z(axis) = (float)t2;
				Vector3_y(axis) = (float)t3;
				Vector3_x(axis) = (float)t4;
				local->at_3C = (float)f0;
			}
			else
				local->at_3C = (float)f0;
			civilians_node = node_2;
			player_node += 0x7Cu;
			NodeDrawCircle(own_handle_3, player_node, CiviliansNode_range_BITS(civilians_node), 0xFFFFFF00u, frame + 0x30u, &ignored, &ignored_2);
			range = CiviliansNode_range_BITS(civilians_node);
			local->at_30[0].u = 0x3F800000u;
			local->at_30[1].u = 0u;
			local->at_38 = 0u;
			NodeDrawCircle(own_handle_3, player_node, range, 0xFFFFFF00u, frame + 0x30u, &ignored, &ignored_2);
			break;
		}
	}
	else
	{
		EntityGetTransform(object, frame);
		NodeDrawCircle(own_handle_2, frame + 0x24u, CiviliansNode_range_BITS(civilians_node), 0xFF004080u, frame + 0x30u, &ignored, &ignored_2);
		range = CiviliansNode_range_BITS(civilians_node);
		local->at_30[1].u = 0u;
		local->at_38 = 0x3F800000u;
		NodeDrawCircle(own_handle_2, frame + 0x24u, range, 0xFF004080u, frame + 0x30u, &ignored, &ignored_2);
	}
	if ((uint32_t)Node_state(node_2) == 1u)
		CiviliansNodeOutlineTick = CiviliansNodeOutlineTick + 1u;
	g_esp = g_esp + 0x48u;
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
uint32_t CiviliansNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t civilians_node = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_3 = 0, scene_object = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		scene_object = vcObjectClone(CiviliansNodeScene);
		CiviliansNode_scene_object(object) = scene_object;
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
			vcSceneObjectChangeFlags(CiviliansNode_scene_object(object_2), 4u, 0u);
			return 1u;
		}
		civilians_node = object;
		CiviliansNodeDrawOutlines(handle, civilians_node, data);
		return 1u;
	}
	CiviliansNodeInitialize(data, handle, object, game_object_entry);
	return 1u;
}

/* Reads an object of the CiviliansNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CiviliansNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t civilians_node = 0, count_ptr = 0, direction_ptr = 0, ecx = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lane_data = 0, load_file = 0, node_handle = 0, object = 0, object_handle = 0, version_2 = 0, visible_handle = 0;
	uint32_t node_handle_2 = 0, stack = 0, civilians_node_3 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, random_unit = 0;

	version_2 = version;
	load_file = file;
	node_handle = NodeLoad(load_file, type);
	node_handle_2 = node_handle;
	if (node_handle == 0u)
		return node_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		civilians_node_3 = object;
		lane_data = object;
	}
	else
	{
		lane_data = GameObjectLastObject;
		civilians_node_3 = lane_data;
	}
	GameObjectLoad(load_file, &object_handle, &ignored_2);
	MEM32(lane_data + 0xD0u) = object_handle;
	vcFileReadU32(load_file, lane_data + 0xD4u);
	lane_data += 0xF0u;
	stack = 0x10u;
	do
	{
		if ((int32_t)version_2 < 2)
		{
			count_ptr = lane_data + 0x10u;
			MEM32(count_ptr) = 0x1Eu;
		}
		else
		{
			FileReadBox(load_file, lane_data - 0x18u);
			vcFileReadU32(load_file, lane_data);
			FileReadTriples(load_file, lane_data + 4u, 1u, &ignored_3, &ignored_2);
			count_ptr = lane_data + 0x10u;
			vcFileReadU32(load_file, count_ptr);
			if ((int32_t)version_2 >= 6)
			{
				vcFileReadU32(load_file, lane_data + 0x14u);
				vcFileReadU32(load_file, lane_data + 0x18u);
			}
			if ((int32_t)version_2 >= 7)
				vcFileReadU32(load_file, lane_data + 0x28u);
		}
		if (MEM32(count_ptr) == 0u)
			MEM32(count_ptr) = 0x1Eu;
		lane_data += 0x4Cu;
		t1 = stack;
		stack = t1 - 1u;
	} while (t1 != 1u);
	civilians_node = civilians_node_3;
	visible_handle = node_handle_2;
	GameObjectSendSetOrToggleState(visible_handle, Node_state(civilians_node));
	ecx = 0u;
	i = 0u;
	direction_ptr = civilians_node + 0xF4u;
	for (;;)
	{
		if (FLOAT_AT(direction_ptr) < 0.0001f && FLOAT_AT(direction_ptr) > -0.0001f && FLOAT_AT(direction_ptr + 4u) < 0.0001f && FLOAT_AT(direction_ptr + 4u) > -0.0001f && FLOAT_AT(direction_ptr + 8u) < 0.0001f && FLOAT_AT(direction_ptr + 8u) > -0.0001f)
		{
			f0 = x87_round(FLOAT_AT(direction_ptr - 0x10u) - FLOAT_AT(direction_ptr - 0x1Cu));
			f1 = x87_round(FLOAT_AT(direction_ptr - 8u) - FLOAT_AT(direction_ptr - 0x14u));
			MEM32(direction_ptr + 4u) = ecx;
			if (!(f1 < f0))
			{
				MEM32(direction_ptr) = ecx;
				MEM32(direction_ptr + 8u) = 0x3F800000u;
			}
			else
			{
				MEM32(direction_ptr) = 0x3F800000u;
				MEM32(direction_ptr + 8u) = ecx;
			}
			random_unit = vcRandomCosmeticUnit();
			if (random_unit < 0.5)
				MEMF(direction_ptr) = (float)-FLOAT_AT(direction_ptr);
			MEMF(direction_ptr + 4u) = (float)-FLOAT_AT(direction_ptr + 4u);
			MEMF(direction_ptr + 8u) = (float)-FLOAT_AT(direction_ptr + 8u);
		}
		CiviliansNodeCreateLanePoint(civilians_node, i, visible_handle);
		i++;
		direction_ptr += 0x4Cu;
		if ((int32_t)i >= 0x10)
			break;
		ecx = 0u;
	}
	return visible_handle;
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
	uint32_t object_2 = 0;

	object_2 = object;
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
	node = object_2;
	x86_rep_stos32(node + 0xD0u, 0u, 0x40u);
	Node_flags(node) |= 0x40000000u;
	return 1u;
}

/* Reads an object of the RawBlockNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t RawBlockNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, raw_block_node = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(node_handle_2, &raw_block_node, &ignored, &ignored_2);
	else
		raw_block_node = GameObjectLastObject;
	vcFileReadBytes(file_2, raw_block_node + 0xD0u, 0x100u);
	return node_handle_2;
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

typedef volatile struct
{
	uint8_t gap_0[64];
	uint32_t handle;
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t at_50[9];
} NodeCreateChildGameObject_Locals;

/* In the editor (EditorModeOn): makes a Node 22's "Control Point", a PointNode of kind 5 at its
   saved_position. */
void NodeCreateChildGameObject(uint32_t handle, uint32_t node)
{
	NodeCreateChildGameObject_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, node_2 = 0, object_handle = 0, object_handle_2 = 0, point_name = 0, position_ptr = 0, position_x = 0, position_y = 0, position_z = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (NodeCreateChildGameObject_Locals *)XBOX_PTR(frame);
	node_2 = node;
	if (node_2 != 0u && EditorModeOn != 0u)
	{
		x86_rep_stos32(frame, 0u, 0x20u);
		position_x = MEM32(node_2 + 0xD0u);
		position_ptr = node_2 + 0xD0u;
		local->handle = handle;
		position_y = MEM32(node_2 + 0xD4u);
		local->position_x = position_x;
		position_z = MEM32(node_2 + 0xD8u);
		local->at_50[0] = 0x3F800000u;
		local->at_50[1] = 0u;
		local->at_50[2] = 0u;
		local->at_50[3] = 0u;
		local->at_50[4] = 0x3F800000u;
		local->at_50[5] = 0u;
		local->at_50[6] = 0u;
		local->at_50[7] = 0u;
		local->at_50[8] = 0x3F800000u;
		local->position_y = position_y;
		local->position_z = position_z;
		point_name = x86_call(vcFormat_entry, 0x000DA835u, 1, ControlPointText_VA);
		x86_call(crt_strncpy, 0x000DA843u, 3, frame, point_name, 0x40u);
		GameObjectCreate(0xBu, 0xAu, frame, 0x80u, &object_handle, &ignored, &ignored_2);
		object_handle_2 = object_handle;
		PointNodeSetControlPoint(object_handle_2, 0u);
		if (object_handle_2 != 0u)
			GameObjectMoveTo(ignored_2, object_handle_2, position_ptr);
	}
	g_esp = g_esp + 0x84u;
}

/* Node 22's start (OutlineNode): copies the template and, unless the start record says none, saves its
   position and matrix, sets radius to 200 and makes its "Control Point" PointNode
   (NodeCreateChildGameObject). */
void OutlineNodeInit(uint32_t handle, uint32_t node, uint32_t data, uint32_t entry)
{
	uint32_t entry_2 = 0;
	float position_y = 0, position_z = 0, rotation = 0, rotation_1 = 0, rotation_2 = 0, rotation_3 = 0, rotation_4 = 0, rotation_5 = 0, rotation_6 = 0, rotation_7 = 0, rotation_8 = 0;

	entry_2 = entry;
	NodeInitFromStart(handle, data);
	Node_flags(node) |= 0x142u;
	Node_state(node) = 1;
	GameObjectEntry_update(entry_2) = DoNothing_VA;
	if (NodeStart_argument(data) != 0xFFFFFFFFu)
	{
		position_y = Node_position(node)[1];
		position_z = Node_position(node)[2];
		OutlineNode_saved_position(node)[0] = Node_position(node)[0];
		rotation = Node_rotation(node)[0];
		OutlineNode_saved_position(node)[1] = position_y;
		rotation_1 = Node_rotation(node)[1];
		OutlineNode_saved_position(node)[2] = position_z;
		rotation_2 = Node_rotation(node)[2];
		OutlineNode_saved_rotation(node)[0] = rotation;
		rotation_3 = Node_rotation(node)[3];
		OutlineNode_saved_rotation(node)[1] = rotation_1;
		rotation_4 = Node_rotation(node)[4];
		OutlineNode_saved_rotation(node)[2] = rotation_2;
		rotation_5 = Node_rotation(node)[5];
		OutlineNode_saved_rotation(node)[3] = rotation_3;
		rotation_6 = Node_rotation(node)[6];
		OutlineNode_saved_rotation(node)[4] = rotation_4;
		rotation_7 = Node_rotation(node)[7];
		OutlineNode_saved_rotation(node)[5] = rotation_5;
		rotation_8 = Node_rotation(node)[8];
		OutlineNode_radius(node) = 0xC8;
		OutlineNode_flag(node) = 0;
		OutlineNode_saved_rotation(node)[6] = rotation_6;
		OutlineNode_saved_rotation(node)[7] = rotation_7;
		OutlineNode_saved_rotation(node)[8] = rotation_8;
		NodeCreateChildGameObject(handle, node);
	}
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
} OutlineNodeDraw_Locals;

/* Node 22's draw: passes the message on to its children and draws two blue circles of radius radius at
   saved_position. */
void OutlineNodeDraw(uint32_t handle, uint32_t data, uint32_t node)
{
	OutlineNodeDraw_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, save_position = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (OutlineNodeDraw_Locals *)XBOX_PTR(frame);
	local->at_0[0] = 0u;
	local->at_0[1] = 0x3F800000u;
	local->at_0[2] = 0u;
	local->at_C[0] = 0x3F800000u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	save_position = node + 0xD0u;
	NodeDrawCircle(handle, save_position, float_to_bits((float)(double)(int32_t)OutlineNode_radius(node)), 0xFF0000FFu, frame, &ignored, &ignored_2);
	NodeDrawCircle(handle, save_position, float_to_bits((float)(double)(int32_t)OutlineNode_radius(node)), 0xFF0000FFu, frame + 0xCu, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* Node 22's answer to being moved: copies its position and matrix into saved_position and
   saved_rotation. */
void OutlineNodeSaveTransform(uint32_t node)
{
	float position_y = 0, position_z = 0, rotation = 0, rotation_1 = 0, rotation_2 = 0, rotation_3 = 0, rotation_4 = 0, rotation_5 = 0, rotation_6 = 0, rotation_7 = 0, rotation_8 = 0;

	position_y = Node_position(node)[1];
	OutlineNode_saved_position(node)[0] = Node_position(node)[0];
	position_z = Node_position(node)[2];
	OutlineNode_saved_position(node)[1] = position_y;
	rotation = Node_rotation(node)[0];
	OutlineNode_saved_position(node)[2] = position_z;
	rotation_1 = Node_rotation(node)[1];
	OutlineNode_saved_rotation(node)[0] = rotation;
	rotation_2 = Node_rotation(node)[2];
	OutlineNode_saved_rotation(node)[1] = rotation_1;
	rotation_3 = Node_rotation(node)[3];
	OutlineNode_saved_rotation(node)[2] = rotation_2;
	rotation_4 = Node_rotation(node)[4];
	OutlineNode_saved_rotation(node)[3] = rotation_3;
	rotation_5 = Node_rotation(node)[5];
	OutlineNode_saved_rotation(node)[4] = rotation_4;
	rotation_6 = Node_rotation(node)[6];
	OutlineNode_saved_rotation(node)[5] = rotation_5;
	rotation_7 = Node_rotation(node)[7];
	OutlineNode_saved_rotation(node)[6] = rotation_6;
	rotation_8 = Node_rotation(node)[8];
	OutlineNode_saved_rotation(node)[7] = rotation_7;
	OutlineNode_saved_rotation(node)[8] = rotation_8;
}

/* Node 22's state machine: start (OutlineNodeInit), draw (OutlineNodeDraw), moved
   (OutlineNodeSaveTransform), on or off (NodeSetOrToggleState) and destroy (NodeDestroySubtree). */
uint32_t NodeHandleMessage(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
	OutlineNodeInit(handle, object, data, game_object_entry);
	return 1u;
}

/* Node 22's load: the node (NodeLoad), then saved_position, flag, radius and saved_rotation, and its
   "Control Point" made again. */
uint32_t NodeRead(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		node_2 = object;
	}
	else
		node_2 = GameObjectLastObject;
	FileReadTriples(file_2, node_2 + 0xD0u, 1u, &ignored_3, &ignored_2);
	vcFileReadU32(file_2, node_2 + 0x100u);
	vcFileReadU32(file_2, node_2 + 0x104u);
	FileReadMatrix(file_2, node_2 + 0xDCu);
	GameObjectDestroyChildren(node_handle_2);
	NodeCreateChildGameObject(node_handle_2, node_2);
	return node_handle_2;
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
uint32_t CollisionVolumeNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t collision_volume_node = 0, collision_volume_node_2 = 0, game_object_message = 0, handle = 0, ignored = 0, ignored_2 = 0, message_2 = 0, volume = 0;

	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	message_2 = GameObjectMessage_id(game_object_message);
	if (message_2 == 0xFFFFu)
	{
		if (MEM32(data + 0x7Cu) != 0u)
		{
			CollisionVolumeNode_volume(object) = 0u;
			return 1u;
		}
		volume = vcObjectCreate(0x1Au);
		collision_volume_node_2 = object;
		CollisionVolumeNode_volume(collision_volume_node_2) = volume;
		vcSceneObjectChangeFlags(volume, 0x10u, 0u);
		return 1u;
	}
	if (message_2 == 0xFFF9u)
	{
		GameObjectSceneObjectSetBoundsAndUser(data, object, handle);
		return 1u;
	}
	if (message_2 == 0xFFFEu)
	{
		vcObjectRelease(CollisionVolumeNode_volume(object));
		return 1u;
	}
	if (message_2 == 0x2AF8u)
	{
		CollisionVolumeNodeDraw(object);
		return 1u;
	}
	if (message_2 != 0x2AF9u)
	{
		if (message_2 != 0xFFFAu)
			return 0u;
		NodeDestroySubtree(handle, &ignored_2, &ignored);
		return 1u;
	}
	collision_volume_node = object;
	SceneObjectSetTransform(CollisionVolumeNode_volume(collision_volume_node), collision_volume_node + 0x88u, collision_volume_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the CollisionVolumeNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t CollisionVolumeNode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t collision_flags = 0, file_2 = 0, flags_ptr = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, version_2 = 0, volume = 0, volume_node = 0;
	uint32_t version_3 = 0;
	uint32_t t1 = 0;

	version_3 = version;
	file_2 = file;
	version_2 = version;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		volume_node = object;
	}
	else
		volume_node = GameObjectLastObject;
	volume = vcObjectLoad(file_2);
	CollisionVolumeNode_volume(volume_node) = volume;
	if (volume != 0u)
	{
		vcSceneObjectChangeFlags(volume, 0u, 0x10u);
		if ((int32_t)version_2 < 1)
		{
			CollisionVolumeNode_collision_flags(volume_node) = 8u;
			vcSceneObjectSetUser(CollisionVolumeNode_volume(volume_node), node_handle_2);
			vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(volume_node), CollisionVolumeNode_collision_flags(volume_node));
			return node_handle_2;
		}
		flags_ptr = volume_node + 0xD4u;
		vcFileReadU32(file_2, flags_ptr);
		if (MEM32(flags_ptr) == 0u)
			MEM32(flags_ptr) = 8u;
		if ((int32_t)version_3 < 3)
		{
			collision_flags = MEM32(flags_ptr);
			if (((collision_flags >> 8) & 8u) != 0u)
				MEM32(flags_ptr) = collision_flags | 0x400u;
			t1 = MEM32(flags_ptr) & 0x7FFu;
			MEM32(flags_ptr) = t1;
			if (t1 == 0u)
				MEM32(flags_ptr) = 0x400u;
		}
	}
	vcSceneObjectSetUser(CollisionVolumeNode_volume(volume_node), node_handle_2);
	vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(volume_node), CollisionVolumeNode_collision_flags(volume_node));
	return node_handle_2;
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

typedef volatile struct
{
	uint8_t gap_0[64];
	uint32_t handle;    /* the handle of a BoxVolumeNode */
	float at_44[3];
	uint32_t at_50[9];
} BoxVolumeNodeStart_Locals;

/* A BoxVolumeNode's start: a box 50 on a side centred on it, and the PointNodes at two of its corners,
   "Point1 - Width" and "Point2 - Breadth". */
void BoxVolumeNodeStart(uint32_t data, uint32_t handle, uint32_t node)
{
	BoxVolumeNodeStart_Locals *local = NULL;
	uint32_t flags = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, point_name = 0;
	float max_x = 0, max_y = 0, max_z = 0, min_x = 0, min_y = 0, min_z = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (BoxVolumeNodeStart_Locals *)XBOX_PTR(frame);
	NodeInitFromStart(handle, data);
	BoxVolumeNode_width(node) = 0x32;
	BoxVolumeNode_breadth(node) = 0x32;
	BoxVolumeNode_height(node) = 0x32;
	BoxVolumeNode_corner_min(node)[0] = -25.0;
	BoxVolumeNode_corner_min(node)[1] = -25.0;
	BoxVolumeNode_corner_min(node)[2] = -25.0;
	BoxVolumeNode_corner_max(node)[0] = 25.0;
	BoxVolumeNode_corner_max(node)[1] = 25.0;
	BoxVolumeNode_corner_max(node)[2] = 25.0;
	MEM32(node + 0x108u) = 0u;
	MEM32(node + 0xE8u) = 0x12Cu;
	MEM32(node + 0x104u) = 0u;
	flags = Node_flags(node) | 0x1004002u;
	x86_rep_stos32(frame, 0u, 0x20u);
	min_x = BoxVolumeNode_corner_min(node)[0];
	Node_flags(node) = flags;
	min_y = BoxVolumeNode_corner_min(node)[1];
	local->at_50[1] = 0u;
	local->at_50[2] = 0u;
	local->at_50[3] = 0u;
	local->at_50[5] = 0u;
	local->at_50[6] = 0u;
	local->at_50[7] = 0u;
	min_z = BoxVolumeNode_corner_min(node)[2];
	local->handle = handle;
	local->at_50[0] = 0x3F800000u;
	local->at_50[4] = 0x3F800000u;
	local->at_50[8] = 0x3F800000u;
	local->at_44[0] = min_x;
	local->at_44[1] = min_y;
	local->at_44[2] = min_z;
	point_name = x86_call(vcFormat_entry, 0x000DB0DCu, 1, Point1WidthText_VA);
	x86_call(crt_strncpy, 0x000DB0EAu, 3, frame, point_name, 0x40u);
	GameObjectCreate(0xBu, 0xAu, frame, 0x80u, &object_handle, &ignored_2, &ignored);
	object_handle_2 = object_handle;
	PointNodeSetBoxCorner(object_handle_2, 0u);
	max_x = BoxVolumeNode_corner_max(node)[0];
	max_y = BoxVolumeNode_corner_max(node)[1];
	max_z = BoxVolumeNode_corner_max(node)[2];
	BoxVolumeNode_min_point(node) = object_handle_2;
	local->at_44[0] = max_x;
	local->at_44[1] = max_y;
	local->at_44[2] = max_z;
	point_name = x86_call(vcFormat_entry, 0x000DB13Au, 1, Point2BreadthText_VA);
	x86_call(crt_strncpy, 0x000DB148u, 3, frame, point_name, 0x40u);
	GameObjectCreate(0xBu, 0xAu, frame, 0x80u, &object_handle, &ignored_2, &ignored);
	object_handle_2 = object_handle;
	PointNodeSetBoxCorner(object_handle_2, 1u);
	BoxVolumeNode_max_point(node) = object_handle_2;
	g_esp = g_esp + 0x84u;
}

/* Makes a box volume's bounds, centred on the node, from its width, breadth and height. */
void BoxVolumeNodeSetBounds(uint32_t bounds)
{
	uint32_t box_bounds = 0, half_x = 0, half_y = 0, half_z = 0, size_x = 0, size_z = 0;

	box_bounds = bounds;
	if (box_bounds != 0u)
	{
		size_x = BoxBounds_width(box_bounds);
		half_x = size_x - ((int32_t)size_x >> 31);
		size_z = BoxBounds_breadth(box_bounds);
		half_z = size_z - ((int32_t)size_z >> 31);
		half_y = BoxBounds_height(box_bounds);
		half_x = (int32_t)half_x >> 1;
		half_y = (int32_t)(half_y - ((int32_t)half_y >> 31)) >> 1;
		half_z = (int32_t)half_z >> 1;
		BoxBounds_min(box_bounds)[0] = (float)(double)(int32_t)(0u - half_x);
		BoxBounds_min(box_bounds)[1] = (float)(double)(int32_t)(0u - half_y);
		BoxBounds_min(box_bounds)[2] = (float)(double)(int32_t)(0u - half_z);
		BoxBounds_max(box_bounds)[0] = (float)(double)(int32_t)half_x;
		BoxBounds_max(box_bounds)[1] = (float)(double)(int32_t)half_y;
		BoxBounds_max(box_bounds)[2] = (float)(double)(int32_t)half_z;
	}
}

/* Moves the box's two corner points to its corners and draws them and the box, as red lines
   (IndexedLineListDrawTransformed). */
void BoxVolumeNodeDraw(uint32_t node, uint32_t data, uint32_t node_handle)
{
	uint32_t box_volume_node = 0, corner = 0, corner_max = 0, corner_min = 0, corner_min_2 = 0, drawn_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, position_2 = 0;
	uint32_t corner_min_3 = 0, node_handle_2 = 0;
	double y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	node_handle_2 = node_handle;
	box_volume_node = node;
	drawn_handle = MEM32(box_volume_node + 0x108u);
	if (drawn_handle != 0u)
		GameObjectSendMessageToChildren(drawn_handle, data, &ignored, &ignored_2);
	position = box_volume_node + 0x7Cu;
	position_2 = position;
	corner_max = box_volume_node + 0xDCu;
	corner = frame;
	y = x87_round((double)Vector3_y(position_2) + (double)Vector3_y(corner_max));
	t1 = x87_round((double)Vector3_z(position_2) + (double)Vector3_z(corner_max));
	Vector3_x(corner) = (float)x87_round((double)Vector3_x(position_2) + (double)Vector3_x(corner_max));
	Vector3_y(corner) = (float)y;
	Vector3_z(corner) = (float)t1;
	GameObjectMoveTo(0u, BoxVolumeNode_max_point(box_volume_node), frame);
	NodeSendMoved(BoxVolumeNode_max_point(box_volume_node));
	corner_min = box_volume_node + 0xD0u;
	corner_min_3 = corner_min;
	position_2 = position;
	corner_min_2 = corner_min;
	corner = frame;
	y = x87_round((double)Vector3_y(position_2) + (double)Vector3_y(corner_min_2));
	t2 = x87_round((double)Vector3_z(position_2) + (double)Vector3_z(corner_min_2));
	Vector3_x(corner) = (float)x87_round((double)Vector3_x(position_2) + (double)Vector3_x(corner_min_2));
	Vector3_y(corner) = (float)y;
	Vector3_z(corner) = (float)t2;
	GameObjectMoveTo(ignored_3, BoxVolumeNode_min_point(box_volume_node), frame);
	NodeSendMoved(BoxVolumeNode_min_point(box_volume_node));
	GameObjectSendMessageToChildren(node_handle_2, data, &ignored, &ignored_2);
	GameObjectSendMessageToChildren(BoxVolumeNode_max_point(box_volume_node), data, &ignored, &ignored_2);
	GameObjectSendMessageToChildren(BoxVolumeNode_min_point(box_volume_node), data, &ignored, &ignored_2);
	IndexedLineListDrawTransformed(corner_min_3, 0xFFFF0000u, box_volume_node + 0x88u, position, &ignored, &ignored_2);
	g_esp = g_esp + 0xCu;
}

/* The BoxVolumeNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t BoxVolumeNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t box_volume_node = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		BoxVolumeNodeStart(data, handle, object);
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
		box_volume_node = object_2;
		BoxVolumeNode_max_point(box_volume_node) = 0u;
		BoxVolumeNode_min_point(box_volume_node) = 0u;
		return 1u;
	}
	box_volume_node = object;
	BoxVolumeNodeDraw(box_volume_node, data, handle);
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
	uint32_t box_volume_node = 0, box_volume_node_2 = 0, box_volume_node_handle = 0, corner_2 = 0, ignored = 0, ignored_2 = 0, point = 0, point_node_handle = 0, size_y = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	box_volume_node_handle = box_handle;
	if (box_volume_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(box_volume_node_handle, &box_volume_node, &ignored, &ignored_2);
		box_volume_node_2 = box_volume_node;
	}
	else
		box_volume_node_2 = GameObjectLastObject;
	point_node_handle = point_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point, &ignored, &ignored_2);
	else
		point = GameObjectLastObject;
	if (point == 0u || box_volume_node_2 == 0u)
		return;
	t1 = MEM32(box_volume_node_2 + 0x104u);
	corner_2 = corner;
	if (t1 == 0u)
	{
		point += 0x7Cu;
		if (corner_2 == 0u)
		{
			VectorAdd(point, box_volume_node_2 + 0xD0u, box_volume_node_2 + 0x7Cu);
			return;
		}
		VectorAdd(point, box_volume_node_2 + 0xDCu, box_volume_node_2 + 0x7Cu);
		return;
	}
	if (corner_2 != 0u)
		BoxVolumeNode_corner_max(box_volume_node_2)[2] = (float)x87_round((double)Node_position(point)[2] - (double)Node_position(box_volume_node_2)[2]);
	else
		BoxVolumeNode_corner_min(box_volume_node_2)[0] = (float)x87_round((double)Node_position(point)[0] - (double)Node_position(box_volume_node_2)[0]);
	f0 = x87_round((double)BoxVolumeNode_corner_max(box_volume_node_2)[1] - (double)BoxVolumeNode_corner_min(box_volume_node_2)[1]);
	BoxVolumeNode_width(box_volume_node_2) = x87_ftol(x87_round((double)BoxVolumeNode_corner_max(box_volume_node_2)[0] - (double)BoxVolumeNode_corner_min(box_volume_node_2)[0]));
	size_y = x87_ftol(f0);
	f0 = x87_round((double)BoxVolumeNode_corner_max(box_volume_node_2)[2] - (double)BoxVolumeNode_corner_min(box_volume_node_2)[2]);
	BoxVolumeNode_height(box_volume_node_2) = size_y;
	BoxVolumeNode_breadth(box_volume_node_2) = x87_ftol(f0);
	BoxVolumeNodeSetBounds(box_volume_node_2 + 0xD0u);
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} SoundNode_Load_Locals;

/* Reads an object of the SoundNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SoundNode_Load(uint32_t file, uint32_t type)
{
	SoundNode_Load_Locals *local = NULL;
	uint32_t file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, object_handle = 0, sound_node = 0, sound_ptr = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (SoundNode_Load_Locals *)XBOX_PTR(frame);
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
	{
		g_esp = g_esp + 8u;
		return node_handle;
	}
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		sound_node = object;
	}
	else
		sound_node = GameObjectLastObject;
	sound_ptr = sound_node + 0xD4u;
	vcFileReadU32(file_2, sound_ptr);
	vcFileReadU32(file_2, sound_node + 0xD8u);
	vcFileReadU32(file_2, frame + 4u);
	vcFileReadU32(file_2, frame);
	object_handle = vcObjectLoad(file_2);
	MEM32(sound_node + 0xD0u) = object_handle;
	SoundObjectSetRange(object_handle, local->at_4, local->at_0);
	if (MEM32(sound_ptr) != 0u)
		GameObjectSendSetOrToggleState(node_handle_2, MEM32(sound_node + 0xC8u));
	g_esp = g_esp + 8u;
	return node_handle_2;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8[3];
	uint32_t at_14[6];
} SoundNodeDrawRangeOutline_Locals;

/* Draws a sound node in the editor: what is under it, a small red box and, for a positional sound,
   circles of its ranges. */
void SoundNodeDrawRangeOutline(uint32_t node, uint32_t data, uint32_t node_handle)
{
	SoundNodeDrawRangeOutline_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, node_handle_2 = 0, position = 0, radius = 0, sound = 0, vc_sound = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (SoundNodeDrawRangeOutline_Locals *)XBOX_PTR(frame);
	node_handle_2 = node_handle;
	GameObjectSendMessageToChildren(node_handle_2, data, &ignored, &ignored_2);
	position = node + 0x7Cu;
	local->at_14[0] = 0xC0400000u;
	local->at_14[1] = 0xC0400000u;
	local->at_14[2] = 0xC0400000u;
	local->at_14[3] = 0x40400000u;
	local->at_14[4] = 0x40400000u;
	local->at_14[5] = 0x40400000u;
	IndexedLineListDrawTransformed(frame + 0x14u, 0xFFFF0000u, node + 0x88u, position, &ignored, &ignored_2);
	sound = SoundNode_sound(node);
	if (sound == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return;
	}
	if (sound != vcObjectCacheHandle)
	{
		if ((sound & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vcObjectCacheHandle = sound;
			vc_sound = MEM32((sound & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sound >> 16)));
			vcObjectCacheData = vc_sound;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
	{
		g_esp = g_esp + 0x2Cu;
		return;
	}
	SoundObjectGetRange(SoundNode_sound(node), frame, frame + 4u);
	if (x87_float(local->at_0) > 0.0f)
	{
		radius = local->at_0;
		local->at_8[0] = 0u;
		local->at_8[1] = 0x3F800000u;
		local->at_8[2] = 0u;
		NodeDrawCircle(node_handle_2, position, radius, 0xFFFF0000u, frame + 8u, &ignored, &ignored_2);
		radius = local->at_0;
		local->at_8[0] = 0u;
		local->at_8[1] = 0u;
		local->at_8[2] = 0x3F800000u;
		NodeDrawCircle(node_handle_2, position, radius, 0xFFFF0000u, frame + 8u, &ignored, &ignored_2);
	}
	radius = local->at_4;
	local->at_8[0] = 0u;
	local->at_8[1] = 0x3F800000u;
	local->at_8[2] = 0u;
	NodeDrawCircle(node_handle_2, position, radius, 0xFF0000FFu, frame + 8u, &ignored, &ignored_2);
	radius = local->at_4;
	local->at_8[0] = 0u;
	local->at_8[1] = 0u;
	local->at_8[2] = 0x3F800000u;
	NodeDrawCircle(node_handle_2, position, radius, 0xFF0000FFu, frame + 8u, &ignored, &ignored_2);
	g_esp = g_esp + 0x2Cu;
}

/* A sound node told to be on or off: plays its sound, at its place when it is a positional one, or stops
   it. */
void SoundNodeApplyState(uint32_t data, uint32_t handle, uint32_t edx, uint32_t node)
{
	uint32_t ignored = 0, ignored_2 = 0, playing = 0, sound_2 = 0, state_left = 0, vc_sound = 0;
	uint8_t t2 = 0;
	uint32_t t1 = 0;

	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &edx);
	sound_2 = SoundNode_sound(node);
	if (sound_2 == 0u)
		return;
	if (sound_2 != vcObjectCacheHandle)
	{
		if ((sound_2 & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			edx = vcClass_instances(vcClassByType(sound_2 >> 16));
			vc_sound = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = vc_sound;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	t1 = Node_state(node);
	state_left = t1 - 1u;
	if (t1 == 1u)
	{
		t2 = ((uint8_t)vcSound_flags(vc_sound)) & 1u;
		playing = SoundNode_playing(node);
		if (t2 == 0u)
		{
			if (playing != 0u)
			{
				SoundSlotPlayVoice(SoundNode_sound(node));
				return;
			}
			SoundSlotPlayBuffer(SoundNode_sound(node));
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
	if (state_left != 1u)
		return;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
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
	uint32_t data_3 = 0, frames_left = 0, game_object_message = 0, handle = 0, id = 0, sound = 0, sound_node = 0, sound_node_2 = 0, sound_node_3 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		data_3 = data;
		NodeInitFromStart(handle, data_3);
		frames_left = MEM32(data_3 + 0x74u);
		sound_node_2 = object_2;
		if ((int32_t)frames_left > 0)
		{
			sound = vcObjectAddRef(frames_left);
			SoundNode_sound(sound_node_2) = sound;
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
	sound_node_3 = object;
	SoundNodeDrawRangeOutline(sound_node_3, data, handle);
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
void EffectNodeInitialize(uint32_t handle, uint32_t node, uint32_t data)
{
	uint32_t argument = 0, edx = 0, effect_handle = 0, flags = 0;

	edx = NodeInitFromStart(handle, data);
	argument = NodeStart_argument(data);
	if ((int32_t)argument > 0)
	{
		effect_handle = vcObjectAddRef(argument);
		EffectNode_effect_handle(node) = effect_handle;
		vcParticleSystemRestart(edx, effect_handle);
		vcSceneObjectChangeFlags(EffectNode_effect_handle(node), 0u, 4u);
	}
	flags = Node_flags(node) | 0x142u;
	Node_state(node) = 1;
	Node_flags(node) = flags;
}

/* An effect node told to be on or off: runs or pauses its particle system and sets what it emits by
   that. */
void EffectNodeApplyState(uint32_t node, uint32_t handle, uint32_t data)
{
	uint32_t effect_handle = 0, effect_handle_3 = 0, effect_node_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particle_capacity = 0, state_left = 0, vc_particle_system = 0, vc_particle_system_2 = 0;
	uint32_t t1 = 0;

	effect_handle = EffectNode_effect_handle(node);
	if (effect_handle != vcObjectCacheHandle)
	{
		if (effect_handle == 0u || (effect_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system_2 = 0u;
		else
		{
			vcObjectCacheHandle = effect_handle;
			vc_particle_system = MEM32((effect_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(effect_handle >> 16)));
			vcObjectCacheData = vc_particle_system;
			vc_particle_system_2 = vc_particle_system;
		}
	}
	else
		vc_particle_system_2 = vcObjectCacheData;
	effect_node_handle = handle;
	NodeSetOrToggleState(effect_node_handle, data, &ignored, &ignored_2, &ignored_3);
	t1 = Node_state(node);
	state_left = t1 - 1u;
	if (t1 == 1u)
	{
		effect_handle_3 = EffectNode_effect_handle(node);
		vcParticleSystemSetCount(effect_handle_3, effect_handle_3, vcParticleSystem_particle_capacity(vc_particle_system_2));
		vcParticleSystemSetPaused(EffectNode_effect_handle(node), 0u);
		return;
	}
	if (state_left != 1u)
		return;
	vcParticleSystemSetPaused(EffectNode_effect_handle(node), 1u);
	particle_capacity = vcParticleSystem_particle_capacity(vc_particle_system_2);
	vcParticleSystemSetCount(particle_capacity, EffectNode_effect_handle(node), particle_capacity);
}

/* The EffectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EffectNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t effect_node = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, source_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		EffectNodeInitialize(handle, object, data);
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
					MEM32(data) = EffectNode_effect_handle(object);
					return 1u;
				}
				if (id != 0x2AFCu)
				{
					if (id == 0xF006u)
					{
						MEM32(data) = EffectNode_effect_handle(object);
						return 1u;
					}
					if (id != 0xFFFAu)
						return 0u;
					NodeDestroySubtree(handle, &ignored, &ignored_2);
					vcObjectRelease(EffectNode_effect_handle(object_2));
					return 1u;
				}
				source_handle = handle;
				GameObjectCloneSceneObject(object_2, data, source_handle);
				return 1u;
			}
			EffectNodeApplyState(object_2, handle, data);
			return 1u;
		}
		effect_node = object;
		SceneObjectSetTransform(EffectNode_effect_handle(effect_node), effect_node + 0x88u, effect_node + 0x7Cu);
		return 1u;
	}
	EffectNodeDraw(object_2, data, handle);
	return 1u;
}

/* Reads an object of the EffectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t EffectNode_Load(uint32_t file, uint32_t type)
{
	uint32_t effect = 0, effect_data = 0, effect_node = 0, file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, particle_count = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		effect_node = object;
	}
	else
		effect_node = GameObjectLastObject;
	effect = vcObjectLoad(file_2);
	EffectNode_effect_handle(effect_node) = effect;
	if (effect != 0u)
	{
		vcObjectCacheResolve(&effect, &ignored_2);
		effect_data = effect;
		if (effect_data != 0u)
		{
			vcSceneObjectChangeFlags(EffectNode_effect_handle(effect_node), 0u, 4u);
			vcParticleSystemStartEmitting(EffectNode_effect_handle(effect_node));
			particle_count = MEM32(effect_data + 0x178u);
			vcParticleSystemSetCount(particle_count, EffectNode_effect_handle(effect_node), particle_count);
		}
	}
	return node_handle_2;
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
uint32_t PointNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, point_node = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		point_node = object;
	}
	else
		point_node = GameObjectLastObject;
	vcFileReadU32(file_2, point_node + 0xD0u);
	vcFileReadU32(file_2, point_node + 0xD4u);
	vcFileReadU32(file_2, point_node + 0xD8u);
	return node_handle_2;
}

/* Makes a PointNode one of a spawn group's points: kind 3, index which point. */
void PointNodeSetSpawnGroupPoint(uint32_t object_handle, uint32_t point_index)
{
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = point_index;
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
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = node_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = owner;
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
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = node_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = owner;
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
	uint32_t flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, point_node = 0, sender = 0, sender_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
	point_node = object_2;
	flags = Node_flags(point_node) | 0x20020000u;
	PointNode_kind(point_node) = -1;
	Node_flags(point_node) = flags;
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
void SceneObjectNodeDrawBounds(uint32_t handle, uint32_t node, uint32_t data)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, scene_object_node = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	scene_object_node = node;
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	vcSceneObjectGetBounds(SceneObjectNode_scene_object(scene_object_node), frame);
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, scene_object_node + 0x88u, scene_object_node + 0x7Cu, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* The SceneObjectNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SceneObjectNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, frames_left = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scene_object = 0, scene_object_node = 0, scene_object_node_3 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		data_2 = data;
		NodeInitFromStart(handle, data_2);
		frames_left = MEM32(data_2 + 0x74u);
		scene_object_node_3 = object_2;
		if ((int32_t)frames_left > 0)
		{
			scene_object = vcObjectAddRef(frames_left);
			SceneObjectNode_scene_object(scene_object_node_3) = scene_object;
		}
		Node_flags(scene_object_node_3) |= 0x20000142u;
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2AF8u)
	{
		SceneObjectNodeDrawBounds(handle, object, data);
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
		vcObjectRelease(SceneObjectNode_scene_object(object_2));
		return 1u;
	}
	scene_object_node = object;
	SceneObjectSetTransform(SceneObjectNode_scene_object(scene_object_node), scene_object_node + 0x88u, scene_object_node + 0x7Cu);
	return 1u;
}

/* Reads an object of the SceneObjectNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t SceneObjectNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0, scene_node = 0, scene_object = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		scene_node = object;
	}
	else
		scene_node = GameObjectLastObject;
	scene_object = vcObjectLoad(file_2);
	SceneObjectNode_scene_object(scene_node) = scene_object;
	Node_flags(scene_node) |= 0x20000000u;
	return node_handle_2;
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
	uint32_t object = 0;

	NodeInitFromStart(handle, data);
	AnimationNode_object(node) = 0u;
	if (MEM8(NodeStart_name_VA(data)) != 0u)
	{
		object = vcObjectGet(9u, data);
		AnimationNode_object(node) = object;
		if (object != 0u)
			Node_state(node) = 2;
		return;
	}
	Node_state(node) = 2;
}

typedef volatile struct
{
	uint32_t at_0;
} AnimationNodeSetState_Locals;

/* Turns an AnimationNode on or off: under a MSO stand-in it has that play or stop its motion; under a
   stand-in node with an Entity it sends the entity the motion, or none (message 0xF00B). */
void AnimationNodeSetState(uint32_t data, uint32_t node_handle, uint32_t node, uint32_t handle)
{
	AnimationNodeSetState_Locals *local = NULL;
	uint32_t attached_handle = 0, carried_object = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0, parent_type = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (AnimationNodeSetState_Locals *)XBOX_PTR(frame);
	local->at_0 = node_handle;
	NodeSetOrToggleState(handle, data, &ignored, &ignored_2, &ignored_3);
	parent = Node_parent(node);
	parent_type = ((int32_t)parent >> 11) & 0x7Fu;
	if (parent_type != 3u)
	{
		if (parent_type == 1u)
		{
			PlayerStandInEntityNodeGetObject(parent, &carried_object, &ignored_2);
			if ((carried_object & 0x7C0000u) != 0x80000u)
			{
				g_esp = g_esp + 4u;
				return;
			}
			if ((uint32_t)Node_state(node) != 2u)
				local->at_0 = AnimationNode_object(node);
			else
				local->at_0 = 0u;
			GameObjectSendMessage(0xF00Bu, handle, carried_object, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
		}
		g_esp = g_esp + 4u;
		return;
	}
	if (parent != GameObjectLastHandle)
		GameObjectFromHandle(parent, &ignored, &ignored_2, &ignored_3);
	if ((uint32_t)Node_state(node) != 2u)
	{
		PlayerStandInMSONodePlayAnimation(Node_parent(node), handle);
		g_esp = g_esp + 4u;
		return;
	}
	GameObjectGetAttachedObject(Node_parent(node), &attached_handle, &ignored_2);
	if (attached_handle != handle)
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
	uint32_t object_3 = 0;

	object_3 = object;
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
			vcObjectRelease(AnimationNode_object(object_3));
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
void HelperNodeDraw(uint32_t handle, uint32_t node, uint32_t data)
{
	uint32_t entry = 0, frame = 0, helper_node = 0, ignored = 0, ignored_2 = 0, object = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	helper_node = node;
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	entry = HelperNode_entry(helper_node);
	if (entry != 0xFFFFFFFFu)
	{
		object = HelperNode_object(helper_node);
		if (object != 0u)
		{
			ObjectGetAttachPointBox(object, entry, frame);
			IndexedLineListDrawTransformed(frame, 0xFF00B400u, helper_node + 0x88u, helper_node + 0x7Cu, &ignored, &ignored_2);
		}
	}
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t at_0[3];
} HelperNodeFollowPart_Locals;

/* A HelperNode was moved: takes the place of the model part it stands for and puts its children on it. */
void HelperNodeFollowPart(uint32_t node)
{
	HelperNodeFollowPart_Locals *local = NULL;
	uint32_t child = 0, entry = 0, frame = 0, helper_node = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, object = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (HelperNodeFollowPart_Locals *)XBOX_PTR(frame);
	helper_node = node;
	entry = HelperNode_entry(helper_node);
	if (entry != 0xFFFFFFFFu)
	{
		object = HelperNode_object(helper_node);
		if (object != 0u)
		{
			SceneObjectGetAttachedTransform(object, entry, helper_node + 0x88u, helper_node + 0x7Cu, &ignored, &ignored_2);
			child = Node_first_child(helper_node);
			if (child == 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			do
			{
				t1 = GameObjectLastHandle;
				local->at_0[0] = 0u;
				local->at_0[1] = 0u;
				local->at_0[2] = 0u;
				if (child != t1)
				{
					GameObjectFromHandle(child, &object, &ignored_2, &ignored_3);
					model = object;
				}
				else
					model = GameObjectLastObject;
				GameObjectSetPlacement(child, frame, frame);
				child = MEM32(model + 0xC0u);
			} while (child != 0u);
		}
	}
	g_esp = g_esp + 0xCu;
}

/* The HelperNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HelperNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t flags = 0, game_object_message = 0, handle = 0, helper_node = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t object_3 = 0;

	object_3 = object;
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
			HelperNodeDraw(handle, object, data);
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
		vcObjectRelease(HelperNode_object(object_3));
		return 1u;
	}
	NodeInitFromStart(handle, data);
	helper_node = object_3;
	flags = Node_flags(helper_node) | 0x80100u;
	HelperNode_object(helper_node) = 0u;
	HelperNode_entry(helper_node) = -1;
	Node_flags(helper_node) = flags;
	return 1u;
}

/* Reads an object of the HelperNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t HelperNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, helper_node = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		helper_node = object;
	}
	else
		helper_node = GameObjectLastObject;
	vcFileReadU32(file_2, helper_node + 0xD4u);
	object = vcObjectLoad(file_2);
	HelperNode_object(helper_node) = object;
	return node_handle_2;
}

/* The body of HelperNode_Load entered four bytes in (after its first argument load): loads the node with
   NodeLoad, reads the +0xD4 word and the vcObject at +0xD0. */
uint32_t HelperNode_LoadTail(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, helper_node = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_2, &object, &ignored, &ignored_2);
		helper_node = object;
	}
	else
		helper_node = GameObjectLastObject;
	vcFileReadU32(file_2, helper_node + 0xD4u);
	object = vcObjectLoad(file_2);
	HelperNode_object(helper_node) = object;
	return node_handle_2;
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
	uint32_t helper_node = 0, helper_node_2 = 0, helper_node_handle = 0, ignored = 0, ignored_2 = 0, scene_object_2 = 0;

	helper_node_handle = node_handle;
	if (helper_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(helper_node_handle, &helper_node, &ignored, &ignored_2);
		helper_node_2 = helper_node;
	}
	else
		helper_node_2 = GameObjectLastObject;
	if (helper_node_2 != 0u)
	{
		scene_object_2 = scene_object;
		vcObjectAddRef(scene_object_2);
		vcObjectRelease(HelperNode_object(helper_node_2));
		HelperNode_object(helper_node_2) = scene_object_2;
		HelperNode_entry(helper_node_2) = entry_index;
		NodeSendMoved(helper_node_handle);
	}
}

/* A HelperNode's model and, in entry, which part of it it stands for; 0 with no node. */
uint32_t HelperNodeGetPart(uint32_t node_handle, uint32_t entry_index)
{
	uint32_t entry_index_2 = 0, helper_node = 0, helper_node_handle = 0, ignored = 0, ignored_2 = 0;

	helper_node_handle = node_handle;
	if (helper_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(helper_node_handle, &helper_node, &ignored, &ignored_2);
	else
		helper_node = GameObjectLastObject;
	if (helper_node == 0u)
		return helper_node;
	entry_index_2 = entry_index;
	if (entry_index_2 != 0u)
		MEM32(entry_index_2) = HelperNode_entry(helper_node);
	return HelperNode_object(helper_node);
}

/* A MSO stand-in's update: with no model yet, while on and with a source, turns itself on again; with
   one, runs its motions (MotionListUpdate) and, while playing an animation, has its HelperNodes follow
   their parts. */
uint32_t PlayerStandInMSONodeUpdate(uint32_t entry, uint32_t object)
{
	uint32_t handle = 0, ignored = 0, ignored_3 = 0, node = 0, node_handle = 0, player_stand_in_mso_node = 0, result = 0;

	handle = GameObjectEntry_handle(entry);
	player_stand_in_mso_node = object;
	result = PlayerStandInMSONode_scene_object(player_stand_in_mso_node);
	if (result == 0u)
	{
		if ((uint32_t)Node_state(player_stand_in_mso_node) == 1u)
		{
			result = PlayerStandInMSONode_linked(player_stand_in_mso_node);
			if (result != 0u)
				result = GameObjectSendSetOrToggleState(handle, 1u);
		}
		return result;
	}
	LinkedObjectUnload(result);
	result = PlayerStandInMSONode_object(player_stand_in_mso_node);
	if (result == 0u)
		return result;
	node_handle = Node_first_child(player_stand_in_mso_node);
	if (node_handle == 0u)
		return result;
	do
	{
		if (node_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(node_handle, &result, &ignored, &ignored_3);
			node = result;
		}
		else
			node = GameObjectLastObject;
		if ((node_handle & 0x3F800u) == 0x2000u)
			result = NodeSendMoved(node_handle);
		node_handle = Node_next_sibling(node);
	} while (node_handle != 0u);
	return result;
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
	uint32_t ignored = 0, ignored_2 = 0, linked_handle_2 = 0, motion_list_entry = 0, node_vc_object = 0, object = 0, player_stand_in_mso_node = 0, player_stand_in_mso_node_2 = 0, player_stand_in_mso_node_handle = 0, scene_object = 0;

	player_stand_in_mso_node_handle = node_handle;
	if (player_stand_in_mso_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_stand_in_mso_node_handle, &player_stand_in_mso_node, &ignored, &ignored_2);
		player_stand_in_mso_node_2 = player_stand_in_mso_node;
	}
	else
		player_stand_in_mso_node_2 = GameObjectLastObject;
	if (player_stand_in_mso_node_2 == 0u)
		return;
	object = PlayerStandInMSONode_object(player_stand_in_mso_node_2);
	linked_handle_2 = linked_handle;
	if (object != 0u && object != linked_handle_2)
	{
		PlayerStandInMSONode_object(player_stand_in_mso_node_2) = 0u;
		GameObjectSendSetOrToggleState(0u, 2u);
	}
	if (linked_handle_2 == 0u)
	{
		scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node_2);
		if (scene_object == 0u)
			return;
		motion_list_entry = MotionListFindFreeSlot(scene_object);
		if (motion_list_entry != 0u)
		{
			MotionListEntry_flags(motion_list_entry) |= 0x50u;
			MotionListEntry_fade_out_time(motion_list_entry) = 0u;
			MotionListEntry_end_time(motion_list_entry) = vcGameTime;
		}
		PlayerStandInMSONode_object(player_stand_in_mso_node_2) = linked_handle_2;
		return;
	}
	scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node_2);
	if (scene_object == 0u)
	{
		scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node_2);
		if (scene_object == 0u)
			return;
		motion_list_entry = MotionListFindFreeSlot(scene_object);
		if (motion_list_entry != 0u)
		{
			MotionListEntry_flags(motion_list_entry) |= 0x50u;
			MotionListEntry_fade_out_time(motion_list_entry) = 0u;
			MotionListEntry_end_time(motion_list_entry) = vcGameTime;
		}
		PlayerStandInMSONode_object(player_stand_in_mso_node_2) = linked_handle_2;
		return;
	}
	MotionListResetState(scene_object);
	node_vc_object = NodeGetVcObject(linked_handle_2);
	ObjectMotionStart(PlayerStandInMSONode_scene_object(player_stand_in_mso_node_2), node_vc_object, 0u, 0x12Cu, 0x21u, 0xAu);
	PlayerStandInMSONode_object(player_stand_in_mso_node_2) = linked_handle_2;
}

/* Plays on a MSO stand-in the first AnimationNode among a node's children. */
void PlayerStandInMSONodePlayFirstAnimation(uint32_t own_handle, uint32_t node)
{
	uint32_t ignored = 0, ignored_2 = 0, node_2 = 0, node_handle = 0;
	uint32_t own_handle_2 = 0;

	own_handle_2 = own_handle;
	node_handle = Node_first_child(node);
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node_2, &ignored, &ignored_2);
	else
		node_2 = GameObjectLastObject;
	if (node_2 == 0u)
		return;
	while ((node_handle & 0x3F800u) != 0x2800u)
	{
		node_handle = Node_next_sibling(node_2);
		if (node_handle != GameObjectLastHandle)
			GameObjectFromHandle(node_handle, &node_2, &ignored, &ignored_2);
		else
			node_2 = GameObjectLastObject;
		if (node_2 == 0u)
			return;
	}
	PlayerStandInMSONodePlayAnimation(own_handle_2, node_handle);
}

/* Plays on a MSO stand-in the first AnimationNode among a node's children that is on. */
void PlayerStandInMSONodePlayActiveAnimation(uint32_t own_handle, uint32_t node)
{
	uint32_t ignored = 0, ignored_2 = 0, node_2 = 0, node_handle = 0;
	uint32_t own_handle_2 = 0;

	own_handle_2 = own_handle;
	node_handle = Node_first_child(node);
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node_2, &ignored, &ignored_2);
	else
		node_2 = GameObjectLastObject;
	if (node_2 == 0u)
		return;
	while ((node_handle & 0x3F800u) != 0x2800u || (uint32_t)Node_state(node_2) != 1u)
	{
		node_handle = Node_next_sibling(node_2);
		if (node_handle != GameObjectLastHandle)
			GameObjectFromHandle(node_handle, &node_2, &ignored, &ignored_2);
		else
			node_2 = GameObjectLastObject;
		if (node_2 == 0u)
			return;
	}
	PlayerStandInMSONodePlayAnimation(own_handle_2, node_handle);
}

typedef volatile struct
{
	uint8_t gap_0[64];
	uint32_t player_stand_in_mso_node_handle;    /* the handle of a PlayerStandInMSONode */
	uint8_t gap_44[12];
	uint32_t at_50[9];
} PlayerStandInMSONodeInitialize_Locals;

/* A MSO stand-in's start: copies the template; named after a multi-sub-object, it makes that model and a
   HelperNode for each part, else it takes the default name; clears its linked objects and installs
   PlayerStandInMSONodeUpdate. */
void PlayerStandInMSONodeInitialize(uint32_t data, uint32_t node, uint32_t entry, uint32_t handle)
{
	PlayerStandInMSONodeInitialize_Locals *local = NULL;
	uint32_t child_index = 0, child_number = 0, esi = 0, flags = 0, frame = 0, helper_name = 0, ignored = 0, ignored_3 = 0, model_data = 0, node_start = 0, object_handle = 0, object_handle_2 = 0, player_stand_in_mso_node_handle = 0, prefix = 0, scene_object = 0;
	uint32_t model_data_2 = 0, stack_8C = 0, stack = 0, handle_3 = 0, entry_2 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (PlayerStandInMSONodeInitialize_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	handle_3 = handle;
	node_start = data;
	player_stand_in_mso_node_handle = handle;
	NodeInitFromStart(player_stand_in_mso_node_handle, node_start);
	esi = 0u;
	PlayerStandInMSONode_object(node) = 0u;
	if (MEM8(NodeStart_name_VA(node_start)) == 0u)
	{
		x86_rep_movs32(node, PlayerStandInMSOText_VA, 5u);
		PlayerStandInMSONode_scene_object(node) = 0u;
		esi = 0u;
		PlayerStandInMSONode_linked(node) = esi;
		x86_rep_stos32(node + 0xDCu, 0u, 9u);
		flags = Node_flags(node) | 0x142u;
		PlayerStandInMSONode_weapon(node) = esi;
		Node_flags(node) = flags;
		MEM32(entry_2 + 8u) = PlayerStandInMSONodeUpdate_VA;
		g_esp = g_esp + 0x84u;
		return;
	}
	scene_object = vcMultiSubObjectCreateByName(node_start);
	PlayerStandInMSONode_scene_object(node) = scene_object;
	if (scene_object == esi)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	vcSceneObjectChangeFlags(scene_object, esi, 0x14u);
	vcSceneObjectSetCollisionGroups(PlayerStandInMSONode_scene_object(node), 8u);
	scene_object = PlayerStandInMSONode_scene_object(node);
	vcObjectCacheResolve(&scene_object, &ignored);
	model_data = MEM32(scene_object + 0xBCu);
	vcObjectCacheResolve(&model_data, &ignored);
	model_data_2 = model_data;
	stack_8C = esi;
	if ((int32_t)MEM32(model_data + 8u) <= (int32_t)esi)
	{
		PlayerStandInMSONode_linked(node) = esi;
		x86_rep_stos32(node + 0xDCu, 0u, 9u);
		flags = Node_flags(node) | 0x142u;
		PlayerStandInMSONode_weapon(node) = esi;
		Node_flags(node) = flags;
		MEM32(entry_2 + 8u) = PlayerStandInMSONodeUpdate_VA;
		g_esp = g_esp + 0x84u;
		return;
	}
	stack = model_data + 0x18u;
	do
	{
		x86_rep_stos32(frame, 0u, 0x20u);
		prefix = PlayerStandInMSONodeNamePrefix;
		local->at_50[1] = 0u;
		local->at_50[2] = 0u;
		local->at_50[3] = 0u;
		local->at_50[5] = 0u;
		local->at_50[6] = 0u;
		local->at_50[7] = 0u;
		local->player_stand_in_mso_node_handle = handle_3;
		local->at_50[0] = 0x3F800000u;
		local->at_50[4] = 0x3F800000u;
		local->at_50[8] = 0x3F800000u;
		helper_name = x86_call(vcFormat_entry, 0x000DDAA8u, 3, PlayerStandInMSONodeHelperNameFormat_VA, prefix, stack);
		x86_call(crt_strncpy, 0x000DDAB6u, 3, frame, helper_name, 0x40u);
		GameObjectCreate(0xBu, 4u, frame, 0x80u, &object_handle, &ignored_3, &ignored);
		object_handle_2 = object_handle;
		if (object_handle_2 != 0u)
		{
			child_index = ObjectFindEmbeddedChildIndex(PlayerStandInMSONode_scene_object(node), stack);
			if (child_index == 0xFFFFFFFFu)
				child_index = stack_8C;
			HelperNodeSetPart(object_handle_2, PlayerStandInMSONode_scene_object(node), child_index);
		}
		child_number = stack_8C + 1u;
		stack_8C = child_number;
		stack = stack + 0x80u;
	} while ((int32_t)child_number < (int32_t)MEM32(model_data_2 + 8u));
	esi = 0u;
	PlayerStandInMSONode_linked(node) = esi;
	x86_rep_stos32(node + 0xDCu, 0u, 9u);
	flags = Node_flags(node) | 0x142u;
	PlayerStandInMSONode_weapon(node) = esi;
	Node_flags(node) = flags;
	MEM32(entry_2 + 8u) = PlayerStandInMSONodeUpdate_VA;
	g_esp = g_esp + 0x84u;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	uint32_t at_C;
	union { uint32_t u; float f; } at_10;
	uint32_t at_14;
} PlayerStandInMSONodeDrawMarker_Locals;

/* A MSO stand-in's draw: its children, then its model's bounds, or with no model a figure of coloured
   boxes. */
void PlayerStandInMSONodeDrawMarker(uint32_t handle, uint32_t node, uint32_t data)
{
	PlayerStandInMSONodeDrawMarker_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, player_stand_in_mso_node = 0, position = 0, rotation = 0, scaled = 0, scene_object = 0, source_vector = 0;
	float stack = 0, stack_3C = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (PlayerStandInMSONodeDrawMarker_Locals *)XBOX_PTR(frame);
	player_stand_in_mso_node = node;
	GameObjectSendMessageToChildren(handle, data, &ignored, &ignored_2);
	scene_object = PlayerStandInMSONode_scene_object(player_stand_in_mso_node);
	if (scene_object != 0u)
	{
		vcSceneObjectGetBounds(scene_object, frame + 0x18u);
		IndexedLineListDrawTransformed(frame + 0x18u, 0xFFFF0000u, player_stand_in_mso_node + 0x88u, player_stand_in_mso_node + 0x7Cu, &ignored, &ignored_2);
		g_esp = g_esp + 0x30u;
		return;
	}
	position = player_stand_in_mso_node + 0x7Cu;
	rotation = player_stand_in_mso_node + 0x88u;
	local->at_4.u = scene_object;
	local->at_0 = 0xC0400000u;
	local->at_8 = 0xC0400000u;
	local->at_C = 0x40400000u;
	local->at_10.u = 0x40C00000u;
	local->at_14 = 0x40400000u;
	IndexedLineListDrawTransformed(frame, 0xFFFF8040u, rotation, position, &ignored, &ignored_2);
	source_vector = frame;
	scaled = frame;
	y = x87_round((double)Vector3_y(source_vector) * x87_float(0x3F000000u));
	t1 = x87_round((double)Vector3_z(source_vector) * x87_float(0x3F000000u));
	Vector3_x(scaled) = (float)x87_round((double)Vector3_x(source_vector) * x87_float(0x3F000000u));
	Vector3_y(scaled) = (float)y;
	Vector3_z(scaled) = (float)t1;
	source_vector = frame + 0xCu;
	scaled = frame + 0xCu;
	y = x87_round((double)Vector3_y(source_vector) * x87_float(0x3F000000u));
	t2 = x87_round((double)Vector3_z(source_vector) * x87_float(0x3F000000u));
	Vector3_x(scaled) = (float)x87_round((double)Vector3_x(source_vector) * x87_float(0x3F000000u));
	Vector3_y(scaled) = (float)y;
	Vector3_z(scaled) = (float)t2;
	local->at_10.f = (float)x87_round(x87_float(local->at_10.u) + 6.0);
	local->at_4.u = 0x40C00000u;
	IndexedLineListDrawTransformed(frame, 0xFFFF8080u, rotation, position, &ignored, &ignored_2);
	stack_3C = (float)x87_round(x87_round(x87_round(x87_float(local->at_10.u) - x87_float(local->at_4.u)) * 0.65f) + x87_float(local->at_4.u));
	local->at_0 = 0xBE000000u;
	local->at_8 = 0x3FC00000u;
	local->at_C = 0x3E000000u;
	local->at_14 = 0x40000000u;
	local->at_4.f = (float)x87_round(stack_3C - 0.75);
	f0 = x87_round(stack_3C + 0.25);
	stack = (float)f0;
	local->at_10.f = (float)x87_round(f0 - 0.75);
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, rotation, position, &ignored, &ignored_2);
	local->at_0 = 0xBF900000u;
	local->at_4.f = stack_3C;
	local->at_8 = 0x3FC00000u;
	local->at_C = 0xBF600000u;
	local->at_10.f = stack;
	local->at_14 = 0x3FE00000u;
	IndexedLineListDrawTransformed(frame, 0xFF00FF40u, rotation, position, &ignored, &ignored_2);
	local->at_4.f = stack_3C;
	local->at_0 = 0x3F600000u;
	local->at_8 = 0x3FC00000u;
	local->at_C = 0x3F900000u;
	local->at_10.f = stack;
	local->at_14 = 0x3FE00000u;
	IndexedLineListDrawTransformed(frame, 0xFF00FF40u, rotation, position, &ignored, &ignored_2);
	g_esp = g_esp + 0x30u;
}

/* Turns a MSO stand-in on or off. On, it clones the model of its source, points its HelperNodes at the
   parts by name, gives a veritech's armour pack its weapon and plays its animation; off, it hides the
   model and destroys the weapon. */
void PlayerStandInMSONodeApplyState(uint32_t node, uint32_t node_handle, uint32_t data)
{
	uint8_t letter = 0;
	uint32_t carried_object = 0, ecx = 0, embedded_child_index = 0, entity = 0, entity_handle = 0, entity_type = 0, found_name = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked = 0, name_ptr = 0, name_start = 0, node_2 = 0, node_4 = 0, node_handle_2 = 0, node_handle_4 = 0, pack_left = 0, paint = 0, player = 0, prefix_length = 0, prefix_ptr = 0, prefix_start = 0, scene_object = 0, state_left = 0, weapon = 0, weapon_handle = 0;
	uint32_t scene_object_4 = 0, type = 0, node_handle_5 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	node_handle_5 = node_handle;
	prefix_ptr = PlayerStandInMSONodeNamePrefix;
	prefix_start = prefix_ptr + 1u;
	do
	{
		letter = MEM8(prefix_ptr);
		prefix_ptr++;
	} while (letter != 0u);
	node_handle_2 = node_handle;
	prefix_length = prefix_ptr - prefix_start;
	NodeSetOrToggleState(node_handle_2, data, &ignored, &ecx, &ignored_2);
	t1 = Node_state(node);
	state_left = t1 - 1u;
	if (t1 == 1u)
	{
		linked = PlayerStandInMSONode_linked(node);
		if (linked != 0u)
		{
			NodeGetSceneObject(linked, &scene_object, &ecx);
			if (scene_object >> 16 != 0xCu)
				return;
			scene_object = PlayerStandInMSONode_scene_object(node);
			if (scene_object != 0u)
				vcObjectRelease(scene_object);
			NodeGetSceneObject(PlayerStandInMSONode_linked(node), &scene_object, &ecx);
			scene_object = vcObjectClone(scene_object);
			PlayerStandInMSONode_scene_object(node) = scene_object;
			if (scene_object == 0u)
				return;
			MultiSubObjectRemoveChildren(scene_object);
			SceneObjectSetTransform(PlayerStandInMSONode_scene_object(node), node + 0x88u, node + 0x7Cu);
			vcSceneObjectChangeFlags(PlayerStandInMSONode_scene_object(node), 0u, 0x14u);
			vcSceneObjectSetCollisionGroups(PlayerStandInMSONode_scene_object(node), 8u);
			node_handle_4 = Node_first_child(node);
			if (node_handle_4 != GameObjectLastHandle)
			{
				GameObjectFromHandle(node_handle_4, &node_2, &ignored_3, &ignored_2);
				node_4 = node_2;
			}
			else
				node_4 = GameObjectLastObject;
			if (node_4 != 0u)
			{
				do
				{
					if ((node_handle_4 & 0x3F800u) == 0x2000u)
					{
						found_name = x86_call(crt_strstr, 0x000DDF3Bu, 2, node_4, PlayerStandInMSONodeNamePrefix);
						if (found_name != 0u)
						{
							name_ptr = node_4;
							name_start = name_ptr + 1u;
							do
							{
								letter = MEM8(name_ptr);
								name_ptr++;
							} while (letter != 0u);
							if (prefix_length < name_ptr - name_start)
							{
								embedded_child_index = ObjectFindEmbeddedChildIndex(PlayerStandInMSONode_scene_object(node), node_4 + prefix_length);
								if (embedded_child_index != 0xFFFFFFFFu)
									HelperNodeSetPart(node_handle_4, PlayerStandInMSONode_scene_object(node), embedded_child_index);
							}
						}
					}
					node_handle_4 = Node_next_sibling(node_4);
					if (node_handle_4 != GameObjectLastHandle)
					{
						GameObjectFromHandle(node_handle_4, &node_2, &ignored_3, &ignored_2);
						node_4 = node_2;
					}
					else
						node_4 = GameObjectLastObject;
				} while (node_4 != 0u);
			}
			PlayerStandInEntityNodeGetObject(PlayerStandInMSONode_linked(node), &carried_object, &ignored_3);
			if (carried_object != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(PlayerStandInMSONode_linked(node), &carried_object, &ignored_3);
				GameObjectFromHandle(carried_object, &player, &ignored_3, &ignored_2);
			}
			else
				player = GameObjectLastObject;
			entity_handle = MEM32(player + 0x44u);
			t2 = ((int32_t)entity_handle >> 11) & 0x7Fu;
			entity_type = t2;
			if (t2 != 0u && entity_type != 0x1Au && entity_type != 0x1Bu && entity_type != 0x1Cu && entity_type != 0x1Du && entity_type != 0x38u && entity_type != 0x39u && entity_type != 0x3Au && entity_type != 0x3Bu && entity_type != 0x3Cu && entity_type != 0x3Du && entity_type != 0x3Eu && entity_type != 0x3Fu)
			{
				if (PlayerStandInMSONode_object(node) != 0u)
					return;
				PlayerStandInMSONodePlayFirstAnimation(node_handle_5, node);
				return;
			}
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity, &ignored_3, &ignored_2);
			else
				entity = GameObjectLastObject;
			if (entity != 0u)
			{
				t3 = MEM32(entity + 0x180u);
				pack_left = t3 - 1u;
				if (t3 == 1u)
				{
					scene_object_4 = PlayerStandInMSONode_scene_object(node);
					type = 0xCu;
					weapon_handle = WeaponCreate(type, 0u, scene_object_4, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
					PlayerStandInMSONode_weapon(node) = weapon_handle;
				}
				else if (pack_left == 1u)
				{
					scene_object_4 = PlayerStandInMSONode_scene_object(node);
					type = 0xDu;
					weapon_handle = WeaponCreate(type, 0u, scene_object_4, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
					PlayerStandInMSONode_weapon(node) = weapon_handle;
				}
			}
			paint = PlayerChosenPaints(0);
			if (paint == 0xFFFFFFFFu)
			{
				paint = 0u;
				PlayerChosenPaints(0) = 0u;
			}
			SkinTextApplyToObject(PlayerStandInMSONode_scene_object(node), entity_type, paint);
			PlayerStandInEntityNodeGetObject(PlayerStandInMSONode_linked(node), &carried_object, &ignored_3);
			if (carried_object != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(PlayerStandInMSONode_linked(node), &carried_object, &ignored_3);
				GameObjectFromHandle(carried_object, &player, &ignored_3, &ignored_2);
			}
			else
				player = GameObjectLastObject;
			entity_handle = MEM32(player + 0x44u);
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity, &ignored_3, &ignored_2);
			else
				entity = GameObjectLastObject;
			vcShadowSetVisible(MEM32(entity + 0x2E0u), 0u);
			if (PlayerStandInMSONode_object(node) == 0u)
				PlayerStandInMSONodePlayFirstAnimation(node_handle_5, node);
			return;
		}
	}
	else if (state_left == 1u)
	{
		scene_object = PlayerStandInMSONode_scene_object(node);
		if (scene_object != 0u)
		{
			vcSceneObjectChangeFlags(scene_object, 0x14u, 0u);
			weapon = PlayerStandInMSONode_weapon(node);
			if (weapon == 0u)
				return;
			ArmourPackWeaponSetVisible(weapon, 0u);
			GameObjectDestroy(PlayerStandInMSONode_weapon(node), &ignored, &ignored_3, &ignored_2);
			PlayerStandInMSONode_weapon(node) = 0u;
			return;
		}
	}
}

/* The PlayerStandInMSONode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PlayerStandInMSONode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, player_stand_in_mso_node = 0, player_stand_in_mso_node_4 = 0, scene_object = 0;
	uint32_t object_2 = 0;

	object_2 = object;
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
			PlayerStandInMSONodeDrawMarker(handle, object, data);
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
		PlayerStandInMSONodeApplyState(object_2, handle, data);
		return 1u;
	}
	player_stand_in_mso_node_4 = object;
	handle_2 = handle;
	PlayerStandInMSONodeInitialize(data, player_stand_in_mso_node_4, game_object_entry, handle_2);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t model;
} PlayerStandInMSONode_Load_Locals;

/* Reads an object of the PlayerStandInMSONode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t PlayerStandInMSONode_Load(uint32_t file, uint32_t type, uint32_t version)
{
	PlayerStandInMSONode_Load_Locals *local = NULL;
	uint32_t zero = 0;
	uint8_t letter = 0;
	uint32_t animation_object = 0, child = 0, child_handle = 0, child_index = 0, file_2 = 0, found_name = 0, frame = 0, handle_3 = 0, ignored = 0, ignored_2 = 0, linked = 0, model = 0, mso_node = 0, name_end = 0, name_start = 0, node = 0, node_handle = 0, object = 0, object_handle = 0, object_ptr = 0, own_scene_object = 0, prefix = 0, prefix_end = 0, prefix_length = 0, remaining = 0, scene_object = 0, version_2 = 0;
	uint32_t handle_4 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (PlayerStandInMSONode_Load_Locals *)XBOX_PTR(frame);
	version_2 = version;
	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	handle_3 = node_handle;
	handle_4 = handle_3;
	if (handle_3 == 0u)
	{
		g_esp = g_esp + 8u;
		return node_handle;
	}
	if (handle_3 != GameObjectLastHandle)
	{
		GameObjectFromHandle(handle_3, &object, &ignored, &ignored_2);
		mso_node = object;
	}
	else
		mso_node = GameObjectLastObject;
	GameObjectLoad(file_2, &object, &ignored_2);
	PlayerStandInMSONode_object(mso_node) = object;
	scene_object = vcObjectLoad(file_2);
	PlayerStandInMSONode_scene_object(mso_node) = scene_object;
	if ((int32_t)version_2 >= 1)
	{
		zero = version_2 - 1u == 0u;
		remaining = (zero == 0u) * 2u + 7u;
		GameObjectLoad(file_2, &linked, &ignored_2);
		PlayerStandInMSONode_linked(mso_node) = linked;
		if ((int32_t)version_2 < 3 && (int32_t)remaining > 0)
		{
			object_ptr = mso_node + 0xDCu;
			do
			{
				GameObjectLoad(file_2, &object_handle, &ignored_2);
				MEM32(object_ptr) = object_handle;
				t1 = remaining;
				remaining = t1 - 1u;
				object_ptr += 4u;
			} while (t1 != 1u);
		}
		handle_3 = handle_4;
	}
	scene_object = PlayerStandInMSONode_scene_object(mso_node);
	if (scene_object != 0u)
	{
		vcSceneObjectChangeFlags(scene_object, 0u, 0x14u);
		vcSceneObjectSetCollisionGroups(PlayerStandInMSONode_scene_object(mso_node), 8u);
	}
	if (PlayerStandInMSONode_scene_object(mso_node) == 0u)
	{
		animation_object = PlayerStandInMSONode_object(mso_node);
		if (animation_object == 0u)
		{
			PlayerStandInMSONodePlayActiveAnimation(handle_3, mso_node);
			g_esp = g_esp + 8u;
			return handle_3;
		}
		PlayerStandInMSONodePlayAnimation(handle_3, animation_object);
		g_esp = g_esp + 8u;
		return handle_3;
	}
	child_handle = Node_first_child(mso_node);
	if (child_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(child_handle, &node, &ignored, &ignored_2);
		child = node;
	}
	else
		child = GameObjectLastObject;
	if (child == 0u)
	{
		handle_3 = handle_4;
		animation_object = PlayerStandInMSONode_object(mso_node);
		if (animation_object == 0u)
		{
			PlayerStandInMSONodePlayActiveAnimation(handle_3, mso_node);
			g_esp = g_esp + 8u;
			return handle_3;
		}
		PlayerStandInMSONodePlayAnimation(handle_3, animation_object);
		g_esp = g_esp + 8u;
		return handle_3;
	}
	do
	{
		if ((child_handle & 0x3F800u) == 0x2000u)
		{
			model = HelperNodeGetPart(child_handle, frame);
			own_scene_object = PlayerStandInMSONode_scene_object(mso_node);
			local->model = model;
			if (model == own_scene_object)
			{
				prefix = PlayerStandInMSONodeNamePrefix;
				prefix_end = prefix;
				prefix_length = prefix_end + 1u;
				do
				{
					letter = MEM8(prefix_end);
					prefix_end++;
				} while (letter != 0u);
				prefix_length = prefix_end - prefix_length;
				found_name = x86_call(crt_strstr, 0x000DE3C2u, 2, child, prefix);
				if (found_name != 0u)
				{
					name_end = child;
					name_start = name_end + 1u;
					do
					{
						letter = MEM8(name_end);
						name_end++;
					} while (letter != 0u);
					if (prefix_length < name_end - name_start)
					{
						child_index = ObjectFindEmbeddedChildIndex(PlayerStandInMSONode_scene_object(mso_node), prefix_length + child);
						if (child_index == 0xFFFFFFFFu)
							child_index = local->at_0;
						HelperNodeSetPart(child_handle, local->model, child_index);
					}
				}
			}
		}
		child_handle = Node_next_sibling(child);
		if (child_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(child_handle, &node, &ignored, &ignored_2);
			child = node;
		}
		else
			child = GameObjectLastObject;
	} while (child != 0u);
	handle_3 = handle_4;
	animation_object = PlayerStandInMSONode_object(mso_node);
	if (animation_object == 0u)
	{
		PlayerStandInMSONodePlayActiveAnimation(handle_3, mso_node);
		g_esp = g_esp + 8u;
		return handle_3;
	}
	PlayerStandInMSONodePlayAnimation(handle_3, animation_object);
	g_esp = g_esp + 8u;
	return handle_3;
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

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t label_end;
} FolderNodeDrawLabel_Locals;

/* Draws a folder node in the editor: what is under it, and its name after a dot, on a small box at its
   place on screen. */
void FolderNodeDrawLabel(uint32_t handle, uint32_t data, uint32_t object)
{
	FolderNodeDrawLabel_Locals *local = NULL;
	uint8_t letter = 0;
	uint32_t data_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, label = 0, label_2 = 0, label_end = 0, label_start = 0, label_y = 0;
	double f0 = 0, ignored64 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (FolderNodeDrawLabel_Locals *)XBOX_PTR(frame);
	data_2 = data;
	GameObjectSendMessageToChildren(handle, data_2, &ignored, &ignored_2);
	CameraProjectToScreen(MEM32(data_2), object + 0x7Cu, frame + 4u, frame);
	label_y = local->at_0 - 8u;
	local->at_4 = local->at_4 - 4u;
	local->at_0 = label_y;
	label_2 = x86_call(vcFormat_entry, 0x000DE515u, 2, FolderNodeLabelFormat_VA, object);
	label = label_2;
	vcTextSetFont(NodeLabelFont);
	ignored64 = vcTextSetSize(0x41100000u);
	x86_call(vcTextSetScale_entry, 0x000DE538u, 1, 0x3F800000u);
	x87_pop();
	label_end = label;
	label_start = label_end + 1u;
	do
	{
		letter = MEM8(label_end);
		label_end++;
	} while (letter != 0u);
	label_end -= label_start;
	local->label_end = label_end;
	f0 = (double)(int32_t)local->label_end;
	if ((int32_t)label_end < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	UiElement_height(FolderNodeLabelBox_VA) = 11.0;
	UiElement_width(FolderNodeLabelBox_VA) = (float)x87_round(x87_round(f0 * 9.0) + 1.0);
	QuadDrawClipped(FolderNodeLabelBox_VA, float_to_bits((float)(double)(int32_t)local->at_4), float_to_bits((float)(double)(int32_t)local->at_0), &ignored, &ignored_2, &ignored_3);
	vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_4 + 1.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0 + 1.0)), 0xFF373737u, label);
	vcTextDraw(float_to_bits((float)(double)(int32_t)local->at_4), float_to_bits((float)(double)(int32_t)local->at_0), 0xFFFFFFFFu, label);
	g_esp = g_esp + 0xCu;
}

/* The FolderNode type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FolderNode_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t flags = 0, folder_object = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t object_3 = 0;

	object_3 = object;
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
			FolderNodeDrawLabel(handle, data, object);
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
	folder_object = object_3;
	flags = Node_flags(folder_object) | 0x20010u;
	MEM32(folder_object + 0xD0u) = 0u;
	Node_flags(folder_object) = flags;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Reads an object of the FolderNode type from a file (GameObjectLoad). Hands back its handle. */
uint32_t FolderNode_Load(uint32_t file, uint32_t type)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_handle_2 = 0, object = 0;

	file_2 = file;
	node_handle = NodeLoad(file_2, type);
	node_handle_2 = node_handle;
	if (node_handle_2 == 0u)
		return node_handle;
	if (node_handle_2 == GameObjectLastHandle)
	{
		vcFileReadU32(file_2, GameObjectLastObject + 0xD0u);
		return node_handle_2;
	}
	GameObjectFromHandle(node_handle_2, &object, &ignored_2, &ignored);
	vcFileReadU32(file_2, object + 0xD0u);
	return node_handle_2;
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
	g_eax = CinemaNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = TerrainNode_Load(ARG32(0), ARG32(1));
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
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	double f0_out;
	LevelTerrainGetHeight(ARG32(0), &eax_out, &ebx_out, &esi_out, &f0_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCopyPlacement(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeLoad_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeLoad(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = LinkNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeCreateObjects(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNodeSpawn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeSpawn(g_ebx, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeDraw(g_eax, g_ebx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SplineNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SplineNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	GameObjectGetPathPointAtFraction(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathGetDirectionAtDistance_entry(void)
{
	PathGetDirectionAtDistance(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PathNodeCreatePointNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = PathNodeCreatePointNode(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNodeCreatePointNodes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PathNodeCreatePointNodes(g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = PathNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = PathNodeAddPoint(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	PlayerStandInEntityNodeCopy(g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = PlayerStandInEntityNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNodeCreatePoints(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	WaterNodeSetSharedObjects(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeInitialize(g_eax, g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = SkyNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SkyNodeRender(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	CameraNodeSetState(g_eax, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = NodeLoadVcObject(ARG32(0), ARG32(1));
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
	g_eax = LightNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelNodeCreateSceneNodes(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNodeSetScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelNodeSetScene(g_ebx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNodeRecreateScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelNodeRecreateScene(g_eax, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ModelNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = KeyValCountersNode_Load(ARG32(0), ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansNodeCreateLanePoint(g_eax, g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	CiviliansNodeDrawOutlines(ARG32(1), ARG32(2), ARG32(3));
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
	g_eax = CiviliansNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	g_eax = RawBlockNode_Load(ARG32(0), ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeCreateChildGameObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void OutlineNodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	OutlineNodeInit(g_ebx, g_esi, g_edi, ARG32(0));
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
	g_eax = NodeHandleMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeRead_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeRead(ARG32(0), ARG32(1));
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
	g_eax = CollisionVolumeNode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	BoxVolumeNodeStart(g_eax, g_ebx, g_esi);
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
	g_eax = BoxVolumeNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	g_eax = SoundNode_Load(ARG32(0), ARG32(1));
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
	EffectNodeInitialize(g_eax, g_esi, g_edi);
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
	g_eax = EffectNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EffectNode_Load(ARG32(0), ARG32(1));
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
	g_eax = PointNode_Load(ARG32(0), ARG32(1));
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
	g_eax = SceneObjectNode_Load(ARG32(0), ARG32(1));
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
	HelperNodeDraw(g_eax, g_edx, g_edi);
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
	g_eax = HelperNode_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HelperNode_LoadTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HelperNode_LoadTail(ARG32(0), ARG32(1));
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
	g_eax = PlayerStandInMSONodeUpdate(ARG32(0), ARG32(1));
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
	PlayerStandInMSONodePlayFirstAnimation(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodePlayActiveAnimation_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodePlayActiveAnimation(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONodeInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInMSONodeInitialize(g_eax, g_ebx, ARG32(0), ARG32(1));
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
	PlayerStandInMSONodeApplyState(g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInMSONode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInMSONode_Load(ARG32(0), ARG32(1), ARG32(3));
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
	FolderNodeDrawLabel(g_eax, g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FolderNode_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FolderNode_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FolderNode_Load(ARG32(0), ARG32(1));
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
