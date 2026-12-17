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
	uint32_t eax = 0, events = 0, events_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, skipping_2 = 0;
	double cinema_skip_saved_volume = 0, ignored64 = 0;

	skipping_2 = skipping;
	CinemaSkipping = skipping_2;
	if (skipping_2 == 0u)
	{
		SoundMasterVolumeSet(CinemaSkipSavedVolume_BITS, &ignored, &ignored64);
		SoundPauseSet(0u);
		vcPadSetVibrationEnabled(VibrationOn, &eax, &ignored_2, &ignored_3);
		return eax;
	}
	events = CinemaNodeEventListFromHandle(CinemaPlaying);
	events_2 = events;
	CinemaNodeSetSkipped(CinemaPlaying, 1u);
	GameLoopSetPendingTicks(MEM32(events_2 + 0x18u) - MEM32(events_2 + 0x10u));
	SoundMasterVolumeSet(0u, &ignored, &cinema_skip_saved_volume);
	CinemaSkipSavedVolume = (float)cinema_skip_saved_volume;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
	SoundPauseSet(1u);
	SpeechStreamClose(&eax, &ignored_3);
	return eax;
}

/* Per-frame update that destroys the object at 0x1E61EC, calls vcPadUpdate, builds a start-button prompt
   per player port with vcStringManagerGetText and crt_sprintf, tests vcPad_pressed_a/vcPad_pressed_start
   on vcPads to toggle the pause through CinemaSkipSet, and runs GameObjectsUpdate and the per-player
   PlayerReadPad/PlayerCameraUpdateByHandle updates. */
uint32_t GameUpdate(void)
{
	uint32_t zero = 0;
	uint32_t cinema = 0, confirm_dialog_screen_handle = 0, eax = 0, ecx = 0, events = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, is_open = 0, paused = 0, player_handle = 0, port_2 = 0, screen_handle = 0, string_table = 0, string_table_2 = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	paused = GameIsPaused();
	if (paused != 0u)
		return paused;
	screen_handle = GamePauseScreen;
	if (screen_handle != 0u)
	{
		GameObjectDestroy(screen_handle, &ignored, &ignored_2);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify();
	string_table = StringTableGet();
	string_table_2 = string_table;
	if (Players(0) != 0u)
	{
		is_open = vcPadIsOpen(PlayerPorts(0));
		if (is_open == 0u)
		{
			GameSetPaused(1u, PlayerPorts(0), is_open);
			stack = PlayerPorts(0) + 1u;
			vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_2);
			x86_call(crt_sprintf, 0x0001110Bu, 4, PadReconnectTextBufferUpdate_VA, text, 1u, stack);
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port_2 = PlayerPorts(0);
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle, port_2);
		}
	}
	if (Players(1) != 0u)
	{
		is_open = vcPadIsOpen(PlayerPorts(1));
		if (is_open == 0u)
		{
			GameSetPaused(1u, PlayerPorts(1), is_open);
			stack = PlayerPorts(1) + 1u;
			vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_2);
			x86_call(crt_sprintf, 0x00011180u, 4, PadReconnectTextBufferUpdate_VA, text, 2u, stack);
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port_2 = PlayerPorts(1);
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle, port_2);
		}
	}
	cinema = CinemaPlaying;
	if (cinema == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			PlayerReadPad(Players(0));
			player_handle = Players(1);
			if (player_handle != 0u)
				PlayerReadPad(player_handle);
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &ignored64);
			SoundPauseSet(0u);
			vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				PlayerReadPad(Players(0));
				player_handle = Players(1);
				if (player_handle != 0u)
					PlayerReadPad(player_handle);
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
				events = CinemaNodeEventListFromHandle(cinema);
				if ((int32_t)MEM32(events + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
				else
				{
					CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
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
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
				else
				{
					events = CinemaNodeEventListFromHandle(cinema);
					if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
			}
		}
		else
		{
			eax = eax * 0x210u;
			if (MEM32(eax + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				events = CinemaNodeEventListFromHandle(cinema);
				if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					CinemaSkipSet(1u);
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					player_handle = Players(1);
					if (player_handle != 0u)
						PlayerReadPad(player_handle);
				}
			}
			else
			{
				zero = MEM32(eax + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					events = CinemaNodeEventListFromHandle(cinema);
					if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
				}
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					player_handle = Players(1);
					if (player_handle != 0u)
						PlayerReadPad(player_handle);
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll();
	GameObjectsUpdate(&ignored, &ecx);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	vcObjectReleaseQueued();
	player_handle = Players(0);
	if (player_handle != 0u)
		PlayerCameraUpdateByHandle(player_handle);
	player_handle = Players(1);
	if (player_handle != 0u)
		PlayerCameraUpdateByHandle(player_handle);
	return QuadtreeRefreshObjects();
}

/* Per-frame game update: calls vcPadUpdate and PadOpenStateChangeNotify, creates game objects for each
   Players(n) whose PlayerPorts pad is not vcPadIsOpen (via ScreenCreateTextObjectFromEntity and
   ScreenSetPort), handles pause input with CinemaSkipSet, then runs EntityAIPoolUpdate, TimerUpdateAll,
   GameObjectsUpdate, TimedEventsSetTime and QuadtreeRefreshObjects. */
uint32_t GameMainLoopStep(uint32_t paused)
{
	uint32_t zero = 0;
	uint32_t cinema = 0, confirm_dialog_screen_handle = 0, eax = 0, ecx = 0, events = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, is_open = 0, player_handle = 0, port = 0, screen_handle = 0, string_table = 0, string_table_2 = 0, text = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	if (paused != 0u)
		return paused;
	screen_handle = GamePauseScreen;
	if (screen_handle != 0u)
	{
		GameObjectDestroy(screen_handle, &ignored, &ignored_2);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify();
	string_table = StringTableGet();
	string_table_2 = string_table;
	if (Players(0) != 0u)
	{
		is_open = vcPadIsOpen(PlayerPorts(0));
		if (is_open == 0u)
		{
			GameSetPaused(1u, PlayerPorts(0), is_open);
			stack = PlayerPorts(0) + 1u;
			vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_2);
			x86_call(crt_sprintf, 0x0001110Bu, 4, PadReconnectTextBufferUpdate_VA, text, 1u, stack);
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port = PlayerPorts(0);
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle, port);
		}
	}
	if (Players(1) != 0u)
	{
		is_open = vcPadIsOpen(PlayerPorts(1));
		if (is_open == 0u)
		{
			GameSetPaused(1u, PlayerPorts(1), is_open);
			stack = PlayerPorts(1) + 1u;
			vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_2);
			x86_call(crt_sprintf, 0x00011180u, 4, PadReconnectTextBufferUpdate_VA, text, 2u, stack);
			confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port = PlayerPorts(1);
			PadReconnectText = confirm_dialog_screen_handle;
			ScreenSetPort(confirm_dialog_screen_handle, port);
		}
	}
	cinema = CinemaPlaying;
	if (cinema == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			PlayerReadPad(Players(0));
			player_handle = Players(1);
			if (player_handle != 0u)
				PlayerReadPad(player_handle);
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &ignored64);
			SoundPauseSet(0u);
			vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				PlayerReadPad(Players(0));
				player_handle = Players(1);
				if (player_handle != 0u)
					PlayerReadPad(player_handle);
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
				events = CinemaNodeEventListFromHandle(cinema);
				if ((int32_t)MEM32(events + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
				else
				{
					CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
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
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
				else
				{
					events = CinemaNodeEventListFromHandle(cinema);
					if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						player_handle = Players(1);
						if (player_handle != 0u)
							PlayerReadPad(player_handle);
					}
				}
			}
		}
		else
		{
			eax = eax * 0x210u;
			if (MEM32(eax + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				events = CinemaNodeEventListFromHandle(cinema);
				if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					CinemaSkipSet(1u);
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					player_handle = Players(1);
					if (player_handle != 0u)
						PlayerReadPad(player_handle);
				}
			}
			else
			{
				zero = MEM32(eax + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					events = CinemaNodeEventListFromHandle(cinema);
					if ((int32_t)MEM32(events + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
				}
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					player_handle = Players(1);
					if (player_handle != 0u)
						PlayerReadPad(player_handle);
				}
			}
		}
	}
	EntityAIPoolUpdate();
	TimerUpdateAll();
	GameObjectsUpdate(&ignored, &ecx);
	TimedEventsSetTime();
	MissionMessageQueueUpdate(&ignored, &ecx);
	ChatterLineUpdate(ecx);
	vcObjectReleaseQueued();
	player_handle = Players(0);
	if (player_handle != 0u)
		PlayerCameraUpdateByHandle(player_handle);
	player_handle = Players(1);
	if (player_handle != 0u)
		PlayerCameraUpdateByHandle(player_handle);
	return QuadtreeRefreshObjects();
}

/* The session's once-a-frame callback, which GameLoopRun calls after the frame's ticks: begins the
   mission's end (MissionEndStart) when VersusCheckMatchEnd says it is over, whether a versus match or
   the only player's death; fades and releases the stopped sound buffers (SoundFadeAndReleaseBuffers);
   once a cinema being skipped (CinemaSkipping) has ended, gives the sound its saved volume back,
   unpauses it and sets the vibration back to the player's option; and begins the mission's end without
   its failure check when vcPadPlaybackInputTime is set (a demo interrupted by a pad, or ended). */
uint32_t GameSessionCheckEnd(uint32_t ecx)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, match_over = 0, volume = 0;
	double ignored64 = 0;

	VersusCheckMatchEnd(&match_over, &ecx);
	if (match_over != 0u)
		MissionEndStart(1u, 0xFFFFFFFFu, &ignored, &ecx);
	SoundFadeAndReleaseBuffers(&ignored, &ecx);
	if ((uint32_t)CinemaSkipping != 0u && CinemaPlaying == 0u)
	{
		volume = CinemaSkipSavedVolume_BITS;
		CinemaSkipping = 0u;
		SoundMasterVolumeSet(volume, &ignored, &ignored64);
		SoundPauseSet(0u);
		ecx = VibrationOn;
		vcPadSetVibrationEnabled(ecx, &ignored, &ecx, &ignored_2);
	}
	eax = vcPadPlaybackGetInputTime();
	if (eax != 0u)
		MissionEndStart(0u, 0u, &eax, &ecx);
	return eax;
}

/* The third callback GameSessionRun hands GameLoopRun (GameLoopRun runs it once a frame, with the
   fraction of a tick in 0x23A490, while 0x1B9A3C is set): moves the players' reticles (with the player
   pair's collision flags off while it does) and, while the game is paused (GameIsPaused), runs a loop of
   its own that reads the pads, stops a demo, watches the pads of the players (the "reconnect the
   controller" text 0x7EE), updates the objects and the sound until it is not. It ends with the
   screenshot (ScreenshotSave) when 0x1BC410 is set. */
