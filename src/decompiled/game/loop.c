/**
 *    Name:        game/loop.c
 *    Description: the game's loop: its start, its modes, a frame's update and its end
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets or clears CinemaSkipping. Setting it (A or START more than 0.5 s into a cinema): marks the cinema
   paused, gives GameLoopSetPendingTicks the ticks the cinema has left so the loop runs them at once,
   mutes the sound (keeping its volume to restore) and the pad vibration, and closes the music. Clearing
   it restores them. */
uint32_t CinemaSkipSet(uint32_t skipping)
{
	uint32_t eax = 0, edx = 0, enabled = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, paused = 0, paused_2 = 0, ticks = 0, volume = 0;
	double f0 = 0, ignored64 = 0;

	eax = skipping;
	CinemaSkipping = eax;
	if (eax == 0u)
	{
		volume = CinemaSkipSavedVolume_BITS;
		SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
		paused = 0u;
		SoundPauseSet(paused, &ignored, &edx);
		enabled = VibrationOn;
		vcPadSetVibrationEnabled(enabled, &eax, &ignored_2, &ignored_3);
		return eax;
	}
	node_handle = CinemaPlaying;
	eax = CinemaNodeEventListFromHandle(node_handle);
	paused_2 = 1u;
	object_handle = CinemaPlaying;
	esi = eax;
	CinemaNodeSetSkipped(object_handle, paused_2);
	ticks = MEM32(esi + 0x18u) - MEM32(esi + 0x10u);
	GameLoopSetPendingTicks(ticks);
	volume = 0u;
	SoundMasterVolumeSet(volume, &ignored, &edx, &f0);
	CinemaSkipSavedVolume = (float)f0;
	enabled = 0u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &edx);
	paused = 1u;
	SoundPauseSet(paused, &ignored, &edx);
	SpeechStreamClose(&eax, &edx);
	return eax;
}

/* Per-frame update that destroys the object at 0x1E61EC, calls vcPadUpdate, builds a start-button prompt
   per player port with vcStringManagerGetText and crt_sprintf, tests vcPad_pressed_a/vcPad_pressed_start
   on vcPads to toggle the pause through CinemaSkipSet, and runs GameObjectsUpdate and the per-player
   PlayerReadPad/PlayerCameraUpdateByHandle updates. */
