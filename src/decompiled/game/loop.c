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
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	double f0 = 0, ignored64 = 0;

	eax = skipping;
	CinemaSkipping = eax;
	if (eax == 0u)
	{
		SoundMasterVolumeSet(CinemaSkipSavedVolume_BITS, &ignored, &edx, &ignored64);
		SoundPauseSet(0u, &ignored, &edx);
		vcPadSetVibrationEnabled(VibrationOn, &eax, &ignored_2, &ignored_3);
		return eax;
	}
	eax = CinemaNodeEventListFromHandle(CinemaPlaying);
	esi = eax;
	CinemaNodeSetSkipped(CinemaPlaying, 1u);
	GameLoopSetPendingTicks(MEM32(esi + 0x18u) - MEM32(esi + 0x10u));
	SoundMasterVolumeSet(0u, &ignored, &edx, &f0);
	CinemaSkipSavedVolume = (float)f0;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &edx);
	SoundPauseSet(1u, &ignored, &edx);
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, port_2 = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	eax = GameIsPaused();
	if (eax != 0u)
		return eax;
	eax = GamePauseScreen;
	if (eax != 0u)
	{
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3, &esi, &edi);
	eax = StringTableGet();
	esi_2 = eax;
	if (Players(0) != 0u)
	{
		vcPadIsOpen(PlayerPorts(0), &eax, &ignored_3);
		if (eax == 0u)
		{
			GameSetPaused(1u, PlayerPorts(0), eax, &ignored, &ignored_3);
			stack = PlayerPorts(0) + 1u;
			vcStringManagerGetText(esi_2, 0x7EEu, &eax, &ignored_2, &edx);
			g_edx = edx;
			x86_call(crt_sprintf, 0x0001110Bu, 4, PadReconnectTextBufferUpdate_VA, eax, 1u, stack);
			eax = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port_2 = PlayerPorts(0);
			PadReconnectText = eax;
			ScreenSetPort(eax, port_2);
		}
	}
	if (Players(1) != 0u)
	{
		vcPadIsOpen(PlayerPorts(1), &eax, &ignored_3);
		if (eax == 0u)
		{
			GameSetPaused(1u, PlayerPorts(1), eax, &ignored, &ignored_3);
			stack = PlayerPorts(1) + 1u;
			vcStringManagerGetText(esi_2, 0x7EEu, &eax, &ignored_2, &edx);
			g_edx = edx;
			x86_call(crt_sprintf, 0x00011180u, 4, PadReconnectTextBufferUpdate_VA, eax, 2u, stack);
			eax = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port_2 = PlayerPorts(1);
			PadReconnectText = eax;
			ScreenSetPort(eax, port_2);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			PlayerReadPad(Players(0));
			eax = Players(1);
			if (eax != 0u)
				PlayerReadPad(eax);
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
			SoundPauseSet(0u, &ignored, &edx);
			vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				PlayerReadPad(Players(0));
				eax = Players(1);
				if (eax != 0u)
					PlayerReadPad(eax);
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
				eax = CinemaNodeEventListFromHandle(ecx);
				if ((int32_t)MEM32(eax + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax = Players(1);
						if (eax != 0u)
							PlayerReadPad(eax);
					}
				}
				else
				{
					CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax = Players(1);
						if (eax != 0u)
							PlayerReadPad(eax);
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
						eax = Players(1);
						if (eax != 0u)
							PlayerReadPad(eax);
					}
				}
				else
				{
					eax = CinemaNodeEventListFromHandle(ecx);
					if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax = Players(1);
						if (eax != 0u)
							PlayerReadPad(eax);
					}
				}
			}
		}
		else
		{
			eax = eax * 0x210u;
			if (MEM32(eax + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				eax = CinemaNodeEventListFromHandle(ecx);
				if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					CinemaSkipSet(1u);
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					eax = Players(1);
					if (eax != 0u)
						PlayerReadPad(eax);
				}
			}
			else
			{
				zero = MEM32(eax + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					eax = CinemaNodeEventListFromHandle(ecx);
					if ((int32_t)MEM32(eax + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
				}
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					eax = Players(1);
					if (eax != 0u)
						PlayerReadPad(eax);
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
	vcObjectReleaseQueued();
	eax = Players(0);
	if (eax != 0u)
		PlayerCameraUpdateByHandle(edi, eax, &ignored, &ebx, &ebp);
	eax = Players(1);
	if (eax != 0u)
		PlayerCameraUpdateByHandle(edi, eax, &ignored, &ebx, &ebp);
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
	uint32_t eax_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, port = 0, volume = 0;
	uint32_t stack = 0;
	double ignored64 = 0;

	if (eax != 0u)
		return eax;
	eax_2 = GamePauseScreen;
	if (eax_2 != 0u)
	{
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
		GamePauseScreen = 0u;
	}
	vcPadUpdate();
	PadOpenStateChangeNotify(&ignored, &ignored_3, &esi, &edi);
	eax_2 = StringTableGet();
	esi_2 = eax_2;
	if (Players(0) != 0u)
	{
		vcPadIsOpen(PlayerPorts(0), &eax_2, &ignored_3);
		if (eax_2 == 0u)
		{
			GameSetPaused(1u, PlayerPorts(0), eax_2, &ignored, &ignored_3);
			stack = PlayerPorts(0) + 1u;
			vcStringManagerGetText(esi_2, 0x7EEu, &eax_2, &ignored_2, &edx);
			g_edx = edx;
			x86_call(crt_sprintf, 0x0001110Bu, 4, PadReconnectTextBufferUpdate_VA, eax_2, 1u, stack);
			eax_2 = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port = PlayerPorts(0);
			PadReconnectText = eax_2;
			ScreenSetPort(eax_2, port);
		}
	}
	if (Players(1) != 0u)
	{
		vcPadIsOpen(PlayerPorts(1), &eax_2, &ignored_3);
		if (eax_2 == 0u)
		{
			GameSetPaused(1u, PlayerPorts(1), eax_2, &ignored, &ignored_3);
			stack = PlayerPorts(1) + 1u;
			vcStringManagerGetText(esi_2, 0x7EEu, &eax_2, &ignored_2, &edx);
			g_edx = edx;
			x86_call(crt_sprintf, 0x00011180u, 4, PadReconnectTextBufferUpdate_VA, eax_2, 2u, stack);
			eax_2 = ScreenCreateTextObjectFromEntity(0u, PadReconnectTextBufferUpdate_VA, 3u, 1u);
			port = PlayerPorts(1);
			PadReconnectText = eax_2;
			ScreenSetPort(eax_2, port);
		}
	}
	ecx = CinemaPlaying;
	if (ecx == 0u)
	{
		if ((uint32_t)CinemaSkipping != 1u)
		{
			PlayerReadPad(Players(0));
			eax_2 = Players(1);
			if (eax_2 != 0u)
				PlayerReadPad(eax_2);
		}
		else
		{
			volume = CinemaSkipSavedVolume_BITS;
			CinemaSkipping = 0u;
			SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
			SoundPauseSet(0u, &ignored, &edx);
			vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
			if (CinemaPlaying == 0u)
			{
				PlayerReadPad(Players(0));
				eax_2 = Players(1);
				if (eax_2 != 0u)
					PlayerReadPad(eax_2);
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
				eax_2 = CinemaNodeEventListFromHandle(ecx);
				if ((int32_t)MEM32(eax_2 + 0x10u) <= 0x1F4 || (uint32_t)CinemaSkipping != 0u)
				{
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax_2 = Players(1);
						if (eax_2 != 0u)
							PlayerReadPad(eax_2);
					}
				}
				else
				{
					CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax_2 = Players(1);
						if (eax_2 != 0u)
							PlayerReadPad(eax_2);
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
						eax_2 = Players(1);
						if (eax_2 != 0u)
							PlayerReadPad(eax_2);
					}
				}
				else
				{
					eax_2 = CinemaNodeEventListFromHandle(ecx);
					if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
					if (CinemaPlaying == 0u)
					{
						PlayerReadPad(Players(0));
						eax_2 = Players(1);
						if (eax_2 != 0u)
							PlayerReadPad(eax_2);
					}
				}
			}
		}
		else
		{
			eax_2 = eax_2 * 0x210u;
			if (MEM32(eax_2 + vcPad_pressed_a_VA(vcPads_VA)) != 0u)
			{
				eax_2 = CinemaNodeEventListFromHandle(ecx);
				if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
					CinemaSkipSet(1u);
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					eax_2 = Players(1);
					if (eax_2 != 0u)
						PlayerReadPad(eax_2);
				}
			}
			else
			{
				zero = MEM32(eax_2 + vcPad_pressed_start_VA(vcPads_VA)) == 0u;
				if (zero == 0u)
				{
					eax_2 = CinemaNodeEventListFromHandle(ecx);
					if ((int32_t)MEM32(eax_2 + 0x10u) > 0x1F4 && (uint32_t)CinemaSkipping == 0u)
						CinemaSkipSet(1u);
				}
				if (CinemaPlaying == 0u)
				{
					PlayerReadPad(Players(0));
					eax_2 = Players(1);
					if (eax_2 != 0u)
						PlayerReadPad(eax_2);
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
	vcObjectReleaseQueued();
	eax_2 = Players(0);
	if (eax_2 != 0u)
		PlayerCameraUpdateByHandle(edi, eax_2, &ignored, &ebx, &ebp);
	eax_2 = Players(1);
	if (eax_2 != 0u)
		PlayerCameraUpdateByHandle(edi, eax_2, &ignored, &ebx, &ebp);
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
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, volume = 0;
	double ignored64 = 0;

	VersusCheckMatchEnd(&eax, &ecx);
	if (eax != 0u)
		MissionEndStart(1u, 0xFFFFFFFFu, &ignored, &ecx, &ebx, &ebp, &esi);
	SoundFadeAndReleaseBuffers(&ignored, &ecx);
	if ((uint32_t)CinemaSkipping != 0u && CinemaPlaying == 0u)
	{
		volume = CinemaSkipSavedVolume_BITS;
		CinemaSkipping = 0u;
		SoundMasterVolumeSet(volume, &ignored, &edx, &ignored64);
		SoundPauseSet(0u, &ignored, &edx);
		ecx = VibrationOn;
		vcPadSetVibrationEnabled(ecx, &ignored, &ecx, &ignored_2);
	}
	eax = vcPadPlaybackGetInputTime();
	if (eax != 0u)
		MissionEndStart(0u, 0u, &eax, &ecx, &ebx, &ebp, &esi);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, port = 0;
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
					vcPadRecordSetActive(edi);
					DemoPlaybackSetActive(edi);
				}
				vcPadUpdate();
				PadOpenStateChangeNotify(&ignored, &edx_2, &esi, &edi);
				ecx = PadReconnectText;
				if (ecx == edi)
				{
					eax = GamePauseScreen;
					ecx = eax & 0x3F800u;
					if (ecx == 0xD800u)
					{
						ebp = MissionFailedVoiceUpdate(ecx, edx_2, ebp, eax);
						eax = GamePauseScreen;
					}
					GameObjectSendMessage(0x32CBu, edi, eax, edi, edi, 0u, &ignored, &ignored_3, &ignored_2, &esi);
					eax = GamePauseScreen;
					if (eax != GameObjectLastHandle)
						GameObjectFromHandle(eax, &eax, &ignored_3, &ignored_2);
					else
						eax = GameObjectLastObject;
					if (eax == edi)
					{
						GameSetPaused(edi, edi, edi, &ignored, &ignored_2);
						GamePauseScreen = edi;
					}
					eax = StringTableGet();
					esi = eax;
					if (Players(0) != edi)
					{
						vcPadIsOpen(PlayerPorts(0), &eax, &ignored_2);
						if (eax == 0u)
						{
							GameSetPaused(1u, PlayerPorts(0), edi, &ignored, &ignored_2);
							stack_C = PlayerPorts(0) + 1u;
							vcStringManagerGetText(esi, 0x7EEu, &eax, &ignored_3, &edx_2);
							g_edx = edx_2;
							x86_call(crt_sprintf, 0x0001157Du, 4, PadReconnectTextBuffer_VA, eax, 1u, stack_C);
							eax = ScreenCreateTextObjectFromEntity(edi, PadReconnectTextBuffer_VA, 3u, 1u);
							port = PlayerPorts(0);
							PadReconnectText = eax;
							ScreenSetPort(eax, port);
						}
					}
					if (Players(1) != edi)
					{
						vcPadIsOpen(PlayerPorts(1), &eax, &ignored_2);
						if (eax == 0u)
						{
							GameSetPaused(1u, PlayerPorts(1), edi, &ignored, &ignored_2);
							stack_C = PlayerPorts(1) + 1u;
							vcStringManagerGetText(esi, 0x7EEu, &eax, &ignored_3, &edx_2);
							g_edx = edx_2;
							x86_call(crt_sprintf, 0x000115F0u, 4, PadReconnectTextBuffer_VA, eax, 2u, stack_C);
							eax = ScreenCreateTextObjectFromEntity(edi, PadReconnectTextBuffer_VA, 3u, 1u);
							port = PlayerPorts(1);
							PadReconnectText = eax;
							ScreenSetPort(eax, port);
						}
					}
				}
				else
				{
					if (ecx != GameObjectLastHandle)
					{
						GameObjectFromHandle(ecx, &eax, &ignored_3, &ignored_2);
						ecx = PadReconnectText;
					}
					else
						eax = GameObjectLastObject;
					if (eax == edi)
						PadReconnectText = edi;
					else
					{
						eax = ScreenGetModalResult(ecx);
						if (eax != 0u)
						{
							ScreenClose(PadReconnectText, &ignored_3, &ignored_2);
							if (GamePauseScreen != edi)
								PadReconnectText = edi;
							else
							{
								GameSetPaused(edi, edi, edi, &ignored, &ignored_2);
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
						PlayerRenderView(Players(0), &ignored, &ignored_2, &ebx, &ebp);
						eax = Players(1);
						if (eax != edi)
							PlayerRenderView(eax, &ignored, &ignored_2, &ebx, &ebp);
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
				PlayerRenderView(eax, &eax, &edx, &ebx, &ebp);
				if ((uint32_t)ScreenshotEveryFrame == edi)
					return eax;
				return ScreenshotSave(edx);
			}
			SniperModelsSetVisible(FirstPlayerSniperModels_VA, edi, &ignored, &ignored_2);
			PlayerRenderView(Players(0), &ignored, &edx, &ebx, &ebp);
			SniperModelsSetVisible(FirstPlayerSniperModels_VA, 1u, &ignored, &edx);
			eax = Players(1);
			if (eax != edi)
			{
				SniperModelsSetVisible(SecondPlayerSniperModels_VA, edi, &ignored, &ignored_2);
				PlayerRenderView(Players(1), &ignored, &edx, &ebx, &ebp);
				SniperModelsSetVisible(SecondPlayerSniperModels_VA, 1u, &eax, &edx);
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
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, player = 0;
	uint32_t saved_edi = 0, saved_esi = 0;

	esi = 0u;
	GameQuitRequested = 0u;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
	TimedEventPoolsReset(&ignored, &ebx);
	TargetListBuild(&ignored, &ignored_3);
	eax = LevelGetCurrent();
	eax = LevelGetFlags(eax);
	if ((eax & 0x80u) == 0u)
	{
		ControllerItemsDisabledClear();
		PlayerControlsOnSet(1u);
	}
	else
	{
		saved_edi = edi;
		saved_esi = esi;
		x86_rep_stos32(ControllerItemsDisabled_VA, 1u, 0xCu);
		PlayerControlsOnSet(saved_esi);
		edi = saved_edi;
	}
	MenuScreenSetCurrent(esi);
	eax = PlayerCount;
	CinemaSkipping = esi;
	MissionCompleted = esi;
	HUDVisible = 1u;
	VersusWinner = 0xFFFFFFFFu;
	if (eax != 2u || Players(1) == esi)
		vcSoundSetPlayerCount(1u);
	else
	{
		eax = Players(0);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored_2, &ignored_3);
		else
			eax = GameObjectLastObject;
		PlayerCameraSetMode(eax + 0x50u, esi, &ignored, &ebx, &ebp, &esi, &edi);
		eax = Players(1);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored_2, &ignored_3);
		else
			eax = GameObjectLastObject;
		PlayerCameraSetMode(eax + 0x50u, esi, &ignored, &ebx, &ebp, &esi, &edi);
		eax = Players(0);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &player, &ignored_2, &ignored_3);
		else
			player = GameObjectLastObject;
		HUDScreenSetEnemyTargetVisible(Player_hud(player), esi);
		eax = Players(1);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &player, &ignored_2, &ignored_3);
		else
			player = GameObjectLastObject;
		HUDScreenSetEnemyTargetVisible(Player_hud(player), esi);
		vcSoundSetPlayerCount(2u);
	}
	LevelAIInitialize(&ignored, &ebx, &ebp, &esi, &edi);
	GameObjectsUpdate(&ignored, &ignored_2, &ignored_3);
	ScreenFamilyClearEntries(&ignored, &edi);
	VersusFogSet();
	PlayerShotStatsReset();
	edx = LevelInPlay;
	LevelMusicPlayAction(edx, 0xFFFFFFFFu, &ignored, &edx, &edi);
	vcPadSetVibrationEnabled(VibrationOn, &ignored, &ignored_2, &ignored_3);
	vcRandomReset();
	vcPadPlaybackSetActive(1u);
	vcPadRecordSetActive(1u);
	eax = CinemaNodeAnyAutoStart();
	SessionOpensWithCinema = eax;
	GameLoopExit = esi;
	GameLoopRun(GameUpdate_VA, GameSessionCheckEnd_VA, GameSessionFrame_VA, &ignored, &ignored_3, &ebx, &ebp, &esi, &edi);
	ScreenShowCenteredMessage(ebx, ebp, esi, &ignored, &edx, &esi, &edi);
	vcPadRumbleStopAll(&ignored, &edx);
	vcPadPlaybackClose(&ignored, &edx);
	GameplayLevelSetOn(esi);
	MissionTime = vcGameTime;
	ControllerItemsDisabledClear();
	SpeechStreamClose(&ignored, &edx);
	edx = LevelInPlay;
	LevelMusicPlayAction(edx, 0xFFFFFFFEu, &ignored, &edx, &edi);
	SoundSystemReset(edx);
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, &ignored_4);
	AwardCheckUnlocks();
	vcObjectRelease(LevelInPlay);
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
	uint32_t eax = 0, edx_2 = 0, esi = 0;

	eax = ScreenshotNumber;
	esi = 0u;
	g_esp = g_esp - 0x100u;
	if (eax != 0xFFFFFFFFu)
	{
		eax++;
		ScreenshotNumber = eax;
		g_edx = edx;
		eax = x86_call(crt_sprintf, 0x000124B4u, 3, g_esp, ScreenshotFileNameFormat_VA, eax);
		DoNothing();
		g_esp = g_esp + 0x100u;
		return eax;
	}
	g_edx = edx;
	x86_call(crt_sprintf, 0x00012463u, 3, g_esp, ScreenshotFileNameFormat_VA, esi);
	eax = vcFileExists(g_esp);
	if (eax != 0u)
	{
		do
		{
			esi++;
			edx_2 = g_esp;
			g_edx = edx_2;
			x86_call(crt_sprintf, 0x00012485u, 3, edx_2, ScreenshotFileNameFormat_VA, esi);
			eax = vcFileExists(g_esp);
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
								GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
											GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi_2);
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
											SceneHitTreeRaycast(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &eax, &ignored);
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
													GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi_2);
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
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
													MEM32(esi + 0x18u) = 0xFFFFFFFFu;
													MEM32(g_esp + 0x20u) = MEM32(esi);
													GameObjectDeliver(ebp, g_esp, g_esp + 0x18u, 0u, &ignored, &ignored_2, &ignored_3);
													esi = MEM32(g_esp);
												}
											}
											eax = MEM32(esi + 8u);
											if (eax != 0u)
											{
												x86_icall(eax, 0x0001DAD3u, 0x0001DAD5u, 5, esi, edi, GameObjectTime, MEM32(g_esp + 4u), MEM32(g_esp + 0x14u));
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
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
									MEM32(g_esp + 0x1Cu) = eax;
									MEM16(g_esp + 0x24u) = ebp;
									MEM32(g_esp + 0x14u) = 0xFFFAu;
									MEM32(g_esp + 0x18u) = ebp;
									MEM16(esi + 0xCu) = 0x7FFFu;
									GameObjectDeliver(edi, g_esp, g_esp + 0x14u, g_esp + 0x10u, &ignored, &ignored_2, &ignored_3);
									eax = MEM32(g_esp);
								}
								if (MEM32(eax) == GameObjectLastHandle)
								{
									GameObjectLastHandle = ebp;
									GameObjectLastObject = ebp;
								}
								MEM32(eax) = MEM32(eax) & 0x807FFFFFu;
							}
							GameObjectEntryFree(MEM32(esi));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx_2 = 0, esi = 0;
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
					g_edx = edx;
					x86_call(crt_free, 0x0001E4ABu, 1, MEM32(eax + 0x24u));
					edx = g_edx;
				}
			}
			esi += 4u;
		} while ((int32_t)esi < 0x20C);
		edi_2 += 4u;
	} while ((int32_t)edi_2 < 0x2B5E00);
	x86_rep_stos32(GameObjectFamilies_VA, 0u, 0x20u);
	return 0u;
}