uint32_t GameSessionFrame(uint32_t ebp)
{
	uint32_t confirm_dialog_screen = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_3 = 0, demo_active = 0, eax = 0, edi = 0, handle_type = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, is_open = 0, level = 0, modal_result = 0, paused = 0, player_handle = 0, port = 0, screen = 0, screen_handle = 0, string_table = 0, string_table_2 = 0, text = 0;
	uint32_t stack_C = 0;

	eax = SessionOpensWithCinema;
	edi = 0u;
	if (eax == 0u)
	{
		paused = GameIsPaused();
		if (paused != 0u)
		{
			eax = GameIsPaused();
			if (eax == 0u)
			{
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave();
			}
			do
			{
				demo_active = DemoPlaybackIsActive();
				if (demo_active != 0u)
				{
					vcPadRecordSetActive(edi);
					DemoPlaybackSetActive(edi);
				}
				vcPadUpdate();
				PadOpenStateChangeNotify();
				confirm_dialog_screen_handle_3 = PadReconnectText;
				if (confirm_dialog_screen_handle_3 == edi)
				{
					screen_handle = GamePauseScreen;
					handle_type = screen_handle & 0x3F800u;
					if (handle_type == 0xD800u)
					{
						ebp = MissionFailedVoiceUpdate(handle_type, ebp, screen_handle);
						screen_handle = GamePauseScreen;
					}
					GameObjectSendMessage(0x32CBu, edi, screen_handle, edi, edi, 0u, &ignored, &ignored_3, &ignored_4);
					screen_handle = GamePauseScreen;
					if (screen_handle != GameObjectLastHandle)
						GameObjectFromHandle(screen_handle, &screen, &ignored_3);
					else
						screen = GameObjectLastObject;
					if (screen == edi)
					{
						GameSetPaused(edi, edi, edi);
						GamePauseScreen = edi;
					}
					string_table = StringTableGet();
					string_table_2 = string_table;
					if (Players(0) != edi)
					{
						is_open = vcPadIsOpen(PlayerPorts(0));
						if (is_open == 0u)
						{
							GameSetPaused(1u, PlayerPorts(0), edi);
							stack_C = PlayerPorts(0) + 1u;
							vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_3);
							x86_call(crt_sprintf, 0x0001157Du, 4, PadReconnectTextBuffer_VA, text, 1u, stack_C);
							confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(edi, PadReconnectTextBuffer_VA, 3u, 1u);
							port = PlayerPorts(0);
							PadReconnectText = confirm_dialog_screen_handle;
							ScreenSetPort(confirm_dialog_screen_handle, port);
						}
					}
					if (Players(1) != edi)
					{
						is_open = vcPadIsOpen(PlayerPorts(1));
						if (is_open == 0u)
						{
							GameSetPaused(1u, PlayerPorts(1), edi);
							stack_C = PlayerPorts(1) + 1u;
							vcStringManagerGetText(string_table_2, 0x7EEu, &text, &ignored_3);
							x86_call(crt_sprintf, 0x000115F0u, 4, PadReconnectTextBuffer_VA, text, 2u, stack_C);
							confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(edi, PadReconnectTextBuffer_VA, 3u, 1u);
							port = PlayerPorts(1);
							PadReconnectText = confirm_dialog_screen_handle;
							ScreenSetPort(confirm_dialog_screen_handle, port);
						}
					}
				}
				else
				{
					if (confirm_dialog_screen_handle_3 != GameObjectLastHandle)
					{
						GameObjectFromHandle(confirm_dialog_screen_handle_3, &confirm_dialog_screen, &ignored_3);
						confirm_dialog_screen_handle_3 = PadReconnectText;
					}
					else
						confirm_dialog_screen = GameObjectLastObject;
					if (confirm_dialog_screen == edi)
						PadReconnectText = edi;
					else
					{
						modal_result = ScreenGetModalResult(confirm_dialog_screen_handle_3);
						if (modal_result != 0u)
						{
							ScreenClose(confirm_dialog_screen_handle_3, PadReconnectText);
							if (GamePauseScreen != edi)
								PadReconnectText = edi;
							else
							{
								GameSetPaused(edi, edi, edi);
								PadReconnectText = edi;
							}
						}
					}
				}
				GameObjectsUpdate(&ignored, &ignored_3);
				if (Players(0) != edi)
				{
					level = LevelGetCurrent();
					if (level != 0x3Au && (uint32_t)GameLoopExit == edi)
					{
						PlayerRenderView(Players(0), &ignored, &ebp);
						player_handle = Players(1);
						if (player_handle != edi)
							PlayerRenderView(player_handle, &ignored, &ebp);
					}
				}
				SoundUpdate(&ignored, &ignored_4);
				QuadtreeRefreshObjects();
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
				return ScreenshotSave();
			}
			if ((uint32_t)CinemaSkipping != edi)
			{
				PlayerRenderView(eax, &eax, &ignored_2);
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave();
			}
			SniperModelsSetVisible(FirstPlayerSniperModels_VA, edi);
			PlayerRenderView(Players(0), &ignored, &ignored_2);
			SniperModelsSetVisible(FirstPlayerSniperModels_VA, 1u);
			eax = Players(1);
			if (eax != edi)
			{
				SniperModelsSetVisible(SecondPlayerSniperModels_VA, edi);
				PlayerRenderView(Players(1), &ignored, &ignored_2);
				eax = SniperModelsSetVisible(SecondPlayerSniperModels_VA, 1u);
			}
		}
	}
	else if (vcGameTime > 0x3E9u)
		SessionOpensWithCinema = edi;
	if ((uint32_t)ScreenshotEveryFrame == edi)
		return eax;
	return ScreenshotSave();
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
void GameSessionRun(uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level = 0, level_flags = 0, player = 0, player_count = 0, player_handle = 0, session_opens_with_cinema = 0;

	esi = 0u;
	GameQuitRequested = 0u;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
	TimedEventPoolsReset();
	TargetListBuild();
	level = LevelGetCurrent();
	level_flags = LevelGetFlags(level);
	if ((level_flags & 0x80u) == 0u)
	{
		ControllerItemsDisabledClear();
		PlayerControlsOnSet(1u);
	}
	else
	{
		x86_rep_stos32(ControllerItemsDisabled_VA, 1u, 0xCu);
		PlayerControlsOnSet(esi);
	}
	MenuScreenSetCurrent(esi);
	player_count = PlayerCount;
	CinemaSkipping = esi;
	MissionCompleted = esi;
	HUDVisible = 1u;
	VersusWinner = 0xFFFFFFFFu;
	if (player_count != 2u || Players(1) == esi)
		vcSoundSetPlayerCount(1u);
	else
	{
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored_2);
		else
			player = GameObjectLastObject;
		PlayerCameraSetMode(player + 0x50u, esi);
		player_handle = Players(1);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored_2);
		else
			player = GameObjectLastObject;
		PlayerCameraSetMode(player + 0x50u, esi);
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored_2);
		else
			player = GameObjectLastObject;
		HUDScreenSetEnemyTargetVisible(Player_hud(player), esi);
		player_handle = Players(1);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored_2);
		else
			player = GameObjectLastObject;
		HUDScreenSetEnemyTargetVisible(Player_hud(player), esi);
		vcSoundSetPlayerCount(2u);
	}
	LevelAIInitialize();
	GameObjectsUpdate(&ignored, &ignored_2);
	ScreenFamilyClearEntries(&ignored, p_edi);
	VersusFogSet();
	PlayerShotStatsReset();
	LevelMusicPlayAction(ignored, LevelInPlay, 0xFFFFFFFFu);
	vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
	vcRandomReset();
	vcPadPlaybackSetActive(1u);
	vcPadRecordSetActive(1u);
	session_opens_with_cinema = CinemaNodeAnyAutoStart();
	SessionOpensWithCinema = session_opens_with_cinema;
	GameLoopExit = esi;
	GameLoopRun(GameUpdate_VA, GameSessionCheckEnd_VA, GameSessionFrame_VA, &ignored, &ignored_3);
	ScreenShowCenteredMessage(esi, &ignored, p_edx, &esi, p_edi);
	vcPadRumbleStopAll(&ignored, p_edx);
	vcPadPlaybackClose(&ignored, p_edx);
	GameplayLevelSetOn(esi);
	MissionTime = vcGameTime;
	ControllerItemsDisabledClear();
	SpeechStreamClose(&ignored, &ignored_3);
	LevelMusicPlayAction(ignored, LevelInPlay, 0xFFFFFFFEu);
	SoundSystemReset();
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, p_edi);
	AwardCheckUnlocks(&ignored, p_ebp);
	vcObjectRelease(LevelInPlay);
	LevelInPlay = esi;
	GameObjectsDestroyAll(&ignored, p_edx);
	GameObjectClearQueue();
	Players(1) = esi;
	Players(0) = esi;
	ObjectiveListReset();
	*p_eax = TimerTableReset();
}

/* Makes the name of the next screenshot ("\Screen%05d.tga", the first number whose file does not exist
   and then one more each time) and hands it to DoNothing: the capture itself is not in the shipped game. */
uint32_t ScreenshotSave(void)
{
	uint32_t eax = 0, frame = 0, next_number = 0, screenshot_number = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	next_number = ScreenshotNumber;
	screenshot_number = 0u;
	if (next_number != 0xFFFFFFFFu)
	{
		next_number++;
		ScreenshotNumber = next_number;
		eax = x86_call(crt_sprintf, 0x000124B4u, 3, frame, ScreenshotFileNameFormat_VA, next_number);
	}
	else
	{
		x86_call(crt_sprintf, 0x00012463u, 3, frame, ScreenshotFileNameFormat_VA, screenshot_number);
		eax = vcFileExists(frame);
		if (eax != 0u)
		{
			do
			{
				screenshot_number++;
				x86_call(crt_sprintf, 0x00012485u, 3, frame, ScreenshotFileNameFormat_VA, screenshot_number);
				eax = vcFileExists(frame);
			} while (eax != 0u);
		}
		ScreenshotNumber = screenshot_number;
	}
	DoNothing();
	g_esp = g_esp + 0x100u;
	return eax;
}

/* Plays the movies of the TDK, Harmony and Vicious Cycle logos and the intro (MoviePlay with the skip
   allowed), clearing and showing the screen after each. */
uint32_t GameLogosPlay(void)
{
	uint32_t eax = 0, ignored = 0;

	MoviePlay(TDKLogoText_VA, 1u, 1u);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x000124F7u, 0);
	MoviePlay(HarmonyLogoText_VA, 1u, 1u);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x00012521u, 0);
	MoviePlay(VCLogoText_VA, 1u, 1u);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x00012548u, 0);
	MoviePlay(0x18EED8u, 1u, 1u);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x00012572u, 0);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x0001258Bu, 0);
	SoundUpdate(&eax, &ignored);
	return eax;
}

typedef volatile struct
{
	double seconds;
} LegalScreenPlay_Locals;

/* Plays the legal screen's movie (RoboLegal), keeps it on for the time at 0x18EF08, and clears the
   screen twice. */
uint32_t LegalScreenPlay(void)
{
	LegalScreenPlay_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, ignored = 0, ignored_2 = 0, main_pak = 0;
	double seconds = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (LegalScreenPlay_Locals *)XBOX_PTR(frame);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x000125BCu, 0);
	MoviePlay(RoboLegalText_VA, 0u, 0u);
	PerformanceCounterGetSeconds(&ignored, &seconds);
	local->seconds = seconds;
	eax = vcDefault_ReturnOne();
	if (eax != 0u)
	{
		main_pak = vcObjectGet(0x1Cu, 0x18EF10u);
		MainPak = main_pak;
	}
	do
	{
		PerformanceCounterGetSeconds(&ignored, &seconds);
	} while (x87_round(seconds - local->seconds) < 5.0);
	SoundUpdate(&ignored, &ignored_2);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x00012627u, 0);
	vcScreenClear(vcViewportRect_VA, 1u, 0u, 1u, 0u);
	x86_call(vcScreenShow_entry, 0x00012640u, 0);
	eax = g_eax;
	g_esp = g_esp + 8u;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[16];
	uint32_t at_10[3];
	uint8_t gap_1C[4];
	uint32_t at_20;
} GameMain_Locals;

/* The program's main: opens the screen, shows the legal screen and the logos, starts the text, the
   classes, the AI pool, the camera, the objective and timer tables and the stats, then loops until the
   quit flag: the main menu (GameRun), the level's movie, the loading screen, the level (GameSessionRun,
   the recorded demo of it when DemoPlaybackWanted), the end movie and the mission complete screen
   (GameRun), and the next level (LevelNext). */