uint32_t GameUpdate(void)
{
	uint32_t zero = 0;
	uint32_t arg2 = 0, arg2_2 = 0, arg3 = 0, buffer = 0, eax = 0, ecx = 0, edx = 0, enabled = 0, esi = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, max_players = 0, mode = 0, node_handle = 0, number = 0, pad_port = 0, parent = 0, pause_flag = 0, paused = 0, player_handle = 0, port = 0, port_2 = 0, screen = 0, skipping = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	eax = GameIsPaused();
	if (eax != 0u)
		return eax;
	eax = GamePauseScreen;
	if (eax != 0u)
	{
		handle = eax;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3);
	eax = StringTableGet();
	esi = eax;
	if (Players(0) != 0u)
	{
		port = PlayerPorts(0);
		vcPadIsOpen(port, &eax, &ignored_3);
		if (eax == 0u)
		{
			max_players = eax;
			pad_port = PlayerPorts(0);
			pause_flag = 1u;
			GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_3);
			stack = PlayerPorts(0) + 1u;
			number = 0x7EEu;
			manager = esi;
			vcStringManagerGetText(manager, number, &eax, &ignored_2, &edx);
			format = eax;
			buffer = PadReconnectTextBufferUpdate_VA;
			arg2 = 1u;
			arg3 = stack;
			g_edx = edx;
			x86_call(crt_sprintf, 0x0001110Bu, 4, buffer, format, arg2, arg3);
			mode = 1u;
			arg2_2 = 3u;
			text = PadReconnectTextBufferUpdate_VA;
			parent = 0u;
			eax = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(0);
			screen = eax;
			PadReconnectText = eax;
			ScreenSetPort(screen, port_2);
		}
	}
	if (Players(1) != 0u)
	{
		port = PlayerPorts(1);
		vcPadIsOpen(port, &eax, &ignored_3);
		if (eax == 0u)
		{
			max_players = eax;
			pad_port = PlayerPorts(1);
			pause_flag = 1u;
			GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_3);
			stack = PlayerPorts(1) + 1u;
			number = 0x7EEu;
			manager = esi;
			vcStringManagerGetText(manager, number, &eax, &ignored_2, &edx);
			format = eax;
			buffer = PadReconnectTextBufferUpdate_VA;
			arg2 = 2u;
			arg3 = stack;
			g_edx = edx;
			x86_call(crt_sprintf, 0x00011180u, 4, buffer, format, arg2, arg3);
			mode = 1u;
			arg2_2 = 3u;
			text = PadReconnectTextBufferUpdate_VA;
			parent = 0u;
			eax = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(1);
			screen = eax;
			PadReconnectText = eax;
			ScreenSetPort(screen, port_2);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			player_handle = Players(0);
			PlayerReadPad(player_handle);
			eax = Players(1);
			if (eax != 0u)
			{
				player_handle = eax;
				PlayerReadPad(player_handle);
			}
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
			paused = 0u;
			SoundPauseSet(paused, &ignored, &edx);
			enabled = VibrationOn;
			vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				player_handle = Players(0);
				PlayerReadPad(player_handle);
				eax = Players(1);
				if (eax != 0u)
				{
					player_handle = eax;
					PlayerReadPad(player_handle);
				}
			}
		}
	}
	else
	{
		eax = PlayerPorts(0);
		SessionOpensWithCinema = 0u;
		if ((int32_t)eax < 0)
		{
			if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u)
			{
				node_handle = ecx;
				eax = CinemaNodeEventListFromHandle(node_handle);
				if ((int32_t)MEM32(eax + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax = Players(1);
						if (eax != 0u)
						{
							player_handle = eax;
							PlayerReadPad(player_handle);
						}
					}
				}
				else
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax = Players(1);
						if (eax != 0u)
						{
							player_handle = eax;
							PlayerReadPad(player_handle);
						}
					}
				}
			}
			else
			{
				zero = vcPad_pressed_start(vcPads(3)) == 0u;
				if (zero)
				{
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax = Players(1);
						if (eax != 0u)
						{
							player_handle = eax;
							PlayerReadPad(player_handle);
						}
					}
				}
				else
				{
					node_handle = ecx;
					eax = CinemaNodeEventListFromHandle(node_handle);
					if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					{
						skipping = 1u;
						CinemaSkipSet(skipping);
					}
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax = Players(1);
						if (eax != 0u)
						{
							player_handle = eax;
							PlayerReadPad(player_handle);
						}
					}
				}
			}
		}
		else
		{
			eax = eax * 0x210u;
			if (MEM32(eax + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				node_handle = ecx;
				eax = CinemaNodeEventListFromHandle(node_handle);
				if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
				}
				if (CinemaPlaying == 0u)
				{
					player_handle = Players(0);
					PlayerReadPad(player_handle);
					eax = Players(1);
					if (eax != 0u)
					{
						player_handle = eax;
						PlayerReadPad(player_handle);
					}
				}
			}
			else
			{
				zero = MEM32(eax + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					node_handle = ecx;
					eax = CinemaNodeEventListFromHandle(node_handle);
					if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					{
						skipping = 1u;
						CinemaSkipSet(skipping);
					}
				}
				if (CinemaPlaying == 0u)
				{
					player_handle = Players(0);
					PlayerReadPad(player_handle);
					eax = Players(1);
					if (eax != 0u)
					{
						player_handle = eax;
						PlayerReadPad(player_handle);
					}
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll();
	GameObjectsUpdate(&ignored, &ecx, &ignored_3);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	x86_call(vcObjectReleaseQueued_entry, 0x000112D5u, 0);
	ignored_3 = g_edx;
	eax = Players(0);
	if (eax != 0u)
	{
		player_handle = eax;
		PlayerCameraUpdateByHandle(player_handle);
	}
	eax = Players(1);
	if (eax != 0u)
	{
		player_handle = eax;
		PlayerCameraUpdateByHandle(player_handle);
	}
	QuadtreeRefreshObjects(&eax, &ignored_3);
	return eax;
}

/* Per-frame game update: calls vcPadUpdate and PadOpenStateChangeNotify, creates game objects for each
   Players(n) whose PlayerPorts pad is not vcPadIsOpen (via ScreenCreateTextObjectFromEntity and
   ScreenSetPort), handles pause input with CinemaSkipSet, then runs EntityAIPoolUpdate, TimerUpdateAll,
   GameObjectsUpdate, TimedEventsSetTime and QuadtreeRefreshObjects. */
uint32_t GameMainLoopStep(uint32_t eax)
{
	uint32_t zero = 0;
	uint32_t arg2 = 0, arg2_2 = 0, arg3 = 0, buffer = 0, eax_2 = 0, ecx = 0, edx = 0, enabled = 0, esi = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, max_players = 0, mode = 0, node_handle = 0, number = 0, pad_port = 0, parent = 0, pause_flag = 0, paused = 0, player_handle = 0, port = 0, port_2 = 0, screen = 0, skipping = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	if (eax != 0u)
		return eax;
	eax_2 = GamePauseScreen;
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3);
	eax_2 = StringTableGet();
	esi = eax_2;
	if (Players(0) != 0u)
	{
		port = PlayerPorts(0);
		vcPadIsOpen(port, &eax_2, &ignored_3);
		if (eax_2 == 0u)
		{
			max_players = eax_2;
			pad_port = PlayerPorts(0);
			pause_flag = 1u;
			GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_3);
			stack = PlayerPorts(0) + 1u;
			number = 0x7EEu;
			manager = esi;
			vcStringManagerGetText(manager, number, &eax_2, &ignored_2, &edx);
			format = eax_2;
			buffer = PadReconnectTextBufferUpdate_VA;
			arg2 = 1u;
			arg3 = stack;
			g_edx = edx;
			x86_call(crt_sprintf, 0x0001110Bu, 4, buffer, format, arg2, arg3);
			mode = 1u;
			arg2_2 = 3u;
			text = PadReconnectTextBufferUpdate_VA;
			parent = 0u;
			eax_2 = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(0);
			screen = eax_2;
			PadReconnectText = eax_2;
			ScreenSetPort(screen, port_2);
		}
	}
	if (Players(1) != 0u)
	{
		port = PlayerPorts(1);
		vcPadIsOpen(port, &eax_2, &ignored_3);
		if (eax_2 == 0u)
		{
			max_players = eax_2;
			pad_port = PlayerPorts(1);
			pause_flag = 1u;
			GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_3);
			stack = PlayerPorts(1) + 1u;
			number = 0x7EEu;
			manager = esi;
			vcStringManagerGetText(manager, number, &eax_2, &ignored_2, &edx);
			format = eax_2;
			buffer = PadReconnectTextBufferUpdate_VA;
			arg2 = 2u;
			arg3 = stack;
			g_edx = edx;
			x86_call(crt_sprintf, 0x00011180u, 4, buffer, format, arg2, arg3);
			mode = 1u;
			arg2_2 = 3u;
			text = PadReconnectTextBufferUpdate_VA;
			parent = 0u;
			eax_2 = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(1);
			screen = eax_2;
			PadReconnectText = eax_2;
			ScreenSetPort(screen, port_2);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			player_handle = Players(0);
			PlayerReadPad(player_handle);
			eax_2 = Players(1);
			if (eax_2 != 0u)
			{
				player_handle = eax_2;
				PlayerReadPad(player_handle);
			}
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
			paused = 0u;
			SoundPauseSet(paused, &ignored, &edx);
			enabled = VibrationOn;
			vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				player_handle = Players(0);
				PlayerReadPad(player_handle);
				eax_2 = Players(1);
				if (eax_2 != 0u)
				{
					player_handle = eax_2;
					PlayerReadPad(player_handle);
				}
			}
		}
	}
	else
	{
		eax_2 = PlayerPorts(0);
		SessionOpensWithCinema = 0u;
		if ((int32_t)eax_2 < 0)
		{
			if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u)
			{
				node_handle = ecx;
				eax_2 = CinemaNodeEventListFromHandle(node_handle);
				if ((int32_t)MEM32(eax_2 + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax_2 = Players(1);
						if (eax_2 != 0u)
						{
							player_handle = eax_2;
							PlayerReadPad(player_handle);
						}
					}
				}
				else
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax_2 = Players(1);
						if (eax_2 != 0u)
						{
							player_handle = eax_2;
							PlayerReadPad(player_handle);
						}
					}
				}
			}
			else
			{
				zero = vcPad_pressed_start(vcPads(3)) == 0u;
				if (zero)
				{
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax_2 = Players(1);
						if (eax_2 != 0u)
						{
							player_handle = eax_2;
							PlayerReadPad(player_handle);
						}
					}
				}
				else
				{
					node_handle = ecx;
					eax_2 = CinemaNodeEventListFromHandle(node_handle);
					if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					{
						skipping = 1u;
						CinemaSkipSet(skipping);
					}
					if (CinemaPlaying == 0u)
					{
						player_handle = Players(0);
						PlayerReadPad(player_handle);
						eax_2 = Players(1);
						if (eax_2 != 0u)
						{
							player_handle = eax_2;
							PlayerReadPad(player_handle);
						}
					}
				}
			}
		}
		else
		{
			eax_2 = eax_2 * 0x210u;
			if (MEM32(eax_2 + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				node_handle = ecx;
				eax_2 = CinemaNodeEventListFromHandle(node_handle);
				if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
				}
				if (CinemaPlaying == 0u)
				{
					player_handle = Players(0);
					PlayerReadPad(player_handle);
					eax_2 = Players(1);
					if (eax_2 != 0u)
					{
						player_handle = eax_2;
						PlayerReadPad(player_handle);
					}
				}
			}
			else
			{
				zero = MEM32(eax_2 + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					node_handle = ecx;
					eax_2 = CinemaNodeEventListFromHandle(node_handle);
					if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					{
						skipping = 1u;
						CinemaSkipSet(skipping);
					}
				}
				if (CinemaPlaying == 0u)
				{
					player_handle = Players(0);
					PlayerReadPad(player_handle);
					eax_2 = Players(1);
					if (eax_2 != 0u)
					{
						player_handle = eax_2;
						PlayerReadPad(player_handle);
					}
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll();
	GameObjectsUpdate(&ignored, &ecx, &ignored_3);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	x86_call(vcObjectReleaseQueued_entry, 0x000112D5u, 0);
	ignored_3 = g_edx;
	eax_2 = Players(0);
	if (eax_2 != 0u)
	{
		player_handle = eax_2;
		PlayerCameraUpdateByHandle(player_handle);
	}
	eax_2 = Players(1);
	if (eax_2 != 0u)
	{
		player_handle = eax_2;
		PlayerCameraUpdateByHandle(player_handle);
	}
	QuadtreeRefreshObjects(&eax_2, &ignored_3);
	return eax_2;
}

/* The session's once-a-frame callback, which GameLoopRun calls after the frame's ticks: begins the
   mission's end (MissionEndStart) when VersusCheckMatchEnd says it is over, whether a versus match or
   the only player's death; fades and releases the stopped sound buffers (SoundFadeAndReleaseBuffers);
   once a cinema being skipped (CinemaSkipping) has ended, gives the sound its saved volume back,
   unpauses it and sets the vibration back to the player's option; and begins the mission's end without
   its failure check when vcPadPlaybackInputTime is set (a demo interrupted by a pad, or ended). */
uint32_t GameSessionCheckEnd(uint32_t ecx)
{
	uint32_t check_failure = 0, delay_ms = 0, eax = 0, edx = 0, enabled = 0, ignored = 0, ignored_2 = 0, paused = 0, volume = 0;
	double ignored64 = 0;

	VersusCheckMatchEnd(&eax, &ecx);
	if (eax != 0u)
	{
		delay_ms = 0xFFFFFFFFu;
		check_failure = 1u;
		MissionEndStart(check_failure, delay_ms, &ignored, &ecx);
	}
	SoundFadeAndReleaseBuffers(&ignored, &ecx);
	if ((uint32_t)CinemaSkipping != 0u && CinemaPlaying == 0u)
	{
		volume = CinemaSkipSavedVolume_BITS;
		CinemaSkipping = 0u;
		SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
		paused = 0u;
		SoundPauseSet(paused, &ignored, &edx);
		ecx = VibrationOn;
		enabled = ecx;
		vcPadSetVibrationEnabled(enabled, &ignored, &ecx, &ignored_2);
	}
	eax = vcPadPlaybackGetInputTime();
	if (eax != 0u)
	{
		delay_ms = 0u;
		check_failure = 0u;
		MissionEndStart(check_failure, delay_ms, &eax, &ecx);
	}
	return eax;
}

/* The third callback GameSessionRun hands GameLoopRun (GameLoopRun runs it once a frame, with the
   fraction of a tick in 0x23A490, while 0x1B9A3C is set): moves the players' reticles (with the player
   pair's collision flags off while it does) and, while the game is paused (GameIsPaused), runs a loop of
   its own that reads the pads, stops a demo, watches the pads of the players (the "reconnect the
   controller" text 0x7EE), updates the objects and the sound until it is not. It ends with the
   screenshot (ScreenshotSave) when 0x1BC410 is set. */
uint32_t GameSessionFrame(uint32_t edx, uint32_t ebp)
{
	uint32_t active = 0, arg2 = 0, arg2_2 = 0, arg3 = 0, arg5 = 0, buffer = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, list = 0, manager = 0, max_players = 0, message_id = 0, mode = 0, number = 0, object_handle = 0, pad_port = 0, parent = 0, pause_flag = 0, player_handle = 0, port = 0, port_2 = 0, receiver = 0, screen = 0, sender = 0, text = 0, visible = 0;
	uint32_t stack_C = 0;

	eax = SessionOpensWithCinema;
	edi = 0u;
	if (eax == 0u)
	{
		eax = GameIsPaused();
		if (eax != 0u)
		{
			eax = GameIsPaused();
			if (eax == 0u)
			{
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave(edx);
			}
			do
			{
				eax = DemoPlaybackIsActive();
				if (eax != 0u)
				{
					active = edi;
					vcPadRecordSetActive(active);
					active = edi;
					DemoPlaybackSetActive(active);
				}
				vcPadUpdate();
				PadOpenStateChangeNotify(&ignored, &edx_2);
				ecx = PadReconnectText;
				if (ecx == edi)
				{
					eax = GamePauseScreen;
					ecx = eax & 0x3F800u;
					if (ecx == 0xD800u)
					{
						object_handle = eax;
						ebp = MissionFailedVoiceUpdate(ecx, edx_2, ebp, object_handle);
						eax = GamePauseScreen;
					}
					data_size = edi;
					data = edi;
					receiver = eax;
					sender = edi;
					message_id = 0x32CBu;
					arg5 = 0u;
					GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_4, &ignored_2);
					eax = GamePauseScreen;
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored_4, &ignored_2);
					}
					else
						eax = GameObjectLastObject;
					if (eax == edi)
					{
						max_players = edi;
						pad_port = edi;
						pause_flag = edi;
						GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_2);
						GamePauseScreen = edi;
					}
					eax = StringTableGet();
					esi = eax;
					if (Players(0) != edi)
					{
						port = PlayerPorts(0);
						vcPadIsOpen(port, &eax, &ignored_2);
						if (eax == 0u)
						{
							max_players = edi;
							pad_port = PlayerPorts(0);
							pause_flag = 1u;
							GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_2);
							stack_C = PlayerPorts(0) + 1u;
							number = 0x7EEu;
							manager = esi;
							vcStringManagerGetText(manager, number, &eax, &ignored_4, &edx_2);
							format = eax;
							buffer = PadReconnectTextBuffer_VA;
							arg2 = 1u;
							arg3 = stack_C;
							g_edx = edx_2;
							x86_call(crt_sprintf, 0x0001157Du, 4, buffer, format, arg2, arg3);
							mode = 1u;
							arg2_2 = 3u;
							text = PadReconnectTextBuffer_VA;
							parent = edi;
							eax = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
							port_2 = PlayerPorts(0);
							screen = eax;
							PadReconnectText = eax;
							ScreenSetPort(screen, port_2);
						}
					}
					if (Players(1) != edi)
					{
						port = PlayerPorts(1);
						vcPadIsOpen(port, &eax, &ignored_2);
						if (eax == 0u)
						{
							max_players = edi;
							pad_port = PlayerPorts(1);
							pause_flag = 1u;
							GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_2);
							stack_C = PlayerPorts(1) + 1u;
							number = 0x7EEu;
							manager = esi;
							vcStringManagerGetText(manager, number, &eax, &ignored_4, &edx_2);
							format = eax;
							buffer = PadReconnectTextBuffer_VA;
							arg2 = 2u;
							arg3 = stack_C;
							g_edx = edx_2;
							x86_call(crt_sprintf, 0x000115F0u, 4, buffer, format, arg2, arg3);
							mode = 1u;
							arg2_2 = 3u;
							text = PadReconnectTextBuffer_VA;
							parent = edi;
							eax = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
							port_2 = PlayerPorts(1);
							screen = eax;
							PadReconnectText = eax;
							ScreenSetPort(screen, port_2);
						}
					}
				}
				else
				{
					if (ecx != GameObjectLastHandle)
					{
						handle = ecx;
						GameObjectFromHandle(handle, &eax, &ignored_4, &ignored_2);
						ecx = PadReconnectText;
					}
					else
						eax = GameObjectLastObject;
					if (eax == edi)
						PadReconnectText = edi;
					else
					{
						screen = ecx;
						eax = ScreenGetModalResult(screen);
						if (eax != 0u)
						{
							screen = PadReconnectText;
							ScreenClose(screen, &ignored_4, &ignored_2);
							if (GamePauseScreen != edi)
								PadReconnectText = edi;
							else
							{
								max_players = edi;
								pad_port = edi;
								pause_flag = edi;
								GameSetPaused(pause_flag, pad_port, max_players, &ignored, &ignored_2);
								PadReconnectText = edi;
							}
						}
					}
				}
				GameObjectsUpdate(&ignored, &ignored_4, &ignored_2);
				if (Players(0) != edi)
				{
					eax = LevelGetCurrent();
					if (eax != 0x3Au && (uint32_t)GameLoopExit == edi)
					{
						player_handle = Players(0);
						PlayerRenderView(player_handle, &ignored, &ignored_2, &ebp);
						eax = Players(1);
						if (eax != edi)
						{
							player_handle = eax;
							PlayerRenderView(player_handle, &ignored, &ignored_2, &ebp);
						}
					}
				}
				SoundUpdate(&ignored, &ignored_2);
				QuadtreeRefreshObjects(&ignored, &edx);
				eax = GameIsPaused();
			} while (eax != 0u);
		}
		else
		{
			eax = Players(0);
			if (eax == edi)
			{
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave(edx);
			}
			if ((uint32_t)CinemaSkipping != edi)
			{
				player_handle = eax;
				PlayerRenderView(player_handle, &eax, &edx, &ignored_3);
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave(edx);
			}
			visible = edi;
			list = FirstPlayerSniperModels_VA;
			SniperModelsSetVisible(list, visible, &ignored, &ignored_2);
			player_handle = Players(0);
			PlayerRenderView(player_handle, &ignored, &edx, &ignored_3);
			visible = 1u;
			list = FirstPlayerSniperModels_VA;
			SniperModelsSetVisible(list, visible, &ignored, &edx);
			eax = Players(1);
			if (eax != edi)
			{
				visible = edi;
				list = SecondPlayerSniperModels_VA;
				SniperModelsSetVisible(list, visible, &ignored, &ignored_2);
				player_handle = Players(1);
				PlayerRenderView(player_handle, &ignored, &edx, &ignored_3);
				visible = 1u;
				list = SecondPlayerSniperModels_VA;
				SniperModelsSetVisible(list, visible, &eax, &edx);
			}
		}
	}
	else if (vcGameTime > 0x3E9u)
		SessionOpensWithCinema = edi;
	if ((uint32_t)ScreenshotEveryFrame == edi)
		return eax;
	return ScreenshotSave(edx);
}

/* Clears the quit flag GameMain's loop runs until (0x1BC468). */
void GameQuitClear(void)
{
	GameQuitRequested = 0u;
}

/* Sets up a match (pad vibration off, TimedEventPoolsReset, TargetListBuild, level/player/viewport
   setup, LevelAIInitialize) then runs GameLoopRun, and afterwards tears it down with
   ScreenShowCenteredMessage, vcPadRumbleStopAll, vcPadPlaybackClose, SpeechStreamClose,
   SoundSystemReset, AwardCheckUnlocks, GameObjectsDestroyAll, ObjectiveListReset and TimerTableReset. */
