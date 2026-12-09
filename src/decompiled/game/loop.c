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
	uint32_t eax = 0, edx = 0, enabled = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, paused = 0, paused_2 = 0, skipping_2 = 0, ticks = 0, volume = 0;
	double f0 = 0, ignored64 = 0;

	skipping_2 = skipping;
	CinemaSkipping = skipping_2;
	if (skipping_2 == 0u)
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
uint32_t GameUpdate(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	uint32_t zero = 0;
	uint32_t arg2 = 0, arg2_2 = 0, arg3 = 0, buffer = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, eax = 0, ecx = 0, edx = 0, enabled = 0, esi_2 = 0, format = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, max_players = 0, mode = 0, node_handle = 0, number = 0, pad_port = 0, parent = 0, pause_flag = 0, paused = 0, player_handle = 0, player_handle_2 = 0, port = 0, port_2 = 0, screen_handle = 0, screen_handle_2 = 0, skipping = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	eax = GameIsPaused();
	if (eax != 0u)
		return eax;
	screen_handle = GamePauseScreen;
	if (screen_handle != 0u)
	{
		screen_handle_2 = screen_handle;
		GameObjectDestroy(screen_handle_2, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3, &esi, &edi);
	eax = StringTableGet();
	esi_2 = eax;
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
			manager = esi_2;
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
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(0);
			confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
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
			manager = esi_2;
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
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(1);
			confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			player_handle_2 = Players(0);
			PlayerReadPad(player_handle_2);
			player_handle = Players(1);
			if (player_handle != 0u)
			{
				player_handle_2 = player_handle;
				PlayerReadPad(player_handle_2);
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
				player_handle_2 = Players(0);
				PlayerReadPad(player_handle_2);
				player_handle = Players(1);
				if (player_handle != 0u)
				{
					player_handle_2 = player_handle;
					PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
						}
					}
				}
				else
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
					if (CinemaPlaying == 0u)
					{
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
					player_handle_2 = Players(0);
					PlayerReadPad(player_handle_2);
					player_handle = Players(1);
					if (player_handle != 0u)
					{
						player_handle_2 = player_handle;
						PlayerReadPad(player_handle_2);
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
					player_handle_2 = Players(0);
					PlayerReadPad(player_handle_2);
					player_handle = Players(1);
					if (player_handle != 0u)
					{
						player_handle_2 = player_handle;
						PlayerReadPad(player_handle_2);
					}
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll(&ignored, &ebx);
	GameObjectsUpdate(&ignored, &ecx, &ignored_3);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	x86_call(vcObjectReleaseQueued_entry, 0x000112D5u, 0);
	ignored_3 = g_edx;
	player_handle = Players(0);
	if (player_handle != 0u)
	{
		player_handle_2 = player_handle;
		PlayerCameraUpdateByHandle(edi, player_handle_2, &ignored, &ebx, &ebp);
	}
	player_handle = Players(1);
	if (player_handle != 0u)
	{
		player_handle_2 = player_handle;
		PlayerCameraUpdateByHandle(edi, player_handle_2, &ignored, &ebx, &ebp);
	}
	QuadtreeRefreshObjects(&eax, &ignored_3);
	return eax;
}

/* Per-frame game update: calls vcPadUpdate and PadOpenStateChangeNotify, creates game objects for each
   Players(n) whose PlayerPorts pad is not vcPadIsOpen (via ScreenCreateTextObjectFromEntity and
   ScreenSetPort), handles pause input with CinemaSkipSet, then runs EntityAIPoolUpdate, TimerUpdateAll,
   GameObjectsUpdate, TimedEventsSetTime and QuadtreeRefreshObjects. */
uint32_t GameMainLoopStep(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	uint32_t zero = 0;
	uint32_t arg2 = 0, arg2_2 = 0, arg3 = 0, buffer = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, eax_2 = 0, ecx = 0, edx = 0, enabled = 0, esi_2 = 0, format = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, max_players = 0, mode = 0, node_handle = 0, number = 0, pad_port = 0, parent = 0, pause_flag = 0, paused = 0, player_handle = 0, player_handle_2 = 0, port = 0, port_2 = 0, screen_handle = 0, screen_handle_2 = 0, skipping = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	if (eax != 0u)
		return eax;
	screen_handle = GamePauseScreen;
	if (screen_handle != 0u)
	{
		screen_handle_2 = screen_handle;
		GameObjectDestroy(screen_handle_2, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3, &esi, &edi);
	eax_2 = StringTableGet();
	esi_2 = eax_2;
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
			manager = esi_2;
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
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(0);
			confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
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
			manager = esi_2;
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
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
			port_2 = PlayerPorts(1);
			confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			player_handle_2 = Players(0);
			PlayerReadPad(player_handle_2);
			player_handle = Players(1);
			if (player_handle != 0u)
			{
				player_handle_2 = player_handle;
				PlayerReadPad(player_handle_2);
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
				player_handle_2 = Players(0);
				PlayerReadPad(player_handle_2);
				player_handle = Players(1);
				if (player_handle != 0u)
				{
					player_handle_2 = player_handle;
					PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
						}
					}
				}
				else
				{
					skipping = 1u;
					CinemaSkipSet(skipping);
					if (CinemaPlaying == 0u)
					{
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
						player_handle_2 = Players(0);
						PlayerReadPad(player_handle_2);
						player_handle = Players(1);
						if (player_handle != 0u)
						{
							player_handle_2 = player_handle;
							PlayerReadPad(player_handle_2);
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
					player_handle_2 = Players(0);
					PlayerReadPad(player_handle_2);
					player_handle = Players(1);
					if (player_handle != 0u)
					{
						player_handle_2 = player_handle;
						PlayerReadPad(player_handle_2);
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
					player_handle_2 = Players(0);
					PlayerReadPad(player_handle_2);
					player_handle = Players(1);
					if (player_handle != 0u)
					{
						player_handle_2 = player_handle;
						PlayerReadPad(player_handle_2);
					}
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll(&ignored, &ebx);
	GameObjectsUpdate(&ignored, &ecx, &ignored_3);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	x86_call(vcObjectReleaseQueued_entry, 0x000112D5u, 0);
	ignored_3 = g_edx;
	player_handle = Players(0);
	if (player_handle != 0u)
	{
		player_handle_2 = player_handle;
		PlayerCameraUpdateByHandle(edi, player_handle_2, &ignored, &ebx, &ebp);
	}
	player_handle = Players(1);
	if (player_handle != 0u)
	{
		player_handle_2 = player_handle;
		PlayerCameraUpdateByHandle(edi, player_handle_2, &ignored, &ebx, &ebp);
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
uint32_t GameSessionCheckEnd(uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi)
{
	uint32_t check_failure = 0, delay_ms = 0, eax = 0, edx = 0, enabled = 0, ignored = 0, ignored_2 = 0, paused = 0, volume = 0;
	double ignored64 = 0;

	VersusCheckMatchEnd(&eax, &ecx);
	if (eax != 0u)
	{
		delay_ms = 0xFFFFFFFFu;
		check_failure = 1u;
		MissionEndStart(check_failure, delay_ms, &ignored, &ecx, &ebx, &ebp, &esi);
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
		MissionEndStart(check_failure, delay_ms, &eax, &ecx, &ebx, &ebp, &esi);
	}
	return eax;
}

/* The third callback GameSessionRun hands GameLoopRun (GameLoopRun runs it once a frame, with the
   fraction of a tick in 0x23A490, while 0x1B9A3C is set): moves the players' reticles (with the player
   pair's collision flags off while it does) and, while the game is paused (GameIsPaused), runs a loop of
   its own that reads the pads, stops a demo, watches the pads of the players (the "reconnect the
   controller" text 0x7EE), updates the objects and the sound until it is not. It ends with the
   screenshot (ScreenshotSave) when 0x1BC410 is set. */
uint32_t GameSessionFrame(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t esi)
{
	uint32_t active = 0, arg2 = 0, arg2_2 = 0, arg3 = 0, arg5 = 0, buffer = 0, confirm_dialog_screen = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, confirm_dialog_screen_handle_3 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edi = 0, edx_2 = 0, format = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, manager = 0, max_players = 0, message_id = 0, mode = 0, number = 0, pad_port = 0, parent = 0, pause_flag = 0, player_handle = 0, player_handle_2 = 0, port = 0, port_2 = 0, screen = 0, screen_handle = 0, screen_handle_2 = 0, screen_handle_3 = 0, sender = 0, text = 0, visible = 0;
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
				PadOpenStateChangeNotify(&ignored, &edx_2, &esi, &edi);
				confirm_dialog_screen_handle_3 = PadReconnectText;
				if (confirm_dialog_screen_handle_3 == edi)
				{
					screen_handle = GamePauseScreen;
					ecx = screen_handle & 0x3F800u;
					if (ecx == 0xD800u)
					{
						screen_handle_2 = screen_handle;
						ebp = MissionFailedVoiceUpdate(ecx, edx_2, ebp, screen_handle_2);
						screen_handle = GamePauseScreen;
					}
					data_size = edi;
					data = edi;
					screen_handle_3 = screen_handle;
					sender = edi;
					message_id = 0x32CBu;
					arg5 = 0u;
					GameObjectSendMessage(message_id, sender, screen_handle_3, data, data_size, arg5, &ignored, &ignored_3, &ignored_2, &esi);
					screen_handle = GamePauseScreen;
					if (screen_handle != GameObjectLastHandle)
					{
						screen_handle_2 = screen_handle;
						GameObjectFromHandle(screen_handle_2, &screen, &ignored_3, &ignored_2);
					}
					else
						screen = GameObjectLastObject;
					if (screen == edi)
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
							vcStringManagerGetText(manager, number, &eax, &ignored_3, &edx_2);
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
							confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
							port_2 = PlayerPorts(0);
							confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
							PadReconnectText = confirm_dialog_screen_handle;
							ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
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
							vcStringManagerGetText(manager, number, &eax, &ignored_3, &edx_2);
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
							confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode);
							port_2 = PlayerPorts(1);
							confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
							PadReconnectText = confirm_dialog_screen_handle;
							ScreenSetPort(confirm_dialog_screen_handle_2, port_2);
						}
					}
				}
				else
				{
					if (confirm_dialog_screen_handle_3 != GameObjectLastHandle)
					{
						confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle_3;
						GameObjectFromHandle(confirm_dialog_screen_handle_2, &confirm_dialog_screen, &ignored_3, &ignored_2);
						confirm_dialog_screen_handle_3 = PadReconnectText;
					}
					else
						confirm_dialog_screen = GameObjectLastObject;
					if (confirm_dialog_screen == edi)
						PadReconnectText = edi;
					else
					{
						confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle_3;
						eax = ScreenGetModalResult(confirm_dialog_screen_handle_2);
						if (eax != 0u)
						{
							confirm_dialog_screen_handle_2 = PadReconnectText;
							ScreenClose(confirm_dialog_screen_handle_2, &ignored_3, &ignored_2);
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
				GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
				if (Players(0) != edi)
				{
					eax = LevelGetCurrent();
					if (eax != 0x3Au && (uint32_t)GameLoopExit == edi)
					{
						player_handle_2 = Players(0);
						PlayerRenderView(player_handle_2, &ignored, &ignored_2, &ebx, &ebp);
						player_handle = Players(1);
						if (player_handle != edi)
						{
							player_handle_2 = player_handle;
							PlayerRenderView(player_handle_2, &ignored, &ignored_2, &ebx, &ebp);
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
				player_handle_2 = eax;
				PlayerRenderView(player_handle_2, &eax, &edx, &ebx, &ebp);
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave(edx);
			}
			visible = edi;
			list = FirstPlayerSniperModels_VA;
			SniperModelsSetVisible(list, visible, &ignored, &ignored_2);
			player_handle_2 = Players(0);
			PlayerRenderView(player_handle_2, &ignored, &edx, &ebx, &ebp);
			visible = 1u;
			list = FirstPlayerSniperModels_VA;
			SniperModelsSetVisible(list, visible, &ignored, &edx);
			eax = Players(1);
			if (eax != edi)
			{
				visible = edi;
				list = SecondPlayerSniperModels_VA;
				SniperModelsSetVisible(list, visible, &ignored, &ignored_2);
				player_handle_2 = Players(1);
				PlayerRenderView(player_handle_2, &ignored, &edx, &ebx, &ebp);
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
uint32_t GameSessionRun(uint32_t ebx, uint32_t ebp, uint32_t edi)
{
	uint32_t action = 0, active = 0, disabled = 0, eax = 0, edx = 0, enabled = 0, esi = 0, frame_callback = 0, handle = 0, hud = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, interpolate_callback = 0, level_handle = 0, level_index = 0, mode = 0, on = 0, player = 0, player_count = 0, player_handle = 0, player_handle_2 = 0, screen = 0, text = 0, update_callback = 0, view = 0, visible = 0;
	uint32_t saved_edi = 0, saved_esi = 0;

	esi = 0u;
	enabled = 0u;
	GameQuitRequested = 0u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	TimedEventPoolsReset(&ignored, &ebx);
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
		saved_edi = edi;
		saved_esi = esi;
		x86_rep_stos32(ControllerItemsDisabled_VA, 1u, 0xCu);
		disabled = saved_esi;
		PlayerControlsOnSet(disabled);
		edi = saved_edi;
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
		player_handle_2 = Players(0);
		if (player_handle_2 != GameObjectLastHandle)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
		}
		else
			player = GameObjectLastObject;
		mode = esi;
		view = player + 0x50u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &esi, &edi);
		player_handle_2 = Players(1);
		if (player_handle_2 != GameObjectLastHandle)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
		}
		else
			player = GameObjectLastObject;
		mode = esi;
		view = player + 0x50u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &esi, &edi);
		player_handle_2 = Players(0);
		if (player_handle_2 != GameObjectLastHandle)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
		}
		else
			player = GameObjectLastObject;
		visible = esi;
		hud = Player_hud(player);
		HUDScreenSetEnemyTargetVisible(hud, visible);
		player_handle_2 = Players(1);
		if (player_handle_2 != GameObjectLastHandle)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
		}
		else
			player = GameObjectLastObject;
		visible = esi;
		hud = Player_hud(player);
		HUDScreenSetEnemyTargetVisible(hud, visible);
		player_count = 2u;
		vcSoundSetPlayerCount(player_count);
	}
	LevelAIInitialize(&ignored, &ebx, &ebp, &esi, &edi);
	GameObjectsUpdate(&ignored, &ignored_2, &ignored_3);
	ScreenFamilyClearEntries(&ignored, &edi);
	VersusFogSet();
	PlayerShotStatsReset();
	edx = LevelInPlay;
	action = 0xFFFFFFFFu;
	level_handle = edx;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx, &edi);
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
	GameLoopRun(update_callback, frame_callback, interpolate_callback, &ignored, &ignored_3, &ebx, &ebp, &esi, &edi);
	text = esi;
	ScreenShowCenteredMessage(ebx, ebp, text, &ignored, &edx, &esi, &edi);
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
	LevelMusicPlayAction(level_handle, action, &ignored, &edx, &edi);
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
	uint32_t arg2 = 0, buffer = 0, eax = 0, edx_2 = 0, esi = 0, format = 0, name = 0;

	eax = ScreenshotNumber;
	esi = 0u;
	g_esp = g_esp - 0x100u;
	if (eax != 0xFFFFFFFFu)
	{
		eax++;
		arg2 = eax;
		format = ScreenshotFileNameFormat_VA;
		buffer = g_esp;
		ScreenshotNumber = eax;
		g_edx = edx;
		eax = x86_call(crt_sprintf, 0x000124B4u, 3, buffer, format, arg2);
		DoNothing();
		g_esp = g_esp + 0x100u;
		return eax;
	}
	arg2 = esi;
	format = ScreenshotFileNameFormat_VA;
	buffer = g_esp;
	g_edx = edx;
	x86_call(crt_sprintf, 0x00012463u, 3, buffer, format, arg2);
	name = g_esp;
	eax = x86_call(vcFileExists_entry, 0x0001246Du, 1, name);
	if (eax != 0u)
	{
		do
		{
			esi++;
			arg2 = esi;
			edx_2 = g_esp;
			format = ScreenshotFileNameFormat_VA;
			buffer = edx_2;
			g_edx = edx_2;
			x86_call(crt_sprintf, 0x00012485u, 3, buffer, format, arg2);
			name = g_esp;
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
void GameObjectsSendRadialMessage(uint32_t attacker_handle, uint32_t attacker, uint32_t center, uint32_t damage, uint32_t inner_radius, uint32_t outer_radius, uint32_t skip_handles, uint32_t skip_count, uint32_t line_of_sight, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, filter = 0, handle = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, ray = 0, receiver = 0, sender = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	g_esp = g_esp - 0x28u;
	MEM32(g_esp + 4u) = attacker_handle;
	MEM32(g_esp + 8u) = attacker;
	MEM32(g_esp + 0xCu) = center;
	MEM32(g_esp + 0x10u) = damage;
	MEM32(g_esp + 0x14u) = inner_radius;
	MEM32(g_esp + 0x18u) = outer_radius;
	MEM32(g_esp + 0x1Cu) = skip_handles;
	MEM32(g_esp + 0x20u) = skip_count;
	MEM32(g_esp + 0x24u) = line_of_sight;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x54u;
	g_esp = g_esp - 0xA4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = GameObjectFamilies(2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	eax = 0u;
	x86_rep_stos32(ebp_2 + 8u, 0u, 0xAu);
	MEM32(ebp_2 - 0x2Cu) = 0u;
	MEM32(ebp_2 - 0x28u) = 0u;
	MEM32(ebp_2 - 0x24u) = 0u;
	MEM32(ebp_2 - 0x20u) = 0u;
	MEM32(ebp_2 - 0x1Cu) = 0u;
	MEM32(ebp_2 - 0x18u) = 0u;
	MEM32(ebp_2 - 0x14u) = 0u;
	MEM32(ebp_2 - 0x10u) = 0u;
	MEM32(ebp_2 - 0xCu) = 0u;
	MEM32(ebp_2 - 8u) = 0u;
	MEM32(ebp_2 - 4u) = 0u;
	MEM32(ebp_2 + 8u) = 0x20u;
	t1 = MEM32(esi_2 + 0x20Cu);
	MEM32(ebp_2 + 4u) = 0u;
	if ((int32_t)t1 > 0)
	{
		MEM32(ebp_2 + 0x34u) = 0x10u;
		do
		{
			ecx = MEM32(MEM32(ebp_2 + 0x34u) + esi_2);
			MEM32(ebp_2 - 0x4Cu) = ecx;
			if (ecx != ebx_2)
			{
				eax = MEM32(ecx + 0x28u);
				edx = 0u;
				MEM32(ebp_2 - 0x50u) = eax;
				MEM32(ebp_2) = 0u;
				if ((int32_t)ebx_2 < (int32_t)eax)
				{
					for (;;)
					{
						esi_2 = MEM32((MEM32(ecx) + 0x1Cu) * edx + MEM32(ecx + 0x24u));
						MEM32(ebp_2 + 0x50u) = esi_2;
						if ((int32_t)(esi_2 & 0x7F800000u) > 0)
						{
							if (esi_2 != GameObjectLastHandle)
							{
								g_esp = g_esp - 4u;
								MEM32(g_esp) = esi_2;
								handle = MEM32(g_esp);
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								MEM32(ebp_2 + 0x3Cu) = eax;
								edi_2 = eax;
								g_esp = g_esp + 4u;
							}
							else
							{
								edi_2 = GameObjectLastObject;
								MEM32(ebp_2 + 0x3Cu) = edi_2;
							}
							eax = ((int32_t)esi_2 >> 11) & 0x7Fu;
							MEM32(ebp_2 + 0x4Cu) = ebx_2;
							if ((int32_t)eax >= 0x46 && (int32_t)eax <= 0x4D)
								MEM32(ebp_2 + 0x4Cu) = 1u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(edi_2 + 0x194u);
							eax = x86_call(vcSceneObjectGetFlags_entry, 0x0001B4D8u, 0);
							g_esp = g_esp + 4u;
							if ((eax & 0x10u) == 0u)
							{
								ebx_2 = MEM32(ebp_2 + 0x78u);
								eax = 0u;
								if ((int32_t)ebx_2 > 0)
								{
									edx = ebx_2 - 1u;
									do
									{
										edi_2 = MEM32(ebp_2 + 0x74u) + eax * 4u;
										if (esi_2 == MEM32(edi_2))
										{
											MEM32(ebp_2 + 0x4Cu) = 1u;
											if ((int32_t)eax < (int32_t)edx)
											{
												x86_rep_movs32(edi_2, edi_2 + 4u, edx - eax);
												esi_2 = MEM32(ebp_2 + 0x50u);
											}
											eax = ebx_2;
											edx--;
											ebx_2--;
										}
										eax++;
									} while ((int32_t)eax < (int32_t)ebx_2);
									edi_2 = MEM32(ebp_2 + 0x3Cu);
									MEM32(ebp_2 + 0x78u) = ebx_2;
								}
								if (MEM32(ebp_2 + 0x4Cu) == 0u)
								{
									eax = MEM32(ebp_2 + 0x7Cu);
									MEM32(ebp_2 + 0x4Cu) = edi_2 + 8u;
									if (eax != 1u)
									{
										MEM32(ebp_2 + 0x50u) = ebp_2 + 0x40u;
										ebx_2 = MEM32(ebp_2 + 0x4Cu);
										ecx = MEM32(ebp_2 + 0x64u);
										eax = MEM32(ebp_2 + 0x50u);
										f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
										t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
										MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
										MEMF(eax + 4u) = (float)f1;
										MEMF(eax + 8u) = (float)t2;
										MEM32(ebp_2 + 0x50u) = ebp_2 + 0x40u;
										ebx_2 = MEM32(ebp_2 + 0x50u);
										t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
										f0 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
										if (!(0.0f >= f0))
										{
											f0 = x87_round(sqrt(f0));
											f1 = x87_round(1.0 / f0);
											f3 = f1;
											t4 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
											t5 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
											t6 = x87_round(f3 * FLOAT_AT(ebx_2));
											MEMF(ebx_2 + 8u) = (float)t4;
											MEMF(ebx_2 + 4u) = (float)t5;
											MEMF(ebx_2) = (float)t6;
											MEMF(ebp_2 + 0x38u) = (float)f0;
										}
										else
											MEMF(ebp_2 + 0x38u) = (float)f0;
										if (FLOAT_AT(ebp_2 + 0x38u) <= FLOAT_AT(ebp_2 + 0x70u))
										{
											if (!(FLOAT_AT(ebp_2 + 0x38u) <= FLOAT_AT(ebp_2 + 0x6Cu)))
												MEMF(ebp_2 + 0x10u) = (float)x87_round(x87_round(1.0 - x87_round(x87_round(FLOAT_AT(ebp_2 + 0x38u) - FLOAT_AT(ebp_2 + 0x6Cu)) / x87_round(FLOAT_AT(ebp_2 + 0x70u) - FLOAT_AT(ebp_2 + 0x6Cu)))) * FLOAT_AT(ebp_2 + 0x68u));
											else
												MEM32(ebp_2 + 0x10u) = MEM32(ebp_2 + 0x68u);
											ecx = MEM32(MEM32(ebp_2 + 0x3Cu) + 0x194u);
											eax = MEM32(ebp_2 + 0x64u);
											MEM32(ebp_2 + 0x18u) = MEM32(eax);
											edx = MEM32(eax + 4u);
											eax = MEM32(eax + 8u);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = 0x28u;
											MEM32(ebp_2 + 0x1Cu) = edx;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ebp_2 + 8u;
											MEM32(ebp_2 + 0x14u) = ecx;
											ecx = MEM32(ebp_2 + 0x5Cu);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = esi_2;
											MEM32(ebp_2 + 0xCu) = ecx;
											MEM32(ebp_2 + 0x20u) = eax;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ecx;
											f0 = FLOAT_AT(ebp_2 + 0x40u);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = 0xF001u;
											MEMF(ebp_2 + 0x24u) = (float)-f0;
											MEMF(ebp_2 + 0x28u) = (float)-FLOAT_AT(ebp_2 + 0x44u);
											MEMF(ebp_2 + 0x2Cu) = (float)-FLOAT_AT(ebp_2 + 0x48u);
											message_id = MEM32(g_esp);
											sender = MEM32(g_esp + 4u);
											receiver = MEM32(g_esp + 8u);
											data = MEM32(g_esp + 0xCu);
											data_size = MEM32(g_esp + 0x10u);
											arg5 = 0u;
											GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi_2);
											g_esp = g_esp + 0x14u;
										}
									}
									else
									{
										MEM32(ebp_2 + 0x50u) = ebp_2 + 0x40u;
										ebx_2 = MEM32(ebp_2 + 0x4Cu);
										ecx = MEM32(ebp_2 + 0x64u);
										eax = MEM32(ebp_2 + 0x50u);
										f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
										t7 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
										MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
										MEMF(eax + 4u) = (float)f1;
										MEMF(eax + 8u) = (float)t7;
										MEM32(ebp_2 + 0x50u) = ebp_2 + 0x40u;
										ebx_2 = MEM32(ebp_2 + 0x50u);
										t8 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
										f0 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
										if (!(0.0f >= f0))
										{
											f0 = x87_round(sqrt(f0));
											f1 = x87_round(1.0 / f0);
											f3 = f1;
											t9 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
											t10 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
											t11 = x87_round(f3 * FLOAT_AT(ebx_2));
											MEMF(ebx_2 + 8u) = (float)t9;
											MEMF(ebx_2 + 4u) = (float)t10;
											MEMF(ebx_2) = (float)t11;
											MEMF(ebp_2 + 0x30u) = (float)f0;
										}
										else
											MEMF(ebp_2 + 0x30u) = (float)f0;
										if (x87_round(FLOAT_AT(ebp_2 + 0x70u) * 1e+01) >= FLOAT_AT(ebp_2 + 0x30u))
										{
											eax = MEM32(ebp_2 + 0x64u);
											f0 = FLOAT_AT(ebp_2 + 0x30u);
											ecx = MEM32(eax);
											t12 = FLOAT_AT(ebp_2 + 0x70u);
											edx = MEM32(eax + 4u);
											MEM32(ebp_2 - 0x40u) = MEM32(eax + 8u);
											MEM32(ebp_2 - 0x34u) = MEM32(ebp_2 + 0x48u);
											MEM32(ebp_2 - 0x48u) = ecx;
											ecx = MEM32(ebp_2 + 0x40u);
											MEM32(ebp_2 - 0x44u) = edx;
											edx = MEM32(ebp_2 + 0x44u);
											MEM32(ebp_2 - 0x3Cu) = ecx;
											MEM32(ebp_2 - 0x38u) = edx;
											if (!(f0 < t12))
												MEM32(ebp_2 - 0x30u) = MEM32(ebp_2 + 0x70u);
											else
												MEM32(ebp_2 - 0x30u) = MEM32(ebp_2 + 0x30u);
											eax = MEM32(ebp_2 + 0x60u);
											if (eax == 0u)
												MEM32(ebp_2 - 0x2Cu) = 0u;
											else
												MEM32(ebp_2 - 0x2Cu) = MEM32(eax + 0x194u);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ebp_2 - 0x2Cu;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = 0u;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ebp_2 - 0x48u;
											MEM32(ebp_2 - 0x24u) = 0xF00u;
											ray = MEM32(g_esp);
											filter = MEM32(g_esp + 4u);
											hit = MEM32(g_esp + 8u);
											SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
											g_esp = g_esp + 0xCu;
											if (eax != 0u)
											{
												g_esp = g_esp - 4u;
												MEM32(g_esp) = MEM32(ebp_2 - 0x20u);
												eax = x86_call(vcSceneObjectGetUser_entry, 0x0001B65Bu, 0);
												g_esp = g_esp + 4u;
												if (eax == esi_2)
												{
													if (!(FLOAT_AT(ebp_2 - 0x1Cu) <= FLOAT_AT(ebp_2 + 0x6Cu)))
														MEMF(ebp_2 + 0x10u) = (float)x87_round(x87_round(1.0 - x87_round(x87_round(FLOAT_AT(ebp_2 - 0x1Cu) - FLOAT_AT(ebp_2 + 0x6Cu)) / x87_round(FLOAT_AT(ebp_2 + 0x70u) - FLOAT_AT(ebp_2 + 0x6Cu)))) * FLOAT_AT(ebp_2 + 0x68u));
													else
														MEM32(ebp_2 + 0x10u) = MEM32(ebp_2 + 0x68u);
													ecx = MEM32(ebp_2 - 0xCu);
													eax = MEM32(ebp_2 + 0x5Cu);
													MEM32(ebp_2 + 0x14u) = MEM32(ebp_2 - 0x20u);
													edx = MEM32(ebp_2 - 8u);
													g_esp = g_esp - 4u;
													MEM32(g_esp) = 0x28u;
													MEM32(ebp_2 + 0x1Cu) = edx;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = ebp_2 + 8u;
													MEM32(ebp_2 + 0x18u) = ecx;
													ecx = MEM32(ebp_2 - 4u);
													g_esp = g_esp - 4u;
													MEM32(g_esp) = esi_2;
													MEM32(ebp_2 + 0xCu) = eax;
													MEM32(ebp_2 + 0x20u) = ecx;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = eax;
													f0 = FLOAT_AT(ebp_2 + 0x40u);
													g_esp = g_esp - 4u;
													MEM32(g_esp) = 0xF001u;
													MEMF(ebp_2 + 0x24u) = (float)-f0;
													MEMF(ebp_2 + 0x28u) = (float)-FLOAT_AT(ebp_2 + 0x44u);
													MEMF(ebp_2 + 0x2Cu) = (float)-FLOAT_AT(ebp_2 + 0x48u);
													message_id = MEM32(g_esp);
													sender = MEM32(g_esp + 4u);
													receiver = MEM32(g_esp + 8u);
													data = MEM32(g_esp + 0xCu);
													data_size = MEM32(g_esp + 0x10u);
													arg5 = 0u;
													GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi_2);
													g_esp = g_esp + 0x14u;
												}
											}
										}
									}
								}
							}
						}
						eax = MEM32(ebp_2 - 0x50u);
						ebx_2 = 0u;
						edx = MEM32(ebp_2) + 1u;
						MEM32(ebp_2) = edx;
						if ((int32_t)eax <= (int32_t)edx)
							break;
						ecx = MEM32(ebp_2 - 0x4Cu);
					}
					esi_2 = GameObjectFamilies(2);
				}
			}
			ecx = MEM32(esi_2 + 0x20Cu);
			edx = MEM32(ebp_2 + 0x34u) + 4u;
			eax = MEM32(ebp_2 + 4u) + 1u;
			MEM32(ebp_2 + 4u) = eax;
			MEM32(ebp_2 + 0x34u) = edx;
		} while ((int32_t)eax < (int32_t)ecx);
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2 + 0x54u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x28u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Brings the objects up to vcGameTime: goes over each type's ring of objects alive, freeing the
   destroyed ones' entries; for each one not paused, nor its type, counts its timer down and sends it the
   timer message (0xFFFB) when it runs out, runs its update with the time elapsed (in milliseconds and in
   seconds) and does its change of state. Then delivers the queued messages. */
void GameObjectsUpdate(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t eax_2 = 0, ebx = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, data = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, entry_pointer = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message = 0, type_record = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0;

	eax = vcGameTime;
	edx = GameObjectTime;
	t1 = eax;
	ecx = t1 - edx;
	g_esp = g_esp - 0x2Cu;
	MEM32(g_esp + 4u) = ecx;
	if (t1 == edx)
	{
		g_esp = g_esp + 0x2Cu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	MEM32(g_esp + 0x14u) = ecx;
	f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = 0u;
	edx = GameObjectFamilies_VA + 0x4u;
	GameObjectTime = eax;
	MEMF(g_esp + 0x14u) = (float)x87_round(f0 * 0.001f);
	MEM16(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x24u) = eax;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x18u) = 0xFFFBu;
	MEM32(g_esp + 0x10u) = GameObjectFamilies_VA + 0x4u;
	for (;;)
	{
		eax = MEM32(edx);
		stack = eax + 0x10u;
		if (eax != ecx)
		{
			t2 = MEM32(eax + 0x20Cu);
			MEM32(g_esp + 0xCu) = ecx;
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
							MEM32(g_esp + 8u) = ecx;
							do
							{
								edx = MEM32(ebp + 0x24u);
								esi = (MEM32(ebp) + 0x1Cu) * (int16_t)eax_2;
								eax = MEM32(esi + edx);
								ebx = MEM16(esi + edx + 0x14u);
								esi += edx;
								MEM32(g_esp) = esi;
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
												eax -= MEM32(g_esp + 4u);
												MEM32(esi + 0x18u) = eax;
												if ((int32_t)eax <= 0)
												{
													data = 0u;
													message = g_esp + 0x18u;
													MEM32(esi + 0x18u) = 0xFFFFFFFFu;
													entry_pointer = g_esp;
													type_record = ebp;
													MEM32(g_esp + 0x20u) = MEM32(esi);
													GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, &ignored_2, &ignored_3);
													esi = MEM32(g_esp);
												}
											}
											eax = MEM32(esi + 8u);
											if (eax != 0u)
											{
												arg4 = MEM32(g_esp + 0x14u);
												arg3 = MEM32(g_esp + 4u);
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
								t3 = MEM32(g_esp + 8u);
								eax_2 = (uint16_t)ebx;
								MEM32(g_esp + 8u) = t3 - 1u;
							} while (t3 != 1u);
							edx = MEM32(g_esp + 0x10u);
						}
					}
					ecx = MEM32(edx);
					esi = MEM32(ecx + 0x20Cu);
					eax = MEM32(g_esp + 0xCu) + 1u;
					MEM32(g_esp + 0xCu) = eax;
					stack = stack + 4u;
				} while ((int32_t)eax < (int32_t)esi);
			}
		}
		edx += 4u;
		MEM32(g_esp + 0x10u) = edx;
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
	uint32_t data = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, entry_pointer = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message = 0, type_record = 0;
	uint32_t stack_2C = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	ebp = 0u;
	ecx = GameObjectFamilies_VA + 0x4u;
	vcGameTime = 0u;
	GameObjectTime = 0u;
	g_esp = g_esp - 0x28u;
	MEM32(g_esp + 0xCu) = GameObjectFamilies_VA + 0x4u;
	do
	{
		eax = MEM32(ecx);
		stack_2C = eax + 0x10u;
		if (eax != ebp)
		{
			MEM32(g_esp + 8u) = 0x7Fu;
			do
			{
				edi = MEM32(stack_2C);
				if (edi != ebp)
				{
					ecx = MEM32(edi + 0x34u);
					eax_2 = MEM16(edi + 0x32u);
					if ((int32_t)ebp < (int32_t)ecx)
					{
						MEM32(g_esp + 4u) = ecx;
						do
						{
							edx = MEM32(edi + 0x24u);
							esi = (MEM32(edi) + 0x1Cu) * (int16_t)eax_2;
							ebx = MEM16(esi + edx + 0x14u);
							esi += edx;
							MEM32(g_esp + 0x10u) = 1u;
							t1 = MEM32(esi) & 0x7F800000u;
							eax = esi;
							MEM32(g_esp) = eax;
							if (t1 != 0u)
							{
								if (MEM32(esi + 4u) != ebp)
								{
									eax = MEM32(esi);
									MEM32(g_esp + 0x20u) = GameObjectTime;
									data = g_esp + 0x10u;
									MEM32(g_esp + 0x1Cu) = eax;
									message = g_esp + 0x14u;
									entry_pointer = g_esp;
									MEM16(g_esp + 0x24u) = ebp;
									MEM32(g_esp + 0x14u) = 0xFFFAu;
									MEM32(g_esp + 0x18u) = ebp;
									type_record = edi;
									MEM16(esi + 0xCu) = 0x7FFFu;
									GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, &ignored_2, &ignored_3);
									eax = MEM32(g_esp);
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
							t2 = MEM32(g_esp + 4u);
							eax_2 = (uint16_t)ebx;
							MEM32(g_esp + 4u) = t2 - 1u;
						} while (t2 != 1u);
					}
					edi = MEM32(edi + 0x14u);
					if (edi != ebp)
						x86_icall(edi, 0x0001E2DFu, 0x0001E2E1u, 0);
				}
				t3 = MEM32(g_esp + 8u);
				eax = t3 - 1u;
				stack_2C = stack_2C + 4u;
				MEM32(g_esp + 8u) = eax;
			} while (t3 != 1u);
			ecx = MEM32(g_esp + 0xCu);
		}
		ecx += 4u;
		MEM32(g_esp + 0xCu) = ecx;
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
	uint32_t screen_handle = 0;

	screen_handle = GameRootScreen;
	return screen_handle;
}

/* Initializes input, pads, game objects and random state by calling vcPadUpdate, GameObjectsUpdate,
   vcRandomReset and related setup functions. */
void GameStart(uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t action = 0, active = 0, eax = 0, edx = 0, enabled = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_handle = 0, name = 0, player_index = 0, screen = 0, two_players = 0;

	eax = LevelHasTwoPlayerStandIns();
	enabled = 0u;
	esi = eax;
	GameQuitRequested = 0u;
	HUDVisible = 0u;
	vcPadSetVibrationEnabled(enabled, &ignored, &ignored_2, &ignored_3);
	vcPadUpdate();
	TimedEventPoolsReset(&ignored, p_ebx);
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
	LevelAIInitialize(&ignored, p_ebx, p_ebp, &esi, p_edi);
	GameObjectsUpdate(&ignored, &ignored_2, &edx);
	ScreenFamilyClearEntries(&ignored, p_edi);
	action = 0xFFFFFFFFu;
	level_handle = LevelInPlay;
	LevelMusicPlayAction(level_handle, action, &ignored, &edx, p_edi);
	x86_call(vcRandomReset_entry, 0x0001FED9u, 0);
	active = 1u;
	vcPadPlaybackSetActive(active);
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
	LevelMusicPlayAction(level_handle, action, &ignored, &edx, &edi);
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
uint32_t GameFrameUpdate(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	uint32_t angle_delta = 0, angles = 0, arg5 = 0, camera = 0, camera_2 = 0, data = 0, data_size = 0, eax = 0, esi_2 = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, message_id = 0, node = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, pitch = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, position = 0, roll = 0, screen = 0, screen_handle = 0, screen_handle_2 = 0, screen_handle_3 = 0, sender = 0;

	g_esp = g_esp - 0x24u;
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_2, &esi, &edi);
	if (Players(0) == 0u)
		GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
	else
	{
		eax = GameplayLevelIsOn();
		if (eax == 0u)
			GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
		else
		{
			player_handle_2 = Players(0);
			PlayerReadPad(player_handle_2);
			EntityAIPoolUpdate();
			TimerUpdateAll(&ignored, &ebx);
			GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
			TimedEventsSetTime();
		}
	}
	screen_handle = GameRootScreen;
	if (screen_handle != 0u)
	{
		if (screen_handle != GameObjectLastHandle)
		{
			screen_handle_2 = screen_handle;
			GameObjectFromHandle(screen_handle_2, &screen, &ignored_3, &ignored_2);
			esi_2 = screen;
			screen_handle = GameRootScreen;
		}
		else
			esi_2 = GameObjectLastObject;
		data_size = 0u;
		data = 0u;
		screen_handle_3 = screen_handle;
		sender = 0u;
		message_id = 0x32CBu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, screen_handle_3, data, data_size, arg5, &ignored, &ignored_3, &ignored_2, &esi_2);
		eax = 1u;
		if ((1u & MEM8(esi_2 + 0x14u)) != 0u)
			GameLoopExit = eax;
	}
	x86_call(vcObjectReleaseQueued_entry, 0x0002000Cu, 0);
	ignored_2 = g_edx;
	if (Players(0) != 0u)
	{
		eax = GameplayLevelIsOn();
		if (eax != 0u)
		{
			player_handle_2 = Players(0);
			PlayerCameraUpdateByHandle(edi, player_handle_2, &ignored, &ebx, &ebp);
			node_handle_2 = OpeningCameraNode;
			if (node_handle_2 == 0u)
			{
				g_esp = g_esp + 0x24u;
				QuadtreeRefreshObjects(&eax, &ignored_2);
				return eax;
			}
			player_handle = Players(0);
			if (player_handle != GameObjectLastHandle)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player, &ignored_3, &ignored_2);
				node_handle_2 = OpeningCameraNode;
				player_2 = player;
			}
			else
				player_2 = GameObjectLastObject;
			if (node_handle_2 != GameObjectLastHandle)
			{
				node_handle_3 = node_handle_2;
				GameObjectFromHandle(node_handle_3, &node, &ignored_3, &ignored_2);
			}
			else
				node = GameObjectLastObject;
			if (player_2 != 0u && node != 0u)
			{
				camera = PlayerView_camera(Player_view_VA(player_2));
				if (camera != 0u)
				{
					roll = g_esp + 8u;
					pitch = g_esp + 4u;
					heading = g_esp;
					matrix = camera + 0xCu;
					MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
					position = g_esp + 0x18u;
					angles = g_esp + 0xCu;
					node_handle_3 = OpeningCameraNode;
					NodeGetPlacement(node_handle_3, angles, position);
					node_handle = OpeningCameraNode;
					camera_2 = PlayerView_camera(Player_view_VA(player_2));
					MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(g_esp + 0xCu));
					angle_delta = g_esp;
					node_handle_3 = node_handle;
					MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(g_esp + 0x10u));
					MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(g_esp + 0x14u));
					GameObjectSetPlacement(node_handle_3, angle_delta, camera_2);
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
uint32_t GameFrameProcess(uint32_t ebx, uint32_t ebp, uint32_t edi)
{
	uint32_t arg0 = 0, arg5 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, data = 0, data_size = 0, depth = 0, draw_flags = 0, draw_view = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, object_handle = 0, orientation = 0, orientation_2 = 0, player = 0, player_handle = 0, player_handle_2 = 0, position = 0, position_2 = 0, screen = 0, screen_2 = 0, screen_handle = 0, screen_handle_2 = 0, screen_handle_3 = 0, sender = 0, use_flat_color = 0, view = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0;

	screen_handle = GameRootScreen;
	if (screen_handle != GameObjectLastHandle)
	{
		screen_handle_2 = screen_handle;
		GameObjectFromHandle(screen_handle_2, &screen, &ignored, &ignored_2);
		screen_2 = screen;
		screen_handle = GameRootScreen;
	}
	else
		screen_2 = GameObjectLastObject;
	if (screen_handle == 0u || screen_2 == 0u)
	{
		GameLoopExit = 1u;
		return screen_handle;
	}
	if ((uint32_t)Screen_port(screen_2) != 0xFFFFFFFFu)
		PlayerPadCheck();
	player_handle = Players(0);
	if (player_handle != 0u)
	{
		player_handle_2 = player_handle;
		PlayerRenderView(player_handle_2, &eax, &ignored_2, &ebx, &ebp);
		return eax;
	}
	if ((uint32_t)CameraNodeActive != 0u)
	{
		position = CameraNodeTransform_VA;
		orientation_2 = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		camera = Screen_camera(screen_2);
		CameraBuildViewProjectionMatrices(camera, orientation_2, position);
		player = 0u;
		position_2 = CameraNodeTransform_VA;
		orientation = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		vcSoundSetListener(orientation, position_2, player, &ignored_3, &ignored_2);
	}
	camera = Screen_camera(screen_2);
	ObjectListsReset(camera);
	camera = Screen_camera(screen_2);
	SceneBoundsTreeQueueDraws(camera);
	camera = Screen_camera(screen_2);
	CameraSortDrawLists(camera);
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 0u;
	camera = Screen_camera(screen_2);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored_3, &ignored_2);
	camera = Screen_camera(screen_2);
	ScreenFrameUpdate(camera);
	data_size = 0u;
	data = 0u;
	screen_handle_3 = GameRootScreen;
	sender = 0u;
	message_id = 0x32C8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, screen_handle_3, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
	camera = MEM32(screen_2 + 0x10u);
	SkyNodesRender(camera);
	draw_flags = 0u;
	use_flat_color = 0u;
	draw_view = MEM32(screen_2 + 0x10u);
	LevelTerrainDraw(draw_view, use_flat_color, draw_flags, &ignored_3, &screen_2, &edi);
	camera = MEM32(screen_2 + 0x10u);
	CameraDrawQueued(camera, &ignored_3, &ignored);
	ecx = MEM32(screen_2 + 0x10u);
	camera = ecx;
	WaterNodesUpdateWithThunder(ecx, camera);
	data_size = 0u;
	data = 0u;
	screen_handle_3 = GameRootScreen;
	sender = 0u;
	message_id = 0x32C9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, screen_handle_3, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
	camera = MEM32(screen_2 + 0x10u);
	ScreenUpdate(camera, &ignored_3, &ignored);
	arg0 = MEM32(screen_2 + 0x10u);
	LightingRenderStatesReset(arg0, &ignored_3, &ecx, &ebx, &ebp, &screen_2, &edi);
	ebx_2 = MEM32(GameObjectFamilies(11) + 0x50u);
	eax = MEM32(ebx_2 + 0x28u);
	ebp_2 = 0u;
	saved_eax = eax;
	if ((int32_t)eax > 0)
	{
		do
		{
			ecx = MEM32(ebx_2 + 0x24u);
			edi_2 = MEM32((MEM32(ebx_2) + 0x1Cu) * ebp_2 + ecx);
			if ((int32_t)(edi_2 & 0x7F800000u) > 0)
			{
				object_handle = edi_2;
				GameObjectGetAttachedObject(object_handle, &eax, &ecx);
				node_handle = edi_2;
				saved_eax_2 = eax;
				WaterNodeGetKind(node_handle, &eax, &ecx);
				if (eax == 2u)
				{
					view = MEM32(screen_2 + 0x10u);
					handle = saved_eax_2;
					LensFlareDraw(edi_2, handle, view, &ignored_3, &ecx, &ebx_2, &ebp_2, &screen_2);
				}
			}
			ebp_2++;
		} while ((int32_t)ebp_2 < (int32_t)saved_eax);
	}
	data_size = 0u;
	data = 0u;
	screen_handle_3 = GameRootScreen;
	sender = 0u;
	message_id = 0x32CAu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, screen_handle_3, data, data_size, arg5, &ignored_3, &ecx, &ignored_2, &screen_2);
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
uint32_t GameRun(uint32_t ebx, uint32_t ebp, uint32_t screen_handle)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, frame_callback = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, interpolate_callback = 0, update_callback = 0;

	esi = screen_handle;
	if (esi != GameObjectLastHandle)
	{
		screen_handle = esi;
		GameObjectFromHandle(screen_handle, &ignored, &ignored_2, &ignored_3);
	}
	edi = 0u;
	GameRunResult = 0u;
	GameRootScreen = esi;
	OpeningCameraNode = 0u;
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		GameStart(&ebx, &ebp, &edi);
	interpolate_callback = 0x20120u;
	frame_callback = 0x20110u;
	update_callback = 0x1FF70u;
	GameLoopExit = edi;
	GameLoopRun(update_callback, frame_callback, interpolate_callback, &ignored, &edx, &ebx, &ebp, &esi, &edi);
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		edi = GameSessionShutdown(edx, edi);
	eax = GameRunResult;
	GameRootScreen = edi;
	return eax;
}

/* Sets the global at 0x1B09B4 to whether the passed object's +4 word equals 3 and, when it does, sends
   message 0x32CA to the object at +0x348 with GameObjectSendMessage. */
uint32_t GameFrameUpdateStateFlagAndNotify(uint32_t esi, uint32_t view)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, player_view = 0, sender = 0, sniper_screen_handle = 0, sniper_screen_handle_2 = 0;

	player_view = view;
	if (player_view == 0u)
		return esi;
	if ((uint32_t)PlayerView_mode(player_view) != 3u)
	{
		HudPlainGunAmmoGauge = 1u;
		return esi;
	}
	HudPlainGunAmmoGauge = 0u;
	sniper_screen_handle = PlayerView_sniper_screen_handle(player_view);
	if (sniper_screen_handle == 0u)
		return esi;
	data_size = 0u;
	data = 0u;
	sniper_screen_handle_2 = sniper_screen_handle;
	sender = 0u;
	message_id = 0x32CAu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, sniper_screen_handle_2, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	return esi;
}

/* Renders the game frame by clearing the viewport with ScreenClearViewport, rebuilding the object list
   with CameraSortDrawLists, sending messages 0x32C8-0x32CB via GameObjectSendMessage, updating the
   screen with ScreenUpdate, and showing it with ScreenShow, then returns 1. */
uint32_t GameFrameRender(uint32_t ebx, uint32_t screen_handle)
{
	uint32_t arg0 = 0, arg5 = 0, camera = 0, camera_2 = 0, camera_3 = 0, camera_4 = 0, clear_color = 0, clear_depth = 0, color = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, data = 0, data_size = 0, depth = 0, draw_flags = 0, draw_view = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, orientation = 0, orientation_2 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, position = 0, position_2 = 0, receiver = 0, screen = 0, screen_2 = 0, screen_handle_2 = 0, sender = 0, use_flat_color = 0, view = 0;
	uint32_t stack = 0, stack_14 = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0;

	ebp = screen_handle;
	if (ebp != GameObjectLastHandle)
	{
		screen_handle = ebp;
		GameObjectFromHandle(screen_handle, &screen, &ignored, &ignored_2);
		screen_2 = screen;
	}
	else
		screen_2 = GameObjectLastObject;
	edi = 0u;
	if (screen_2 == 0u)
		return ebx;
	if ((uint32_t)CameraNodeActive == 0u)
	{
		player_handle_2 = Players(0);
		if (player_handle_2 != 0u)
		{
			if (player_handle_2 != GameObjectLastHandle)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			}
			else
				player = GameObjectLastObject;
			camera_2 = PlayerView_camera(Player_view_VA(player));
			stack = ebx;
			camera_4 = camera_2;
			camera = Screen_camera(screen_2);
			CameraCopy(camera, camera_4);
			camera_3 = camera_2;
			ebx_2 = camera_2 + 0xCu;
			orientation_2 = ebx_2;
			camera = Screen_camera(screen_2);
			CameraBuildViewProjectionMatrices(camera, orientation_2, camera_3);
			player_2 = 0u;
			camera_4 = camera_2;
			orientation = ebx_2;
			vcSoundSetListener(orientation, camera_4, player_2, &ignored_3, &ignored_2);
			player_handle_2 = Players(0);
			ebx = stack;
			if (player_handle_2 != GameObjectLastHandle)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			}
			else
				player = GameObjectLastObject;
			edi = player + 0x50u;
		}
	}
	else
	{
		position = CameraNodeTransform_VA;
		orientation_2 = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		camera = Screen_camera(screen_2);
		CameraBuildViewProjectionMatrices(camera, orientation_2, position);
		player_2 = 0u;
		position_2 = CameraNodeTransform_VA;
		orientation = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		vcSoundSetListener(orientation, position_2, player_2, &ignored_3, &ignored_2);
	}
	camera = Screen_camera(screen_2);
	ObjectListsReset(camera);
	camera = Screen_camera(screen_2);
	SceneBoundsTreeQueueDraws(camera);
	camera = Screen_camera(screen_2);
	CameraSortDrawLists(camera);
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 1u;
	camera = Screen_camera(screen_2);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored_3, &ignored_2);
	camera = Screen_camera(screen_2);
	ScreenFrameUpdate(camera);
	data_size = 0u;
	data = 0u;
	screen_handle_2 = ebp;
	sender = 0u;
	message_id = 0x32C8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, screen_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
	camera = MEM32(screen_2 + 0x10u);
	SkyNodesRender(camera);
	draw_flags = 0u;
	use_flat_color = 0u;
	draw_view = MEM32(screen_2 + 0x10u);
	LevelTerrainDraw(draw_view, use_flat_color, draw_flags, &ignored_3, &screen_2, &edi);
	camera = MEM32(screen_2 + 0x10u);
	CameraDrawQueued(camera, &ignored_3, &ecx);
	camera = MEM32(screen_2 + 0x10u);
	WaterNodesUpdateWithThunder(ecx, camera);
	data_size = 0u;
	data = 0u;
	screen_handle_2 = ebp;
	sender = 0u;
	message_id = 0x32C9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, screen_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
	camera = MEM32(screen_2 + 0x10u);
	ScreenUpdate(camera, &ignored_3, &ignored);
	arg0 = MEM32(screen_2 + 0x10u);
	LightingRenderStatesReset(arg0, &ignored_3, &ignored, &ebx, &ebp, &screen_2, &edi);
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
		screen_2 = GameFrameUpdateStateFlagAndNotify(screen_2, view);
	}
	eax = MEM32(screen_2 + 0x20u);
	if (eax != 0u)
	{
		data_size = 0u;
		data = 0u;
		receiver = eax;
		sender = 0u;
		message_id = 0x32CAu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
	}
	confirm_dialog_screen_handle = ConfirmDialogHandleMode1;
	stack = 0u;
	stack_14 = 0u;
	if (confirm_dialog_screen_handle == 0u)
	{
		confirm_dialog_screen_handle = ConfirmDialogHandleMode2;
		if (confirm_dialog_screen_handle == 0u)
		{
			receiver = ebp;
			sender = 0u;
			message_id = 0x32CAu;
			data = stack_14;
			data_size = stack;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
			stack_24 = 0u;
			stack_28 = 0u;
			stack_2C = ebp;
		}
		else
		{
			confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
			sender = 0u;
			message_id = 0x32CAu;
			data = stack_14;
			data_size = stack;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, confirm_dialog_screen_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
			stack_24 = 0u;
			stack_28 = 0u;
			stack_2C = ConfirmDialogHandleMode2;
		}
	}
	else
	{
		confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
		sender = 0u;
		message_id = 0x32CAu;
		data = stack_14;
		data_size = stack;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, confirm_dialog_screen_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
		stack_24 = 0u;
		stack_28 = 0u;
		stack_2C = ConfirmDialogHandleMode1;
	}
	sender = 0u;
	message_id = 0x32CBu;
	receiver = stack_2C;
	data = stack_28;
	data_size = stack_24;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &screen_2);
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
	uint32_t confirm_dialog_screen = 0, confirm_dialog_screen_2 = 0, confirm_dialog_screen_handle = 0, ebp = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen_handle = 0;
	uint32_t t1 = 0, t2 = 0;

	edi = modal_screen;
	if (edi != GameObjectLastHandle)
	{
		confirm_dialog_screen_handle = edi;
		GameObjectFromHandle(confirm_dialog_screen_handle, &confirm_dialog_screen, &ignored, &ignored_2);
		confirm_dialog_screen_2 = confirm_dialog_screen;
	}
	else
		confirm_dialog_screen_2 = GameObjectLastObject;
	ebp = 0u;
	if ((uint32_t)ConfirmDialogScreen_result(confirm_dialog_screen_2) == 0u)
	{
		ebx = 0x21u;
		do
		{
			vcPadUpdate();
			PadOpenStateChangeNotify(&ignored_3, &ignored_2, &confirm_dialog_screen_2, &edi);
			screen_handle = edi;
			ebx = GameFrameRender(ebx, screen_handle);
			MEM32(confirm_dialog_screen_2 + 0x15Cu) = MEM32(confirm_dialog_screen_2 + 0x15Cu) + ebx;
		} while (MEM32(confirm_dialog_screen_2 + 0x164u) == ebp);
	}
	ebx = MEM32(confirm_dialog_screen_2 + 0x164u);
	screen_handle = edi;
	ScreenClose(screen_handle, &ignored, p_edx);
	t1 = MEM32(confirm_dialog_screen_2 + 0x168u);
	*p_eax = t1 - 1u;
	MEM32(confirm_dialog_screen_2 + 0x168u) = ebp;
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
	uint32_t esi = 0, family = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad_port_2 = 0, pause_flag_2 = 0, paused = 0, paused_2 = 0, port = 0, release = 0, start_data = 0, start_data_size = 0, to = 0, type = 0;
	uint32_t saved_max_players = 0;

	g_esp = g_esp - 0x24u;
	saved_max_players = max_players;
	pad_port_2 = pad_port;
	pause_flag_2 = pause_flag;
	GamePaused = pause_flag_2;
	GamePausedPort = 4u;
	if (pad_port_2 <= 4u)
		GamePausedPort = pad_port_2;
	paused = pause_flag_2;
	family = 1u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 2u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 3u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 4u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 5u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 6u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 7u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 8u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 9u;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
	family = 0xAu;
	GameObjectPauseFamily(family, paused, &ignored, &ignored_2);
	paused = pause_flag_2;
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
	paused_2 = pause_flag_2;
	GameLoopSetMaxTicksPerFrame(paused_2);
	port = pad_port_2;
	vcPadIsOpen(port, p_eax, p_edx);
	if (*p_eax == 0u || pause_flag_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	x86_rep_stos32(g_esp, 0u, 9u);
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
		MEM32(g_esp + 0x20u) = 1u;
	}
	from = vcScreenRect_VA;
	to = g_esp;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x18u) = pad_port_2;
	x86_call(vcRectCopy_entry, 0x000246EAu, 2, to, from);
	ignored = g_eax;
	ignored_2 = g_edx;
	start_data_size = 0x24u;
	start_data = g_esp;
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
	uint32_t saved_eax = 0;

	eax = StringTable;
	saved_eax = eax;
	handle = saved_eax;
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
void PadOpenStateChangeNotify(uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t zero = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, message_id = 0, port = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	esi_2 = 0u;
	do
	{
		edi_2 = PadOpenStates(esi_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		port = MEM32(g_esp);
		vcPadIsOpen(port, &eax, &edx);
		g_esp = g_esp + 4u;
		if (edi_2 != eax)
		{
			edx = vcGameTime;
			zero = edi_2 == 0u;
			eax = zero;
			MEM32(g_esp + 8u) = 0u;
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x10u) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xCu;
			MEM32(g_esp + 0xCu) = edx;
			zero = eax == 0u;
			edx = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xF00Au;
			PadOpenStates(esi_2) = eax;
			MEM32(g_esp + 0x20u) = (zero == 0u) + 1u;
			MEM32(g_esp + 0x24u) = esi_2;
			message_id = MEM32(g_esp);
			sender = MEM32(g_esp + 4u);
			receiver = MEM32(g_esp + 8u);
			data = MEM32(g_esp + 0xCu);
			data_size = MEM32(g_esp + 0x10u);
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &edx, &esi_2);
			g_esp = g_esp + 0x14u;
		}
		esi_2++;
	} while ((int32_t)esi_2 < 4);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_edx = edx;
	*p_esi = esi_2;
	*p_edi = edi_2;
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
	uint32_t on_2 = 0;

	on_2 = on;
	GameplayLevelOn = on_2;
	return on_2;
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
	uint32_t active_2 = 0;

	active_2 = active;
	DemoPlaybackActive = active_2;
	return active_2;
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
	uint32_t allocate = 0, ignored = 0, ignored_2 = 0, level = 0, name = 0;

	CampaignProgressReset();
	LevelProgressReset();
	StatsResetAllSlots();
	allocate = 1u;
	StatsSlotValuesRestoreOrAllocate(allocate, &ignored, &ignored_2);
	level = 0u;
	LevelSetCurrent(level);
	name = JACKText_VA;
	SavedGameSetName(name);
	return VeritechChoicesReset();
}