void GameMain(void)
{
	GameMain_Locals *local = NULL;
	bool L_012D4A = false, L_012D62 = false, L_012D84 = false;
	uint32_t camera = 0, camera_3 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, level = 0, level_3 = 0, level_in_play = 0, level_on = 0, level_was_finished = 0, message_number = 0, next_level = 0, object_handle = 0, object_handle_3 = 0;
	uint32_t stack_E8 = 0, camera_5 = 0, stack_F0 = 0, stack_F4 = 0, stack_F8 = 0, stack_10C = 0;

	g_esp = g_esp - 0xE4u;
	frame = g_esp;
	local = (GameMain_Locals *)XBOX_PTR(frame);
	ebx = 0u;
	edi = frame;
	x86_rep_stos32(edi, 0u, 9u);
	edi += 0x24u;
	stack_F8 = 0u;
	stack_F4 = 0u;
	local->at_10[0] = 1u;
	SavedGamesInit(&ignored, &edi);
	x86_call(vcScreenOpen_entry, 0x00012694u, 0);
	vcScreenGetRect(GameScreenRect_VA);
	SoundUpdate(&ignored, &ignored_2);
	TexturesPathSet(0x18EF6Cu);
	SoundsPathSet(0x18EF5Cu);
	LegalScreenPlay();
	GameLogosPlay();
	vcTextInit();
	StringTableInit();
	GameClassesRegister();
	AIDataCreateInstance();
	EntityAIPoolInitialize();
	camera = CameraCreate();
	camera_3 = camera;
	camera_5 = camera_3;
	GameMainCamera = camera_3;
	CameraSetPerspective(camera_3, 0x41F00000u, 0x48C35000u, 0x42820000u, GameScreenRect_VA);
	Camera_position(camera_3)[0] = 0.0f;
	Camera_position(camera_3)[1] = 1e+04;
	Camera_position(camera_3)[2] = 0.0f;
	CameraBuildViewProjectionMatrices(camera_3, camera_3 + 0xCu, camera_3);
	GameSystemsInit();
	ObjectiveListReset();
	TimerTableReset();
	StatsInit(0x80u, 0u);
	PadOpenStateReset();
	GameQuitClear();
	StringTableGet();
	ebp = 0u;
	if ((uint32_t)GameQuitRequested != 0u)
	{
		StatsShutdown();
		PlayerUnitObjectsRelease();
		GameSystemsShutdown();
		AIStatesShutdown();
		AIStatesAndRulesClear();
		MovementPatternFigureNodesDestroyAll();
		CameraFree(ignored, camera_3);
		vcObjectReleaseQueued();
		LevelShutdown();
		StringTableRelease();
		vcTextShutdown();
		eax = MainPak;
		if (eax != ebx)
			vcObjectRelease(eax);
		RenderDeviceStateClearAndReleaseVertexBuffers();
		g_esp = g_esp + 0xE4u;
		SavedGamesFree();
		return;
	}
	for (;;)
	{
		stack_E8 = ebx;
		if ((uint32_t)GameMainSkipMenu == ebx)
		{
			RenderStatesSetForDrawing();
			ScreenShowCenteredMessage(1u, &ignored, &ignored_2, &ignored_3, &ignored_4);
			edi = frame;
			x86_rep_stos32(edi, 0u, 9u);
			esi = 1u;
			local->at_10[0] = 1u;
			local->at_10[1] = 5u;
			edi += 0x24u;
			eax = vcDefault_ReturnOne();
			if (eax == 0u)
				stack_10C = MenuText_VA;
			else
				stack_10C = MenuFText_VA;
			object_handle = vcObjectGet(0x20u, stack_10C);
			local->at_20 = object_handle;
			vcObjectReleaseQueued();
			LevelMusicPlayAction(object_handle, local->at_20, 0xFFFFFFFFu);
			vcScreenGetRect(frame);
			local->at_10[0] = esi;
			local->at_10[1] = ebx;
			local->at_10[2] = 0xFFFFFFFFu;
			GameObjectCreate(0xDu, ebx, frame, 0x24u, &object_handle, &ignored_5, &ignored_2);
			esi = object_handle;
			SavedGamesTaskStart();
			do
			{
				message_number = SavedGamesTaskUpdate();
			} while (message_number != 0u);
			MainMenuScreenSetupForObject(esi, ebp);
			GameRun(esi);
			ScreenShowCenteredMessage(ebx, &ignored, &ignored_2, &esi, &edi);
			eax = ScreenGetStartPort(esi);
			stack_E8 = eax;
			MemoryUnitsUnmountAll();
			GameplayLevelSetOn(ebx);
			GameObjectDestroy(esi, &ignored, &ignored_5);
			GameObjectsDestroyAll(&ignored, &ignored_2);
			GameObjectsUnloadAll();
			vcObjectReleaseQueued();
			RenderStatesSetForDrawing();
			camera_3 = camera_5;
		}
		else
			LevelSetCurrent(0x38u);
		vcPadClearPresses(0xFFFFFFFFu, &ignored, &edi);
		stack_F0 = 0xAu;
		level = LevelGetCurrent();
		level = LevelGet(level);
		level_3 = level;
		level = LevelGetCurrent();
		LevelPlayMovie(level, &ignored, &edi);
		if ((uint32_t)GameQuitRequested != ebx)
			break;
		for (;;)
		{
			vcPadSetVibrationEnabled(ebx, &ignored, &ignored_5, &ignored_2);
			level = LevelGetCurrent();
			local->at_20 = level;
			if ((int32_t)MEM32(0x1AEC9Cu) <= 1)
				local->at_10[2] = stack_E8;
			else
				local->at_10[2] = 0xFFFFFFFFu;
			GameObjectCreate(0xDu, 0xDu, frame, 0x24u, &object_handle, &ignored_5, &ignored_2);
			edi = object_handle;
			LoadingScreenRender(edi);
			LoadingScreenRender(edi);
			eax = vcDefault_ReturnOne();
			if (eax != 0u && stack_F8 == ebx)
			{
				object_handle = vcObjectGet(0x1Cu, HudPakName_VA);
				stack_F8 = object_handle;
			}
			level = LevelGetCurrent();
			if (level != 0x38u)
			{
				level = LevelGetCurrent();
				eax = LevelBuildFilePath(level);
				x86_call(crt_strncpy, 0x000129EAu, 3, frame + 0x24u, eax, 0x40u);
				if ((uint32_t)DemoPlaybackWanted == ebx)
				{
					eax = LevelInPlay;
					if (eax != ebx)
					{
						vcObjectRelease(eax);
						LevelInPlay = ebx;
						vcObjectReleaseQueued();
					}
					stack_10C = frame + 0x24u;
					level_in_play = vcObjectGet(0x20u, stack_10C);
					LevelInPlay = level_in_play;
					vcObjectReleaseQueued();
				}
				else
				{
					x86_call(crt_sprintf, 0x00012A0Du, 3, frame + 0xA4u, 0x18EF34u, frame + 0x24u);
					vcPadRecordOpen(frame + 0xA4u, 1u);
					eax = LevelInPlay;
					if (eax != ebx)
					{
						vcObjectRelease(eax);
						LevelInPlay = ebx;
						vcObjectReleaseQueued();
					}
					stack_10C = frame + 0x24u;
					level_in_play = vcObjectGet(0x20u, stack_10C);
					LevelInPlay = level_in_play;
					vcObjectReleaseQueued();
					DemoPlaybackSetActive(1u);
				}
			}
			else if ((uint32_t)DemoPlaybackWanted == ebx)
			{
				eax = LevelInPlay;
				if (eax != ebx)
				{
					vcObjectRelease(eax);
					LevelInPlay = ebx;
					vcObjectReleaseQueued();
				}
				stack_10C = CommandLineLevelName_VA;
				level_in_play = vcObjectGet(0x20u, stack_10C);
				LevelInPlay = level_in_play;
				vcObjectReleaseQueued();
			}
			else
			{
				x86_call(crt_sprintf, 0x0001294Du, 3, frame + 0x64u, 0x18EF34u, CommandLineLevelName_VA);
				vcPadRecordOpen(frame + 0x64u, 1u);
				eax = LevelInPlay;
				if (eax != ebx)
				{
					vcObjectRelease(eax);
					LevelInPlay = ebx;
					vcObjectReleaseQueued();
				}
				stack_10C = CommandLineLevelName_VA;
				level_in_play = vcObjectGet(0x20u, stack_10C);
				LevelInPlay = level_in_play;
				vcObjectReleaseQueued();
				DemoPlaybackSetActive(1u);
			}
			eax = LevelHasTwoPlayerStandIns();
			esi = eax;
			level = LevelGetCurrent();
			level_was_finished = LevelIsFinished(level);
			LevelWasFinished = level_was_finished;
			PlayerSetupUnit(ebx, esi);
			PlayerSetupUnit(1u, esi);
			LoadingScreenSetVisible(1u);
			eax = ChapterLoadingScreenIsConfirmed(edi);
			if (eax == 0u)
			{
				do
				{
					level_on = GameplayLevelIsOn();
					if (level_on != 0u || (uint32_t)GameMainSkipMenu != ebx)
						break;
					vcPadUpdate();
					LoadingScreenRender(edi);
					eax = ChapterLoadingScreenIsConfirmed(edi);
				} while (eax == 0u);
			}
			GameObjectDestroy(edi, &ignored, &ignored_5);
			vcPadClearPresses(0xFFFFFFFFu, &ignored, &edi);
			edx = VibrationOn;
			vcPadSetVibrationEnabled(edx, &ignored, &ignored_5, &edx);
			if (LevelInPlay != ebx)
			{
				MissionTime = ebx;
				SniperModelsClear(FirstPlayerSniperModels_VA);
				SniperModelsClear(SecondPlayerSniperModels_VA);
				GameSessionRun(&ignored, &edx, &level_3, &edi);
				level = LevelGetCurrent();
				if (level == 0x3Au)
				{
					LevelSetCurrent(ebx);
					vcPadPlaybackClose(&ignored, &edx);
					vcPadPlaybackOpen(ebx, ebx, ebx, ebx, ebx, ebx, &ignored, &edx);
					vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_5, &edx);
				}
				vcObjectRelease(LevelInPlay);
				LevelInPlay = ebx;
			}
			GameMainSkipMenu = ebx;
			vcPadRecordClose(edx);
			vcPadPlaybackOpen(ebx, ebx, ebx, ebx, ebx, ebx, &ignored, &ignored_2);
			vcPadUpdate();
			eax = MEM32(level_3);
			if ((eax & 2u) != 0u)
			{
				MEM32(level_3) = eax & ~2u;
				StatsSlotValuesRestoreOrAllocate(ebx);
				GameObjectsDestroyAll(&ignored, &ignored_2);
				GameObjectsUnloadAll();
				eax = vcDefault_ReturnOne();
				if (eax == 0u)
					RenderStatesSetForDrawing();
				if ((uint32_t)GameQuitRequested != ebx)
					break;
				continue;
			}
			eax = vcDefault_ReturnOne();
			if (eax != 0u)
			{
				vcObjectRelease(stack_F8);
				stack_F8 = ebx;
			}
			PlayerUnitObjectsRelease();
			GameObjectsDestroyAll(&ignored, &ignored_2);
			GameObjectsUnloadAll();
			RenderStatesSetForDrawing();
			vcObjectReleaseQueued();
			vcPadClearPresses(0xFFFFFFFFu, &ignored, &edi);
			if ((uint32_t)MissionCompleted == ebx || (MEM32(level_3) & 0x100000u) != 0u)
				stack_10C = ebx;
			else
				stack_10C = 1u;
			StatsSlotValuesRestoreOrAllocate(stack_10C);
			L_012D4A = (MEM32(level_3) & 0x100000u) != 0u;
			if (L_012D4A)
				break;
			if ((uint32_t)MissionCompleted != ebx)
			{
				level = LevelGetCurrent();
				LevelPlayEndMovie(level);
			}
			eax = vcDefault_ReturnOne();
			if (eax == 0u)
				ebp = stack_F4;
			else
			{
				object_handle = vcObjectGet(0x20u, ScreenExitFText_VA);
				ebp = object_handle;
				stack_F4 = ebp;
			}
			SavedGamesTaskStart();
			x86_rep_stos32(frame, 0u, 9u);
			local->at_10[0] = 1u;
			local->at_10[2] = 0xFFFFFFFFu;
			GameObjectCreate(0xDu, 0x16u, frame, 0x24u, &object_handle, &ignored_5, &ignored_2);
			object_handle_3 = object_handle;
			ScreenRenderFrame(object_handle_3);
			ScreenRenderFrame(object_handle_3);
			MissionCompleteScreenSetHeld(object_handle_3, ebx);
			GameRun(object_handle_3);
			MemoryUnitsUnmountAll();
			eax = MissionCompleteScreenGetResult(object_handle_3);
			edi = eax;
			GameObjectDestroy(object_handle_3, &ignored, &ignored_5);
			if (ebp != ebx)
			{
				vcObjectRelease(ebp);
				stack_F4 = ebx;
			}
			PlayerUnitObjectsRelease();
			GameObjectsDestroyAll(&ignored, &ignored_2);
			GameObjectsUnloadAll();
			vcObjectReleaseQueued();
			RenderStatesSetForDrawing();
			vcPadClearPresses(0xFFFFFFFFu, &ignored, &edi);
			L_012D62 = edi == 0xFFFFFFFFu;
			if (L_012D62)
				break;
			level = LevelGetCurrent();
			next_level = LevelNext(level);
			L_012D84 = next_level == 0xFFFFFFFFu;
			if (L_012D84)
				break;
			LevelSetCurrent(next_level);
			level = LevelGetCurrent();
			level = LevelGet(level);
			level_3 = level;
			level = LevelGetCurrent();
			LevelPlayMovie(level, &ignored, &edi);
			if ((uint32_t)GameQuitRequested != ebx)
				break;
		}
		if (L_012D4A || !L_012D62)
		{
			if (L_012D4A || !L_012D84)
			{
				if (!L_012D4A)
				{
					camera_3 = camera_5;
					break;
				}
				L_012D4A = false;
				MEM32(level_3) = MEM32(level_3) & ~0x100000u;
				ScreenShowCenteredMessage(1u, &ignored, &ignored_2, &ignored_3, &edi);
			}
			L_012D84 = false;
			if ((uint32_t)GameQuitRequested == ebx)
			{
				ebp = stack_F0;
				camera_3 = camera_5;
				continue;
			}
			camera_3 = camera_5;
			break;
		}
		L_012D62 = false;
		if ((uint32_t)MissionCompleted == ebx)
		{
			stack_F0 = 0xAu;
			if ((uint32_t)GameQuitRequested == ebx)
			{
				ebp = stack_F0;
				camera_3 = camera_5;
				continue;
			}
			camera_3 = camera_5;
			break;
		}
		level = LevelGetCurrent();
		stack_F0 = 0xDu;
		if (level == 0x31u)
		{
			if ((uint32_t)GameQuitRequested == ebx)
			{
				ebp = stack_F0;
				camera_3 = camera_5;
				continue;
			}
			camera_3 = camera_5;
			break;
		}
		stack_F0 = 0xAu;
		if ((uint32_t)GameQuitRequested == ebx)
		{
			ebp = stack_F0;
			camera_3 = camera_5;
			continue;
		}
		camera_3 = camera_5;
		break;
	}
	eax = stack_F8;
	if (eax == ebx)
	{
		StatsShutdown();
		PlayerUnitObjectsRelease();
		GameSystemsShutdown();
		AIStatesShutdown();
		AIStatesAndRulesClear();
		MovementPatternFigureNodesDestroyAll();
		CameraFree(ignored, camera_3);
		vcObjectReleaseQueued();
		LevelShutdown();
		StringTableRelease();
		vcTextShutdown();
		eax = MainPak;
		if (eax != ebx)
			vcObjectRelease(eax);
		RenderDeviceStateClearAndReleaseVertexBuffers();
		g_esp = g_esp + 0xE4u;
		SavedGamesFree();
		return;
	}
	vcObjectRelease(eax);
	StatsShutdown();
	PlayerUnitObjectsRelease();
	GameSystemsShutdown();
	AIStatesShutdown();
	AIStatesAndRulesClear();
	MovementPatternFigureNodesDestroyAll();
	CameraFree(ignored, camera_3);
	vcObjectReleaseQueued();
	LevelShutdown();
	StringTableRelease();
	vcTextShutdown();
	eax = MainPak;
	if (eax != ebx)
		vcObjectRelease(eax);
	RenderDeviceStateClearAndReleaseVertexBuffers();
	g_esp = g_esp + 0xE4u;
	SavedGamesFree();
}