uint32_t GameSessionRun(void)
{
	uint32_t action = 0, active = 0, disabled = 0, eax = 0, edx = 0, enabled = 0, esi = 0, frame_callback = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, interpolate_callback = 0, level_handle = 0, level_index = 0, mode = 0, object_handle = 0, on = 0, player_count = 0, screen = 0, text = 0, update_callback = 0, view = 0, visible = 0;

	esi = 0u;
	enabled = 0u;
	GameQuitRequested = 0u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	TimedEventPoolsReset();
	TargetListBuild(&ignored, &ignored_3);
	eax = LevelGetCurrent();
	level_index = eax;
	eax = LevelGetFlags(level_index);
	if ((eax & 0x80u) == 0u)
	{
		ControllerItemsDisabledClear();
		disabled = 1u;
		PlayerControlsOnSet(disabled);
	}
	else
	{
		x86_rep_stos32(ControllerItemsDisabled_VA, 1u, 0xCu);
		disabled = esi;
		PlayerControlsOnSet(disabled);
	}
	screen = esi;
	MenuScreenSetCurrent(screen);
	eax = PlayerCount;
	CinemaSkipping = esi;
	MissionCompleted = esi;
	HUDVisible = 1u;
	VersusWinner = 0xFFFFFFFFu;
	if (eax != 2u || Players(1) == esi)
	{
		player_count = 1u;
		vcSoundSetPlayerCount(player_count);
	}
	else
	{
		eax = Players(0);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		mode = esi;
		view = eax + 0x50u;
		PlayerCameraSetMode(view, mode);
		eax = Players(1);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		mode = esi;
		view = eax + 0x50u;
		PlayerCameraSetMode(view, mode);
		eax = Players(0);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		visible = esi;
		object_handle = Player_hud(eax);
		HUDScreenSetEnemyTargetVisible(object_handle, visible);
		eax = Players(1);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = GameObjectLastObject;
		visible = esi;
		object_handle = Player_hud(eax);
		HUDScreenSetEnemyTargetVisible(object_handle, visible);
		player_count = 2u;
		vcSoundSetPlayerCount(player_count);
	}
	LevelAIInitialize();
	GameObjectsUpdate(&ignored, &ignored_2, &ignored_3);
	ScreenFamilyClearEntries(&ignored, &ignored_4);
	VersusFogSet();
	PlayerShotStatsReset();
	edx = LevelInPlay;
	action = 0xFFFFFFFFu;
	level_handle = edx;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx);
	enabled = VibrationOn;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	x86_call(vcRandomReset_entry, 0x0001182Cu, 0);
	active = 1u;
	vcPadPlaybackSetActive(active);
	active = 1u;
	vcPadRecordSetActive(active);
	eax = CinemaNodeAnyAutoStart();
	interpolate_callback = 0x11370u;
	frame_callback = 0x11300u;
	update_callback = 0x11080u;
	SessionOpensWithCinema = eax;
	GameLoopExit = esi;
	GameLoopRun(update_callback, frame_callback, interpolate_callback, &ignored, &ignored_3);
	text = esi;
	ScreenShowCenteredMessage(text, &ignored, &edx, &esi);
	vcPadRumbleStopAll(&ignored, &edx);
	vcPadPlaybackClose(&ignored, &edx);
	on = esi;
	GameplayLevelSetOn(on);
	MissionTime = vcGameTime;
	ControllerItemsDisabledClear();
	SpeechStreamClose(&ignored, &edx);
	edx = LevelInPlay;
	action = 0xFFFFFFFEu;
	level_handle = edx;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx);
	SoundSystemReset(edx);
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, &ignored_4);
	AwardCheckUnlocks();
	handle = LevelInPlay;
	x86_call(vcObjectRelease_entry, 0x000118B7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	LevelInPlay = esi;
	GameObjectsDestroyAll();
	GameObjectClearQueue();
	Players(1) = esi;
	Players(0) = esi;
	ObjectiveListReset();
	return TimerTableReset();
}

/* Makes the name of the next screenshot ("\Screen%05d.tga", the first number whose file does not exist
   and then one more each time) and hands it to DoNothing: the capture itself is not in the shipped game. */
uint32_t ScreenshotSave(uint32_t edx)
{
	uint32_t arg2 = 0, buffer = 0, eax = 0, edx_2 = 0, esi = 0, format = 0, frame = 0, name = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	eax = ScreenshotNumber;
	esi = 0u;
	if (eax != 0xFFFFFFFFu)
	{
		eax++;
		arg2 = eax;
		format = ScreenshotFileNameFormat_VA;
		buffer = frame;
		ScreenshotNumber = eax;
		g_edx = edx;
		eax = x86_call(crt_sprintf, 0x000124B4u, 3, buffer, format, arg2);
		DoNothing();
		g_esp = g_esp + 0x100u;
		return eax;
	}
	arg2 = esi;
	format = ScreenshotFileNameFormat_VA;
	buffer = frame;
	g_edx = edx;
	x86_call(crt_sprintf, 0x00012463u, 3, buffer, format, arg2);
	name = frame;
	eax = x86_call(vcFileExists_entry, 0x0001246Du, 1, name);
	if (eax != 0u)
	{
		do
		{
			esi++;
			arg2 = esi;
			edx_2 = frame;
			format = ScreenshotFileNameFormat_VA;
			buffer = edx_2;
			g_edx = edx_2;
			x86_call(crt_sprintf, 0x00012485u, 3, buffer, format, arg2);
			name = frame;
			eax = x86_call(vcFileExists_entry, 0x0001248Fu, 1, name);
		} while (eax != 0u);
	}
	ScreenshotNumber = esi;
	DoNothing();
	g_esp = g_esp + 0x100u;
	return eax;
}

/* Walks the objects of GameObjectFamilies(2), skips those whose vcSceneObjectGetFlags lack bit 0x10, and
   for each GameObjectFromHandle whose position is within the caller's inner/outer radii sends a
   GameObjectSendMessage with message 0xF001 carrying the handle, position, normalized direction and a
   radius-falloff value (probably area/explosion damage). */
uint32_t GameObjectsSendRadialMessage(uint32_t attacker_handle, uint32_t attacker, uint32_t center, uint32_t damage, uint32_t inner_radius, uint32_t outer_radius, uint32_t skip_handles, uint32_t skip_count, uint32_t line_of_sight)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, filter = 0, frame = 0, handle = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, ray = 0, receiver = 0, sender = 0;
	uint32_t stack_BC = 0, saved_esi = 0, stack_C4 = 0, stack_1FFFE4 = 0, saved_outer_radius = 0, saved_inner_radius = 0, saved_damage = 0, saved_center = 0, saved_attacker = 0, saved_attacker_handle = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	saved_attacker_handle = attacker_handle;
	saved_attacker = attacker;
	saved_center = center;
	saved_damage = damage;
	saved_inner_radius = inner_radius;
	saved_outer_radius = outer_radius;
	stack_1FFFE4 = skip_count;
	ebx = 0u;
	esi = GameObjectFamilies(2);
	eax = 0u;
	x86_rep_stos32(frame + 0x58u, 0u, 0xAu);
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = 0u;
	MEM32(frame + 0x2Cu) = 0u;
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 0x34u) = 0u;
	MEM32(frame + 0x38u) = 0u;
	MEM32(frame + 0x3Cu) = 0u;
	MEM32(frame + 0x40u) = 0u;
	MEM32(frame + 0x44u) = 0u;
	MEM32(frame + 0x48u) = 0u;
	MEM32(frame + 0x4Cu) = 0u;
	MEM32(frame + 0x58u) = 0x20u;
	t1 = MEM32(esi + 0x20Cu);
	MEM32(frame + 0x54u) = 0u;
	if ((int32_t)t1 <= 0)
	{
		g_esp = g_esp + 0xA8u;
		return eax;
	}
	MEM32(frame + 0x84u) = 0x10u;
	do
	{
		ecx = MEM32(MEM32(frame + 0x84u) + esi);
		MEM32(frame + 4u) = ecx;
		if (ecx != ebx)
		{
			eax = MEM32(ecx + 0x28u);
			edx = 0u;
			MEM32(frame) = eax;
			MEM32(frame + 0x50u) = 0u;
			if ((int32_t)ebx < (int32_t)eax)
			{
				for (;;)
				{
					esi = MEM32((MEM32(ecx) + 0x1Cu) * edx + MEM32(ecx + 0x24u));
					MEM32(frame + 0xA0u) = esi;
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							MEM32(frame + 0x8Cu) = eax;
							edi = eax;
						}
						else
						{
							edi = GameObjectLastObject;
							MEM32(frame + 0x8Cu) = edi;
						}
						eax = ((int32_t)esi >> 11) & 0x7Fu;
						MEM32(frame + 0x9Cu) = ebx;
						if ((int32_t)eax >= 0x46 && (int32_t)eax <= 0x4D)
							MEM32(frame + 0x9Cu) = 1u;
						handle = MEM32(edi + 0x194u);
						eax = x86_call(vcSceneObjectGetFlags_entry, 0x0001B4D8u, 1, handle);
						if ((eax & 0x10u) == 0u)
						{
							ebx = stack_1FFFE4;
							eax = 0u;
							if ((int32_t)ebx > 0)
							{
								edx = ebx - 1u;
								do
								{
									edi = skip_handles + eax * 4u;
									if (esi == MEM32(edi))
									{
										MEM32(frame + 0x9Cu) = 1u;
										if ((int32_t)eax < (int32_t)edx)
										{
											x86_rep_movs32(edi, edi + 4u, edx - eax);
											esi = MEM32(frame + 0xA0u);
										}
										eax = ebx;
										edx--;
										ebx--;
									}
									eax++;
								} while ((int32_t)eax < (int32_t)ebx);
								edi = MEM32(frame + 0x8Cu);
								stack_1FFFE4 = ebx;
							}
							if (MEM32(frame + 0x9Cu) == 0u)
							{
								MEM32(frame + 0x9Cu) = edi + 8u;
								if (line_of_sight != 1u)
								{
									MEM32(frame + 0xA0u) = frame + 0x90u;
									ebx = MEM32(frame + 0x9Cu);
									ecx = saved_center;
									eax = MEM32(frame + 0xA0u);
									f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
									t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
									MEMF(eax + 4u) = (float)f1;
									MEMF(eax + 8u) = (float)t2;
									MEM32(frame + 0xA0u) = frame + 0x90u;
									ebx = MEM32(frame + 0xA0u);
									t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
									f0 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
									if (!(0.0f >= f0))
									{
										f0 = x87_round(sqrt(f0));
										f1 = x87_round(1.0 / f0);
										f3 = f1;
										t4 = x87_round(FLOAT_AT(ebx + 8u) * f3);
										t5 = x87_round(FLOAT_AT(ebx + 4u) * f1);
										t6 = x87_round(f3 * FLOAT_AT(ebx));
										MEMF(ebx + 8u) = (float)t4;
										MEMF(ebx + 4u) = (float)t5;
										MEMF(ebx) = (float)t6;
										MEMF(frame + 0x88u) = (float)f0;
									}
									else
										MEMF(frame + 0x88u) = (float)f0;
									if (FLOAT_AT(frame + 0x88u) <= x87_float(saved_outer_radius))
									{
										if (!(FLOAT_AT(frame + 0x88u) <= x87_float(saved_inner_radius)))
											MEMF(frame + 0x60u) = (float)x87_round(x87_round(1.0 - x87_round(x87_round(FLOAT_AT(frame + 0x88u) - x87_float(saved_inner_radius)) / x87_round(x87_float(saved_outer_radius) - x87_float(saved_inner_radius)))) * x87_float(saved_damage));
										else
											MEM32(frame + 0x60u) = saved_damage;
										ecx = MEM32(MEM32(frame + 0x8Cu) + 0x194u);
										eax = saved_center;
										MEM32(frame + 0x68u) = MEM32(eax);
										edx = MEM32(eax + 4u);
										eax = MEM32(eax + 8u);
										MEM32(frame + 0x6Cu) = edx;
										stack_BC = frame + 0x58u;
										MEM32(frame + 0x64u) = ecx;
										ecx = saved_attacker_handle;
										saved_esi = esi;
										MEM32(frame + 0x5Cu) = ecx;
										MEM32(frame + 0x70u) = eax;
										stack_C4 = ecx;
										message_id = 0xF001u;
										MEMF(frame + 0x74u) = (float)-FLOAT_AT(frame + 0x90u);
										MEMF(frame + 0x78u) = (float)-FLOAT_AT(frame + 0x94u);
										MEMF(frame + 0x7Cu) = (float)-FLOAT_AT(frame + 0x98u);
										sender = stack_C4;
										receiver = saved_esi;
										data = stack_BC;
										data_size = 0x28u;
										arg5 = 0u;
										GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
									}
								}
								else
								{
									MEM32(frame + 0xA0u) = frame + 0x90u;
									ebx = MEM32(frame + 0x9Cu);
									ecx = saved_center;
									eax = MEM32(frame + 0xA0u);
									f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
									t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
									MEMF(eax + 4u) = (float)f1;
									MEMF(eax + 8u) = (float)t7;
									MEM32(frame + 0xA0u) = frame + 0x90u;
									ebx = MEM32(frame + 0xA0u);
									t8 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
									f0 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
									if (!(0.0f >= f0))
									{
										f0 = x87_round(sqrt(f0));
										f1 = x87_round(1.0 / f0);
										f3 = f1;
										t9 = x87_round(FLOAT_AT(ebx + 8u) * f3);
										t10 = x87_round(FLOAT_AT(ebx + 4u) * f1);
										t11 = x87_round(f3 * FLOAT_AT(ebx));
										MEMF(ebx + 8u) = (float)t9;
										MEMF(ebx + 4u) = (float)t10;
										MEMF(ebx) = (float)t11;
										MEMF(frame + 0x80u) = (float)f0;
									}
									else
										MEMF(frame + 0x80u) = (float)f0;
									if (x87_round(x87_float(saved_outer_radius) * 1e+01) >= FLOAT_AT(frame + 0x80u))
									{
										eax = saved_center;
										f0 = FLOAT_AT(frame + 0x80u);
										ecx = MEM32(eax);
										edx = MEM32(eax + 4u);
										MEM32(frame + 0x10u) = MEM32(eax + 8u);
										MEM32(frame + 0x1Cu) = MEM32(frame + 0x98u);
										MEM32(frame + 8u) = ecx;
										ecx = MEM32(frame + 0x90u);
										MEM32(frame + 0xCu) = edx;
										edx = MEM32(frame + 0x94u);
										MEM32(frame + 0x14u) = ecx;
										MEM32(frame + 0x18u) = edx;
										if (!(f0 < x87_float(saved_outer_radius)))
											MEM32(frame + 0x20u) = saved_outer_radius;
										else
											MEM32(frame + 0x20u) = MEM32(frame + 0x80u);
										eax = saved_attacker;
										if (eax == 0u)
											MEM32(frame + 0x24u) = 0u;
										else
											MEM32(frame + 0x24u) = MEM32(eax + 0x194u);
										hit = frame + 0x24u;
										filter = 0u;
										ray = frame + 8u;
										MEM32(frame + 0x2Cu) = 0xF00u;
										SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
										if (eax != 0u)
										{
											handle = MEM32(frame + 0x30u);
											eax = x86_call(vcSceneObjectGetUser_entry, 0x0001B65Bu, 1, handle);
											if (eax == esi)
											{
												if (!(FLOAT_AT(frame + 0x34u) <= x87_float(saved_inner_radius)))
													MEMF(frame + 0x60u) = (float)x87_round(x87_round(1.0 - x87_round(x87_round(FLOAT_AT(frame + 0x34u) - x87_float(saved_inner_radius)) / x87_round(x87_float(saved_outer_radius) - x87_float(saved_inner_radius)))) * x87_float(saved_damage));
												else
													MEM32(frame + 0x60u) = saved_damage;
												ecx = MEM32(frame + 0x44u);
												eax = saved_attacker_handle;
												MEM32(frame + 0x64u) = MEM32(frame + 0x30u);
												MEM32(frame + 0x6Cu) = MEM32(frame + 0x48u);
												stack_BC = frame + 0x58u;
												MEM32(frame + 0x68u) = ecx;
												ecx = MEM32(frame + 0x4Cu);
												saved_esi = esi;
												MEM32(frame + 0x5Cu) = eax;
												MEM32(frame + 0x70u) = ecx;
												stack_C4 = eax;
												message_id = 0xF001u;
												MEMF(frame + 0x74u) = (float)-FLOAT_AT(frame + 0x90u);
												MEMF(frame + 0x78u) = (float)-FLOAT_AT(frame + 0x94u);
												MEMF(frame + 0x7Cu) = (float)-FLOAT_AT(frame + 0x98u);
												sender = stack_C4;
												receiver = saved_esi;
												data = stack_BC;
												data_size = 0x28u;
												arg5 = 0u;
												GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
											}
										}
									}
								}
							}
						}
					}
					eax = MEM32(frame);
					ebx = 0u;
					edx = MEM32(frame + 0x50u) + 1u;
					MEM32(frame + 0x50u) = edx;
					if ((int32_t)eax <= (int32_t)edx)
						break;
					ecx = MEM32(frame + 4u);
				}
				esi = GameObjectFamilies(2);
			}
		}
		ecx = MEM32(esi + 0x20Cu);
		edx = MEM32(frame + 0x84u) + 4u;
		eax = MEM32(frame + 0x54u) + 1u;
		MEM32(frame + 0x54u) = eax;
		MEM32(frame + 0x84u) = edx;
	} while ((int32_t)eax < (int32_t)ecx);
	g_esp = g_esp + 0xA8u;
	return eax;
}