/* stores mode in the global at 0x20F1FC that GameModeGet returns. */
uint32_t GameModeSet(uint32_t mode)
{
	uint32_t mode_2 = 0;

	mode_2 = mode;
	GameMode = mode_2;
	return mode_2;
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
void GameLoopRun(uint32_t update_callback, uint32_t frame_callback, uint32_t interpolate_callback, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = update_callback;
	MEM32(g_esp + 8u) = frame_callback;
	MEM32(g_esp + 0xCu) = interpolate_callback;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	GameLoopPendingTicks = 0u;
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &f0);
	MEMD(g_esp + 0x10u) = f0;
	ebx_2 = MEM32(ebp_2 + 0x10u);
	edi_2 = MEM32(ebp_2 + 8u);
	do
	{
		esi_2 = 0u;
		PerformanceCounterGetSeconds(&ignored, &edx, &f0);
		MEMD(g_esp + 0x18u) = f0;
		if (x87_round(f0 - MEMD(g_esp + 0x10u)) >= 0.032999999821186066)
		{
			do
			{
				if (GameLoopMaxTicksPerFrame <= (int32_t)esi_2 || GameLoopPendingTicks > 0)
					break;
				vcGameTime = vcGameTime + 0x21u;
				x86_icall(edi_2, 0x0010FCD9u, 0x0010FCDBu, 0);
				edx = g_edx;
				MEMD(g_esp + 0x10u) = x87_round(MEMD(g_esp + 0x10u) + 0.032999999821186066);
				esi_2++;
			} while (x87_round(MEMD(g_esp + 0x18u) - MEMD(g_esp + 0x10u)) >= 0.032999999821186066);
		}
		if (vcGameTime != 0u)
		{
			if (x87_round(MEMD(g_esp + 0x18u) - MEMD(g_esp + 0x10u)) >= 0.032999999821186066)
				MEMD(g_esp + 0x10u) = x87_round(MEMD(g_esp + 0x18u) - 0.032999999821186066);
			x86_icall(MEM32(ebp_2 + 0xCu), 0x0010FD2Bu, 0x0010FD2Eu, 0);
			edx = g_edx;
			if ((uint32_t)GameLoopInterpolates != 0u)
			{
				f0_2 = x87_round(x87_round(MEMD(g_esp + 0x18u) - MEMD(g_esp + 0x10u)) * 30.30303046723043);
				GameLoopTickFraction = (float)f0_2;
				if (!(f0_2 < 1.0))
					GameLoopTickFraction_BITS = 0x3F800000u;
				x86_icall(ebx_2, 0x0010FD62u, 0x0010FD64u, 0);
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
				x86_icall(edi_2, 0x0010FD91u, 0x0010FD93u, 0);
				edx = g_edx;
			} while (GameLoopPendingTicks > 0);
		}
		SoundUpdate(&ignored, &edx);
		*p_eax = GameLoopExit;
	} while (*p_eax == 0u);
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
	uint32_t arg0 = 0;

	g_esp = g_esp - 8u;
	arg0 = g_esp;
	x86_call(xapi_QueryPerformanceCounter, 0x00112B0Du, 1, arg0);
	*p_eax = g_eax;
	*p_edx = g_edx;
	*p_f0 = x87_round((double)(int64_t)MEM64(g_esp) * MEMD(PerformanceSecondsPerTick_VA));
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
	g_eax = GameUpdate(g_ebx, g_ebp, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameMainLoopStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameMainLoopStep(g_eax, g_ebx, g_ebp, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSessionCheckEnd_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSessionCheckEnd(g_ecx, g_ebx, g_ebp, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameSessionFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameSessionFrame(g_edx, g_ebx, g_ebp, g_esi);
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
	g_eax = GameSessionRun(g_ebx, g_ebp, g_edi);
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameObjectsSendRadialMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t esi_kept = g_esi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	GameStart(&ebx_out, &ebp_out, &edi_out);
	g_esi = esi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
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
	g_eax = GameFrameUpdate(g_ebx, g_ebp, g_esi, g_edi);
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
	g_eax = GameFrameProcess(g_ebx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameRun_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameRun(g_ebx, g_ebp, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameFrameUpdateStateFlagAndNotify_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = GameFrameUpdateStateFlagAndNotify(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PadOpenStateChangeNotify(&eax_out, &edx_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameLoopRun(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