/* Sets the textures' and the resources' paths, reads the launch info (XGetLaunchInfo: only a launch of
   kind 3 hands its data on), runs GameMain with it, then GameShutdownSubsystems. */
uint32_t GameLaunch(void)
{
	uint32_t eax = 0, frame = 0;

	g_esp = g_esp - 0xC04u;
	frame = g_esp;
	TexturesPathSet(0x18EF6Cu);
	GameInitializeSubsystems(0x18EF7Cu);
	eax = x86_call(XGetLaunchInfo, 0x00012E3Cu, 2, frame, frame + 4u);
	GameMain();
	GameShutdownSubsystems();
	g_esp = g_esp + 0xC04u;
	return 0u;
}

typedef volatile struct
{
	uint32_t entry_count;
	uint32_t pool;
	uint32_t at_8;
	uint32_t center_y;
	uint32_t at_10;
	uint32_t direction_x;
	uint32_t direction_y;
	uint32_t at_1C[2];
	uint32_t at_24[13];
	uint32_t at_58;
	uint32_t attacker_handle;
	union { uint32_t u; float f; } at_60;
	uint32_t at_64[4];
	float at_74[3];
	union { uint32_t u; float f; } at_80;
	uint32_t at_84;
	float at_88;
	uint32_t at_8C;
	uint32_t at_90[5];
} GameObjectsSendRadialMessage_Locals;

/* Walks the objects of GameObjectFamilies(2), skips those whose vcSceneObjectGetFlags lack bit 0x10, and
   for each GameObjectFromHandle whose position is within the caller's inner/outer radii sends a
   GameObjectSendMessage with message 0xF001 carrying the handle, position, normalized direction and a
   radius-falloff value (probably area/explosion damage). */
uint32_t GameObjectsSendRadialMessage(uint32_t attacker_handle, uint32_t attacker, uint32_t center, uint32_t damage, uint32_t inner_radius, uint32_t outer_radius, uint32_t skip_handles, uint32_t skip_count, uint32_t line_of_sight)
{
	GameObjectsSendRadialMessage_Locals *local = NULL;
	uint32_t attacker_handle_2 = 0, attacker_handle_3 = 0, attacker_object = 0, center_2 = 0, center_3 = 0, center_x = 0, center_y = 0, center_z = 0, direction_x = 0, direction_y = 0, eax = 0, ebx = 0, edx = 0, entry_count = 0, entry_index = 0, flags = 0, frame = 0, game_object_family = 0, handle = 0, handle_type = 0, hit_x = 0, hit_z = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_skip = 0, object = 0, offset_vector = 0, offset_vector_2 = 0, pool = 0, pool_index = 0, skip_slot = 0, skips_left = 0, target = 0, target_model = 0, target_position = 0, type_count = 0, user = 0;
	uint32_t stack_BC = 0, handle_3 = 0, attacker_handle_5 = 0, skips_left_2 = 0, outer_radius_2 = 0, inner_radius_2 = 0, damage_2 = 0, center_4 = 0, attacker_2 = 0, attacker_handle_4 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	local = (GameObjectsSendRadialMessage_Locals *)XBOX_PTR(frame);
	attacker_handle_4 = attacker_handle;
	attacker_2 = attacker;
	center_4 = center;
	damage_2 = damage;
	inner_radius_2 = inner_radius;
	outer_radius_2 = outer_radius;
	skips_left_2 = skip_count;
	ebx = 0u;
	game_object_family = GameObjectFamilies(2);
	pool_index = 0u;
	x86_rep_stos32(frame + 0x58u, 0u, 0xAu);
	local->at_24[0] = 0u;
	local->at_24[1] = 0u;
	local->at_24[2] = 0u;
	local->at_24[3] = 0u;
	local->at_24[4] = 0u;
	local->at_24[5] = 0u;
	local->at_24[6] = 0u;
	local->at_24[7] = 0u;
	local->at_24[8] = 0u;
	local->at_24[9] = 0u;
	local->at_24[10] = 0u;
	local->at_58 = 0x20u;
	t1 = GameObjectFamily_type_count(game_object_family);
	local->at_24[12] = 0u;
	if ((int32_t)t1 <= 0)
	{
		g_esp = g_esp + 0xA8u;
		return pool_index;
	}
	local->at_84 = 0x10u;
	do
	{
		pool = MEM32(local->at_84 + game_object_family);
		local->pool = pool;
		if (pool != ebx)
		{
			entry_count = MEM32(pool + 0x28u);
			entry_index = 0u;
			local->entry_count = entry_count;
			local->at_24[11] = 0u;
			if ((int32_t)ebx < (int32_t)entry_count)
			{
				for (;;)
				{
					handle = MEM32((MEM32(pool) + 0x1Cu) * entry_index + MEM32(pool + 0x24u));
					local->at_90[4] = handle;
					if ((int32_t)(handle & 0x7F800000u) > 0)
					{
						if (handle != GameObjectLastHandle)
						{
							GameObjectFromHandle(handle, &object, &ignored);
							local->at_8C = object;
							target = object;
						}
						else
						{
							target = GameObjectLastObject;
							local->at_8C = target;
						}
						handle_type = ((int32_t)handle >> 11) & 0x7Fu;
						local->at_90[3] = ebx;
						if ((int32_t)handle_type >= 0x46 && (int32_t)handle_type <= 0x4D)
							local->at_90[3] = 1u;
						flags = vcSceneObjectGetFlags(MEM32(target + 0x194u));
						if ((flags & 0x10u) == 0u)
						{
							skips_left = skips_left_2;
							i = 0u;
							if ((int32_t)skips_left > 0)
							{
								last_skip = skips_left - 1u;
								do
								{
									skip_slot = skip_handles + i * 4u;
									if (handle == MEM32(skip_slot))
									{
										local->at_90[3] = 1u;
										if ((int32_t)i < (int32_t)last_skip)
										{
											x86_rep_movs32(skip_slot, skip_slot + 4u, last_skip - i);
											handle = local->at_90[4];
										}
										i = skips_left;
										last_skip--;
										skips_left--;
									}
									i++;
								} while ((int32_t)i < (int32_t)skips_left);
								target = local->at_8C;
								skips_left_2 = skips_left;
							}
							if (local->at_90[3] == 0u)
							{
								local->at_90[3] = target + 8u;
								if (line_of_sight != 1u)
								{
									local->at_90[4] = frame + 0x90u;
									target_position = local->at_90[3];
									center_3 = center_4;
									offset_vector_2 = local->at_90[4];
									f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(center_3 + 4u));
									t2 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(center_3 + 8u));
									MEMF(offset_vector_2) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(center_3));
									MEMF(offset_vector_2 + 4u) = (float)f1;
									MEMF(offset_vector_2 + 8u) = (float)t2;
									local->at_90[4] = frame + 0x90u;
									offset_vector = local->at_90[4];
									t3 = x87_round(FLOAT_AT(offset_vector + 8u) * FLOAT_AT(offset_vector + 8u));
									f0 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(offset_vector + 4u) * FLOAT_AT(offset_vector + 4u)) + x87_round(FLOAT_AT(offset_vector) * FLOAT_AT(offset_vector))));
									if (!(0.0f >= f0))
									{
										f0 = x87_round(sqrt(f0));
										f1 = x87_round(1.0 / f0);
										f3 = f1;
										t4 = x87_round(FLOAT_AT(offset_vector + 8u) * f3);
										t5 = x87_round(FLOAT_AT(offset_vector + 4u) * f1);
										t6 = x87_round(f3 * FLOAT_AT(offset_vector));
										MEMF(offset_vector + 8u) = (float)t4;
										MEMF(offset_vector + 4u) = (float)t5;
										MEMF(offset_vector) = (float)t6;
										local->at_88 = (float)f0;
									}
									else
										local->at_88 = (float)f0;
									if ((double)local->at_88 <= x87_float(outer_radius_2))
									{
										if (!((double)local->at_88 <= x87_float(inner_radius_2)))
											local->at_60.f = (float)x87_round(x87_round(1.0 - x87_round(x87_round((double)local->at_88 - x87_float(inner_radius_2)) / x87_round(x87_float(outer_radius_2) - x87_float(inner_radius_2)))) * x87_float(damage_2));
										else
											local->at_60.u = damage_2;
										target_model = MEM32(local->at_8C + 0x194u);
										center_2 = center_4;
										local->at_64[1] = MEM32(center_2);
										center_y = MEM32(center_2 + 4u);
										center_z = MEM32(center_2 + 8u);
										local->at_64[2] = center_y;
										stack_BC = frame + 0x58u;
										local->at_64[0] = target_model;
										attacker_handle_3 = attacker_handle_4;
										handle_3 = handle;
										local->attacker_handle = attacker_handle_3;
										local->at_64[3] = center_z;
										attacker_handle_5 = attacker_handle_3;
										local->at_74[0] = (float)-x87_float(local->at_90[0]);
										local->at_74[1] = (float)-x87_float(local->at_90[1]);
										local->at_74[2] = (float)-x87_float(local->at_90[2]);
										GameObjectSendMessage(0xF001u, attacker_handle_5, handle_3, stack_BC, 0x28u, 0u, &ignored_2, &ignored, &ignored_3);
									}
								}
								else
								{
									local->at_90[4] = frame + 0x90u;
									target_position = local->at_90[3];
									center_3 = center_4;
									offset_vector_2 = local->at_90[4];
									f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(center_3 + 4u));
									t7 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(center_3 + 8u));
									MEMF(offset_vector_2) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(center_3));
									MEMF(offset_vector_2 + 4u) = (float)f1;
									MEMF(offset_vector_2 + 8u) = (float)t7;
									local->at_90[4] = frame + 0x90u;
									offset_vector = local->at_90[4];
									t8 = x87_round(FLOAT_AT(offset_vector + 8u) * FLOAT_AT(offset_vector + 8u));
									f0 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(offset_vector + 4u) * FLOAT_AT(offset_vector + 4u)) + x87_round(FLOAT_AT(offset_vector) * FLOAT_AT(offset_vector))));
									if (!(0.0f >= f0))
									{
										f0 = x87_round(sqrt(f0));
										f1 = x87_round(1.0 / f0);
										f3 = f1;
										t9 = x87_round(FLOAT_AT(offset_vector + 8u) * f3);
										t10 = x87_round(FLOAT_AT(offset_vector + 4u) * f1);
										t11 = x87_round(f3 * FLOAT_AT(offset_vector));
										MEMF(offset_vector + 8u) = (float)t9;
										MEMF(offset_vector + 4u) = (float)t10;
										MEMF(offset_vector) = (float)t11;
										local->at_80.f = (float)f0;
									}
									else
										local->at_80.f = (float)f0;
									if (x87_round(x87_float(outer_radius_2) * 1e+01) >= x87_float(local->at_80.u))
									{
										center_2 = center_4;
										f0 = x87_float(local->at_80.u);
										center_x = MEM32(center_2);
										center_y = MEM32(center_2 + 4u);
										local->at_10 = MEM32(center_2 + 8u);
										local->at_1C[0] = local->at_90[2];
										local->at_8 = center_x;
										direction_x = local->at_90[0];
										local->center_y = center_y;
										direction_y = local->at_90[1];
										local->direction_x = direction_x;
										local->direction_y = direction_y;
										if (!(f0 < x87_float(outer_radius_2)))
											local->at_1C[1] = outer_radius_2;
										else
											local->at_1C[1] = local->at_80.u;
										attacker_object = attacker_2;
										if (attacker_object == 0u)
											local->at_24[0] = 0u;
										else
											local->at_24[0] = MEM32(attacker_object + 0x194u);
										local->at_24[2] = 0xF00u;
										SceneHitTreeRaycast(frame + 8u, 0u, frame + 0x24u, &eax, &ignored);
										if (eax != 0u)
										{
											user = vcSceneObjectGetUser(local->at_24[3]);
											if (user == handle)
											{
												if (!(x87_float(local->at_24[4]) <= x87_float(inner_radius_2)))
													local->at_60.f = (float)x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(local->at_24[4]) - x87_float(inner_radius_2)) / x87_round(x87_float(outer_radius_2) - x87_float(inner_radius_2)))) * x87_float(damage_2));
												else
													local->at_60.u = damage_2;
												hit_x = local->at_24[8];
												attacker_handle_2 = attacker_handle_4;
												local->at_64[0] = local->at_24[3];
												local->at_64[2] = local->at_24[9];
												stack_BC = frame + 0x58u;
												local->at_64[1] = hit_x;
												hit_z = local->at_24[10];
												handle_3 = handle;
												local->attacker_handle = attacker_handle_2;
												local->at_64[3] = hit_z;
												attacker_handle_5 = attacker_handle_2;
												local->at_74[0] = (float)-x87_float(local->at_90[0]);
												local->at_74[1] = (float)-x87_float(local->at_90[1]);
												local->at_74[2] = (float)-x87_float(local->at_90[2]);
												GameObjectSendMessage(0xF001u, attacker_handle_5, handle_3, stack_BC, 0x28u, 0u, &ignored_2, &ignored, &ignored_3);
											}
										}
									}
								}
							}
						}
					}
					entry_count = local->entry_count;
					ebx = 0u;
					entry_index = local->at_24[11] + 1u;
					local->at_24[11] = entry_index;
					if ((int32_t)entry_count <= (int32_t)entry_index)
						break;
					pool = local->pool;
				}
				game_object_family = GameObjectFamilies(2);
			}
		}
		type_count = GameObjectFamily_type_count(game_object_family);
		edx = local->at_84 + 4u;
		pool_index = local->at_24[12] + 1u;
		local->at_24[12] = pool_index;
		local->at_84 = edx;
	} while ((int32_t)pool_index < (int32_t)type_count);
	g_esp = g_esp + 0xA8u;
	return pool_index;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t elapsed;
	uint32_t at_8[3];
	union { uint32_t u; float f; } at_14;
	uint32_t at_18[3];
	uint32_t game_object_time;
	uint16_t at_28;
} GameObjectsUpdate_Locals;