/* Brings the objects up to vcGameTime: goes over each type's ring of objects alive, freeing the
   destroyed ones' entries; for each one not paused, nor its type, counts its timer down and sends it the
   timer message (0xFFFB) when it runs out, runs its update with the time elapsed (in milliseconds and in
   seconds) and does its change of state. Then delivers the queued messages. */
void GameObjectsUpdate(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t eax_2 = 0, ebx = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, data = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, entry_pointer = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message = 0, type_record = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	eax = vcGameTime;
	edx = GameObjectTime;
	t1 = eax;
	ecx = t1 - edx;
	MEM32(frame + 4u) = ecx;
	if (t1 == edx)
	{
		g_esp = g_esp + 0x2Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	MEM32(frame + 0x14u) = ecx;
	f0 = (double)(int32_t)MEM32(frame + 0x14u);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = 0u;
	edx = GameObjectFamilies_VA + 0x4u;
	GameObjectTime = eax;
	MEMF(frame + 0x14u) = (float)x87_round(f0 * 0.001f);
	MEM16(frame + 0x28u) = 0u;
	MEM32(frame + 0x24u) = eax;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x18u) = 0xFFFBu;
	MEM32(frame + 0x10u) = GameObjectFamilies_VA + 0x4u;
	for (;;)
	{
		eax = MEM32(edx);
		stack = eax + 0x10u;
		if (eax != ecx)
		{
			t2 = MEM32(eax + 0x20Cu);
			MEM32(frame + 0xCu) = ecx;
			if ((int32_t)ecx < (int32_t)t2)
			{
				do
				{
					ebp = MEM32(stack);
					if (ebp != 0u)
					{
						ecx = MEM32(ebp + 0x34u);
						eax_2 = MEM16(ebp + 0x32u);
						if ((int32_t)ecx > 0)
						{
							MEM32(frame + 8u) = ecx;
							do
							{
								edx = MEM32(ebp + 0x24u);
								esi = (MEM32(ebp) + 0x1Cu) * (int16_t)eax_2;
								eax = MEM32(esi + edx);
								ebx = MEM16(esi + edx + 0x14u);
								esi += edx;
								MEM32(frame) = esi;
								if ((eax & 0x7F800000u) != 0u)
								{
									if ((MEM8(ebp + 0x20u) & 2u) == 0u)
									{
										edi = esi + 0x1Cu;
										if ((MEM8(esi + 0x10u) & 2u) == 0u)
										{
											eax = MEM32(esi + 0x18u);
											if ((int32_t)eax >= 0)
											{
												eax -= MEM32(frame + 4u);
												MEM32(esi + 0x18u) = eax;
												if ((int32_t)eax <= 0)
												{
													data = 0u;
													message = frame + 0x18u;
													MEM32(esi + 0x18u) = 0xFFFFFFFFu;
													entry_pointer = frame;
													type_record = ebp;
													MEM32(frame + 0x20u) = MEM32(esi);
													GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, &ignored_2, &ignored_3);
													esi = MEM32(frame);
												}
											}
											eax = MEM32(esi + 8u);
											if (eax != 0u)
											{
												arg4 = MEM32(frame + 0x14u);
												arg3 = MEM32(frame + 4u);
												arg2 = GameObjectTime;
												arg1 = edi;
												arg0 = esi;
												x86_icall(eax, 0x0001DAD3u, 0x0001DAD5u, 5, arg0, arg1, arg2, arg3, arg4);
												if ((MEM8(esi + 0x10u) & 1u) != 0u)
													GameObjectChangeState(esi, edi, &ignored_2, &ignored_3);
											}
										}
									}
								}
								else
									GameObjectEntryFree(eax);
								t3 = MEM32(frame + 8u);
								eax_2 = (uint16_t)ebx;
								MEM32(frame + 8u) = t3 - 1u;
							} while (t3 != 1u);
							edx = MEM32(frame + 0x10u);
						}
					}
					ecx = MEM32(edx);
					esi = MEM32(ecx + 0x20Cu);
					eax = MEM32(frame + 0xCu) + 1u;
					MEM32(frame + 0xCu) = eax;
					stack = stack + 4u;
				} while ((int32_t)eax < (int32_t)esi);
			}
		}
		edx += 4u;
		MEM32(frame + 0x10u) = edx;
		if ((int32_t)edx >= 0x2B5E00)
			break;
		ecx = 0u;
	}
	g_esp = g_esp + 0x2Cu;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_edx = edx;
	GameObjectDeliverQueued(p_eax, p_ecx, p_edx);
}

/* Starts the objects: GameObjectTime from vcGameTime, no families. */
void GameObjectsInit(void)
{
	GameObjectTime = vcGameTime;
	x86_rep_stos32(GameObjectFamilies_VA, 0u, 0x20u);
}

/* Destroys every object, forced, freeing their entries, and calls each type's all_destroyed after;
   GameObjectTime and vcGameTime back to 0. */
uint32_t GameObjectsDestroyAll(void)
{
	uint16_t eax_2 = 0, ebx = 0;
	uint32_t data = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, entry_pointer = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message = 0, type_record = 0;
	uint32_t stack_2C = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	ebp = 0u;
	ecx = GameObjectFamilies_VA + 0x4u;
	vcGameTime = 0u;
	GameObjectTime = 0u;
	MEM32(frame + 0xCu) = GameObjectFamilies_VA + 0x4u;
	do
	{
		eax = MEM32(ecx);
		stack_2C = eax + 0x10u;
		if (eax != ebp)
		{
			MEM32(frame + 8u) = 0x7Fu;
			do
			{
				edi = MEM32(stack_2C);
				if (edi != ebp)
				{
					ecx = MEM32(edi + 0x34u);
					eax_2 = MEM16(edi + 0x32u);
					if ((int32_t)ebp < (int32_t)ecx)
					{
						MEM32(frame + 4u) = ecx;
						do
						{
							edx = MEM32(edi + 0x24u);
							esi = (MEM32(edi) + 0x1Cu) * (int16_t)eax_2;
							ebx = MEM16(esi + edx + 0x14u);
							esi += edx;
							MEM32(frame + 0x10u) = 1u;
							t1 = MEM32(esi) & 0x7F800000u;
							eax = esi;
							MEM32(frame) = eax;
							if (t1 != 0u)
							{
								if (MEM32(esi + 4u) != ebp)
								{
									eax = MEM32(esi);
									MEM32(frame + 0x20u) = GameObjectTime;
									data = frame + 0x10u;
									MEM32(frame + 0x1Cu) = eax;
									message = frame + 0x14u;
									entry_pointer = frame;
									MEM16(frame + 0x24u) = ebp;
									MEM32(frame + 0x14u) = 0xFFFAu;
									MEM32(frame + 0x18u) = ebp;
									type_record = edi;
									MEM16(esi + 0xCu) = 0x7FFFu;
									GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, &ignored_2, &ignored_3);
									eax = MEM32(frame);
								}
								if (MEM32(eax) == GameObjectLastHandle)
								{
									GameObjectLastHandle = ebp;
									GameObjectLastObject = ebp;
								}
								MEM32(eax) = MEM32(eax) & 0x807FFFFFu;
							}
							eax = MEM32(esi);
							GameObjectEntryFree(eax);
							t2 = MEM32(frame + 4u);
							eax_2 = (uint16_t)ebx;
							MEM32(frame + 4u) = t2 - 1u;
						} while (t2 != 1u);
					}
					edi = MEM32(edi + 0x14u);
					if (edi != ebp)
						x86_icall(edi, 0x0001E2DFu, 0x0001E2E1u, 0);
				}
				t3 = MEM32(frame + 8u);
				eax = t3 - 1u;
				stack_2C = stack_2C + 4u;
				MEM32(frame + 8u) = eax;
			} while (t3 != 1u);
			ecx = MEM32(frame + 0xCu);
		}
		ecx += 4u;
		MEM32(frame + 0xCu) = ecx;
	} while ((int32_t)ecx < 0x2B5E00);
	g_esp = g_esp + 0x28u;
	return eax;
}

/* Frees every entry of every type, alive or free (GameObjectEntryDestruct), and every pool, and forgets
   the families. */
