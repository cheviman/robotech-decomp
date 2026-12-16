/**
 *    Name:        engine/pad.c
 *    Description: the engine's pads: each port's pad read once a frame, and what was pressed and released in it
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Puts an effect in a port's rumble slot, from the step given at the intensity given, with that step's
   frames to count down. */
void PadRumbleSlotStart(uint32_t ecx, uint32_t effect, uint32_t esi, uint32_t intensity)
{
	uint32_t eax = 0;

	ecx = PadRumbleSlots(ecx);
	MEM32(ecx) = effect;
	eax = MEM32(((effect << 5) + esi) * 3u * 4u + RumbleStep_frames_VA(PadRumbleEffects_VA));
	MEM32(ecx + 4u) = intensity;
	MEM32(ecx + 0x10u) = ((effect * 3u) << 7) + PadRumbleEffects_VA;
	MEM32(ecx + 0x14u) = esi;
	if ((int32_t)eax >= 0)
		eax++;
	MEM32(ecx + 8u) = eax;
}

/* Sends a step of a rumble effect to a port's motors: each motor's speed in the RumbleStep (a random one
   when negative) times the intensity, never under the motor's least; while the last send is still
   pending it only marks it to be sent again. */
void PadSetVibration(uint32_t pad, uint32_t effect_index, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = *p_eax;
	uint32_t ecx = *p_ecx;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, pad_handle = 0, pad_handle_2 = 0, pad_rumble_slot = 0, random_number = 0, rumble_step = 0;

	if ((int32_t)ecx >= 0xFF)
		ecx = 0xFFu;
	overflow = 0u;
	zero = ecx == 0u;
	negative = ecx >> 31;
	rumble_step = ((eax << 5) + effect_index) * 3u * 4u + PadRumbleEffects_VA;
	pad_rumble_slot = PadRumbleSlots(pad);
	MEM32(pad_rumble_slot + 4u) = (((negative ^ overflow) | zero) - 1u) & ecx;
	eax_2 = MEM32(rumble_step + 4u);
	if ((int32_t)eax_2 < 0)
	{
		eax_2 = 0u - eax_2;
		edi = eax_2 & 0xFFu;
		ebx = (uint8_t)(eax_2 >> 8);
		random_number = vcRandomCosmetic();
		ecx_2 = MEM16(pad_rumble_slot + 4u);
		ebx = ecx_2 * (x86_urem64(0u, random_number, ebx - edi) + edi);
	}
	else
	{
		ecx_2 = (ecx & ~0xFFFFu) | MEM16(pad_rumble_slot + 4u);
		ebx = (uint16_t)((uint64_t)(int64_t)(int16_t)eax_2 * (uint64_t)(int64_t)(int16_t)ecx_2);
	}
	if ((uint16_t)ebx != 0u && (uint16_t)ebx < 0x4268u)
		ebx = 0x4268u;
	eax_2 = MEM32(rumble_step);
	if ((int32_t)eax_2 < 0)
	{
		eax_2 = 0u - eax_2;
		edi = eax_2 & 0xFFu;
		ebp = (uint8_t)(eax_2 >> 8);
		random_number = vcRandomCosmetic();
		ecx_2 = g_ecx;
		edi = (uint16_t)((uint64_t)(int64_t)(int16_t)MEM16(pad_rumble_slot + 4u) * (uint64_t)(int64_t)(int16_t)(x86_urem64(0u, random_number, ebp - edi) + edi));
	}
	else
		edi = (uint16_t)((uint64_t)(int64_t)(int16_t)eax_2 * (uint64_t)(int64_t)(int16_t)ecx_2);
	if (edi != 0u && edi < 0x34BCu)
		edi = 0x34BCu;
	eax_2 = MEM32(pad_rumble_slot + 0x18u);
	if (eax_2 != 0u)
	{
		pad_handle_2 = vcPadGetHandle(pad);
		ecx_2 = pad_rumble_slot + 0x20u;
		pad_handle = pad_handle_2;
		MEM16(ecx_2 + 0x42u) = ebx;
		MEM16(ecx_2 + 0x44u) = edi;
		edx = MEM32(ecx_2);
		zero = edx - 0x3E5u == 0u;
		eax_2 = zero;
		MEM32(pad_rumble_slot + 0x1Cu) = eax_2;
		if (pad_handle != 0u && edx != 0x3E5u)
		{
			x86_call(xapi_XInputSetState, 0x0010F84Du, 2, pad_handle, ecx_2);
			eax_2 = g_eax;
			ecx_2 = g_ecx;
		}
	}
	*p_eax = eax_2;
	*p_ecx = ecx_2;
}

/* Clears the four ports' rumble slots and turns vibration on. */
void vcPadRumbleInit(void)
{
	x86_rep_stos32(PadRumbleSlots_VA, 0u, 0x80u);
	PadVibrationEnabled = 1u;
}

/* Asks XInput what a port's pad has and sets can_rumble when it has both motors. */
void PadQueryCapabilities(uint32_t pad_port)
{
	uint32_t esi = 0, pad_handle = 0;

	esi = pad_port;
	pad_handle = vcPadGetHandle(esi);
	if (pad_handle == 0u)
		return;
	esi = esi << 7;
	x86_call(xapi_XInputGetCapabilities, 0x0010F8A2u, 2, pad_handle, esi + PadRumbleSlot_capabilities_subtype_VA(PadRumbleSlots_VA));
	if (MEM16(esi + PadRumbleSlot_capabilities_left_motor_VA(PadRumbleSlots_VA)) > 0u && MEM16(esi + PadRumbleSlot_capabilities_right_motor_VA(PadRumbleSlots_VA)) > 0u)
	{
		MEM32(esi + PadRumbleSlot_can_rumble_VA(PadRumbleSlots_VA)) = 1u;
		return;
	}
	MEM32(esi + PadRumbleSlot_can_rumble_VA(PadRumbleSlots_VA)) = 0u;
}

/* Whether vibration is on and the port is playing an effect. */
uint32_t vcPadRumbleIsOn(uint32_t port)
{
	uint32_t zero = 0;

	if ((uint32_t)PadVibrationEnabled != 0u)
	{
		zero = PadRumbleSlot_effect(PadRumbleSlots(port)) == 0u;
		return zero == 0u;
	}
	return 0u;
}