/* Unloads every family in use (GameObjectUnloadFamily); GameObjectTime and vcGameTime back to 0. */
uint32_t GameObjectsUnloadAll(uint32_t edx)
{
	uint32_t eax = 0, esi = 0;

	vcGameTime = 0u;
	GameObjectTime = 0u;
	esi = 1u;
	do
	{
		eax = GameObjectFamilies(esi);
		if (eax != 0u && (int32_t)MEM32(eax + 0x214u) > 0)
			GameObjectUnloadFamily(esi, &eax, &edx);
		esi++;
	} while ((int32_t)esi < 0x20);
	return eax;
}

/* Returns the game object handle stored at 0x1E61E0, which callers compare with GameObjectLastHandle and
   pass to GameObjectFromHandle. */
uint32_t GameRootHandleGet(void)
{
	return GameRootScreen;
}

/* Initializes input, pads, game objects and random state by calling vcPadUpdate, GameObjectsUpdate,
   vcRandomReset and related setup functions. */
void GameStart(uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = LevelHasTwoPlayerStandIns();
	esi = eax;
	GameQuitRequested = 0u;
	HUDVisible = 0u;
	vcPadSetVibrationEnabled(0u, &ignored, &ignored_2, &ignored_3);
	vcPadUpdate();
	TimedEventPoolsReset(&ignored, p_ebx);
	eax = NodeFindByName(OpeningCameraName_VA);
	OpeningCameraNode = eax;
	TargetListBuild(&ignored, &ignored_3);
	PlayerSetupUnit(0u, esi);
	PlayerSetupUnit(1u, esi);
	MenuScreenSetCurrent(0u);
	LevelAIInitialize(&ignored, p_ebx, p_ebp, &esi, p_edi);
	GameObjectsUpdate(&ignored, &ignored_2, &edx);
	ScreenFamilyClearEntries(&ignored, p_edi);
	LevelMusicPlayAction(LevelInPlay, 0xFFFFFFFFu, &ignored, &edx, p_edi);
	vcRandomReset();
	vcPadPlaybackSetActive(1u);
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
	LevelMusicPlayAction(LevelInPlay, 0xFFFFFFFEu, &ignored, &edx, &edi);
	SoundSystemReset(edx);
	SoundUpdate(&ignored, &ignored_3);
	LevelAIShutdown(&ignored, &edi);
	vcObjectRelease(LevelInPlay);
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, position = 0;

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
			PlayerReadPad(Players(0));
			EntityAIPoolUpdate();
			TimerUpdateAll(&ignored, &ebx);
			GameObjectsUpdate(&ignored, &ignored_3, &ignored_2);
			TimedEventsSetTime();
		}
	}
	eax = GameRootScreen;
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			GameObjectFromHandle(eax, &eax, &ignored_3, &ignored_2);
			esi_2 = eax;
			eax = GameRootScreen;
		}
		else
			esi_2 = GameObjectLastObject;
		GameObjectSendMessage(0x32CBu, 0u, eax, 0u, 0u, 0u, &ignored, &ignored_3, &ignored_2, &esi_2);
		eax = 1u;
		if ((1u & MEM8(esi_2 + 0x14u)) != 0u)
			GameLoopExit = eax;
	}
	vcObjectReleaseQueued();
	if (Players(0) != 0u)
	{
		eax = GameplayLevelIsOn();
		if (eax != 0u)
		{
			PlayerCameraUpdateByHandle(edi, Players(0), &ignored, &ebx, &ebp);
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
				GameObjectFromHandle(eax, &eax, &ignored_3, &ignored_2);
				ecx = OpeningCameraNode;
				player = eax;
			}
			else
				player = GameObjectLastObject;
			if (ecx != GameObjectLastHandle)
				GameObjectFromHandle(ecx, &eax, &ignored_3, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (player != 0u && eax != 0u)
			{
				eax = PlayerView_camera(Player_view_VA(player));
				if (eax != 0u)
				{
					MatrixGetHeadingPitchRoll(eax + 0xCu, g_esp, g_esp + 4u, g_esp + 8u);
					NodeGetPlacement(OpeningCameraNode, g_esp + 0xCu, g_esp + 0x18u);
					edx = OpeningCameraNode;
					position = PlayerView_camera(Player_view_VA(player));
					MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp) - FLOAT_AT(g_esp + 0xCu));
					MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(g_esp + 0x10u));
					MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(g_esp + 0x14u));
					GameObjectSetPlacement(edx, g_esp, position);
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0;

	eax = GameRootScreen;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		screen = eax;
		eax = GameRootScreen;
	}
	else
		screen = GameObjectLastObject;
	if (eax == 0u || screen == 0u)
	{
		GameLoopExit = 1u;
		return eax;
	}
	if ((uint32_t)Screen_port(screen) != 0xFFFFFFFFu)
		PlayerPadCheck();
	eax = Players(0);
	if (eax != 0u)
	{
		PlayerRenderView(eax, &eax, &ignored_2, &ebx, &ebp);
		return eax;
	}
	if ((uint32_t)CameraNodeActive != 0u)
	{
		CameraBuildViewProjectionMatrices(Screen_camera(screen), CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA);
		vcSoundSetListener(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA, 0u, &ignored_3, &ignored_2);
	}
	ObjectListsReset(Screen_camera(screen));
	SceneBoundsTreeQueueDraws(Screen_camera(screen));
	CameraSortDrawLists(Screen_camera(screen));
	ScreenClearViewport(Screen_camera(screen), 0u, 0xFF000000u, 1u, 0x3F800000u, &ignored_3, &ignored_2);
	ScreenFrameUpdate(Screen_camera(screen));
	GameObjectSendMessage(0x32C8u, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &screen);
	SkyNodesRender(MEM32(screen + 0x10u));
	LevelTerrainDraw(MEM32(screen + 0x10u), 0u, 0u, &ignored_3, &screen, &edi);
	CameraDrawQueued(MEM32(screen + 0x10u), &ignored_3, &ignored);
	ecx = MEM32(screen + 0x10u);
	WaterNodesUpdateWithThunder(ecx, ecx);
	GameObjectSendMessage(0x32C9u, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &screen);
	ScreenUpdate(MEM32(screen + 0x10u), &ignored_3, &ignored);
	LightingRenderStatesReset(MEM32(screen + 0x10u), &ignored_3, &ecx, &ebx, &ebp, &screen, &edi);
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
				GameObjectGetAttachedObject(edi_2, &eax, &ecx);
				saved_eax_2 = eax;
				WaterNodeGetKind(edi_2, &eax, &ecx);
				if (eax == 2u)
					LensFlareDraw(edi_2, saved_eax_2, MEM32(screen + 0x10u), &ignored_3, &ecx, &ebx_2, &ebp_2, &screen);
			}
			ebp_2++;
		} while ((int32_t)ebp_2 < (int32_t)saved_eax);
	}
	GameObjectSendMessage(0x32CAu, 0u, GameRootScreen, 0u, 0u, 0u, &ignored_3, &ecx, &ignored_2, &screen);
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
uint32_t GameRun(uint32_t ebx, uint32_t ebp, uint32_t screen)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	esi = screen;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &ignored, &ignored_2, &ignored_3);
	edi = 0u;
	GameRunResult = 0u;
	GameRootScreen = esi;
	OpeningCameraNode = 0u;
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		GameStart(&ebx, &ebp, &edi);
	GameLoopExit = edi;
	GameLoopRun(GameFrameUpdate_VA, SoundShutdown_VA, GameFrameProcess_VA, &ignored, &edx, &ebx, &ebp, &esi, &edi);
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
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, player_view = 0, sniper_screen = 0;

	player_view = view;
	if (player_view == 0u)
		return esi;
	if ((uint32_t)PlayerView_mode(player_view) != 3u)
	{
		HudPlainGunAmmoGauge = 1u;
		return esi;
	}
	HudPlainGunAmmoGauge = 0u;
	sniper_screen = PlayerView_sniper_screen(player_view);
	if (sniper_screen == 0u)
		return esi;
	GameObjectSendMessage(0x32CAu, 0u, sniper_screen, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	return esi;
}