uint32_t GameObjectsShutdown(uint32_t edx)
{
	uint16_t eax_2 = 0, edi = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	eax = GameObjectFamilies_VA + 0x4u;
	stack = GameObjectFamilies_VA + 0x4u;
	do
	{
		if (MEM32(eax) != 0u)
		{
			ebp = 0x10u;
			do
			{
				esi = MEM32(MEM32(eax) + ebp);
				if (esi != 0u)
				{
					ebx = MEM32(esi + 0x34u);
					eax_2 = MEM16(esi + 0x32u);
					if ((int32_t)ebx > 0)
					{
						do
						{
							ecx = (MEM32(esi) + 0x1Cu) * (int16_t)eax_2;
							edx_2 = MEM32(esi + 0x24u);
							edi = MEM16(ecx + edx_2 + 0x14u);
							ecx += edx_2;
							edx = GameObjectEntryDestruct(ecx);
							t1 = ebx;
							ebx = t1 - 1u;
							eax_2 = (uint16_t)edi;
						} while (t1 != 1u);
					}
					eax_2 = MEM16(esi + 0x30u);
					if (eax_2 != 0xFFFFu)
					{
						do
						{
							edx_2 = MEM32(esi + 0x24u);
							ecx = (MEM32(esi) + 0x1Cu) * (int16_t)eax_2;
							edi = MEM16(ecx + edx_2 + 0x14u);
							ecx += edx_2;
							edx = GameObjectEntryDestruct(ecx);
							eax_2 = (uint16_t)edi;
						} while (edi != 0xFFFFu);
					}
				}
				eax = stack;
				ebp += 4u;
			} while ((int32_t)ebp < 0x20C);
		}
		eax += 4u;
		stack = eax;
	} while ((int32_t)eax < 0x2B5E00);
	edi_2 = GameObjectFamilies_VA;
	do
	{
		esi = 0x10u;
		do
		{
			eax = MEM32(edi_2);
			if (eax != 0u)
			{
				eax = MEM32(eax + esi);
				if (eax != 0u)
				{
					ptr = MEM32(eax + 0x24u);
					g_edx = edx;
					x86_call(crt_free, 0x0001E4ABu, 1, ptr);
					ignored = g_eax;
					ignored_2 = g_ecx;
					edx = g_edx;
				}
			}
			esi += 4u;
		} while ((int32_t)esi < 0x20C);
		edi_2 += 4u;
	} while ((int32_t)edi_2 < 0x2B5E00);
	eax = 0u;
	x86_rep_stos32(GameObjectFamilies_VA, 0u, 0x20u);
	return eax;
}

/* Unloads every family in use (GameObjectUnloadFamily); GameObjectTime and vcGameTime back to 0. */
uint32_t GameObjectsUnloadAll(uint32_t edx)
{
	uint32_t eax = 0, esi = 0, family = 0;

	vcGameTime = 0u;
	GameObjectTime = 0u;
	esi = 1u;
	do
	{
		eax = GameObjectFamilies(esi);
		if (eax != 0u && (int32_t)MEM32(eax + 0x214u) > 0)
		{
			family = esi;
			GameObjectUnloadFamily(family, &eax, &edx);
		}
		esi++;
	} while ((int32_t)esi < 0x20);
	return eax;
}

/* Returns the game object handle stored at 0x1E61E0, which callers compare with GameObjectLastHandle and
   pass to GameObjectFromHandle. */
uint32_t GameRootHandleGet(void)
{
	uint32_t eax = 0;

	eax = GameRootScreen;
	return eax;
}

/* Initializes input, pads, game objects and random state by calling vcPadUpdate, GameObjectsUpdate,
   vcRandomReset and related setup functions. */
uint32_t GameStart(uint32_t edi)
{
	uint32_t action = 0, active = 0, eax = 0, edx = 0, enabled = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_handle = 0, name = 0, player_index = 0, screen = 0, two_players = 0;

	eax = LevelHasTwoPlayerStandIns();
	enabled = 0u;
	esi = eax;
	GameQuitRequested = 0u;
	HUDVisible = 0u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	vcPadUpdate();
	TimedEventPoolsReset();
	name = OpeningCameraName_VA;
	eax = NodeFindByName(name);
	OpeningCameraNode = eax;
	TargetListBuild(&ignored, &ignored_3);
	two_players = esi;
	player_index = 0u;
	PlayerSetupUnit(player_index, two_players);
	two_players = esi;
	player_index = 1u;
	PlayerSetupUnit(player_index, two_players);
	screen = 0u;
	MenuScreenSetCurrent(screen);
	LevelAIInitialize();
	GameObjectsUpdate(&ignored, &ignored_2, &edx);
	ScreenFamilyClearEntries(&ignored, &edi);
	action = 0xFFFFFFFFu;
	level_handle = LevelInPlay;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx);
	x86_call(vcRandomReset_entry, 0x0001FED9u, 0);
	active = 1u;
	vcPadPlaybackSetActive(active);
	return edi;
}

/* When VibrationOn is set it disables vibration with vcPadSetVibrationEnabled, then destroys the media
   stream, stops the level music with LevelMusicPlayAction, resets the sound with SoundSystemReset and
   SoundUpdate, destroys all game objects with GameObjectsDestroyAll and GameObjectClearQueue, and clears
   the players, ObjectiveListReset and TimerTableReset before GameRun returns. */
uint32_t GameSessionShutdown(uint32_t edx, uint32_t edi)
{
	uint32_t action = 0, enabled = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_handle = 0, on = 0;

	if ((uint32_t)VibrationOn != 0u)
	{
		enabled = 1u;
		vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &edx);
	}
	vcPadPlaybackClose(&ignored, &edx);
	on = 0u;
	GameplayLevelSetOn(on);
	action = 0xFFFFFFFEu;
	level_handle = LevelInPlay;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx);
	SoundSystemReset(edx);
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, &edi);
	handle = LevelInPlay;
	x86_call(vcObjectRelease_entry, 0x0001FF37u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	LevelInPlay = 0u;
	GameObjectsDestroyAll();
	GameObjectClearQueue();
	Players(1) = 0u;
	Players(0) = 0u;
	ObjectiveListReset();
	TimerTableReset();
	return edi;
}

/* Runs one game frame: calls vcPadUpdate, then GameObjectsUpdate, sends GameObjectSendMessage 0x32CB to
   the global game object (0x1E61E0) when it has flag bit 0x14, and calls vcObjectReleaseQueued. */
uint32_t GameFrameUpdate(void)
{
	uint32_t angle_delta = 0, angles = 0, arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi = 0, frame = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, message_id = 0, object_handle = 0, pitch = 0, placed_handle = 0, player_handle = 0, position = 0, receiver = 0, roll = 0, sender = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_2);
	if (Players(0) == 0u)
		GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
	else
	{
		eax = GameplayLevelIsOn();
		if (eax == 0u)
			GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
		else
		{
			player_handle = Players(0);
			PlayerReadPad(player_handle);
			EntityAIPoolUpdate();
			TimerUpdateAll();
			GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
			TimedEventsSetTime();
		}
	}
	eax = GameRootScreen;
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
			esi = eax;
			eax = GameRootScreen;
		}
		else
			esi = GameObjectLastObject;
		data_size = 0u;
		data = 0u;
		receiver = eax;
		sender = 0u;
		message_id = 0x32CBu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_3, &ignored_2);
		eax = 1u;
		if ((1u & MEM8(Screen_flags_VA(esi))) != 0u)
			GameLoopExit = eax;
	}
	x86_call(vcObjectReleaseQueued_entry, 0x0002000Cu, 0);
	ignored_2 = g_edx;
	if (Players(0) != 0u)
	{
		eax = GameplayLevelIsOn();
		if (eax != 0u)
		{
			player_handle = Players(0);
			PlayerCameraUpdateByHandle(player_handle);
			ecx = OpeningCameraNode;
			if (ecx == 0u)
			{
				g_esp = g_esp + 0x24u;
				QuadtreeRefreshObjects(&eax, &ignored_2);
				return eax;
			}
			eax = Players(0);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				ecx = OpeningCameraNode;
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
			if (ecx != GameObjectLastHandle)
			{
				handle = ecx;
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (esi != 0u && eax != 0u)
			{
				eax = PlayerView_camera(Player_view_VA(esi));
				if (eax != 0u)
				{
					roll = frame + 8u;
					pitch = frame + 4u;
					heading = frame;
					matrix = eax + 0xCu;
					MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
					position = frame + 0x18u;
					angles = frame + 0xCu;
					object_handle = OpeningCameraNode;
					NodeGetPlacement(object_handle, angles, position);
					edx = OpeningCameraNode;
					position = PlayerView_camera(Player_view_VA(esi));
					MEMF(frame) = (float)x87_round(FLOAT_AT(frame) - FLOAT_AT(frame + 0xCu));
					angle_delta = frame;
					placed_handle = edx;
					MEMF(frame + 4u) = (float)x87_round(FLOAT_AT(frame + 4u) - FLOAT_AT(frame + 0x10u));
					MEMF(frame + 8u) = (float)x87_round(FLOAT_AT(frame + 8u) - FLOAT_AT(frame + 0x14u));
					GameObjectSetPlacement(placed_handle, angle_delta, position);
				}
			}
		}
	}
	g_esp = g_esp + 0x24u;
	QuadtreeRefreshObjects(&eax, &ignored_2);
	return eax;
}

/* Calls SoundFadeAndReleaseBuffers to fade and release sound buffers. */
uint32_t SoundShutdown(uint32_t ecx)
{
	uint32_t eax = 0;

	SoundFadeAndReleaseBuffers(&eax, &ecx);
	return eax;
}

/* Processes a game frame: resets and rebuilds the current game object, clears the viewport, sends
   messages 0x32C8, 0x32C9, 0x32CA, updates attached objects for family 11, and calls ScreenShow. */
uint32_t GameFrameProcess(void)
{
	uint8_t draw_flags = 0;
	uint32_t arg0 = 0, arg5 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, data = 0, data_size = 0, depth = 0, draw_view = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, message_id = 0, node_handle = 0, object = 0, object_handle = 0, orientation = 0, orientation_2 = 0, player = 0, player_handle = 0, position = 0, position_2 = 0, receiver = 0, sender = 0, use_flat_color = 0, view = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0;

	eax = GameRootScreen;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
		eax = GameRootScreen;
	}
	else
		esi = GameObjectLastObject;
	if (eax == 0u || esi == 0u)
	{
		GameLoopExit = 1u;
		return eax;
	}
	if ((uint32_t)Screen_port(esi) != 0xFFFFFFFFu)
		PlayerPadCheck();
	eax = Players(0);
	if (eax != 0u)
	{
		player_handle = eax;
		PlayerRenderView(player_handle, &eax, &ignored_2, &ignored_4);
		return eax;
	}
	if ((uint32_t)CameraNodeActive != 0u)
	{
		position = CameraNodeTransform_VA;
		orientation_2 = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		camera = Screen_camera(esi);
		CameraBuildViewProjectionMatrices(camera, orientation_2, position);
		player = 0u;
		position_2 = CameraNodeTransform_VA;
		orientation = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		vcSoundSetListener(orientation, position_2, player, &ignored_3, &ignored_2);
	}
	camera = Screen_camera(esi);
	ObjectListsReset(camera);
	object = Screen_camera(esi);
	SceneBoundsTreeQueueDraws(object);
	camera = Screen_camera(esi);
	CameraSortDrawLists(camera);
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 0u;
	camera = Screen_camera(esi);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored_3, &ignored_2);
	camera = Screen_camera(esi);
	ScreenFrameUpdate(camera);
	data_size = 0u;
	data = 0u;
	receiver = GameRootScreen;
	sender = 0u;
	message_id = 0x32C8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	camera = Screen_camera(esi);
	SkyNodesRender(camera);
	draw_flags = 0u;
	use_flat_color = 0u;
	draw_view = Screen_camera(esi);
	LevelTerrainDraw(draw_view, use_flat_color, draw_flags);
	camera = Screen_camera(esi);
	CameraDrawQueued(camera, &ignored_3, &ignored);
	ecx = Screen_camera(esi);
	camera = ecx;
	WaterNodesUpdateWithThunder(ecx, camera);
	data_size = 0u;
	data = 0u;
	receiver = GameRootScreen;
	sender = 0u;
	message_id = 0x32C9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	camera = Screen_camera(esi);
	ScreenUpdate(camera, &ignored_3, &ignored);
	arg0 = Screen_camera(esi);
	LightingRenderStatesReset(arg0, &ignored_3, &ecx);
	ebx = MEM32(GameObjectFamilies(11) + 0x50u);
	eax = MEM32(ebx + 0x28u);
	ebp = 0u;
	saved_eax = eax;
	if ((int32_t)eax > 0)
	{
		do
		{
			ecx = MEM32(ebx + 0x24u);
			edi = MEM32((MEM32(ebx) + 0x1Cu) * ebp + ecx);
			if ((int32_t)(edi & 0x7F800000u) > 0)
			{
				object_handle = edi;
				GameObjectGetAttachedObject(object_handle, &eax, &ecx);
				node_handle = edi;
				saved_eax_2 = eax;
				WaterNodeGetKind(node_handle, &eax, &ecx);
				if (eax == 2u)
				{
					view = MEM32(esi + 0x10u);
					handle = saved_eax_2;
					LensFlareDraw(handle, view, &ignored_3, &ecx, &esi);
				}
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)saved_eax);
	}
	data_size = 0u;
	data = 0u;
	receiver = GameRootScreen;
	sender = 0u;
	message_id = 0x32CAu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ecx, &ignored_2);
	TextObjectDrawPendingAligned(ignored_3, ecx);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow(&eax, &ignored_2);
	return eax;
}