/* With vibration on and an effect playing on the port, sends its step again at the intensity given. */
void vcPadRumbleSetIntensity(uint32_t port, uint32_t intensity, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, edx = 0, pad = 0;
	uint32_t intensity_2 = 0;

	intensity_2 = intensity;
	eax = PadVibrationEnabled;
	if (eax != 0u)
	{
		ecx = port;
		eax = ecx << 7;
		edx = MEM32(eax + PadRumbleSlots_VA);
		eax += 0x23A278u;
		if (edx != 0u)
		{
			edx = MEM32(eax + 0x14u);
			eax = MEM32(eax);
			pad = ecx;
			ecx = intensity_2;
			PadSetVibration(pad, edx, &eax, &ecx);
		}
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Clears the port's rumble slot and sends both motors 0 (XInputSetState); a send still pending leaves it
   to vcPadRumbleUpdate (PadRumbleStopPending). */
void vcPadRumbleStop(uint32_t pad, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t edi = 0, pad_2 = 0, pad_rumble_slot = 0;

	pad_2 = pad;
	pad_rumble_slot = PadRumbleSlots(pad_2);
	*p_eax = MEM32(pad_rumble_slot + 0x18u);
	edi = 0u;
	MEM32(pad_rumble_slot) = 0u;
	MEM32(pad_rumble_slot + 4u) = 0u;
	MEM32(pad_rumble_slot + 8u) = 0xFFFFFFFFu;
	MEM32(pad_rumble_slot + 0x14u) = 0u;
	MEM32(pad_rumble_slot + 0x10u) = 0u;
	MEM32(pad_rumble_slot + 0xCu) = 0u;
	MEM32(pad_rumble_slot + 0x1Cu) = 0u;
	if (*p_eax == 0u)
	{
		return;
	}
	*p_eax = vcPadGetHandle(pad_2);
	if (*p_eax == edi)
	{
		return;
	}
	*p_edx = MEM32(pad_rumble_slot + 0x20u);
	*p_ecx = pad_rumble_slot + 0x20u;
	if (*p_edx == 0x3E5u)
	{
		PadRumbleStopPending(pad_2) = 1u;
		return;
	}
	MEM16(pad_rumble_slot + 0x62u) = edi;
	MEM16(pad_rumble_slot + 0x64u) = edi;
	x86_call(xapi_XInputSetState, 0x0010F99Du, 2, *p_eax, *p_ecx);
	*p_eax = g_eax;
	*p_ecx = g_ecx;
	*p_edx = g_edx;
	PadRumbleStopPending(pad_2) = edi;
}

/* Stops the rumble of the four ports. */
void vcPadRumbleStopAll(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t i = 0, ignored = 0;

	i = 0u;
	do
	{
		vcPadRumbleStop(i, p_eax, &ignored, p_edx);
		i++;
	} while ((int32_t)i < 4);
}

/* Whether pad vibration is on (PadVibrationEnabled). */
uint32_t vcPadGetVibrationEnabled(void)
{
	return PadVibrationEnabled;
}

/* Turns pad vibration on or off (PadVibrationEnabled); turning it off stops the rumble of the four
   ports. */
void vcPadSetVibrationEnabled(uint32_t enabled, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t i = 0;

	*p_eax = enabled;
	PadVibrationEnabled = *p_eax;
	if (*p_eax != 0u)
	{
		return;
	}
	i = 0u;
	do
	{
		vcPadRumbleStop(i, p_eax, p_ecx, p_edx);
		i++;
	} while ((int32_t)i < 4);
}

/* The effect playing on a port; 0 for none or with vibration off. */
uint32_t vcPadRumbleGetEffect(uint32_t port)
{
	if ((uint32_t)PadVibrationEnabled != 0u)
		return PadRumbleSlot_effect(PadRumbleSlots(port));
	return 0u;
}

/* Whether the vibration effect a pad is playing (vcPadRumbleGetEffect) is one of the movement's: 1 for
   the effects 1, 5, 10 and 11, else 0. The entity movement update (EntityUpdateWalkerMotions) asks it
   after each footfall and landing and calls vcPadRumbleStop when it is one of the four. */
uint32_t PadRumbleEffectIsMovement(uint32_t effect)
{
	uint32_t eax = 0;
	uint32_t jump_target = 0;

	eax = effect - 1u;
	if (eax <= 0xAu)
	{
		jump_target = MEM32(MEM8(eax + 0x10FA6Cu) * 4u + 0x10FA64u);
		switch (jump_target)
		{
		case 0x10FA58u:
			return 1u;
		case 0x10FA5Eu:
			break;
		}
	}
	return 0u;
}

/* The case of PadRumbleEffectIsMovement's switch for the effects 1, 5, 10 and 11: hands back 1. */
uint32_t PadRumbleEffectIsMovementYes(void)
{
	return 1u;
}

/* The case of PadRumbleEffectIsMovement's switch for every other effect: hands back 0. */
uint32_t PadRumbleEffectIsMovementNo(void)
{
	return 0u;
}

/* From vcPadUpdate, for the four ports: stops again the ones left pending (PadRumbleStopPending), counts
   the effect's step down, goes to the next, back or to the end as RumbleStep.frames says, and sends what
   changed to the motors. */
uint32_t vcPadRumbleUpdate(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad_handle = 0, pad_rumble_slot_step_ptr = 0, pad_rumble_stop_pending_index = 0;
	uint32_t stack = 0, stack_8 = 0;

	ebx = 0u;
	pad_rumble_stop_pending_index = 0u;
	stack_8 = 0u;
	pad_rumble_slot_step_ptr = PadRumbleSlot_step_VA(PadRumbleSlots_VA);
	do
	{
		if (MEM32(pad_rumble_slot_step_ptr - 0x14u) != ebx)
		{
			ebp = MEM32(pad_rumble_slot_step_ptr - 4u) + MEM32(pad_rumble_slot_step_ptr) * 3u * 4u;
			stack = 1u;
			do
			{
				eax = MEM32(pad_rumble_slot_step_ptr - 0xCu);
				edi = 0xFFFFFFFFu;
				if (eax == 0xFFFFFFFDu)
				{
					eax = MEM32(pad_rumble_slot_step_ptr - 8u);
					if ((int32_t)eax <= (int32_t)ebx)
					{
						MEM32(pad_rumble_slot_step_ptr - 8u) = MEM32(ebp + 4u);
						edi = MEM32(ebp);
					}
					else
					{
						eax--;
						MEM32(pad_rumble_slot_step_ptr - 8u) = eax;
						if (eax != ebx)
							edi = MEM32(ebp);
						else
							edi = MEM32(pad_rumble_slot_step_ptr) + 1u;
					}
				}
				else if (eax == 0xFFFFFFFEu)
				{
					vcPadRumbleStop(stack_8, &ignored, &ignored_2, &ignored_3);
					stack = ebx;
				}
				else if (eax == 0xFFFFFFFFu)
					stack = ebx;
				else
				{
					eax--;
					MEM32(pad_rumble_slot_step_ptr - 0xCu) = eax;
					if (eax != ebx)
						stack = ebx;
					else
						edi = MEM32(pad_rumble_slot_step_ptr) + 1u;
				}
				if (MEM32(pad_rumble_slot_step_ptr + 8u) != ebx)
				{
					ebx = pad_rumble_slot_step_ptr + 0xCu;
					if (MEM32(pad_rumble_slot_step_ptr + 0xCu) != 0x3E5u)
					{
						pad_handle = vcPadGetHandle(stack_8);
						x86_call(xapi_XInputSetState, 0x0010FB3Fu, 2, pad_handle, ebx);
						MEM32(pad_rumble_slot_step_ptr + 8u) = 0u;
					}
					ebx = 0u;
				}
				if (edi != 0xFFFFFFFFu)
				{
					ecx = MEM32(pad_rumble_slot_step_ptr - 0x14u);
					ebp = MEM32(pad_rumble_slot_step_ptr - 4u) + edi * 3u * 4u;
					edx = MEM32(pad_rumble_slot_step_ptr - 0x10u);
					MEM32(pad_rumble_slot_step_ptr - 0x14u) = ecx;
					eax = MEM32(((ecx << 5) + edi) * 3u * 4u + RumbleStep_frames_VA(PadRumbleEffects_VA));
					MEM32(pad_rumble_slot_step_ptr - 0x10u) = edx;
					MEM32(pad_rumble_slot_step_ptr - 4u) = ((ecx * 3u) << 7) + PadRumbleEffects_VA;
					MEM32(pad_rumble_slot_step_ptr) = edi;
					if ((int32_t)ebx <= (int32_t)eax)
						eax++;
					MEM32(pad_rumble_slot_step_ptr - 0xCu) = eax;
					if ((int32_t)ebx <= (int32_t)MEM32(ebp + 8u))
					{
						ecx = MEM32(pad_rumble_slot_step_ptr - 0x10u);
						eax = MEM32(pad_rumble_slot_step_ptr - 0x14u);
						PadSetVibration(stack_8, edi, &eax, &ecx);
						break;
					}
				}
			} while (stack != ebx);
		}
		else if (PadRumbleStopPending(pad_rumble_stop_pending_index) != ebx)
			vcPadRumbleStop(pad_rumble_stop_pending_index, &ignored, &ignored_2, &ignored_3);
		pad_rumble_slot_step_ptr += 0x80u;
		pad_rumble_stop_pending_index = stack_8 + 1u;
		stack_8 = pad_rumble_stop_pending_index;
	} while ((int32_t)pad_rumble_slot_step_ptr < 0x23A48C);
	return pad_rumble_stop_pending_index;
}

/* With vibration on, plays rumble effect arg1 at intensity arg2 on a port: the effect already playing
   only takes the intensity; another one is stopped first; effect 0 only stops. */
void vcPadRumbleStart(uint32_t port, uint32_t effect, uint32_t intensity, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t effect_2 = 0, ignored = 0, intensity_2 = 0, pad_rumble_slot = 0, port_3 = 0;

	*p_eax = PadVibrationEnabled;
	if (*p_eax == 0u)
	{
		return;
	}
	effect_2 = effect;
	port_3 = port;
	pad_rumble_slot = PadRumbleSlots(port_3);
	*p_eax = MEM32(pad_rumble_slot);
	if (*p_eax != 0u && *p_eax != effect_2)
		vcPadRumbleStop(port_3, p_eax, p_ecx, &ignored);
	if (effect_2 == 0u)
	{
		return;
	}
	if (MEM32(pad_rumble_slot) == effect_2)
	{
		vcPadRumbleSetIntensity(port_3, intensity, p_eax, p_ecx);
		return;
	}
	intensity_2 = intensity;
	PadRumbleSlotStart(port_3, effect_2, 0u, intensity_2);
	*p_ecx = intensity_2;
	*p_eax = effect_2;
	PadSetVibration(port_3, 0u, p_eax, p_ecx);
}

/* Starts the pads: their platform's part, then the eight pads' records and vcPadSeen cleared. */
void vcPadInit(void)
{
	vcPadInitPlatform();
	x86_rep_stos32(vcPads_VA, 0u, 0x420u);
	x86_rep_stos32(vcPadSeen_VA, 0u, 8u);
}

/* Closes every port's pad (vcPadCloseAll). */
uint32_t vcPadShutdown(uint32_t edx)
{
	uint32_t ignored = 0;

	vcPadCloseAll(&ignored, &edx);
	return edx;
}

/* Clears a pad's record, and centres the sticks in its last two reads. */
void vcPadReset(uint32_t port)
{
	uint32_t ebx = 0, edx = 0, esi = 0;

	edx = port * 0x210u;
	esi = edx + vcPad_read_before_VA(vcPads_VA);
	ebx = edx + vcPad_read_VA(vcPads_VA);
	x86_rep_stos32(esi, 0u, 6u);
	x86_rep_stos32(ebx, 0u, 6u);
	x86_rep_stos32(edx + vcPads_VA, 0u, 0x84u);
	MEM8(esi) = 0x80u;
	MEM8(esi + 2u) = 0x80u;
	MEM8(esi + 1u) = 0x80u;
	MEM8(esi + 3u) = 0x80u;
	MEM8(ebx) = 0x80u;
	MEM8(ebx + 2u) = 0x80u;
	MEM8(ebx + 1u) = 0x80u;
	MEM8(ebx + 3u) = 0x80u;
}

/* Clears a port's pad's pressed and pressed-twice flags, so that nothing after it in the frame takes
   this frame's presses again; the four ports' with a port under 0. */
void vcPadClearPresses(uint32_t port, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_edi)
{
	uint32_t edx = *p_edx;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ecx = 0, edx_2 = 0, esi = 0, vc_pad_index = 0;
	uint32_t t1 = 0, t2 = 0;

	vc_pad_index = port;
	esi = 0u;
	if ((int32_t)vc_pad_index >= 0)
	{
		ecx = 0x18u;
		vc_pad_index = vcPad_twice_left_x_VA(vcPads(vc_pad_index));
		do
		{
			MEM32(vc_pad_index - 0xC0u) = esi;
			MEM32(vc_pad_index) = esi;
			t1 = ecx;
			ecx = t1 - 1u;
			vc_pad_index += 4u;
		} while (t1 != 1u);
		*p_eax = vc_pad_index;
		return;
	}
	edx_2 = vcPad_twice_left_x_VA(vcPads_VA);
	do
	{
		eax = edx_2;
		ecx = 0x18u;
		do
		{
			MEM32(eax - 0xC0u) = esi;
			MEM32(eax) = esi;
			t2 = ecx;
			ecx = t2 - 1u;
			eax += 4u;
		} while (t2 != 1u);
		edx_2 += 0x210u;
	} while ((int32_t)edx_2 < 0x2BEAA0);
	*p_eax = eax;
	*p_edx = edx_2;
}

/* Once a frame, after vcPadUpdateDevices, for each of the eight pads: the last read becomes the read
   before, a port's pad is read (vcPadRead), and each control gets from the two reads its value, whether
   it was pressed or released in this frame, and whether it was pressed twice within
   vcPadDoublePressTime. A pad's first read is copied to the read before too (vcPadSeen), so what is held
   then is no press. What fills the four pads after the ports' is not read yet. */
uint32_t vcPadUpdate(void)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, has_input = 0, vc_pad_playback_is_open = 0, vc_pad_read_ptr = 0, vc_pad_seen_index = 0;
	uint32_t stack = 0, stack_C = 0, stack_10 = 0, stack_14 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0;

	stack = vcGameTime;
	vcPadUpdateDevices();
	vc_pad_seen_index = 0u;
	stack_14 = 0u;
	vc_pad_read_ptr = vcPad_read_VA(vcPads_VA);
	stack_C = 0u;
	for (;;)
	{
		ebp = vc_pad_read_ptr - 0x18u;
		x86_rep_movs32(ebp, vc_pad_read_ptr, 6u);
		x86_rep_stos32(vc_pad_read_ptr, 0u, 6u);
		esi = 0x840u;
		MEM8(vc_pad_read_ptr) = 0x80u;
		MEM8(ebp + 0x1Au) = 0x80u;
		MEM8(ebp + 0x19u) = 0x80u;
		MEM8(ebp + 0x1Bu) = 0x80u;
		if (stack_C < 0x840u)
		{
			vcPadRead(vc_pad_seen_index, vc_pad_read_ptr);
			vc_pad_seen_index = stack_14;
		}
		if ((uint32_t)vcPadPlaybackIsOpen == 0u || (uint32_t)vcPadPlaybackActive == 0u)
		{
			if ((uint32_t)vcPadRecordIsOpen != 0u && (uint32_t)vcPadRecordActive != 0u && vc_pad_seen_index < (uint32_t)vcPadRecordingPadCount)
			{
				vcRandomAdvance();
				vc_pad_seen_index = stack_14;
			}
		}
		else
		{
			if ((uint32_t)vcPadPlaybackStopOnInput != 0u)
			{
				has_input = vcPadReadHasInput(vc_pad_read_ptr);
				vc_pad_seen_index = stack_14;
				if (has_input != 0u)
					vcPadPlaybackInputTime = vcGameTime;
			}
			if (esi <= stack_C && vc_pad_seen_index - 4u < (uint32_t)vcPadRecordingPadCount)
			{
				vc_pad_playback_is_open = vcPadPlaybackReadFrame(vc_pad_read_ptr);
				vc_pad_seen_index = stack_14;
				vcPadPlaybackIsOpen = vc_pad_playback_is_open;
			}
			if ((uint32_t)vcPadPlaybackIsOpen == 0u)
			{
				vcPadPlaybackInputTime = vcGameTime;
				vcPadPlaybackActive = 0u;
			}
		}
		if (vcPadSeen(vc_pad_seen_index) == 0u)
		{
			x86_rep_movs32(ebp, vc_pad_read_ptr, 6u);
			vcPadSeen(vc_pad_seen_index) = 1u;
		}
		esi = vcPadStickDeadZone;
		ecx = ebp - 0x180u;
		stack_10 = ebp - vc_pad_read_ptr;
		edx = vc_pad_read_ptr;
		ebp = 6u;
		do
		{
			eax = MEM8(edx);
			if ((int32_t)eax < (int32_t)(esi + 0x80u) && (int32_t)(0x80u - esi) < (int32_t)eax)
				MEM8(edx) = 0x80u;
			f0 = x87_round((double)(int32_t)(MEM8(edx) - 0x80u) * 0.007874016f);
			MEMF(ecx - 0x60u) = (float)f0;
			if (f0 < -1.0)
				MEM32(ecx - 0x60u) = 0xBF800000u;
			if (MEM8(stack_10 + edx) != 0x80u || MEM8(edx) == 0x80u)
			{
				MEM32(ecx) = 0u;
				edi = 1u;
				MEM32(ecx + 0xC0u) = 0u;
			}
			else
			{
				eax = stack;
				edi = eax - MEM32(ecx + 0x120u);
				MEM32(ecx) = 1u;
				t1 = edi;
				edi = 1u;
				if (vcPadDoublePressTime <= t1)
				{
					MEM32(ecx + 0x120u) = eax;
					MEM32(ecx + 0xC0u) = 0u;
				}
				else
					MEM32(ecx + 0xC0u) = edi;
			}
			if (MEM8(stack_10 + edx) == 0x80u || MEM8(edx) != 0x80u)
				MEM32(ecx + 0x60u) = 0u;
			else
				MEM32(ecx + 0x60u) = edi;
			t2 = ebp;
			ebp = t2 - 1u;
			ecx += 4u;
			edx++;
		} while (t2 != 1u);
		ecx = vc_pad_read_ptr + 6u;
		eax = vc_pad_read_ptr - 0x180u;
		esi = 0x12u;
		do
		{
			if ((int32_t)MEM8(ecx) < vcPadButtonDeadZone)
				MEM8(ecx) = 0u;
			MEMF(eax - 0x60u) = (float)x87_round((double)(int32_t)MEM8(ecx) * 0.003921569f);
			if (MEM8(ecx + stack_10) != 0u || MEM8(ecx) == 0u)
			{
				MEM32(eax) = 0u;
				MEM32(eax + 0xC0u) = 0u;
			}
			else
			{
				edx = stack;
				ebp = edx - MEM32(eax + 0x120u);
				MEM32(eax) = edi;
				if (vcPadDoublePressTime <= ebp)
				{
					MEM32(eax + 0x120u) = edx;
					MEM32(eax + 0xC0u) = 0u;
				}
				else
					MEM32(eax + 0xC0u) = edi;
			}
			if (MEM8(ecx + stack_10) == 0u || MEM8(ecx) != 0u)
				MEM32(eax + 0x60u) = 0u;
			else
				MEM32(eax + 0x60u) = edi;
			t3 = esi;
			esi = t3 - 1u;
			eax += 4u;
			ecx++;
		} while (t3 != 1u);
		edi = stack_14 + 1u;
		eax = stack_C + 0x210u;
		vc_pad_read_ptr += 0x210u;
		stack_14 = edi;
		stack_C = eax;
		if (eax >= 0x1080u)
			break;
		vc_pad_seen_index = edi;
	}
	DoNothing();
	return vcPadRumbleUpdate();
}

/* Sets vcPadStickDeadZone and vcPadButtonDeadZone. */
void vcPadSetDeadZones(uint32_t stick, uint32_t button)
{
	vcPadStickDeadZone = stick;
	vcPadButtonDeadZone = button;
}

/* Creates the file the pads' reads are recorded to (arg0's name, or "vcInput.rec") for as many ports as
   arg3; recording starts only with vcPadRecordSetActive. */
uint32_t vcPadRecordOpen(uint32_t name, uint32_t pad_count)
{
	uint32_t name_2 = 0, vc_pad_record_is_open = 0;
	uint32_t name_3 = 0;

	vcPadRecordingPadCount = pad_count;
	name_2 = name;
	if (name_2 == 0u || MEM8(name_2) == 0u)
		name_3 = vcInputRecordingFileName;
	else
		name_3 = name_2;
	vc_pad_record_is_open = vcFileCreateSuccess(name_3);
	vcPadRecordIsOpen = vc_pad_record_is_open;
	vcPadRecordActive = 0u;
	return vc_pad_record_is_open;
}

/* Closes the recording being made. */
uint32_t vcPadRecordClose(uint32_t edx)
{
	uint32_t eax = 0;

	eax = vcPadRecordIsOpen;
	if (eax != 0u)
	{
		vcPadRecordingFileClose(&eax, &edx);
		vcPadRecordIsOpen = 0u;
		vcPadRecordingPadCount = 0u;
	}
	return eax;
}

/* Opens a recording to play back (arg1's name, or "vcInput.rec") through the buffer given, for arg4
   ports, ending on a real pad's input when arg5 is set; with no buffer it only clears the playback's
   state. */
uint32_t vcPadPlaybackOpen(uint32_t arg0, uint32_t name, uint32_t data_buffer, uint32_t buffer_size, uint32_t pad_count, uint32_t stop_on_input)
{
	uint32_t buffer_size_2 = 0, data_buffer_2 = 0, eax = 0, ebx = 0, vc_pad_playback_is_open = 0;

	ebx = 0u;
	if (arg0 != 0u)
	{
		data_buffer_2 = data_buffer;
		if (data_buffer_2 != ebx)
		{
			buffer_size_2 = buffer_size;
			if (buffer_size_2 != ebx)
			{
				eax = name;
				if (eax == ebx || MEM8(eax) == ebx)
					eax = vcInputRecordingFileName;
				vc_pad_playback_is_open = vcFileReadCheckedBlock(eax, data_buffer_2, buffer_size_2);
				vcPadPlaybackInputTime = ebx;
				vcPadPlaybackActive = ebx;
				vcPadRecordingPadCount = pad_count;
				vcPadPlaybackStopOnInput = stop_on_input;
				vcPadPlaybackIsOpen = vc_pad_playback_is_open;
				return vc_pad_playback_is_open;
			}
		}
	}
	vcPadPlaybackStopOnInput = ebx;
	vcPadRecordingPadCount = ebx;
	vcPadPlaybackInputTime = ebx;
	vcPadPlaybackActive = ebx;
	vcPadPlaybackIsOpen = 0u;
	return 0u;
}

/* Sets the flag (0x23D260) that tells vcPadUpdate to read the pads from the stream it was given
   (vcPadPlaybackOpen), only when there is one. */
uint32_t vcPadPlaybackSetActive(uint32_t active)
{
	uint32_t eax = 0;

	eax = vcPadPlaybackIsOpen;
	if (eax != 0u)
	{
		eax = active;
		vcPadPlaybackActive = eax;
	}
	return eax;
}

/* Ends the playback: clears its state and closes the file. */
void vcPadPlaybackClose(uint32_t *p_eax, uint32_t *p_edx)
{
	vcPadPlaybackActive = 0u;
	vcPadPlaybackIsOpen = 0u;
	vcPadPlaybackStopOnInput = 0u;
	vcPadRecordingPadCount = 0u;
	vcPadPlaybackInputTime = 0u;
	vcPadRecordingFileClose(p_eax, p_edx);
}

/* Returns vcPadPlaybackInputTime: the time a pad was last active during a demo's playback, or the time
   the stream ended; 0 while neither has happened. */
uint32_t vcPadPlaybackGetInputTime(void)
{
	return vcPadPlaybackInputTime;
}

/* Sets the flag (0x23D264) that tells vcPadUpdate to write the pads to the stream it was opened on
   (vcPadRecordOpen), only when there is one. */
uint32_t vcPadRecordSetActive(uint32_t active)
{
	uint32_t eax = 0;

	eax = vcPadRecordIsOpen;
	if (eax != 0u)
	{
		eax = active;
		vcPadRecordActive = eax;
	}
	return eax;
}

/* Closes each port's open pad (XInputClose). */
void vcPadCloseAll(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, esi = 0;

	esi = 0u;
	do
	{
		eax = MEM32(esi + vcPadHandles_VA);
		if (eax != 0u)
		{
			x86_call(XInputClose, 0x001123F3u, 1, eax);
			eax = g_eax;
			*p_edx = g_edx;
		}
		esi += 4u;
	} while (esi < 0x10u);
	*p_eax = eax;
}

/* Whether a port has a pad open. */
void vcPadIsOpen(uint32_t port, uint32_t *p_is_open, uint32_t *p_edx)
{
	uint32_t zero = 0;

	*p_edx = vcPadHandles(port);
	zero = *p_edx == 0u;
	*p_is_open = zero == 0u;
}

/* A port's pad's handle, 0 with none open. */
uint32_t vcPadGetHandle(uint32_t port)
{
	return vcPadHandles(port);
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} vcPadUpdateDevices_Locals;

/* Asks which pads were taken out and put in since the last time (XGetDeviceChanges): closes the ones
   taken out and opens the ones put in (XInputOpen), their sticks' calibration started again. */
void vcPadUpdateDevices(void)
{
	vcPadUpdateDevices_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, frame = 0, vc_pad_handle_index = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcPadUpdateDevices_Locals *)XBOX_PTR(frame);
	esi = 0u;
	vcPadOpened = 0u;
	x86_call(XGetDeviceChanges, 0x00112453u, 3, 0x187114u, frame + 4u, frame);
	vc_pad_handle_index = 0u;
	do
	{
		ebx = shl32(1u, (int)(vc_pad_handle_index & 0x1Fu));
		t1 = ebx & local->at_0;
		ebp = t1;
		if (t1 == 0u)
			edx = 0u;
		else
		{
			x86_call(XInputClose, 0x00112475u, 1, vcPadHandles(vc_pad_handle_index));
			edx = 0u;
			vcPadHandles(vc_pad_handle_index) = 0u;
		}
		if ((local->at_4 & ebx) == 0u)
		{
			if (ebp != edx)
				PadQueryCapabilities(vc_pad_handle_index);
		}
		else
		{
			MEM32(esi + vcPadCalibrations_VA) = edx;
			MEM32(esi + vcPadCalibration_left_full_VA(vcPadCalibrations_VA)) = edx;
			MEM16(esi + vcPadCalibration_left_x_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
			MEM16(esi + vcPadCalibration_left_x_max_VA(vcPadCalibrations_VA)) = 0x8000u;
			MEM16(esi + vcPadCalibration_left_y_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
			MEM16(esi + vcPadCalibration_left_y_max_VA(vcPadCalibrations_VA)) = 0x8000u;
			MEM32(esi + vcPadCalibration_right_full_VA(vcPadCalibrations_VA)) = edx;
			MEM16(esi + vcPadCalibration_right_x_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
			MEM16(esi + vcPadCalibration_right_x_max_VA(vcPadCalibrations_VA)) = 0x8000u;
			MEM16(esi + vcPadCalibration_right_y_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
			MEM16(esi + vcPadCalibration_right_y_max_VA(vcPadCalibrations_VA)) = 0x8000u;
			eax = x86_call(XInputOpen, 0x001124E9u, 4, 0x187114u, vc_pad_handle_index, edx, edx);
			vcPadHandles(vc_pad_handle_index) = eax;
			if (eax == 0u)
				PadQueryCapabilities(vc_pad_handle_index);
			else
			{
				vcPadOpened = 1u;
				PadQueryCapabilities(vc_pad_handle_index);
			}
		}
		vc_pad_handle_index++;
		esi += 0x1Cu;
	} while (esi < 0x70u);
	g_esp = g_esp + 8u;
}

/* Widens a port's stick ranges to the furthest each stick has been seen to go, and zeroes a stick's axis
   within its dead zone: 10000 of 32767 until the stick has reached both ends of both axes, 4096 after. */
void vcPadCalibrate(uint32_t port, uint32_t state)
{
	uint16_t ebx = 0, edi = 0, esi = 0, thumb_left_x = 0, thumb_left_y = 0, thumb_right_x = 0, thumb_right_x_2 = 0, thumb_right_y = 0, thumb_right_y_2 = 0;
	uint32_t ebp = 0;

	port = vcPadCalibrations(port);
	ebp = 0u;
	ebx = 0x8000u;
	edi = 0x7FFFu;
	if (MEM32(port + 4u) == 0u)
	{
		thumb_left_x = (uint16_t)XINPUT_STATE_thumb_left_x(state);
		esi = 0x2710u;
		if ((int16_t)MEM16(port + 0xAu) < (int16_t)thumb_left_x)
			MEM16(port + 0xAu) = thumb_left_x;
		thumb_left_x = (uint16_t)XINPUT_STATE_thumb_left_x(state);
		if ((int16_t)thumb_left_x < (int16_t)MEM16(port + 8u))
			MEM16(port + 8u) = thumb_left_x;
		thumb_left_y = (uint16_t)XINPUT_STATE_thumb_left_y(state);
		if ((int16_t)MEM16(port + 0xEu) < (int16_t)thumb_left_y)
			MEM16(port + 0xEu) = thumb_left_y;
		thumb_left_y = (uint16_t)XINPUT_STATE_thumb_left_y(state);
		if ((int16_t)thumb_left_y < (int16_t)MEM16(port + 0xCu))
			MEM16(port + 0xCu) = thumb_left_y;
		if (MEM16(port + 0xAu) == edi && MEM16(port + 8u) == (uint16_t)ebx && MEM16(port + 0xEu) == edi && MEM16(port + 0xCu) == (uint16_t)ebx)
			MEM32(port + 4u) = 1u;
	}
	else
		esi = 0x1000u;
	thumb_left_x = (uint16_t)XINPUT_STATE_thumb_left_x(state);
	if ((int16_t)thumb_left_x < (int16_t)esi)
	{
		if ((int32_t)(int16_t)thumb_left_x <= (int32_t)(0u - (int16_t)esi))
			ebp = 0u;
		else
		{
			ebp = 0u;
			XINPUT_STATE_thumb_left_x(state) = 0;
		}
	}
	thumb_left_y = (uint16_t)XINPUT_STATE_thumb_left_y(state);
	if ((int16_t)thumb_left_y < (int16_t)esi && (int32_t)(0u - (int16_t)esi) < (int32_t)(int16_t)thumb_left_y)
		XINPUT_STATE_thumb_left_y(state) = ebp;
	if (MEM32(port + 0x10u) == ebp)
	{
		thumb_right_x_2 = (uint16_t)XINPUT_STATE_thumb_right_x(state);
		esi = 0x2710u;
		if ((int16_t)MEM16(port + 0x16u) < (int16_t)thumb_right_x_2)
			MEM16(port + 0x16u) = thumb_right_x_2;
		thumb_right_x_2 = (uint16_t)XINPUT_STATE_thumb_right_x(state);
		if ((int16_t)thumb_right_x_2 < (int16_t)MEM16(port + 0x14u))
			MEM16(port + 0x14u) = thumb_right_x_2;
		thumb_right_y_2 = (uint16_t)XINPUT_STATE_thumb_right_y(state);
		if ((int16_t)MEM16(port + 0x1Au) < (int16_t)thumb_right_y_2)
			MEM16(port + 0x1Au) = thumb_right_y_2;
		thumb_right_y_2 = (uint16_t)XINPUT_STATE_thumb_right_y(state);
		if ((int16_t)thumb_right_y_2 < (int16_t)MEM16(port + 0x18u))
			MEM16(port + 0x18u) = thumb_right_y_2;
		if (MEM16(port + 0x16u) == edi && MEM16(port + 0x14u) == (uint16_t)ebx && MEM16(port + 0x1Au) == edi && MEM16(port + 0x18u) == (uint16_t)ebx)
			MEM32(port + 0x10u) = 1u;
	}
	else
		esi = 0x1000u;
	thumb_right_x = (uint16_t)XINPUT_STATE_thumb_right_x(state);
	if ((int16_t)thumb_right_x < (int16_t)esi && (int32_t)(0u - (int16_t)esi) < (int32_t)(int16_t)thumb_right_x)
		XINPUT_STATE_thumb_right_x(state) = ebp;
	thumb_right_y = (uint16_t)XINPUT_STATE_thumb_right_y(state);
	if ((int16_t)thumb_right_y < (int16_t)esi && (int32_t)(0u - (int16_t)esi) < (int32_t)(int16_t)thumb_right_y)
		XINPUT_STATE_thumb_right_y(state) = ebp;
}

/* Reads a port's pad with XInputGetState into the engine's read of it: the sticks as bytes, the digital
   buttons as 0 or 255, an analog button under 30 as 0. Nothing for a port with no pad open. */
void vcPadRead(uint32_t port, uint32_t read)
{
	uint8_t eax_2 = 0, ebx = 0, ecx = 0, edx = 0;
	uint16_t eax_3 = 0, ecx_2 = 0, edx_2 = 0;
	uint32_t eax = 0, esi = 0, frame = 0, port_2 = 0;
	uint32_t read_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	read_2 = read;
	port_2 = port;
	eax = vcPadHandles(port_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	x86_call(xapi_XInputGetState, 0x001126B2u, 2, eax, frame);
	if (MEM8(frame + 6u) < 0x1Eu)
		MEM8(frame + 6u) = 0u;
	ebx = MEM8(frame + 7u);
	if (ebx < 0x1Eu)
	{
		ebx = 0u;
		MEM8(frame + 7u) = 0u;
	}
	if (MEM8(frame + 8u) < 0x1Eu)
		MEM8(frame + 8u) = 0u;
	edx = MEM8(frame + 9u);
	if (edx < 0x1Eu)
	{
		edx = 0u;
		MEM8(frame + 9u) = 0u;
	}
	ecx = MEM8(frame + 0xAu);
	if (ecx < 0x1Eu)
	{
		ecx = 0u;
		MEM8(frame + 0xAu) = 0u;
	}
	eax_2 = MEM8(frame + 0xBu);
	if (eax_2 < 0x1Eu)
	{
		eax_2 = 0u;
		MEM8(frame + 0xBu) = 0u;
	}
	esi = read_2;
	MEM8(esi + 0x11u) = ebx;
	ebx = MEM8(frame + 8u);
	MEM8(esi + 0x13u) = ecx;
	MEM8(esi + 0x12u) = eax_2;
	MEM8(esi + 0xEu) = ebx;
	MEM8(esi + 0x10u) = edx;
	vcPadCalibrate(port_2, frame);
	eax_3 = (uint16_t)MEM32(frame + 0x10u);
	ecx_2 = (uint16_t)MEM32(frame + 0x12u);
	MEM8(esi) = (int32_t)(MEM32(frame + 0xEu) + 0x8000u) >> 8;
	edx_2 = (uint16_t)MEM32(frame + 0x14u);
	MEM8(esi + 2u) = (int32_t)(eax_3 + 0x8000u) >> 8;
	eax_2 = MEM8(frame + 4u);
	MEM8(esi + 1u) = (int32_t)(ecx_2 + 0x8000u) >> 8;
	MEM8(esi + 3u) = (int32_t)(edx_2 + 0x8000u) >> 8;
	ecx = 0xFFu;
	if ((eax_2 & 0x40u) != 0u)
		MEM8(esi + 4u) = ecx;
	if ((int8_t)eax_2 < 0)
		MEM8(esi + 5u) = ecx;
	if ((eax_2 & 1u) != 0u)
		MEM8(esi + 6u) = ecx;
	if ((eax_2 & 2u) != 0u)
		MEM8(esi + 7u) = ecx;
	if ((eax_2 & 4u) != 0u)
		MEM8(esi + 8u) = ecx;
	if ((eax_2 & 8u) != 0u)
		MEM8(esi + 9u) = ecx;
	if ((eax_2 & 0x10u) != 0u)
		MEM8(esi + 0x14u) = ecx;
	if ((eax_2 & 0x20u) != 0u)
		MEM8(esi + 0x15u) = ecx;
	ecx = MEM8(frame + 7u);
	edx = MEM8(frame + 8u);
	MEM8(esi + 0xFu) = MEM8(frame + 6u);
	eax_2 = MEM8(frame + 9u);
	MEM8(esi + 0x11u) = ecx;
	ecx = MEM8(frame + 0xAu);
	MEM8(esi + 0xEu) = edx;
	edx = MEM8(frame + 0xBu);
	MEM8(esi + 0x10u) = eax_2;
	eax_2 = MEM8(frame + 0xCu);
	MEM8(esi + 0x13u) = ecx;
	ecx = MEM8(frame + 0xDu);
	MEM8(esi + 0x12u) = edx;
	MEM8(esi + 0xAu) = eax_2;
	MEM8(esi + 0xCu) = ecx;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} vcPadPlaybackReadFrame_Locals;

/* Reads the next frame of a port's recording: two words it drops and the 0x18-byte pad read into the
   buffer given (vcPadUpdate, in place of the real read). Hands back the last read's result. */
uint32_t vcPadPlaybackReadFrame(uint32_t header)
{
	vcPadPlaybackReadFrame_Locals *local = NULL;
	uint32_t eax = 0, frame = 0;
	uint32_t header_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcPadPlaybackReadFrame_Locals *)XBOX_PTR(frame);
	header_2 = header;
	local->at_0 = 0xFFFFFFFFu;
	local->at_4 = 0xFFFFFFFFu;
	vcRandom();
	vcFileReadU32(vcPadRecordingFile_VA, frame);
	vcFileReadU32(vcPadRecordingFile_VA, frame + 4u);
	eax = vcFileReadIfOpen(vcPadRecordingFile_VA, header_2, 0x18u);
	g_esp = g_esp + 8u;
	return eax;
}

/* Closes vcPadRecordingFile. */
void vcPadRecordingFileClose(uint32_t *p_eax, uint32_t *p_edx)
{
	*p_eax = vcFileClose(vcPadRecordingFile_VA);
}

/* Whether a real pad's read has a button down, or a pad or memory unit was put in or taken out (what
   ends a played-back demo). */
uint32_t vcPadReadHasInput(uint32_t pad_state)
{
	uint32_t eax = 0;
	uint32_t pad_state_2 = 0;

	pad_state_2 = pad_state;
	if (vcPadOpened == 0u)
	{
		eax = MemoryUnitAnyDeviceChanged();
		if (eax == 0u)
		{
			eax = pad_state_2;
			if (MEM8(eax + 0xEu) == 0u && MEM8(eax + 0xFu) == 0u && MEM8(eax + 0x10u) == 0u && MEM8(eax + 0x11u) == 0u && MEM8(eax + 0x12u) == 0u && MEM8(eax + 0x13u) == 0u && MEM8(eax + 4u) == 0u && MEM8(eax + 5u) == 0u && MEM8(eax + 0xAu) == 0u && MEM8(eax + 0xCu) == 0u && MEM8(eax + 0x14u) == 0u && MEM8(eax + 0x15u) == 0u)
				return 0u;
		}
	}
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[4];
} vcPadInitPlatform_Locals;

/* The Xbox part of vcPadInit: XInitDevices, XGetDevices, then for each of the four ports resets its
   calibration (vcPadCalibrations: ranges 0x7FFF and 0x8000) and opens the controller there with
   XInputOpen into vcPadHandles, and sets the dead zones (vcPadSetDeadZones 0x1E, 0xF). */
void vcPadInitPlatform(void)
{
	vcPadInitPlatform_Locals *local = NULL;
	uint16_t ebp = 0;
	uint32_t eax = 0, ebx = 0, esi = 0, frame = 0, vc_pad_handle_index = 0;
	uint32_t saved_eax = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (vcPadInitPlatform_Locals *)XBOX_PTR(frame);
	local->at_0[0] = 0x187114u;
	local->at_0[1] = 4u;
	local->at_0[2] = 0x1871E8u;
	local->at_0[3] = 8u;
	x86_call(xapi_XInitDevicesThunk, 0x001129C3u, 2, 2u, frame);
	eax = x86_call(XGetDevices, 0x001129CDu, 1, 0x187114u);
	ebx = 0u;
	vc_pad_handle_index = 0u;
	saved_eax = eax;
	esi = 0u;
	ebp = 0x8000u;
	do
	{
		MEM16(esi + vcPadCalibration_left_x_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
		MEM16(esi + vcPadCalibration_left_y_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
		MEM16(esi + vcPadCalibration_right_x_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
		MEM16(esi + vcPadCalibration_right_y_min_VA(vcPadCalibrations_VA)) = 0x7FFFu;
		vcPadHandles(vc_pad_handle_index) = ebx;
		MEM32(esi + vcPadCalibrations_VA) = ebx;
		MEM32(esi + vcPadCalibration_left_full_VA(vcPadCalibrations_VA)) = ebx;
		MEM16(esi + vcPadCalibration_left_x_max_VA(vcPadCalibrations_VA)) = ebp;
		MEM16(esi + vcPadCalibration_left_y_max_VA(vcPadCalibrations_VA)) = ebp;
		MEM32(esi + vcPadCalibration_right_full_VA(vcPadCalibrations_VA)) = ebx;
		MEM16(esi + vcPadCalibration_right_x_max_VA(vcPadCalibrations_VA)) = ebp;
		MEM16(esi + vcPadCalibration_right_y_max_VA(vcPadCalibrations_VA)) = ebp;
		if ((saved_eax & shl32(1u, (int)(vc_pad_handle_index & 0x1Fu))) != 0u)
		{
			eax = x86_call(XInputOpen, 0x00112A54u, 4, 0x187114u, vc_pad_handle_index, ebx, ebx);
			vcPadHandles(vc_pad_handle_index) = eax;
		}
		vc_pad_handle_index++;
		esi += 0x1Cu;
	} while (esi < 0x70u);
	vcPadSetDeadZones(0x1Eu, 0xFu);
	g_esp = g_esp + 0x10u;
}

void PadRumbleSlotStart_entry(void)
{
	PadRumbleSlotStart(g_ecx, g_edx, g_esi, g_edi);
	g_esp += 4u;
}

void PadSetVibration_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	PadSetVibration(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcPadRumbleInit_entry(void)
{
	vcPadRumbleInit();
	g_esp += 4u;
}

void PadQueryCapabilities_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PadQueryCapabilities(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadRumbleIsOn_entry(void)
{
	g_eax = vcPadRumbleIsOn(ARG32(0));
	g_esp += 4u;
}

void vcPadRumbleSetIntensity_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcPadRumbleSetIntensity(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcPadRumbleStop_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	vcPadRumbleStop(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadRumbleStopAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcPadRumbleStopAll(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadGetVibrationEnabled_entry(void)
{
	g_eax = vcPadGetVibrationEnabled();
	g_esp += 4u;
}

void vcPadSetVibrationEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	vcPadSetVibrationEnabled(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadRumbleGetEffect_entry(void)
{
	g_eax = vcPadRumbleGetEffect(ARG32(0));
	g_esp += 4u;
}

void PadRumbleEffectIsMovement_entry(void)
{
	g_eax = PadRumbleEffectIsMovement(ARG32(0));
	g_esp += 4u;
}

void PadRumbleEffectIsMovementYes_entry(void)
{
	g_eax = PadRumbleEffectIsMovementYes();
	g_esp += 4u;
}

void PadRumbleEffectIsMovementNo_entry(void)
{
	g_eax = PadRumbleEffectIsMovementNo();
	g_esp += 4u;
}

void vcPadRumbleUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadRumbleUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadRumbleStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcPadRumbleStart(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcPadInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcPadInit();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcPadShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadReset_entry(void)
{
	vcPadReset(ARG32(0));
	g_esp += 4u;
}

void vcPadClearPresses_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t edi_out = g_edi;
	vcPadClearPresses(ARG32(0), &eax_out, &edx_out, &edi_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void vcPadUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadSetDeadZones_entry(void)
{
	vcPadSetDeadZones(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcPadRecordOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadRecordOpen(ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadRecordClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadRecordClose(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadPlaybackOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadPlaybackOpen(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadPlaybackSetActive_entry(void)
{
	g_eax = vcPadPlaybackSetActive(ARG32(0));
	g_esp += 4u;
}

void vcPadPlaybackClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcPadPlaybackClose(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadPlaybackGetInputTime_entry(void)
{
	g_eax = vcPadPlaybackGetInputTime();
	g_esp += 4u;
}

void vcPadRecordSetActive_entry(void)
{
	g_eax = vcPadRecordSetActive(ARG32(0));
	g_esp += 4u;
}

void vcPadCloseAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcPadCloseAll(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadIsOpen_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcPadIsOpen(ARG32(0), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadGetHandle_entry(void)
{
	g_eax = vcPadGetHandle(ARG32(0));
	g_esp += 4u;
}

void vcPadUpdateDevices_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcPadUpdateDevices();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadCalibrate_entry(void)
{
	vcPadCalibrate(g_eax, g_ecx);
	g_esp += 4u;
}

void vcPadRead_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcPadRead(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadPlaybackReadFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadPlaybackReadFrame(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadRecordingFileClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcPadRecordingFileClose(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcPadReadHasInput_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPadReadHasInput(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPadInitPlatform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcPadInitPlatform();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