/* Brings the objects up to vcGameTime: goes over each type's ring of objects alive, freeing the
   destroyed ones' entries; for each one not paused, nor its type, counts its timer down and sends it the
   timer message (0xFFFB) when it runs out, runs its update with the time elapsed (in milliseconds and in
   seconds) and does its change of state. Then delivers the queued messages. */
void GameObjectsUpdate(uint32_t *p_eax, uint32_t *p_ecx)
{
	GameObjectsUpdate_Locals *local = NULL;
	uint16_t entry_index = 0, next_index = 0;
	uint32_t ecx = 0, edx = 0, elapsed = 0, entries = 0, entries_left = 0, esi = 0, family = 0, family_cursor = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, pool = 0, pool_count = 0, pool_index = 0, time_left = 0, update_function = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (GameObjectsUpdate_Locals *)XBOX_PTR(frame);
	*p_eax = vcGameTime;
	edx = GameObjectTime;
	t1 = *p_eax;
	elapsed = t1 - edx;
	local->elapsed = elapsed;
	if (t1 == edx)
	{
		g_esp = g_esp + 0x2Cu;
		*p_ecx = elapsed;
		return;
	}
	local->at_14.u = elapsed;
	f0 = (double)(int32_t)local->at_14.u;
	if ((int32_t)elapsed < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = 0u;
	family_cursor = GameObjectFamilies_VA + 0x4u;
	GameObjectTime = *p_eax;
	local->at_14.f = (float)x87_round(f0 * 0.001f);
	local->at_28 = 0u;
	local->game_object_time = *p_eax;
	local->at_18[1] = 0u;
	local->at_18[0] = 0xFFFBu;
	local->at_8[2] = GameObjectFamilies_VA + 0x4u;
	for (;;)
	{
		family = MEM32(family_cursor);
		stack = family + 0x10u;
		if (family != ecx)
		{
			t2 = MEM32(family + 0x20Cu);
			local->at_8[1] = ecx;
			if ((int32_t)ecx < (int32_t)t2)
			{
				do
				{
					pool = MEM32(stack);
					if (pool != 0u)
					{
						entries_left = MEM32(pool + 0x34u);
						entry_index = MEM16(pool + 0x32u);
						if ((int32_t)entries_left > 0)
						{
							local->at_8[0] = entries_left;
							do
							{
								entries = MEM32(pool + 0x24u);
								esi = (MEM32(pool) + 0x1Cu) * (int16_t)entry_index;
								handle = MEM32(esi + entries);
								next_index = MEM16(esi + entries + 0x14u);
								esi += entries;
								local->at_0 = esi;
								if ((handle & 0x7F800000u) != 0u)
								{
									if ((MEM8(pool + 0x20u) & 2u) == 0u)
									{
										object = esi + 0x1Cu;
										if ((MEM8(esi + 0x10u) & 2u) == 0u)
										{
											time_left = MEM32(esi + 0x18u);
											if ((int32_t)time_left >= 0)
											{
												time_left -= local->elapsed;
												MEM32(esi + 0x18u) = time_left;
												if ((int32_t)time_left <= 0)
												{
													MEM32(esi + 0x18u) = 0xFFFFFFFFu;
													local->at_18[2] = MEM32(esi);
													GameObjectDeliver(pool, frame, frame + 0x18u, 0u, &ignored_2, &ignored_3, &ignored);
													esi = local->at_0;
												}
											}
											update_function = MEM32(esi + 8u);
											if (update_function != 0u)
											{
												x86_icall(update_function, 0x0001DAD3u, 0x0001DAD5u, 5, esi, object, GameObjectTime, local->elapsed, local->at_14.u);
												if ((MEM8(esi + 0x10u) & 1u) != 0u)
													GameObjectChangeState(esi, object, &ignored_3, &ignored);
											}
										}
									}
								}
								else
									GameObjectEntryFree(handle);
								t3 = local->at_8[0];
								entry_index = (uint16_t)next_index;
								local->at_8[0] = t3 - 1u;
							} while (t3 != 1u);
							family_cursor = local->at_8[2];
						}
					}
					ecx = MEM32(family_cursor);
					pool_count = MEM32(ecx + 0x20Cu);
					pool_index = local->at_8[1] + 1u;
					local->at_8[1] = pool_index;
					stack = stack + 4u;
				} while ((int32_t)pool_index < (int32_t)pool_count);
			}
		}
		family_cursor += 4u;
		local->at_8[2] = family_cursor;
		if ((int32_t)family_cursor >= 0x2B5E00)
			break;
		ecx = 0u;
	}
	g_esp = g_esp + 0x2Cu;
	*p_ecx = ecx;
	GameObjectDeliverQueued(p_eax, p_ecx);
}

/* Starts the objects: GameObjectTime from vcGameTime, no families. */
void GameObjectsInit(void)
{
	GameObjectTime = vcGameTime;
	x86_rep_stos32(GameObjectFamilies_VA, 0u, 0x20u);
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint32_t at_10;
	uint32_t at_14[2];
	uint32_t handle;
	uint32_t at_20;
	uint16_t at_24;
} GameObjectsDestroyAll_Locals;

/* Destroys every object, forced, freeing their entries, and calls each type's all_destroyed after;
   GameObjectTime and vcGameTime back to 0. */
void GameObjectsDestroyAll(uint32_t *p_eax, uint32_t *p_edx)
{
	GameObjectsDestroyAll_Locals *local = NULL;
	uint16_t entry_index = 0, next_index = 0;
	uint32_t eax = 0, ebp = 0, edx = 0, entries = 0, entries_left = 0, entry = 0, esi = 0, family_cursor = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pool = 0, pool_cleanup = 0;
	uint32_t stack_2C = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (GameObjectsDestroyAll_Locals *)XBOX_PTR(frame);
	ebp = 0u;
	family_cursor = GameObjectFamilies_VA + 0x4u;
	vcGameTime = 0u;
	GameObjectTime = 0u;
	local->at_0[3] = GameObjectFamilies_VA + 0x4u;
	do
	{
		eax = MEM32(family_cursor);
		edx = eax + 0x10u;
		stack_2C = edx;
		if (eax != ebp)
		{
			local->at_0[2] = 0x7Fu;
			do
			{
				pool = MEM32(stack_2C);
				if (pool != ebp)
				{
					entries_left = MEM32(pool + 0x34u);
					entry_index = MEM16(pool + 0x32u);
					if ((int32_t)ebp < (int32_t)entries_left)
					{
						local->at_0[1] = entries_left;
						do
						{
							entries = MEM32(pool + 0x24u);
							esi = (MEM32(pool) + 0x1Cu) * (int16_t)entry_index;
							next_index = MEM16(esi + entries + 0x14u);
							esi += entries;
							local->at_10 = 1u;
							t1 = MEM32(esi) & 0x7F800000u;
							entry = esi;
							local->at_0[0] = entry;
							if (t1 != 0u)
							{
								if (MEM32(esi + 4u) != ebp)
								{
									handle = MEM32(esi);
									local->at_20 = GameObjectTime;
									local->handle = handle;
									local->at_24 = ebp;
									local->at_14[0] = 0xFFFAu;
									local->at_14[1] = ebp;
									MEM16(esi + 0xCu) = 0x7FFFu;
									GameObjectDeliver(pool, frame, frame + 0x14u, frame + 0x10u, &ignored, &ignored_2, &ignored_3);
									entry = local->at_0[0];
								}
								if (MEM32(entry) == GameObjectLastHandle)
								{
									GameObjectLastHandle = ebp;
									GameObjectLastObject = ebp;
								}
								MEM32(entry) = MEM32(entry) & 0x807FFFFFu;
							}
							handle = MEM32(esi);
							edx = GameObjectEntryFree(handle);
							t2 = local->at_0[1];
							entry_index = (uint16_t)next_index;
							local->at_0[1] = t2 - 1u;
						} while (t2 != 1u);
					}
					pool_cleanup = MEM32(pool + 0x14u);
					if (pool_cleanup != ebp)
					{
						x86_icall(pool_cleanup, 0x0001E2DFu, 0x0001E2E1u, 0);
						edx = g_edx;
					}
				}
				t3 = local->at_0[2];
				eax = t3 - 1u;
				stack_2C = stack_2C + 4u;
				local->at_0[2] = eax;
			} while (t3 != 1u);
			family_cursor = local->at_0[3];
		}
		family_cursor += 4u;
		local->at_0[3] = family_cursor;
	} while ((int32_t)family_cursor < 0x2B5E00);
	g_esp = g_esp + 0x28u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Frees every entry of every type, alive or free (GameObjectEntryDestruct), and every pool, and forgets
   the families. */
uint32_t GameObjectsShutdown(void)
{
	uint16_t entry_index = 0, next_index = 0;
	uint32_t ecx = 0, entries = 0, entries_left = 0, family = 0, family_cursor = 0, game_object_family_entry = 0, pool = 0, pool_2 = 0, pool_offset = 0, pool_offset_2 = 0;
	uint32_t family_cursor_2 = 0;
	uint32_t t1 = 0;

	family_cursor = GameObjectFamilies_VA + 0x4u;
	family_cursor_2 = GameObjectFamilies_VA + 0x4u;
	do
	{
		if (MEM32(family_cursor) != 0u)
		{
			pool_offset = 0x10u;
			do
			{
				pool_2 = MEM32(MEM32(family_cursor) + pool_offset);
				if (pool_2 != 0u)
				{
					entries_left = MEM32(pool_2 + 0x34u);
					entry_index = MEM16(pool_2 + 0x32u);
					if ((int32_t)entries_left > 0)
					{
						do
						{
							ecx = (MEM32(pool_2) + 0x1Cu) * (int16_t)entry_index;
							entries = MEM32(pool_2 + 0x24u);
							next_index = MEM16(ecx + entries + 0x14u);
							ecx += entries;
							GameObjectEntryDestruct(ecx);
							t1 = entries_left;
							entries_left = t1 - 1u;
							entry_index = (uint16_t)next_index;
						} while (t1 != 1u);
					}
					entry_index = MEM16(pool_2 + 0x30u);
					if (entry_index != 0xFFFFu)
					{
						do
						{
							entries = MEM32(pool_2 + 0x24u);
							ecx = (MEM32(pool_2) + 0x1Cu) * (int16_t)entry_index;
							next_index = MEM16(ecx + entries + 0x14u);
							ecx += entries;
							GameObjectEntryDestruct(ecx);
							entry_index = (uint16_t)next_index;
						} while (next_index != 0xFFFFu);
					}
				}
				family_cursor = family_cursor_2;
				pool_offset += 4u;
			} while ((int32_t)pool_offset < 0x20C);
		}
		family_cursor += 4u;
		family_cursor_2 = family_cursor;
	} while ((int32_t)family_cursor < 0x2B5E00);
	game_object_family_entry = GameObjectFamilies_VA;
	do
	{
		pool_offset_2 = 0x10u;
		do
		{
			family = MEM32(game_object_family_entry);
			if (family != 0u)
			{
				pool = MEM32(family + pool_offset_2);
				if (pool != 0u)
					x86_call(crt_free, 0x0001E4ABu, 1, MEM32(pool + 0x24u));
			}
			pool_offset_2 += 4u;
		} while ((int32_t)pool_offset_2 < 0x20C);
		game_object_family_entry += 4u;
	} while ((int32_t)game_object_family_entry < 0x2B5E00);
	x86_rep_stos32(GameObjectFamilies_VA, 0u, 0x20u);
	return 0u;
}

/* Unloads every family in use (GameObjectUnloadFamily); GameObjectTime and vcGameTime back to 0. */
uint32_t GameObjectsUnloadAll(void)
{
	uint32_t game_object_family = 0, game_object_family_index = 0;

	vcGameTime = 0u;
	GameObjectTime = 0u;
	game_object_family_index = 1u;
	do
	{
		game_object_family = GameObjectFamilies(game_object_family_index);
		if (game_object_family != 0u && GameObjectFamily_users(game_object_family) > 0)
			game_object_family = GameObjectUnloadFamily(game_object_family_index);
		game_object_family_index++;
	} while ((int32_t)game_object_family_index < 0x20);
	return game_object_family;
}

/* Returns the game object handle stored at 0x1E61E0, which callers compare with GameObjectLastHandle and
   pass to GameObjectFromHandle. */
uint32_t GameRootHandleGet(void)
{
	return GameRootScreen;
}

/* Initializes input, pads, game objects and random state by calling vcPadUpdate, GameObjectsUpdate,
   vcRandomReset and related setup functions. */
uint32_t GameStart(uint32_t edi)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, opening_camera_node = 0;

	eax = LevelHasTwoPlayerStandIns();
	esi = eax;
	GameQuitRequested = 0u;
	HUDVisible = 0u;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
	vcPadUpdate();
	TimedEventPoolsReset();
	opening_camera_node = NodeFindByName(OpeningCameraName_VA);
	OpeningCameraNode = opening_camera_node;
	TargetListBuild();
	PlayerSetupUnit(0u, esi);
	PlayerSetupUnit(1u, esi);
	MenuScreenSetCurrent(0u);
	LevelAIInitialize();
	GameObjectsUpdate(&ignored, &ignored_2);
	ScreenFamilyClearEntries(&ignored, &edi);
	LevelMusicPlayAction(ignored, LevelInPlay, 0xFFFFFFFFu);
	vcRandomReset();
	vcPadPlaybackSetActive(1u);
	return edi;
}

/* When VibrationOn is set it disables vibration with vcPadSetVibrationEnabled, then destroys the media
   stream, stops the level music with LevelMusicPlayAction, resets the sound with SoundSystemReset and
   SoundUpdate, destroys all game objects with GameObjectsDestroyAll and GameObjectClearQueue, and clears
   the players, ObjectiveListReset and TimerTableReset before GameRun returns. */
uint32_t GameSessionShutdown(uint32_t edx, uint32_t edi)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((uint32_t)VibrationOn != 0u)
		vcPadSetVibrationEnabled(1u, &ignored, &ignored_2, &edx);
	vcPadPlaybackClose(&ignored, &edx);
	GameplayLevelSetOn(0u);
	LevelMusicPlayAction(ignored, LevelInPlay, 0xFFFFFFFEu);
	SoundSystemReset();
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, &edi);
	vcObjectRelease(LevelInPlay);
	LevelInPlay = 0u;
	GameObjectsDestroyAll(&ignored, &ignored_3);
	GameObjectClearQueue();
	Players(1) = 0u;
	Players(0) = 0u;
	ObjectiveListReset();
	TimerTableReset();
	return edi;
}