/* Renders the game frame by clearing the viewport with ScreenClearViewport, rebuilding the object list
   with CameraSortDrawLists, sending messages 0x32C8-0x32CB via GameObjectSendMessage, updating the
   screen with ScreenUpdate, and showing it with ScreenShow, then returns 1. */
uint32_t GameFrameRender(uint32_t ebx, uint32_t screen)
{
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, screen_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0;

	ebp = screen;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		screen_2 = eax;
	}
	else
		screen_2 = GameObjectLastObject;
	edi = 0u;
	if (screen_2 == 0u)
		return ebx;
	if ((uint32_t)CameraNodeActive == 0u)
	{
		eax = Players(0);
		if (eax != 0u)
		{
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &player, &ignored, &ignored_2);
			else
				player = GameObjectLastObject;
			edi = PlayerView_camera(Player_view_VA(player));
			stack = ebx;
			CameraCopy(Screen_camera(screen_2), edi);
			ebx_2 = edi + 0xCu;
			CameraBuildViewProjectionMatrices(Screen_camera(screen_2), ebx_2, edi);
			vcSoundSetListener(ebx_2, edi, 0u, &ignored_3, &ignored_2);
			eax = Players(0);
			ebx = stack;
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			edi = eax + 0x50u;
		}
	}
	else
	{
		CameraBuildViewProjectionMatrices(Screen_camera(screen_2), CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA);
		vcSoundSetListener(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), CameraNodeTransform_VA, 0u, &ignored_3, &ignored_2);
	}
	ObjectListsReset(Screen_camera(screen_2));
	SceneBoundsTreeQueueDraws(Screen_camera(screen_2));
	CameraSortDrawLists(Screen_camera(screen_2));
	ScreenClearViewport(Screen_camera(screen_2), 1u, 0xFF000000u, 1u, 0x3F800000u, &ignored_3, &ignored_2);
	ScreenFrameUpdate(Screen_camera(screen_2));
	GameObjectSendMessage(0x32C8u, 0u, ebp, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
	SkyNodesRender(MEM32(screen_2 + 0x10u));
	LevelTerrainDraw(MEM32(screen_2 + 0x10u), 0u, 0u, &ignored_3, &screen_2, &edi);
	CameraDrawQueued(MEM32(screen_2 + 0x10u), &ignored_3, &ecx);
	WaterNodesUpdateWithThunder(ecx, MEM32(screen_2 + 0x10u));
	GameObjectSendMessage(0x32C9u, 0u, ebp, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
	ScreenUpdate(MEM32(screen_2 + 0x10u), &ignored_3, &ignored);
	LightingRenderStatesReset(MEM32(screen_2 + 0x10u), &ignored_3, &ignored, &ebx, &ebp, &screen_2, &edi);
	eax = GameAfterRenderCallback;
	if (eax != 0u)
	{
		ecx = GameAfterRenderCallbackArg;
		if (ecx != 0u)
			x86_icall(eax, 0x000241E2u, 0x000241E4u, 1, ecx);
	}
	if (edi != 0u)
		screen_2 = GameFrameUpdateStateFlagAndNotify(screen_2, edi);
	eax = MEM32(screen_2 + 0x20u);
	if (eax != 0u)
		GameObjectSendMessage(0x32CAu, 0u, eax, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
	eax = ConfirmDialogHandleMode1;
	stack = 0u;
	stack_14 = 0u;
	if (eax == 0u)
	{
		eax = ConfirmDialogHandleMode2;
		if (eax == 0u)
		{
			GameObjectSendMessage(0x32CAu, 0u, ebp, stack_14, stack, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
			stack_24 = 0u;
			stack_28 = 0u;
			stack_2C = ebp;
		}
		else
		{
			GameObjectSendMessage(0x32CAu, 0u, eax, stack_14, stack, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
			stack_24 = 0u;
			stack_28 = 0u;
			stack_2C = ConfirmDialogHandleMode2;
		}
	}
	else
	{
		GameObjectSendMessage(0x32CAu, 0u, eax, stack_14, stack, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
		stack_24 = 0u;
		stack_28 = 0u;
		stack_2C = ConfirmDialogHandleMode1;
	}
	GameObjectSendMessage(0x32CBu, 0u, stack_2C, stack_28, stack_24, 0u, &ignored_3, &ignored, &ignored_2, &screen_2);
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
	uint32_t confirm_dialog_screen = 0, ebp = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0, t2 = 0;

	edi = modal_screen;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, p_eax, &ignored, &ignored_2);
		confirm_dialog_screen = *p_eax;
	}
	else
		confirm_dialog_screen = GameObjectLastObject;
	ebp = 0u;
	if ((uint32_t)ConfirmDialogScreen_result(confirm_dialog_screen) == 0u)
	{
		ebx = 0x21u;
		do
		{
			vcPadUpdate();
			PadOpenStateChangeNotify(&ignored_3, &ignored_2, &confirm_dialog_screen, &edi);
			ebx = GameFrameRender(ebx, edi);
			MEM32(confirm_dialog_screen + 0x15Cu) = MEM32(confirm_dialog_screen + 0x15Cu) + ebx;
		} while (MEM32(confirm_dialog_screen + 0x164u) == ebp);
	}
	ebx = MEM32(confirm_dialog_screen + 0x164u);
	ScreenClose(edi, &ignored, p_edx);
	t1 = MEM32(confirm_dialog_screen + 0x168u);
	*p_eax = t1 - 1u;
	MEM32(confirm_dialog_screen + 0x168u) = ebp;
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
	uint32_t ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_max_players = 0;

	g_esp = g_esp - 0x24u;
	saved_max_players = max_players;
	ebx = pad_port;
	esi = pause_flag;
	GamePaused = esi;
	GamePausedPort = 4u;
	if (ebx <= 4u)
		GamePausedPort = ebx;
	GameObjectPauseFamily(1u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(2u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(3u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(4u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(5u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(6u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(7u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(8u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(9u, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(0xAu, esi, &ignored, &ignored_2);
	GameObjectPauseFamily(0xBu, esi, &ignored, p_edx);
	if ((uint32_t)GamePaused == 0u)
	{
		if ((uint32_t)GameLoopExit == 0u)
		{
			SoundSystemRestartBuffers(0u, &ignored, p_edx);
			LevelMusicResume();
		}
	}
	else
	{
		SoundStopAllVoices(&ignored, p_edx);
		LevelMusicPause(*p_edx);
	}
	GameLoopSetMaxTicksPerFrame(esi);
	vcPadIsOpen(ebx, p_eax, p_edx);
	if (*p_eax == 0u || esi == 0u)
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
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x18u) = ebx;
	vcRectCopy(g_esp, vcScreenRect_VA);
	GameObjectCreate(0xDu, esi, g_esp, 0x24u, p_eax, &ignored_3, p_edx);
	GamePauseScreen = *p_eax;
	g_esp = g_esp + 0x24u;
}

/* Returns the pause flag at 0x1E628C. */
uint32_t GameIsPaused(void)
{
	return GamePaused;
}

/* Formats a string into the global buffer 0x1E6298 with crt_sprintf, choosing one of six format strings
   by MEM32(0x1E62D8), and returns that buffer; called from StringTableInit. */
uint32_t StringTableFormatEntry(uint32_t edx)
{
	uint32_t eax = 0, ecx = 0, edx_2 = 0;

	eax = StringTableLanguage - 1u;
	if (eax > 5u)
	{
		ecx = MEM32(StringTableBaseName_VA + 0x4u);
		edx_2 = MEM32(StringTableBaseName_VA + 0x8u);
		MEM32(StringTableEntryName_VA) = MEM32(StringTableBaseName_VA);
		MEM32(StringTableEntryName_VA + 0x4u) = ecx;
		MEM32(StringTableEntryName_VA + 0x8u) = edx_2;
		return StringTableEntryName_VA;
	}
	switch (eax)
	{
	case 0:
		g_edx = edx;
		x86_call(crt_sprintf, 0x0002474Au, 3, StringTableEntryName_VA, StringTableNameDeuFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 1:
		g_edx = edx;
		x86_call(crt_sprintf, 0x00024767u, 3, StringTableEntryName_VA, StringTableNameItlFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 2:
		g_edx = edx;
		x86_call(crt_sprintf, 0x00024784u, 3, StringTableEntryName_VA, StringTableNameEspFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 3:
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247A1u, 3, StringTableEntryName_VA, StringTableNameFrnFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 4:
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247BEu, 3, StringTableEntryName_VA, StringTableNameJpnFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	case 5:
		g_edx = edx;
		x86_call(crt_sprintf, 0x000247DBu, 3, StringTableEntryName_VA, StringTableNameDchFormat_VA, StringTableBaseName_VA);
		return StringTableEntryName_VA;
	}
	unreachable();
}

/* Once: gets the vcStringManager object "stringtable" (vcObjectGet, class 0x12) into StringTable, or
   makes one of that name, and hands it to StringTableSet. Hands back 0 if it has none. */
uint32_t StringTableInit(uint32_t edx)
{
	uint32_t eax = 0, edx_2 = 0;

	if (StringTable != 0u)
		return 1u;
	eax = StringTableFormatEntry(edx);
	eax = x86_call(vcObjectGet_entry, 0x0002484Bu, 3, 0x12u, eax, StringTableBaseName_VA);
	StringTable = eax;
	if (eax == 0u)
	{
		eax = vcObjectCreate(0x12u);
		edx_2 = g_edx;
		StringTable = eax;
		eax = StringTableFormatEntry(edx_2);
		vcObjectSetName(StringTable, eax);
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
	uint32_t saved_eax = 0;

	eax = StringTable;
	saved_eax = eax;
	g_eax = eax;
	eax = vcObjectRelease(saved_eax);
	return eax;
}

/* The game's string table, StringTable: what vcStringManagerGetText is handed with a text's number. */
uint32_t StringTableGet(void)
{
	return StringTable;
}

/* For each of the four ports compares vcPadIsOpen with the state stored in the pad table and, when it
   differs, calls GameObjectSendMessage with id 0xF00A, vcGameTime and the new state, storing the new
   state in the table. */
void PadOpenStateChangeNotify(uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t zero = 0;
	uint32_t eax = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0;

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
		vcPadIsOpen(MEM32(g_esp), &eax, &edx);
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
			GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &eax, &ignored, &edx, &esi_2);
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
	uint32_t eax = 0, esi = 0, ignored = 0;

	esi = 0u;
	do
	{
		vcPadIsOpen(esi, &eax, &ignored);
		PadOpenStates(esi) = eax;
		esi++;
	} while ((int32_t)esi < 4);
	x86_rep_stos32(ControllerItemsDisabled_VA, 0u, 0xCu);
	return 0u;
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
	return GameplayLevelOn;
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
	uint32_t ignored = 0, ignored_2 = 0;

	CampaignProgressReset();
	LevelProgressReset();
	StatsResetAllSlots();
	StatsSlotValuesRestoreOrAllocate(1u, &ignored, &ignored_2);
	LevelSetCurrent(0u);
	SavedGameSetName(JACKText_VA);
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
	x86_call(crt_time, 0x00112AE0u, 1, 0u);
	eax = g_eax;
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_srand, 0x00112AE6u, 1, eax);
}

/* Shuts the input and display systems down by calling vcPadShutdown, DirectSoundReleaseBuffers and
   vcScreenShutdown. */
void GameShutdownPlatform(uint32_t edx)
{
	edx = vcPadShutdown(edx);
	edx = DirectSoundReleaseBuffers(edx);
	vcScreenShutdown();
}

/* reads xapi_QueryPerformanceCounter and returns the counter scaled by the constant at 0x23D2C8 as
   seconds. */
void PerformanceCounterGetSeconds(uint32_t *p_eax, uint32_t *p_edx, double *p_f0)
{
	g_esp = g_esp - 8u;
	x86_call(xapi_QueryPerformanceCounter, 0x00112B0Du, 1, g_esp);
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
	uint32_t edx = 0;
	uint32_t saved_arg0 = 0;

	saved_arg0 = arg0;
	GameInitializePlatform();
	vcScreenRectReset();
	vcObjectSystemInit(saved_arg0);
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
	edx = vcPhysiqueManager_Register();
	edx = StorageDevicesInit(edx);
	vcSFXBank_Register();
	vcPadRumbleInit();
	return 1u;
}

/* Shuts the game subsystems down in order with vcObjectReleaseQueued, SoundSystemShutdown,
   LightQuadtreeDestroy, StorageDevicesFree, vcPadRumbleStopAll, vcSceneShutdown, vcObjectSystemShutdown
   and GameShutdownPlatform, returning 1. */
uint32_t GameShutdownSubsystems(uint32_t edx)
{
	uint32_t ignored = 0;

	vcObjectReleaseQueued();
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
	vcSceneShutdown();
	vcObjectSystemShutdown();
	DoNothing();
	GameShutdownPlatform(edx);
	return 1u;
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