/* Runs the game on the root screen it is given: keeps its handle in GameRootScreen, clears GameRunResult
   and OpeningCameraNode, starts a session with GameStart when GameplayLevelIsOn, runs GameLoopRun on the
   tables at 0x1FF70, 0x20110 and 0x20120, shuts the session down with GameSessionShutdown when a level
   is on, clears GameRootScreen and returns GameRunResult. */
uint32_t GameRun(uint32_t screen)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, frame_callback = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, interpolate_callback = 0, update_callback = 0;

	esi = screen;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	edi = 0u;
	GameRunResult = 0u;
	GameRootScreen = esi;
	OpeningCameraNode = 0u;
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		edi = GameStart(edi);
	interpolate_callback = 0x20120u;
	frame_callback = 0x20110u;
	update_callback = 0x1FF70u;
	GameLoopExit = edi;
	GameLoopRun(update_callback, frame_callback, interpolate_callback, &ignored, &edx);
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		edi = GameSessionShutdown(edx, edi);
	eax = GameRunResult;
	GameRootScreen = edi;
	return eax;
}

/* Sets the global at 0x1B09B4 to whether the passed object's +4 word equals 3 and, when it does, sends
   message 0x32CA to the object at +0x348 with GameObjectSendMessage. */
void GameFrameUpdateStateFlagAndNotify(uint32_t view)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0;

	eax = view;
	if (eax == 0u)
		return;
	if ((uint32_t)PlayerView_mode(eax) != 3u)
	{
		HudPlainGunAmmoGauge = 1u;
		return;
	}
	HudPlainGunAmmoGauge = 0u;
	eax = PlayerView_sniper_screen(eax);
	if (eax == 0u)
		return;
	data_size = 0u;
	data = 0u;
	receiver = eax;
	sender = 0u;
	message_id = 0x32CAu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3);
}

/* Renders the game frame by clearing the viewport with ScreenClearViewport, rebuilding the object list
   with CameraSortDrawLists, sending messages 0x32C8-0x32CB via GameObjectSendMessage, updating the
   screen with ScreenUpdate, and showing it with ScreenShow, then returns 1. */
uint32_t GameFrameRender(uint32_t ebx, uint32_t screen)
{
	uint8_t draw_flags = 0;
	uint32_t arg0 = 0, arg5 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, data = 0, data_size = 0, depth = 0, draw_view = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, object = 0, orientation = 0, orientation_2 = 0, player = 0, position = 0, position_2 = 0, receiver = 0, sender = 0, source = 0, use_flat_color = 0, view = 0;
	uint32_t saved_ebx = 0, stack_2C = 0;

	ebp = screen;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = 0u;
	if (esi == 0u)
		return ebx;
	if ((uint32_t)CameraNodeActive == 0u)
	{
		eax = Players(0);
		if (eax != 0u)
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			edi = PlayerView_camera(Player_view_VA(eax));
			saved_ebx = ebx;
			source = edi;
			camera = MEM32(esi + 0x10u);
			CameraCopy(camera, source);
			position = edi;
			ebx_2 = edi + 0xCu;
			orientation_2 = ebx_2;
			camera = MEM32(esi + 0x10u);
			CameraBuildViewProjectionMatrices(camera, orientation_2, position);
			player = 0u;
			position_2 = edi;
			orientation = ebx_2;
			vcSoundSetListener(orientation, position_2, player, &ignored_3, &ignored_2);
			eax = Players(0);
			ebx = saved_ebx;
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			edi = eax + 0x50u;
		}
	}
	else
	{
		position = CameraNodeTransform_VA;
		orientation_2 = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		camera = MEM32(esi + 0x10u);
		CameraBuildViewProjectionMatrices(camera, orientation_2, position);
		player = 0u;
		position_2 = CameraNodeTransform_VA;
		orientation = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		vcSoundSetListener(orientation, position_2, player, &ignored_3, &ignored_2);
	}
	camera = MEM32(esi + 0x10u);
	ObjectListsReset(camera);
	object = MEM32(esi + 0x10u);
	SceneBoundsTreeQueueDraws(object);
	camera = MEM32(esi + 0x10u);
	CameraSortDrawLists(camera);
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 1u;
	camera = MEM32(esi + 0x10u);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored_3, &ignored_2);
	camera = MEM32(esi + 0x10u);
	ScreenFrameUpdate(camera);
	data_size = 0u;
	data = 0u;
	receiver = ebp;
	sender = 0u;
	message_id = 0x32C8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	camera = MEM32(esi + 0x10u);
	SkyNodesRender(camera);
	draw_flags = 0u;
	use_flat_color = 0u;
	draw_view = MEM32(esi + 0x10u);
	LevelTerrainDraw(draw_view, use_flat_color, draw_flags);
	camera = MEM32(esi + 0x10u);
	CameraDrawQueued(camera, &ignored_3, &ecx);
	camera = MEM32(esi + 0x10u);
	WaterNodesUpdateWithThunder(ecx, camera);
	data_size = 0u;
	data = 0u;
	receiver = ebp;
	sender = 0u;
	message_id = 0x32C9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	camera = MEM32(esi + 0x10u);
	ScreenUpdate(camera, &ignored_3, &ignored);
	arg0 = MEM32(esi + 0x10u);
	LightingRenderStatesReset(arg0, &ignored_3, &ignored);
	eax = GameAfterRenderCallback;
	if (eax != 0u)
	{
		ecx = GameAfterRenderCallbackArg;
		if (ecx != 0u)
		{
			arg0 = ecx;
			x86_icall(eax, 0x000241E2u, 0x000241E4u, 1, arg0);
		}
	}
	if (edi != 0u)
	{
		view = edi;
		GameFrameUpdateStateFlagAndNotify(view);
	}
	eax = MEM32(esi + 0x20u);
	if (eax != 0u)
	{
		data_size = 0u;
		data = 0u;
		receiver = eax;
		sender = 0u;
		message_id = 0x32CAu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	}
	eax = ConfirmDialogHandleMode1;
	if (eax == 0u)
	{
		eax = ConfirmDialogHandleMode2;
		if (eax == 0u)
		{
			receiver = ebp;
			sender = 0u;
			message_id = 0x32CAu;
			data = 0u;
			data_size = 0u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
			stack_2C = ebp;
		}
		else
		{
			receiver = eax;
			sender = 0u;
			message_id = 0x32CAu;
			data = 0u;
			data_size = 0u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
			stack_2C = ConfirmDialogHandleMode2;
		}
	}
	else
	{
		receiver = eax;
		sender = 0u;
		message_id = 0x32CAu;
		data = 0u;
		data_size = 0u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
		stack_2C = ConfirmDialogHandleMode1;
	}
	sender = 0u;
	message_id = 0x32CBu;
	receiver = stack_2C;
	data = 0u;
	data_size = 0u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow(&ignored_3, &ignored_2);
	SoundUpdate(&ignored_3, &ignored_2);
	eax = GameAfterPresentCallback;
	if (eax != 0u)
		x86_icall(eax, 0x000242A5u, 0x000242A7u, 0);
	return ebx;
}

/* Runs the game frame loop while the object's field 0x164 is zero, calling vcPadUpdate and
   GameFrameRender each iteration and accumulating time in field 0x15C, then calls ScreenClose,
   decrements field 0x168, and returns field 0x164. */
void GameFrameLoopRun(uint32_t modal_screen, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen = 0;
	uint32_t t1 = 0, t2 = 0;

	edi = modal_screen;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
		esi = *p_eax;
	}
	else
		esi = GameObjectLastObject;
	ebp = 0u;
	if ((uint32_t)ConfirmDialogScreen_result(esi) == 0u)
	{
		ebx = 0x21u;
		do
		{
			vcPadUpdate();
			PadOpenStateChangeNotify(&ignored_3, &ignored_2);
			screen = edi;
			ebx = GameFrameRender(ebx, screen);
			ConfirmDialogScreen_clock(esi) += ebx;
		} while ((uint32_t)ConfirmDialogScreen_result(esi) == ebp);
	}
	ebx = ConfirmDialogScreen_result(esi);
	screen = edi;
	ScreenClose(screen, &ignored, p_edx);
	t1 = ConfirmDialogScreen_mode(esi);
	*p_eax = t1 - 1u;
	ConfirmDialogScreen_mode(esi) = ebp;
	if (t1 == 1u)
	{
		ConfirmDialogHandleMode1 = ebp;
		*p_eax = ebx;
		return;
	}
	t2 = *p_eax;
	*p_eax = ebx;
	if (t2 == 1u)
	{
		ConfirmDialogHandleMode2 = ebp;
		GameAfterPresentCallback = ebp;
		return;
	}
	ConfirmDialogHandleMode0 = ebp;
}

/* Sets the function GameFrameRender calls (with the word it is given) once the frame is drawn and before
   the screens' messages: the loading and mission-complete screens draw their own through it. */
void GameFrameSetAfterRenderCallback(uint32_t callback, uint32_t callback_arg)
{
	GameAfterRenderCallback = callback;
	GameAfterRenderCallbackArg = callback_arg;
}

/* Sets the function GameFrameRender calls last, once the frame is shown (ScreenShow) and the sound
   updated; the saved games' screens set it. */
void GameFrameSetAfterPresentCallback(uint32_t callback)
{
	GameAfterPresentCallback = callback;
}

/* Sets the pause flag at 0x1E628C and the max players at 0x1E6290, calls GameObjectPauseFamily for
   families 1 through 11, and restarts or stops sound buffers via SoundSystemRestartBuffers or
   SoundStopAllVoices. */
void GameSetPaused(uint32_t pause_flag, uint32_t pad_port, uint32_t max_players, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t carry = 0;
	uint32_t ebx = 0, esi = 0, family = 0, frame = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, paused = 0, paused_2 = 0, port = 0, release = 0, start_data = 0, start_data_size = 0, to = 0, type = 0;
	uint32_t saved_max_players = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	saved_max_players = max_players;
	ebx = pad_port;
	esi = pause_flag;
	GamePaused = esi;
	GamePausedPort = 4u;
	if (ebx <= 4u)
		GamePausedPort = ebx;
	paused = esi;
	family = 1u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 2u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 3u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 4u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 5u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 6u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 7u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 8u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 9u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 0xAu;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = esi;
	family = 0xBu;
	GameObjectPauseFamily(family, paused, &ignored, p_edx);
	if ((uint32_t)GamePaused == 0u)
	{
		if ((uint32_t)GameLoopExit == 0u)
		{
			release = 0u;
			SoundSystemRestartBuffers(release, &ignored, p_edx);
			LevelMusicResume();
		}
	}
	else
	{
		SoundStopAllVoices(&ignored, p_edx);
		LevelMusicPause(*p_edx);
	}
	paused_2 = esi;
	GameLoopSetMaxTicksPerFrame(paused_2);
	port = ebx;
	vcPadIsOpen(port, p_eax, p_edx);
	if (*p_eax == 0u || esi == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	x86_rep_stos32(frame, 0u, 9u);
	if (PlayerCount <= 1)
	{
		esi = saved_max_players;
		carry = esi != 0u;
		esi = 0u - esi;
		esi = ((esi - esi - carry) & 0x17u) + 4u;
	}
	else
	{
		esi = 0x17u;
		MEM32(frame + 0x20u) = 1u;
	}
	from = vcScreenRect_VA;
	to = frame;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x18u) = ebx;
	x86_call(vcRectCopy_entry, 0x000246EAu, 2, to, from);
	ignored = g_eax;
	ignored_2 = g_edx;
	start_data_size = 0x24u;
	start_data = frame;
	type = esi;
	family = 0xDu;
	GameObjectCreate(family, type, start_data, start_data_size, p_eax, &ignored_3, p_edx);
	GamePauseScreen = *p_eax;
	g_esp = g_esp + 0x24u;
}

/* Returns the pause flag at 0x1E628C. */
uint32_t GameIsPaused(void)
{
	uint32_t eax = 0;

	eax = GamePaused;
	return eax;
}

/* Formats a string into the global buffer 0x1E6298 with crt_sprintf, choosing one of six format strings
   by MEM32(0x1E62D8), and returns that buffer; called from StringTableInit. */