typedef volatile struct
{
	float at_0;
	float at_4;
	float at_8;
	float at_C[3];
} GameFrameUpdate_Locals;

/* Runs one game frame: calls vcPadUpdate, then GameObjectsUpdate, sends GameObjectSendMessage 0x32CB to
   the global game object (0x1E61E0) when it has flag bit 0x14, and calls vcObjectReleaseQueued. */
uint32_t GameFrameUpdate(void)
{
	GameFrameUpdate_Locals *local = NULL;
	uint32_t camera = 0, camera_2 = 0, frame = 0, game_loop_exit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_on = 0, node = 0, node_handle = 0, node_handle_3 = 0, player = 0, player_2 = 0, player_handle = 0, screen = 0, screen_2 = 0, screen_handle = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (GameFrameUpdate_Locals *)XBOX_PTR(frame);
	vcPadUpdate();
	PadOpenStateChangeNotify();
	if (Players(0) == 0u)
		GameObjectsUpdate(&ignored, &ignored_2);
	else
	{
		level_on = GameplayLevelIsOn();
		if (level_on == 0u)
			GameObjectsUpdate(&ignored, &ignored_2);
		else
		{
			PlayerReadPad(Players(0));
			EntityAIPoolUpdate();
			TimerUpdateAll();
			GameObjectsUpdate(&ignored, &ignored_2);
			TimedEventsSetTime();
		}
	}
	screen_handle = GameRootScreen;
	if (screen_handle != 0u)
	{
		if (screen_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(screen_handle, &screen, &ignored_2);
			screen_2 = screen;
			screen_handle = GameRootScreen;
		}
		else
			screen_2 = GameObjectLastObject;
		GameObjectSendMessage(0x32CBu, 0u, screen_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
		game_loop_exit = 1u;
		if ((1u & MEM8(Screen_flags_VA(screen_2))) != 0u)
			GameLoopExit = game_loop_exit;
	}
	vcObjectReleaseQueued();
	if (Players(0) != 0u)
	{
		level_on = GameplayLevelIsOn();
		if (level_on != 0u)
		{
			PlayerCameraUpdateByHandle(Players(0));
			node_handle = OpeningCameraNode;
			if (node_handle == 0u)
			{
				g_esp = g_esp + 0x24u;
				return QuadtreeRefreshObjects();
			}
			player_handle = Players(0);
			if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, &player, &ignored_2);
				node_handle = OpeningCameraNode;
				player_2 = player;
			}
			else
				player_2 = GameObjectLastObject;
			if (node_handle != GameObjectLastHandle)
				GameObjectFromHandle(node_handle, &node, &ignored_2);
			else
				node = GameObjectLastObject;
			if (player_2 != 0u && node != 0u)
			{
				camera = PlayerView_camera(Player_view_VA(player_2));
				if (camera != 0u)
				{
					MatrixGetHeadingPitchRoll(camera + 0xCu, frame, frame + 4u, frame + 8u);
					NodeGetPlacement(OpeningCameraNode, frame + 0xCu, frame + 0x18u);
					node_handle_3 = OpeningCameraNode;
					camera_2 = PlayerView_camera(Player_view_VA(player_2));
					local->at_0 = (float)x87_round((double)local->at_0 - (double)local->at_C[0]);
					local->at_4 = (float)x87_round((double)local->at_4 - (double)local->at_C[1]);
					local->at_8 = (float)x87_round((double)local->at_8 - (double)local->at_C[2]);
					GameObjectSetPlacement(node_handle_3, frame, camera_2);
				}
			}
		}
	}
	g_esp = g_esp + 0x24u;
	return QuadtreeRefreshObjects();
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
	uint32_t attached_handle = 0, camera = 0, eax = 0, ecx = 0, entry_count = 0, handle = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, node_kind = 0, player_handle = 0, pool = 0, screen = 0, screen_2 = 0, screen_handle = 0;
	uint32_t entry_count_2 = 0, attached_handle_2 = 0;

	screen_handle = GameRootScreen;
	if (screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(screen_handle, &screen, &ignored);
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
		PlayerRenderView(player_handle, &eax, &ignored_3);
		return eax;
	}
	if ((uint32_t)CameraNodeActive != 0u)
	{
		CameraBuildViewProjectionMatrices(Screen_camera(screen_2), CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA);
		vcSoundSetListener(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA, 0u);
	}
	ObjectListsReset(Screen_camera(screen_2));
	SceneBoundsTreeQueueDraws(Screen_camera(screen_2));
	CameraSortDrawLists(Screen_camera(screen_2));
	ScreenClearViewport(Screen_camera(screen_2), 0u, 0xFF000000u, 1u, 0x3F800000u);
	ScreenFrameUpdate(Screen_camera(screen_2));
	GameObjectSendMessage(0x32C8u, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_4);
	SkyNodesRender(Screen_camera(screen_2));
	draw_flags = 0u;
	LevelTerrainDraw(Screen_camera(screen_2), 0u, draw_flags);
	CameraDrawQueued(Screen_camera(screen_2), &ignored_2, &ignored);
	camera = Screen_camera(screen_2);
	WaterNodesUpdateWithThunder(camera, camera);
	GameObjectSendMessage(0x32C9u, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_4);
	ScreenUpdate(Screen_camera(screen_2), &ignored_2, &ignored);
	LightingRenderStatesReset(Screen_camera(screen_2), &ignored_2, &ecx);
	pool = GameObjectFamily_types(GameObjectFamilies(11))[16];
	entry_count = MEM32(pool + 0x28u);
	i = 0u;
	entry_count_2 = entry_count;
	if ((int32_t)entry_count > 0)
	{
		do
		{
			ecx = MEM32(pool + 0x24u);
			handle = MEM32((MEM32(pool) + 0x1Cu) * i + ecx);
			if ((int32_t)(handle & 0x7F800000u) > 0)
			{
				GameObjectGetAttachedObject(handle, &attached_handle, &ecx);
				attached_handle_2 = attached_handle;
				WaterNodeGetKind(handle, &node_kind, &ecx);
				if (node_kind == 2u)
					LensFlareDraw(attached_handle_2, MEM32(screen_2 + 0x10u), &ignored_2, &ecx, &screen_2);
			}
			i++;
		} while ((int32_t)i < (int32_t)entry_count_2);
	}
	GameObjectSendMessage(0x32CAu, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_2, &ecx, &ignored_4);
	TextObjectDrawPendingAligned(ignored_2, ecx);
	RenderStatesGetPrevious();
	DoNothingStub();
	return ScreenShow();
}

/* Runs the game on the root screen it is given: keeps its handle in GameRootScreen, clears GameRunResult
   and OpeningCameraNode, starts a session with GameStart when GameplayLevelIsOn, runs GameLoopRun on the
   tables at 0x1FF70, 0x20110 and 0x20120, shuts the session down with GameSessionShutdown when a level
   is on, clears GameRootScreen and returns GameRunResult. */
uint32_t GameRun(uint32_t screen_handle)
{
	uint32_t eax = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, level_on = 0, screen_handle_2 = 0;

	screen_handle_2 = screen_handle;
	if (screen_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(screen_handle_2, &ignored, &ignored_2);
	edi = 0u;
	GameRunResult = 0u;
	GameRootScreen = screen_handle_2;
	OpeningCameraNode = 0u;
	level_on = GameplayLevelIsOn();
	if (level_on != 0u)
		edi = GameStart(edi);
	GameLoopExit = edi;
	GameLoopRun(GameFrameUpdate_VA, SoundShutdown_VA, GameFrameProcess_VA, &ignored, &edx);
	level_on = GameplayLevelIsOn();
	if (level_on != 0u)
		edi = GameSessionShutdown(edx, edi);
	eax = GameRunResult;
	GameRootScreen = edi;
	return eax;
}

/* Sets the global at 0x1B09B4 to whether the passed object's +4 word equals 3 and, when it does, sends
   message 0x32CA to the object at +0x348 with GameObjectSendMessage. */
void GameFrameUpdateStateFlagAndNotify(uint32_t view)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, player_view = 0, sniper_screen_handle = 0;

	player_view = view;
	if (player_view == 0u)
		return;
	if ((uint32_t)PlayerView_mode(player_view) != 3u)
	{
		HudPlainGunAmmoGauge = 1u;
		return;
	}
	HudPlainGunAmmoGauge = 0u;
	sniper_screen_handle = PlayerView_sniper_screen_handle(player_view);
	if (sniper_screen_handle == 0u)
		return;
	GameObjectSendMessage(0x32CAu, 0u, sniper_screen_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
}

/* Renders the game frame by clearing the viewport with ScreenClearViewport, rebuilding the object list
   with CameraSortDrawLists, sending messages 0x32C8-0x32CB via GameObjectSendMessage, updating the
   screen with ScreenUpdate, and showing it with ScreenShow, then returns 1. */
uint32_t GameFrameRender(uint32_t ebx, uint32_t screen_handle)
{
	uint8_t draw_flags = 0;
	uint32_t callback = 0, callback_arg = 0, camera = 0, confirm_dialog_screen_handle = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent = 0, player = 0, player_handle = 0, present_callback = 0, rotation = 0, screen = 0, screen_2 = 0, screen_handle_2 = 0, view = 0;
	uint32_t saved_ebx = 0, receiver = 0;

	screen_handle_2 = screen_handle;
	if (screen_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(screen_handle_2, &screen, &ignored);
		screen_2 = screen;
	}
	else
		screen_2 = GameObjectLastObject;
	view = 0u;
	if (screen_2 == 0u)
		return ebx;
	if ((uint32_t)CameraNodeActive == 0u)
	{
		player_handle = Players(0);
		if (player_handle != 0u)
		{
			if (player_handle != GameObjectLastHandle)
				GameObjectFromHandle(player_handle, &player, &ignored);
			else
				player = GameObjectLastObject;
			camera = PlayerView_camera(Player_view_VA(player));
			saved_ebx = ebx;
			CameraCopy(Screen_camera(screen_2), camera);
			rotation = camera + 0xCu;
			CameraBuildViewProjectionMatrices(Screen_camera(screen_2), rotation, camera);
			vcSoundSetListener(rotation, camera, 0u);
			player_handle = Players(0);
			ebx = saved_ebx;
			if (player_handle != GameObjectLastHandle)
				GameObjectFromHandle(player_handle, &player, &ignored);
			else
				player = GameObjectLastObject;
			view = player + 0x50u;
		}
	}
	else
	{
		CameraBuildViewProjectionMatrices(Screen_camera(screen_2), CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA);
		vcSoundSetListener(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA, 0u);
	}
	ObjectListsReset(Screen_camera(screen_2));
	SceneBoundsTreeQueueDraws(Screen_camera(screen_2));
	CameraSortDrawLists(Screen_camera(screen_2));
	ScreenClearViewport(Screen_camera(screen_2), 1u, 0xFF000000u, 1u, 0x3F800000u);
	ScreenFrameUpdate(Screen_camera(screen_2));
	GameObjectSendMessage(0x32C8u, 0u, screen_handle_2, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
	SkyNodesRender(Screen_camera(screen_2));
	draw_flags = 0u;
	LevelTerrainDraw(Screen_camera(screen_2), 0u, draw_flags);
	CameraDrawQueued(Screen_camera(screen_2), &ignored_2, &ecx);
	WaterNodesUpdateWithThunder(ecx, Screen_camera(screen_2));
	GameObjectSendMessage(0x32C9u, 0u, screen_handle_2, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
	ScreenUpdate(Screen_camera(screen_2), &ignored_2, &ignored);
	LightingRenderStatesReset(Screen_camera(screen_2), &ignored_2, &ignored);
	callback = GameAfterRenderCallback;
	if (callback != 0u)
	{
		callback_arg = GameAfterRenderCallbackArg;
		if (callback_arg != 0u)
			x86_icall(callback, 0x000241E2u, 0x000241E4u, 1, callback_arg);
	}
	if (view != 0u)
		GameFrameUpdateStateFlagAndNotify(view);
	parent = Screen_parent(screen_2);
	if (parent != 0u)
		GameObjectSendMessage(0x32CAu, 0u, parent, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
	confirm_dialog_screen_handle = ConfirmDialogHandleMode1;
	if (confirm_dialog_screen_handle == 0u)
	{
		confirm_dialog_screen_handle = ConfirmDialogHandleMode2;
		if (confirm_dialog_screen_handle == 0u)
		{
			GameObjectSendMessage(0x32CAu, 0u, screen_handle_2, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
			receiver = screen_handle_2;
		}
		else
		{
			GameObjectSendMessage(0x32CAu, 0u, confirm_dialog_screen_handle, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
			receiver = ConfirmDialogHandleMode2;
		}
	}
	else
	{
		GameObjectSendMessage(0x32CAu, 0u, confirm_dialog_screen_handle, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
		receiver = ConfirmDialogHandleMode1;
	}
	GameObjectSendMessage(0x32CBu, 0u, receiver, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow();
	SoundUpdate(&ignored_2, &ignored_3);
	present_callback = GameAfterPresentCallback;
	if (present_callback != 0u)
		x86_icall(present_callback, 0x000242A5u, 0x000242A7u, 0);
	return ebx;
}

/* Runs the game frame loop while the object's field 0x164 is zero, calling vcPadUpdate and
   GameFrameRender each iteration and accumulating time in field 0x15C, then calls ScreenClose,
   decrements field 0x168, and returns field 0x164. */
uint32_t GameFrameLoopRun(uint32_t modal_screen)
{
	uint32_t confirm_dialog_screen = 0, confirm_dialog_screen_2 = 0, confirm_dialog_screen_handle = 0, eax = 0, ebp = 0, ebx = 0, ignored = 0, result = 0, result_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	confirm_dialog_screen_handle = modal_screen;
	if (confirm_dialog_screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(confirm_dialog_screen_handle, &confirm_dialog_screen, &ignored);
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
			PadOpenStateChangeNotify();
			ebx = GameFrameRender(ebx, confirm_dialog_screen_handle);
			ConfirmDialogScreen_clock(confirm_dialog_screen_2) += ebx;
		} while ((uint32_t)ConfirmDialogScreen_result(confirm_dialog_screen_2) == ebp);
	}
	result_2 = ConfirmDialogScreen_result(confirm_dialog_screen_2);
	ScreenClose(ignored, confirm_dialog_screen_handle);
	t1 = ConfirmDialogScreen_mode(confirm_dialog_screen_2);
	eax = t1 - 1u;
	ConfirmDialogScreen_mode(confirm_dialog_screen_2) = ebp;
	if (t1 == 1u)
	{
		ConfirmDialogHandleMode1 = ebp;
		return result_2;
	}
	t2 = eax;
	result = result_2;
	if (t2 == 1u)
	{
		ConfirmDialogHandleMode2 = ebp;
		GameAfterPresentCallback = ebp;
		return result;
	}
	ConfirmDialogHandleMode0 = ebp;
	return result;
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

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t pad_port;
	uint32_t at_1C[2];
} GameSetPaused_Locals;

/* Sets the pause flag at 0x1E628C and the max players at 0x1E6290, calls GameObjectPauseFamily for
   families 1 through 11, and restarts or stops sound buffers via SoundSystemRestartBuffers or
   SoundStopAllVoices. */
uint32_t GameSetPaused(uint32_t pause_flag, uint32_t pad_port, uint32_t max_players)
{
	GameSetPaused_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t eax = 0, esi = 0, frame = 0, ignored = 0, ignored_3 = 0, pad_port_2 = 0, pause_flag_2 = 0;
	uint32_t max_players_2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (GameSetPaused_Locals *)XBOX_PTR(frame);
	max_players_2 = max_players;
	pad_port_2 = pad_port;
	pause_flag_2 = pause_flag;
	GamePaused = pause_flag_2;
	GamePausedPort = 4u;
	if (pad_port_2 <= 4u)
		GamePausedPort = pad_port_2;
	GameObjectPauseFamily(1u, pause_flag_2);
	GameObjectPauseFamily(2u, pause_flag_2);
	GameObjectPauseFamily(3u, pause_flag_2);
	GameObjectPauseFamily(4u, pause_flag_2);
	GameObjectPauseFamily(5u, pause_flag_2);
	GameObjectPauseFamily(6u, pause_flag_2);
	GameObjectPauseFamily(7u, pause_flag_2);
	GameObjectPauseFamily(8u, pause_flag_2);
	GameObjectPauseFamily(9u, pause_flag_2);
	GameObjectPauseFamily(0xAu, pause_flag_2);
	GameObjectPauseFamily(0xBu, pause_flag_2);
	if ((uint32_t)GamePaused == 0u)
	{
		if ((uint32_t)GameLoopExit == 0u)
		{
			SoundSystemRestartBuffers(0u);
			LevelMusicResume();
		}
	}
	else
	{
		SoundStopAllVoices();
		LevelMusicPause();
	}
	GameLoopSetMaxTicksPerFrame(pause_flag_2);
	eax = vcPadIsOpen(pad_port_2);
	if (eax == 0u || pause_flag_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	x86_rep_stos32(frame, 0u, 9u);
	if (PlayerCount <= 1)
	{
		esi = max_players_2;
		carry = esi != 0u;
		esi = 0u - esi;
		esi = ((esi - esi - carry) & 0x17u) + 4u;
	}
	else
	{
		esi = 0x17u;
		local->at_1C[1] = 1u;
	}
	local->at_1C[0] = 0u;
	local->pad_port = pad_port_2;
	vcRectCopy(frame, vcScreenRect_VA);
	GameObjectCreate(0xDu, esi, frame, 0x24u, &eax, &ignored, &ignored_3);
	GamePauseScreen = eax;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Returns the pause flag at 0x1E628C. */
uint32_t GameIsPaused(void)
{
	return GamePaused;
}

/* Formats a string into the global buffer 0x1E6298 with crt_sprintf, choosing one of six format strings
   by MEM32(0x1E62D8), and returns that buffer; called from StringTableInit. */
uint32_t StringTableFormatEntry(void)
{
	uint32_t ecx = 0, edx = 0, language_index = 0;

	language_index = StringTableLanguage - 1u;
	if (language_index > 5u)
	{
		ecx = MEM32(StringTableBaseName_VA + 0x4u);
		edx = MEM32(StringTableBaseName_VA + 0x8u);
		MEM32(StringTableEntryName_VA) = MEM32(StringTableBaseName_VA);
		MEM32(StringTableEntryName_VA + 0x4u) = ecx;
		MEM32(StringTableEntryName_VA + 0x8u) = edx;
		return StringTableEntryName_VA;
	}
	switch (language_index)
	{
	case 0:
		x86_call(crt_sprintf, 0x0002474Au, 3, StringTableEntryName_VA, StringTableNameDeuFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 1:
		x86_call(crt_sprintf, 0x00024767u, 3, StringTableEntryName_VA, StringTableNameItlFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 2:
		x86_call(crt_sprintf, 0x00024784u, 3, StringTableEntryName_VA, StringTableNameEspFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 3:
		x86_call(crt_sprintf, 0x000247A1u, 3, StringTableEntryName_VA, StringTableNameFrnFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 4:
		x86_call(crt_sprintf, 0x000247BEu, 3, StringTableEntryName_VA, StringTableNameJpnFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 5:
		x86_call(crt_sprintf, 0x000247DBu, 3, StringTableEntryName_VA, StringTableNameDchFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	}
	unreachable();
}

/* Once: gets the vcStringManager object "stringtable" (vcObjectGet, class 0x12) into StringTable, or
   makes one of that name, and hands it to StringTableSet. Hands back 0 if it has none. */
uint32_t StringTableInit(void)
{
	uint32_t eax = 0, string_table = 0, text = 0;

	if (StringTable != 0u)
		return 1u;
	text = StringTableFormatEntry();
	eax = x86_call(vcObjectGet_entry, 0x0002484Bu, 3, 0x12u, text, StringTableBaseName_VA);
	StringTable = eax;
	if (eax == 0u)
	{
		string_table = vcObjectCreate(0x12u);
		StringTable = string_table;
		text = StringTableFormatEntry();
		vcObjectSetName(StringTable, text);
		eax = StringTable;
		if (eax == 0u)
			return eax;
	}
	StringTableSet(eax);
	return 1u;
}

/* Lets go of StringTable (vcObjectRelease). */
uint32_t StringTableRelease(void)
{
	uint32_t eax = 0;

	eax = StringTable;
	g_eax = eax;
	eax = vcObjectRelease(eax);
	return eax;
}

/* The game's string table, StringTable: what vcStringManagerGetText is handed with a text's number. */
uint32_t StringTableGet(void)
{
	return StringTable;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t pad_open_state_index;
} PadOpenStateChangeNotify_Locals;

/* For each of the four ports compares vcPadIsOpen with the state stored in the pad table and, when it
   differs, calls GameObjectSendMessage with id 0xF00A, vcGameTime and the new state, storing the new
   state in the table. */
uint32_t PadOpenStateChangeNotify(void)
{
	PadOpenStateChangeNotify_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t eax = 0, frame = 0, ignored = 0, ignored_2 = 0, new_state = 0, now = 0, pad_open_state_index = 0, was_open = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (PadOpenStateChangeNotify_Locals *)XBOX_PTR(frame);
	pad_open_state_index = 0u;
	do
	{
		was_open = PadOpenStates(pad_open_state_index);
		eax = vcPadIsOpen(pad_open_state_index);
		if (was_open != eax)
		{
			now = vcGameTime;
			zero = was_open == 0u;
			new_state = zero;
			local->at_0[0] = 0u;
			local->at_0[1] = 0u;
			local->pad_open_state_index = 0u;
			local->at_0[0] = now;
			zero = new_state == 0u;
			PadOpenStates(pad_open_state_index) = new_state;
			local->at_0[1] = (zero == 0u) + 1u;
			local->pad_open_state_index = pad_open_state_index;
			GameObjectSendMessage(0xF00Au, 0u, 0u, frame, 0xCu, 0u, &eax, &ignored, &ignored_2);
		}
		pad_open_state_index++;
	} while ((int32_t)pad_open_state_index < 4);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Stores vcPadIsOpen for each of the four ports into the pad-open table and clears
   ControllerItemsDisabled. */
uint32_t PadOpenStateReset(void)
{
	uint32_t is_open = 0, pad_open_state_index = 0;

	pad_open_state_index = 0u;
	do
	{
		is_open = vcPadIsOpen(pad_open_state_index);
		PadOpenStates(pad_open_state_index) = is_open;
		pad_open_state_index++;
	} while ((int32_t)pad_open_state_index < 4);
	x86_rep_stos32(ControllerItemsDisabled_VA, 0u, 0xCu);
	return 0u;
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
	return GameplayLevelOn;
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
	return DemoPlaybackActive;
}

/* Registers the game classes by calling gcLevel_Register, gcComponent_Register and gcAIData_Register. */
uint32_t GameClassesRegister(void)
{
	uint32_t eax = 0, edx = 0;

	gcLevel_Register();
	gcComponent_Register();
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
	GameObjectsInit();
	PlayerFamilyInit();
	EntityFamilyRegisterAll();
	WeaponFamilyRegister();
	EffectFamilyRegister();
	StructureFamilyRegister();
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
uint32_t GameSystemsShutdown(void)
{
	DoNothingStub();
	EntityFamilyShutdown();
	WeaponTypesShutdown();
	EffectFamilyShutdown();
	BuildingTypeTableShutdown();
	ItemFamilyShutdown();
	DoNothingStub();
	TriggerFamilyShutdown();
	ActionTypesShutdown();
	TriggerFamilyShutdown();
	NodeFamilyShutdown();
	ScreenElementFamilyShutdown();
	ScreenFamilyShutdown();
	return GameObjectsShutdown();
}

/* Calls SavedGamesTaskUpdate, then sets the time stored at 0x1EAB34 to vcGameTime when vcGameTime is
   more than 5000 ms (0x1388) past it, and returns vcGameTime. */
uint32_t GameTimeRefreshStoredTime(void)
{
	uint32_t main_menu_time_stamp = 0;

	SavedGamesTaskUpdate();
	main_menu_time_stamp = vcGameTime;
	if (MainMenuTimeStamp + 0x1388u < main_menu_time_stamp)
		MainMenuTimeStamp = main_menu_time_stamp;
	return main_menu_time_stamp;
}

/* Resets campaign, level, and stats progress, sets level 0, and sets the saved game name to JACK. */
void GameProgressReset(uint32_t *p_eax, uint32_t *p_ebp)
{
	CampaignProgressReset();
	LevelProgressReset();
	StatsResetAllSlots();
	StatsSlotValuesRestoreOrAllocate(1u);
	LevelSetCurrent(0u);
	SavedGameSetName(JACKText_VA);
	VeritechChoicesReset(p_eax, p_ebp);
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
	return GameMode;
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
	uint32_t edi = 0, game_loop_pending_ticks = 0, i = 0, ignored = 0, interpolate_callback_2 = 0;
	uint32_t frame_callback_2 = 0, update_callback_2 = 0;
	uint64_t stack_C = 0, stack = 0;
	double game_loop_tick_fraction = 0, seconds = 0;

	update_callback_2 = update_callback;
	frame_callback_2 = frame_callback;
	GameLoopPendingTicks = 0u;
	PerformanceCounterGetSeconds(&ignored, &seconds);
	stack = double_to_bits(seconds);
	interpolate_callback_2 = interpolate_callback;
	edi = update_callback_2;
	do
	{
		i = 0u;
		PerformanceCounterGetSeconds(&ignored, &seconds);
		stack_C = double_to_bits(seconds);
		if (x87_round(seconds - double_from_bits(stack)) >= 0.032999999821186066)
		{
			do
			{
				if (GameLoopMaxTicksPerFrame <= (int32_t)i || GameLoopPendingTicks > 0)
					break;
				vcGameTime = vcGameTime + 0x21u;
				x86_icall(edi, 0x0010FCD9u, 0x0010FCDBu, 0);
				i++;
				stack = double_to_bits(x87_round(double_from_bits(stack) + 0.032999999821186066));
			} while (x87_round(double_from_bits(stack_C) - double_from_bits(stack)) >= 0.032999999821186066);
		}
		if (vcGameTime != 0u)
		{
			if (x87_round(double_from_bits(stack_C) - double_from_bits(stack)) >= 0.032999999821186066)
				stack = double_to_bits(x87_round(double_from_bits(stack_C) - 0.032999999821186066));
			x86_icall(frame_callback_2, 0x0010FD2Bu, 0x0010FD2Eu, 0);
			if ((uint32_t)GameLoopInterpolates != 0u)
			{
				game_loop_tick_fraction = x87_round(x87_round(double_from_bits(stack_C) - double_from_bits(stack)) * 30.30303046723043);
				GameLoopTickFraction = (float)game_loop_tick_fraction;
				if (!(game_loop_tick_fraction < 1.0))
					GameLoopTickFraction = 1.0;
				x86_icall(interpolate_callback_2, 0x0010FD62u, 0x0010FD64u, 0);
			}
		}
		if (GameLoopPendingTicks > 0)
		{
			do
			{
				game_loop_pending_ticks = GameLoopPendingTicks - 0x21u;
				vcGameTime = vcGameTime + 0x21u;
				GameLoopPendingTicks = game_loop_pending_ticks;
				x86_icall(edi, 0x0010FD91u, 0x0010FD93u, 0);
			} while (GameLoopPendingTicks > 0);
		}
		SoundUpdate(&ignored, p_edx);
		*p_eax = GameLoopExit;
	} while (*p_eax == 0u);
}

/* The platform part of GameInitializeSubsystems: reads the performance counter's frequency into
   PerformanceSecondsPerTick, sets the file cache size, then starts the screen (vcScreenInit), sound
   (SoundSystemInit) and pads (vcPadInit) and gives the C runtime's random generator the time. */
void GameInitializePlatform(void)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, edx = 0;

	x86_call(xapi_QueryPerformanceFrequency, 0x00112A8Au, 1, PerformanceCounterFrequency_VA);
	arg1 = PerformanceCounterFrequency(1);
	arg0 = PerformanceCounterFrequency(0);
	MEMD(PerformanceSecondsPerTick_VA) = x87_round(1.0 / (double)(int64_t)MEM64(PerformanceCounterFrequency_VA));
	x86_call(crt_aulldiv, 0x00112AB5u, 4, arg0, arg1, 0x3E8u, 0u);
	eax = g_eax;
	edx = g_edx;
	PerformanceCounterFrequency(0) = eax;
	PerformanceCounterFrequency(1) = edx;
	x86_call(xapi_XSetFileCacheSize, 0x00112ACAu, 1, 0x80000u);
	vcScreenInit();
	SoundSystemInit();
	vcPadInit();
	eax = x86_call(crt_time, 0x00112AE0u, 1, 0u);
	x86_call(crt_srand, 0x00112AE6u, 1, eax);
}

/* Shuts the input and display systems down by calling vcPadShutdown, DirectSoundReleaseBuffers and
   vcScreenShutdown. */
void GameShutdownPlatform(void)
{
	uint32_t edx = 0;

	vcPadShutdown();
	edx = DirectSoundReleaseBuffers();
	vcScreenShutdown();
}

typedef volatile struct
{
	uint64_t at_0;
} PerformanceCounterGetSeconds_Locals;

/* reads xapi_QueryPerformanceCounter and returns the counter scaled by the constant at 0x23D2C8 as
   seconds. */
void PerformanceCounterGetSeconds(uint32_t *p_eax, double *p_seconds)
{
	PerformanceCounterGetSeconds_Locals *local = NULL;
	uint32_t frame = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (PerformanceCounterGetSeconds_Locals *)XBOX_PTR(frame);
	*p_eax = x86_call(xapi_QueryPerformanceCounter, 0x00112B0Du, 1, frame);
	*p_seconds = x87_round((double)(int64_t)local->at_0 * MEMD(PerformanceSecondsPerTick_VA));
	g_esp = g_esp + 8u;
}

/* Starts the game's subsystems, the counterpart of GameShutdownSubsystems: GameInitializePlatform, the
   screen rectangle, the object system and scene, then registers every engine class (vcTexture to
   vcPhysiqueManager and vcSFXBank), starts the storage devices (StorageDevicesInit) and the pads
   (vcPadRumbleInit); answers 1. */
void GameInitializeSubsystems(uint32_t arg0)
{
	uint32_t edx = 0;
	uint32_t data_dir = 0;

	data_dir = arg0;
	GameInitializePlatform();
	vcScreenRectReset();
	vcObjectSystemInit(data_dir);
	edx = g_edx;
	vcSceneInit();
	vcTexture_Register();
	vcMaterial_Register();
	vcLight_Register();
	vcSpline_Register();
	edx = vcSplineObject_Register();
	edx = vcMesh_Register(edx);
	vcObject_Register(edx);
	vcSceneExport_Register();
	vcMotionFiles_Register();
	vcMultiSub_Register();
	edx = vcParticleSystem_Register();
	vcBeamParticleSystem_Register(edx);
	vcMultiSubObject_Register();
	edx = vcGeometryTrail_Register();
	vcTerrain_Register(edx);
	vcSound_Register();
	vcRefObject_Register();
	vcSkybox_Register();
	vcStringManager_Register();
	edx = vcWater_Register();
	vcShadow_Register(edx);
	vcSpaceScene_Register();
	vcLineEffect_Register();
	edx = g_edx;
	vcSkyScene_Register();
	vcLensFlare_Register();
	edx = vcMusic_Register();
	vcPak_Register();
	edx = vcVolumeObject_Register();
	vcDecalMgr_Register();
	vcMovieSetSoundSystem(edx);
	vcPhysiqueManager_Register();
	edx = StorageDevicesInit();
	vcSFXBank_Register();
	vcPadRumbleInit();
}

/* Shuts the game subsystems down in order with vcObjectReleaseQueued, SoundSystemShutdown,
   LightQuadtreeDestroy, StorageDevicesFree, vcPadRumbleStopAll, vcSceneShutdown, vcObjectSystemShutdown
   and GameShutdownPlatform, returning 1. */
void GameShutdownSubsystems(void)
{
	uint32_t edx = 0, ignored = 0;

	vcObjectReleaseQueued();
	DoNothing();
	DoNothing();
	DoNothing();
	SoundSystemShutdown();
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
	LightQuadtreeDestroy();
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
	edx = StorageDevicesFree();
	DoNothing();
	vcPadRumbleStopAll(&ignored, &edx);
	vcSceneShutdown();
	vcObjectSystemShutdown();
	DoNothing();
	GameShutdownPlatform();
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
	g_eax = GameSessionFrame(g_ebp);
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	GameSessionRun(&eax_out, &edx_out, &ebp_out, &edi_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void ScreenshotSave_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenshotSave();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameLogosPlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameLogosPlay();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LegalScreenPlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LegalScreenPlay();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameMain_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameMain();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameLaunch_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameLaunch();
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
	GameObjectsUpdate(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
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
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectsDestroyAll(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectsShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsShutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectsUnloadAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectsUnloadAll();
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
	g_eax = GameFrameLoopRun(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = GameSetPaused(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = StringTableFormatEntry();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableInit();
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
	g_eax = PadOpenStateChangeNotify();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = GameSystemsShutdown();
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	GameProgressReset(&eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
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
	GameShutdownPlatform();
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
	double f0_out;
	PerformanceCounterGetSeconds(&eax_out, &f0_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void GameInitializeSubsystems_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameInitializeSubsystems(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameShutdownSubsystems_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameShutdownSubsystems();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