uint32_t StringTableFormatEntry(uint32_t edx)
{
	uint32_t arg2 = 0, buffer = 0, eax = 0, ecx = 0, edx_2 = 0, format = 0;

	eax = StringTableLanguage - 1u;
	if (eax > 5u)
	{
		ecx = MEM32(StringTableBaseName_VA + 0x4u);
		edx_2 = MEM32(StringTableBaseName_VA + 0x8u);
		MEM32(StringTableEntryName_VA) = MEM32(StringTableBaseName_VA);
		MEM32(StringTableEntryName_VA + 0x4u) = ecx;
		MEM32(StringTableEntryName_VA + 0x8u) = edx_2;
		eax = StringTableEntryName_VA;
		return eax;
	}
	switch (eax)
	{
	case 0:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameDeuFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x0002474Au, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	case 1:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameItlFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x00024767u, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	case 2:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameEspFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x00024784u, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	case 3:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameFrnFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247A1u, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	case 4:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameJpnFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247BEu, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	case 5:
		arg2 = StringTableBaseName_VA;
		format = StringTableNameDchFormat_VA;
		buffer = StringTableEntryName_VA;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247DBu, 3, buffer, format, arg2);
		eax = StringTableEntryName_VA;
		return eax;
	}
	unreachable();
}

/* Once: gets the vcStringManager object "stringtable" (vcObjectGet, class 0x12) into StringTable, or
   makes one of that name, and hands it to StringTableSet. Hands back 0 if it has none. */
uint32_t StringTableInit(uint32_t edx)
{
	uint32_t arg2 = 0, eax = 0, edx_2 = 0, handle = 0, name = 0, table = 0, type = 0;

	if (StringTable != 0u)
	{
		eax = 1u;
		return eax;
	}
	eax = StringTableFormatEntry(edx);
	name = eax;
	type = 0x12u;
	arg2 = StringTableBaseName_VA;
	eax = x86_call(vcObjectGet_entry, 0x0002484Bu, 3, type, name, arg2);
	StringTable = eax;
	if (eax == 0u)
	{
		type = 0x12u;
		x86_call(vcObjectCreate_entry, 0x0002485Eu, 1, type);
		eax = g_eax;
		edx_2 = g_edx;
		StringTable = eax;
		eax = StringTableFormatEntry(edx_2);
		name = eax;
		handle = StringTable;
		x86_call(vcObjectSetName_entry, 0x00024879u, 2, handle, name);
		eax = StringTable;
		if (eax == 0u)
			return eax;
	}
	table = eax;
	StringTableSet(table);
	eax = 1u;
	return eax;
}

/* Lets go of StringTable (vcObjectRelease). */
uint32_t StringTableRelease(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = StringTable;
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000248ABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* The game's string table, StringTable: what vcStringManagerGetText is handed with a text's number. */
uint32_t StringTableGet(void)
{
	uint32_t eax = 0;

	eax = StringTable;
	return eax;
}

/* For each of the four ports compares vcPadIsOpen with the state stored in the pad table and, when it
   differs, calls GameObjectSendMessage with id 0xF00A, vcGameTime and the new state, storing the new
   state in the table. */
void PadOpenStateChangeNotify(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t zero = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, message_id = 0, port = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	esi = 0u;
	do
	{
		edi = PadOpenStates(esi);
		port = esi;
		vcPadIsOpen(port, &eax, &edx);
		if (edi != eax)
		{
			edx = vcGameTime;
			zero = edi == 0u;
			eax = zero;
			MEM32(frame) = 0u;
			MEM32(frame + 4u) = 0u;
			MEM32(frame + 8u) = 0u;
			data_size = 0xCu;
			MEM32(frame) = edx;
			zero = eax == 0u;
			edx = frame;
			data = edx;
			receiver = 0u;
			sender = 0u;
			message_id = 0xF00Au;
			PadOpenStates(esi) = eax;
			MEM32(frame + 4u) = (zero == 0u) + 1u;
			MEM32(frame + 8u) = esi;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &edx);
		}
		esi++;
	} while ((int32_t)esi < 4);
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_edx = edx;
}

/* Stores vcPadIsOpen for each of the four ports into the pad-open table and clears
   ControllerItemsDisabled. */
uint32_t PadOpenStateReset(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0, port = 0;

	esi = 0u;
	do
	{
		port = esi;
		vcPadIsOpen(port, &eax, &ignored);
		PadOpenStates(esi) = eax;
		esi++;
	} while ((int32_t)esi < 4);
	eax = 0u;
	x86_rep_stos32(ControllerItemsDisabled_VA, 0u, 0xCu);
	return eax;
}

/* Stores its argument in GameplayLevelOn, the word that says a level is being played: GameMain starts a
   session with it set, GameSessionRun and GameSessionShutdown clear it (every caller found but
   GameMain's passes 0). */
uint32_t GameplayLevelSetOn(uint32_t on)
{
	uint32_t eax = 0;

	eax = on;
	GameplayLevelOn = eax;
	return eax;
}

/* Returns GameplayLevelOn: whether a level is being played. GameRun starts a session only when it is
   set; GameFrameUpdate runs the players and the AI only then; gcLevel_Load hides the OpeningCamera while
   it is 0; the main menu shows its 3D background while it is 0; targeting skips the on-screen test when
   it is set. */
uint32_t GameplayLevelIsOn(void)
{
	uint32_t eax = 0;

	eax = GameplayLevelOn;
	return eax;
}

/* Sets the flag at 0x1E64F0: 1 once a recorded demo (Media\Demos\NAME.rec, an input stream opened with
   vcPadRecordOpen) has been loaded, 0 when the pause loop or a new level (gcLevel_Create, gcLevel_Load)
   ends it. */
uint32_t DemoPlaybackSetActive(uint32_t active)
{
	uint32_t eax = 0;

	eax = active;
	DemoPlaybackActive = eax;
	return eax;
}

/* Whether a recorded demo is playing: the targeting (EntityAcquireTarget, AimTargetSelectNearest,
   PlayerUpdateLockOnTarget) and PlayerRespawnUnit read it to stay on the screen's centre, and
   PlayerGetStartingUnit to hand back the VF-1J. */
uint32_t DemoPlaybackIsActive(void)
{
	uint32_t eax = 0;

	eax = DemoPlaybackActive;
	return eax;
}

/* Registers the game classes by calling gcLevel_Register, gcComponent_Register and gcAIData_Register. */
uint32_t GameClassesRegister(void)
{
	uint32_t eax = 0, edx = 0;

	gcLevel_Register();
	x86_call(gcComponent_Register_entry, 0x0002F4FAu, 0);
	edx = g_edx;
	g_edx = edx;
	eax = x86_call(gcAIData_Register_entry, 0x00000000u, 0);
	return eax;
}

/* initializes the game by calling GameObjectsInit, PlayerFamilyInit, EntityFamilyRegisterAll,
   WeaponFamilyRegister, EffectFamilyRegister, StructureFamilyRegister, ItemFamilyRegister,
   ComponentFamilyRegister, TriggerFamilyRegister, ActionFamilyRegister, SteeringFamilyRegister,
   NodeFamilyRegister, ScreenElementFamilyRegister and ScreenFamilyRegisterAll */
uint32_t GameSystemsInit(void)
{
	uint32_t edx = 0;

	GameObjectsInit();
	PlayerFamilyInit();
	EntityFamilyRegisterAll();
	WeaponFamilyRegister();
	edx = EffectFamilyRegister();
	StructureFamilyRegister(edx);
	ItemFamilyRegister();
	ComponentFamilyRegister();
	TriggerFamilyRegister();
	ActionFamilyRegister();
	SteeringFamilyRegister();
	NodeFamilyRegister();
	ScreenElementFamilyRegister();
	return ScreenFamilyRegisterAll();
}

/* shuts the game down by calling DoNothingStub, EntityFamilyShutdown, WeaponTypesShutdown,
   EffectFamilyShutdown, BuildingTypeTableShutdown, ItemFamilyShutdown, TriggerFamilyShutdown,
   ActionTypesShutdown, NodeFamilyShutdown, ScreenElementFamilyShutdown, ScreenFamilyShutdown and
   GameObjectsShutdown */
uint32_t GameSystemsShutdown(uint32_t edx)
{
	DoNothingStub();
	EntityFamilyShutdown();
	WeaponTypesShutdown();
	EffectFamilyShutdown();
	edx = BuildingTypeTableShutdown(edx);
	ItemFamilyShutdown();
	DoNothingStub();
	TriggerFamilyShutdown();
	ActionTypesShutdown();
	TriggerFamilyShutdown();
	NodeFamilyShutdown();
	edx = ScreenElementFamilyShutdown(edx);
	ScreenFamilyShutdown();
	return GameObjectsShutdown(edx);
}

/* Calls SavedGamesTaskUpdate, then sets the time stored at 0x1EAB34 to vcGameTime when vcGameTime is
   more than 5000 ms (0x1388) past it, and returns vcGameTime. */
uint32_t GameTimeRefreshStoredTime(void)
{
	uint32_t eax = 0;

	SavedGamesTaskUpdate();
	eax = vcGameTime;
	if (MainMenuTimeStamp + 0x1388u < eax)
		MainMenuTimeStamp = eax;
	return eax;
}

/* Resets campaign, level, and stats progress, sets level 0, and sets the saved game name to JACK. */
uint32_t GameProgressReset(void)
{
	uint32_t allocate = 0, level = 0, name = 0;

	CampaignProgressReset();
	LevelProgressReset();
	StatsResetAllSlots();
	allocate = 1u;
	StatsSlotValuesRestoreOrAllocate(allocate);
	level = 0u;
	LevelSetCurrent(level);
	name = JACKText_VA;
	SavedGameSetName(name);
	return VeritechChoicesReset();
}

/* stores mode in the global at 0x20F1FC that GameModeGet returns. */
uint32_t GameModeSet(uint32_t mode)
{
	uint32_t eax = 0;

	eax = mode;
	GameMode = eax;
	return eax;
}

/* returns the global at 0x20F1FC written by GameModeSet and compared to 2 and 4 by its callers. */
uint32_t GameModeGet(void)
{
	uint32_t eax = 0;

	eax = GameMode;
	return eax;
}

/* Returns the current music volume from MusicGetVolume for saving in SavedGameDataCapture. */
uint32_t GameSettingsGetMusicVolume(void)
{
	return MusicGetVolume();
}

/* Returns the current sound volume from SoundGetVolume for saving in SavedGameDataCapture. */
uint32_t GameSettingsGetSoundVolume(void)
{
	return SoundGetVolume();
}

/* Applies a stored music volume with MusicSetVolume in SavedGameDataApply. */
void GameSettingsSetMusicVolume(uint32_t music_volume)
{
	MusicSetVolume(music_volume);
}

/* Applies a stored sound volume with SoundSetVolume in SavedGameDataApply. */
void GameSettingsSetSoundVolume(uint32_t sound_volume)
{
	SoundSetVolume(sound_volume);
}

/* Applies the stored vibration setting with VibrationSetKept in SavedGameDataApply. */
void GameSettingsSetVibrationKept(uint32_t kept)
{
	VibrationSetKept(kept);
}

/* Sets how many 33 ms ticks GameLoopRun runs at most for a frame it is late: 1 when the argument is
   nonzero (GameSetPaused paused), 4 otherwise. */
uint32_t GameLoopSetMaxTicksPerFrame(uint32_t paused)
{
	uint32_t carry = 0;
	uint32_t eax = 0;

	eax = paused;
	carry = eax != 0u;
	eax = 0u - eax;
	eax = ((eax - eax - carry) & ~2u) + 4u;
	GameLoopMaxTicksPerFrame = eax;
	return eax;
}

/* Stores the requested number of catch-up ticks in 0x23A484 for the main loop to consume. */
void GameLoopSetPendingTicks(uint32_t ticks)
{
	GameLoopPendingTicks = ticks;
}

/* Runs the main loop, advancing vcGameTime in 0x21-unit steps while calling the update callback
   (ebp+0x10), the frame callback (ebp+0xC) and SoundUpdate until the stop flag at 0x23A488 is set,
   timing each pass with PerformanceCounterGetSeconds. */
void GameLoopRun(uint32_t update_callback, uint32_t frame_callback, uint32_t interpolate_callback, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_frame_callback = 0, saved_update_callback = 0;
	uint64_t stack_C = 0, stack = 0;
	double f0 = 0, f0_2 = 0;

	saved_update_callback = update_callback;
	saved_frame_callback = frame_callback;
	GameLoopPendingTicks = 0u;
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &f0);
	stack = double_to_bits(f0);
	ebx = interpolate_callback;
	edi = saved_update_callback;
	do
	{
		esi = 0u;
		PerformanceCounterGetSeconds(&ignored, &edx, &f0);
		stack_C = double_to_bits(f0);
		if (x87_round(f0 - double_from_bits(stack)) >= 0.032999999821186066)
		{
			do
			{
				if (GameLoopMaxTicksPerFrame <= (int32_t)esi || GameLoopPendingTicks > 0)
					break;
				vcGameTime = vcGameTime + 0x21u;
				x86_icall(edi, 0x0010FCD9u, 0x0010FCDBu, 0);
				edx = g_edx;
				esi++;
				stack = double_to_bits(x87_round(double_from_bits(stack) + 0.032999999821186066));
			} while (x87_round(double_from_bits(stack_C) - double_from_bits(stack)) >= 0.032999999821186066);
		}
		if (vcGameTime != 0u)
		{
			if (x87_round(double_from_bits(stack_C) - double_from_bits(stack)) >= 0.032999999821186066)
				stack = double_to_bits(x87_round(double_from_bits(stack_C) - 0.032999999821186066));
			x86_icall(saved_frame_callback, 0x0010FD2Bu, 0x0010FD2Eu, 0);
			edx = g_edx;
			if ((uint32_t)GameLoopInterpolates != 0u)
			{
				f0_2 = x87_round(x87_round(double_from_bits(stack_C) - double_from_bits(stack)) * 30.30303046723043);
				GameLoopTickFraction = (float)f0_2;
				if (!(f0_2 < 1.0))
					GameLoopTickFraction_BITS = 0x3F800000u;
				x86_icall(ebx, 0x0010FD62u, 0x0010FD64u, 0);
				edx = g_edx;
			}
		}
		if (GameLoopPendingTicks > 0)
		{
			do
			{
				ecx = GameLoopPendingTicks - 0x21u;
				vcGameTime = vcGameTime + 0x21u;
				GameLoopPendingTicks = ecx;
				x86_icall(edi, 0x0010FD91u, 0x0010FD93u, 0);
				edx = g_edx;
			} while (GameLoopPendingTicks > 0);
		}
		SoundUpdate(&ignored, &edx);
		*p_eax = GameLoopExit;
	} while (*p_eax == 0u);
	*p_edx = edx;
}

/* The platform part of GameInitializeSubsystems: reads the performance counter's frequency into
   PerformanceSecondsPerTick, sets the file cache size, then starts the screen (vcScreenInit), sound
   (SoundSystemInit) and pads (vcPadInit) and gives the C runtime's random generator the time. */
void GameInitializePlatform(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, edx = 0, seed = 0, timer = 0;

	arg0 = PerformanceCounterFrequency_VA;
	x86_call(xapi_QueryPerformanceFrequency, 0x00112A8Au, 1, arg0);
	arg3 = 0u;
	arg2 = 0x3E8u;
	arg1 = PerformanceCounterFrequency(1);
	arg0 = PerformanceCounterFrequency(0);
	MEMD(PerformanceSecondsPerTick_VA) = x87_round(1.0 / (double)(int64_t)MEM64(PerformanceCounterFrequency_VA));
	x86_call(crt_aulldiv, 0x00112AB5u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx = g_edx;
	arg0 = 0x80000u;
	PerformanceCounterFrequency(0) = eax;
	PerformanceCounterFrequency(1) = edx;
	x86_call(xapi_XSetFileCacheSize, 0x00112ACAu, 1, arg0);
	x86_call(vcScreenInit_entry, 0x00112ACFu, 0);
	SoundSystemInit();
	vcPadInit();
	timer = 0u;
	x86_call(crt_time, 0x00112AE0u, 1, timer);
	eax = g_eax;
	edx = g_edx;
	seed = eax;
	g_edx = edx;
	x86_call(crt_srand, 0x00112AE6u, 1, seed);
}

/* Shuts the input and display systems down by calling vcPadShutdown, DirectSoundReleaseBuffers and
   vcScreenShutdown. */
void GameShutdownPlatform(uint32_t edx)
{
	edx = vcPadShutdown(edx);
	edx = DirectSoundReleaseBuffers(edx);
	g_edx = edx;
	x86_call(vcScreenShutdown_entry, 0x00000000u, 0);
}

/* reads xapi_QueryPerformanceCounter and returns the counter scaled by the constant at 0x23D2C8 as
   seconds. */
void PerformanceCounterGetSeconds(uint32_t *p_eax, uint32_t *p_edx, double *p_f0)
{
	uint32_t arg0 = 0, frame = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	arg0 = frame;
	x86_call(xapi_QueryPerformanceCounter, 0x00112B0Du, 1, arg0);
	*p_eax = g_eax;
	*p_edx = g_edx;
	*p_f0 = x87_round((double)(int64_t)MEM64(frame) * MEMD(PerformanceSecondsPerTick_VA));
	g_esp = g_esp + 8u;
}

/* Starts the game's subsystems, the counterpart of GameShutdownSubsystems: GameInitializePlatform, the
   screen rectangle, the object system and scene, then registers every engine class (vcTexture to
   vcPhysiqueManager and vcSFXBank), starts the storage devices (StorageDevicesInit) and the pads
   (vcPadRumbleInit); answers 1. */
uint32_t GameInitializeSubsystems(uint32_t arg0)
{
	uint32_t data_dir = 0, eax = 0, edx = 0;
	uint32_t saved_arg0 = 0;

	saved_arg0 = arg0;
	GameInitializePlatform();
	x86_call(vcScreenRectReset_entry, 0x0011856Au, 0);
	data_dir = saved_arg0;
	x86_call(vcObjectSystemInit_entry, 0x00118574u, 1, data_dir);
	edx = g_edx;
	g_edx = edx;
	x86_call(vcSceneInit_entry, 0x0011857Cu, 0);
	edx = g_edx;
	g_edx = edx;
	x86_call(vcTexture_Register_entry, 0x00118581u, 0);
	edx = g_edx;
	g_edx = edx;
	x86_call(vcMaterial_Register_entry, 0x00118586u, 0);
	vcLight_Register();
	x86_call(vcSpline_Register_entry, 0x00118590u, 0);
	edx = vcSplineObject_Register();
	edx = vcMesh_Register(edx);
	vcObject_Register(edx);
	x86_call(vcSceneExport_Register_entry, 0x001185A4u, 0);
	x86_call(vcMotionFiles_Register_entry, 0x001185A9u, 0);
	x86_call(vcMultiSub_Register_entry, 0x001185AEu, 0);
	edx = vcParticleSystem_Register();
	vcBeamParticleSystem_Register(edx);
	vcMultiSubObject_Register();
	edx = vcGeometryTrail_Register();
	vcTerrain_Register(edx);
	vcSound_Register();
	x86_call(vcRefObject_Register_entry, 0x001185D1u, 0);
	x86_call(vcSkybox_Register_entry, 0x001185D6u, 0);
	x86_call(vcStringManager_Register_entry, 0x001185DBu, 0);
	edx = vcWater_Register();
	vcShadow_Register(edx);
	x86_call(vcSpaceScene_Register_entry, 0x001185EAu, 0);
	x86_call(vcLineEffect_Register_entry, 0x001185EFu, 0);
	edx = g_edx;
	g_edx = edx;
	x86_call(vcSkyScene_Register_entry, 0x001185F4u, 0);
	x86_call(vcLensFlare_Register_entry, 0x001185F9u, 0);
	edx = vcMusic_Register();
	g_edx = edx;
	x86_call(vcPak_Register_entry, 0x00118603u, 0);
	edx = vcVolumeObject_Register();
	g_edx = edx;
	x86_call(vcDecalMgr_Register_entry, 0x0011860Du, 0);
	edx = g_edx;
	vcMovieSetSoundSystem(edx);
	edx = vcPhysiqueManager_Register();
	edx = StorageDevicesInit(edx);
	g_edx = edx;
	x86_call(vcSFXBank_Register_entry, 0x00118621u, 0);
	vcPadRumbleInit();
	eax = 1u;
	return eax;
}

/* Shuts the game subsystems down in order with vcObjectReleaseQueued, SoundSystemShutdown,
   LightQuadtreeDestroy, StorageDevicesFree, vcPadRumbleStopAll, vcSceneShutdown, vcObjectSystemShutdown
   and GameShutdownPlatform, returning 1. */
uint32_t GameShutdownSubsystems(uint32_t edx)
{
	uint32_t eax = 0, ignored = 0;

	g_edx = edx;
	x86_call(vcObjectReleaseQueued_entry, 0x00118635u, 0);
	edx = g_edx;
	DoNothing();
	DoNothing();
	DoNothing();
	edx = SoundSystemShutdown(edx);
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
	edx = LightQuadtreeDestroy(edx);
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothingStub();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	edx = StorageDevicesFree(edx);
	DoNothing();
	vcPadRumbleStopAll(&ignored, &edx);
	g_edx = edx;
	x86_call(vcSceneShutdown_entry, 0x001186E4u, 0);
	edx = g_edx;
	g_edx = edx;
	x86_call(vcObjectSystemShutdown_entry, 0x001186E9u, 0);
	edx = g_edx;
	DoNothing();
	GameShutdownPlatform(edx);
	eax = 1u;
	return eax;
}

void CinemaSkipSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CinemaSkipSet(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameMainLoopStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameMainLoopStep(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSessionCheckEnd_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSessionCheckEnd(g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSessionFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSessionFrame(g_edx, g_ebp);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameQuitClear_entry(void)
{
	GameQuitClear();
	g_esp += 4u;
}

void GameSessionRun_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSessionRun();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenshotSave_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenshotSave(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectsSendRadialMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsSendRadialMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectsUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectsUpdate(&eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectsInit_entry(void)
{
	GameObjectsInit();
	g_esp += 4u;
}

void GameObjectsDestroyAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsDestroyAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectsShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectsUnloadAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsUnloadAll(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameRootHandleGet_entry(void)
{
	g_eax = GameRootHandleGet();
	g_esp += 4u;
}

void GameStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	g_edi = GameStart(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_esp += 4u;
}

void GameSessionShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	g_edi = GameSessionShutdown(g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_esp += 4u;
}

void GameFrameUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameFrameUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundShutdown(g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameFrameProcess_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameFrameProcess();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameRun_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameRun(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameFrameUpdateStateFlagAndNotify_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameFrameUpdateStateFlagAndNotify(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameFrameRender_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ebx = GameFrameRender(g_ebx, ARG32(0));
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameFrameLoopRun_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameFrameLoopRun(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameFrameSetAfterRenderCallback_entry(void)
{
	GameFrameSetAfterRenderCallback(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameFrameSetAfterPresentCallback_entry(void)
{
	GameFrameSetAfterPresentCallback(ARG32(0));
	g_esp += 4u;
}

void GameSetPaused_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameSetPaused(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameIsPaused_entry(void)
{
	g_eax = GameIsPaused();
	g_esp += 4u;
}

void StringTableFormatEntry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableFormatEntry(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableInit(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableRelease();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableGet_entry(void)
{
	g_eax = StringTableGet();
	g_esp += 4u;
}

void PadOpenStateChangeNotify_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	PadOpenStateChangeNotify(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void PadOpenStateReset_entry(void)
{
	g_eax = PadOpenStateReset();
	g_esp += 4u;
}

void GameplayLevelSetOn_entry(void)
{
	g_eax = GameplayLevelSetOn(ARG32(0));
	g_esp += 4u;
}

void GameplayLevelIsOn_entry(void)
{
	g_eax = GameplayLevelIsOn();
	g_esp += 4u;
}

void DemoPlaybackSetActive_entry(void)
{
	g_eax = DemoPlaybackSetActive(ARG32(0));
	g_esp += 4u;
}

void DemoPlaybackIsActive_entry(void)
{
	g_eax = DemoPlaybackIsActive();
	g_esp += 4u;
}

void GameClassesRegister_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameClassesRegister();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSystemsInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSystemsInit();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSystemsShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSystemsShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameTimeRefreshStoredTime_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameTimeRefreshStoredTime();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameProgressReset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameProgressReset();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameModeSet_entry(void)
{
	g_eax = GameModeSet(ARG32(0));
	g_esp += 4u;
}

void GameModeGet_entry(void)
{
	g_eax = GameModeGet();
	g_esp += 4u;
}

void GameSettingsGetMusicVolume_entry(void)
{
	g_eax = GameSettingsGetMusicVolume();
	g_esp += 4u;
}

void GameSettingsGetSoundVolume_entry(void)
{
	g_eax = GameSettingsGetSoundVolume();
	g_esp += 4u;
}

void GameSettingsSetMusicVolume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameSettingsSetMusicVolume(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSettingsSetSoundVolume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameSettingsSetSoundVolume(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSettingsSetVibrationKept_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameSettingsSetVibrationKept(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameLoopSetMaxTicksPerFrame_entry(void)
{
	g_eax = GameLoopSetMaxTicksPerFrame(ARG32(0));
	g_esp += 4u;
}

void GameLoopSetPendingTicks_entry(void)
{
	GameLoopSetPendingTicks(ARG32(0));
	g_esp += 4u;
}

void GameLoopRun_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameLoopRun(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameInitializePlatform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameInitializePlatform();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameShutdownPlatform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameShutdownPlatform(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PerformanceCounterGetSeconds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	double f0_out;
	PerformanceCounterGetSeconds(&eax_out, &edx_out, &f0_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void GameInitializeSubsystems_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameInitializeSubsystems(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameShutdownSubsystems_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameShutdownSubsystems(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
