/**
 *    Name:        game/screen_elements.c
 *    Description: the game's screen elements, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Clears and fills the ScreenElement family, sets its name to ScreenElementText and type count 0x1C,
   registers RadarElement, IncomingMissileElement, PickupReticleElement, MissileLockElement,
   FriendlyReticleElement and MessageBoxElement types, and calls GameObjectRegisterFamily(0xC, family). */
void ScreenElementFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ScreenElementFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(ScreenElementFamily_VA) = ScreenElementText_VA;
	GameObjectFamily_startup(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_shutdown(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_version(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_type_count(ScreenElementFamily_VA) = 0x1Cu;
	RadarElement_Register(ScreenElementFamily_VA);
	TextLabelElement_Register(ScreenElementFamily_VA);
	ScrolledTextElement_Register(ScreenElementFamily_VA);
	MenuArrowElement_Register(ScreenElementFamily_VA);
	MissileCountElement_Register(ScreenElementFamily_VA);
	GunAmmoGaugeElement_Register(ScreenElementFamily_VA);
	SniperChargeGaugeElement_Register(ScreenElementFamily_VA);
	HealthBarElement_Register(ScreenElementFamily_VA);
	EnemyTargetElement_Register(ScreenElementFamily_VA);
	ItemHeldElement_Register(ScreenElementFamily_VA);
	IncomingMissileElement_Register(ScreenElementFamily_VA);
	TimerElement_Register(ScreenElementFamily_VA);
	PickupReticleElement_Register(ScreenElementFamily_VA);
	GunCrosshairElement_Register(ScreenElementFamily_VA);
	TargetReticleElement_Register(ScreenElementFamily_VA);
	VersusKillsElement_Register(ScreenElementFamily_VA);
	TargetMarkerElement_Register(ScreenElementFamily_VA);
	MissionMenuElement_Register(ScreenElementFamily_VA);
	MissileLockElement_Register(ScreenElementFamily_VA);
	FriendlyReticleElement_Register(ScreenElementFamily_VA);
	LetterboxElement_Register(ScreenElementFamily_VA);
	ButtonPromptElement_Register(ScreenElementFamily_VA);
	MessagePortraitElement_Register(ScreenElementFamily_VA);
	ScreenFadeElement_Register(ScreenElementFamily_VA);
	MessageBoxElement_Register(ScreenElementFamily_VA);
	PackArmorBarElement_Register(ScreenElementFamily_VA);
	MissionBoundaryElement_Register(ScreenElementFamily_VA);
	GameObjectRegisterFamily(0xCu, ScreenElementFamily_VA, &ignored, &ignored_2);
}

/* Calls the DoNothing shutdown stubs for the ScreenElement types along with LetterboxSpriteRelease and
   ScreenFadeSpriteRelease during family teardown. */
uint32_t ScreenElementFamilyShutdown(uint32_t edx)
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
	edx = LetterboxSpriteRelease(edx);
	DoNothing();
	DoNothing();
	edx = ScreenFadeSpriteRelease(edx);
	DoNothing();
	DoNothing();
	DoNothing();
	return edx;
}

/* Starts a screen element from its ScreenElementStart: its rectangle, placed against vcScreenRect by the
   start's flags, no flags, its owner; with its third argument, a camera of its own (CameraCreate), else
   none. */
uint32_t ScreenElementInitialize(uint32_t element_handle, uint32_t start, uint32_t with_camera)
{
	uint32_t eax = 0, ebx = 0, edx = 0, ignored = 0, ignored_2 = 0, screen_element = 0, screen_element_start = 0;
	uint32_t saved_with_camera = 0, saved_start = 0;

	saved_start = start;
	saved_with_camera = with_camera;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		screen_element = eax;
	}
	else
		screen_element = GameObjectLastObject;
	screen_element_start = saved_start;
	ebx = screen_element + 4u;
	ScreenElement_place(screen_element) = ScreenElementStart_place(screen_element_start);
	vcRectCopy(ebx, screen_element_start);
	vcRectPlace(ebx, ScreenElementStart_place(screen_element_start));
	edx = g_edx;
	eax = saved_with_camera;
	if (eax == 0u)
	{
		ScreenElement_camera(screen_element) = 0u;
		ScreenElement_flags(screen_element) = 0u;
		ScreenElement_owner(screen_element) = ScreenElementStart_owner(screen_element_start);
		return eax;
	}
	eax = CameraCreate(edx);
	ScreenElement_camera(screen_element) = eax;
	eax = CameraSetPerspective(eax, 0x3F000000u, 0x42C80000u, 0x42C80000u, screen_element_start);
	ScreenElement_flags(screen_element) = 0u;
	ScreenElement_owner(screen_element) = ScreenElementStart_owner(screen_element_start);
	return eax;
}

/* Sets an element's chosen flag (1) and tells its owner (0x32CC). */
uint32_t ScreenElementSelect(uint32_t element_handle)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	MEM32(eax + 0x18u) = MEM32(eax + 0x18u) | 1u;
	eax = MEM32(eax + 0x1Cu);
	if (eax != 0u)
		GameObjectSendMessage(0x32CCu, esi, eax, 0u, 0u, 0u, &eax, &ignored, &ignored_2, &esi);
	return eax;
}

/* Clears an element's chosen flag if set and tells its owner (0x32CD). */
uint32_t ScreenElementDeselect(uint32_t element_handle)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0x18u);
	if ((ecx & 1u) != 0u)
	{
		MEM32(eax + 0x18u) = ecx & ~1u;
		eax = MEM32(eax + 0x1Cu);
		if (eax != 0u)
			GameObjectSendMessage(0x32CDu, esi, eax, 0u, 0u, 0u, &eax, &ignored, &ignored_2, &esi);
	}
	return eax;
}

/* Frees a screen element's camera, if it has one. */
uint32_t ScreenElementFreeCamera(uint32_t edx, uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &edx);
	else
		eax = GameObjectLastObject;
	eax = MEM32(eax);
	if (eax == 0u)
		return eax;
	CameraFree(eax, &eax, &edx);
	return eax;
}

/* Shows a screen element (clears its hidden flag, 2) or hides it (sets it): a hidden one gets none of
   its screen's messages. */
void ScreenElementSetVisible(uint32_t element_handle, uint32_t visible, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, flags = 0, ignored = 0;
	uint32_t saved_visible = 0;
	uint32_t t1 = 0;

	saved_visible = visible;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, p_eax, &ignored, p_edx);
	else
		*p_eax = GameObjectLastObject;
	t1 = saved_visible;
	flags = ScreenElement_flags(*p_eax);
	if (t1 == 0u)
	{
		ScreenElement_flags(*p_eax) = flags | 2u;
		return;
	}
	ScreenElement_flags(*p_eax) = flags & ~2u;
}

/* Whether a screen element is not hidden. */
uint32_t ScreenElementIsVisible(uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return ~(MEM32(eax + 0x18u) >> 1) & 1u;
	}
	return ~(MEM32(GameObjectLastObject + 0x18u) >> 1) & 1u;
}

/* Tells an element it is the one chosen (0x2EE3), from its screen. */
void ScreenElementSendSelect(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t ignored = 0, receiver = 0;

	*p_ecx = element;
	receiver = screen;
	GameObjectSendMessage(0x2EE3u, *p_ecx, receiver, 0u, 0u, 0u, p_eax, p_ecx, &ignored, p_esi);
}

/* Whether a screen element is chosen (its flag 1, the one ScreenElementSelect sets and
   ScreenElementDeselect clears): VersusSetupScreenReadPad reads the menu's options with it. */
uint32_t ScreenElementIsSelected(uint32_t element)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = element;
	if (eax == GameObjectLastHandle)
	{
		eax = MEM32(GameObjectLastObject + 0x18u);
		eax = eax & ~0xFEu;
		carry = (uint8_t)eax > 0u;
		eax = 0u - (eax - eax - carry);
		return eax;
	}
	GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	eax = MEM32(eax + 0x18u);
	eax = eax & ~0xFEu;
	carry = (uint8_t)eax > 0u;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Tells an element it is no longer the one chosen (0x2EE4), from its screen. */
void ScreenElementSendDeselect(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t ignored = 0, ignored_2 = 0, receiver = 0, sender = 0;

	receiver = screen;
	sender = element;
	GameObjectSendMessage(0x2EE4u, sender, receiver, 0u, 0u, 0u, p_eax, &ignored, &ignored_2, p_esi);
}

/* Sends the draw message (0x2EE2) to a screen element: the pair of ScreenElementSendSelect and
   ScreenElementSendDeselect. */
void ScreenElementSendDraw(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = element;
	MEM32(g_esp + 8u) = screen;
	edx = MEM32(g_esp + 4u);
	*p_eax = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 4u;
	ecx = g_esp + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x2EE2u;
	MEM32(g_esp + 0x1Cu) = *p_eax;
	GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, p_eax, &ignored, &ignored_2, p_esi);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0xCu;
}

/* Moves a fade's alpha by its direction and its time: at 255 going up it stops, or turns back with mode
   2; at 0 going down it stops. */
uint32_t ScreenFadeElementUpdate(uint32_t entry, uint32_t element)
{
	uint32_t direction = 0, ebx = 0, ecx = 0, edx = 0, game_object_entry = 0, screen_fade_element = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0;

	stack_1FFFFC = element;
	screen_fade_element = stack_1FFFFC;
	direction = ScreenFadeElement_direction(screen_fade_element);
	ebx = 0u;
	stack_1FFFFC = direction;
	if (direction == 0u)
	{
		game_object_entry = entry;
		GameObjectEntry_update(game_object_entry) = ebx;
		return game_object_entry;
	}
	f0 = (double)(int32_t)ScreenFadeElement_time(screen_fade_element);
	if (ScreenFadeElement_time(screen_fade_element) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	edx = ScreenFadeElement_alpha(screen_fade_element) + x87_ftol(x87_round(x87_round(255.0 / x87_round(f0 * 0.03030303f)) * (double)(int32_t)stack_1FFFFC));
	ScreenFadeElement_alpha(screen_fade_element) = edx;
	game_object_entry = edx;
	if (direction != 1u)
	{
		if (direction == 0xFFFFFFFFu && (int32_t)game_object_entry <= (int32_t)ebx)
		{
			game_object_entry = entry;
			GameObjectEntry_update(game_object_entry) = ebx;
			ScreenFadeElement_alpha(screen_fade_element) = ebx;
		}
		return game_object_entry;
	}
	ecx = 0xFFu;
	if ((int32_t)game_object_entry < 0xFF)
	{
		if (direction == 0xFFFFFFFFu && (int32_t)game_object_entry <= (int32_t)ebx)
		{
			game_object_entry = entry;
			GameObjectEntry_update(game_object_entry) = ebx;
			ScreenFadeElement_alpha(screen_fade_element) = ebx;
		}
		return game_object_entry;
	}
	if ((uint32_t)ScreenFadeElement_mode(screen_fade_element) != 2u)
	{
		GameObjectEntry_update(entry) = ebx;
		ScreenFadeElement_alpha(screen_fade_element) = ecx;
		return game_object_entry;
	}
	ScreenFadeElement_direction(screen_fade_element) = -1;
	ScreenFadeElement_alpha(screen_fade_element) = ecx;
	return game_object_entry;
}

/* Starts a fade: its rectangle, alpha 0 going up, no colour, mode 0, and ScreenFadeElementUpdate as its
   update. */
void ScreenFadeElementStart(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t edi)
{
	ScreenElementInitialize(ecx, eax, 0u);
	ScreenFadeElement_alpha(esi) = 0;
	ScreenFadeElement_direction(esi) = 1;
	ScreenFadeElement_colour(esi) = 0u;
	ScreenFadeElement_mode(esi) = 0;
	GameObjectEntry_timer(edi) = -1;
	GameObjectEntry_update(edi) = ScreenFadeElementUpdate_VA;
}

/* Draws ScreenFadeSprite over the whole viewport (vcViewportRect) in the fade's colour with its alpha. */
void ScreenFadeElementDraw(uint32_t fade)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	double f0 = 0;

	UiElementSetColor(ScreenFadeSprite_VA, (ScreenFadeElement_colour(fade) & 0xFFFFFFu) | ((uint32_t)ScreenFadeElement_alpha(fade) << 24));
	stack = (uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA);
	f0 = (double)(int32_t)stack;
	stack = (uint32_t)vcRect_bottom(vcViewportRect_VA) - vcRect_top(vcViewportRect_VA);
	vcSprite_width(ScreenFadeSprite_VA) = (float)f0;
	vcSprite_height(ScreenFadeSprite_VA) = (float)(double)(int32_t)stack;
	QuadDrawClipped(ScreenFadeSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA)), float_to_bits((float)(double)(int32_t)vcRect_top(vcViewportRect_VA)), &ignored, &ignored_2, &ignored_3);
}

/* The ScreenFadeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ScreenFadeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;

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
		ScreenFadeElementStart(data, handle, object, game_object_entry);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2EE2u)
	{
		ScreenFadeElementDraw(object);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	ScreenElementFreeCamera(sender, handle);
	return 1u;
}

/* Registers the ScreenFadeElement type (ScreenElement 24), a colour over the whole viewport whose alpha
   goes up, down, or up and back in a time: a cinema's timeline makes it (its event 3) with the mode, the
   colour and the event's length: fills its GameObjectType and stores it in its family. */
void ScreenFadeElement_Register(uint32_t family)
{
	uint32_t game_object_family = 0;

	game_object_family = family;
	GameObjectType_size(ScreenFadeElementType_VA) = 0x3Cu;
	GameObjectType_startup(ScreenFadeElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(ScreenFadeElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(ScreenFadeElementType_VA) = ScreenFadeElement_StateMachine_VA;
	GameObjectType_load(ScreenFadeElementType_VA) = 0u;
	GameObjectType_collect(ScreenFadeElementType_VA) = 0u;
	GameObjectType_version(ScreenFadeElementType_VA) = 0u;
	GameObjectType_flags(ScreenFadeElementType_VA) = 0u;
	GameObjectFamily_types(game_object_family)[24] = ScreenFadeElementType_VA;
	UiElementInit(ScreenFadeSprite_VA, 0u, 0x41200000u, 0x41200000u);
}

/* Sets a fade's mode, colour and time: from clear with modes 0 and 2 (alpha 0, going up), from the
   colour with mode 1 (alpha 255, going down). */
void ScreenFadeElementSet(uint32_t element, uint32_t mode, uint32_t colour, uint32_t time_ms)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, screen_fade_element = 0;
	uint32_t saved_time_ms = 0, saved_colour = 0, saved_mode = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_mode = mode;
	saved_colour = colour;
	saved_time_ms = time_ms;
	eax = element;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &screen_fade_element, &ignored, &ignored_2);
	else
		screen_fade_element = GameObjectLastObject;
	ecx = saved_mode;
	ScreenFadeElement_colour(screen_fade_element) = saved_colour;
	ScreenFadeElement_time(screen_fade_element) = saved_time_ms;
	edx = 0u;
	ScreenFadeElement_mode(screen_fade_element) = ecx;
	t1 = ecx;
	ecx = t1;
	if (t1 == 0u)
	{
		ScreenFadeElement_alpha(screen_fade_element) = edx;
		ScreenFadeElement_direction(screen_fade_element) = 1;
		return;
	}
	t2 = ecx;
	ecx = t2 - 1u;
	if (t2 == 1u)
	{
		ScreenFadeElement_alpha(screen_fade_element) = 0xFF;
		ScreenFadeElement_direction(screen_fade_element) = -1;
		return;
	}
	if (ecx != 1u)
		return;
	ScreenFadeElement_alpha(screen_fade_element) = edx;
	ScreenFadeElement_direction(screen_fade_element) = 1;
}

/* Draws the string whose id is esi+0x28 (fetched with vcStringManagerGetText) centered in the esi+4..0xC
   rectangle, measuring with vcTextWidth and vcTextGetSize and calling vcTextDraw twice, once black
   offset by 1 for a shadow and once in the esi+0x30 color. */
void TextDrawCenteredWithShadow(uint32_t esi)
{
	uint32_t eax = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_10 = 0;
	double f0 = 0;

	stack_10 = ScrolledTextElement_text(esi);
	eax = StringTableGet();
	vcStringManagerGetText(eax, stack_10, &eax, &ignored, &ignored_2);
	edi = eax;
	if (ScrolledTextElement_text(esi) > 0)
	{
		ecx = ScrolledTextElement_size_BITS(esi);
		x86_call(vcTextSetSize_entry, 0x000A425Cu, 1, ecx);
		x87_pop();
		eax = ScreenElement_rect(esi)[0];
		stack = ((int32_t)(ScreenElement_rect(esi)[2] - eax) >> 1) + eax;
		stack = float_to_bits((float)(double)(int32_t)stack);
		stack_8 = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ScrolledTextElement_size(esi)) - x87_round((double)ScrolledTextElement_size(esi) * 0.33333334f)));
		f0 = vcTextWidth(edi);
		stack = float_to_bits((float)x87_round(x87_float(stack) - x87_round(f0 * 0.5)));
		f0 = vcTextGetSize();
		stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) - x87_round(f0 * 0.5)));
		vcTextDraw(float_to_bits((float)x87_round(x87_float(stack) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_8) + 1.0)), 0xFF000000u, edi);
		vcTextDraw(stack, stack_8, ScrolledTextElement_text_colour(esi), edi);
		x86_call(vcTextSetSize_entry, 0x000A42FCu, 1, 0xBF800000u);
		x87_pop();
	}
}

/* Draws the border and corner pieces of a rect around the passed rectangle using QuadDrawClipped and
   QuadDrawRotated, picking the edge/corner sub-rects through vcRectSet and vcRectCopy and drawing a
   second, differently-textured frame when the flag bit at edi+0x18 is set and MEM32(0x1AEC90) is
   non-zero. */
void RectDrawBorderFrame(uint32_t esi, uint32_t edi)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_28 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x20u;
	stack = (uint32_t)vcRect_right(esi) - vcRect_left(esi);
	f0 = (double)(int32_t)stack;
	stack = (uint32_t)vcRect_bottom(esi) - vcRect_top(esi);
	stack_28 = float_to_bits((float)f0);
	stack = float_to_bits((float)(double)(int32_t)stack);
	if ((uint32_t)ScrolledTextElement_framed(edi) != 0u)
	{
		vcRectCopy(g_esp, esi);
		f0 = (double)(int32_t)MEM32(g_esp + 4u);
		vcSprite_width_BITS(ScrolledTextFillSprite_VA) = 0x41800000u;
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = 0x41800000u;
		QuadDrawClipped(ScrolledTextTopLeftSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)f0), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ScrolledTextTopRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(edi) != 0u)
		{
			QuadDrawClipped(ScrolledTextBottomRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
			QuadDrawClipped(ScrolledTextBottomLeftSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
		}
		vcSprite_height_BITS(ScrolledTextTopEdgeSprite_VA) = 0x41800000u;
		f0 = x87_round(x87_float(stack_28) - 32.0);
		vcSprite_height_BITS(ScrolledTextBottomEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextTopEdgeSprite_VA) = (float)f0;
		stack_28 = float_to_bits((float)f0);
		vcSprite_width(ScrolledTextBottomEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_a(edi) != 0u)
			QuadDrawClipped(ScrolledTextTopEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_border_b(edi) != 0u && ScrolledTextElement_chosen(edi) != 0u)
			QuadDrawClipped(ScrolledTextBottomEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
		vcSprite_width_BITS(ScrolledTextSideEdgeSprite_VA) = 0x41800000u;
		f0 = x87_round(x87_float(stack) - 32.0);
		stack = float_to_bits((float)f0);
		vcSprite_height(ScrolledTextSideEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_d(edi) != 0u)
			QuadDrawRotated(ScrolledTextSideEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) + 1.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), 0x43340000u, &ignored, &ignored_2);
		if (ScrolledTextElement_border_c(edi) != 0u)
			QuadDrawClipped(ScrolledTextSideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0)), &ignored, &ignored_2, &ignored_3);
		vcObjectAssignRef(ScrolledTextFillSprite_VA, ScrolledTextFillTexture);
		vcRectSet(g_esp + 0x10u, 0x10u, 0x62u, 0x20u, 0x6Fu);
		UiElementSetBoundsFromObject(ignored, ScrolledTextFillSprite_VA, vcSprite_texture(ScrolledTextFillSprite_VA), g_esp + 0x10u, 0u, 0u);
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = stack;
		vcSprite_width(ScrolledTextFillSprite_VA) = (float)x87_round(x87_float(stack_28) + 1.0);
		QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0)), &ignored, &ignored_2, &ignored_3);
		if ((MEM8(ScreenElement_flags_VA(edi)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
		QuadDrawClipped(ScrolledTextOverlayTopLeftSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ScrolledTextOverlayTopRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(edi) != 0u)
		{
			QuadDrawClipped(ScrolledTextOverlayBottomRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
			QuadDrawClipped(ScrolledTextOverlayBottomLeftSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
		}
		f0 = x87_float(stack_28);
		vcSprite_height_BITS(ScrolledTextOverlayTopEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextOverlayTopEdgeSprite_VA) = (float)f0;
		vcSprite_height_BITS(ScrolledTextOverlayBottomEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextOverlayBottomEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_a(edi) != 0u)
			QuadDrawClipped(ScrolledTextOverlayTopEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_border_b(edi) != 0u && ScrolledTextElement_chosen(edi) != 0u)
			QuadDrawClipped(ScrolledTextOverlayBottomEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), &ignored, &ignored_2, &ignored_3);
		vcSprite_width_BITS(ScrolledTextOverlaySideEdgeSprite_VA) = 0x41800000u;
		vcSprite_height_BITS(ScrolledTextOverlaySideEdgeSprite_VA) = stack;
		if (ScrolledTextElement_border_d(edi) != 0u)
			QuadDrawRotated(ScrolledTextOverlaySideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp + 8u)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0)), 0x43340000u, &ignored, &ignored_2);
		if (ScrolledTextElement_border_c(edi) != 0u)
			QuadDrawClipped(ScrolledTextOverlaySideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0)), &ignored, &ignored_2, &ignored_3);
		vcObjectAssignRef(ScrolledTextFillSprite_VA, ScrolledTextOverlayFillTexture);
		vcRectSet(g_esp + 0x10u, 0x43u, 0x62u, 0x4Du, 0x6Fu);
		UiElementSetBoundsFromObject(ignored, ScrolledTextFillSprite_VA, vcSprite_texture(ScrolledTextFillSprite_VA), g_esp + 0x10u, 0u, 0u);
		f0 = x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0);
		vcSprite_width_BITS(ScrolledTextFillSprite_VA) = stack_28;
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = stack;
		QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0)), float_to_bits((float)f0), &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x20u;
		return;
	}
	UiElementSetColor(ScrolledTextFillSprite_VA, ScrolledTextElement_fill_colour(edi));
	vcObjectAssignRef(ScrolledTextFillSprite_VA, 0u);
	stack = (uint32_t)vcRect_right(esi) - vcRect_left(esi);
	vcSprite_width(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)stack;
	stack = (uint32_t)vcRect_bottom(esi) - vcRect_top(esi);
	vcSprite_height(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)stack;
	QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(esi)), float_to_bits((float)(double)(int32_t)vcRect_top(esi)), &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x20u;
}

/* Initializes a screen element by calling ScreenElementInitialize and setting its default state fields,
   then flags the element in edi and calls SoundSlotPlayBuffer when 0x20F78C is set. */
void ScrolledTextElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t screen_start)
{
	uint32_t eax_2 = 0, ebx = 0, flags = 0, screen_element_start = 0;

	screen_element_start = screen_start;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	ebx = 1u;
	eax_2 = 0u;
	ScrolledTextElement_text(esi) = 0;
	ScrolledTextElement_size_BITS(esi) = 0x41900000u;
	ScrolledTextElement_text_colour(esi) = 0xFFC4CAD0u;
	ScrolledTextElement_fill_colour(esi) = 0xFF103458u;
	ScrolledTextElement_framed(esi) = 1;
	ScrolledTextElement_border_a(esi) = 1u;
	ScrolledTextElement_border_b(esi) = 1u;
	ScrolledTextElement_border_c(esi) = 1u;
	ScrolledTextElement_border_d(esi) = 1u;
	ScrolledTextElement_background(esi) = 0u;
	ScrolledTextElement_chosen(esi) = 0u;
	if (ScreenElementStart_own(screen_element_start) == 1u || (uint32_t)ScrolledTextOpeningAnimated == eax_2)
	{
		ScrolledTextElement_opened(esi) = (uint32_t)ScreenElement_rect(esi)[3] - ScreenElement_rect(esi)[1];
		eax_2 = GameObjectEntry_flags(edi) | ebx;
		GameObjectEntry_next_state(edi) = ebx;
		GameObjectEntry_flags(edi) = eax_2;
		return;
	}
	eax_2 = GameIsPaused();
	if (eax_2 != 0u)
	{
		eax_2 = GameObjectEntry_flags(edi) | ebx;
		GameObjectEntry_next_state(edi) = ebx;
		GameObjectEntry_flags(edi) = eax_2;
		return;
	}
	flags = GameObjectEntry_flags(edi);
	GameObjectEntry_next_state(edi) = eax_2;
	eax_2 = MenuCursorSound;
	GameObjectEntry_flags(edi) = flags | ebx;
	if (eax_2 == 0u || (uint32_t)ScrolledTextOpenSoundPlayed != 0u)
		return;
	SoundSlotPlayBuffer(eax_2);
	ScrolledTextOpenSoundPlayed = ebx;
}

/* Draws the screen element's text by calling QuadDrawClipped when its +0x54 flag is set, then
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawChosen(uint32_t eax)
{
	uint32_t background = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scrolled_text_element = 0;

	scrolled_text_element = eax;
	background = ScrolledTextElement_background(scrolled_text_element);
	ScrolledTextOpenSoundPlayed = 0u;
	if (background != 0u)
		QuadDrawClipped(ScrolledTextShadeSprite_VA, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	RectDrawBorderFrame(scrolled_text_element + 4u, scrolled_text_element);
	TextDrawCenteredWithShadow(scrolled_text_element);
}

/* Draws the screen element's text with clipping and scrolling by calling QuadDrawClipped, vcRectCopy,
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawOpening(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, opened = 0, scrolled_text_element = 0;

	scrolled_text_element = eax;
	g_esp = g_esp - 0x10u;
	if (ScrolledTextElement_background(scrolled_text_element) != 0u)
		QuadDrawClipped(ScrolledTextShadeSprite_VA, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	ScrolledTextElement_opened(scrolled_text_element) += 0x20u;
	esi = scrolled_text_element + 4u;
	vcRectCopy(g_esp, esi);
	opened = ScrolledTextElement_opened(scrolled_text_element);
	edx = ScreenElement_rect(scrolled_text_element)[1];
	MEM32(g_esp + 0xCu) = opened + MEM32(g_esp + 4u);
	eax_2 = ScreenElement_rect(scrolled_text_element)[3] - edx;
	if ((int32_t)eax_2 < (int32_t)opened)
	{
		ScrolledTextElement_opened(scrolled_text_element) = eax_2;
		GameObjectEntry_flags(ebx) |= 1u;
		GameObjectEntry_next_state(ebx) = 1;
		vcRectCopy(g_esp, esi);
	}
	RectDrawBorderFrame(g_esp, scrolled_text_element);
	TextDrawCenteredWithShadow(scrolled_text_element);
	g_esp = g_esp + 0x10u;
}

/* The ScrolledTextElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ScrolledTextElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, scrolled_text_element = 0;

	ecx = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (ecx != 0x7FFFu)
	{
		if (ecx != 1u)
		{
			if (ecx != 0u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				scrolled_text_element = object;
				ScrolledTextElement_opened(scrolled_text_element) = 0xA;
				ScrolledTextElement_chosen(scrolled_text_element) = ecx;
				return 1u;
			}
			if (id == 0x2EE0u || id == 0x2EE1u)
				return 1u;
			if (id == 0x2EE2u)
			{
				ScrolledTextElementDrawOpening(object, game_object_entry);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			ScreenElementFreeCamera(handle, handle);
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			ScrolledTextElement_chosen(object) = ecx;
			return ecx;
		}
		if (id == 0x2EE0u || id == 0x2EE1u)
			return 1u;
		if (id != 0x2EE2u)
			return 0u;
		ScrolledTextElementDrawChosen(object);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0x2EE3u)
		{
			ScreenElementSelect(handle);
			return 1u;
		}
		if (id != 0x2EE4u)
			return 0u;
		ScreenElementDeselect(handle);
		return 1u;
	}
	ScrolledTextElementStart(handle, object, game_object_entry, data);
	return 1u;
}

/* The ScrolledTextElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ScrolledTextElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;
	uint32_t stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x20u;
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextTopLeftSprite_VA) = eax;
	vcRectSet(g_esp, 0u, 0x52u, 0x10u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopLeftSprite_VA, vcSprite_texture(ScrolledTextTopLeftSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextTopRightSprite_VA) = eax;
	vcRectSet(g_esp, 0x20u, 0x52u, 0x30u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopRightSprite_VA, vcSprite_texture(ScrolledTextTopRightSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextBottomLeftSprite_VA) = eax;
	vcRectSet(g_esp, 0u, 0x6Fu, 0x10u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomLeftSprite_VA, vcSprite_texture(ScrolledTextBottomLeftSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextBottomRightSprite_VA) = eax;
	vcRectSet(g_esp, 0x20u, 0x6Fu, 0x30u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomRightSprite_VA, vcSprite_texture(ScrolledTextBottomRightSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextSideEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0u, 0x62u, 0x10u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextSideEdgeSprite_VA, vcSprite_texture(ScrolledTextSideEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextTopEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0x10u, 0x52u, 0x20u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopEdgeSprite_VA, vcSprite_texture(ScrolledTextTopEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextBottomEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0x10u, 0x6Fu, 0x20u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomEdgeSprite_VA, vcSprite_texture(ScrolledTextBottomEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextC_VA);
	ScrolledTextFillTexture = eax;
	vcRectSet(g_esp, 0x10u, 0x62u, 0x20u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextShadeSprite_VA, ScrolledTextFillTexture, g_esp, 0u, 0u);
	UiElementSetColor(ScrolledTextShadeSprite_VA, 0x96000000u);
	vcScreenGetRect(g_esp + 0x10u);
	stack = MEM32(g_esp + 0x18u) - MEM32(g_esp + 0x10u);
	f0 = (double)(int32_t)stack;
	stack = MEM32(g_esp + 0x1Cu) - MEM32(g_esp + 0x14u);
	vcSprite_width(ScrolledTextShadeSprite_VA) = (float)f0;
	vcSprite_height(ScrolledTextShadeSprite_VA) = (float)(double)(int32_t)stack;
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA) = eax;
	vcRectSet(g_esp, 0x33u, 0x52u, 0x43u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopLeftSprite_VA, vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA) = eax;
	vcRectSet(g_esp, 0x4Du, 0x52u, 0x5Du, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopRightSprite_VA, vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA) = eax;
	vcRectSet(g_esp, 0x33u, 0x6Fu, 0x43u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomLeftSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA) = eax;
	vcRectSet(g_esp, 0x4Du, 0x6Fu, 0x5Du, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomRightSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0x33u, 0x62u, 0x43u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlaySideEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0x43u, 0x52u, 0x4Du, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA) = eax;
	vcRectSet(g_esp, 0x43u, 0x6Fu, 0x4Du, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextC_VA);
	ScrolledTextOverlayFillTexture = eax;
	eax = UiElementInit(ScrolledTextFillSprite_VA, 0u, 0x41200000u, 0x41200000u);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The ScrolledTextElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ScrolledTextElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ScrolledTextFillTexture);
	vcObjectReleaseField(ScrolledTextFillSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextTopLeftSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextTopRightSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextBottomLeftSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextBottomRightSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextSideEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextTopEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextBottomEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectRelease(ScrolledTextOverlayFillTexture);
	vcObjectReleaseField(ScrolledTextOverlayTopLeftSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlayTopRightSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlayBottomLeftSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlayBottomRightSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlaySideEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlayTopEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextOverlayBottomEdgeSprite_VA, &ignored, &ignored_3);
	vcObjectReleaseField(ScrolledTextShadeSprite_VA, &eax, &ignored_3);
	return eax;
}

/* Registers the ScrolledTextElement type (ScreenElement 2), a text drawn plain or scrolled
   (ScrolledTextElementDrawChosen, ScrolledTextElementDrawOpening): every screen makes it: fills its
   GameObjectType and stores it in its family. */
void ScrolledTextElement_Register(uint32_t family)
{
	GameObjectType_load(ScrolledTextElementType_VA) = 0u;
	GameObjectType_collect(ScrolledTextElementType_VA) = 0u;
	GameObjectType_version(ScrolledTextElementType_VA) = 0u;
	GameObjectType_flags(ScrolledTextElementType_VA) = 0u;
	GameObjectType_size(ScrolledTextElementType_VA) = 0x58u;
	GameObjectType_startup(ScrolledTextElementType_VA) = ScrolledTextElement_Startup_VA;
	GameObjectType_shutdown(ScrolledTextElementType_VA) = ScrolledTextElement_Shutdown_VA;
	GameObjectType_state_machine(ScrolledTextElementType_VA) = ScrolledTextElement_StateMachine_VA;
	GameObjectFamily_types(family)[2] = ScrolledTextElementType_VA;
}

/* Sets the number of the text a ScrolledTextElement draws (its +0x28): the HUD's "GAME OVER", 0x36C. */
uint32_t ScrolledTextElementSetText(uint32_t element_handle, uint32_t text_number)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;
	uint32_t saved_text_number = 0;

	saved_text_number = text_number;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_text(scrolled_text_element) = saved_text_number;
		return scrolled_text_element;
	}
	scrolled_text_element = GameObjectLastObject;
	ScrolledTextElement_text(scrolled_text_element) = text_number;
	return scrolled_text_element;
}

/* Sets the size a ScrolledTextElement draws its text at (+0x2C, 18 at first). */
void ScrolledTextElementSetSize(uint32_t element_handle, uint32_t size)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;
	uint32_t saved_size = 0;

	saved_size = size;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_size_BITS(scrolled_text_element) = saved_size;
		return;
	}
	ScrolledTextElement_size_BITS(GameObjectLastObject) = size;
}

/* Sets the two words at +0x34 and +0x38 of the screen element a handle names (a ScreenElement's own
   record starts at +0x28, so these are the 4th and 5th words of each type's own part). What they are
   depends on the type: ScrolledTextElement fill_colour and framed (TimedTextScreenStart gives a box
   0xFF232396 and 1), ButtonPromptElement text and text_after (the prompts of the menu screens). 19
   callers; hands back the element's address. */
uint32_t ScreenElementSetOwnPair(uint32_t element_handle, uint32_t arg1, uint32_t arg2)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0;

	saved_arg1 = arg1;
	saved_arg2 = arg2;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		MEM32(eax + 0x34u) = saved_arg1;
		MEM32(eax + 0x38u) = saved_arg2;
		return eax;
	}
	eax = GameObjectLastObject;
	MEM32(eax + 0x34u) = arg1;
	MEM32(eax + 0x38u) = arg2;
	return eax;
}

/* Resolves element_handle with GameObjectFromHandle (or GameObjectLastObject) and stores arg1, arg2,
   arg3 and arg4 into the object's four consecutive fields at 0x40-0x4C, returning the object; the four
   values are probably a screen element's rectangle. */
void ScrolledTextElementSetBorders(uint32_t element_handle, uint32_t border_c, uint32_t border_a, uint32_t border_d, uint32_t border_b)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;
	uint32_t saved_border_b = 0, saved_border_d = 0, saved_border_a = 0, saved_border_c = 0;

	saved_border_c = border_c;
	saved_border_a = border_a;
	saved_border_d = border_d;
	saved_border_b = border_b;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
	else
		scrolled_text_element = GameObjectLastObject;
	ScrolledTextElement_border_b(scrolled_text_element) = saved_border_b;
	ScrolledTextElement_border_a(scrolled_text_element) = saved_border_a;
	ScrolledTextElement_border_d(scrolled_text_element) = saved_border_d;
	ScrolledTextElement_border_c(scrolled_text_element) = saved_border_c;
}

/* Gets the GameObject from object_handle and sets its rect bottom (offset 0x10) to the int value of
   height plus its top (offset 8), setting the rect height. */
void ScreenElementSetHeight(uint32_t object_handle, uint32_t height)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0;
	uint32_t saved_height = 0;

	saved_height = height;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScreenElement_rect(scrolled_text_element)[3] = x87_ftol(x87_float(saved_height)) + ScreenElement_rect(scrolled_text_element)[1];
		return;
	}
	scrolled_text_element_2 = GameObjectLastObject;
	ScreenElement_rect(scrolled_text_element_2)[3] = x87_ftol(x87_float(height)) + ScreenElement_rect(scrolled_text_element_2)[1];
}

/* Gets the GameObject from object_handle and sets its rect right (offset 0xC) to the int value of width
   plus its left (offset 4), setting the rect width. */
void ScreenElementSetWidth(uint32_t object_handle, uint32_t width)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0;
	uint32_t saved_width = 0;

	saved_width = width;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScreenElement_rect(scrolled_text_element)[2] = x87_ftol(x87_float(saved_width)) + ScreenElement_rect(scrolled_text_element)[0];
		return;
	}
	scrolled_text_element_2 = GameObjectLastObject;
	ScreenElement_rect(scrolled_text_element_2)[2] = x87_ftol(x87_float(width)) + ScreenElement_rect(scrolled_text_element_2)[0];
}

/* Returns the chosen word (+0x50) of the ScrolledTextElement of a handle: the backdrop or text element
   the screens keep (MenuListScreen's +0x360, the confirm dialog's and the controller screen's text, the
   level select's) is asked before it is drawn on. */
uint32_t ScrolledTextElementIsChosen(uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		return ScrolledTextElement_chosen(scrolled_text_element);
	}
	return ScrolledTextElement_chosen(GameObjectLastObject);
}

/* Gets the GameObject from object_handle and moves its rect at offset 4 by the delta between the float
   point at point and its top-left corner, so that the top-left becomes the point. */
void ScreenElementSetPosition(uint32_t object_handle, uint32_t point)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;
	uint32_t saved_point = 0;

	saved_point = point;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		scrolled_text_element = eax;
	}
	else
		scrolled_text_element = GameObjectLastObject;
	ebx = ScreenElement_rect(scrolled_text_element)[0];
	ebp = ScreenElement_rect(scrolled_text_element)[1];
	edi = x87_ftol((double)Vector3_x(saved_point)) - ebx;
	eax = x87_ftol(FLOAT_AT(saved_point + 8u)) - ebp;
	edx = ScreenElement_rect(scrolled_text_element)[2] + edi;
	ecx = ScreenElement_rect(scrolled_text_element)[3] + eax;
	ScreenElement_rect(scrolled_text_element)[0] = ebx + edi;
	ScreenElement_rect(scrolled_text_element)[1] = ebp + eax;
	ScreenElement_rect(scrolled_text_element)[2] = edx;
	ScreenElement_rect(scrolled_text_element)[3] = ecx;
}

/* Sets the background word (+0x54) of the ScrolledTextElement of a handle: 1 makes it draw the
   whole-screen sprite behind its box. ConfirmDialogScreenInit and ObjectivesScreenBuildElements set it
   to 1 on their box; MenuListScreenSetBackground and ControllerScreenSetBackdropShown are given 1 by the
   pause menu to the list's backdrop and the controller screen's text. */
void ScrolledTextElementSetBackground(uint32_t element_handle, uint32_t background)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;
	uint32_t saved_background = 0;

	saved_background = background;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_background(scrolled_text_element) = saved_background;
		return;
	}
	ScrolledTextElement_background(GameObjectLastObject) = background;
}

/* Sets the game object's count field at +0x3C to the span of its range (object+0x10 - object+8 + 1),
   resolving the handle with GameObjectFromHandle and handling GameObjectLastHandle through
   GameObjectLastObject. */
void ScrolledTextElementSetOpen(uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_opened(scrolled_text_element) = (uint32_t)ScreenElement_rect(scrolled_text_element)[3] - ScreenElement_rect(scrolled_text_element)[1] + 1u;
		return;
	}
	scrolled_text_element = GameObjectLastObject;
	ScrolledTextElement_opened(scrolled_text_element) = (uint32_t)ScreenElement_rect(scrolled_text_element)[3] - ScreenElement_rect(scrolled_text_element)[1] + 1u;
}

/* Draws the two black bars the viewport's width: one from the viewport's top, one down to its bottom,
   each as tall as what the viewport has below the element's rectangle plus 60. */
uint32_t LetterboxElementDraw(uint32_t element_object)
{
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_3 = 0;
	uint32_t stack = 0;

	UiElementSetColor(LetterboxSprite_VA, (uint32_t)LetterboxElement_alpha(element_object) << 24);
	edx = vcRect_bottom(vcViewportRect_VA);
	stack = (uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA);
	vcSprite_width(LetterboxSprite_VA) = (float)(double)(int32_t)stack;
	eax = ScreenElement_rect(element_object)[3];
	stack = edx - eax;
	vcSprite_height(LetterboxSprite_VA) = (float)x87_round((double)(int32_t)stack + 6e+01);
	QuadDrawClipped(LetterboxSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[3] - 6e+01)), &eax, &ignored, &ignored_3);
	QuadDrawClipped(LetterboxSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA)), float_to_bits((float)(double)(int32_t)vcRect_top(vcViewportRect_VA)), &eax, &ignored, &ignored_3);
	return eax;
}

/* The LetterboxElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LetterboxElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			LetterboxElementDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	ScreenElementInitialize(handle, data, 0u);
	MEM32(saved_object + 0x28u) = 0xFFu;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the LetterboxElement type (ScreenElement 21), two black bars the viewport's width, above and
   below: a camera node with its +0xE4 set keeps one while it is the camera (0x21CE10), and a cinema's
   timeline makes one (its event 5): fills its GameObjectType and stores it in its family. */
void LetterboxElement_Register(uint32_t family)
{
	uint32_t game_object_family = 0;

	game_object_family = family;
	GameObjectType_size(LetterboxElementType_VA) = 0x2Cu;
	GameObjectType_startup(LetterboxElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(LetterboxElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(LetterboxElementType_VA) = LetterboxElement_StateMachine_VA;
	GameObjectType_load(LetterboxElementType_VA) = 0u;
	GameObjectType_collect(LetterboxElementType_VA) = 0u;
	GameObjectType_version(LetterboxElementType_VA) = 0u;
	GameObjectType_flags(LetterboxElementType_VA) = 0u;
	GameObjectFamily_types(game_object_family)[21] = LetterboxElementType_VA;
	UiElementInit(LetterboxSprite_VA, 0u, 0x41200000u, 0x41200000u);
}

/* Lets go of LetterboxSprite, at the family's shutdown. */
uint32_t LetterboxSpriteRelease(uint32_t edx)
{
	uint32_t ignored = 0;

	vcObjectReleaseField(LetterboxSprite_VA, &ignored, &edx);
	return edx;
}

/* Sends the draw message to the camera's letterbox, if there is one. */
void LetterboxDraw(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t eax = 0, ignored = 0;

	eax = LetterboxElementHandle;
	if (eax != 0u)
		GameObjectSendMessage(0x2EE2u, 0u, eax, 0u, 0u, 0u, &eax, p_ecx, &ignored, p_esi);
	*p_eax = eax;
}

/* Destroys the camera's letterbox, if there is one. */
void LetterboxDestroy(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = LetterboxElementHandle;
	if (eax != 0u)
	{
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
		LetterboxElementHandle = 0u;
	}
}

/* Makes the camera's letterbox over vcScreenRect, unless there is one (LetterboxElementHandle). */
void LetterboxCreate(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	g_esp = g_esp - 0x1Cu;
	if (LetterboxElementHandle == 0u)
	{
		x86_rep_stos32(g_esp, 0u, 7u);
		vcRectCopy(g_esp, vcScreenRect_VA);
		MEM32(g_esp + 0x18u) = 0u;
		GameObjectCreate(0xCu, 0x15u, g_esp, 0x1Cu, &eax, &ignored_3, &ignored);
		LetterboxElementHandle = eax;
	}
	g_esp = g_esp + 0x1Cu;
}

/* Initializes an element with ScreenElementInitialize and sets its fields: +0x28 from the source's
   +0x18, +0x30 to the table 0x21CE60, +0x40 to 0x10, +0x44 to 0xFFC4CAD0, +0x48 to half of the float at
   0x21CE6C minus 7.0, and +0x4C to -1. */
void ButtonPromptElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t entry)
{
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ScreenElementInitialize(eax, edi, 0u);
	MEM32(esi + 0x28u) = ScreenElementStart_own(edi);
	ButtonPromptElement_caption(esi) = -1;
	ButtonPromptElement_button(esi) = 0;
	ButtonPromptElement_sprite(esi) = ButtonPromptSprites_VA;
	ButtonPromptElement_text(esi) = 0;
	ButtonPromptElement_layout(esi) = 0;
	ButtonPromptElement_text_size(esi) = 0x10;
	ButtonPromptElement_text_colour(esi) = 0xFFC4CAD0u;
	ButtonPromptElement_text_y(esi) = (float)x87_round(x87_round((double)vcSprite_height(ButtonPromptSprites(0)) * 0.5) - 7.0);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Draws the screen element: sets the text size with vcTextSetSize, measures with vcTextWidth, draws the
   background quad with QuadDrawClipped and the label text with vcTextDraw, and draws the value text in
   an offset rect using vcRectSet, vcRectOffset and vcTextDrawInRect. */
void ButtonPromptElementDraw(uint32_t esi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite = 0, text_after = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_44 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x10u;
	stack_44 = ButtonPromptElement_text(esi);
	eax = StringTableGet();
	vcStringManagerGetText(eax, stack_44, &eax, &ignored, &ignored_2);
	edi = eax;
	ebx = 0u;
	eax = StringTableGet();
	ebp = eax;
	stack_30 = 0u;
	stack_34 = 0u;
	stack_18 = 0u;
	stack_20 = 0u;
	stack_2C = 0u;
	stack_28 = 0u;
	if (ButtonPromptElement_sprite(esi) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	text_after = ButtonPromptElement_text_after(esi);
	if ((int32_t)text_after >= 0)
	{
		stack_44 = text_after;
		eax = StringTableGet();
		vcStringManagerGetText(eax, stack_44, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	f0 = (double)(int32_t)ButtonPromptElement_text_size(esi);
	eax = ButtonPromptElement_layout(esi);
	stack_1C = float_to_bits((float)f0);
	stack = float_to_bits((float)x87_round(f0 * 0.5));
	if (eax != 0u)
	{
		if (eax != 2u)
		{
			if (edi != 0u)
			{
				x86_call(vcTextSetSize_entry, 0x000C6620u, 1, stack_1C);
				x87_pop();
				f0_2 = vcTextWidth(edi);
				stack_18 = float_to_bits((float)f0_2);
				stack_30 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
				if (ebx != 0u)
				{
					f0_2 = vcTextWidth(ebx);
					stack_20 = float_to_bits((float)x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)));
					f0_2 = vcTextWidth(edi);
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round(x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_30)));
				}
			}
			stack_20 = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_20)) + x87_float(stack_18)));
			stack_24 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[1]);
			if (edi != 0u)
			{
				x86_call(vcTextSetSize_entry, 0x000C6696u, 1, float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi)));
				x87_pop();
				vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, edi);
				vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(esi), edi);
			}
		}
		else
		{
			stack_20 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
			stack_24 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[1]);
			if (edi != 0u)
			{
				ecx = stack_1C;
				x86_call(vcTextSetSize_entry, 0x000C65C4u, 1, ecx);
				x87_pop();
				f0_2 = vcTextWidth(edi);
				stack_18 = float_to_bits((float)f0_2);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
				if (ebx != 0u)
				{
					f0_2 = vcTextWidth(ebx);
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] - x87_round(f0_2 + x87_float(stack))));
				}
				stack_30 = float_to_bits((float)x87_round(x87_round(x87_float(stack_2C) - x87_float(stack_18)) - (double)(int32_t)ButtonPromptElement_text_size(esi)));
				if (edi != 0u)
				{
					x86_call(vcTextSetSize_entry, 0x000C6696u, 1, float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi)));
					x87_pop();
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, edi);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(esi), edi);
				}
			}
		}
	}
	else
	{
		stack_20 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
		stack_24 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[1]);
		if (edi != 0u)
		{
			ecx = stack_1C;
			x86_call(vcTextSetSize_entry, 0x000C6556u, 1, ecx);
			x87_pop();
			stack_30 = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + FLOAT_AT(ButtonPromptElement_sprite(esi) + 8u)) + x87_float(stack)));
			stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
			if (ebx == 0u)
			{
				if (edi != 0u)
				{
					x86_call(vcTextSetSize_entry, 0x000C6696u, 1, float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi)));
					x87_pop();
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, edi);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(esi), edi);
				}
			}
			else
			{
				f0_2 = vcTextWidth(edi);
				stack_28 = stack_34;
				stack_2C = float_to_bits((float)x87_round(x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_30)));
				if (edi != 0u)
				{
					x86_call(vcTextSetSize_entry, 0x000C6696u, 1, float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi)));
					x87_pop();
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, edi);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(esi), edi);
				}
			}
		}
	}
	if (ebx != 0u)
	{
		x86_call(vcTextSetSize_entry, 0x000C66EBu, 1, float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi)));
		x87_pop();
		vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_2C) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_28) + 1.0)), 0xFF000000u, ebx);
		vcTextDraw(stack_2C, stack_28, ButtonPromptElement_text_colour(esi), ebx);
	}
	QuadDrawClipped(ButtonPromptElement_sprite(esi), stack_20, stack_24, &ignored_3, &ignored, &ignored_2);
	if (ButtonPromptElement_caption(esi) >= 0)
	{
		sprite = ButtonPromptElement_sprite(esi);
		vcRectSet(g_esp, x87_ftol(x87_float(stack_20)), x87_ftol(x87_float(stack_24)), x87_ftol(x87_round(x87_float(stack_20) + FLOAT_AT(sprite + 8u))), x87_ftol(x87_round(x87_float(stack_24) + FLOAT_AT(sprite + 0xCu))));
		vcRectOffset(g_esp, 1u, 1u);
		vcStringManagerGetText(ebp, ButtonPromptElement_caption(esi), &eax, &ignored, &ignored_2);
		vcTextDrawInRect(g_esp, 0xFF000000u, eax, 3u, 0u);
		vcRectOffset(g_esp, 0xFFFFFFFFu, 0xFFFFFFFFu);
		vcStringManagerGetText(ebp, ButtonPromptElement_caption(esi), &eax, &ignored, &ignored_2);
		vcTextDrawInRect(g_esp, 0xFFC4CAD0u, eax, 3u, 0u);
	}
	g_esp = g_esp + 0x10u;
}

/* The ButtonPromptElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ButtonPromptElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			ButtonPromptElementDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	ButtonPromptElementStart(handle, object, data, game_object_entry);
	return 1u;
}

/* The ButtonPromptElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ButtonPromptElement_Startup(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, GUIXboxButtonsTgaText_VA);
	esi = eax;
	vcRectSet(g_esp, 0x4Au, 0x20u, 0x63u, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites_VA, esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x66u, 0x20u, 0x7Fu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(1), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x49u, 1u, 0x61u, 0x1Eu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(2), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x12u, 0x20u, 0x2Bu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(3), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x2Eu, 0x20u, 0x47u, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(4), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x67u, 1u, 0x7Fu, 0x1Eu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(5), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0u, 0u, 0x14u, 0x1Au);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(8), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x16u, 0u, 0x2Au, 0x1Au);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(9), esi, g_esp, 0u, 0u);
	vcRectSet(g_esp, 0x30u, 2u, 0x44u, 0xEu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(10), esi, g_esp, 0u, 0u);
	vcObjectCopyConstruct(ButtonPromptSprites(6), ButtonPromptSprites(3));
	vcObjectCopyConstruct(ButtonPromptSprites(7), ButtonPromptSprites(4));
	eax = vcObjectCopyConstruct(ButtonPromptSprites(11), ButtonPromptSprites(1));
	g_eax = eax;
	eax = vcObjectRelease(esi);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The ButtonPromptElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ButtonPromptElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0;

	esi = ButtonPromptSprites_VA;
	do
	{
		eax = MEM32(esi);
		g_eax = eax;
		eax = vcObjectRelease(eax);
		MEM32(esi) = 0u;
		esi += 0x3Cu;
	} while ((int32_t)esi < 0x21D130);
	return eax;
}

/* Registers the ButtonPromptElement type (ScreenElement 22), its texture GUI_xbox_buttons.tga: the
   buttons every menu shows: fills its GameObjectType and stores it in its family. */
void ButtonPromptElement_Register(uint32_t family)
{
	GameObjectType_load(ButtonPromptElementType_VA) = 0u;
	GameObjectType_collect(ButtonPromptElementType_VA) = 0u;
	GameObjectType_version(ButtonPromptElementType_VA) = 0u;
	GameObjectType_flags(ButtonPromptElementType_VA) = 0u;
	GameObjectType_size(ButtonPromptElementType_VA) = 0x54u;
	GameObjectType_startup(ButtonPromptElementType_VA) = ButtonPromptElement_Startup_VA;
	GameObjectType_shutdown(ButtonPromptElementType_VA) = ButtonPromptElement_Shutdown_VA;
	GameObjectType_state_machine(ButtonPromptElementType_VA) = ButtonPromptElement_StateMachine_VA;
	GameObjectFamily_types(family)[22] = ButtonPromptElementType_VA;
}

/* Resolves element_handle through GameObjectFromHandle (or GameObjectLastObject for
   GameObjectLastHandle) and, when button is a valid element index, stores the index at +0x2C, the
   element pointer into the array at 0x21CE60 at +0x30, and -1 at +0x4C. */
uint32_t ButtonPromptElementSetButton(uint32_t element_handle, uint32_t button)
{
	uint32_t button_prompt_element = 0, eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_button = 0;

	saved_button = button;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &button_prompt_element, &ignored, &ignored_2);
	else
		button_prompt_element = GameObjectLastObject;
	ecx = saved_button;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0xC)
		return button_prompt_element;
	ButtonPromptElement_button(button_prompt_element) = ecx;
	edx = ButtonPromptSprites(ecx);
	ecx -= 4u;
	ButtonPromptElement_sprite(button_prompt_element) = edx;
	if (ecx <= 5u)
	{
		switch (ecx)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
			break;
		}
	}
	ButtonPromptElement_caption(button_prompt_element) = -1;
	return button_prompt_element;
}

/* Sets a button prompt's layout (+0x3C): 0 draws its text to the right of the button, 2 to the left of
   it (the controller diagram's two corners), anything else the two texts around it. */
void ButtonPromptElementSetLayout(uint32_t element_handle, uint32_t layout)
{
	uint32_t button_prompt_element = 0, eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_layout = 0;

	saved_layout = layout;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &button_prompt_element, &ignored, &ignored_2);
		ButtonPromptElement_layout(button_prompt_element) = saved_layout;
		return;
	}
	ButtonPromptElement_layout(GameObjectLastObject) = layout;
}

/* Initializes a screen element with ScreenElementInitialize, sets its fields, and sets a flag on the
   element to 1 or 0 from GameIsPaused. */
void TextLabelElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t screen_start)
{
	uint16_t ebx = 0;
	uint32_t eax_2 = 0, ecx = 0, screen_element_start = 0;

	screen_element_start = screen_start;
	ebx = 0u;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	TextLabelElement_text(esi) = 0;
	TextLabelElement_size_BITS(esi) = 0x41400000u;
	TextLabelElement_shown(esi) = 0;
	TextLabelElement_alpha(esi) = 0xFF;
	TextLabelElement_icon(esi) = 0u;
	TextLabelElement_icon_overlay(esi) = 0u;
	TextLabelElement_enabled(esi) = 1;
	TextLabelElement_kind(esi) = ScreenElementStart_own(screen_element_start);
	eax_2 = GameIsPaused();
	if (eax_2 != 0u)
	{
		ecx = GameObjectEntry_flags(edi) | 1u;
		GameObjectEntry_next_state(edi) = 1;
		GameObjectEntry_flags(edi) = ecx;
		TextLabelElement_alpha(esi) = 0xFF;
		return;
	}
	eax_2 = GameObjectEntry_flags(edi) | 1u;
	GameObjectEntry_next_state(edi) = ebx;
	GameObjectEntry_flags(edi) = eax_2;
}

/* Draws a screen element's string: gets its text with vcStringManagerGetText/StringTableGet, sets the
   size with vcTextSetSize, draws its background quads with QuadDrawClipped, and lays the string out by
   its alignment (centering with vcTextGetSize/vcTextWidth, drawing with vcTextDraw/vcTextDrawInRect,
   clipping with vcRectCopy/vcRectOffset) using the element's rect, alpha and colors. */
void TextLabelElementDraw(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry)
{
	bool L_0C6E5A = false;
	uint8_t ecx_2 = 0, esi_2 = 0;
	uint32_t alignment = 0, alpha = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, enabled = 0, game_object_entry = 0, icon_overlay = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, shown = 0, shown_2 = 0, text_label_element = 0, vc_sprite = 0, x = 0;
	uint32_t saved_entry = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x80u;
	saved_entry = entry;
	MEM32(g_esp + 0x18u) = esi;
	text_label_element = eax;
	MEM32(g_esp + 0x24u) = ScreenElement_rect(text_label_element)[0] + 0x14u;
	if (TextLabelElement_text(text_label_element) >= 0)
	{
		eax_2 = TextLabelElement_size_BITS(text_label_element);
		MEM32(g_esp + 0x14u) = ebx;
		MEM32(g_esp + 0x10u) = ebp;
		MEM32(g_esp + 0xCu) = edi;
		MEM32(g_esp + 8u) = eax_2;
		x86_call(vcTextSetSize_entry, 0x000C6C17u, 1, MEM32(g_esp + 8u));
		x87_pop();
		MEM32(g_esp + 8u) = TextLabelElement_text(text_label_element);
		eax_2 = StringTableGet();
		MEM32(g_esp + 4u) = eax_2;
		vcStringManagerGetText(MEM32(g_esp + 4u), MEM32(g_esp + 8u), &eax_2, &ignored, &ignored_2);
		ebx_2 = eax_2;
		MEM32(g_esp + 0x28u) = ebx_2;
		if (ebx_2 == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		alpha = TextLabelElement_alpha(text_label_element);
		ecx = 0xFFu;
		if ((int32_t)alpha < 0xFF)
			TextLabelElement_alpha(text_label_element) = alpha + 3u;
		if ((int32_t)ecx < TextLabelElement_alpha(text_label_element))
			TextLabelElement_alpha(text_label_element) = ecx;
		if ((uint32_t)MenuHighlightOn != 0u)
		{
			kind = TextLabelElement_kind(text_label_element);
			if (kind != 0u || (MEM8(ScreenElement_flags_VA(text_label_element)) & 1u) == 0u)
			{
				if (kind == 2u && (MEM8(ScreenElement_flags_VA(text_label_element)) & 1u) != 0u)
				{
					MEM32(g_esp + 0x20u) = (uint32_t)ScreenElement_rect(text_label_element)[3] - ScreenElement_rect(text_label_element)[1];
					vcSprite_height(TextLabelElementGUIMainMenuAlphaSprite_VA) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
					MEM32(g_esp + 0x20u) = (uint32_t)ScreenElement_rect(text_label_element)[2] - ScreenElement_rect(text_label_element)[0];
					vcSprite_width(TextLabelElementGUIMainMenuAlphaSprite_VA) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
					MEMF(g_esp + 8u) = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[1];
					MEMF(g_esp + 4u) = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[0];
					MEM32(g_esp) = TextLabelElementGUIMainMenuAlphaSprite_VA;
					QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored, &ignored_2);
				}
			}
			else
			{
				MEM32(g_esp + 0x20u) = (uint32_t)ScreenElement_rect(text_label_element)[3] - ScreenElement_rect(text_label_element)[1];
				vcSprite_height(TextLabelElementGUIMainMenuBackSprite_VA) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
				MEM32(g_esp + 0x20u) = (uint32_t)ScreenElement_rect(text_label_element)[2] - ScreenElement_rect(text_label_element)[0];
				vcSprite_width(TextLabelElementGUIMainMenuBackSprite_VA) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
				MEMF(g_esp + 8u) = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[1];
				MEMF(g_esp + 4u) = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[0];
				MEM32(g_esp) = TextLabelElementGUIMainMenuBackSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored, &ignored_2);
			}
		}
		eax_2 = ScreenElement_rect(text_label_element)[1];
		MEM32(g_esp + 0x20u) = ((int32_t)(ScreenElement_rect(text_label_element)[3] - eax_2) >> 1) + eax_2;
		MEMF(g_esp + 0x20u) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
		f0 = vcTextGetSize();
		enabled = TextLabelElement_enabled(text_label_element);
		MEMF(g_esp + 0x20u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) - x87_round(f0 * 0.5));
		if (enabled != 0u)
		{
			ebp_2 = (uint32_t)TextLabelElement_alpha(text_label_element) << 24;
			if ((MEM8(ScreenElement_flags_VA(text_label_element)) & 1u) != 0u)
				ebp_2 |= 0xC4CAD0u;
			else
				ebp_2 |= 0x969696u;
		}
		else
			ebp_2 = 0xFF2E5C80u;
		vc_sprite = TextLabelElement_icon(text_label_element);
		if (vc_sprite != 0u)
		{
			eax_2 = ScreenElement_rect(text_label_element)[1];
			MEM32(g_esp + 0x1Cu) = ((int32_t)(ScreenElement_rect(text_label_element)[3] - eax_2) >> 1) + eax_2;
			MEMF(g_esp + 0x1Cu) = (float)x87_round((double)(int32_t)MEM32(g_esp + 0x1Cu) - x87_round((double)vcSprite_height(vc_sprite) * 0.5));
			f0_2 = (double)(int32_t)MEM32(g_esp + 0x24u);
			edi_2 = MEM32(g_esp + 0x1Cu);
			MEM32(g_esp + 8u) = edi_2;
			MEMF(g_esp + 0x2Cu) = (float)f0_2;
			ebx_2 = MEM32(g_esp + 0x2Cu);
			MEM32(g_esp + 4u) = ebx_2;
			MEM32(g_esp) = vc_sprite;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored, &ignored_2);
			icon_overlay = TextLabelElement_icon_overlay(text_label_element);
			if (icon_overlay != 0u)
			{
				MEM32(g_esp + 8u) = edi_2;
				MEM32(g_esp + 4u) = ebx_2;
				MEM32(g_esp) = icon_overlay;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored, &ignored_2);
			}
			ebx_2 = MEM32(g_esp + 0x28u);
			vc_sprite = MEM32(g_esp + 0x24u) + x87_ftol(x87_round((double)vcSprite_width(TextLabelElement_icon(text_label_element)) + 5.0));
			MEM32(g_esp + 0x24u) = vc_sprite;
		}
		alignment = TextLabelElement_alignment(text_label_element);
		if (alignment == 1u)
		{
			MEMF(g_esp + 0x1Cu) = (float)(double)(int32_t)MEM32(g_esp + 0x24u);
			L_0C6E5A = true;
		}
		if (!L_0C6E5A)
		{
			if (alignment == 2u)
			{
				eax_2 = ScreenElement_rect(text_label_element)[0];
				ecx = ((int32_t)(ScreenElement_rect(text_label_element)[2] - eax_2) >> 1) + eax_2;
				MEM32(g_esp + 0x2Cu) = ecx;
				f0_2 = (double)(int32_t)MEM32(g_esp + 0x2Cu);
				MEM32(g_esp + 8u) = ebx_2;
				MEMF(g_esp + 0x1Cu) = (float)f0_2;
				f0 = vcTextWidth(MEM32(g_esp + 8u));
				MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x1Cu) - x87_round(f0 * 0.5));
				L_0C6E5A = true;
			}
		}
		if (!L_0C6E5A && !L_0C6E5A && (alignment == 8u || alignment == 0x10u))
		{
			MEM32(g_esp + 8u) = text_label_element + 4u;
			MEM32(g_esp + 4u) = g_esp + 0x30u;
			edi_2 = 2u;
			vcRectCopy(MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			ecx = MEM32(g_esp + 0x38u);
			alignment = TextLabelElement_alignment(text_label_element);
			MEM32(g_esp + 0x30u) = MEM32(g_esp + 0x24u);
			MEM32(g_esp + 0x38u) = ecx - 0x14u;
			if (alignment == 0x10u)
				edi_2 = 3u;
			MEM32(g_esp + 8u) = 2u;
			MEM32(g_esp + 4u) = 2u;
			MEM32(g_esp) = g_esp + 0x30u;
			vcRectOffset(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			vcTextDrawInRect(g_esp + 0x30u, 0xFF191919u, ebx_2, edi_2, 0u);
			vcRectOffset(g_esp + 0x30u, 0xFFFFFFFEu, 0xFFFFFFFEu);
			vcTextDrawInRect(g_esp + 0x30u, ebp_2, ebx_2, edi_2, 0u);
		}
		else
		{
			if (!L_0C6E5A)
			{
				if (!L_0C6E5A)
				{
					f0_2 = (double)(int32_t)ScreenElement_rect(text_label_element)[2];
					MEM32(g_esp + 8u) = ebx_2;
					MEMF(g_esp + 0x2Cu) = (float)f0_2;
					f0 = vcTextWidth(MEM32(g_esp + 8u));
					MEMF(g_esp + 0x1Cu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x2Cu) - f0) - 2e+01);
					f0_2 = (double)(int32_t)MEM32(g_esp + 0x24u);
					if (f0_2 > FLOAT_AT(g_esp + 0x1Cu))
						MEMF(g_esp + 0x1Cu) = (float)f0_2;
				}
			}
			eax_2 = ebx_2;
			edx = eax_2 + 1u;
			do
			{
				ecx_2 = MEM8(eax_2);
				eax_2++;
			} while (ecx_2 != 0u);
			if (TextLabelElement_shown(text_label_element) < (int32_t)(eax_2 - edx))
			{
				MEM32(g_esp + 8u) = 0x40u;
				MEM32(g_esp + 4u) = ebx_2;
				MEM32(g_esp) = g_esp + 0x40u;
				x86_call(crt_strncpy, 0x000C6EC7u, 3, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x20u) + 1.0);
				shown = TextLabelElement_shown(text_label_element);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = 0x40191919u;
				MEMF(g_esp) = (float)f0_2;
				MEM8(g_esp + 0x40u + shown) = 0u;
				vcTextDraw(float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x1Cu) + 1.0)), MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				ebx_2 = MEM32(g_esp + 0x20u);
				edi_2 = ebp_2 | 0x40000000u;
				x = MEM32(g_esp + 0x1Cu);
				MEM32(g_esp + 0x24u) = edi_2;
				vcTextDraw(x, ebx_2, edi_2, g_esp + 0x40u);
				eax_2 = TextLabelElement_shown(text_label_element) + 1u;
				TextLabelElement_shown(text_label_element) = eax_2;
				edx = eax_2;
				eax_2 = MEM32(g_esp + 0x28u);
				MEM32(g_esp + 0x2Cu) = eax_2 + 1u;
				do
				{
					ecx_2 = MEM8(eax_2);
					eax_2++;
				} while (ecx_2 != 0u);
				if ((int32_t)(eax_2 - MEM32(g_esp + 0x2Cu)) <= (int32_t)edx)
				{
					game_object_entry = saved_entry;
					edx = GameObjectEntry_flags(game_object_entry) | 1u;
					GameObjectEntry_next_state(game_object_entry) = 1;
					GameObjectEntry_flags(game_object_entry) = edx;
				}
				shown_2 = TextLabelElement_shown(text_label_element);
				if ((int32_t)shown_2 > 0)
				{
					ecx = shown_2;
					esi_2 = (uint8_t)ecx;
					ecx = ecx >> 2;
					edi_2 = g_esp + 0x40u;
					x86_rep_stos32(edi_2, 0x20202020u, ecx);
					x86_rep_stos8(edi_2 + ecx * 4u, 0x20u, esi_2 & 3u);
					edi_2 = MEM32(g_esp + 0x24u);
				}
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x1Cu) - 12.0);
				eax_2 = g_esp + 0x40u + shown_2;
				MEM8(eax_2 - 1u) = MEM8(shown_2 + MEM32(g_esp + 0x28u) - 1u);
				MEM8(eax_2) = 0u;
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = edi_2;
				MEM32(g_esp) = ebx_2;
				vcTextDraw(float_to_bits((float)f0_2), MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x1Cu) - 8.0);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = ebp_2 | 0x64000000u;
				MEM32(g_esp) = ebx_2;
				vcTextDraw(float_to_bits((float)f0_2), MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x1Cu) - 5.0);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = ebp_2 | 0x80000000u;
				MEM32(g_esp) = ebx_2;
				vcTextDraw(float_to_bits((float)f0_2), MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				vcTextDraw(MEM32(g_esp + 0x1Cu), ebx_2, ebp_2 | 0xC8000000u, g_esp + 0x40u);
			}
			else
			{
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x20u) + 1.0);
				edx = (uint32_t)TextLabelElement_alpha(text_label_element) << 24;
				MEM32(g_esp + 8u) = ebx_2;
				MEM32(g_esp + 4u) = edx | 0x191919u;
				MEMF(g_esp) = (float)f0_2;
				vcTextDraw(float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x1Cu) + 1.0)), MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				vcTextDraw(MEM32(g_esp + 0x1Cu), MEM32(g_esp + 0x20u), ebp_2, ebx_2);
			}
		}
		MEM32(g_esp + 8u) = 0xBF800000u;
		x86_call(vcTextSetSize_entry, 0x000C7092u, 1, MEM32(g_esp + 8u));
		x87_pop();
	}
	g_esp = g_esp + 0x80u;
}

/* The TextLabelElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TextLabelElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebx_2 = 0, edx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_3 = 0, sender = 0, text_label_element = 0, text_label_element_2 = 0;
	uint32_t stack = 0, saved_object = 0;

	saved_object = object;
	edx = state;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (edx != 0x7FFFu)
	{
		ebx_2 = 0u;
		if (edx != 0u)
		{
			if (edx != 1u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				text_label_element = object;
				stack = TextLabelElement_text(text_label_element);
				eax = StringTableGet();
				vcStringManagerGetText(eax, stack, &eax, &ignored, &ignored_3);
				edx = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != ebx_2);
				TextLabelElement_shown(text_label_element) = eax - edx;
				GameObjectEntry_timer(game_object_entry) = -1;
				return 1u;
			}
		}
		else
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				text_label_element_2 = object;
				TextLabelElement_shown(text_label_element_2) = ebx_2;
				TextLabelElement_alpha(text_label_element_2) = 0x40;
				return 1u;
			}
		}
		if (id != 0x2EE3u)
		{
			if (id != 0x2EE4u)
				return 0u;
			ScreenElementDeselect(handle);
			return 1u;
		}
		edx = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = ebx_2;
		GameObjectEntry_flags(game_object_entry) = edx;
		ScreenElementSelect(handle);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		TextLabelElementStart(handle, object, game_object_entry, data);
		return 1u;
	}
	if (id == 0xFFFEu || id == 0x2EE0u || id == 0x2EE1u)
		return 1u;
	if (id == 0x2EE2u)
	{
		TextLabelElementDraw(object, ebx, ebp, sender, game_object_entry, game_object_entry);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	ScreenElementFreeCamera(edx, handle);
	text_label_element_2 = saved_object;
	TextLabelElement_icon(text_label_element_2) = 0u;
	TextLabelElement_icon_overlay(text_label_element_2) = 0u;
	return 1u;
}

/* The TextLabelElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TextLabelElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 0x24u, 0xFEu, 0x4Bu);
	UiElementSetBoundsFromObject(ignored, TextLabelElementGUIMainMenuBackSprite_VA, vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA) = eax;
	eax = vcRectSet(g_esp, 0x3Fu, 0x61u, 0x51u, 0x70u);
	eax = UiElementSetBoundsFromObject(eax, TextLabelElementGUIMainMenuAlphaSprite_VA, vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TextLabelElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TextLabelElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(TextLabelElementGUIMainMenuBackSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(TextLabelElementGUIMainMenuAlphaSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the TextLabelElement type (ScreenElement 1), a line of text (TextLabelElementDraw): the
   controller screen's rows, the options' On and Off: fills its GameObjectType and stores it in its
   family. */
void TextLabelElement_Register(uint32_t family)
{
	GameObjectType_load(TextLabelElementType_VA) = 0u;
	GameObjectType_collect(TextLabelElementType_VA) = 0u;
	GameObjectType_version(TextLabelElementType_VA) = 0u;
	GameObjectType_flags(TextLabelElementType_VA) = 0u;
	GameObjectType_size(TextLabelElementType_VA) = 0x4Cu;
	GameObjectType_startup(TextLabelElementType_VA) = TextLabelElement_Startup_VA;
	GameObjectType_shutdown(TextLabelElementType_VA) = TextLabelElement_Shutdown_VA;
	GameObjectType_state_machine(TextLabelElementType_VA) = TextLabelElement_StateMachine_VA;
	GameObjectFamily_types(family)[1] = TextLabelElementType_VA;
}

/* Resolves the handle element_handle and stores the string id text_number at +0x28 and arg2 at +0x3C
   while clearing the text length +0x30. */
void TextLabelElementSetText(uint32_t element_handle, uint32_t text_number, uint32_t alignment, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_alignment = 0, saved_text_number = 0;

	saved_text_number = text_number;
	saved_alignment = alignment;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
	else
		text_label_element = GameObjectLastObject;
	*p_ecx = saved_text_number;
	TextLabelElement_text(text_label_element) = *p_ecx;
	TextLabelElement_alignment(text_label_element) = saved_alignment;
	TextLabelElement_shown(text_label_element) = 0;
	*p_eax = text_label_element;
}

/* Resolves the handle element_handle and returns the string id stored at +0x28. */
uint32_t TextLabelElementGetText(uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		return TextLabelElement_text(text_label_element);
	}
	return TextLabelElement_text(GameObjectLastObject);
}

/* Resolves the handle element_handle, returns the previous value of the float at +0x2C and writes size
   there. */
double TextLabelElementSetSize(uint32_t element_handle, uint32_t size)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_size = 0;
	double size_2 = 0;

	saved_size = size;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		size_2 = (double)TextLabelElement_size(text_label_element);
		TextLabelElement_size_BITS(text_label_element) = saved_size;
		return size_2;
	}
	text_label_element = GameObjectLastObject;
	size_2 = (double)TextLabelElement_size(text_label_element);
	TextLabelElement_size_BITS(text_label_element) = size;
	return size_2;
}

/* Resolves the handle arg0, and when arg1 is zero and the string id at +0x28 is non-negative, looks the
   text up with StringTableGet/vcStringManagerGetText and stores its length at +0x30 and 0xFF at +0x34. */
void ScreenElementRefreshTextLength(uint32_t element_handle, uint32_t clear_length, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_eax = 0, saved_clear_length = 0;

	saved_clear_length = clear_length;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		text_label_element = eax;
	}
	else
		text_label_element = GameObjectLastObject;
	eax = saved_clear_length;
	if (eax != 0u)
	{
		TextLabelElement_shown(text_label_element) = 0;
		*p_eax = eax;
		return;
	}
	eax = TextLabelElement_text(text_label_element);
	if ((int32_t)eax < 0)
	{
		*p_eax = eax;
		return;
	}
	saved_eax = eax;
	eax = StringTableGet();
	vcStringManagerGetText(eax, saved_eax, &eax, &ignored, &ignored_2);
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	eax -= edx;
	TextLabelElement_shown(text_label_element) = eax;
	TextLabelElement_alpha(text_label_element) = 0xFF;
	*p_eax = eax;
}

/* Sets the sprite a TextLabelElement draws before its text (+0x40). */
void TextLabelElementSetIcon(uint32_t element_handle, uint32_t icon)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_icon = 0;

	saved_icon = icon;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon(text_label_element) = saved_icon;
		return;
	}
	TextLabelElement_icon(GameObjectLastObject) = icon;
}

/* Sets the sprite a TextLabelElement draws over its icon (+0x44). */
void TextLabelElementSetIconOverlay(uint32_t element_handle, uint32_t icon_overlay)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_icon_overlay = 0;

	saved_icon_overlay = icon_overlay;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon_overlay(text_label_element) = saved_icon_overlay;
		return;
	}
	TextLabelElement_icon_overlay(GameObjectLastObject) = icon_overlay;
}

/* Sets how a TextLabelElement is drawn while chosen (+0x38: 0 or 2 draw a quad behind it). */
void TextLabelElementSetKind(uint32_t element_handle, uint32_t kind)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_kind = 0;

	saved_kind = kind;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_kind(text_label_element) = saved_kind;
		return;
	}
	TextLabelElement_kind(GameObjectLastObject) = kind;
}

/* Sets whether a TextLabelElement is enabled (+0x48); a disabled one is drawn in a dull teal. */
void TextLabelElementSetEnabled(uint32_t element_handle, uint32_t enabled)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_enabled = 0;

	saved_enabled = enabled;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_enabled(text_label_element) = saved_enabled;
		return;
	}
	TextLabelElement_enabled(GameObjectLastObject) = enabled;
}

/* Reads the game object's text index, fetches the text through StringTableGet and
   vcStringManagerGetText, and returns the width vcTextWidthN measures for it with count. */
double TextLabelElementGetTextWidth(uint32_t object_handle, uint32_t count)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t stack = 0, stack_8 = 0, saved_count = 0;
	double f0 = 0;

	saved_count = count;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &text_label_element, &ignored, &ignored_2);
	else
		text_label_element = GameObjectLastObject;
	stack = saved_count;
	stack_8 = TextLabelElement_text(text_label_element);
	eax = StringTableGet();
	vcStringManagerGetText(eax, stack_8, &eax, &ignored, &ignored_2);
	f0 = vcTextWidthN(eax, stack);
	return f0;
}

/* Interns text in the string table via StringTableGet, vcObjectCacheFindStringEntryIndex and
   ObjectAddString, then stores the resulting index and arg2 in the game object's text fields and clears
   its third text field. */
uint32_t TextLabelElementSetString(uint32_t object_handle, uint32_t text, uint32_t alignment)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, text_label_element = 0;
	uint32_t saved_ebx = 0, saved_alignment = 0, saved_text = 0, saved_object_handle = 0;

	saved_object_handle = object_handle;
	saved_text = text;
	saved_alignment = alignment;
	eax = StringTableGet();
	ebx = saved_text;
	esi = eax;
	eax = vcObjectCacheFindStringEntryIndex(esi, ebx);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		saved_ebx = ebx;
		eax = vcGenerateUniqueRandomName(esi);
		ObjectAddString(esi, eax, saved_ebx, &eax, &ignored);
		edi = eax;
	}
	eax = saved_object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &text_label_element, &ignored_2, &ignored);
	else
		text_label_element = GameObjectLastObject;
	TextLabelElement_text(text_label_element) = edi;
	TextLabelElement_alignment(text_label_element) = saved_alignment;
	TextLabelElement_shown(text_label_element) = 0;
	return text_label_element;
}

/* Draws a TimerElement's text, if it shows, at its size, centred on x 320 at y 40, black one pixel down
   and right and then in its colour. */
void TimerElementDraw(uint32_t timer_element, uint32_t ecx)
{
	uint32_t colour = 0, esi = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0;

	esi = timer_element;
	if (TimerElement_visible(esi) != 0u)
	{
		f0 = vcTextGetSize();
		stack = float_to_bits((float)f0);
		x86_call(vcTextSetSize_entry, 0x000D19FAu, 1, TimerElement_size_BITS(esi));
		x87_pop();
		colour = TimerElement_colour(esi);
		esi += 0x2Cu;
		f0 = vcTextWidth(esi);
		stack_8 = 0x140u - x87_ftol(x87_round(f0 * 0.5));
		stack_8 = float_to_bits((float)(double)(int32_t)stack_8);
		vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_8) + 1.0)), 0x42240000u, 0xFF000000u, esi);
		vcTextDraw(stack_8, 0x42200000u, colour, esi);
		x86_call(vcTextSetSize_entry, 0x000D1A62u, 1, stack);
		x87_pop();
	}
}

/* The TimerElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TimerElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0, timer_element = 0;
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
		if (id == 0x2EE2u)
		{
			TimerElementDraw(object, data);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	esi = data;
	ScreenElementInitialize(handle, esi, 0u);
	ecx = MEM32(esi + 0x18u);
	timer_element = saved_object;
	MEM8(TimerElement_text_VA(timer_element)) = 0u;
	TimerElement_colour(timer_element) = 0u;
	TimerElement_size_BITS(timer_element) = 0u;
	TimerElement_visible(timer_element) = 0u;
	TimerElement_player(timer_element) = ecx;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the TimerElement type (ScreenElement 11), a text of 80 characters with its colour, its size
   and whether it shows, drawn centred on x 320 at y 40 with a black shadow: only TimerUpdate writes it,
   "%02d:%02d" of a timer whose shown flag is set: fills its GameObjectType and stores it in its family. */
void TimerElement_Register(uint32_t family)
{
	GameObjectType_load(TimerElementType_VA) = 0u;
	GameObjectType_collect(TimerElementType_VA) = 0u;
	GameObjectType_version(TimerElementType_VA) = 0u;
	GameObjectType_flags(TimerElementType_VA) = 0u;
	GameObjectType_size(TimerElementType_VA) = 0x88u;
	GameObjectType_startup(TimerElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(TimerElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(TimerElementType_VA) = TimerElement_StateMachine_VA;
	GameObjectFamily_types(family)[11] = TimerElementType_VA;
}

/* Copies a text of under 80 characters into a TimerElement, with its colour, its size and whether it
   shows. */
void TimerElementSetText(uint32_t element_handle, uint32_t text_buffer, uint32_t colour, uint32_t size, uint32_t visible, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint8_t ecx = 0, edx_2 = 0;
	uint32_t eax = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_visible = 0, saved_size = 0, saved_colour = 0;

	saved_colour = colour;
	saved_size = size;
	saved_visible = visible;
	edi = text_buffer;
	eax = edi;
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	eax = eax - edx + 1u;
	if (eax >= 0x50u)
	{
		*p_eax = eax;
		return;
	}
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx_2 = edi;
	esi = eax + 0x2Cu - edi;
	do
	{
		edx_2 = MEM8(ecx_2);
		MEM8(esi + ecx_2) = edx_2;
		ecx_2++;
	} while (edx_2 != 0u);
	TimerElement_visible(eax) = saved_visible;
	TimerElement_colour(eax) = saved_colour;
	TimerElement_size_BITS(eax) = saved_size;
	*p_eax = eax;
}

/* Sets whether a TimerElement draws its text. */
uint32_t TimerElementSetVisible(uint32_t element_handle, uint32_t visible)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, timer_element = 0;
	uint32_t saved_visible = 0;

	saved_visible = visible;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &timer_element, &ignored, &ignored_2);
		TimerElement_visible(timer_element) = saved_visible;
		return timer_element;
	}
	timer_element = GameObjectLastObject;
	TimerElement_visible(timer_element) = visible;
	return timer_element;
}

/* The message portrait's update: while it holds a picture (+0x2C) it waits for the message's sound
   stream to be read (SpeechIsLoaded) and sets start_time 99 ms on; past start_time the box opens
   (opening), its picture width (+0x6C) and the frame pieces' slides (+0x70, +0x7C, +0x80) growing by
   0x14 a call up to 0x71, 0x55, 0x34 and 0x55. When the sound is over (SpeechIsPlaying) shown_until is
   cleared, the picture let go (vcObjectRelease) and the box closes by 0x14 a call. While the picture is
   up the frame's flashing piece (+0x74) blinks every 0xA5 ms, three times, then stays on. A cinema
   (CinemaPlaying) sets in_cinema. */
uint32_t MessagePortraitUpdate(uint32_t ecx, uint32_t object, uint32_t time)
{
	bool L_0D1D0E = false;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, flash_count = 0, message_portrait_element = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	message_portrait_element = object;
	edi = 0u;
	if (CinemaPlaying != 0u)
		MessagePortraitElement_in_cinema(message_portrait_element) = 1u;
	eax = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
	ebp = time;
	if (eax != edi)
	{
		if (MessagePortraitElement_shown_until(message_portrait_element) != edi)
		{
			if (MessagePortraitElement_stream_ready(message_portrait_element) == edi)
			{
				SpeechIsLoadedThunk(&eax, &ecx);
				MessagePortraitElement_stream_ready(message_portrait_element) = eax;
				eax = ebp + 0x63u;
				MessagePortraitElement_start_time(message_portrait_element) = eax;
			}
		}
		else
		{
			g_eax = eax;
			eax = vcObjectRelease(eax);
			UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) = edi;
			MessagePortraitElement_stream_ready(message_portrait_element) = edi;
			MessagePortraitElement_shown_until(message_portrait_element) = edi;
			MessagePortraitElement_flash_on(message_portrait_element) = edi;
			MessagePortraitElement_flash_count(message_portrait_element) = edi;
			MessagePortraitElement_flash_time(message_portrait_element) = edi;
		}
	}
	if (MessagePortraitElement_opening(message_portrait_element) == edi)
	{
		if (UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) == edi)
			return eax;
		if (MessagePortraitElement_start_time(message_portrait_element) < ebp)
			MessagePortraitElement_opening(message_portrait_element) = 1u;
	}
	else
	{
		ecx_2 = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
		if (ecx_2 != edi)
			L_0D1D0E = true;
		else
		{
			eax = MessagePortraitElement_picture_width(message_portrait_element);
			if ((int32_t)eax <= (int32_t)edi)
				L_0D1D0E = ecx_2 != edi;
			else
			{
				eax -= 0x14u;
				t1 = eax - edi;
				overflow = x86_overflow_sub32(eax, edi, 0u);
				zero = t1 == 0u;
				negative = t1 >> 31;
				MessagePortraitElement_picture_width(message_portrait_element) = eax;
				eax &= ((negative ^ overflow) | zero) - 1u;
				MessagePortraitElement_picture_width(message_portrait_element) = eax;
				if (eax == edi)
					MessagePortraitElement_opening(message_portrait_element) = edi;
				eax = MessagePortraitElement_top_slide(message_portrait_element) - 0x14u;
				t2 = eax - edi;
				overflow = x86_overflow_sub32(eax, edi, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				MessagePortraitElement_top_slide(message_portrait_element) = eax;
				edx = MessagePortraitElement_corner_slide_x(message_portrait_element);
				MessagePortraitElement_top_slide(message_portrait_element) = eax & (((negative ^ overflow) | zero) - 1u);
				edx -= 0x14u;
				eax = edx;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = edx;
				t3 = eax - edi;
				overflow = x86_overflow_sub32(eax, edi, 0u);
				zero = t3 == 0u;
				negative = t3 >> 31;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = eax & (((negative ^ overflow) | zero) - 1u);
				eax = MessagePortraitElement_corner_slide_y(message_portrait_element) - 0x14u;
				t4 = eax - edi;
				overflow = x86_overflow_sub32(eax, edi, 0u);
				zero = t4 == 0u;
				negative = t4 >> 31;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = eax;
				eax &= ((negative ^ overflow) | zero) - 1u;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = eax;
			}
		}
		if (L_0D1D0E)
		{
			eax = MessagePortraitElement_picture_width(message_portrait_element);
			if ((int32_t)eax < 0x71)
			{
				eax += 0x14u;
				MessagePortraitElement_picture_width(message_portrait_element) = eax;
				if ((int32_t)eax >= 0x71)
					eax = 0x71u;
				MessagePortraitElement_picture_width(message_portrait_element) = eax;
				ecx_2 = 0x14u;
				eax = MessagePortraitElement_top_slide(message_portrait_element) + 0x14u;
				MessagePortraitElement_top_slide(message_portrait_element) = eax;
				if ((int32_t)eax >= 0x55)
					eax = 0x55u;
				MessagePortraitElement_top_slide(message_portrait_element) = eax;
				eax = MessagePortraitElement_corner_slide_x(message_portrait_element) + ecx_2;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = eax;
				if ((int32_t)eax >= 0x34)
					eax = 0x34u;
				edx = MessagePortraitElement_corner_slide_y(message_portrait_element) + ecx_2;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = eax;
				eax = edx;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = edx;
				if ((int32_t)eax >= 0x55)
					eax = 0x55u;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = eax;
			}
		}
		if (MessagePortraitElement_start_time(message_portrait_element) <= ebp)
		{
			eax = SpeechIsPlayingThunk();
			if (eax == 0u)
				MessagePortraitElement_shown_until(message_portrait_element) = edi;
		}
	}
	if (UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) == edi)
		return eax;
	flash_count = MessagePortraitElement_flash_count(message_portrait_element);
	if ((int32_t)flash_count >= 3)
	{
		MessagePortraitElement_flash_on(message_portrait_element) = 1u;
		return eax;
	}
	eax = MessagePortraitElement_flash_time(message_portrait_element);
	if (eax <= ebp || eax == edi)
	{
		MessagePortraitElement_flash_time(message_portrait_element) = ebp + 0xA5u;
		zero = MessagePortraitElement_flash_on(message_portrait_element) - edi == 0u;
		eax = zero;
		MessagePortraitElement_flash_on(message_portrait_element) = eax;
		if (eax != edi)
			MessagePortraitElement_flash_count(message_portrait_element) = flash_count + 1u;
	}
	return eax;
}

/* Draws the message portrait: while it holds a picture (+0x2C) and its box is opening, the picture cut
   to its width (vcRectSet 0,0 to +0x6C plus 0xF, 0x80; UiElementSetBoundsFromObject; its size the width
   less 0xD by 131) at the element's place, or by the screen's bottom left when in_cinema; then, unless a
   cinema plays (CinemaPlaying), the frame's pieces with QuadDrawClipped: MessagePortraitPiece1Sprite
   where it is, MessagePortraitPiece2Sprite slid right by +0x7C and up by +0x80,
   MessagePortraitPiece3Sprite slid right by +0x70, and MessagePortraitPiece4Sprite, slid like the third,
   while the flashing piece (+0x74) is on; with in_cinema none of them is slid. */
void MessagePortraitDraw(uint32_t esi)
{
	uint32_t edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, in_cinema = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0;

	edi = esi + 0x2Cu;
	g_esp = g_esp - 0x10u;
	if (UiElement_object(MessagePortraitElement_picture_VA(esi)) != 0u && MessagePortraitElement_opening(esi) != 0u)
	{
		vcRectSet(g_esp, 0u, 0u, MessagePortraitElement_picture_width(esi) + 0xFu, 0x80u);
		UiElementSetBoundsFromObject(ignored, edi, MEM32(edi), g_esp, 0u, 0u);
		in_cinema = MessagePortraitElement_in_cinema(esi);
		stack = MessagePortraitElement_picture_width(esi) - 0xDu;
		UiElement_width(MessagePortraitElement_picture_VA(esi)) = (float)(double)(int32_t)stack;
		UiElement_height_BITS(MessagePortraitElement_picture_VA(esi)) = 0x43030000u;
		if (in_cinema == 0u)
		{
			stack_1C = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] - 8e+01));
			f0 = x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 21.0);
		}
		else
		{
			stack = vcRect_bottom(vcScreenRect_VA) - 0x3Cu;
			stack_1C = float_to_bits((float)x87_round((double)(int32_t)stack - 131.0));
			f0 = (double)(int32_t)vcRect_left(vcScreenRect_VA);
		}
		QuadDrawClipped(edi, float_to_bits((float)f0), stack_1C, &ignored, &ignored_2, &ignored_3);
	}
	if (CinemaPlaying != 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	stack_18 = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[1]);
	stack_1C = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[0]);
	stack_20 = MessagePortraitPiece1Sprite_VA;
	if (MessagePortraitElement_in_cinema(esi) == 0u)
	{
		QuadDrawClipped(stack_20, stack_1C, stack_18, &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(MessagePortraitPiece2Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[8] + (double)(int32_t)MessagePortraitElement_corner_slide_x(esi))), float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[9] - (double)(int32_t)MessagePortraitElement_corner_slide_y(esi))), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(MessagePortraitPiece3Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[4] + (double)(int32_t)MessagePortraitElement_top_slide(esi))), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[5]), &ignored, &ignored_2, &ignored_3);
		if (MessagePortraitElement_flash_on(esi) != 0u)
			QuadDrawClipped(MessagePortraitPiece4Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[12] + (double)(int32_t)MessagePortraitElement_top_slide(esi))), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[13]), &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x10u;
		return;
	}
	QuadDrawClipped(stack_20, stack_1C, stack_18, &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(MessagePortraitPiece2Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[8]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[9]), &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(MessagePortraitPiece3Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[4]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[5]), &ignored, &ignored_2, &ignored_3);
	if (MessagePortraitElement_flash_on(esi) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	QuadDrawClipped(MessagePortraitPiece4Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[12]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[13]), &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x10u;
}

/* The MessagePortraitElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MessagePortraitElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece1Sprite_VA) = eax;
	vcRectSet(g_esp, 0x75u, 0xC7u, 0x95u, 0xF2u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece1Sprite_VA, vcSprite_texture(MessagePortraitPiece1Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece3Sprite_VA) = eax;
	vcRectSet(g_esp, 0xACu, 0xC7u, 0xBFu, 0xF3u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece3Sprite_VA, vcSprite_texture(MessagePortraitPiece3Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece2Sprite_VA) = eax;
	vcRectSet(g_esp, 0xBu, 0xB3u, 0x17u, 0xB9u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece2Sprite_VA, vcSprite_texture(MessagePortraitPiece2Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece4Sprite_VA) = eax;
	eax = vcRectSet(g_esp, 0x7Fu, 0x7Bu, 0x84u, 0x80u);
	eax = UiElementSetBoundsFromObject(eax, MessagePortraitPiece4Sprite_VA, vcSprite_texture(MessagePortraitPiece4Sprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MessagePortraitElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MessagePortraitElement_Shutdown(void)
{
	uint32_t eax = 0;

	vcObjectRelease(vcSprite_texture(MessagePortraitPiece1Sprite_VA));
	vcObjectRelease(vcSprite_texture(MessagePortraitPiece3Sprite_VA));
	vcObjectRelease(vcSprite_texture(MessagePortraitPiece2Sprite_VA));
	eax = vcSprite_texture(MessagePortraitPiece4Sprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	return eax;
}

/* Gets the HUD piece object from its handle with GameObjectFromHandle, sets its rect either from a
   default or from the given texture via UiElementSetBoundsFromObject, and sets its display timers from
   vcGameTime. */
void MessagePortraitShow(uint32_t element_handle, uint32_t picture, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_delay_ms = 0, saved_picture = 0;

	g_esp = g_esp - 0x10u;
	saved_picture = picture;
	saved_delay_ms = delay_ms;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_picture;
	if (edi == 0u)
	{
		UiElementInit(esi + 0x2Cu, 0u, 0x42C80000u, 0x43030000u);
		*p_edx = vcGameTime;
		eax = *p_edx + saved_delay_ms;
		MEM32(esi + 0x68u) = eax;
		MEM32(esi + 0xD0u) = eax;
		MEM32(esi + 0xCCu) = 0u;
		MEM32(esi + 0xD4u) = 0u;
		eax = CinemaPlaying;
		if (eax != 0u)
			MEM32(esi + 0xD4u) = 1u;
		g_esp = g_esp + 0x10u;
		*p_eax = eax;
		return;
	}
	vcRectSet(g_esp, 0u, 0u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored_3, esi + 0x2Cu, edi, g_esp, 0u, 0u);
	MEM32(esi + 0x34u) = 0x42C80000u;
	MEM32(esi + 0x38u) = 0x43030000u;
	*p_edx = vcGameTime;
	eax = *p_edx + saved_delay_ms;
	MEM32(esi + 0x68u) = eax;
	MEM32(esi + 0xD0u) = eax;
	MEM32(esi + 0xCCu) = 0u;
	MEM32(esi + 0xD4u) = 0u;
	eax = CinemaPlaying;
	if (eax != 0u)
		MEM32(esi + 0xD4u) = 1u;
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Sets the four HUD piece rects (at offsets 0x8C, 0x9C, 0xAC, 0xBC) with vcRectSet and vcRectOffset
   using the piece's position fields and the FLOAT_AT globals. */
uint32_t MessagePortraitPlacePieces(uint32_t element_handle)
{
	uint32_t eax = 0, edi = 0, ignored = 0, ignored_2 = 0, screen_element = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		screen_element = eax;
	}
	else
		screen_element = GameObjectLastObject;
	edi = screen_element + 0x8Cu;
	vcRectSet(edi, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece1Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece1Sprite_VA)));
	vcRectOffset(edi, ScreenElement_rect(screen_element)[0], ScreenElement_rect(screen_element)[3] - 0x87u);
	edi = screen_element + 0x9Cu;
	vcRectSet(edi, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA)));
	vcRectOffset(edi, ScreenElement_rect(screen_element)[0] + 0x14u, ScreenElement_rect(screen_element)[3] - 0x87u);
	edi = screen_element + 0xACu;
	vcRectSet(edi, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA)));
	vcRectOffset(edi, ScreenElement_rect(screen_element)[0] + 0xDu, ScreenElement_rect(screen_element)[3] - 0x87u);
	edi = screen_element + 0xBCu;
	vcRectSet(edi, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece4Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece4Sprite_VA)));
	return vcRectOffset(edi, ScreenElement_rect(screen_element)[0] + 0x1Fu, ScreenElement_rect(screen_element)[3] - 0x83u);
}

/* Initializes a HUD piece object: clears its timers, sets its vtable, calls ScreenElementInitialize and
   UiElementInit on its rect, and lays it out with MessagePortraitPlacePieces. */
void MessagePortraitInit(uint32_t ebx, uint32_t esi, uint32_t entry, uint32_t portrait_handle)
{
	uint32_t ebp = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebp = portrait_handle;
	ScreenElementInitialize(ebp, ebx, 0u);
	MessagePortraitElement_player(esi) = ScreenElementStart_own(ebx);
	MessagePortraitElement_shown_until(esi) = 0u;
	MessagePortraitElement_start_time(esi) = 0u;
	MessagePortraitElement_in_cinema(esi) = 0u;
	UiElementInit(esi + 0x2Cu, 0u, 0x42C80000u, 0x43030000u);
	MEM32(saved_entry + 8u) = MessagePortraitUpdate_VA;
	MessagePortraitElement_flash_on(esi) = 0u;
	MessagePortraitElement_picture_width(esi) = 0;
	MessagePortraitElement_top_slide(esi) = 0;
	MessagePortraitElement_corner_slide_x(esi) = 0;
	MessagePortraitElement_corner_slide_y(esi) = 0;
	MessagePortraitElement_opening(esi) = 0u;
	MessagePortraitElement_flash_count(esi) = 0;
	MessagePortraitElement_flash_time(esi) = 0u;
	MessagePortraitElement_stream_ready(esi) = 0u;
	MessagePortraitPlacePieces(ebp);
}

/* The MessagePortraitElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MessagePortraitElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t game_message, uint32_t data)
{
	uint32_t eax = 0, edx = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, message_portrait_element = 0;

	game_object_entry = entry;
	game_object_message = game_message;
	edx = GameObjectMessage_sender(game_object_message);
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
		if (id == 0x2EE2u)
		{
			MessagePortraitDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		message_portrait_element = object;
		eax = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
		if (eax != 0u)
		{
			vcObjectRelease(eax);
			UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) = 0u;
		}
		ScreenElementFreeCamera(edx, handle);
		return 1u;
	}
	esi = object;
	MessagePortraitInit(data, esi, game_object_entry, handle);
	return 1u;
}

/* Registers the MessagePortraitElement type (ScreenElement 23), the picture a message comes with, in a
   box that opens while the message's sound plays (MissionMessageShow hands it the image and the time
   through HUDScreenShowMessagePortrait): fills its GameObjectType and stores it in its family. */
void MessagePortraitElement_Register(uint32_t family)
{
	GameObjectType_load(MessagePortraitElementType_VA) = 0u;
	GameObjectType_collect(MessagePortraitElementType_VA) = 0u;
	GameObjectType_version(MessagePortraitElementType_VA) = 0u;
	GameObjectType_flags(MessagePortraitElementType_VA) = 0u;
	GameObjectType_size(MessagePortraitElementType_VA) = 0xD8u;
	GameObjectType_startup(MessagePortraitElementType_VA) = MessagePortraitElement_Startup_VA;
	GameObjectType_shutdown(MessagePortraitElementType_VA) = MessagePortraitElement_Shutdown_VA;
	GameObjectType_state_machine(MessagePortraitElementType_VA) = MessagePortraitElement_StateMachine_VA;
	GameObjectFamily_types(family)[23] = MessagePortraitElementType_VA;
}

/* Advances a sound stream's fade against vcGameTime: ramps the volume at +0x38 up to 0x14A while the
   stream plays, calling SpeechIsLoadedThunk and SpeechIsPlayingThunk to start and end it, and ramps it
   back down to 0 when playback is off. */
uint32_t MessageBoxElementUpdate(uint32_t ecx, uint32_t object, uint32_t time)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_ecx = 0, stack_1FFFFC = 0;

	stack_1FFFFC = object;
	esi = stack_1FFFFC;
	if (CinemaPlaying != 0u)
		MEM32(esi + 0x50u) = 1u;
	if (MEM32(esi + 0x44u) < vcGameTime)
	{
		ecx = MEM32(esi + 0x3Cu);
		eax = MEM32(esi + 0x40u) + 2u;
		saved_ecx = ecx;
		if ((int32_t)eax < (int32_t)ecx)
		{
			ecx -= eax;
			MEM32(esi + 0x40u) = eax;
			stack_1FFFFC = 2u;
			if ((int32_t)ecx <= 2)
				stack_1FFFFC = ecx;
			MEM32(esi + 0x44u) = x87_ftol(x87_round(x87_round((double)(int32_t)stack_1FFFFC / (double)(int32_t)saved_ecx) * (double)(int32_t)MEM32(esi + 0x48u))) + vcGameTime;
		}
	}
	if (MEM32(esi + 0x2Cu) == 0u)
	{
		eax = MEM32(esi + 0x38u);
		if ((int32_t)eax > 0)
		{
			overflow = 0u;
			eax -= 0x1Eu;
			zero = eax == 0u;
			negative = eax >> 31;
			MEM32(esi + 0x38u) = eax;
			eax &= ((negative ^ overflow) | zero) - 1u;
			MEM32(esi + 0x38u) = eax;
		}
		return eax;
	}
	eax = MEM32(esi + 0x4Cu);
	edi = time;
	if (eax == 0u)
	{
		SpeechIsLoadedThunk(&eax, &ecx);
		MEM32(esi + 0x4Cu) = eax;
		MEM32(esi + 0x30u) = edi + 0x63u;
	}
	if (edi < MEM32(esi + 0x30u))
		return eax;
	edx = MEM32(esi + 0x38u) + 0x1Eu;
	eax = edx;
	MEM32(esi + 0x38u) = edx;
	if ((int32_t)eax >= 0x14A)
		eax = 0x14Au;
	MEM32(esi + 0x38u) = eax;
	eax = SpeechIsPlayingThunk();
	if (eax != 0u)
		return eax;
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x4Cu) = eax;
	return eax;
}

/* The MessageBoxElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MessageBoxElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxLeftSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 4u, 0x17u, 0x7Au);
	UiElementSetBoundsFromObject(ignored, MessageBoxLeftSprite_VA, vcSprite_texture(MessageBoxLeftSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxMiddleSprite_VA) = eax;
	vcRectSet(g_esp, 0x17u, 4u, 0x19u, 0x7Au);
	UiElementSetBoundsFromObject(ignored, MessageBoxMiddleSprite_VA, vcSprite_texture(MessageBoxMiddleSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxRightSprite_VA) = eax;
	eax = vcRectSet(g_esp, 0x28u, 4u, 0x3Fu, 0x7Au);
	eax = UiElementSetBoundsFromObject(eax, MessageBoxRightSprite_VA, vcSprite_texture(MessageBoxRightSprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MessageBoxElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MessageBoxElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(MessageBoxLeftSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MessageBoxRightSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MessageBoxMiddleSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Whether the message box has a text (+0x2C not 0). */
void MessageBoxElementIsShowing(uint32_t element_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, message_box_element = 0;

	eax = element_handle;
	if (eax == GameObjectLastHandle)
	{
		zero = (uint32_t)MessageBoxElement_text(GameObjectLastObject) == 0u;
		*p_ecx = zero == 0u;
		eax = *p_ecx;
		*p_eax = eax;
		return;
	}
	GameObjectFromHandle(eax, &message_box_element, &ignored, &ignored_2);
	zero = (uint32_t)MessageBoxElement_text(message_box_element) == 0u;
	*p_ecx = zero == 0u;
	eax = *p_ecx;
	*p_eax = eax;
}

/* Draws text wrapped to a width and aligned using vcTextGetSize, vcTextWidth and vcTextDrawAligned. */
uint32_t TextDrawWrappedAligned(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t rect, uint32_t colour, uint32_t text, uint32_t first_line, uint32_t last_line, uint32_t align, uint32_t indent)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = rect;
	MEM32(g_esp + 8u) = colour;
	MEM32(g_esp + 0xCu) = text;
	MEM32(g_esp + 0x10u) = first_line;
	MEM32(g_esp + 0x14u) = last_line;
	MEM32(g_esp + 0x18u) = align;
	MEM32(g_esp + 0x1Cu) = indent;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x814u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM8(g_esp + 0x20u) = 0u;
	edi_2 = g_esp + 0x21u;
	x86_rep_stos32(edi_2, 0u, 0xFFu);
	edi_2 += 0x3FCu;
	MEM16(edi_2) = 0u;
	MEM8(edi_2 + 2u) = 0u;
	eax = MEM32(ebp_2 + 0x20u);
	edi_2 = 0u;
	MEM32(g_esp + 0x18u) = 1u;
	MEM32(g_esp + 0x10u) = eax;
	f0 = vcTextGetSize();
	eax = MEM32(ebp_2 + 0x10u);
	MEMF(g_esp + 0x1Cu) = (float)f0;
	if (eax != 0u)
	{
		ecx = g_esp + 0x20u;
		MEM32(g_esp + 0xCu) = ecx;
		ebx_2 = eax;
		esi_2 = g_esp + 0x20u;
		if (MEM8(eax) != 0u)
		{
			do
			{
				eax_2 = MEM8(ebx_2);
				if (eax_2 == 0x20u)
					edi_2 = esi_2;
				if (eax_2 != 0xDu)
				{
					MEM8(esi_2) = eax_2;
					esi_2++;
					MEM8(esi_2) = 0u;
				}
				edx = MEM32(g_esp + 0xCu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				x86_call(vcTextWidth_entry, 0x000D277Cu, 0);
				f0 = x87_pop();
				eax = MEM32(ebp_2 + 8u);
				ecx = MEM32(eax + 8u) - MEM32(eax);
				MEM32(g_esp + 0x18u) = ecx;
				f1 = (double)(int32_t)MEM32(g_esp + 0x18u);
				g_esp = g_esp + 4u;
				if (x87_round(f1 - FLOAT_AT(g_esp + 0x10u)) < f0 || MEM8(ebx_2) == 0xAu)
				{
					eax_2 = MEM8(ebx_2);
					if (edi_2 == 0u)
					{
						if (eax_2 != 0xAu)
						{
							MEM8(esi_2) = 0xAu;
							esi_2++;
						}
						MEM32(g_esp + 0xCu) = esi_2;
					}
					else if (eax_2 == 0xAu)
						MEM32(g_esp + 0xCu) = esi_2;
					else
					{
						MEM8(edi_2) = 0xAu;
						MEM32(g_esp + 0xCu) = edi_2;
					}
					MEM32(g_esp + 0x18u) = MEM32(g_esp + 0x18u) + 1u;
					MEM32(g_esp + 0x10u) = 0u;
					edi_2 = 0u;
				}
				eax_2 = MEM8(ebx_2 + 1u);
				ebx_2++;
			} while (eax_2 != 0u);
		}
		edx = MEM32(ebp_2 + 0x1Cu);
		ecx = MEM32(ebp_2 + 8u);
		MEM8(esi_2) = 0u;
		if ((edx & 1u) == 0u)
			f0_2 = (double)(int32_t)MEM32(MEM32(ebp_2 + 8u));
		else
		{
			eax = MEM32(ecx);
			MEM32(g_esp + 0x14u) = ((int32_t)(MEM32(ecx + 8u) - eax) >> 1) + eax;
			f0_2 = (double)(int32_t)MEM32(g_esp + 0x14u);
		}
		MEMF(g_esp + 0x10u) = (float)f0_2;
		if ((edx & 2u) == 0u)
			f0_2 = (double)(int32_t)MEM32(ecx + 4u);
		else
		{
			eax = MEM32(ecx + 4u);
			esi_2 = MEM32(ebp_2 + 0x14u);
			ecx = ((int32_t)(MEM32(ecx + 0xCu) - eax) >> 1) + eax;
			eax = MEM32(ebp_2 + 0x18u);
			MEM32(g_esp + 0x14u) = ecx;
			f0_2 = (double)(int32_t)MEM32(g_esp + 0x14u);
			MEM32(g_esp + 0x14u) = eax - esi_2 + 1u;
			f0_2 = x87_round(f0_2 - x87_round(x87_round(x87_round((double)(int32_t)MEM32(g_esp + 0x14u) * FLOAT_AT(g_esp + 0x1Cu)) * 0.5) - x87_round(FLOAT_AT(g_esp + 0x1Cu) * 0.5)));
		}
		ebx_2 = MEM32(g_esp + 0x18u);
		MEMF(g_esp + 0xCu) = (float)f0_2;
		edi_2 = 0u;
		esi_2 = g_esp + 0x20u;
		if ((int32_t)ebx_2 > 0)
		{
			do
			{
				eax_2 = MEM8(esi_2);
				ecx = g_esp + 0x420u;
				if (eax_2 != 0xAu)
				{
					do
					{
						if (eax_2 == 0u)
							break;
						MEM8(ecx) = eax_2;
						eax_2 = MEM8(esi_2 + 1u);
						esi_2++;
						ecx++;
					} while (eax_2 != 0xAu);
				}
				t1 = MEM32(ebp_2 + 0x14u);
				MEM8(ecx) = 0u;
				if ((int32_t)t1 <= (int32_t)edi_2 && (int32_t)edi_2 <= (int32_t)MEM32(ebp_2 + 0x18u))
				{
					eax = MEM32(g_esp + 0xCu);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					edx = MEM32(ebp_2 + 0xCu);
					ecx = g_esp + 0x424u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					if (edi_2 != 0u)
					{
						ecx = MEM32(g_esp + 0x20u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
					}
					else
					{
						f0_2 = FLOAT_AT(g_esp + 0x20u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						MEMF(g_esp) = (float)x87_round(f0_2 + FLOAT_AT(ebp_2 + 0x20u));
					}
					x86_call(vcTextDrawAligned_entry, 0x000D28B9u, 0);
					f0_2 = x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(g_esp + 0x30u));
					edx = MEM32(ebp_2 + 0x1Cu);
					g_esp = g_esp + 0x14u;
					MEMF(g_esp + 0xCu) = (float)f0_2;
				}
				edi_2++;
				esi_2++;
			} while ((int32_t)edi_2 < (int32_t)ebx_2);
		}
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x20u;
		return esi_2;
	}
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	return esi_2;
}

/* Wraps a string to the caller's rectangle width, measuring with vcTextWidth after vcTextSetSize and
   inserting 0x0A line breaks, returning the number of lines produced. */
void TextWrapToWidth(uint32_t edi, uint32_t rect, uint32_t text, uint32_t arg2, uint32_t indent, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = rect;
	MEM32(g_esp + 8u) = text;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = indent;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x414u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM8(g_esp + 0x20u) = 0u;
	edi_2 = g_esp + 0x21u;
	x86_rep_stos32(edi_2, 0u, 0xFFu);
	edi_2 += 0x3FCu;
	MEM16(edi_2) = 0u;
	MEM8(edi_2 + 2u) = 0u;
	edi_2 = MEM32(ebp_2 + 0xCu);
	eax = MEM32(ebp_2 + 0x14u);
	ebx_2 = 0u;
	MEM32(g_esp + 0x10u) = 1u;
	MEM32(g_esp + 0x14u) = eax;
	if (edi_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x41800000u;
		x86_call(vcTextSetSize_entry, 0x000D292Fu, 0);
		x87_pop();
		eax_2 = MEM8(edi_2);
		g_esp = g_esp + 4u;
		ecx = g_esp + 0x20u;
		MEM32(g_esp + 0x18u) = ecx;
		esi_2 = g_esp + 0x20u;
		if (eax_2 != 0u)
		{
			do
			{
				eax_2 = MEM8(edi_2);
				if (eax_2 == 0x20u)
					ebx_2 = esi_2;
				if (eax_2 != 0xDu)
				{
					MEM8(esi_2) = eax_2;
					esi_2++;
					MEM8(esi_2) = 0u;
				}
				edx = MEM32(g_esp + 0x18u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				x86_call(vcTextWidth_entry, 0x000D2962u, 0);
				f0 = x87_pop();
				eax = MEM32(ebp_2 + 8u);
				ecx = MEM32(eax + 8u) - MEM32(eax);
				MEM32(g_esp + 0x20u) = ecx;
				f1 = (double)(int32_t)MEM32(g_esp + 0x20u);
				g_esp = g_esp + 4u;
				if (x87_round(f1 - FLOAT_AT(g_esp + 0x14u)) < f0 || MEM8(edi_2) == 0xAu)
				{
					eax_2 = MEM8(edi_2);
					if (ebx_2 == 0u)
					{
						if (eax_2 != 0xAu)
						{
							MEM8(esi_2) = 0xAu;
							esi_2++;
						}
						MEM32(g_esp + 0x18u) = esi_2;
					}
					else if (eax_2 == 0xAu)
						MEM32(g_esp + 0x18u) = esi_2;
					else
					{
						MEM8(ebx_2) = 0xAu;
						MEM32(g_esp + 0x18u) = ebx_2;
					}
					MEM32(g_esp + 0x10u) = MEM32(g_esp + 0x10u) + 1u;
					MEM32(g_esp + 0x14u) = 0u;
					ebx_2 = 0u;
				}
				eax_2 = MEM8(edi_2 + 1u);
				edi_2++;
			} while (eax_2 != 0u);
		}
		eax = MEM32(g_esp + 0x10u);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x14u;
		*p_eax = eax;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		return;
	}
	eax = 0u;
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Draws the wrapped message text of a message box element: fetches the string with StringTableGet and
   vcStringManagerGetText, sets its size with vcTextSetSize and the target rectangle with vcRectSet, and
   renders it with QuadDrawClipped and TextDrawWrappedAligned. */
void MessageBoxElementDrawText(uint32_t ebx, uint32_t ebp, uint32_t element_object)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, first_line = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, text = 0;
	uint32_t saved_edx = 0, stack_1C = 0, stack = 0, stack_24 = 0;

	g_esp = g_esp - 0x10u;
	if ((uint32_t)SubtitlesOn != 0u || MessageBoxElement_always_shown(element_object) != 0u)
	{
		text = MessageBoxElement_text(element_object);
		if (text == 0u || MessageBoxElement_text_width(element_object) <= 0)
		{
			g_esp = g_esp + 0x10u;
			return;
		}
		stack_1C = text;
		eax = StringTableGet();
		vcStringManagerGetText(eax, stack_1C, &eax, &ignored, &ignored_2);
		edi = eax;
		edx = ScreenElement_rect(element_object)[0] + 0x19u;
		saved_edx = edx;
		ecx = ScreenElement_rect(element_object)[2];
		eax = MessageBoxElement_in_cinema(element_object);
		ScreenElement_rect(element_object)[0] = edx;
		ScreenElement_rect(element_object)[2] = ecx + 0x19u;
		if (eax == 0u)
		{
			QuadDrawClipped(MessageBoxLeftSprite_VA, float_to_bits((float)(double)(int32_t)saved_edx), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
			vcSprite_width(MessageBoxMiddleSprite_VA) = (float)(double)(int32_t)MessageBoxElement_text_width(element_object);
			QuadDrawClipped(MessageBoxMiddleSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[0] + (double)vcSprite_width(MessageBoxLeftSprite_VA))), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
			QuadDrawClipped(MessageBoxRightSprite_VA, float_to_bits((float)x87_round(x87_round((double)(int32_t)MessageBoxElement_text_width(element_object) + (double)(int32_t)ScreenElement_rect(element_object)[0]) + (double)vcSprite_width(MessageBoxLeftSprite_VA))), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &eax, &ignored, &ignored_2);
		}
		if (MessageBoxElement_text_width(element_object) < 0x14A || edi == 0u)
		{
			ecx = MEM32(element_object + 0xCu) - 0x19u;
			MEM32(element_object + 4u) = MEM32(element_object + 4u) - 0x19u;
			MEM32(element_object + 0xCu) = ecx;
			g_esp = g_esp + 0x10u;
			return;
		}
		x86_call(vcTextSetSize_entry, 0x000D2ABAu, 1, 0x41800000u);
		x87_pop();
		if (MessageBoxElement_in_cinema(element_object) == 0u)
		{
			stack_1C = x87_ftol(x87_round(x87_round((double)(int32_t)ScreenElement_rect(element_object)[3] - (double)vcSprite_width(MessageBoxLeftSprite_VA)) + 2e+01));
			stack = ScreenElement_rect(element_object)[2] - 0x10u;
			stack_24 = x87_ftol(x87_round(x87_round((double)(int32_t)ScreenElement_rect(element_object)[1] + (double)vcSprite_width(MessageBoxLeftSprite_VA)) + 2e+01));
			eax = ScreenElement_rect(element_object)[0] + 0x20u;
		}
		else
		{
			eax = vcRect_bottom(vcScreenRect_VA);
			stack_1C = eax;
			stack = vcRect_right(vcScreenRect_VA) - 0x10u;
			stack_24 = eax - 0x3Cu;
			eax = vcRect_left(vcScreenRect_VA) + 0x10u;
		}
		vcRectSet(g_esp, eax, stack_24, stack, stack_1C);
		first_line = MessageBoxElement_first_line(element_object);
		element_object = TextDrawWrappedAligned(ebx, ebp, element_object, edi, g_esp, 0xFFC4CAD0u, edi, first_line, first_line + 1u, 3u, 0u);
		ecx = MEM32(element_object + 0xCu) - 0x19u;
		MEM32(element_object + 4u) = MEM32(element_object + 4u) - 0x19u;
		MEM32(element_object + 0xCu) = ecx;
		g_esp = g_esp + 0x10u;
		return;
	}
	g_esp = g_esp + 0x10u;
}

/* The MessageBoxElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MessageBoxElement_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, edi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, message_box_element = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			MessageBoxElementDrawText(game_object_entry, ebp, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	edi = data;
	ScreenElementInitialize(handle, edi, 0u);
	ecx = MEM32(edi + 0x18u);
	message_box_element = saved_object;
	MessageBoxElement_text(message_box_element) = 0;
	MEM32(message_box_element + 0x34u) = 0u;
	MessageBoxElement_text_width(message_box_element) = 0;
	MessageBoxElement_stream_ready(message_box_element) = 0u;
	MessageBoxElement_in_cinema(message_box_element) = 0u;
	MessageBoxElement_player(message_box_element) = ecx;
	GameObjectEntry_update(game_object_entry) = MessageBoxElementUpdate_VA;
	return 1u;
}

/* Registers the MessageBoxElement type (ScreenElement 25), its texture HUD_message_box.tga: fills its
   GameObjectType and stores it in its family. */
void MessageBoxElement_Register(uint32_t family)
{
	GameObjectType_load(MessageBoxElementType_VA) = 0u;
	GameObjectType_collect(MessageBoxElementType_VA) = 0u;
	GameObjectType_version(MessageBoxElementType_VA) = 0u;
	GameObjectType_flags(MessageBoxElementType_VA) = 0u;
	GameObjectType_size(MessageBoxElementType_VA) = 0x58u;
	GameObjectType_startup(MessageBoxElementType_VA) = MessageBoxElement_Startup_VA;
	GameObjectType_shutdown(MessageBoxElementType_VA) = MessageBoxElement_Shutdown_VA;
	GameObjectType_state_machine(MessageBoxElementType_VA) = MessageBoxElement_StateMachine_VA;
	GameObjectFamily_types(family)[25] = MessageBoxElementType_VA;
}

/* Sets up a message box element for a GameObjectFromHandle, storing its text id and time fields,
   fetching the text with vcStringManagerGetText, sizing it with vcRectSet and wrapping it via
   TextWrapToWidth to fill its line count and timing fields. */
void MessageBoxElementInitialize(uint32_t element_handle, uint32_t text_number, uint32_t duration_ms, uint32_t always_shown, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, message_box_element = 0;
	uint32_t stack = 0, stack_24 = 0, saved_always_shown = 0, saved_duration_ms = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x10u;
	stack_200000 = element_handle;
	stack_1FFFFC = text_number;
	saved_duration_ms = duration_ms;
	saved_always_shown = always_shown;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, p_edx);
		message_box_element = eax;
	}
	else
		message_box_element = GameObjectLastObject;
	ecx = stack_1FFFFC;
	if ((int32_t)ecx < 0)
	{
		g_esp = g_esp + 0x10u;
		*p_eax = eax;
		return;
	}
	MessageBoxElement_text(message_box_element) = ecx;
	ebp = saved_duration_ms;
	eax = vcGameTime + ebp;
	MEM32(message_box_element + 0x34u) = eax;
	MessageBoxElement_grow_time(message_box_element) = eax;
	MessageBoxElement_stream_ready(message_box_element) = 0u;
	MessageBoxElement_in_cinema(message_box_element) = 0u;
	MessageBoxElement_duration(message_box_element) = ebp;
	if (CinemaPlaying != 0u)
		MessageBoxElement_in_cinema(message_box_element) = 1u;
	stack = ecx;
	eax = StringTableGet();
	vcStringManagerGetText(eax, stack, &eax, &ignored, &ignored_2);
	edi = eax;
	if (MessageBoxElement_in_cinema(message_box_element) == 0u)
	{
		stack = x87_ftol(x87_round((double)(int32_t)ScreenElement_rect(message_box_element)[3] - (double)vcSprite_width(MessageBoxLeftSprite_VA)));
		stack_24 = ScreenElement_rect(message_box_element)[2] - 0x10u;
		eax = x87_ftol(x87_round((double)(int32_t)ScreenElement_rect(message_box_element)[1] + (double)vcSprite_width(MessageBoxLeftSprite_VA)));
		edx = ScreenElement_rect(message_box_element)[0] + 0x20u;
	}
	else
	{
		eax = vcRect_bottom(vcScreenRect_VA);
		stack = eax;
		eax -= 0x3Cu;
		stack_24 = vcRect_right(vcScreenRect_VA) - 0x10u;
		edx = vcRect_left(vcScreenRect_VA) + 0x10u;
	}
	vcRectSet(g_esp, edx, eax, stack_24, stack);
	MessageBoxElement_first_line(message_box_element) = 0;
	TextWrapToWidth(edi, g_esp, edi, 3u, 0u, &eax, p_ebx, &ebp, &message_box_element);
	edx = MEM32(message_box_element + 0x40u);
	stack_1FFFFC = eax;
	MEM32(message_box_element + 0x3Cu) = eax;
	eax -= edx;
	stack_200000 = 2u;
	if ((int32_t)eax <= 2)
		stack_200000 = eax;
	f0 = (double)(int32_t)stack_200000;
	stack_200000 = ebp;
	f0 = x87_round(f0 / (double)(int32_t)stack_1FFFFC);
	f1 = (double)(int32_t)stack_200000;
	if ((int32_t)ebp < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	*p_edx = saved_always_shown;
	eax = x87_ftol(x87_round(f0 * f1)) + vcGameTime;
	MEM32(message_box_element + 0x44u) = eax;
	MEM32(message_box_element + 0x54u) = *p_edx;
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Fills the element's text buffer at 0x2C from vcStringManagerGetText for string 0x4A2 (via
   StringTableGet) and resets the element's scroll/offset fields at 0x60, 0x64, 0x68 and 0x6C. */
void MissionBoundaryElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t time)
{
	uint8_t ecx = 0;
	uint32_t eax_2 = 0, edx = 0, ignored = 0, ignored_3 = 0;
	uint32_t saved_time = 0, saved_entry = 0;

	saved_entry = entry;
	saved_time = time;
	ScreenElementInitialize(eax, edi, 0u);
	eax_2 = StringTableGet();
	vcStringManagerGetText(eax_2, 0x4A2u, &eax_2, &ignored, &ignored_3);
	edx = esi + 0x2Cu;
	do
	{
		ecx = MEM8(eax_2);
		eax_2++;
		MEM8(edx) = ecx;
		edx++;
	} while (ecx != 0u);
	MissionBoundaryElement_text_alpha(esi) = 0u;
	MissionBoundaryElement_pulse_time(esi) = saved_time;
	MissionBoundaryElement_start_word(esi) = ScreenElementStart_own(edi);
	MissionBoundaryElement_outside_height(esi) = 0u;
	MissionBoundaryElement_outside_area(esi) = 0u;
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Draws the element's text with vcTextSetSize, vcFormatClear, vcTextWidth and vcTextDraw, and advances
   the fade timer at 0x60/0x64 once the given time passes. */
void MissionBoundaryElementDraw(uint32_t element_object, uint32_t esi)
{
	uint32_t eax = 0, ecx = 0, edi = 0;
	uint32_t stack = 0, saved_eax = 0, saved_ecx = 0, stack_14 = 0;
	double f0 = 0;

	edi = element_object;
	if (MissionBoundaryElement_outside_area(esi) != 0u || MissionBoundaryElement_outside_height(esi) != 0u)
	{
		x86_call(vcTextSetSize_entry, 0x000E4A6Cu, 1, 0x41600000u);
		x87_pop();
		vcFormatClear();
		eax = esi + 0x2Cu;
		saved_eax = eax;
		ecx = (MissionBoundaryElement_text_alpha(esi) << 24) | 0xFF0000u;
		saved_ecx = ecx;
		stack_14 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + 1e+01));
		stack = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[2]);
		f0 = vcTextWidth(eax);
		vcTextDraw(float_to_bits((float)x87_round(x87_round(x87_float(stack) - f0) - 6e+01)), stack_14, saved_ecx, saved_eax);
		if (MissionBoundaryElement_pulse_time(esi) < edi)
		{
			eax = MissionBoundaryElement_text_alpha(esi) + 0x20u;
			MissionBoundaryElement_pulse_time(esi) = edi + 0xAu;
			MissionBoundaryElement_text_alpha(esi) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, 0xFFu);
		}
	}
}

/* The MissionBoundaryElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissionBoundaryElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			MissionBoundaryElementDraw(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	esi = object;
	MissionBoundaryElementStart(handle, esi, data, game_object_entry, time);
	return 1u;
}

/* Registers the MissionBoundaryElement type (ScreenElement 27), its text "MISSION BOUNDARY!": fills its
   GameObjectType and stores it in its family. */
void MissionBoundaryElement_Register(uint32_t family)
{
	GameObjectType_load(MissionBoundaryElementType_VA) = 0u;
	GameObjectType_collect(MissionBoundaryElementType_VA) = 0u;
	GameObjectType_version(MissionBoundaryElementType_VA) = 0u;
	GameObjectType_flags(MissionBoundaryElementType_VA) = 0u;
	GameObjectType_size(MissionBoundaryElementType_VA) = 0x70u;
	GameObjectType_startup(MissionBoundaryElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(MissionBoundaryElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(MissionBoundaryElementType_VA) = MissionBoundaryElement_StateMachine_VA;
	GameObjectFamily_types(family)[27] = MissionBoundaryElementType_VA;
}

/* Initializes a text element's fields at 0x28-0x34 (y position from FLOAT_AT(0x2226B0), parent object
   via GameObjectFromHandle) and scales it from FLOAT_AT(0x2A7200) when Players(1) is 0. */
void PackArmorBarInit(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t entry)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, game_object_entry = 0, ignored = 0, ignored_3 = 0, player = 0, screen_element_start = 0;

	game_object_entry = entry;
	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	PackArmorBarElement_shown_armor_BITS(esi) = 0u;
	PackArmorBarElement_drain_time(esi) = 0u;
	ecx = ScreenElementStart_own(screen_element_start);
	PackArmorBarElement_player(esi) = ecx;
	eax_2 = ecx;
	PackArmorBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(PackArmorBarFrameBodySprite_VA) + 75.0);
	ecx_2 = GameObjectLastHandle;
	if (eax_2 != ecx_2)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_3);
		ecx_2 = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax_2 = edi;
	}
	if (MEM32(eax_2 + 0x44u) != ecx_2)
	{
		player = PackArmorBarElement_player(esi);
		if (player != ecx_2)
			GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
		else
			eax_2 = edi;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_3);
	}
	else
		eax_2 = edi;
	if (eax_2 != 0u && MEM32(eax_2) != 0u && Players(1) == 0u)
	{
		ecx_2 = MEM32(eax_2 + 0x180u);
		if (FLOAT_AT(ecx_2 * 4u + VeritechPackArmor_VA) > 2.5e+04)
			PackArmorBarElement_bar_height(esi) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx_2 * 4u + VeritechPackArmor_VA) * 4e-05f) * 75.0) + (double)vcSprite_height(PackArmorBarFrameBodySprite_VA));
	}
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Draws an entity's health bar from the handle at arg2+0x28: it resolves the object with
   GameObjectFromHandle, reads its current/max health at +0x17C/+0x180, animates the displayed value at
   arg2+0x2C, and paints the bar and its labels with vcRectSet, UiElementSetBoundsFromObject,
   UiElementSetColor and QuadDrawClipped. */
void PackArmorBarDraw(uint32_t eax, uint32_t esi)
{
	uint32_t drain_time = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	edx = GameObjectLastHandle;
	edi = eax;
	player = PackArmorBarElement_player(esi);
	g_esp = g_esp - 0x10u;
	if (player != edx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		ecx = GameObjectLastObject;
	}
	else
	{
		ecx = GameObjectLastObject;
		player = ecx;
	}
	if (Player_entity(player) != edx)
	{
		player = PackArmorBarElement_player(esi);
		if (player != edx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = ecx;
		GameObjectFromHandle(Player_entity(player), &eax_2, &ignored, &ignored_2);
		ecx = eax_2;
	}
	if (ecx == 0u || FLOAT_AT(ecx + 0x17Cu) == 0.0f)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (Players(1) != 0u)
		PackArmorBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(PackArmorBarFrameBodySprite_VA) + 75.0);
	f0 = x87_round(x87_round(FLOAT_AT(ecx + 0x17Cu) / FLOAT_AT(MEM32(ecx + 0x180u) * 4u + VeritechPackArmor_VA)) * (double)PackArmorBarElement_bar_height(esi));
	stack_24 = float_to_bits((float)f0);
	if (!(f0 >= 95.0))
	{
		f0 = x87_float(stack_24);
		stack_18 = 0u;
	}
	else
	{
		f0 = 95.0;
		t1 = x87_float(stack_24);
		f1 = x87_round((double)PackArmorBarElement_bar_height(esi) - 95.0);
		if (!(t1 < (double)PackArmorBarElement_bar_height(esi)))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack_24) - 95.0) / f1) * f1));
	}
	if ((double)PackArmorBarElement_shown_armor(esi) != FLOAT_AT(ecx + 0x17Cu))
	{
		drain_time = PackArmorBarElement_drain_time(esi);
		if (drain_time != 0u)
		{
			if (drain_time <= edi)
			{
				f1 = x87_round((double)PackArmorBarElement_shown_armor(esi) - 2e+01);
				PackArmorBarElement_shown_armor(esi) = (float)f1;
				if (f1 <= FLOAT_AT(ecx + 0x17Cu))
				{
					PackArmorBarElement_shown_armor_BITS(esi) = MEM32(ecx + 0x17Cu);
					PackArmorBarElement_drain_time(esi) = 0u;
				}
			}
		}
		else
			PackArmorBarElement_drain_time(esi) = edi + 0x63u;
	}
	f1 = x87_round(x87_round((double)PackArmorBarElement_shown_armor(esi) / FLOAT_AT(MEM32(ecx + 0x180u) * 4u + VeritechPackArmor_VA)) * (double)PackArmorBarElement_bar_height(esi));
	if (!(f1 >= 95.0))
	{
		stack_24 = float_to_bits((float)f1);
		stack_20 = 0u;
	}
	else
	{
		stack_24 = 0x42BE0000u;
		if (!(f1 < (double)PackArmorBarElement_bar_height(esi)))
			stack_20 = float_to_bits((float)x87_round((double)PackArmorBarElement_bar_height(esi) - 95.0));
		else
		{
			t2 = x87_round((double)PackArmorBarElement_bar_height(esi) - 95.0);
			stack_20 = float_to_bits((float)x87_round(x87_round(x87_round(f1 - 95.0) / t2) * t2));
		}
	}
	stack_1C = x87_ftol(f0);
	f0 = (double)(int32_t)stack_1C;
	stack_1C = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(PackArmorBarFillBodySprite_VA) < 95.0)
	{
		vcRectSet(g_esp, 0xDu, 0xF9u - x87_ftol(x87_float(stack_1C)), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, PackArmorBarFillBodySprite_VA, vcSprite_texture(PackArmorBarFillBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(PackArmorBarFillBodySprite_VA, (((((PackArmorBarZeroColours(4) & 0xFFu) | (PackArmorBarAlphaScratch(1) << 8)) << 8) | (PackArmorBarZeroColours(3) & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu));
	}
	stack_24 = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack_24;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(PackArmorBarLagBodySprite_VA) < 95.0)
	{
		vcRectSet(g_esp, 0xDu, 0xF9u - x87_ftol(x87_float(stack_24)), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, PackArmorBarLagBodySprite_VA, vcSprite_texture(PackArmorBarLagBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(PackArmorBarLagBodySprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	}
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(PackArmorBarFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)(double)(int32_t)stack), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(PackArmorBarFrameStretchSprite_VA) = (float)x87_round((double)PackArmorBarElement_bar_height(esi) - 95.0);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(PackArmorBarFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(PackArmorBarFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(PackArmorBarLagBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(PackArmorBarLagStretchSprite_VA) = stack_20;
	QuadDrawClipped(PackArmorBarLagStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(PackArmorBarFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(PackArmorBarFillStretchSprite_VA) = stack_18;
	QuadDrawClipped(PackArmorBarFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18))), &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The PackArmorBarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PackArmorBarElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			PackArmorBarDraw(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	PackArmorBarInit(handle, data, object, game_object_entry);
	return 1u;
}

/* The PackArmorBarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PackArmorBarElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t color = 0, eax = 0, ecx = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameBodySprite_VA) = eax;
	vcRectSet(g_esp, 8u, 0x28u, 0x1Au, 0x87u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameBodySprite_VA, vcSprite_texture(PackArmorBarFrameBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	UiElementSetColor(PackArmorBarFrameBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameStretchSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameStretchSprite_VA, vcSprite_texture(PackArmorBarFrameStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu);
	vcSprite_height_BITS(PackArmorBarFrameStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(PackArmorBarFrameStretchSprite_VA, color);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameCapSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameCapSprite_VA, vcSprite_texture(PackArmorBarFrameCapSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	UiElementSetColor(PackArmorBarFrameCapSprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(PackArmorBarFillBodySprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x9Au, 0x1Du, 0xF9u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFillBodySprite_VA, vcSprite_texture(PackArmorBarFillBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarZeroColours(3);
	ecx = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = eax;
	UiElementSetColor(PackArmorBarFillBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(PackArmorBarFillStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFillStretchSprite_VA, vcSprite_texture(PackArmorBarFillStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarZeroColours(3);
	ecx = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu);
	vcSprite_height_BITS(PackArmorBarFillStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(PackArmorBarFillStretchSprite_VA, color);
	vcObjectCopyConstruct(PackArmorBarLagBodySprite_VA, PackArmorBarFillBodySprite_VA);
	UiElementSetColor(PackArmorBarLagBodySprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(PackArmorBarLagStretchSprite_VA, PackArmorBarFillStretchSprite_VA);
	eax = UiElementSetColor(PackArmorBarLagStretchSprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The PackArmorBarElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PackArmorBarElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(PackArmorBarFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarLagStretchSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the PackArmorBarElement type (ScreenElement 26), its player's entity's pack armour (+0x17C)
   against VeritechPackArmor of its pack (+0x180), while there is some (PackArmorBarDraw): fills its
   GameObjectType and stores it in its family. */
void PackArmorBarElement_Register(uint32_t family)
{
	GameObjectType_load(PackArmorBarElementType_VA) = 0u;
	GameObjectType_collect(PackArmorBarElementType_VA) = 0u;
	GameObjectType_version(PackArmorBarElementType_VA) = 0u;
	GameObjectType_flags(PackArmorBarElementType_VA) = 0u;
	GameObjectType_size(PackArmorBarElementType_VA) = 0x38u;
	GameObjectType_startup(PackArmorBarElementType_VA) = PackArmorBarElement_Startup_VA;
	GameObjectType_shutdown(PackArmorBarElementType_VA) = PackArmorBarElement_Shutdown_VA;
	GameObjectType_state_machine(PackArmorBarElementType_VA) = PackArmorBarElement_StateMachine_VA;
	GameObjectFamily_types(family)[26] = PackArmorBarElementType_VA;
}

/* Scans GameObjectFamilies(2) and GameObjectFamilies(5) via GameObjectFromHandle and
   EntityLineOfSightClear within 5000.0 units of the source object, storing up to six target handles in
   the 0x222834 array and the scan threshold in 0x2229A0, unless edx is below the stored threshold and
   arg1 is 0. */
void FriendlyReticleElementFindTargets(uint32_t edx, uint32_t element, uint32_t force)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, saved_element = 0;
	double f0 = 0;

	saved_element = element;
	esi = 0u;
	stack_C = 0u;
	if (edx < FriendlyReticleNextFindTime && force == esi)
		return;
	stack = edx;
	f0 = (double)(int32_t)stack;
	x86_rep_stos32(FriendlyReticleTargets_VA, 0u, 6u);
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = GameObjectLastHandle;
	FriendlyReticleNextFindTime = x87_ftol(x87_round(f0 + 16.5));
	eax = MEM32(saved_element + 0x28u);
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		stack_10 = eax;
	}
	else
		stack_10 = GameObjectLastObject;
	if (stack_10 == esi)
		return;
	eax = GameObjectFamilies(2);
	stack = esi;
	if ((int32_t)esi < (int32_t)MEM32(eax + 0x20Cu))
	{
		stack_8 = 0x10u;
		do
		{
			edi = MEM32(stack_8 + eax);
			if (edi != 0u)
			{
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
							if (MEM32(eax + 0x240u) != 0u)
							{
								ecx = stack_10;
								EntityLineOfSightClear(eax + 8u, MEM32(ecx + 0x50u), esi, MEM32(ecx + 0x44u), 0x459C4000u, 0x1FFFDu, &eax, &ebx, &ebp, &esi);
								if (eax != 0u)
								{
									eax = stack_C;
									FriendlyReticleTargets(eax) = esi;
									eax++;
									stack_C = eax;
									if ((int32_t)eax >= 6)
										return;
								}
							}
						}
						ebx++;
					} while ((int32_t)ebx < (int32_t)ebp);
					eax = GameObjectFamilies(2);
				}
			}
			ecx = stack + 1u;
			stack = ecx;
			stack_8 = stack_8 + 4u;
		} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
	}
	eax = GameObjectFamilies(5);
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) <= 0)
		return;
	stack_8 = 0x10u;
	do
	{
		edi = MEM32(stack_8 + eax);
		if (edi != 0u)
		{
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
						if (MEM32(eax + 0x44u) != 0u)
						{
							ecx = stack_10;
							EntityLineOfSightClear(eax, MEM32(ecx + 0x50u), esi, MEM32(ecx + 0x44u), 0x459C4000u, 0x1FFFDu, &eax, &ebx, &ebp, &esi);
							if (eax != 0u)
							{
								eax = stack_C;
								FriendlyReticleTargets(eax) = esi;
								eax++;
								stack_C = eax;
								if ((int32_t)eax >= 6)
									return;
							}
						}
					}
					ebx++;
				} while ((int32_t)ebx < (int32_t)ebp);
				eax = GameObjectFamilies(5);
			}
		}
		ecx = stack + 1u;
		stack = ecx;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
}

/* Clears the six-entry target slot at 0x222850 indexed by eax (stride 16), setting its angle to 0 and
   its distance to -45.0. */
void FriendlyReticleElementResetTargetSlot(uint32_t eax)
{
	eax = eax << 4;
	MEM32(eax + FriendlyReticleSpins_VA) = 0u;
	MEM32(eax + FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA)) = 0u;
	MEM32(eax + FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA)) = 0xC2340000u;
	MEM32(eax + (FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA) + 0x4u)) = 0u;
}

/* Initializes the FriendlyReticleElement at arg1 by calling ScreenElementInitialize, copying the handle
   from ecx+0x18 into arg1+0x28, clearing its six 20-byte target entries and the six 0x222850 reticle
   slots, then calling FriendlyReticleElementFindTargets to scan for targets and setting arg0+0x18 to -1. */
void FriendlyReticleElementInitTargets(uint32_t eax, uint32_t ecx, uint32_t entry, uint32_t element)
{
	uint32_t ebx = 0, edi = 0, esi = 0, friendly_reticle_element = 0, screen_element_start = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	friendly_reticle_element = element;
	ebx = 0u;
	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	FriendlyReticleElement_player(friendly_reticle_element) = ScreenElementStart_own(screen_element_start);
	esi = FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA);
	edi = friendly_reticle_element + 0x2Cu;
	do
	{
		MEM32(edi + 0x10u) = ebx;
		MEM32(edi) = ebx;
		Vector3Set(edi + 4u, ebx, ebx, ebx);
		MEM32(esi - 4u) = ebx;
		MEM32(esi) = ebx;
		MEM32(esi + 4u) = 0xC2340000u;
		MEM32(esi + 8u) = ebx;
		edi += 0x14u;
		esi += 0x10u;
	} while ((int32_t)esi < 0x2228B4);
	FriendlyReticleElementFindTargets(0u, friendly_reticle_element, 1u);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The FriendlyReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FriendlyReticleElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, RetFriendly03TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0xDu, 0xDu);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly03Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(FriendlyReticleElementRetFriendly03Sprite_VA);
	UiElementSetColor(FriendlyReticleElementRetFriendly03Sprite_VA, 0xFFFF0000u);
	eax = vcObjectGet(1u, RetFriendly01TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly01Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, RetFriendly02TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x3Du, 0x3Du);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly02Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(FriendlyReticleElementRetFriendly02Sprite_VA);
	eax = vcObjectGet(1u, RetFriendly04TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly04Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA), g_esp, 0u, 0u);
	eax = QuadCenterOrigin(FriendlyReticleElementRetFriendly04Sprite_VA);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The FriendlyReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FriendlyReticleElement_Shutdown(void)
{
	uint32_t eax = 0;

	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA));
	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA));
	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA));
	eax = vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	return eax;
}

/* Computes the point start_position + (end_position - start_position) * min(t, max_fraction), where t
   comes from VectorNormalize, and writes it to result. */
uint32_t PositionInterpolateClamped(uint32_t ebp, uint32_t result, uint32_t start_position, uint32_t end_position, uint32_t max_fraction)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, ignored = 0;
	uint32_t stack = 0, stack_1FFFF4 = 0, saved_start_position = 0, saved_result = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	saved_result = result;
	saved_start_position = start_position;
	stack_1FFFF4 = max_fraction;
	stack = g_esp;
	ebx = end_position;
	ecx = start_position;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp;
	VectorNormalize(ecx, ecx, &ignored, &ebx, &ebp, &f0);
	if (!(f0 < x87_float(stack_1FFFF4)))
	{
	}
	else
		stack_1FFFF4 = float_to_bits((float)f0);
	stack = g_esp;
	ebx = stack;
	ecx = saved_start_position;
	eax = saved_result;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* For the target at slot arg3, checks the screen position against the element's 0x2C8/0x2CC bounds,
   derives a size factor from the distance to arg2 and an angle from the arg4/arg5 ratio, and draws the
   FriendlyReticleElementRetFriendly01/02/03/04 sprites with vcSprite_width/vcSprite_height and
   QuadCenterOrigin/QuadDrawRotated/QuadDrawClipped/UiElementSetColor. */
void FriendlyReticleElementDrawTargetMarker(uint32_t eax, uint32_t ecx, uint32_t colour, uint32_t view, uint32_t target_position, uint32_t slot, uint32_t hit_points, uint32_t max_hit_points)
{
	uint32_t camera = 0, eax_2 = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector3 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_max_hit_points = 0, saved_hit_points = 0, saved_colour = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_colour = colour;
	saved_hit_points = hit_points;
	saved_max_hit_points = max_hit_points;
	ebp = slot;
	edi = ecx;
	stack_10 = eax + 8u;
	ebx = stack_10;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack_14 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	esi = x87_ftol(FLOAT_AT(edi));
	edi = x87_ftol(FLOAT_AT(edi + 8u));
	if ((int32_t)esi >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)esi || (int32_t)edi < 0 || Camera_viewport(camera)[3] < (int32_t)edi)
			return;
		stack_C = esi;
		stack_10 = edi;
		f0 = x87_round(fabs(x87_float(stack_14)) - 5.0);
		if (!(f0 > 5.0))
			stack_18 = 0x3F800000u;
		else
		{
			f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
			if (!(f0 > 0.5))
				stack_18 = 0x3F000000u;
			else
			{
				stack_18 = float_to_bits((float)f0);
				if (!(x87_float(stack_18) < 1.0))
					stack_18 = 0x3F800000u;
			}
		}
		eax_2 = x87_ftol(x87_round(x87_float(stack_18) * 64.0));
		stack = esi - eax_2;
		stack_8 = edi - eax_2;
		if (!(x87_float(hit_points) < x87_float(max_hit_points)))
			stack_14 = 0xC2340000u;
		else
		{
			f0 = x87_round(x87_round(x87_float(max_hit_points) - x87_float(hit_points)) / x87_float(max_hit_points));
			if (!(f0 < 1.0))
				f0 = 1.0;
			f0 = x87_round(f0 * 9e+01);
			if (f0 > 0.0f)
			{
				if (!(f0 < 9e+01))
					f0 = 9e+01;
			}
			else
				f0 = 0.0f;
			stack_14 = float_to_bits((float)x87_round(f0 - 45.0));
			f0 = x87_round((double)FriendlyReticleSpin_angle(FriendlyReticleSpins(ebp)) + 5.0);
			if (!(x87_float(stack_14) < f0))
				stack_14 = float_to_bits((float)f0);
		}
		f0 = x87_round(x87_float(stack_18) * 61.0);
		FriendlyReticleSpin_angle_BITS(FriendlyReticleSpins(ebp)) = stack_14;
		vcSprite_height(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		vcSprite_width(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly02Sprite_VA);
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		stack_C = float_to_bits((float)(double)(int32_t)stack_C);
		esi = stack_C;
		QuadDrawRotated(FriendlyReticleElementRetFriendly02Sprite_VA, esi, float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 41.0) + x87_float(stack_10))), 0xC2340000u, &ignored, &ignored_2);
		if (x87_round(x87_float(saved_hit_points) / x87_float(saved_max_hit_points)) <= 0.4f)
		{
			f0 = x87_round(x87_float(stack_18) * 13.0);
			vcSprite_height(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			vcSprite_width(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			QuadCenterOrigin(FriendlyReticleElementRetFriendly03Sprite_VA);
			QuadDrawClipped(FriendlyReticleElementRetFriendly03Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 26.0) + (double)(int32_t)stack)), float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 85.0) + (double)(int32_t)stack_8)), &ignored, &ignored_2, &ignored_3);
		}
		f0 = x87_round(x87_float(stack_18) * 128.0);
		vcSprite_height(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		stack_18 = float_to_bits((float)f0);
		vcSprite_width(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly01Sprite_VA);
		ebx = saved_colour;
		UiElementSetColor(FriendlyReticleElementRetFriendly01Sprite_VA, ebx);
		edi = stack_10;
		QuadDrawRotated(FriendlyReticleElementRetFriendly01Sprite_VA, esi, edi, 0xC2340000u, &ignored, &ignored_2);
		eax_2 = stack_18;
		vcSprite_height_BITS(FriendlyReticleElementRetFriendly04Sprite_VA) = eax_2;
		vcSprite_width_BITS(FriendlyReticleElementRetFriendly04Sprite_VA) = eax_2;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly04Sprite_VA);
		UiElementSetColor(FriendlyReticleElementRetFriendly04Sprite_VA, ebx);
		QuadDrawRotated(FriendlyReticleElementRetFriendly04Sprite_VA, esi, edi, stack_14, &ignored, &ignored_2);
	}
}

/* It updates a friendly reticle target slot by resolving the target object from its handle, projecting
   it to screen with CameraProjectToScreen, clamping the marker position with PositionInterpolateClamped,
   and drawing the marker with FriendlyReticleElementDrawTargetMarker, resetting the slot with
   FriendlyReticleElementResetTargetSlot when off-screen. */
void FriendlyReticleElementUpdateTargetSlot(uint32_t eax, uint32_t edi, uint32_t target_handle)
{
	bool L_0E5FF7 = false;
	uint8_t eax_3 = 0;
	uint32_t camera = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_3C = 0;
	double f0 = 0, f0_2 = 0;

	ecx = GameObjectLastHandle;
	ebp = target_handle;
	esi = eax;
	player = FriendlyReticleElement_player(esi);
	g_esp = g_esp - 0x24u;
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
		stack_2C = eax_2;
		player_2 = eax_2;
	}
	else
	{
		edx = GameObjectLastObject;
		player_2 = edx;
		stack_2C = player_2;
	}
	if (player_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	player = FriendlyReticleElement_player(esi);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
		player = edx;
	if (Player_entity(player) != ecx)
	{
		player = FriendlyReticleElement_player(esi);
		if (player != ecx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = edx;
		GameObjectFromHandle(Player_entity(player), &eax_2, &ignored, &ignored_2);
		stack = eax_2;
	}
	else
		stack = edx;
	edx = 0u;
	if (stack == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if (ebp == edx)
	{
		eax_2 = esi + edi * 5u * 4u + 0x2Cu;
		MEM32(eax_2) = MEM32(eax_2) | 1u;
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = esi + (edi * 5u + 0xFu) * 4u;
	if (MEM32(ecx) != ebp)
	{
		eax_2 = edi << 4;
		MEM32(eax_2 + FriendlyReticleSpins_VA) = edx;
		MEM32(eax_2 + FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA)) = edx;
		MEM32(eax_2 + FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA)) = 0xC2340000u;
		MEM32(eax_2 + (FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA) + 0x4u)) = edx;
	}
	MEM32(ecx) = ebp;
	ecx = edi * 5u;
	eax_2 = MEM32(esi + ecx * 4u + 0x2Cu);
	esi += ecx * 4u;
	if ((eax_2 & 1u) != 0u)
	{
		MEM32(esi + 0x2Cu) = (eax_2 & ~1u) | 2u;
		MEM32(esi + 0x30u) = 0x43A00000u;
		MEM32(esi + 0x34u) = edx;
		MEM32(g_esp + 8u) = Camera_viewport(PlayerView_camera(Player_view_VA(player_2)))[3] + 0xAu;
		MEMF(esi + 0x38u) = (float)(double)(int32_t)MEM32(g_esp + 8u);
	}
	ObjectHandleIsAlive(ebp, &eax_2, &ignored, &ignored_2);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	EntityGetPosition(ebp, g_esp + 0x18u);
	CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u, g_esp, g_esp + 4u, &ignored_3, &ebp);
	eax_3 = MEM8(esi + 0x2Cu);
	MEMF(g_esp + 0xCu) = (float)(double)(int32_t)MEM32(g_esp);
	f0 = (double)(int32_t)MEM32(g_esp + 4u);
	MEM32(g_esp + 0x10u) = 0u;
	MEMF(g_esp + 0x14u) = (float)f0;
	if ((eax_3 & 2u) == 0u)
	{
		f0_2 = GameObjectHandleGetMaxHitPoints(ebp);
		stack_3C = float_to_bits((float)f0_2);
		f0_2 = GameObjectHandleGetHitPoints(ebp);
		FriendlyReticleElementDrawTargetMarker(stack, g_esp + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u, edi, float_to_bits((float)f0_2), stack_3C);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp);
	L_0E5FF7 = (int32_t)ecx < 0;
	if (!L_0E5FF7)
	{
		camera = PlayerView_camera(Player_view_VA(player_2));
		L_0E5FF7 = Camera_viewport(camera)[2] < (int32_t)ecx;
		if (!L_0E5FF7)
		{
			ecx = MEM32(g_esp + 4u);
			L_0E5FF7 = (int32_t)ecx < 0 || Camera_viewport(camera)[3] < (int32_t)ecx;
			if (!L_0E5FF7)
			{
				ebx = esi + 0x30u;
				f0_2 = VectorDistance(g_esp + 0xCu, ebx);
				if (f0_2 <= 1e+01)
				{
					player_2 = stack_2C;
					L_0E5FF7 = true;
				}
				if (!L_0E5FF7)
				{
					ebp = PositionInterpolateClamped(ebp, g_esp + 0xCu, ebx, g_esp + 0xCu, 0x42A00000u);
					ecx = MEM32(g_esp + 0x10u);
					edx = MEM32(g_esp + 0x14u);
					MEM32(ebx) = MEM32(g_esp + 0xCu);
					player_2 = stack_2C;
					MEM32(esi + 0x34u) = ecx;
					MEM32(esi + 0x38u) = edx;
					f0_2 = GameObjectHandleGetMaxHitPoints(ebp);
					stack_3C = float_to_bits((float)f0_2);
					f0_2 = GameObjectHandleGetHitPoints(ebp);
					FriendlyReticleElementDrawTargetMarker(stack, g_esp + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u, edi, float_to_bits((float)f0_2), stack_3C);
					g_esp = g_esp + 0x24u;
					return;
				}
			}
		}
	}
	if (L_0E5FF7)
	{
		MEM32(esi + 0x2Cu) = MEM32(esi + 0x2Cu) & ~2u;
		FriendlyReticleElementResetTargetSlot(edi);
		f0_2 = GameObjectHandleGetMaxHitPoints(ebp);
		stack_3C = float_to_bits((float)f0_2);
		f0_2 = GameObjectHandleGetHitPoints(ebp);
		FriendlyReticleElementDrawTargetMarker(stack, g_esp + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u, edi, float_to_bits((float)f0_2), stack_3C);
		g_esp = g_esp + 0x24u;
		return;
	}
}

/* Throttled by global 0x2229A0, it walks GameObjectFamilies(2) and GameObjectFamilies(5) with
   GameObjectFromHandle and EntityLineOfSightClear to collect up to six in-range handles into 0x222834,
   then calls FriendlyReticleElementUpdateTargetSlot on each collected object. */
void FriendlyReticleElementGatherTargets(uint32_t edx, uint32_t element)
{
	bool L_0E6184 = false, L_0E61A6 = false, L_0E6262 = false;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, saved_element = 0;
	double f0 = 0;

	saved_element = element;
	esi = 0u;
	stack_C = 0u;
	stack_10 = 0u;
	if (FriendlyReticleNextFindTime <= edx)
	{
		stack = edx;
		f0 = (double)(int32_t)stack;
		x86_rep_stos32(FriendlyReticleTargets_VA, 0u, 6u);
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		ecx = GameObjectLastHandle;
		FriendlyReticleNextFindTime = x87_ftol(x87_round(f0 + 16.5));
		eax = MEM32(saved_element + 0x28u);
		if (eax != ecx)
		{
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			stack_14 = eax;
		}
		else
			stack_14 = GameObjectLastObject;
		if (stack_14 != esi)
		{
			eax = GameObjectFamilies(2);
			stack = esi;
			if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)esi)
				L_0E61A6 = true;
			else
			{
				stack_8 = 0x10u;
				for (;;)
				{
					edi = MEM32(stack_8 + eax);
					L_0E6184 = edi == 0u;
					if (!L_0E6184)
					{
						ebp = MEM32(edi + 0x28u);
						ebx = 0u;
						L_0E6184 = (int32_t)ebp <= 0;
						if (!L_0E6184)
						{
							for (;;)
							{
								esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
								if ((int32_t)(esi & 0x7F800000u) > 0)
								{
									if (esi != GameObjectLastHandle)
										GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
									else
										eax = GameObjectLastObject;
									if (MEM32(eax + 0x240u) != 0u)
									{
										ecx = stack_14;
										EntityLineOfSightClear(eax + 8u, MEM32(ecx + 0x50u), esi, MEM32(ecx + 0x44u), 0x459C4000u, 0x1FFFDu, &eax, &ebx, &ebp, &esi);
										if (eax != 0u)
										{
											eax = stack_10;
											FriendlyReticleTargets(eax) = esi;
											eax++;
											stack_10 = eax;
											if ((int32_t)eax >= 6)
												break;
										}
									}
								}
								ebx++;
								if ((int32_t)ebx < (int32_t)ebp)
									continue;
								eax = GameObjectFamilies(2);
								L_0E6184 = true;
								break;
							}
							if (!L_0E6184)
								break;
						}
					}
					if (L_0E6184)
					{
						ecx = stack + 1u;
						stack = ecx;
						stack_8 = stack_8 + 4u;
						if ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu))
							continue;
						L_0E61A6 = true;
					}
					if (L_0E61A6)
						break;
				}
			}
			if (L_0E61A6)
			{
				eax = GameObjectFamilies(5);
				stack = 0u;
				if ((int32_t)MEM32(eax + 0x20Cu) > 0)
				{
					stack_8 = 0x10u;
					for (;;)
					{
						edi = MEM32(stack_8 + eax);
						if (edi == 0u)
						{
							ecx = stack + 1u;
							stack = ecx;
							stack_8 = stack_8 + 4u;
							if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)ecx)
								break;
							continue;
						}
						ebp = MEM32(edi + 0x28u);
						ebx = 0u;
						if ((int32_t)ebp <= 0)
						{
							ecx = stack + 1u;
							stack = ecx;
							stack_8 = stack_8 + 4u;
							if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)ecx)
								break;
							continue;
						}
						for (;;)
						{
							esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
							if ((int32_t)(esi & 0x7F800000u) > 0)
							{
								if (esi != GameObjectLastHandle)
									GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
								else
									eax = GameObjectLastObject;
								if (MEM32(eax + 0x44u) != 0u)
								{
									ecx = stack_14;
									EntityLineOfSightClear(eax, MEM32(ecx + 0x50u), esi, MEM32(ecx + 0x44u), 0x459C4000u, 0x1FFFDu, &eax, &ebx, &ebp, &esi);
									if (eax != 0u)
									{
										eax = stack_10;
										FriendlyReticleTargets(eax) = esi;
										eax++;
										stack_10 = eax;
										if ((int32_t)eax >= 6)
											break;
									}
								}
							}
							ebx++;
							if ((int32_t)ebx < (int32_t)ebp)
								continue;
							eax = GameObjectFamilies(5);
							L_0E6262 = true;
							break;
						}
						if (!L_0E6262)
							break;
						L_0E6262 = false;
						ecx = stack + 1u;
						stack = ecx;
						stack_8 = stack_8 + 4u;
						if ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu))
							continue;
						break;
					}
				}
			}
		}
	}
	eax = GameObjectFamilies(2);
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) > 0)
	{
		stack_8 = 0x10u;
		do
		{
			ebx = MEM32(stack_8 + eax);
			if (ebx != 0u)
			{
				edi = MEM32(ebx + 0x28u);
				ebp = 0u;
				stack_10 = edi;
				if ((int32_t)edi > 0)
				{
					do
					{
						esi = MEM32((MEM32(ebx) + 0x1Cu) * ebp + MEM32(ebx + 0x24u));
						if ((int32_t)(esi & 0x7F800000u) > 0)
						{
							if (esi != GameObjectLastHandle)
								GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
							else
								eax = GameObjectLastObject;
							if (MEM32(eax + 0x240u) != 0u)
							{
								eax = vcSceneObjectGetFlags(MEM32(eax + 0x194u));
								if ((eax & 4u) == 0u)
								{
									eax = 0u;
									do
									{
										if (FriendlyReticleTargets(eax) == esi)
										{
											if (eax == 0xFFFFFFFFu)
												break;
											edi = stack_C;
											FriendlyReticleElementUpdateTargetSlot(saved_element, edi, esi);
											edi++;
											stack_C = edi;
											if ((int32_t)edi >= 6)
												return;
											edi = stack_10;
											break;
										}
										eax++;
									} while ((int32_t)eax < 6);
								}
							}
						}
						ebp++;
					} while ((int32_t)ebp < (int32_t)edi);
					eax = GameObjectFamilies(2);
				}
			}
			ecx = stack + 1u;
			stack = ecx;
			stack_8 = stack_8 + 4u;
		} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
	}
	eax = GameObjectFamilies(5);
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) <= 0)
		return;
	stack_8 = 0x10u;
	do
	{
		ebx = MEM32(stack_8 + eax);
		if (ebx != 0u)
		{
			edi = MEM32(ebx + 0x28u);
			ebp = 0u;
			stack_10 = edi;
			if ((int32_t)edi > 0)
			{
				do
				{
					esi = MEM32((MEM32(ebx) + 0x1Cu) * ebp + MEM32(ebx + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
							GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
						else
							eax = GameObjectLastObject;
						if (MEM32(eax + 0x44u) != 0u)
						{
							eax = 0u;
							do
							{
								if (FriendlyReticleTargets(eax) == esi)
								{
									if (eax == 0xFFFFFFFFu)
										break;
									edi = stack_C;
									FriendlyReticleElementUpdateTargetSlot(saved_element, edi, esi);
									edi++;
									stack_C = edi;
									if ((int32_t)edi >= 6)
										return;
									edi = stack_10;
									break;
								}
								eax++;
							} while ((int32_t)eax < 6);
						}
					}
					ebp++;
				} while ((int32_t)ebp < (int32_t)edi);
				eax = GameObjectFamilies(5);
			}
		}
		ecx = stack + 1u;
		stack = ecx;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
}

/* The FriendlyReticleElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FriendlyReticleElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			FriendlyReticleElementGatherTargets(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	FriendlyReticleElementInitTargets(handle, data, game_object_entry, object);
	return 1u;
}

/* Registers the FriendlyReticleElement type (ScreenElement 20), its textures ret_friendly_01 to 04:
   fills its GameObjectType and stores it in its family. */
void FriendlyReticleElement_Register(uint32_t family)
{
	GameObjectType_load(FriendlyReticleElementType_VA) = 0u;
	GameObjectType_collect(FriendlyReticleElementType_VA) = 0u;
	GameObjectType_version(FriendlyReticleElementType_VA) = 0u;
	GameObjectType_flags(FriendlyReticleElementType_VA) = 0u;
	GameObjectType_size(FriendlyReticleElementType_VA) = 0xA4u;
	GameObjectType_startup(FriendlyReticleElementType_VA) = FriendlyReticleElement_Startup_VA;
	GameObjectType_shutdown(FriendlyReticleElementType_VA) = FriendlyReticleElement_Shutdown_VA;
	GameObjectType_state_machine(FriendlyReticleElementType_VA) = FriendlyReticleElement_StateMachine_VA;
	GameObjectFamily_types(family)[20] = FriendlyReticleElementType_VA;
}

/* Sets the word at 0x2229EC (MissileLockElementMissLockState) to 0. MissileLockElementStateTrackTarget
   calls it; MissileLockElementAcquireTarget and MissileLockElementMissLockSpriteUpdate clear the same
   word, and nothing reads it. */
void MissileLockElementClearMissLockState(void)
{
	MissileLockElementMissLockState = 0u;
}

/* Sets this+0x28 to the handle at edi+0x18 through ScreenElementInitialize, clears global 0x2229EC, and,
   after reading the object's field 0x44 bits 11..17 via GameObjectFromHandle, calls GameObjectDestroy
   when the value exceeds 0x3A, then sets the caller's +0x18 to -1. */
void MissileLockElementAcquireTarget(uint32_t eax, uint32_t ebx, uint32_t edi, uint32_t entry)
{
	uint32_t eax_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_lock_element = 0, player = 0, player_2 = 0;
	uint32_t saved_entry = 0;
	uint32_t jump_target = 0;

	saved_entry = entry;
	missile_lock_element = eax;
	ScreenElementInitialize(ebx, edi, 0u);
	MissileLockElement_player(missile_lock_element) = ScreenElementStart_own(edi);
	MissileLockElement_target(missile_lock_element) = 0u;
	eax_2 = GameObjectLastHandle;
	MissileLockElementMissLockState = 0u;
	player = MissileLockElement_player(missile_lock_element);
	if (player != eax_2)
		GameObjectFromHandle(player, &player_2, &ignored_2, &ignored_3);
	else
		player_2 = GameObjectLastObject;
	eax_2 = ((int32_t)Player_entity(player_2) >> 11) & 0x7Fu;
	if (eax_2 <= 0x3Au)
	{
		jump_target = MEM32(MEM8(eax_2 + 0xE65ECu) * 4u + 0xE65E4u);
		switch (jump_target)
		{
		case 0x0E65CFu:
			GameObjectDestroy(ebx, &ignored, &ignored_2, &ignored_3);
			break;
		case 0x0E65D8u:
			break;
		}
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
		return;
	}
	GameObjectDestroy(ebx, &ignored, &ignored_2, &ignored_3);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Calls GameObjectDestroy on the passed handle and sets the caller's +0x18 to -1. */
uint32_t MissileLockElementDestroyTarget(uint32_t eax, uint32_t ebx, uint32_t entry)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	GameObjectDestroy(ebx, &eax, &ignored, &ignored_2);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	return eax;
}

/* Sets the caller's +0x18 to -1, marking no target. */
void MissileLockElementClearTarget(uint32_t entry)
{
	GameObjectEntry_timer(entry) = -1;
}

/* The MissileLockElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissileLockElement_Startup(void)
{
	uint32_t eax = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, MissLock01TgaText_VA);
	vcSprite_texture(MissileLockElementMissLock01Sprite_VA) = eax;
	eax = vcRectSet(g_esp, 1u, 1u, 0x40u, 0x40u);
	eax = UiElementSetBoundsFromObject(eax, MissileLockElementMissLock01Sprite_VA, vcSprite_texture(MissileLockElementMissLock01Sprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissileLockElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissileLockElement_Shutdown(void)
{
	uint32_t eax = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(MissileLockElementMissLock01Sprite_VA);
	saved_eax = eax;
	g_eax = eax;
	eax = vcObjectRelease(saved_eax);
	return eax;
}

/* Sizes and places MissileLockElementMissLock01Sprite from the distance between the sprite and the
   target point, setting vcSprite_height/vcSprite_width to a scale clamped between 0.5 and 1.0 and
   calling QuadCenterOrigin, UiElementSetColor and QuadDrawRotated with the screen position. */
void MissileLockElementMissLockSpriteUpdate(uint32_t eax, uint32_t edi, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, eax_2 = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, vector3 = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, saved_colour = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_colour = colour;
	camera = view;
	stack_C = eax + 8u;
	ebx = stack_C;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	esi = x87_ftol(FLOAT_AT(edi));
	saved_esi = esi;
	eax_2 = x87_ftol(FLOAT_AT(edi + 8u));
	stack_C = eax_2;
	if ((int32_t)esi < 0 || Camera_viewport(camera)[2] < (int32_t)esi || (int32_t)eax_2 < 0 || Camera_viewport(camera)[3] < (int32_t)eax_2)
		return;
	f0 = x87_round(fabs(x87_float(stack)) - 5.0);
	if (!(f0 > 5.0))
		f0 = 1.0;
	else
	{
		f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
		if (f0 > 0.5)
		{
			if (!(f0 < 1.0))
				f0 = 1.0;
		}
		else
			f0 = 0.5;
	}
	f1 = x87_round((double)MissileLockElementMissLockLag + 5.0);
	if (0.0f < f1)
		f1 = 0.0f;
	MissileLockElementMissLockLag = (float)f1;
	MissileLockElementMissLockState = 0u;
	f0 = x87_round(f0 * 64.0);
	vcSprite_height(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	vcSprite_width(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	QuadCenterOrigin(MissileLockElementMissLock01Sprite_VA);
	UiElementSetColor(MissileLockElementMissLock01Sprite_VA, saved_colour);
	QuadDrawRotated(MissileLockElementMissLock01Sprite_VA, float_to_bits((float)(double)(int32_t)saved_esi), float_to_bits((float)(double)(int32_t)stack_C), 0u, &ignored, &ignored_2);
}

/* For state 0x2EE2 of MissileLockElement_StateMachine, resolves the object and its target from
   GameObject handles, projects the target with CameraProjectToScreen, checks it against the grid bounds
   in +0x2C8/+0x2CC and its distance with VectorDistance, and updates the lock sprite through
   PositionInterpolateClamped and MissileLockElementMissLockSpriteUpdate. */
void MissileLockElementStateTrackTarget(uint32_t element_object)
{
	uint8_t eax_2 = 0;
	uint32_t camera = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;
	double f0 = 0, f0_2 = 0;

	player = MissileLockElement_player(element_object);
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x24u;
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
		player_2 = eax;
	}
	else
	{
		edx = GameObjectLastObject;
		player_2 = edx;
	}
	if (player_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	player = MissileLockElement_player(element_object);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
		player = edx;
	if (Player_entity(player) != ecx)
	{
		player = MissileLockElement_player(element_object);
		if (player != ecx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = edx;
		GameObjectFromHandle(Player_entity(player), &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = edx;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	eax = VeritechGetMissileTarget(Player_entity(player_2));
	if (eax == 0u)
	{
		MissileLockElement_flags(element_object) |= 1u;
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(MissileLockElement_flags_VA(element_object)) & 1u) != 0u || MissileLockElement_target(element_object) != eax)
	{
		MissileLockElementClearMissLockState();
		MissileLockElement_flags(element_object) = (MissileLockElement_flags(element_object) & ~1u) | 2u;
		MissileLockElement_position_BITS(element_object)[0] = 0x43A00000u;
		MissileLockElement_position_BITS(element_object)[1] = 0u;
		MEM32(g_esp + 8u) = Camera_viewport(PlayerView_camera(Player_view_VA(player_2)))[3] + 0xAu;
		MissileLockElement_position(element_object)[2] = (float)(double)(int32_t)MEM32(g_esp + 8u);
	}
	MissileLockElement_target(element_object) = eax;
	ObjectHandleGetPosition(eax, g_esp + 0x18u);
	CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u, g_esp, g_esp + 4u, &ignored_3, &ebp);
	eax_2 = MEM8(MissileLockElement_flags_VA(element_object));
	MEMF(g_esp + 0xCu) = (float)(double)(int32_t)MEM32(g_esp);
	f0 = (double)(int32_t)MEM32(g_esp + 4u);
	MEM32(g_esp + 0x10u) = 0u;
	MEMF(g_esp + 0x14u) = (float)f0;
	if ((eax_2 & 2u) == 0u)
	{
		MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp);
	if ((int32_t)ecx < 0)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	camera = PlayerView_camera(Player_view_VA(player_2));
	if (Camera_viewport(camera)[2] < (int32_t)ecx)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp + 4u);
	if ((int32_t)ecx < 0 || Camera_viewport(camera)[3] < (int32_t)ecx)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	edi = element_object + 0x30u;
	f0_2 = VectorDistance(g_esp + 0xCu, edi);
	if (f0_2 <= 1e+01)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	ebp = PositionInterpolateClamped(ebp, g_esp + 0xCu, edi, g_esp + 0xCu, 0x42A00000u);
	ecx = MEM32(g_esp + 0x10u);
	edx = MEM32(g_esp + 0x14u);
	MEM32(edi) = MEM32(g_esp + 0xCu);
	MissileLockElement_position_BITS(element_object)[1] = ecx;
	MissileLockElement_position_BITS(element_object)[2] = edx;
	MissileLockElementMissLockSpriteUpdate(ebp, g_esp + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_2)), g_esp + 0x18u);
	g_esp = g_esp + 0x24u;
}

/* The MissileLockElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissileLockElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;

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
		if (id == 0x2EE2u)
		{
			MissileLockElementStateTrackTarget(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	MissileLockElementAcquireTarget(object, handle, data, game_object_entry);
	return 1u;
}

/* Registers the MissileLockElement type (ScreenElement 19), its texture miss_lock01.tga: fills its
   GameObjectType and stores it in its family. */
void MissileLockElement_Register(uint32_t family)
{
	GameObjectType_load(MissileLockElementType_VA) = 0u;
	GameObjectType_collect(MissileLockElementType_VA) = 0u;
	GameObjectType_version(MissileLockElementType_VA) = 0u;
	GameObjectType_flags(MissileLockElementType_VA) = 0u;
	GameObjectType_size(MissileLockElementType_VA) = 0x40u;
	GameObjectType_startup(MissileLockElementType_VA) = MissileLockElement_Startup_VA;
	GameObjectType_shutdown(MissileLockElementType_VA) = MissileLockElement_Shutdown_VA;
	GameObjectType_state_machine(MissileLockElementType_VA) = MissileLockElement_StateMachine_VA;
	GameObjectFamily_types(family)[19] = MissileLockElementType_VA;
}

/* The MissionMenuElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissionMenuElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, mission_menu_element = 0;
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
		if (id == 0x2EE2u)
		{
			MissionMenuScreenElementDraw(game_object_entry, ebx, ebp, object, edi);
			return 1u;
		}
		if (id != 0xFFFAu)
		{
			if (id == 0x2EE3u)
			{
				ScreenElementSelect(handle);
				MissionMenuItemUpdateScrollOffsets(saved_object);
				return 1u;
			}
			if (id != 0x2EE4u)
				return 0u;
			ScreenElementDeselect(handle);
			MissionMenuItemUpdateScrollOffsets(saved_object);
			return 1u;
		}
		mission_menu_element = object;
		MissionMenuElement_first_picture(mission_menu_element) = 0u;
		ScreenElementFreeCamera(mission_menu_element, handle);
		return 1u;
	}
	esi = object;
	MissionMenuScreenElementConstruct(handle, esi, data, game_object_entry, time);
	return 1u;
}

/* The MissionMenuElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissionMenuElement_Startup(void)
{
	uint8_t edx = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, GUIMissionMenuTgaText_VA);
	vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA) = eax;
	vcRectSet(g_esp, 0xA7u, 0x3Cu, 0xFFu, 0x7Eu);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementGUIMissionMenuSprite_VA, vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA) = eax;
	vcRectSet(g_esp, 0x10u, 0x62u, 0x20u, 0x72u);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementGUIMainMenuSprite_VA, vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA), g_esp, 0u, 0u);
	MissionMenuElementColourRed = MEM8(vcSprite_colour_top_left_VA(MissionMenuElementGUIMainMenuSprite_VA) + 0x2u);
	eax_2 = (uint16_t)vcSprite_colour_top_left(MissionMenuElementGUIMainMenuSprite_VA);
	vcSprite_height_BITS(MissionMenuElementGUIMainMenuSprite_VA) = 0x42840000u;
	vcSprite_width_BITS(MissionMenuElementGUIMainMenuSprite_VA) = 0x42B00000u;
	MissionMenuElementColourBlue = (uint8_t)eax_2;
	MissionMenuElementColourGreen = (uint8_t)(eax_2 >> 8);
	eax = vcObjectGet(1u, GUIMissionScreens16TgaText_VA);
	vcSprite_texture(MissionMenuElementPictureSprite_VA) = eax;
	vcRectSet(g_esp, 0x40u, 0x40u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementPictureSprite_VA, vcSprite_texture(MissionMenuElementPictureSprite_VA), g_esp, 0u, 0u);
	edx = (uint8_t)MissionMenuElementColourBlue;
	eax = (((MissionMenuElementColourRed & 0xFFu) | 0xFFFFDC00u) << 8) | (MissionMenuElementColourGreen & 0xFFu);
	vcSprite_width_BITS(MissionMenuElementPictureSprite_VA) = 0x42A60000u;
	vcSprite_height_BITS(MissionMenuElementPictureSprite_VA) = 0x42740000u;
	eax = UiElementSetColor(MissionMenuElementGUIMainMenuSprite_VA, (eax << 8) | (edx & 0xFFu));
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissionMenuElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissionMenuElement_Shutdown(void)
{
	uint32_t eax = 0;

	eax = vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	g_eax = eax;
	eax = vcObjectRelease(vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA));
	g_eax = eax;
	eax = vcObjectRelease(vcSprite_texture(MissionMenuElementPictureSprite_VA));
	return eax;
}

/* Registers the MissionMenuElement type (ScreenElement 18), its textures GUI_mission_menu and
   GUI_mission_screens16: the level select's list, made by LevelSelectScreenInit: fills its
   GameObjectType and stores it in its family. */
void MissionMenuElement_Register(uint32_t family)
{
	GameObjectType_load(MissionMenuElementType_VA) = 0u;
	GameObjectType_collect(MissionMenuElementType_VA) = 0u;
	GameObjectType_version(MissionMenuElementType_VA) = 0u;
	GameObjectType_flags(MissionMenuElementType_VA) = 0u;
	GameObjectType_size(MissionMenuElementType_VA) = 0x84u;
	GameObjectType_startup(MissionMenuElementType_VA) = MissionMenuElement_Startup_VA;
	GameObjectType_shutdown(MissionMenuElementType_VA) = MissionMenuElement_Shutdown_VA;
	GameObjectType_state_machine(MissionMenuElementType_VA) = MissionMenuElement_StateMachine_VA;
	GameObjectFamily_types(family)[18] = MissionMenuElementType_VA;
}

/* Gives a MissionMenuElement its two pictures (+0x2C and +0x30, each set to 88 by 66) and clears its
   state when it has no second one; LevelSelectScreenShowLevel calls it for the level's node. */
void MissionMenuElementSetPictures(uint32_t element_handle, uint32_t first_picture, uint32_t second_picture)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, mission_menu_element = 0, second_picture_2 = 0;
	uint32_t saved_second_picture = 0, saved_first_picture = 0;

	saved_first_picture = first_picture;
	saved_second_picture = second_picture;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	edx = saved_second_picture;
	ecx = saved_first_picture;
	esi = 0u;
	MissionMenuElement_first_picture(mission_menu_element) = ecx;
	MissionMenuElement_second_picture(mission_menu_element) = edx;
	if (edx == 0u)
	{
		MissionMenuElement_second_shown(mission_menu_element) = esi;
		MissionMenuElement_first_offset_x_BITS(mission_menu_element) = esi;
		MEM32(mission_menu_element + 0x48u) = esi;
		MissionMenuElement_first_offset_y_BITS(mission_menu_element) = esi;
		MissionMenuElement_second_offset_x_BITS(mission_menu_element) = esi;
		MEM32(mission_menu_element + 0x54u) = esi;
		MissionMenuElement_second_offset_y_BITS(mission_menu_element) = esi;
	}
	else
		MissionMenuElement_second_shown(mission_menu_element) = 1u;
	edx = 0x42840000u;
	if (ecx != esi)
	{
		MEM32(ecx + 8u) = 0x42B00000u;
		vcSprite_height_BITS(MissionMenuElement_first_picture(mission_menu_element)) = edx;
	}
	second_picture_2 = MissionMenuElement_second_picture(mission_menu_element);
	if (second_picture_2 != esi)
	{
		vcSprite_width_BITS(second_picture_2) = 0x42B00000u;
		vcSprite_height_BITS(MissionMenuElement_second_picture(mission_menu_element)) = edx;
	}
	MissionMenuElement_first_scroll_step(mission_menu_element) = esi;
	MissionMenuElement_second_scroll_step(mission_menu_element) = esi;
	MissionMenuElement_blank_quad(mission_menu_element) = esi;
	MissionMenuElement_first_scroll(mission_menu_element) = 0xDC;
	MissionMenuElement_second_scroll(mission_menu_element) = 0xDC;
}

/* Initializes the screen element through ScreenElementInitialize, copies its template field 0x18 to
   0x28, clears a 30-entry array of 12-byte records at offset 0x2C, and sets the template's field 0x18 to
   -1. */
void TargetMarkerElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t entry)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;

	saved_entry = entry;
	ebx = 0u;
	ScreenElementInitialize(eax, edi, 0u);
	TargetMarkerElement_player(esi) = ScreenElementStart_own(edi);
	TargetMarkerElement_point_count(esi) = 0;
	eax_2 = esi + 0x30u;
	ecx = 0x1Eu;
	do
	{
		MEM32(eax_2 - 4u) = ebx;
		MEM32(eax_2) = ebx;
		MEM32(eax_2 + 4u) = ebx;
		t1 = ecx;
		ecx = t1 - 1u;
		eax_2 += 0xCu;
	} while (t1 != 1u);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The TargetMarkerElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TargetMarkerElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, RetTrack2TgaText_VA);
	vcSprite_texture(TargetMarkerTrackSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored, TargetMarkerTrackSprite_VA, vcSprite_texture(TargetMarkerTrackSprite_VA), g_esp, 0u, 0u);
	eax = QuadCenterOrigin(TargetMarkerTrackSprite_VA);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TargetMarkerElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetMarkerElement_Shutdown(void)
{
	uint32_t eax = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(TargetMarkerTrackSprite_VA);
	if (eax != 0u)
	{
		saved_eax = eax;
		g_eax = eax;
		eax = vcObjectRelease(saved_eax);
	}
	return eax;
}

/* Appends the three floats at arg0 to the capped point history at edx+0x2C (count in edx+0x194, dropping
   the oldest once 0x1E is reached) and writes the average of the stored points back through arg0. */
void PointHistoryAddAndAverage(uint32_t edx, uint32_t point)
{
	uint8_t ebx = 0;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_point = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_point = point;
	ecx = MEM32(edx + 0x194u);
	eax = point;
	if (ecx != 0x1Eu)
	{
		if ((int32_t)ecx <= 0x1E)
		{
			MEM32(edx + ecx * 3u * 4u + 0x2Cu) = MEM32(eax);
			MEM32(edx + (MEM32(edx + 0x194u) + 4u) * 3u * 4u) = MEM32(eax + 4u);
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x34u) = MEM32(eax + 8u);
			eax = MEM32(edx + 0x194u) + 1u;
		}
		else
		{
			ecx = (ecx * 3u - 6u) << 2;
			ebx = (uint8_t)ecx;
			ecx = ecx >> 2;
			esi = edx + 0x44u;
			edi = edx + 0x2Cu;
			x86_rep_movs32(edi, esi, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x14u) = MEM32(eax);
			MEM32(edx + (MEM32(edx + 0x194u) + 2u) * 3u * 4u) = MEM32(eax + 4u);
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x1Cu) = MEM32(eax + 8u);
			eax = MEM32(edx + 0x194u) - 1u;
		}
		MEM32(edx + 0x194u) = eax;
	}
	else
	{
		x86_rep_movs32(edx + 0x2Cu, edx + 0x38u, 0x57u);
		MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x20u) = MEM32(eax);
		MEM32(edx + (MEM32(edx + 0x194u) + 3u) * 3u * 4u) = MEM32(eax + 4u);
		MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x28u) = MEM32(eax + 8u);
	}
	eax = MEM32(edx + 0x194u);
	esi = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	if ((int32_t)eax > 0)
	{
		MEM32(g_esp + 8u) = g_esp + 0xCu;
		MEM32(g_esp) = g_esp + 0xCu;
		edi = edx + 0x2Cu;
		do
		{
			MEM32(g_esp + 4u) = edi;
			ebx_2 = MEM32(g_esp + 8u);
			ecx = MEM32(g_esp + 4u);
			eax = MEM32(g_esp);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			edi += 0xCu;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(edx + 0x194u));
	}
	f0 = (double)(int32_t)MEM32(edx + 0x194u);
	MEM32(g_esp + 4u) = g_esp + 0xCu;
	MEMF(g_esp + 8u) = (float)x87_round(1.0 / f0);
	ebx_2 = MEM32(g_esp + 4u);
	eax = saved_point;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 8u));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 8u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	g_esp = g_esp + 0x18u;
}

/* Resolves the object at ebp+0x28 and its target via GameObjectFromHandle and ObjectGetTargetHandle,
   projects the screen rect with CameraProjectToScreen, and passes the result through
   PointHistoryAddAndAverage and ScreenMarkerDrawByDistance to draw the target's screen marker. */
void TargetScreenMarkerDraw(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t own_handle, uint32_t element, uint32_t data, uint32_t time, uint32_t sender)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = own_handle;
	MEM32(g_esp + 0xCu) = element;
	MEM32(g_esp + 0x10u) = data;
	MEM32(g_esp + 0x14u) = time;
	MEM32(g_esp + 0x18u) = sender;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x2Cu);
	eax = MEM32(ebp_2 + 0x28u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi_2 = GameObjectLastObject;
		g_esp = g_esp + 4u;
		edi_2 = eax;
	}
	else
	{
		esi_2 = GameObjectLastObject;
		edi_2 = esi_2;
	}
	if (edi_2 != 0u)
	{
		eax = MEM32(ebp_2 + 0x28u);
		if (eax != ecx)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
			ecx = GameObjectLastHandle;
			esi_2 = GameObjectLastObject;
			g_esp = g_esp + 4u;
		}
		else
			eax = esi_2;
		if (MEM32(eax + 0x44u) != ecx)
		{
			eax = MEM32(ebp_2 + 0x28u);
			if (eax != ecx)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(eax + 0x44u);
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
			esi_2 = eax;
		}
		if (esi_2 != 0u)
		{
			ecx = MEM32(edi_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			ObjectGetTargetHandle(MEM32(g_esp), MEM32(g_esp + 4u), &eax, &ignored);
			g_esp = g_esp + 8u;
			if (eax != 0u)
			{
				t1 = GameObjectLastHandle;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx;
				if (eax != t1)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
					g_esp = g_esp + 4u;
					ebx_2 = eax;
				}
				else
					ebx_2 = GameObjectLastObject;
				eax = MEM32(MEM32(esi_2 + 0xACu) + 0x14u);
				if (eax != 0u)
				{
					edx = MEM32(eax);
					ecx = g_esp + 0x20u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					WeaponComputeInterceptAimPoint(eax, ecx, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
					g_esp = g_esp + 0x10u;
				}
				eax = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				PointHistoryAddAndAverage(ebp_2, MEM32(g_esp));
				ecx = g_esp + 0x14u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				ecx = MEM32(edi_2 + 0x50u);
				edx = g_esp + 0x40u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				eax = g_esp + 0x2Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				CameraProjectToScreen(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ebp_2);
				ecx = MEM32(g_esp + 0x4Cu);
				g_esp = g_esp + 0x14u;
				if ((int32_t)ecx < 0)
				{
					eax = MEM32(edi_2 + 0x50u);
					if ((int32_t)MEM32(eax + 0x2C8u) <= (int32_t)ecx)
					{
						ecx = MEM32(g_esp + 0x10u);
						if ((int32_t)ecx >= 0 || (int32_t)ecx < (int32_t)MEM32(eax + 0x2CCu))
						{
							f0 = (double)(int32_t)MEM32(g_esp + 0x38u);
							edx = MEM32(edi_2 + 0x50u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebx_2 + 8u;
							MEMF(g_esp + 0x18u) = (float)f0;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx;
							f0 = (double)(int32_t)MEM32(g_esp + 0x18u);
							MEM32(g_esp + 0x20u) = 0u;
							MEMF(g_esp + 0x24u) = (float)f0;
							ScreenMarkerDrawByDistance(esi_2, g_esp + 0x1Cu, MEM32(g_esp), MEM32(g_esp + 4u));
							g_esp = g_esp + 8u;
						}
						g_esp = g_esp + 4u;
						g_esp = g_esp + 4u;
						g_esp = g_esp + 4u;
						g_esp = g_esp + 4u;
						g_esp = g_esp + 0x1Cu;
						g_esp = g_esp + 0x1Cu;
						return;
					}
				}
				f0 = (double)(int32_t)MEM32(g_esp + 0x38u);
				edx = MEM32(edi_2 + 0x50u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2 + 8u;
				MEMF(g_esp + 0x18u) = (float)f0;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				f0 = (double)(int32_t)MEM32(g_esp + 0x18u);
				MEM32(g_esp + 0x20u) = 0u;
				MEMF(g_esp + 0x24u) = (float)f0;
				ScreenMarkerDrawByDistance(esi_2, g_esp + 0x1Cu, MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp + 8u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				g_esp = g_esp + 0x1Cu;
				return;
			}
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	g_esp = g_esp + 0x1Cu;
}

/* The TargetMarkerElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TargetMarkerElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t ecx = 0, element = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
	uint32_t saved_data = 0;

	saved_data = data;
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
		if (id != 0x2EE2u)
		{
			if (id != 0xFFFAu)
				return 0u;
			ScreenElementFreeCamera(game_object_entry, handle);
			return 1u;
		}
		ecx = time;
		element = object;
		TargetScreenMarkerDraw(ebx, ebp, sender, edi, game_object_entry, handle, element, saved_data, ecx, sender);
		return 1u;
	}
	TargetMarkerElementStart(handle, object, data, game_object_entry);
	return 1u;
}

/* Registers the TargetMarkerElement type (ScreenElement 17), its texture ret_track2:
   TargetScreenMarkerDraw: fills its GameObjectType and stores it in its family. */
void TargetMarkerElement_Register(uint32_t family)
{
	GameObjectType_load(TargetMarkerElementType_VA) = 0u;
	GameObjectType_collect(TargetMarkerElementType_VA) = 0u;
	GameObjectType_version(TargetMarkerElementType_VA) = 0u;
	GameObjectType_flags(TargetMarkerElementType_VA) = 0u;
	GameObjectType_size(TargetMarkerElementType_VA) = 0x198u;
	GameObjectType_startup(TargetMarkerElementType_VA) = TargetMarkerElement_Startup_VA;
	GameObjectType_shutdown(TargetMarkerElementType_VA) = TargetMarkerElement_Shutdown_VA;
	GameObjectType_state_machine(TargetMarkerElementType_VA) = TargetMarkerElement_StateMachine_VA;
	GameObjectFamily_types(family)[17] = TargetMarkerElementType_VA;
}

/* The VersusKillsElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t VersusKillsElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			VersusKillsDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the VersusKillsElement type (ScreenElement 16), a number: Stats' tally 0x41 for the first
   player's, 0x42 for the second's, the kills EntityTakeDamage counts against VersusKillLimit
   (VersusKillsDraw): fills its GameObjectType and stores it in its family. */
void VersusKillsElement_Register(uint32_t family)
{
	GameObjectType_load(VersusKillsElementType_VA) = 0u;
	GameObjectType_collect(VersusKillsElementType_VA) = 0u;
	GameObjectType_version(VersusKillsElementType_VA) = 0u;
	GameObjectType_flags(VersusKillsElementType_VA) = 0u;
	GameObjectType_size(VersusKillsElementType_VA) = 0x2Cu;
	GameObjectType_startup(VersusKillsElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(VersusKillsElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(VersusKillsElementType_VA) = VersusKillsElement_StateMachine_VA;
	GameObjectFamily_types(family)[16] = VersusKillsElementType_VA;
}

/* Resets the four corner angles of the target lock bracket for one target index (index*16 into the
   0x222C48 table) to 45, 0, -45, -45. */
void TargetLockResetCornerAngles(uint32_t eax)
{
	eax = eax << 4;
	MEM32(eax + TargetLockCornerAngles_VA) = 0x42340000u;
	MEM32(eax + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) = 0u;
	MEM32(eax + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) = 0xC2340000u;
	MEM32(eax + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) = 0xC2340000u;
}

/* Attaches the passed handle via ScreenElementInitialize, sets the element's handle/flags, then fills
   the 16-byte default rect slots at 0x222C4C for each child reached by walking GameObjectFromHandle's
   +0x44 chain up to the count at +0x264, and sets the passed element's +0x18 to -1. */
void TargetReticleElementStart(uint32_t eax, uint32_t ecx, uint32_t edi, uint32_t entry)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_3 = 0, player = 0, screen_element_start = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebx = 0u;
	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	eax_2 = TargetReticleElement_flags(edi) | 1u;
	TargetReticleElement_player(edi) = ScreenElementStart_own(screen_element_start);
	TargetReticleElement_target(edi) = 0u;
	TargetReticleElement_flags(edi) = eax_2;
	TargetReticleElement_lock(edi) = 0;
	edx = GameObjectLastObject;
	esi = TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA);
	ebp = 0xC2340000u;
	ecx_2 = GameObjectLastHandle;
	for (;;)
	{
		player = TargetReticleElement_player(edi);
		if (player != ecx_2)
		{
			GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			edx = GameObjectLastObject;
		}
		else
			eax_2 = edx;
		if (MEM32(eax_2 + 0x44u) != ecx_2)
		{
			player = TargetReticleElement_player(edi);
			if (player != ecx_2)
				GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
			else
				eax_2 = edx;
			GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			edx = GameObjectLastObject;
		}
		else
			eax_2 = edx;
		if ((int32_t)MEM32(eax_2 + 0x264u) <= (int32_t)ebx)
			break;
		MEM32(esi - 4u) = 0x42340000u;
		MEM32(esi) = 0u;
		MEM32(esi + 4u) = ebp;
		MEM32(esi + 8u) = ebp;
		esi += 0x10u;
		ebx++;
	}
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The TargetReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TargetReticleElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, RetCircleActiveDotTgaText_VA);
	vcSprite_texture(TargetReticleActiveDotSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0xDu, 0xDu);
	UiElementSetBoundsFromObject(ignored, TargetReticleActiveDotSprite_VA, vcSprite_texture(TargetReticleActiveDotSprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(TargetReticleActiveDotSprite_VA);
	eax = vcObjectGet(1u, Ret2LockedSolidTgaText_VA);
	vcSprite_texture(TargetReticleLockedSolidSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x10u, 0x10u);
	UiElementSetBoundsFromObject(ignored, TargetReticleLockedSolidSprite_VA, vcSprite_texture(TargetReticleLockedSolidSprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(TargetReticleLockedSolidSprite_VA);
	eax = vcObjectGet(1u, Ret2Piece1TgaText_VA);
	vcSprite_texture(TargetReticleBracket1Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket1Sprite_VA, vcSprite_texture(TargetReticleBracket1Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, Ret2Piece2TgaText_VA);
	vcSprite_texture(TargetReticleBracket2Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket2Sprite_VA, vcSprite_texture(TargetReticleBracket2Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(TargetReticleBracket2Sprite_VA);
	eax = vcObjectGet(1u, Ret2Piece3TgaText_VA);
	vcSprite_texture(TargetReticleBracket3Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket3Sprite_VA, vcSprite_texture(TargetReticleBracket3Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(TargetReticleBracket3Sprite_VA);
	eax = vcObjectGet(1u, Ret2Piece4aTgaText_VA);
	vcSprite_texture(TargetReticleBracket4aSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket4aSprite_VA, vcSprite_texture(TargetReticleBracket4aSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, Ret2Piece4bTgaText_VA);
	vcSprite_texture(TargetReticleBracket4bSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket4bSprite_VA, vcSprite_texture(TargetReticleBracket4bSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, RetTrack2TgaText_VA);
	vcSprite_texture(TargetReticleTrackSprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored, TargetReticleTrackSprite_VA, vcSprite_texture(TargetReticleTrackSprite_VA), g_esp, 0u, 0u);
	eax = QuadCenterOrigin(TargetReticleTrackSprite_VA);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TargetReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetReticleElement_Shutdown(void)
{
	uint32_t eax = 0;

	vcObjectRelease(vcSprite_texture(TargetReticleActiveDotSprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket1Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket2Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket3Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket4aSprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket4bSprite_VA));
	eax = vcSprite_texture(TargetReticleTrackSprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	g_eax = eax;
	eax = vcObjectRelease(vcSprite_texture(TargetReticleLockedSolidSprite_VA));
	return eax;
}

/* Projects a 3D point to screen space, rejects it against the TargetLockUpdate manager bounds at
   +0x2C8/+0x2CC, then sizes a quad by distance-derived alpha and draws it with QuadDrawClipped. */
void TargetLockDrawMarker(uint32_t eax, uint32_t edi, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, eax_2 = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector3 = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, saved_colour = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_colour = colour;
	camera = view;
	stack_C = eax + 8u;
	ebx = stack_C;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	esi = x87_ftol(FLOAT_AT(edi));
	saved_esi = esi;
	eax_2 = x87_ftol(FLOAT_AT(edi + 8u));
	stack_C = eax_2;
	if ((int32_t)esi < 0 || Camera_viewport(camera)[2] < (int32_t)esi || (int32_t)eax_2 < 0 || Camera_viewport(camera)[3] < (int32_t)eax_2)
		return;
	f0 = x87_round(fabs(x87_float(stack)) - 5.0);
	if (!(f0 > 5.0))
	{
		f0 = 1.0;
		f0 = x87_round(f0 * 64.0);
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(TargetReticleTrackSprite_VA);
		UiElementSetColor(TargetReticleTrackSprite_VA, saved_colour);
		QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)saved_esi), float_to_bits((float)(double)(int32_t)stack_C), &ignored, &ignored_2, &ignored_3);
		return;
	}
	f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
	if (f0 > 0.5)
	{
		if (f0 < 1.0)
		{
			f0 = x87_round(f0 * 64.0);
			vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
			QuadCenterOrigin(TargetReticleTrackSprite_VA);
			UiElementSetColor(TargetReticleTrackSprite_VA, saved_colour);
			QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)saved_esi), float_to_bits((float)(double)(int32_t)stack_C), &ignored, &ignored_2, &ignored_3);
			return;
		}
		f0 = 1.0;
		f0 = x87_round(f0 * 64.0);
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(TargetReticleTrackSprite_VA);
		UiElementSetColor(TargetReticleTrackSprite_VA, saved_colour);
		QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)saved_esi), float_to_bits((float)(double)(int32_t)stack_C), &ignored, &ignored_2, &ignored_3);
		return;
	}
	f0 = 0.5;
	f0 = x87_round(f0 * 64.0);
	vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
	vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
	QuadCenterOrigin(TargetReticleTrackSprite_VA);
	UiElementSetColor(TargetReticleTrackSprite_VA, saved_colour);
	QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)saved_esi), float_to_bits((float)(double)(int32_t)stack_C), &ignored, &ignored_2, &ignored_3);
}

/* Computes distance-based bracket alpha and the four clamped corner angles, then draws the four bracket
   edges with QuadDrawRotated and the two corner ticks with QuadDrawClipped. */
void TargetLockDrawBracket(uint32_t eax, uint32_t colour, uint32_t view, uint32_t entity, uint32_t target_position, uint32_t arg4)
{
	uint32_t camera = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity_2 = 0, esi = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launcher_spec = 0, range = 0, vector3 = 0;
	uint32_t stack = 0, saved_esi = 0, saved_ebx = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_1FFFF0 = 0, stack_1FFFF8 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_1FFFF8 = entity;
	stack_1FFFF0 = arg4;
	ebp = colour;
	edi = eax;
	stack_18 = stack_1FFFF8 + 8u;
	ebx = stack_18;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack_1C = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	ebx = stack_1FFFF0;
	stack_18 = float_to_bits((float)fabs(x87_float(stack_1C)));
	esi = x87_ftol(FLOAT_AT(ebx));
	ebx = x87_ftol(FLOAT_AT(ebx + 8u));
	if ((int32_t)esi >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)esi || (int32_t)ebx < 0 || Camera_viewport(camera)[3] < (int32_t)ebx)
			return;
		stack_10 = esi;
		f0 = x87_round(x87_float(stack_18) - 5.0);
		stack_14 = ebx;
		if (!(f0 > 5.0))
			stack_1FFFF0 = 0x3F800000u;
		else
		{
			f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
			if (!(f0 > 0.5))
				stack_1FFFF0 = 0x3F000000u;
			else
			{
				stack_1FFFF0 = float_to_bits((float)f0);
				if (!(x87_float(stack_1FFFF0) < 1.0))
					stack_1FFFF0 = 0x3F800000u;
			}
		}
		f0 = x87_round(x87_float(stack_1FFFF0) * 64.0);
		stack = float_to_bits((float)f0);
		eax_2 = x87_ftol(f0);
		f0 = 1.2e+03;
		esi -= eax_2;
		ebx -= eax_2;
		entity_2 = stack_1FFFF8;
		gun_spec = Entity_gun_spec(entity_2);
		saved_esi = esi;
		saved_ebx = ebx;
		if (gun_spec != 0u)
			f0 = FLOAT_AT(WeaponSpec_range(gun_spec));
		launcher_spec = Entity_launcher_spec(entity_2);
		if (launcher_spec != 0u)
		{
			range = WeaponSpec_range(launcher_spec);
			if (!(f0 < FLOAT_AT(range)))
				f0 = FLOAT_AT(range);
		}
		if (!(x87_float(stack_18) <= f0))
		{
			stack_24 = 0x42340000u;
			stack_20 = 0u;
			stack_1C = 0xC2340000u;
			stack_18 = 0xC2340000u;
		}
		else
		{
			f0 = x87_round(FLOAT_AT(WeaponSpec_range(gun_spec)) * 0.5);
			f1 = x87_round(x87_float(stack_18) - f0);
			if (f1 < 0.0f)
				f1 = 0.0f;
			f0 = x87_round(x87_round(f1 / f0) * 1e+01);
			if (!(f0 < 1.0))
				f0 = 1.0;
			f1 = x87_round(9e+01 * f0);
			if (f1 < 9e+01)
			{
				if (!(f1 > 0.0f))
					f1 = 0.0f;
			}
			else
				f1 = 9e+01;
			stack_24 = float_to_bits((float)x87_round(f1 - 45.0));
			f1 = x87_round(1.8e+02 * f0);
			if (f1 < 1.8e+02)
			{
				if (!(f1 > 0.0f))
					f1 = 0.0f;
			}
			else
				f1 = 1.8e+02;
			stack_20 = float_to_bits((float)x87_round(1.8e+02 - f1));
			f0 = x87_round(f0 * 51.3f);
			if (f0 < 51.3f)
			{
				if (!(f0 > 0.0f))
					f0 = 0.0f;
			}
			else
				f0 = 51.3f;
			f0 = x87_round(51.3f - f0);
			ecx = edi << 4;
			stack_1C = float_to_bits((float)x87_round(f0 - 45.0));
			stack_18 = float_to_bits((float)x87_round(-f0 - 45.0));
			f0 = x87_round(FLOAT_AT(ecx + TargetLockCornerAngles_VA) - 5.0);
			if (!(x87_float(stack_24) > f0))
				stack_24 = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(ecx + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) + 5.0);
			if (!(x87_float(stack_20) < f0))
				stack_20 = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(ecx + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) + 5.0);
			if (!(x87_float(stack_1C) < f0))
				stack_1C = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(ecx + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) - 5.0);
			if (!(x87_float(stack_18) > f0))
				stack_18 = float_to_bits((float)f0);
		}
		f0 = x87_round(x87_float(stack_1FFFF0) * 128.0);
		eax_2 = edi << 4;
		MEM32(eax_2 + TargetLockCornerAngles_VA) = stack_24;
		vcSprite_height(TargetReticleBracket1Sprite_VA) = (float)f0;
		stack_1FFFF8 = float_to_bits((float)f0);
		MEM32(eax_2 + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) = stack_20;
		vcSprite_width(TargetReticleBracket1Sprite_VA) = (float)f0;
		MEM32(eax_2 + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) = stack_1C;
		MEM32(eax_2 + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) = stack_18;
		QuadCenterOrigin(TargetReticleBracket1Sprite_VA);
		UiElementSetColor(TargetReticleBracket1Sprite_VA, ebp);
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		esi = stack_14;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		edi = stack_10;
		QuadDrawRotated(TargetReticleBracket1Sprite_VA, edi, esi, 0xC2340000u, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		vcSprite_height_BITS(TargetReticleBracket2Sprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket2Sprite_VA) = eax_2;
		QuadCenterOrigin(TargetReticleBracket2Sprite_VA);
		UiElementSetColor(TargetReticleBracket2Sprite_VA, ebp);
		QuadDrawRotated(TargetReticleBracket2Sprite_VA, edi, esi, stack_24, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		vcSprite_height_BITS(TargetReticleBracket3Sprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket3Sprite_VA) = eax_2;
		QuadCenterOrigin(TargetReticleBracket3Sprite_VA);
		UiElementSetColor(TargetReticleBracket3Sprite_VA, ebp);
		QuadDrawRotated(TargetReticleBracket3Sprite_VA, edi, esi, stack_20, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		vcSprite_height_BITS(TargetReticleBracket4aSprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket4aSprite_VA) = eax_2;
		QuadCenterOrigin(TargetReticleBracket4aSprite_VA);
		UiElementSetColor(TargetReticleBracket4aSprite_VA, ebp);
		QuadDrawRotated(TargetReticleBracket4aSprite_VA, edi, esi, stack_1C, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		vcSprite_height_BITS(TargetReticleBracket4bSprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket4bSprite_VA) = eax_2;
		QuadCenterOrigin(TargetReticleBracket4bSprite_VA);
		UiElementSetColor(TargetReticleBracket4bSprite_VA, ebp);
		QuadDrawRotated(TargetReticleBracket4bSprite_VA, edi, esi, stack_18, &ignored, &ignored_2);
		if (x87_float(stack_24) == -45.0)
		{
			f0 = x87_round(x87_float(stack_1FFFF0) * 13.0);
			vcSprite_height(TargetReticleActiveDotSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleActiveDotSprite_VA) = (float)f0;
			QuadCenterOrigin(TargetReticleActiveDotSprite_VA);
			UiElementSetColor(TargetReticleActiveDotSprite_VA, ebp);
			stack_1FFFF8 = float_to_bits((float)(double)(int32_t)saved_ebx);
			stack_18 = float_to_bits((float)(double)(int32_t)saved_esi);
			QuadDrawClipped(TargetReticleActiveDotSprite_VA, float_to_bits((float)x87_round(x87_float(stack_18) + x87_float(stack))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 23.0) + x87_float(stack_1FFFF8))), &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF0) * 16.0);
			vcSprite_height(TargetReticleLockedSolidSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleLockedSolidSprite_VA) = (float)f0;
			QuadCenterOrigin(TargetReticleLockedSolidSprite_VA);
			UiElementSetColor(TargetReticleLockedSolidSprite_VA, ebp);
			QuadDrawClipped(TargetReticleLockedSolidSprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 65.0) + x87_float(stack_18))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 7.0) + x87_float(stack_1FFFF8))), &ignored, &ignored_2, &ignored_3);
		}
	}
}

/* Updates a lock-on state (flags at +0x2C, target pointer at +0x40, aim vector at +0x34..0x3C, part
   count at +0x30): resolves the handle at esi+0x28 and its linked object at +0x44, finds a lock
   candidate via ObjectGetTargetHandle, then checks the candidate and each of its parts (count at +0x1A4,
   parts via EntityLockOnGetHandle) against the view bounds at +0x2C8/+0x2CC and the distance threshold
   of 10.0 from VectorDistance, storing the aim direction from PositionInterpolateClamped and spawning
   lock effects via TargetLockDrawBracket/TargetLockDrawMarker; clears the lock via
   TargetLockResetCornerAngles when the target is lost. */
void TargetLockUpdate(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lock = 0, player = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	player = TargetReticleElement_player(esi);
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	if (player != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
		ebx_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
	{
		edx = GameObjectLastObject;
		ebx_2 = edx;
	}
	ebp_2 = 0u;
	if (ebx_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x34u;
		return;
	}
	player = TargetReticleElement_player(esi);
	if (player != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
		g_esp = g_esp + 4u;
	}
	else
		eax = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (MEM32(eax + 0x44u) != ecx)
	{
		player = TargetReticleElement_player(esi);
		if (player != ecx)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = player;
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(eax + 0x44u);
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		MEM32(g_esp + 0xCu) = eax;
		edi_2 = eax;
	}
	else
	{
		edi_2 = edx;
		MEM32(g_esp + 0xCu) = edi_2;
	}
	if (edi_2 == ebp_2)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x34u;
		return;
	}
	ecx = MEM32(ebx_2 + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	ObjectGetTargetHandle(MEM32(g_esp), MEM32(g_esp + 4u), &eax, &ignored);
	edx = eax;
	g_esp = g_esp + 8u;
	if (edx != ebp_2)
	{
		if (TargetReticleElement_target(esi) != edx)
			TargetLockResetCornerAngles(0u);
		flags = TargetReticleElement_flags(esi);
		TargetReticleElement_target(esi) = edx;
		if ((flags & 1u) != 0u)
		{
			TargetReticleElement_flags(esi) = (flags & ~1u) | 2u;
			TargetReticleElement_position_BITS(esi)[0] = 0x43A00000u;
			TargetReticleElement_position_BITS(esi)[1] = ebp_2;
			MEM32(g_esp + 0x18u) = MEM32(MEM32(ebx_2 + 0x50u) + 0x2CCu) + 0xAu;
			TargetReticleElement_position(esi)[2] = (float)(double)(int32_t)MEM32(g_esp + 0x18u);
		}
		eax = g_esp + 0x34u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		EntityGetPosition(MEM32(g_esp), MEM32(g_esp + 4u));
		ecx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		ecx = MEM32(ebx_2 + 0x50u);
		edx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		CameraProjectToScreen(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ebp_2);
		f0 = (double)(int32_t)MEM32(g_esp + 0x28u);
		eax_2 = MEM8(TargetReticleElement_flags_VA(esi));
		g_esp = g_esp + 0x18u;
		MEMF(g_esp + 0x1Cu) = (float)f0;
		f1 = (double)(int32_t)MEM32(g_esp + 0x14u);
		MEM32(g_esp + 0x20u) = 0u;
		MEMF(g_esp + 0x24u) = (float)f1;
		t1 = f1;
		MEMF(g_esp + 0x28u) = (float)f0;
		MEMF(g_esp + 0x30u) = (float)t1;
		if ((eax_2 & 2u) != 0u)
		{
			ecx = MEM32(g_esp + 0x10u);
			if ((int32_t)ecx < (int32_t)ebp_2)
			{
				TargetReticleElement_flags(esi) &= ~2u;
				TargetLockResetCornerAngles(0u);
				TargetReticleElement_lock(esi) = 1;
			}
			else
			{
				eax = MEM32(ebx_2 + 0x50u);
				if ((int32_t)MEM32(eax + 0x2C8u) < (int32_t)ecx)
				{
					TargetReticleElement_flags(esi) &= ~2u;
					TargetLockResetCornerAngles(0u);
					TargetReticleElement_lock(esi) = 1;
				}
				else
				{
					ecx = MEM32(g_esp + 0x14u);
					if ((int32_t)ecx < (int32_t)ebp_2 || (int32_t)MEM32(eax + 0x2CCu) < (int32_t)ecx)
					{
						TargetReticleElement_flags(esi) &= ~2u;
						TargetLockResetCornerAngles(0u);
						TargetReticleElement_lock(esi) = 1;
					}
					else
					{
						ebp_2 = esi + 0x34u;
						edx = g_esp + 0x1Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						f0_2 = VectorDistance(MEM32(g_esp), MEM32(g_esp + 4u));
						g_esp = g_esp + 8u;
						if (f0_2 <= 1e+01)
						{
							TargetReticleElement_flags(esi) &= ~2u;
							TargetLockResetCornerAngles(0u);
							TargetReticleElement_lock(esi) = 1;
						}
						else
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x42A00000u;
							eax = g_esp + 0x20u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							ecx = g_esp + 0x24u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							ebp_2 = PositionInterpolateClamped(ebp_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
							eax = MEM32(g_esp + 0x30u);
							ecx = MEM32(g_esp + 0x34u);
							MEM32(ebp_2) = MEM32(g_esp + 0x2Cu);
							TargetReticleElement_position_BITS(esi)[1] = eax;
							TargetReticleElement_position_BITS(esi)[2] = ecx;
							g_esp = g_esp + 0x10u;
						}
					}
				}
			}
		}
		ecx = MEM32(ebx_2 + 0x50u);
		edx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x38u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xFAFF0000u;
		TargetLockDrawBracket(0u, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
		ecx = (int16_t)MEM16(edi_2 + 0x1A4u);
		eax = TargetReticleElement_lock(esi);
		g_esp = g_esp + 0x14u;
		MEM32(g_esp + 0x18u) = ecx;
		if ((int32_t)ecx <= (int32_t)eax)
			eax = ecx;
		TargetReticleElement_lock(esi) = eax;
		if ((int32_t)ecx <= 1)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x34u;
			return;
		}
		ebp_2 = 1u;
		do
		{
			if ((int32_t)MEM32(edi_2 + 0x264u) <= (int32_t)ebp_2 || TargetReticleElement_lock(esi) < (int32_t)ebp_2)
				break;
			eax = MEM32(ebx_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 1u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = EntityLockOnGetHandle(MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			g_esp = g_esp + 0xCu;
			if (eax != 0u)
			{
				ecx = g_esp + 0x34u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				EntityGetPosition(MEM32(g_esp), MEM32(g_esp + 4u));
				edx = g_esp + 0x1Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				edx = MEM32(ebx_2 + 0x50u);
				eax = g_esp + 0x1Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				ecx = g_esp + 0x44u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				CameraProjectToScreen(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ebp_2);
				f0 = (double)(int32_t)MEM32(g_esp + 0x28u);
				lock = TargetReticleElement_lock(esi);
				g_esp = g_esp + 0x18u;
				MEMF(g_esp + 0x1Cu) = (float)f0;
				f1 = (double)(int32_t)MEM32(g_esp + 0x14u);
				MEM32(g_esp + 0x20u) = 0u;
				MEMF(g_esp + 0x24u) = (float)f1;
				if (ebp_2 != lock)
				{
					MEM32(g_esp + 0x30u) = MEM32(g_esp + 0x24u);
					edx = MEM32(ebx_2 + 0x50u);
					MEMF(g_esp + 0x28u) = (float)f0;
					eax = g_esp + 0x1Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					ecx = g_esp + 0x38u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFAF2FE28u;
					TargetLockDrawBracket(ebp_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
					g_esp = g_esp + 0x14u;
				}
				else
				{
					flags = TargetReticleElement_flags(esi);
					if ((flags & 4u) == 0u)
					{
						if ((flags & 8u) == 0u)
						{
							ecx = MEM32(g_esp + 0x28u);
							edx = MEM32(g_esp + 0x30u);
							TargetReticleElement_flags(esi) = flags | 8u;
							edi_2 = esi + 0x34u;
							eax = g_esp + 0x34u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							eax = MEM32(g_esp + 0x10u);
							MEM32(edi_2) = ecx;
							TargetReticleElement_position_BITS(esi)[1] = 0u;
							TargetReticleElement_position_BITS(esi)[2] = edx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(ebx_2 + 0x50u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xFAF2FE28u;
							TargetLockDrawMarker(eax, edi_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
							edi_2 = MEM32(g_esp + 0x18u);
							g_esp = g_esp + 0xCu;
						}
						else
						{
							ecx = MEM32(g_esp + 0x10u);
							if ((int32_t)ecx < 0)
								TargetReticleElement_flags(esi) = (TargetReticleElement_flags(esi) & ~8u) | 4u;
							else
							{
								eax = MEM32(ebx_2 + 0x50u);
								if ((int32_t)MEM32(eax + 0x2C8u) < (int32_t)ecx)
									TargetReticleElement_flags(esi) = (TargetReticleElement_flags(esi) & ~8u) | 4u;
								else
								{
									ecx = MEM32(g_esp + 0x14u);
									if ((int32_t)ecx < 0 || (int32_t)MEM32(eax + 0x2CCu) < (int32_t)ecx)
										TargetReticleElement_flags(esi) = (TargetReticleElement_flags(esi) & ~8u) | 4u;
									else
									{
										edi_2 = esi + 0x34u;
										ecx = g_esp + 0x1Cu;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edi_2;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										f0_2 = VectorDistance(MEM32(g_esp), MEM32(g_esp + 4u));
										g_esp = g_esp + 8u;
										if (f0_2 <= 1e+01)
										{
											edi_2 = MEM32(g_esp + 0xCu);
											TargetReticleElement_flags(esi) = (TargetReticleElement_flags(esi) & ~8u) | 4u;
										}
										else
										{
											g_esp = g_esp - 4u;
											MEM32(g_esp) = 0x42200000u;
											edx = g_esp + 0x20u;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = edx;
											eax = g_esp + 0x24u;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = edi_2;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = eax;
											ebp_2 = PositionInterpolateClamped(ebp_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
											edx = MEM32(g_esp + 0x30u);
											eax = MEM32(g_esp + 0x34u);
											MEM32(edi_2) = MEM32(g_esp + 0x2Cu);
											TargetReticleElement_position_BITS(esi)[2] = eax;
											eax = MEM32(g_esp + 0x1Cu);
											ecx = g_esp + 0x44u;
											TargetReticleElement_position_BITS(esi)[1] = edx;
											edx = MEM32(ebx_2 + 0x50u);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ecx;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = edx;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = 0xFAF2FE28u;
											TargetLockDrawMarker(eax, g_esp + 0x38u, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
											edi_2 = MEM32(g_esp + 0x28u);
											g_esp = g_esp + 0x1Cu;
										}
									}
								}
							}
						}
					}
					else
					{
						TargetReticleElement_flags(esi) = flags & ~4u;
						TargetLockResetCornerAngles(ebp_2);
						TargetReticleElement_lock(esi)++;
						MEM32(g_esp + 0x30u) = MEM32(g_esp + 0x24u);
						edx = MEM32(ebx_2 + 0x50u);
						MEMF(g_esp + 0x28u) = (float)f0;
						eax = g_esp + 0x1Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						ecx = g_esp + 0x38u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0xFAF2FE28u;
						TargetLockDrawBracket(ebp_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
						g_esp = g_esp + 0x14u;
					}
				}
			}
			ebp_2++;
		} while ((int32_t)ebp_2 < (int32_t)MEM32(g_esp + 0x18u));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x34u;
		return;
	}
	flags = TargetReticleElement_flags(esi);
	TargetReticleElement_lock(esi) = ebp_2;
	TargetReticleElement_flags(esi) = flags | 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x34u;
}

/* The TargetReticleElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TargetReticleElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			TargetLockUpdate(ebx, ebp, object, edi);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	TargetReticleElementStart(handle, data, object, game_object_entry);
	return 1u;
}

/* Registers the TargetReticleElement type (ScreenElement 15), its textures ret2_locked_solid,
   ret2_piece1 to 4b and ret_circle_active_dot: TargetLockUpdate: fills its GameObjectType and stores it
   in its family. */
void TargetReticleElement_Register(uint32_t family)
{
	GameObjectType_load(TargetReticleElementType_VA) = 0u;
	GameObjectType_collect(TargetReticleElementType_VA) = 0u;
	GameObjectType_version(TargetReticleElementType_VA) = 0u;
	GameObjectType_flags(TargetReticleElementType_VA) = 0u;
	GameObjectType_size(TargetReticleElementType_VA) = 0x44u;
	GameObjectType_startup(TargetReticleElementType_VA) = TargetReticleElement_Startup_VA;
	GameObjectType_shutdown(TargetReticleElementType_VA) = TargetReticleElement_Shutdown_VA;
	GameObjectType_state_machine(TargetReticleElementType_VA) = TargetReticleElement_StateMachine_VA;
	GameObjectFamily_types(family)[15] = TargetReticleElementType_VA;
}

/* The GunCrosshairElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GunCrosshairElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, GuiReticule03TgaText_VA);
	vcSprite_texture(GunCrosshairTopSprite_VA) = eax;
	vcRectSet(g_esp, 0x41u, 1u, 0x7Fu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, GunCrosshairTopSprite_VA, vcSprite_texture(GunCrosshairTopSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, GuiReticule03TgaText_VA);
	vcSprite_texture(GunCrosshairBottomSprite_VA) = eax;
	eax = vcRectSet(g_esp, 0x29u, 0x67u, 0x7Fu, 0x7Fu);
	eax = UiElementSetBoundsFromObject(eax, GunCrosshairBottomSprite_VA, vcSprite_texture(GunCrosshairBottomSprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The GunCrosshairElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunCrosshairElement_Shutdown(void)
{
	uint32_t eax = 0;

	eax = vcSprite_texture(GunCrosshairTopSprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	g_eax = eax;
	eax = vcObjectRelease(vcSprite_texture(GunCrosshairBottomSprite_VA));
	return eax;
}

/* Draws the gun's crosshair for the entity its player controls: where the model (class 12, the entity's
   +0x194) has a "gun effects" node, the point 1500 ahead of it along its third axis is put on the screen
   (CameraProjectToScreen) and the two pieces of gui_reticule03.tga drawn there in yellow. Not while the
   player's +0x48 is 5. */
void GunCrosshairElementDraw(uint32_t ebp, uint32_t element_object)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x48u;
	f0 = vcTextGetSize();
	MEMF(g_esp + 8u) = (float)f0;
	player = GunCrosshairElement_player(element_object);
	ecx = GameObjectLastHandle;
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		player_2 = eax;
	}
	else
	{
		esi = GameObjectLastObject;
		player_2 = esi;
	}
	if (player_2 == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	player = GunCrosshairElement_player(element_object);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		player = esi;
	if (Player_entity(player) != ecx)
	{
		player = GunCrosshairElement_player(element_object);
		if (player != ecx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = esi;
		GameObjectFromHandle(Player_entity(player), &player, &ignored, &ignored_2);
		esi = player;
	}
	if (esi == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	if (Player_controls(player_2) != 5u && MEM16(esi + 0x196u) == 0xCu)
	{
		player = ObjectFindEmbeddedChildIndex(MEM32(esi + 0x194u), GunEffectsText_VA);
		if (player != 0xFFFFFFFFu)
		{
			SceneObjectGetAttachedTransform(MEM32(esi + 0x194u), player, g_esp + 0x24u, g_esp + 0x18u, &ignored_3, &ignored);
			ecx = MEM32(g_esp + 0x38u);
			edx = MEM32(g_esp + 0x44u);
			MEM32(g_esp + 0xCu) = MEM32(g_esp + 0x2Cu);
			MEM32(g_esp + 0x10u) = ecx;
			MEM32(g_esp + 0x14u) = edx;
			VectorScale(g_esp + 0xCu, g_esp + 0xCu, 0x44BB8000u);
			VectorAdd(g_esp + 0xCu, g_esp + 0xCu, g_esp + 0x18u);
			CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_2)), g_esp + 0xCu, g_esp, g_esp + 4u, &ignored_3, &ebp);
			player = MEM32(g_esp);
			if (player != 0xFFFFFFFFu)
			{
				edx = MEM32(g_esp + 4u) - 0xDu;
				MEM32(g_esp) = player - 0x1Du;
				MEM32(g_esp + 4u) = edx;
				UiElementSetColor(GunCrosshairTopSprite_VA, 0xFFF2FE28u);
				QuadDrawClipped(GunCrosshairTopSprite_VA, float_to_bits((float)(double)(int32_t)MEM32(g_esp)), float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u)), &ignored_3, &ignored, &ignored_2);
				UiElementSetColor(GunCrosshairBottomSprite_VA, 0xFFF2FE28u);
				QuadDrawClipped(GunCrosshairBottomSprite_VA, float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 3e+01)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 7.0)), &player, &ignored, &ignored_2);
			}
		}
	}
	x86_call(vcTextSetSize_entry, 0x000E9403u, 1, MEM32(g_esp + 8u));
	x87_pop();
	g_esp = g_esp + 0x48u;
}

/* The GunCrosshairElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t GunCrosshairElement_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			GunCrosshairElementDraw(ebp, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the GunCrosshairElement type (ScreenElement 14), its texture gui_reticule03.tga, two pieces
   in yellow (0xFFF2FE28) drawn where the point 1500 ahead of the model's "gun effects" node falls on the
   screen (CameraProjectToScreen): fills its GameObjectType and stores it in its family. */
void GunCrosshairElement_Register(uint32_t family)
{
	GameObjectType_load(GunCrosshairElementType_VA) = 0u;
	GameObjectType_collect(GunCrosshairElementType_VA) = 0u;
	GameObjectType_version(GunCrosshairElementType_VA) = 0u;
	GameObjectType_flags(GunCrosshairElementType_VA) = 0u;
	GameObjectType_size(GunCrosshairElementType_VA) = 0x2Cu;
	GameObjectType_startup(GunCrosshairElementType_VA) = GunCrosshairElement_Startup_VA;
	GameObjectType_shutdown(GunCrosshairElementType_VA) = GunCrosshairElement_Shutdown_VA;
	GameObjectType_state_machine(GunCrosshairElementType_VA) = GunCrosshairElement_StateMachine_VA;
	GameObjectFamily_types(family)[14] = GunCrosshairElementType_VA;
}

/* Sets the range global 0x2233FC from edx, clears the 0x222FB0 handle list, and fills it (up to 0x28
   entries) with the handles of GameObjectFamilies(6) objects whose EntityLineOfSightClear against the
   pickup's object (via GameObjectFromHandle) succeeds. */
void PickupReticleElementBuildTargetList(uint32_t edx, uint32_t element, uint32_t force)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, saved_element = 0;
	double f0 = 0;

	saved_element = element;
	esi = 0u;
	stack_C = 0u;
	if (edx < PickupReticleNextBuildTime && force == esi)
		return;
	stack = edx;
	f0 = (double)(int32_t)stack;
	x86_rep_stos32(PickupReticleTargets_VA, 0u, 0x28u);
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = GameObjectLastHandle;
	PickupReticleNextBuildTime = x87_ftol(x87_round(f0 + 16.5));
	eax = MEM32(saved_element + 0x28u);
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	if (ebp != esi)
	{
		eax = GameObjectFamilies(6);
		stack_8 = esi;
		if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)esi)
			return;
		stack_10 = 0x10u;
		do
		{
			edi = MEM32(stack_10 + eax);
			if (edi != 0u)
			{
				ecx = MEM32(edi + 0x28u);
				ebx = 0u;
				stack = ecx;
				if ((int32_t)ecx > 0)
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
							EntityLineOfSightClear(eax + 0xCu, MEM32(ebp + 0x50u), esi, MEM32(ebp + 0x44u), 0x459C4000u, 0x1FFFDu, &eax, &ebx, &ebp, &esi);
							if (eax != 0u)
							{
								eax = stack_C;
								PickupReticleTargets(eax) = esi;
								eax++;
								stack_C = eax;
								if ((int32_t)eax >= 0x28)
									return;
							}
							ecx = stack;
						}
						ebx++;
					} while ((int32_t)ebx < (int32_t)ecx);
					eax = GameObjectFamilies(6);
				}
			}
			ecx = stack_8 + 1u;
			stack_8 = ecx;
			stack_10 = stack_10 + 4u;
		} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x20Cu));
	}
}

/* Resets the reticle target arrays at 0x223050, 0x2230F0 and 0x223190, copies the owner handle into
   ebx+0x28, and calls PickupReticleElement_ScanTargets. */
void PickupReticleElement_ResetTargets(uint32_t eax, uint32_t ebx, uint32_t esi, uint32_t entry)
{
	uint32_t eax_2 = 0, edx = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ScreenElementInitialize(eax, esi, 0u);
	PickupReticleElement_player(ebx) = ScreenElementStart_own(esi);
	x86_rep_stos32(PickupReticleTimes_VA, 0u, 0x28u);
	x86_rep_stos32(PickupReticleCounters_VA, 0u, 0x28u);
	edx = PickupReticleSpin_unused_VA(PickupReticleSpins_VA);
	eax_2 = 0x43070000u;
	do
	{
		MEM32(edx - 4u) = eax_2;
		MEM32(edx) = 0u;
		edx += 8u;
	} while ((int32_t)edx < 0x2232D4);
	PickupReticleElementBuildTargetList(0u, ebx, 1u);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The PickupReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PickupReticleElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, PickUpRet05TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x10u, 0x10u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet05Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet05Sprite_VA);
	eax = vcObjectGet(1u, PickUpRet03TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x20u, 0x20u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet03Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet03Sprite_VA);
	eax = vcObjectGet(1u, PickUpRet01TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet01Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, PickUpRet02TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet02Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA), g_esp, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet02Sprite_VA);
	eax = vcObjectGet(1u, PickUpRet04TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA) = eax;
	vcRectSet(g_esp, 1u, 1u, 0x20u, 0x20u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet04Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA), g_esp, 0u, 0u);
	eax = QuadCenterOrigin(PickupReticleElementPickUpRet04Sprite_VA);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The PickupReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PickupReticleElement_Shutdown(void)
{
	uint32_t eax = 0;

	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA));
	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA));
	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA));
	eax = vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	g_eax = eax;
	eax = vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA));
	return eax;
}

/* Computes distance and angle from arg1 to arg2, clamps to the element's bounds, and draws the
   PickupReticleElementPickUpRet01/02/03/04/05 sprites with QuadCenterOrigin, UiElementSetColor,
   QuadDrawRotated and QuadDrawClipped. */
void PickupReticleElement_DrawTargetReticle(uint32_t eax, uint32_t edi, uint32_t view, uint32_t target_position, uint32_t arg2, uint32_t slot, uint32_t time, uint32_t pickup_range, uint32_t arg6)
{
	uint32_t camera = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector3 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, saved_arg6 = 0, saved_time = 0, stack_1FFFF8 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_1FFFF8 = arg2;
	saved_time = time;
	saved_arg6 = arg6;
	ebp = stack_1FFFF8;
	stack_1FFFF8 = eax + 8u;
	ebx = stack_1FFFF8;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack_18 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	stack_1C = float_to_bits((float)fabs(x87_float(stack_18)));
	esi = x87_ftol(FLOAT_AT(ebp));
	ebx = x87_ftol(FLOAT_AT(ebp + 8u));
	if ((int32_t)esi >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)esi || (int32_t)ebx < 0 || Camera_viewport(camera)[3] < (int32_t)ebx)
			return;
		stack_10 = esi;
		f0 = x87_round(x87_float(stack_1C) - 5.0);
		stack_14 = ebx;
		if (!(f0 > 5.0))
			stack_1FFFF8 = 0x3F800000u;
		else
		{
			f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
			if (!(f0 > 0.5))
				stack_1FFFF8 = 0x3F000000u;
			else
			{
				stack_1FFFF8 = float_to_bits((float)f0);
				if (!(x87_float(stack_1FFFF8) < 1.0))
					stack_1FFFF8 = 0x3F800000u;
			}
		}
		f0 = x87_round(x87_float(stack_1FFFF8) * 64.0);
		stack = float_to_bits((float)f0);
		eax_2 = x87_ftol(f0);
		stack_8 = esi - eax_2;
		stack_C = ebx - eax_2;
		if (!(x87_float(stack_1C) <= 1e+03) || !(x87_float(stack_1C) > x87_float(pickup_range)))
		{
			esi = slot;
			if (!(x87_float(stack_1C) <= x87_float(pickup_range)))
				stack_1C = 0x43070000u;
			else
				stack_1C = 0xC2340000u;
		}
		else
		{
			f0 = x87_round(x87_float(stack_1C) / x87_round(1e+03 - x87_float(pickup_range)));
			if (!(f0 < 1.0))
				f0 = 1.0;
			f0 = x87_round(f0 * 1.8e+02);
			if (f0 < 1.8e+02)
			{
				if (!(f0 > 0.0f))
					f0 = 0.0f;
			}
			else
				f0 = 1.8e+02;
			esi = slot;
			stack_1C = float_to_bits((float)x87_round(f0 - 45.0));
			f0 = x87_round((double)PickupReticleSpin_angle(PickupReticleSpins(esi)) - 5.0);
			if (!(x87_float(stack_1C) > f0))
				stack_1C = float_to_bits((float)f0);
		}
		PickupReticleSpin_angle(PickupReticleSpins(esi)) = (float)x87_float(stack_1C);
		f0 = x87_round(x87_float(stack_1FFFF8) * 128.0);
		vcSprite_height(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		stack_18 = float_to_bits((float)f0);
		vcSprite_width(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		QuadCenterOrigin(PickupReticleElementPickUpRet01Sprite_VA);
		UiElementSetColor(PickupReticleElementPickUpRet01Sprite_VA, edi);
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		ebx = stack_14;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		ebp = stack_10;
		QuadDrawRotated(PickupReticleElementPickUpRet01Sprite_VA, ebp, ebx, 0xC2340000u, &ignored, &ignored_2);
		ecx = stack_18;
		vcSprite_height_BITS(PickupReticleElementPickUpRet02Sprite_VA) = ecx;
		vcSprite_width_BITS(PickupReticleElementPickUpRet02Sprite_VA) = ecx;
		QuadCenterOrigin(PickupReticleElementPickUpRet02Sprite_VA);
		UiElementSetColor(PickupReticleElementPickUpRet02Sprite_VA, edi);
		QuadDrawRotated(PickupReticleElementPickUpRet02Sprite_VA, ebp, ebx, stack_1C, &ignored, &ignored_2);
		if (x87_float(stack_1C) == -45.0)
		{
			f0 = x87_round(x87_float(stack_1FFFF8) * 16.0);
			vcSprite_height(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet05Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet05Sprite_VA, edi);
			stack_1C = float_to_bits((float)(double)(int32_t)stack_C);
			stack_18 = float_to_bits((float)(double)(int32_t)stack_8);
			QuadDrawClipped(PickupReticleElementPickUpRet05Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 63.0) + x87_float(stack_18))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 101.0) + x87_float(stack_1C))), &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF8) * 32.0);
			vcSprite_height(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet03Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet03Sprite_VA, edi);
			QuadDrawRotated(PickupReticleElementPickUpRet03Sprite_VA, float_to_bits((float)x87_round(x87_float(stack_18) + x87_float(stack))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * -18.0) + x87_float(stack_1C))), 0xC2340000u, &ignored, &ignored_2);
			if (saved_arg6 == 0u)
				return;
			eax_2 = saved_time;
			if (PickupReticleTimes(esi) < eax_2)
			{
				ecx = PickupReticleCounters(esi) + 1u;
				PickupReticleTimes(esi) = eax_2 + 0x14Au;
				PickupReticleCounters(esi) = ecx;
				if ((int32_t)ecx >= 3)
					PickupReticleCounters(esi) = 0u;
			}
			f0 = x87_round(x87_round(FLOAT_AT(PickupReticleCounters(esi) * 4u + PickupReticlePulseSizes_VA) * 32.0) * x87_float(stack_1FFFF8));
			vcSprite_height(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet04Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet04Sprite_VA, edi);
			eax_2 = (PickupReticleCounters(esi) * 3u) << 2;
			QuadDrawClipped(PickupReticleElementPickUpRet04Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax_2 + PickupReticlePulseOffsets_VA)) + x87_float(stack_18))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax_2 + Vector3_z_VA(PickupReticlePulseOffsets_VA))) + x87_float(stack_1C))), &ignored, &ignored_2, &ignored_3);
		}
	}
}

/* Scans GameObjects in family 6, keeps those with clear line of sight via EntityLineOfSightClear,
   projects them with CameraProjectToScreen, and draws their reticles with
   PickupReticleElement_DrawTargetReticle. */
void PickupReticleElement_DrawVisibleReticles(uint32_t eax, uint32_t time)
{
	bool L_0E9EA6 = false;
	uint32_t carry = 0;
	uint32_t arg6 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pickup_reticle_element = 0, player = 0, player_2 = 0, player_3 = 0;
	uint32_t stack = 0, saved_time = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_time = time;
	pickup_reticle_element = eax;
	ebx = 0u;
	player = PickupReticleElement_player(pickup_reticle_element);
	MEM32(g_esp + 0x1Cu) = 0u;
	ObjectHandleIsAlive(player, &eax_2, &ignored, &ignored_2);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	player_2 = PickupReticleElement_player(pickup_reticle_element);
	if (player_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_2, &eax_2, &ignored, &ignored_2);
		stack = eax_2;
	}
	else
		stack = GameObjectLastObject;
	if (stack == ebx)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	player_2 = PickupReticleElement_player(pickup_reticle_element);
	if (player_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_2, &player_2, &ignored, &ignored_2);
	else
		player_2 = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity(player_2) != ecx)
	{
		player_2 = PickupReticleElement_player(pickup_reticle_element);
		if (player_2 != ecx)
			GameObjectFromHandle(player_2, &player_2, &ignored, &ignored_2);
		else
			player_2 = GameObjectLastObject;
		GameObjectFromHandle(Player_entity(player_2), &eax_2, &ignored, &ignored_2);
		MEM32(g_esp + 0xCu) = eax_2;
	}
	else
		MEM32(g_esp + 0xCu) = GameObjectLastObject;
	if (MEM32(g_esp + 0xCu) == ebx)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	edx = saved_time;
	t1 = PickupReticleNextBuildTime;
	MEM32(g_esp + 0x10u) = ebx;
	if (t1 <= edx)
	{
		MEM32(g_esp + 0x30u) = edx;
		f0 = (double)(int32_t)MEM32(g_esp + 0x30u);
		x86_rep_stos32(PickupReticleTargets_VA, 0u, 0x28u);
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		ecx = GameObjectLastHandle;
		PickupReticleNextBuildTime = x87_ftol(x87_round(f0 + 16.5));
		player_2 = PickupReticleElement_player(pickup_reticle_element);
		if (player_2 != ecx)
		{
			GameObjectFromHandle(player_2, &eax_2, &ignored, &ignored_2);
			ebp = eax_2;
		}
		else
			ebp = GameObjectLastObject;
		if (ebp != ebx)
		{
			eax_2 = GameObjectFamilies(6);
			t2 = MEM32(eax_2 + 0x20Cu);
			MEM32(g_esp + 0x14u) = ebx;
			if ((int32_t)ebx < (int32_t)t2)
			{
				MEM32(g_esp + 8u) = 0x10u;
				for (;;)
				{
					edi = MEM32(MEM32(g_esp + 8u) + eax_2);
					if (edi == 0u)
						L_0E9EA6 = true;
					else
					{
						ecx = MEM32(edi + 0x28u);
						ebx = 0u;
						MEM32(g_esp + 0x24u) = ecx;
						if ((int32_t)ecx <= 0)
						{
							edx = MEM32(eax_2 + 0x20Cu);
							esi = MEM32(g_esp + 8u) + 4u;
							ecx = MEM32(g_esp + 0x14u) + 1u;
							MEM32(g_esp + 0x14u) = ecx;
							MEM32(g_esp + 8u) = esi;
							if ((int32_t)ecx < (int32_t)edx)
								continue;
							break;
						}
						for (;;)
						{
							esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
							if ((int32_t)(esi & 0x7F800000u) > 0)
							{
								if (esi != GameObjectLastHandle)
									GameObjectFromHandle(esi, &eax_2, &ignored, &ignored_2);
								else
									eax_2 = GameObjectLastObject;
								EntityLineOfSightClear(eax_2 + 0xCu, MEM32(ebp + 0x50u), esi, MEM32(ebp + 0x44u), 0x459C4000u, 0x1FFFDu, &eax_2, &ebx, &ebp, &esi);
								if (eax_2 != 0u)
								{
									eax_2 = MEM32(g_esp + 0x10u);
									PickupReticleTargets(eax_2) = esi;
									eax_2++;
									MEM32(g_esp + 0x10u) = eax_2;
									if ((int32_t)eax_2 >= 0x28)
										break;
								}
								ecx = MEM32(g_esp + 0x24u);
							}
							ebx++;
							if ((int32_t)ebx < (int32_t)ecx)
								continue;
							eax_2 = GameObjectFamilies(6);
							L_0E9EA6 = true;
							break;
						}
						if (!L_0E9EA6)
							break;
					}
					if (L_0E9EA6)
					{
						L_0E9EA6 = false;
						edx = MEM32(eax_2 + 0x20Cu);
						esi = MEM32(g_esp + 8u) + 4u;
						ecx = MEM32(g_esp + 0x14u) + 1u;
						MEM32(g_esp + 0x14u) = ecx;
						MEM32(g_esp + 8u) = esi;
						if ((int32_t)ecx < (int32_t)edx)
							continue;
						break;
					}
				}
			}
		}
	}
	eax_2 = MEM32(stack + 0x44u);
	if (eax_2 != GameObjectLastHandle)
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
	else
		eax_2 = GameObjectLastObject;
	ecx = GameObjectFamilies(6);
	MEM32(g_esp + 0x14u) = eax_2;
	eax_2 = MEM32(ecx + 0x20Cu);
	MEM32(g_esp + 0x18u) = 0xFA00FF00u;
	MEM32(g_esp + 0x24u) = 0u;
	if ((int32_t)eax_2 <= 0)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	MEM32(g_esp + 8u) = 0x10u;
	do
	{
		ebp = MEM32(MEM32(g_esp + 8u) + ecx);
		if (ebp != 0u)
		{
			eax_2 = MEM32(ebp + 0x28u);
			ebx = 0u;
			MEM32(g_esp + 0x30u) = eax_2;
			MEM32(g_esp + 0x20u) = 0u;
			if ((int32_t)eax_2 > 0)
			{
				do
				{
					esi = MEM32((MEM32(ebp) + 0x1Cu) * ebx + MEM32(ebp + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							GameObjectFromHandle(esi, &eax_2, &ignored, &ignored_2);
							edi = eax_2;
						}
						else
							edi = GameObjectLastObject;
						if ((esi & 0x3F800u) == 0x1800u)
							MEM32(g_esp + 0x18u) = 0xFAFF0000u;
						eax_2 = vcSceneObjectGetFlags(MEM32(edi + 0x54u));
						if ((eax_2 & 4u) == 0u)
						{
							eax_2 = 0u;
							for (;;)
							{
								if (PickupReticleTargets(eax_2) != esi)
								{
									eax_2++;
									if ((int32_t)eax_2 >= 0x28)
										break;
									continue;
								}
								if (eax_2 == 0xFFFFFFFFu)
									break;
								esi = edi + 0xCu;
								MEM32(g_esp + 0x10u) = MEM32(stack + 0x50u);
								MEM32(g_esp + 0x28u) = esi;
								ebx = MEM32(g_esp + 0x28u);
								ecx = MEM32(g_esp + 0x10u);
								f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(g_esp + 0x2Cu) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
								if (FLOAT_AT(g_esp + 0x2Cu) <= 1e+03 && (MEM8(edi + 8u) & 2u) == 0u)
								{
									eax_2 = vcSceneObjectGetFlags(MEM32(edi + 0x54u));
									if ((eax_2 & 4u) == 0u)
									{
										MEM32(g_esp + 0x34u) = MEM32(esi);
										MEM32(g_esp + 0x38u) = MEM32(edi + 0x10u);
										ecx = MEM32(edi + 0x14u);
										MEMF(g_esp + 0x38u) = (float)x87_round(FLOAT_AT(g_esp + 0x38u) + 0.5);
										MEM32(g_esp + 0x3Cu) = ecx;
										CameraProjectToScreen(MEM32(stack + 0x50u), g_esp + 0x34u, g_esp, g_esp + 4u, &ignored_3, &ebp);
										eax_2 = MEM32(g_esp);
										if ((int32_t)eax_2 >= 0)
										{
											ecx = MEM32(stack + 0x50u);
											if ((int32_t)eax_2 < (int32_t)MEM32(ecx + 0x2C8u))
											{
												eax_2 = MEM32(g_esp + 4u);
												if ((int32_t)eax_2 >= 0 && (int32_t)eax_2 < (int32_t)MEM32(ecx + 0x2CCu))
												{
													eax_2 = MEM32(MEM32(MEM32(g_esp + 0x14u) + 0x2C8u) + 0x18u);
													MEMF(g_esp + 0x40u) = (float)(double)(int32_t)MEM32(g_esp);
													f0 = (double)(int32_t)MEM32(g_esp + 4u);
													MEM32(g_esp + 0x44u) = 0u;
													MEMF(g_esp + 0x48u) = (float)f0;
													f0 = -2.0;
													if (eax_2 != 0u)
														f0 = x87_round(FLOAT_AT(eax_2) - 2.0);
													eax_2 = MEM32(MEM32(edi) + 4u);
													if (eax_2 == 0u)
														f0 = x87_round(f0 + 75.0);
													else
														f0 = x87_round(f0 + FLOAT_AT(eax_2));
													player_3 = stack;
													MEMF(g_esp + 0x10u) = (float)f0;
													eax_2 = GameObjectGetFlagState(Player_entity(player_3));
													esi = MEM32(g_esp + 0x1Cu);
													eax_2--;
													carry = eax_2 != 0u;
													eax_2 = 0u - eax_2;
													arg6 = eax_2 - eax_2 - carry + 1u;
													ecx = PlayerView_camera(Player_view_VA(player_3));
													PickupReticleElement_DrawTargetReticle(MEM32(g_esp + 0xCu), MEM32(g_esp + 0x18u), ecx, g_esp + 0x34u, g_esp + 0x40u, esi, saved_time, MEM32(g_esp + 0x10u), arg6);
													esi++;
													MEM32(g_esp + 0x1Cu) = esi;
													if ((int32_t)esi >= 0x28)
													{
														g_esp = g_esp + 0x4Cu;
														return;
													}
												}
											}
										}
									}
								}
								ebx = MEM32(g_esp + 0x20u);
								break;
							}
						}
					}
					eax_2 = MEM32(g_esp + 0x30u);
					ebx++;
					MEM32(g_esp + 0x20u) = ebx;
				} while ((int32_t)ebx < (int32_t)eax_2);
				ecx = GameObjectFamilies(6);
			}
		}
		edx = MEM32(ecx + 0x20Cu);
		esi = MEM32(g_esp + 8u) + 4u;
		eax_2 = MEM32(g_esp + 0x24u) + 1u;
		MEM32(g_esp + 0x24u) = eax_2;
		MEM32(g_esp + 8u) = esi;
	} while ((int32_t)eax_2 < (int32_t)edx);
	g_esp = g_esp + 0x4Cu;
}

/* The PickupReticleElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PickupReticleElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;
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
		if (id == 0x2EE2u)
		{
			PickupReticleElement_DrawVisibleReticles(saved_object, time);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	PickupReticleElement_ResetTargets(handle, object, data, game_object_entry);
	return 1u;
}

/* Registers the PickupReticleElement type (ScreenElement 13), its textures pick_up_ret_01 to 05: fills
   its GameObjectType and stores it in its family. */
void PickupReticleElement_Register(uint32_t family)
{
	GameObjectType_load(PickupReticleElementType_VA) = 0u;
	GameObjectType_collect(PickupReticleElementType_VA) = 0u;
	GameObjectType_version(PickupReticleElementType_VA) = 0u;
	GameObjectType_flags(PickupReticleElementType_VA) = 0u;
	GameObjectType_size(PickupReticleElementType_VA) = 0x2Cu;
	GameObjectType_startup(PickupReticleElementType_VA) = PickupReticleElement_Startup_VA;
	GameObjectType_shutdown(PickupReticleElementType_VA) = PickupReticleElement_Shutdown_VA;
	GameObjectType_state_machine(PickupReticleElementType_VA) = PickupReticleElement_StateMachine_VA;
	GameObjectFamily_types(family)[13] = PickupReticleElementType_VA;
}

/* Draws the incoming missile element's label with vcFormat/vcFormatLast/vcTextWidth/vcTextDraw at the
   element's position and color, then uses EntityOldestIncomingMissileSlot on the target's parent object
   to set the element's show flag and resets its color and timer when the target is gone. */
void IncomingMissileElement_Draw(uint32_t eax, uint32_t esi)
{
	uint32_t zero = 0;
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, player = 0;
	uint32_t stack = 0, saved_eax = 0, saved_ecx = 0, stack_18 = 0;
	double f0 = 0;

	ebx = eax;
	player = IncomingMissileElement_player(esi);
	if (player != GameObjectLastHandle)
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity(player) != ecx)
	{
		player = IncomingMissileElement_player(esi);
		if (player != ecx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity(player), &player, &ignored, &ignored_2);
		edi = player;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
		return;
	if (IncomingMissileElement_showing(esi) != 0u)
	{
		x86_call(vcTextSetSize_entry, 0x000EA2F7u, 1, 0x41600000u);
		x87_pop();
		vcFormatClear();
		x86_call(vcFormat_entry, 0x000EA308u, 1, IncomingMissileText_VA);
		eax_2 = vcFormatLast();
		saved_eax = eax_2;
		ecx = ((uint32_t)IncomingMissileElement_alpha(esi) << 24) | 0xFF0000u;
		saved_ecx = ecx;
		stack_18 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + 1e+01));
		stack = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[2]);
		eax_2 = vcFormatLast();
		f0 = vcTextWidth(eax_2);
		vcTextDraw(float_to_bits((float)x87_round(x87_round(x87_float(stack) - f0) - 1e+01)), stack_18, saved_ecx, saved_eax);
		if (IncomingMissileElement_flash_time(esi) < ebx)
		{
			eax_2 = IncomingMissileElement_alpha(esi) + 0x20u;
			IncomingMissileElement_flash_time(esi) = ebx + 0xAu;
			IncomingMissileElement_alpha(esi) = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, 0xFFu);
		}
	}
	player = IncomingMissileElement_player(esi);
	if (player != GameObjectLastHandle)
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	eax_2 = EntityOldestIncomingMissileSlot(Player_entity(player), edi);
	zero = eax_2 + 1u == 0u;
	ecx = zero == 0u;
	eax_2 = ecx;
	IncomingMissileElement_showing(esi) = eax_2;
	if (eax_2 == 0u)
	{
		IncomingMissileElement_alpha(esi) = 0xFF;
		IncomingMissileElement_flash_time(esi) = ecx;
	}
}

/* The IncomingMissileElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t IncomingMissileElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, incoming_missile_element = 0, screen_element_start = 0, sender = 0;
	uint32_t saved_time = 0, saved_object = 0;

	saved_object = object;
	saved_time = time;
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
		if (id == 0x2EE2u)
		{
			IncomingMissileElement_Draw(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	incoming_missile_element = saved_object;
	IncomingMissileElement_player(incoming_missile_element) = ScreenElementStart_own(screen_element_start);
	IncomingMissileElement_showing(incoming_missile_element) = 0u;
	IncomingMissileElement_alpha(incoming_missile_element) = 0xFF;
	IncomingMissileElement_flash_time(incoming_missile_element) = saved_time;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* Registers the IncomingMissileElement type (ScreenElement 10), its text "Incoming Missile!": fills its
   GameObjectType and stores it in its family. */
void IncomingMissileElement_Register(uint32_t family)
{
	GameObjectType_load(IncomingMissileElementType_VA) = 0u;
	GameObjectType_collect(IncomingMissileElementType_VA) = 0u;
	GameObjectType_version(IncomingMissileElementType_VA) = 0u;
	GameObjectType_flags(IncomingMissileElementType_VA) = 0u;
	GameObjectType_size(IncomingMissileElementType_VA) = 0x38u;
	GameObjectType_startup(IncomingMissileElementType_VA) = DoNothing_VA;
	GameObjectType_shutdown(IncomingMissileElementType_VA) = DoNothing_VA;
	GameObjectType_state_machine(IncomingMissileElementType_VA) = IncomingMissileElement_StateMachine_VA;
	GameObjectFamily_types(family)[10] = IncomingMissileElementType_VA;
}

/* Draws the item held piece (hud_logo_pu.tga) at the element's place while the entity its player
   controls (the player's +0x44) holds an item (the entity's +0x190). */
void ItemHeldElementDraw(uint32_t element_object)
{
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;

	player = ItemHeldElement_player(element_object);
	edx = GameObjectLastHandle;
	if (player != edx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
	{
		esi = GameObjectLastObject;
		player = esi;
	}
	if (Player_entity(player) == edx)
	{
		eax = esi;
		if (eax != 0u && MEM32(eax + 0x190u) != 0u)
			QuadDrawClipped(ItemHeldPowerUpLogoSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
		return;
	}
	player_2 = ItemHeldElement_player(element_object);
	if (player_2 != edx)
		GameObjectFromHandle(player_2, &player, &ignored, &ignored_2);
	else
		player = esi;
	GameObjectFromHandle(Player_entity(player), &eax, &ignored, &ignored_2);
	if (eax != 0u && MEM32(eax + 0x190u) != 0u)
		QuadDrawClipped(ItemHeldPowerUpLogoSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
}

/* The ItemHeldElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ItemHeldElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			ItemHeldElementDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The ItemHeldElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ItemHeldElement_Startup(void)
{
	uint32_t eax = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HudLogoPuTgaText_VA);
	vcSprite_texture(ItemHeldPowerUpLogoSprite_VA) = eax;
	eax = vcRectSet(g_esp, 0u, 0u, 0x1Fu, 0x1Fu);
	eax = UiElementSetBoundsFromObject(eax, ItemHeldPowerUpLogoSprite_VA, vcSprite_texture(ItemHeldPowerUpLogoSprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The ItemHeldElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ItemHeldElement_Shutdown(void)
{
	uint32_t eax = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(ItemHeldPowerUpLogoSprite_VA);
	saved_eax = eax;
	g_eax = eax;
	eax = vcObjectRelease(saved_eax);
	return eax;
}

/* Registers the ItemHeldElement type (ScreenElement 9), its texture hud_logo_pu.tga (31 x 31), drawn
   while the entity its player controls holds an item: the entity's +0x190, the word the "Item Held"
   trigger compares (ItemHeldTriggerUpdate): fills its GameObjectType and stores it in its family. */
void ItemHeldElement_Register(uint32_t family)
{
	GameObjectType_load(ItemHeldElementType_VA) = 0u;
	GameObjectType_collect(ItemHeldElementType_VA) = 0u;
	GameObjectType_version(ItemHeldElementType_VA) = 0u;
	GameObjectType_flags(ItemHeldElementType_VA) = 0u;
	GameObjectType_size(ItemHeldElementType_VA) = 0x2Cu;
	GameObjectType_startup(ItemHeldElementType_VA) = ItemHeldElement_Startup_VA;
	GameObjectType_shutdown(ItemHeldElementType_VA) = ItemHeldElement_Shutdown_VA;
	GameObjectType_state_machine(ItemHeldElementType_VA) = ItemHeldElement_StateMachine_VA;
	GameObjectFamily_types(family)[9] = ItemHeldElementType_VA;
}

/* Draws the HUD gauge whose state is at the pointer in esi: resolves the game object from the handle at
   esi+0x28 and its owner at +0x44 with GameObjectFromHandle, clamps the object's field 0x174 and the
   gauge value at esi+0x2C against esi+0x34 into 0..44, and draws the bar rect with vcRectSet and the
   labels with UiElementSetBoundsFromObject, UiElementSetColor, QuadDrawClipped and QuadDrawRotated
   (probably a player status/energy bar). */
void HudGaugeDraw(uint32_t eax, uint32_t esi)
{
	uint32_t drain_time = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	ecx = GameObjectLastHandle;
	ebx = eax;
	player = EnemyTargetElement_player(esi);
	g_esp = g_esp - 0x10u;
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = eax_2;
		player = GameObjectLastObject;
	}
	else
	{
		player = GameObjectLastObject;
		player_2 = player;
	}
	if (Player_entity(player_2) != ecx)
	{
		player_2 = EnemyTargetElement_player(esi);
		if (player_2 != ecx)
			GameObjectFromHandle(player_2, &player, &ignored, &ignored_2);
		GameObjectFromHandle(Player_entity(player), &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = eax_2;
		player = GameObjectLastObject;
	}
	else
		edi = player;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	player_2 = EnemyTargetElement_player(esi);
	if (player_2 != ecx)
		GameObjectFromHandle(player_2, &player, &ignored, &ignored_2);
	ObjectGetTargetHandle(MEM32(player + 0x44u), edi, &eax_2, &ignored);
	edi = eax_2;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax_2, &ignored, &ignored_2);
		ecx = eax_2;
	}
	else
		ecx = GameObjectLastObject;
	stack_20 = float_to_bits((float)x87_round((double)vcSprite_width(EnemyTargetFrameBodySprite_VA) + 45.0));
	EnemyTargetElement_gauge_height_BITS(esi) = stack_20;
	f0 = x87_round(x87_round(FLOAT_AT(ecx + 0x174u) / FLOAT_AT(MEM32(MEM32(ecx)))) * x87_float(stack_20));
	stack_1C = float_to_bits((float)f0);
	if (!(f0 >= 44.0))
	{
		f0 = x87_float(stack_1C);
		stack_18 = 0u;
	}
	else
	{
		f0 = 44.0;
		t1 = x87_float(stack_1C);
		f1 = x87_round(x87_float(stack_20) - 44.0);
		if (!(t1 < x87_float(stack_20)))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack_1C) - 44.0) / f1) * f1));
	}
	if ((double)EnemyTargetElement_shown_hp(esi) != FLOAT_AT(ecx + 0x174u))
	{
		drain_time = EnemyTargetElement_drain_time(esi);
		if (drain_time != 0u)
		{
			if (drain_time <= ebx)
			{
				f1 = x87_round((double)EnemyTargetElement_shown_hp(esi) - 2e+01);
				EnemyTargetElement_shown_hp(esi) = (float)f1;
				if (f1 <= FLOAT_AT(ecx + 0x174u))
				{
					EnemyTargetElement_shown_hp_BITS(esi) = MEM32(ecx + 0x174u);
					EnemyTargetElement_drain_time(esi) = 0u;
				}
			}
		}
		else
			EnemyTargetElement_drain_time(esi) = ebx + 0x63u;
	}
	f1 = x87_round(x87_round((double)EnemyTargetElement_shown_hp(esi) / FLOAT_AT(MEM32(MEM32(ecx)))) * (double)EnemyTargetElement_gauge_height(esi));
	if (!(f1 >= 44.0))
		stack_1C = float_to_bits((float)f1);
	else
		stack_1C = 0x42300000u;
	stack = x87_ftol(f0);
	f0 = (double)(int32_t)stack;
	stack = float_to_bits((float)f0);
	if (f0 < 44.0 || (double)vcSprite_height(EnemyTargetFillBodySprite_VA) < 44.0)
	{
		vcRectSet(g_esp, 0xDu, 0xC6u - x87_ftol(x87_float(stack)), 0x1Du, 0xC6u);
		UiElementSetBoundsFromObject(ignored_3, EnemyTargetFillBodySprite_VA, vcSprite_texture(EnemyTargetFillBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(EnemyTargetFillBodySprite_VA, (((((LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu) | (EnemyTargetAlphaScratch(1) << 8)) << 8) | (EnemyTargetZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu));
	}
	stack_1C = x87_ftol(x87_float(stack_1C));
	f0 = (double)(int32_t)stack_1C;
	if (f0 < 44.0 || (double)vcSprite_height(EnemyTargetLagBodySprite_VA) < 44.0)
	{
		vcRectSet(g_esp, 0xDu, 0xC6u - x87_ftol(f0), 0x1Du, 0xC6u);
		UiElementSetBoundsFromObject(ignored_3, EnemyTargetLagBodySprite_VA, vcSprite_texture(EnemyTargetLagBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(EnemyTargetLagBodySprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	}
	eax_2 = edi;
	eax_2 = EntityHandleGetCategory(eax_2);
	edi = eax_2;
	if ((int32_t)edi >= 0)
	{
		stack_1C = ScreenElement_rect(esi)[1] + 0xAu;
		QuadDrawClipped(EnemyTargetBackPanelSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 5.0)), float_to_bits((float)(double)(int32_t)stack_1C), &ignored_3, &ignored, &ignored_2);
		stack_1C = ScreenElement_rect(esi)[1] + 6u;
		QuadDrawClipped(EnemyTargetCategoryPanelSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 19.0)), float_to_bits((float)(double)(int32_t)stack_1C), &ignored_3, &ignored, &ignored_2);
		stack_1C = ScreenElement_rect(esi)[1] + 6u;
		QuadDrawClipped(EnemyTargetCategorySprites(edi), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 13.0) - 3.0)), float_to_bits((float)(double)(int32_t)stack_1C), &ignored_3, &ignored, &ignored_2);
	}
	stack_1C = ScreenElement_rect(esi)[1] + 0x11u;
	f0 = (double)(int32_t)stack_1C;
	stack_1C = ScreenElement_rect(esi)[0] + 0x40u;
	stack_20 = float_to_bits((float)f0);
	edi = stack_20;
	QuadDrawClipped(EnemyTargetFrameBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)stack_1C - 2.0)), edi, &ignored_3, &ignored, &ignored_2);
	stack_1C = ScreenElement_rect(esi)[0] + 0x6Bu;
	stack_1C = float_to_bits((float)(double)(int32_t)stack_1C);
	vcSprite_height(EnemyTargetFrameStretchSprite_VA) = (float)x87_round((double)EnemyTargetElement_gauge_height(esi) - 44.0);
	QuadDrawRotated(EnemyTargetFrameStretchSprite_VA, float_to_bits((float)x87_round((double)vcSprite_width(EnemyTargetFrameBodySprite_VA) + x87_float(stack_1C))), edi, 0x42B40000u, &ignored_3, &ignored);
	QuadDrawRotated(EnemyTargetFrameCapSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_round((double)vcSprite_height(EnemyTargetFrameStretchSprite_VA) + (double)vcSprite_width(EnemyTargetFrameBodySprite_VA)) + x87_float(stack_1C)) - 44.0) - 14.0) + 14.5)), edi, 0x42B40000u, &ignored_3, &ignored);
	stack_20 = float_to_bits((float)x87_round(x87_float(stack_20) + 1.0));
	QuadDrawRotated(EnemyTargetFillBodySprite_VA, float_to_bits((float)x87_round(x87_float(stack_1C) - x87_round(44.0 - (double)vcSprite_height(EnemyTargetFillBodySprite_VA)))), stack_20, 0x42B40000u, &ignored_3, &ignored);
	f0 = x87_round(x87_round((double)vcSprite_width(EnemyTargetFillStretchSprite_VA) + x87_float(stack_20)) + 1.0);
	vcSprite_height_BITS(EnemyTargetFillStretchSprite_VA) = stack_18;
	QuadDrawRotated(EnemyTargetFillStretchSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_float(stack_1C) + x87_float(stack)) - 44.0) - 14.0) + 11.5)), float_to_bits((float)f0), 0xC2B40000u, &ignored_3, &ignored);
	g_esp = g_esp + 0x10u;
}

/* The EnemyTargetElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EnemyTargetElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t enemy_target_element = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			HudGaugeDraw(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	enemy_target_element = saved_object;
	EnemyTargetElement_shown_hp_BITS(enemy_target_element) = 0u;
	EnemyTargetElement_drain_time(enemy_target_element) = 0u;
	EnemyTargetElement_player(enemy_target_element) = ScreenElementStart_own(screen_element_start);
	EnemyTargetElement_gauge_height_BITS(enemy_target_element) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The EnemyTargetElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t EnemyTargetElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t color = 0, eax = 0, ecx = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameBodySprite_VA) = eax;
	vcRectSet(g_esp, 0x8Bu, 0x7Du, 0xB7u, 0x8Fu);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameBodySprite_VA, vcSprite_texture(EnemyTargetFrameBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	UiElementSetColor(EnemyTargetFrameBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameStretchSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameStretchSprite_VA, vcSprite_texture(EnemyTargetFrameStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu);
	vcSprite_height_BITS(EnemyTargetFrameStretchSprite_VA) = 0x42340000u;
	UiElementSetColor(EnemyTargetFrameStretchSprite_VA, color);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameCapSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameCapSprite_VA, vcSprite_texture(EnemyTargetFrameCapSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	UiElementSetColor(EnemyTargetFrameCapSprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(EnemyTargetFillBodySprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x9Au, 0x1Du, 0xC6u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFillBodySprite_VA, vcSprite_texture(EnemyTargetFillBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(3);
	ecx = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = eax;
	UiElementSetColor(EnemyTargetFillBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(EnemyTargetFillStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFillStretchSprite_VA, vcSprite_texture(EnemyTargetFillStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(3);
	ecx = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu);
	vcSprite_height_BITS(EnemyTargetFillStretchSprite_VA) = 0x42340000u;
	UiElementSetColor(EnemyTargetFillStretchSprite_VA, color);
	vcObjectCopyConstruct(EnemyTargetLagBodySprite_VA, EnemyTargetFillBodySprite_VA);
	UiElementSetColor(EnemyTargetLagBodySprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(EnemyTargetLagStretchSprite_VA, EnemyTargetFillStretchSprite_VA);
	UiElementSetColor(EnemyTargetLagStretchSprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	eax = vcObjectGet(1u, HudPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetBackPanelSprite_VA) = eax;
	vcRectSet(g_esp, 0x9Du, 0x91u, 0xFEu, 0xC1u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetBackPanelSprite_VA, vcSprite_texture(EnemyTargetBackPanelSprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetCategoryPanelSprite_VA) = eax;
	vcRectSet(g_esp, 0xCFu, 0xC4u, 0xFDu, 0xFEu);
	UiElementSetBoundsFromObject(ignored, EnemyTargetCategoryPanelSprite_VA, vcSprite_texture(EnemyTargetCategoryPanelSprite_VA), g_esp, 0u, 0u);
	vcRectSet(g_esp, 0u, 0u, 0x3Fu, 0x3Fu);
	eax = vcObjectGet(1u, HUDEnemyDsTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(3)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(3), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyDeTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(4)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(4), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyZTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(5)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(5), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyVTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(6)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(6), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyGhmtTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(7)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(7), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyGlmtTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(8)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(8), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyGltTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(9)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(9), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyMpaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(10)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(10), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyRpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(11)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(11), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyTTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(12)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(12), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyHapTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(13)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(13), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyLapTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(14)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(14), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemySpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(15)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(15), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyBpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(1)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(1), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyFpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(2)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(2), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyOpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(0)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites_VA, eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyCTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(16)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(16), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyMTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(17)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(17), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyZwsaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(18)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(18), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyZwhaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(19)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(19), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyZwlaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(20)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(20), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyZsTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(21)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(21), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HudEnemyShpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(22)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(22), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyNTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(23)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(23), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyGTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(24)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(24), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemyHTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(25)) = eax;
	UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(25), eax, g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDEnemySTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(26)) = eax;
	eax = UiElementSetBoundsFromObject(eax, EnemyTargetCategorySprites(26), eax, g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The EnemyTargetElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t EnemyTargetElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(EnemyTargetFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetLagStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetBackPanelSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetCategoryPanelSprite_VA, &ignored, &ignored_2);
	esi = EnemyTargetCategorySprites_VA;
	do
	{
		vcObjectReleaseField(esi, &eax, &ignored_2);
		esi += 0x3Cu;
	} while ((int32_t)esi < 0x223D84);
	return eax;
}

/* Registers the EnemyTargetElement type (ScreenElement 8), its textures HUD_enemy_*.tga, an icon a kind
   of enemy, with its gauge (HudGaugeDraw): fills its GameObjectType and stores it in its family. */
void EnemyTargetElement_Register(uint32_t family)
{
	GameObjectType_load(EnemyTargetElementType_VA) = 0u;
	GameObjectType_collect(EnemyTargetElementType_VA) = 0u;
	GameObjectType_version(EnemyTargetElementType_VA) = 0u;
	GameObjectType_flags(EnemyTargetElementType_VA) = 0u;
	GameObjectType_size(EnemyTargetElementType_VA) = 0x38u;
	GameObjectType_startup(EnemyTargetElementType_VA) = EnemyTargetElement_Startup_VA;
	GameObjectType_shutdown(EnemyTargetElementType_VA) = EnemyTargetElement_Shutdown_VA;
	GameObjectType_state_machine(EnemyTargetElementType_VA) = EnemyTargetElement_StateMachine_VA;
	GameObjectFamily_types(family)[8] = EnemyTargetElementType_VA;
}

/* Sets the element's tracked object handle from the object at ecx+0x18, zeroes its displayed value and
   animation timer, computes its full bar width from FLOAT_AT(0x223E60)+75, and when the object resolved
   through GameObjectFromHandle holds a value above 2.5e+04 scales that width by 4e-05 of the value. */
void HealthBarInit(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t entry)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, game_object_entry = 0, ignored = 0, ignored_3 = 0, player = 0, screen_element_start = 0;

	game_object_entry = entry;
	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	HealthBarElement_shown_hp_BITS(esi) = 0u;
	HealthBarElement_drain_time(esi) = 0u;
	ecx = ScreenElementStart_own(screen_element_start);
	HealthBarElement_player(esi) = ecx;
	eax_2 = ecx;
	HealthBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(HealthBarFrameBodySprite_VA) + 75.0);
	ecx_2 = GameObjectLastHandle;
	if (eax_2 != ecx_2)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_3);
		ecx_2 = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax_2 = edi;
	}
	if (MEM32(eax_2 + 0x44u) != ecx_2)
	{
		player = HealthBarElement_player(esi);
		if (player != ecx_2)
			GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
		else
			eax_2 = edi;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_3);
	}
	else
		eax_2 = edi;
	if (eax_2 != 0u)
	{
		eax_2 = MEM32(eax_2);
		if (eax_2 != 0u)
		{
			ecx_2 = MEM32(eax_2);
			if (ecx_2 != 0u && FLOAT_AT(ecx_2) > 2.5e+04)
				HealthBarElement_bar_height(esi) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx_2) * 4e-05f) * 75.0) + (double)vcSprite_height(HealthBarFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Resolves the element's tracked object (and its parent at +0x44) through GameObjectFromHandle, clamps
   the object's value to 95-pixel bar segments, and draws the two gauge rectangles with vcRectSet,
   QuadDrawClipped, UiElementSetBoundsFromObject and UiElementSetColor, using Players(1) to reset the
   full width. */
void HealthBarDraw(uint32_t eax, uint32_t esi)
{
	uint32_t drain_time = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	ecx = GameObjectLastHandle;
	edi = eax;
	player = HealthBarElement_player(esi);
	g_esp = g_esp - 0x10u;
	if (player != ecx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
	{
		edx = GameObjectLastObject;
		player = edx;
	}
	if (Player_entity(player) != ecx)
	{
		player = HealthBarElement_player(esi);
		if (player != ecx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = edx;
		GameObjectFromHandle(Player_entity(player), &eax_2, &ignored, &ignored_2);
		ecx = eax_2;
	}
	else
		ecx = edx;
	if (ecx == 0u || FLOAT_AT(ecx + 0x17Cu) > 0.0f)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (!(FLOAT_AT(ecx + 0x174u) < 0.0f))
		stack_24 = MEM32(ecx + 0x174u);
	else
		stack_24 = 0u;
	if (Players(1) != 0u)
		HealthBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(HealthBarFrameBodySprite_VA) + 75.0);
	f0 = x87_round(x87_round(x87_float(stack_24) / FLOAT_AT(MEM32(MEM32(ecx)))) * (double)HealthBarElement_bar_height(esi));
	stack_20 = float_to_bits((float)f0);
	if (!(f0 >= 95.0))
	{
		f0 = x87_float(stack_20);
		stack_18 = 0u;
	}
	else
	{
		f0 = 95.0;
		t1 = x87_float(stack_20);
		f1 = x87_round((double)HealthBarElement_bar_height(esi) - 95.0);
		if (!(t1 < (double)HealthBarElement_bar_height(esi)))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack_20) - 95.0) / f1) * f1));
	}
	if ((double)HealthBarElement_shown_hp(esi) != x87_float(stack_24))
	{
		drain_time = HealthBarElement_drain_time(esi);
		if (drain_time != 0u)
		{
			if (drain_time <= edi)
			{
				f1 = x87_round((double)HealthBarElement_shown_hp(esi) - 2e+01);
				HealthBarElement_shown_hp(esi) = (float)f1;
				if (x87_float(stack_24) >= f1)
				{
					HealthBarElement_shown_hp_BITS(esi) = stack_24;
					HealthBarElement_drain_time(esi) = 0u;
				}
			}
		}
		else
			HealthBarElement_drain_time(esi) = edi + 0x63u;
	}
	f1 = x87_round(x87_round((double)HealthBarElement_shown_hp(esi) / FLOAT_AT(MEM32(MEM32(ecx)))) * (double)HealthBarElement_bar_height(esi));
	if (!(f1 >= 95.0))
	{
		stack_24 = float_to_bits((float)f1);
		stack_20 = 0u;
	}
	else
	{
		stack_24 = 0x42BE0000u;
		if (!(f1 < (double)HealthBarElement_bar_height(esi)))
			stack_20 = float_to_bits((float)x87_round((double)HealthBarElement_bar_height(esi) - 95.0));
		else
		{
			t2 = x87_round((double)HealthBarElement_bar_height(esi) - 95.0);
			stack_20 = float_to_bits((float)x87_round(x87_round(x87_round(f1 - 95.0) / t2) * t2));
		}
	}
	stack_1C = x87_ftol(f0);
	f0 = (double)(int32_t)stack_1C;
	stack_1C = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(HealthBarFillBodySprite_VA) < 95.0)
	{
		vcRectSet(g_esp, 0xDu, 0xF9u - x87_ftol(x87_float(stack_1C)), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, HealthBarFillBodySprite_VA, vcSprite_texture(HealthBarFillBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(HealthBarFillBodySprite_VA, (((((LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu) | (HealthBarAlphaScratch(1) << 8)) << 8) | (HealthBarZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu));
	}
	stack_24 = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack_24;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(HealthBarLagBodySprite_VA) < 95.0)
	{
		vcRectSet(g_esp, 0xDu, 0xF9u - x87_ftol(x87_float(stack_24)), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, HealthBarLagBodySprite_VA, vcSprite_texture(HealthBarLagBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(HealthBarLagBodySprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	}
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(HealthBarFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)(double)(int32_t)stack), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(HealthBarFrameStretchSprite_VA) = (float)x87_round((double)HealthBarElement_bar_height(esi) - 95.0);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(HealthBarFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(HealthBarFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	QuadDrawClipped(HealthBarFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(HealthBarFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(HealthBarLagBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(HealthBarLagStretchSprite_VA) = stack_20;
	QuadDrawClipped(HealthBarLagStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(HealthBarFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(HealthBarFillStretchSprite_VA) = stack_18;
	QuadDrawClipped(HealthBarFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18))), &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The HealthBarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HealthBarElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;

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
		if (id == 0x2EE2u)
		{
			HealthBarDraw(time, object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(game_object_entry, handle);
		return 1u;
	}
	HealthBarInit(handle, data, object, game_object_entry);
	return 1u;
}

/* The HealthBarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HealthBarElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t color = 0, eax = 0, ecx = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameBodySprite_VA) = eax;
	vcRectSet(g_esp, 8u, 0x28u, 0x1Au, 0x87u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameBodySprite_VA, vcSprite_texture(HealthBarFrameBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	UiElementSetColor(HealthBarFrameBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameStretchSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameStretchSprite_VA, vcSprite_texture(HealthBarFrameStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu);
	vcSprite_height_BITS(HealthBarFrameStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(HealthBarFrameStretchSprite_VA, color);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameCapSprite_VA) = eax;
	vcRectSet(g_esp, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameCapSprite_VA, vcSprite_texture(HealthBarFrameCapSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	UiElementSetColor(HealthBarFrameCapSprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(HealthBarFillBodySprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x9Au, 0x1Du, 0xF9u);
	UiElementSetBoundsFromObject(ignored, HealthBarFillBodySprite_VA, vcSprite_texture(HealthBarFillBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(3);
	ecx = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = eax;
	UiElementSetColor(HealthBarFillBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(HealthBarFillStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, HealthBarFillStretchSprite_VA, vcSprite_texture(HealthBarFillStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(3);
	ecx = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu);
	vcSprite_height_BITS(HealthBarFillStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(HealthBarFillStretchSprite_VA, color);
	vcObjectCopyConstruct(HealthBarLagBodySprite_VA, HealthBarFillBodySprite_VA);
	UiElementSetColor(HealthBarLagBodySprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(HealthBarLagStretchSprite_VA, HealthBarFillStretchSprite_VA);
	eax = UiElementSetColor(HealthBarLagStretchSprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The HealthBarElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HealthBarElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(HealthBarFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarLagStretchSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the HealthBarElement type (ScreenElement 7), its player's entity's hit points (+0x174)
   against EntitySpec.hit_points, once the pack's armour (+0x17C) is 0 (HealthBarDraw); its texture
   hud_health_bar.tga: fills its GameObjectType and stores it in its family. */
void HealthBarElement_Register(uint32_t family)
{
	GameObjectType_load(HealthBarElementType_VA) = 0u;
	GameObjectType_collect(HealthBarElementType_VA) = 0u;
	GameObjectType_version(HealthBarElementType_VA) = 0u;
	GameObjectType_flags(HealthBarElementType_VA) = 0u;
	GameObjectType_size(HealthBarElementType_VA) = 0x38u;
	GameObjectType_startup(HealthBarElementType_VA) = HealthBarElement_Startup_VA;
	GameObjectType_shutdown(HealthBarElementType_VA) = HealthBarElement_Shutdown_VA;
	GameObjectType_state_machine(HealthBarElementType_VA) = HealthBarElement_StateMachine_VA;
	GameObjectFamily_types(family)[7] = HealthBarElementType_VA;
}

/* Stores the handle at arg1+0x18 into the screen element's target field (esi+0x28) and computes its size
   (esi+0x2C) from the resolved target entity's distance value via GameObjectFromHandle, then sets
   ebx+0x18 to -1. */
void SniperChargeGaugeInit(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, ignored = 0, ignored_3 = 0, player = 0, screen_element_start = 0;

	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	ecx = ScreenElementStart_own(screen_element_start);
	SniperChargeGaugeElement_player(esi) = ecx;
	eax_2 = ecx;
	SniperChargeGaugeElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(SniperChargeGaugeFrameBodySprite_VA) + 65.0);
	ecx_2 = GameObjectLastHandle;
	if (eax_2 != ecx_2)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_3);
		ecx_2 = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax_2 = edi;
	}
	if (MEM32(eax_2 + 0x44u) != ecx_2)
	{
		player = SniperChargeGaugeElement_player(esi);
		if (player != ecx_2)
			GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
		else
			eax_2 = edi;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_3);
	}
	else
		eax_2 = edi;
	if (eax_2 != 0u)
	{
		eax_2 = MEM32(eax_2);
		if (eax_2 != 0u)
		{
			ecx_2 = MEM32(eax_2 + 8u);
			if (ecx_2 != 0u && FLOAT_AT(ecx_2) > 5e+02)
				SniperChargeGaugeElement_bar_height(esi) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx_2) * 0.002f) * 65.0) + (double)vcSprite_height(SniperChargeGaugeFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(ebx) = -1;
}

/* Resolves the game object from the handle at esi+0x28 (then the handle at its 0x44), computes two bar
   lengths from its 0xA8 and 0x188 values scaled by its vtable+8 scale and esi+0x2C and clamped to 65,
   and draws them at esi+4/esi+0x10 with vcRectSet, UiElementSetBoundsFromObject/UiElementSetColor and
   the globals set by QuadDrawClipped. */
void SniperChargeGaugeDraw(uint32_t esi)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	player = SniperChargeGaugeElement_player(esi);
	edx = GameObjectLastHandle;
	g_esp = g_esp - 0x10u;
	stack_24 = 0u;
	stack_20 = 0u;
	if (player != edx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		ecx = GameObjectLastObject;
	}
	else
	{
		ecx = GameObjectLastObject;
		player = ecx;
	}
	if (Player_entity(player) != edx)
	{
		player = SniperChargeGaugeElement_player(esi);
		if (player != edx)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = ecx;
		GameObjectFromHandle(Player_entity(player), &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	if (ecx == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	f0 = x87_round(1.0 / FLOAT_AT(MEM32(MEM32(ecx) + 8u)));
	stack = float_to_bits((float)f0);
	f0 = x87_round(x87_round(f0 * FLOAT_AT(ecx + 0xA8u)) * (double)SniperChargeGaugeElement_bar_height(esi));
	stack_1C = float_to_bits((float)f0);
	if (!(f0 >= 65.0))
	{
		f0 = x87_float(stack_1C);
		stack_18 = 0u;
	}
	else
	{
		f0 = 65.0;
		t1 = x87_float(stack_1C);
		f1 = x87_round((double)SniperChargeGaugeElement_bar_height(esi) - 65.0);
		if (!(t1 < (double)SniperChargeGaugeElement_bar_height(esi)))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack_1C) - 65.0) / f1) * f1));
	}
	if (FLOAT_AT(ecx + 0x188u) > 0.0f)
	{
		f1 = x87_round(x87_round(x87_float(stack) * FLOAT_AT(ecx + 0x188u)) * (double)SniperChargeGaugeElement_bar_height(esi));
		if (!(f1 >= 65.0))
		{
			stack_24 = float_to_bits((float)f1);
			stack_20 = 0u;
		}
		else
		{
			stack_24 = 0x42820000u;
			if (!(f1 < (double)SniperChargeGaugeElement_bar_height(esi)))
				stack_20 = float_to_bits((float)x87_round((double)SniperChargeGaugeElement_bar_height(esi) - 65.0));
			else
			{
				t2 = x87_round((double)SniperChargeGaugeElement_bar_height(esi) - 65.0);
				stack_20 = float_to_bits((float)x87_round(x87_round(x87_round(f1 - 65.0) / t2) * t2));
			}
		}
	}
	stack = x87_ftol(f0);
	f0 = (double)(int32_t)stack;
	stack_1C = float_to_bits((float)f0);
	if (f0 < 65.0 || (double)vcSprite_height(SniperChargeGaugeChargeBodySprite_VA) < 65.0)
	{
		vcRectSet(g_esp, 0x26u, 0xD7u - x87_ftol(x87_float(stack_1C)), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, SniperChargeGaugeChargeBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(SniperChargeGaugeChargeBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu));
	}
	stack = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 65.0 || (double)vcSprite_height(SniperChargeGaugeAmmoBodySprite_VA) < 65.0)
	{
		vcRectSet(g_esp, 0x26u, 0xD7u - x87_ftol(x87_float(stack_24)), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, SniperChargeGaugeAmmoBodySprite_VA, vcSprite_texture(SniperChargeGaugeAmmoBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(SniperChargeGaugeAmmoBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu));
	}
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(SniperChargeGaugeFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)(double)(int32_t)stack), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA) = (float)x87_round((double)SniperChargeGaugeElement_bar_height(esi) - 65.0);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(SniperChargeGaugeFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(SniperChargeGaugeFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(SniperChargeGaugeChargeBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(SniperChargeGaugeChargeStretchSprite_VA) = stack_18;
	QuadDrawClipped(SniperChargeGaugeChargeStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(SniperChargeGaugeAmmoBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(SniperChargeGaugeAmmoStretchSprite_VA) = stack_20;
	QuadDrawClipped(SniperChargeGaugeAmmoStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20))), &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The SniperChargeGaugeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SniperChargeGaugeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;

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
		SniperChargeGaugeInit(handle, data, game_object_entry, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2EE2u)
	{
		SniperChargeGaugeDraw(object);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	ScreenElementFreeCamera(sender, handle);
	return 1u;
}

/* The SniperChargeGaugeElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SniperChargeGaugeElement_Startup(void)
{
	uint8_t ecx_2 = 0, edx = 0;
	uint32_t color = 0, eax = 0, ecx = 0, edx_2 = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA) = eax;
	vcRectSet(g_esp, 0x1Eu, 0x28u, 0x2Eu, 0x69u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameBodySprite_VA, vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	UiElementSetColor(SniperChargeGaugeFrameBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu));
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0x18u, 0x10u, 0x28u, 0x18u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameStretchSprite_VA, vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu);
	vcSprite_height_BITS(SniperChargeGaugeFrameStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(SniperChargeGaugeFrameStretchSprite_VA, color);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA) = eax;
	vcRectSet(g_esp, 0x18u, 4u, 0x28u, 7u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameCapSprite_VA, vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	UiElementSetColor(SniperChargeGaugeFrameCapSprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA) = eax;
	vcRectSet(g_esp, 0x26u, 0x96u, 0x32u, 0xD7u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeChargeBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(1));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = eax;
	UiElementSetColor(SniperChargeGaugeChargeBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu));
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeAmmoBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), g_esp, 0u, 0u);
	UiElementSetColor(SniperChargeGaugeAmmoBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0x26u, 0x10u, 0x32u, 0x93u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeChargeStretchSprite_VA, vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeStretchSprite_VA) + 0x3u);
	ecx_2 = (uint8_t)HudColourBGR_blue(SniperChargeGaugeColours(1));
	edx_2 = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = eax;
	color = ((((edx_2 | (eax << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (ecx_2 & 0xFFu);
	vcSprite_height_BITS(SniperChargeGaugeChargeStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(SniperChargeGaugeChargeStretchSprite_VA, color);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeAmmoStretchSprite_VA, vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA), g_esp, 0u, 0u);
	color = (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu);
	vcSprite_height_BITS(SniperChargeGaugeAmmoStretchSprite_VA) = 0x42820000u;
	eax = UiElementSetColor(SniperChargeGaugeAmmoStretchSprite_VA, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The SniperChargeGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SniperChargeGaugeElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(SniperChargeGaugeChargeBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeChargeStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeAmmoBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeAmmoStretchSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the SniperChargeGaugeElement type (ScreenElement 6), two bars against EntitySpec.gun_ammo:
   its player's entity's gun ammo (+0xA8) and the sniper shot's charge (+0x188) while there is some
   (SniperChargeGaugeDraw); the HUD shows it in GunAmmoGaugeElement's place in the sniper's view
   (HUDScreenDraw): fills its GameObjectType and stores it in its family. */
void SniperChargeGaugeElement_Register(uint32_t family)
{
	GameObjectType_load(SniperChargeGaugeElementType_VA) = 0u;
	GameObjectType_collect(SniperChargeGaugeElementType_VA) = 0u;
	GameObjectType_version(SniperChargeGaugeElementType_VA) = 0u;
	GameObjectType_flags(SniperChargeGaugeElementType_VA) = 0u;
	GameObjectType_size(SniperChargeGaugeElementType_VA) = 0x30u;
	GameObjectType_startup(SniperChargeGaugeElementType_VA) = SniperChargeGaugeElement_Startup_VA;
	GameObjectType_shutdown(SniperChargeGaugeElementType_VA) = SniperChargeGaugeElement_Shutdown_VA;
	GameObjectType_state_machine(SniperChargeGaugeElementType_VA) = SniperChargeGaugeElement_StateMachine_VA;
	GameObjectFamily_types(family)[6] = SniperChargeGaugeElementType_VA;
}

/* Initializes a HUD element with ScreenElementInitialize, stores the game object handle at edi+0x18 into
   esi+0x28 and a float position at esi+0x2C based on that object's distance (looked up through
   GameObjectFromHandle, scaled by 0.002 when over 500) and clears ebx+0x18. */
void GunAmmoGaugeElementInit(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, ignored = 0, ignored_3 = 0, player = 0, screen_element_start = 0;

	screen_element_start = ecx;
	ScreenElementInitialize(eax, screen_element_start, 0u);
	ecx = ScreenElementStart_own(screen_element_start);
	GunAmmoGaugeElement_player(esi) = ecx;
	eax_2 = ecx;
	GunAmmoGaugeElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(GunAmmoGaugeFrameBodySprite_VA) + 65.0);
	ecx_2 = GameObjectLastHandle;
	if (eax_2 != ecx_2)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_3);
		ecx_2 = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax_2 = edi;
	}
	if (MEM32(eax_2 + 0x44u) != ecx_2)
	{
		player = GunAmmoGaugeElement_player(esi);
		if (player != ecx_2)
			GameObjectFromHandle(player, &eax_2, &ignored, &ignored_3);
		else
			eax_2 = edi;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_3);
	}
	else
		eax_2 = edi;
	if (eax_2 != 0u)
	{
		eax_2 = MEM32(eax_2);
		if (eax_2 != 0u)
		{
			ecx_2 = MEM32(eax_2 + 8u);
			if (ecx_2 != 0u && FLOAT_AT(ecx_2) > 5e+02)
				GunAmmoGaugeElement_bar_height(esi) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx_2) * 0.002f) * 65.0) + (double)vcSprite_height(GunAmmoGaugeFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(ebx) = -1;
}

/* Resolves the game object from the handle in esi+0x28 with GameObjectFromHandle, scales the object's
   FLOAT_AT(+0xA8) by FLOAT_AT(esi+0x2C), clamps it to 65, and lays out the gauge rectangles through
   vcRectSet and QuadDrawClipped (probably the HUD gauge for that object). */
void HudDrawObjectGauge(uint32_t esi)
{
	uint32_t eax = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	player = GunAmmoGaugeElement_player(esi);
	edx = GameObjectLastHandle;
	g_esp = g_esp - 0x10u;
	if (player != edx)
	{
		GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		player = edi;
	}
	if (Player_entity(player) != edx)
	{
		player_2 = GunAmmoGaugeElement_player(esi);
		if (player_2 != edx)
			GameObjectFromHandle(player_2, &player, &ignored, &ignored_2);
		else
			player = edi;
		GameObjectFromHandle(Player_entity(player), &eax, &ignored, &ignored_2);
	}
	else
		eax = edi;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	f0 = x87_round(x87_round(FLOAT_AT(eax + 0xA8u) / FLOAT_AT(MEM32(MEM32(eax) + 8u))) * (double)GunAmmoGaugeElement_bar_height(esi));
	stack_1C = float_to_bits((float)f0);
	if (!(f0 >= 65.0))
	{
		f0 = x87_float(stack_1C);
		stack_18 = 0u;
	}
	else
	{
		f0 = 65.0;
		t1 = x87_float(stack_1C);
		f1 = x87_round((double)GunAmmoGaugeElement_bar_height(esi) - 65.0);
		if (!(t1 < (double)GunAmmoGaugeElement_bar_height(esi)))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack_1C) - 65.0) / f1) * f1));
	}
	stack_1C = x87_ftol(f0);
	f0 = (double)(int32_t)stack_1C;
	stack_1C = float_to_bits((float)f0);
	if (f0 < 65.0 || (double)vcSprite_height(GunAmmoGaugeFillBodySprite_VA) < 65.0)
	{
		vcRectSet(g_esp, 0x26u, 0xD7u - x87_ftol(x87_float(stack_1C)), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, GunAmmoGaugeFillBodySprite_VA, vcSprite_texture(GunAmmoGaugeFillBodySprite_VA), g_esp, 0u, 0u);
		UiElementSetColor(GunAmmoGaugeFillBodySprite_VA, (((((HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu) | (GunAmmoGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(GunAmmoGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu));
	}
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(GunAmmoGaugeFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)(double)(int32_t)stack), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA) = (float)x87_round((double)GunAmmoGaugeElement_bar_height(esi) - 65.0);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(GunAmmoGaugeFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	QuadDrawClipped(GunAmmoGaugeFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(GunAmmoGaugeFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(GunAmmoGaugeFillStretchSprite_VA) = stack_18;
	QuadDrawClipped(GunAmmoGaugeFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18))), &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The GunAmmoGaugeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t GunAmmoGaugeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;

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
		GunAmmoGaugeElementInit(handle, data, game_object_entry, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0x2EE2u)
	{
		HudDrawObjectGauge(object);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	ScreenElementFreeCamera(sender, handle);
	return 1u;
}

/* The GunAmmoGaugeElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GunAmmoGaugeElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t color = 0, eax = 0, ecx = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA) = eax;
	vcRectSet(g_esp, 0x1Eu, 0x28u, 0x2Eu, 0x69u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameBodySprite_VA, vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	UiElementSetColor(GunAmmoGaugeFrameBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu));
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0x18u, 0x10u, 0x28u, 0x18u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameStretchSprite_VA, vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu);
	vcSprite_height_BITS(GunAmmoGaugeFrameStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(GunAmmoGaugeFrameStretchSprite_VA, color);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA) = eax;
	vcRectSet(g_esp, 0x18u, 4u, 0x28u, 7u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameCapSprite_VA, vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	UiElementSetColor(GunAmmoGaugeFrameCapSprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFillBodySprite_VA) = eax;
	vcRectSet(g_esp, 0x26u, 0x96u, 0x32u, 0xD7u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFillBodySprite_VA, vcSprite_texture(GunAmmoGaugeFillBodySprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = eax;
	UiElementSetColor(GunAmmoGaugeFillBodySprite_VA, ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu));
	eax = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA) = eax;
	vcRectSet(g_esp, 0x26u, 0x10u, 0x32u, 0x93u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFillStretchSprite_VA, vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA), g_esp, 0u, 0u);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu);
	vcSprite_height_BITS(GunAmmoGaugeFillStretchSprite_VA) = 0x42820000u;
	eax = UiElementSetColor(GunAmmoGaugeFillStretchSprite_VA, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The GunAmmoGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunAmmoGaugeElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(GunAmmoGaugeFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameCapSprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the GunAmmoGaugeElement type (ScreenElement 5), a gauge of its object's gun ammo at +0xA8
   (HudDrawObjectGauge): fills its GameObjectType and stores it in its family. */
void GunAmmoGaugeElement_Register(uint32_t family)
{
	GameObjectType_load(GunAmmoGaugeElementType_VA) = 0u;
	GameObjectType_collect(GunAmmoGaugeElementType_VA) = 0u;
	GameObjectType_version(GunAmmoGaugeElementType_VA) = 0u;
	GameObjectType_flags(GunAmmoGaugeElementType_VA) = 0u;
	GameObjectType_size(GunAmmoGaugeElementType_VA) = 0x30u;
	GameObjectType_startup(GunAmmoGaugeElementType_VA) = GunAmmoGaugeElement_Startup_VA;
	GameObjectType_shutdown(GunAmmoGaugeElementType_VA) = GunAmmoGaugeElement_Shutdown_VA;
	GameObjectType_state_machine(GunAmmoGaugeElementType_VA) = GunAmmoGaugeElement_StateMachine_VA;
	GameObjectFamily_types(family)[5] = GunAmmoGaugeElementType_VA;
}

/* Walks the item count at the selected object's +0xB0 and the slot count at +0x1A4, positions each slot
   with QuadDrawClipped on the 0x224388 and 0x22434C objects, and when the slot is within the selectable
   range and ControllerItems_b and the vcPad pressed_b/analog state say so, probably highlights it as the
   chosen one. */
void MissileCountElementDrawSlots(uint32_t element)
{
	uint16_t esi_2 = 0;
	uint32_t controls = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_count_element = 0, player = 0, player_2 = 0;
	uint32_t stack = 0, saved_eax = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_element = 0;

	saved_element = element;
	ecx = GameObjectLastHandle;
	missile_count_element = element;
	player_2 = MissileCountElement_player(missile_count_element);
	if (player_2 != ecx)
	{
		GameObjectFromHandle(player_2, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		stack_18 = eax;
	}
	else
	{
		esi = GameObjectLastObject;
		stack_18 = esi;
	}
	player_2 = MissileCountElement_player(missile_count_element);
	ebp = 0u;
	stack_C = 0u;
	if (player_2 != ecx)
	{
		GameObjectFromHandle(player_2, &player_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		player_2 = esi;
	if (Player_entity(player_2) != ecx)
	{
		player_2 = MissileCountElement_player(missile_count_element);
		if (player_2 != ecx)
			GameObjectFromHandle(player_2, &player_2, &ignored, &ignored_2);
		else
			player_2 = esi;
		GameObjectFromHandle(Player_entity(player_2), &eax, &ignored, &ignored_2);
		esi = eax;
	}
	if (esi == ebp)
		return;
	eax = x87_ftol(FLOAT_AT(esi + 0xB0u));
	esi_2 = MEM16(esi + 0x1A4u);
	saved_eax = eax;
	if ((int16_t)esi_2 >= 1)
		stack_C = (int16_t)esi_2;
	ebx = ScreenElement_rect(missile_count_element)[3];
	stack_14 = ebx;
	stack_10 = ScreenElement_rect(missile_count_element)[0];
	if ((int32_t)eax > 0)
	{
		do
		{
			if ((int32_t)ebx <= 0)
				break;
			stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
			esi = stack_14;
			stack = float_to_bits((float)(double)(int32_t)stack_10);
			edi = stack;
			QuadDrawClipped(MissileCountSlotSprite_VA, edi, esi, &ignored_3, &ignored, &ignored_2);
			if ((int32_t)(saved_eax - stack_C) <= (int32_t)ebp)
			{
				player = stack_18;
				controls = Player_controls(player);
				if ((controls == 3u || controls == 4u) && ControllerItems_b(ControllerItemsDisabled_VA) == 0u)
				{
					eax = Player_pad(player) * 0x210u;
					if (MEM32(eax + vcPad_pressed_b_VA(vcPads_VA)) != 0u || FLOAT_AT(eax + vcPad_b_VA(vcPads_VA)) != 0.0f)
						QuadDrawClipped(MissileCountReadySprite_VA, edi, esi, &ignored_3, &ignored, &ignored_2);
				}
			}
			ebx -= 8u;
			stack_14 = ebx;
			if ((int32_t)ebx <= (int32_t)(MEM32(MEM32(stack_18 + 0x50u) + 0x2C4u) + vcRect_top(vcScreenRect_VA)))
			{
				ebx = MEM32(saved_element + 0x10u);
				stack_14 = ebx;
				stack_10 = stack_10 + x87_ftol((double)vcSprite_width(MissileCountReadySprite_VA)) + 3u;
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)saved_eax);
	}
}

/* The MissileCountElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissileCountElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			MissileCountElementDrawSlots(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The MissileCountElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissileCountElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MissileCountReadySprite_VA) = eax;
	vcRectSet(g_esp, 9u, 0x9Cu, 0x1Bu, 0xA3u);
	UiElementSetBoundsFromObject(ignored, MissileCountReadySprite_VA, vcSprite_texture(MissileCountReadySprite_VA), g_esp, 0u, 0u);
	eax = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MissileCountSlotSprite_VA) = eax;
	eax = vcRectSet(g_esp, 9u, 0xA5u, 0x1Bu, 0xADu);
	eax = UiElementSetBoundsFromObject(eax, MissileCountSlotSprite_VA, vcSprite_texture(MissileCountSlotSprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissileCountElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MissileCountElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(MissileCountSlotSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MissileCountReadySprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the MissileCountElement type (ScreenElement 4), a slot a missile, from its object's missiles
   at +0xB0 (MissileCountElementDrawSlots): fills its GameObjectType and stores it in its family. */
void MissileCountElement_Register(uint32_t family)
{
	GameObjectType_load(MissileCountElementType_VA) = 0u;
	GameObjectType_collect(MissileCountElementType_VA) = 0u;
	GameObjectType_version(MissileCountElementType_VA) = 0u;
	GameObjectType_flags(MissileCountElementType_VA) = 0u;
	GameObjectType_size(MissileCountElementType_VA) = 0x2Cu;
	GameObjectType_startup(MissileCountElementType_VA) = MissileCountElement_Startup_VA;
	GameObjectType_shutdown(MissileCountElementType_VA) = MissileCountElement_Shutdown_VA;
	GameObjectType_state_machine(MissileCountElementType_VA) = MissileCountElement_StateMachine_VA;
	GameObjectFamily_types(family)[4] = MissileCountElementType_VA;
}

/* Draws the HUD piece chosen by the element's +0x28 direction field (0..3) through UiElementSetColor and
   QuadDrawRotated, offsetting directions 2 and 3 by minus and plus 90 degrees. */
void HudPieceDirectionDraw(uint32_t element_object)
{
	uint32_t direction = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	direction = MenuArrowElement_direction(element_object);
	esi = 0u;
	eax = ((uint32_t)MenuArrowElement_alpha(element_object) << 24) | 0xC4CAD0u;
	stack = 0u;
	if (direction == 0u)
	{
		esi = MenuArrowDirection0Sprite_VA;
		UiElementSetColor(esi, eax);
		QuadDrawRotated(esi, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), stack, &ignored, &ignored_2);
		return;
	}
	if (direction == 1u)
	{
		esi = MenuArrowDirection1Sprite_VA;
		UiElementSetColor(esi, eax);
		QuadDrawRotated(esi, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), stack, &ignored, &ignored_2);
		return;
	}
	if (direction != 2u)
	{
		if (direction != 3u)
		{
			UiElementSetColor(esi, eax);
			QuadDrawRotated(esi, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), stack, &ignored, &ignored_2);
			return;
		}
		esi = MenuArrowDirection3Sprite_VA;
		stack = 0xC2B40000u;
		UiElementSetColor(esi, eax);
		QuadDrawRotated(esi, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), stack, &ignored, &ignored_2);
		return;
	}
	esi = MenuArrowDirection2Sprite_VA;
	stack = 0x42B40000u;
	UiElementSetColor(esi, eax);
	QuadDrawRotated(esi, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), stack, &ignored, &ignored_2);
}

/* The MenuArrowElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MenuArrowElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint16_t edi = 0;
	uint32_t eax = 0, ebx = 0, edi_2 = 0, edx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, menu_arrow_element = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (edx != 0x7FFFu)
	{
		edi = 0u;
		if (edx != 0u)
		{
			if (edx != ebx)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				GameObjectEntry_timer(game_object_entry) = -1;
				return ebx;
			}
		}
		else
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				MenuArrowElement_alpha(object) = 0xFF;
				GameObjectEntry_timer(game_object_entry) = 0x19;
				return ebx;
			}
			if (id == 0xFFFBu)
			{
				menu_arrow_element = object;
				edi_2 = MenuArrowElement_alpha(menu_arrow_element) - 6u;
				MenuArrowElement_alpha(menu_arrow_element) = edi_2;
				if ((int32_t)edi_2 <= 0x40)
				{
					MenuArrowElement_alpha(menu_arrow_element) = 0x40;
					eax = GameObjectEntry_flags(game_object_entry) | ebx;
					GameObjectEntry_next_state(game_object_entry) = ebx;
					GameObjectEntry_flags(game_object_entry) = eax;
				}
				GameObjectEntry_timer(game_object_entry) = 0x19;
				return ebx;
			}
		}
		if (id != 0x2EE3u)
		{
			if (id != 0x2EE4u)
				return 0u;
			ScreenElementDeselect(handle);
			return ebx;
		}
		edx = GameObjectEntry_flags(game_object_entry) | ebx;
		GameObjectEntry_next_state(game_object_entry) = edi;
		GameObjectEntry_flags(game_object_entry) = edx;
		ScreenElementSelect(handle);
		return ebx;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return ebx;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu || id == 0x2EE0u || id == 0x2EE1u)
			return ebx;
		if (id == 0x2EE2u)
		{
			HudPieceDirectionDraw(object);
			return ebx;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(edx, handle);
		return ebx;
	}
	ScreenElementInitialize(handle, data, 0u);
	menu_arrow_element = saved_object;
	MEM32(menu_arrow_element + 0x2Cu) = 0u;
	MenuArrowElement_direction(menu_arrow_element) = 0;
	eax = GameObjectEntry_flags(game_object_entry) | ebx;
	GameObjectEntry_next_state(game_object_entry) = 0;
	GameObjectEntry_flags(game_object_entry) = eax;
	return ebx;
}

/* The MenuArrowElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MenuArrowElement_Startup(void)
{
	uint32_t eax = 0, ignored = 0;

	g_esp = g_esp - 0x10u;
	eax = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(MenuArrowDirection0Sprite_VA) = eax;
	vcRectSet(g_esp, 0xB5u, 0x54u, 0xBFu, 0x60u);
	UiElementSetBoundsFromObject(ignored, MenuArrowDirection0Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), g_esp, 0u, 0u);
	UiElementSetBoundsFromObject(ignored, MenuArrowDirection1Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), g_esp, 1u, 0u);
	eax = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	eax = UiElementSetBoundsFromObject(eax, MenuArrowDirection2Sprite_VA, eax, g_esp, 0u, 0u);
	eax = UiElementSetBoundsFromObject(eax, MenuArrowDirection3Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), g_esp, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MenuArrowElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MenuArrowElement_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	vcObjectReleaseField(MenuArrowDirection0Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection1Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection2Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection3Sprite_VA, &eax, &ignored_2);
	return eax;
}

/* Registers the MenuArrowElement type (ScreenElement 3), a piece drawn turned by its direction, 0 to 3
   (HudPieceDirectionDraw): the lists' and the veritech choice's arrows: fills its GameObjectType and
   stores it in its family. */
void MenuArrowElement_Register(uint32_t family)
{
	GameObjectType_load(MenuArrowElementType_VA) = 0u;
	GameObjectType_collect(MenuArrowElementType_VA) = 0u;
	GameObjectType_version(MenuArrowElementType_VA) = 0u;
	GameObjectType_flags(MenuArrowElementType_VA) = 0u;
	GameObjectType_size(MenuArrowElementType_VA) = 0x34u;
	GameObjectType_startup(MenuArrowElementType_VA) = MenuArrowElement_Startup_VA;
	GameObjectType_shutdown(MenuArrowElementType_VA) = MenuArrowElement_Shutdown_VA;
	GameObjectType_state_machine(MenuArrowElementType_VA) = MenuArrowElement_StateMachine_VA;
	GameObjectFamily_types(family)[3] = MenuArrowElementType_VA;
}

/* The RadarElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t RadarElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0;

	esi = RadarElementSceneObjects_VA;
	do
	{
		eax = MEM32(esi);
		g_eax = eax;
		eax = vcObjectRelease(eax);
		esi += 4u;
	} while ((int32_t)esi < 0x22456C);
	return eax;
}

/* Builds the element's matrices with Vector3Set, CameraBuildLookAt and ScreenElementInitialize, attaches
   its ten sub-objects built by vcRefObjectCreateFromObject/MeshWriteVertexColors, and stores the range
   read from the object cache into RadarRange_VA. */
void RadarElementInit(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t own_handle, uint32_t arg2, uint32_t arg3)
{
	uint32_t eax_2 = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, screen_element_start = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = own_handle;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	g_esp = g_esp - 0x64u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x6Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	screen_element_start = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBF800000u;
	edi_2 = g_esp + 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	x86_rep_stos32(edi_2, 0u, 0x10u);
	eax_2 = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	Vector3Set(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBF800000u;
	ecx = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	Vector3Set(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
	edx = MEM32(g_esp + 0x98u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = screen_element_start;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MEM32(g_esp + 0x84u) = 1u;
	MEM32(g_esp + 0x88u) = 2u;
	MEM32(g_esp + 0x80u) = 8u;
	ScreenElementInitialize(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
	ecx = g_esp + 0x5Cu;
	RadarElement_player(ebx) = ScreenElementStart_own(screen_element_start);
	MEM32(ebx + 0x54u) = 0u;
	g_esp = g_esp + 0x2Cu;
	MEM32(g_esp + 0x74u) = ecx;
	esi_2 = RadarElementSceneObjects_VA;
	edi_2 = ebx + 0x2Cu;
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2);
		eax_2 = vcRefObjectCreateFromObject(MEM32(g_esp));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		ecx = g_esp + 0x7Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		MEM32(edi_2) = eax_2;
		MeshWriteVertexColors(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ebx, &ebp_2);
		g_esp = g_esp + 0x10u;
		edi_2 += 4u;
		esi_2 += 4u;
	} while ((int32_t)esi_2 < 0x22456C);
	edx = RadarCameraEyeHeight_BITS;
	eax_2 = RadarCameraEyeBack_BITS;
	ecx = g_esp + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	ecx = MEM32(ebx);
	MEM32(g_esp + 0x2Cu) = edx;
	edx = g_esp + 0x1Cu;
	MEM32(g_esp + 0x30u) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax_2 = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0x3F800000u;
	MEM32(g_esp + 0x24u) = 0u;
	ebp_2 = CameraBuildLookAt(ebp_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
	eax_2 = LevelInPlay;
	g_esp = g_esp + 0x10u;
	if (eax_2 != 0u)
	{
		if (eax_2 == vcObjectCacheHandle)
		{
			eax_2 = vcObjectCacheData;
			RadarRange_BITS = MEM32(eax_2 + 0x11Cu);
			MEM32(ebp_2 + 0x18u) = 0xFFFFFFFFu;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x64u;
			g_esp = g_esp + 0x14u;
			return;
		}
		if ((eax_2 & ~0xFFFFFFu) != 0u)
		{
			eax_2 = 0u;
			RadarRange_BITS = MEM32(eax_2 + 0x11Cu);
			MEM32(ebp_2 + 0x18u) = 0xFFFFFFFFu;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x64u;
			g_esp = g_esp + 0x14u;
			return;
		}
		ecx = vcClassByType(((uint16_t)(LevelInPlay >> 16)));
		vcObjectCacheHandle = eax_2;
		eax_2 = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
		vcObjectCacheData = eax_2;
		RadarRange_BITS = MEM32(eax_2 + 0x11Cu);
		MEM32(ebp_2 + 0x18u) = 0xFFFFFFFFu;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x64u;
		g_esp = g_esp + 0x14u;
		return;
	}
	MEM32(ebp_2 + 0x18u) = 0xFFFFFFFFu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x64u;
	g_esp = g_esp + 0x14u;
}

/* Resolves the model and render-object handles through vcClassByType and vcObjectCacheData, temporarily
   replaces the render object's field 0x30 with arg2, calls ModelDrawIndexed on the model with arg0/arg1,
   then restores the field. */
void ModelDrawWithStateOverride(uint32_t eax, uint32_t ebx, uint32_t matrix, uint32_t position, uint32_t alpha)
{
	uint32_t eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_alpha = 0, saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	saved_alpha = alpha;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
	else
		eax_2 = GameObjectLastObject;
	ecx = MEM32(eax_2 + 0x54u);
	edi = vcObjectCacheHandle;
	if (ecx == edi || ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		ecx = vcObjectCacheData;
	else
	{
		edi = ecx;
		edx = vcClassByType(ecx >> 16);
		vcObjectCacheHandle = edi;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = ecx;
	}
	if (ebx != edi)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			edx = vcClassByType(ebx >> 16);
			edi = ebx;
			vcObjectCacheHandle = edi;
			ecx = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ecx;
			edx = ecx;
		}
	}
	else
		edx = ecx;
	edx = MEM32(edx + 0xCu);
	if (edx != edi)
	{
		if (edx == 0u || (edx & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = edx;
			edx = MEM32((edx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(edx >> 16) + 0x6Cu));
			vcObjectCacheData = edx;
			esi = edx;
		}
	}
	else
		esi = ecx;
	stack = MEM32(esi + 0x30u);
	MEM32(esi + 0x30u) = saved_alpha;
	ModelDrawIndexed(ebx, MEM32(eax_2), saved_matrix, saved_position);
	MEM32(esi + 0x30u) = stack;
}

/* Draws one object's marker on the radar for RadarElementDrawBlips: its place relative to the player's
   object turned by the player's heading (MatrixGetForwardHeading, Matrix3x3MultiplyVectorTransposed),
   pulled in to the edge when it is past RadarRange, its height above or below clamped to plus or minus
   10, drawn with ModelDrawWithStateOverride and a stalk line (LineVerticesDrawTransformed). */
void GameObjectDrawRadarMarker(uint32_t eax, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	uint16_t eax_3 = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_4C = 0, stack = 0, saved_edi = 0, stack_74 = 0, stack_78 = 0, saved_arg5 = 0, saved_arg4 = 0, saved_arg3 = 0, saved_arg2 = 0, saved_arg1 = 0, stack_200000 = 0;
	uint32_t t3 = 0, t4 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	stack_200000 = arg0;
	saved_arg1 = arg1;
	saved_arg2 = arg2;
	saved_arg3 = arg3;
	saved_arg4 = arg4;
	saved_arg5 = arg5;
	ecx = GameObjectLastHandle;
	ebp = stack_200000;
	ebx = eax;
	if (ebp != ecx)
	{
		GameObjectFromHandle(ebp, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
		esi = eax_2;
	}
	else
	{
		edi = GameObjectLastObject;
		esi = edi;
	}
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != ecx)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
		eax_2 = edi;
	if (MEM32(eax_2 + 0x44u) != ecx)
	{
		eax_2 = MEM32(esi + 0x28u);
		if (eax_2 != ecx)
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = edi;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	edx = MEM32(ebx + 4u);
	eax_2 = MEM32(ebx + 8u);
	MEM32(g_esp + 0x18u) = MEM32(ebx);
	MEM32(g_esp + 0x1Cu) = edx;
	MEM32(g_esp + 0x20u) = eax_2;
	stack = edi + 8u;
	stack_4C = g_esp + 0x18u;
	stack_200000 = g_esp;
	ebx = stack_4C;
	ecx = stack;
	eax_2 = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	if (!(x87_round((double)RadarRange * (double)RadarRange) < x87_round(x87_round(FLOAT_AT(g_esp + 8u) * FLOAT_AT(g_esp + 8u)) + x87_round(FLOAT_AT(g_esp) * FLOAT_AT(g_esp)))))
		f0 = FLOAT_AT(g_esp + 4u);
	else
	{
		ecx = g_esp;
		VectorNormalize(ecx, ecx, &ignored_3, &ebx, &ebp, &ignored64);
		stack_200000 = RadarRange_BITS;
		stack = g_esp;
		stack_4C = g_esp;
		ebx = stack;
		eax_2 = stack_4C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t2;
		f0 = 0.0f;
		MEMF(g_esp + 4u) = (float)f0;
	}
	t3 = saved_arg4;
	eax_3 = (uint16_t)x87_status(f0, 0.0f, 0u);
	if (t3 == 0u)
	{
		if (((eax_3 >> 8) & 1u) == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
	}
	else if (x86_parity_even((eax_3 >> 8) & 5u) == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	f0_2 = MatrixGetForwardHeading(edi + 0x30u);
	stack_200000 = float_to_bits((float)f0_2);
	MatrixSetEulerAngles(g_esp + 0x24u, stack_200000, 0u, 0u);
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != GameObjectLastHandle)
		GameObjectFromHandle(eax_2, &ignored_3, &ignored, &ignored_2);
	Matrix3x3MultiplyVectorTransposed(g_esp + 0x18u, g_esp + 0x24u, g_esp, &ignored_3, &ignored);
	MEMF(g_esp + 4u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x1Cu) / 7.5e+02) * 15.0);
	f0 = x87_round(1.0 / (double)RadarRange);
	MEMF(g_esp) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x18u) * f0) * 16.0);
	MEMF(g_esp + 8u) = (float)x87_round(x87_round(f0 * FLOAT_AT(g_esp + 0x20u)) * 16.0);
	ebp = MatrixBuildOrthonormalBasis(ebp, g_esp + 0x24u, g_esp, MEM32(esi));
	f0 = FLOAT_AT(g_esp + 4u);
	edx = MEM32(g_esp + 8u);
	MEM32(g_esp + 0xCu) = MEM32(g_esp);
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = edx;
	if (!(f0 > 1e+01))
	{
		if (FLOAT_AT(g_esp + 4u) < -1e+01)
			MEM32(g_esp + 4u) = 0xC1200000u;
	}
	else
		MEM32(g_esp + 4u) = 0x41200000u;
	if (x87_float(saved_arg5) < 0.5)
		LineVerticesDrawTransformed(g_esp, g_esp + 0xCu, saved_arg3, 0u, 0u, &ignored_3, &ignored, &ebp);
	if ((int32_t)saved_arg2 >= 0)
	{
		ecx = MEM32(g_esp);
		edx = MEM32(g_esp + 4u);
		eax_2 = MEM32(g_esp + 8u);
		MEMF(g_esp + 0x24u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) * 1.5);
		MEM32(g_esp + 0xCu) = ecx;
		f0 = FLOAT_AT(g_esp + 0x34u);
		MEM32(g_esp + 0x10u) = edx;
		MEM32(g_esp + 0x14u) = eax_2;
		MEMF(g_esp + 0x34u) = (float)x87_round(f0 * 1.5);
		MEMF(g_esp + 0x44u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) * 1.5);
		ModelDrawWithStateOverride(ebp, MEM32(esi + 0x50u), g_esp + 0x24u, g_esp + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(saved_arg5))));
		MEMF(g_esp + 0x24u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) * 0.6666667f);
		MEMF(g_esp + 0x34u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) * 0.6666667f);
		MEMF(g_esp + 0x44u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) * 0.6666667f);
	}
	stack_200000 = float_to_bits((float)x87_round(1.0 - x87_float(saved_arg5)));
	edi = stack_200000;
	ModelDrawWithStateOverride(ebp, MEM32(esi + saved_arg1 * 4u + 0x2Cu), g_esp + 0x24u, g_esp, edi);
	t4 = saved_arg4;
	eax_3 = (uint16_t)x87_status(fabs(FLOAT_AT(g_esp + 4u)), 1.5, 0u);
	if (t4 == 0u)
	{
		if (((eax_3 >> 8) & 0x41u) != 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		edx = MEM32(g_esp + 8u);
		MEM32(g_esp + 0xCu) = MEM32(g_esp);
		MEM32(g_esp + 0x14u) = edx;
		MEM32(g_esp + 0x10u) = 0u;
		ebp = MatrixBuildOrthonormalBasis(ebp, g_esp + 0x24u, g_esp + 0xCu, MEM32(esi));
		saved_edi = edi;
		stack_74 = g_esp + 0xCu;
		stack_78 = g_esp + 0x24u;
	}
	else
	{
		if (((eax_3 >> 8) & 0x41u) != 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		ecx = MEM32(g_esp + 8u);
		MEM32(g_esp + 0xCu) = MEM32(g_esp);
		MEM32(g_esp + 0x14u) = ecx;
		MEM32(g_esp + 0x10u) = 0u;
		ebp = MatrixBuildOrthonormalBasis(ebp, g_esp + 0x24u, g_esp + 0xCu, MEM32(esi));
		saved_edi = edi;
		stack_74 = g_esp + 0xCu;
		stack_78 = g_esp + 0x24u;
	}
	ModelDrawWithStateOverride(ebp, MEM32(esi + 0x48u), stack_78, stack_74, saved_edi);
	g_esp = g_esp + 0x48u;
}

/* For the GameObject given by arg0, walks the four handles at offset 0x1DC of its owner (the object
   reached through +0x28/+0x44), resolves each with GameObjectFromHandle, computes the contact offset
   from the owner's position and the owner's heading via MatrixGetForwardHeading, Matrix3x3Identity,
   MatrixSetHeadingPitch and OrthonormalBasisBuildFromDirection, and draws each contact with
   ModelDrawWithStateOverride. */
void RadarElementDrawContacts(uint32_t element_handle, uint32_t proximity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, radar_element = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, saved_proximity = 0, saved_element_handle = 0;
	uint32_t t6 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x3Cu;
	saved_element_handle = element_handle;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	eax = element_handle;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		radar_element = eax;
	}
	else
	{
		esi = GameObjectLastObject;
		radar_element = esi;
	}
	player = RadarElement_player(radar_element);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		ebx = eax;
	}
	else
		ebx = esi;
	player = RadarElement_player(radar_element);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		eax = esi;
	if (MEM32(eax + 0x44u) != ecx)
	{
		player = RadarElement_player(radar_element);
		if (player != ecx)
			GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		else
			eax = esi;
		GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
		esi = eax;
	}
	if (esi != 0u)
	{
		eax = EntityOldestIncomingMissileSlot(MEM32(ebx + 0x44u), esi);
		if ((int32_t)eax < 0)
		{
			g_esp = g_esp + 0x3Cu;
			return;
		}
		ebp = esi + 0x1DCu;
		stack_48 = 4u;
		do
		{
			eax = MEM32(ebp);
			if (eax != 0u)
			{
				if (eax != GameObjectLastHandle)
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				MEM32(g_esp) = MEM32(eax + 8u);
				MEM32(g_esp + 4u) = MEM32(eax + 0xCu);
				MEM32(g_esp + 8u) = MEM32(eax + 0x10u);
				stack_44 = esi + 8u;
				stack = g_esp;
				stack_4C = g_esp + 0xCu;
				ebx = stack;
				ecx = stack_44;
				eax = stack_4C;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				f0 = MatrixGetForwardHeading(esi + 0x30u);
				stack_4C = float_to_bits((float)f0);
				player = RadarElement_player(radar_element);
				if (player != GameObjectLastHandle)
					GameObjectFromHandle(player, &player, &ignored, &ignored_2);
				else
					player = GameObjectLastObject;
				stack_4C = float_to_bits((float)x87_round(x87_float(stack_4C) + FLOAT_AT(player + 0x388u)));
				Matrix3x3Identity(g_esp + 0x18u, &ignored_3, &ignored_2);
				MatrixSetHeadingPitch(g_esp + 0x18u, stack_4C, 0u, &ignored_3, &ignored);
				stack = g_esp + 0xCu;
				stack_44 = g_esp + 0x18u;
				stack_4C = g_esp;
				eax = stack_4C;
				ebx = stack_44;
				ecx = stack;
				t2 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
				t3 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				ecx = g_esp;
				MEM32(g_esp + 4u) = 0u;
				VectorNormalize(ecx, ecx, &ignored_3, &ebx, &ebp, &ignored64);
				OrthonormalBasisBuildFromDirection(g_esp + 0x18u, g_esp, &ignored_3, &ignored, &ebp);
				ebx = RadarElement_objects(radar_element)[2];
				MEM32(g_esp + 0xCu) = 0u;
				MEM32(g_esp + 0x10u) = 0u;
				MEM32(g_esp + 0x14u) = 0u;
				ModelDrawWithStateOverride(saved_element_handle, ebx, g_esp + 0x18u, g_esp + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(saved_proximity))));
			}
			ebp += 4u;
			t6 = stack_48;
			stack_48 = t6 - 1u;
		} while (t6 != 1u);
	}
	g_esp = g_esp + 0x3Cu;
}

/* Resolves a game-object handle and its target, gets the target position with
   ObjectiveGetTargetPosition, and builds the target's orthonormal orientation basis
   (MatrixGetForwardHeading, MatrixSetEulerAngles, Matrix3x3MultiplyVectorTransposed,
   OrthonormalBasisBuildFromDirection, ModelDrawWithStateOverride) into the output pointer used by
   RadarElementDraw. */
void RadarElementBuildTargetTransform(uint32_t ebp, uint32_t element_handle, uint32_t proximity, uint32_t *p_ebx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = element_handle;
	MEM32(g_esp + 8u) = proximity;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x54u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x5Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (ebp_2 != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi_2 = GameObjectLastObject;
		g_esp = g_esp + 4u;
		edi_2 = eax;
	}
	else
	{
		esi_2 = GameObjectLastObject;
		edi_2 = esi_2;
	}
	eax = MEM32(edi_2 + 0x28u);
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi_2 = GameObjectLastObject;
		g_esp = g_esp + 4u;
	}
	else
		eax = esi_2;
	if (MEM32(eax + 0x44u) != ecx)
	{
		eax = MEM32(edi_2 + 0x28u);
		if (eax != ecx)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(eax + 0x44u);
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		esi_2 = eax;
	}
	if (esi_2 != 0u)
	{
		ecx = g_esp + 0x64u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x34u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = ObjectiveGetTargetPosition(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 8u;
		if (eax != 0u)
		{
			ecx = MEM32(g_esp + 0x34u);
			edx = MEM32(g_esp + 0x38u);
			MEM32(g_esp + 0x18u) = MEM32(g_esp + 0x30u);
			MEM32(g_esp + 0x1Cu) = ecx;
			MEM32(g_esp + 0x20u) = edx;
			ecx = g_esp + 0x18u;
			edx = g_esp + 0x24u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = *p_ebx;
			MEM32(g_esp + 0x14u) = esi_2 + 8u;
			MEM32(g_esp + 0x18u) = ecx;
			MEM32(g_esp + 0x10u) = edx;
			ebx = MEM32(g_esp + 0x18u);
			ecx = MEM32(g_esp + 0x14u);
			eax = MEM32(g_esp + 0x10u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 + 0x30u;
			f0 = MatrixGetForwardHeading(MEM32(g_esp));
			MEMF(g_esp + 0x1Cu) = (float)f0;
			eax = MEM32(edi_2 + 0x28u);
			ecx = GameObjectLastHandle;
			g_esp = g_esp + 4u;
			if (eax != ecx)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ecx, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			f0_2 = FLOAT_AT(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			f0_2 = x87_round(f0_2 + FLOAT_AT(eax + 0x388u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			eax = g_esp + 0x4Cu;
			MEMF(g_esp) = (float)f0_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MatrixSetEulerAngles(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
			ecx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			eax = g_esp + 0x34u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			Matrix3x3MultiplyVectorTransposed(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored);
			ecx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x40u) = 0u;
			VectorNormalize(ecx, MEM32(g_esp), &ignored_3, &ebx, &ebp_2, &ignored64);
			edx = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			eax = g_esp + 0x64u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			OrthonormalBasisBuildFromDirection(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_3, &ignored, &ebp_2);
			f0_2 = x87_round(1.0 - FLOAT_AT(g_esp + 0x94u));
			g_esp = g_esp + 0x24u;
			ecx = g_esp + 0x2Cu;
			edx = g_esp + 0x44u;
			MEMF(g_esp) = (float)f0_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x30u) = 0u;
			MEM32(g_esp + 0x34u) = 0u;
			MEM32(g_esp + 0x38u) = 0u;
			ebx = MEM32(edi_2 + 0x30u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			ModelDrawWithStateOverride(ebp_2, ebx, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			g_esp = g_esp + 0xCu;
			*p_ebx = MEM32(g_esp);
			g_esp = g_esp + 4u;
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x54u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Resolves the object handle in arg0 and its target via ObjectGetTargetHandle, sends message 0xF003 to
   the target with GameObjectSendMessage, computes the forward heading with MatrixGetForwardHeading,
   builds a direction basis with MatrixSetEulerAngles, Matrix3x3MultiplyVectorTransposed and
   OrthonormalBasisBuildFromDirection, and hands the result to ModelDrawWithStateOverride to draw. */
void RadarElementDrawTarget(uint32_t element_handle, uint32_t proximity)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, radar_element = 0;
	uint32_t stack = 0, stack_9C = 0, saved_proximity = 0, saved_element_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x80u;
	saved_element_handle = element_handle;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	eax = element_handle;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		radar_element = eax;
	}
	else
	{
		esi = GameObjectLastObject;
		radar_element = esi;
	}
	player = RadarElement_player(radar_element);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		edi = eax;
	}
	else
		edi = esi;
	player = RadarElement_player(radar_element);
	if (player != ecx)
	{
		GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		eax = esi;
	if (MEM32(eax + 0x44u) != ecx)
	{
		player = RadarElement_player(radar_element);
		if (player != ecx)
			GameObjectFromHandle(player, &eax, &ignored, &ignored_2);
		else
			eax = esi;
		GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
		esi = eax;
	}
	if (esi != 0u)
	{
		ObjectGetTargetHandle(MEM32(edi + 0x44u), esi, &eax, &ignored);
		ebx = eax;
		if (ebx == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		if (ebx != GameObjectLastHandle)
			GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		stack_9C = g_esp + 0x50u;
		x86_rep_stos32(g_esp + 0x50u, 0u, 0xCu);
		edi = saved_element_handle;
		GameObjectSendMessage(0xF003u, edi, ebx, stack_9C, 0x30u, 0u, &eax, &ignored, &ignored_2, &esi);
		if (eax == 0u)
			f0 = FLOAT_AT(g_esp + 0x28u);
		else
		{
			f0 = FLOAT_AT(g_esp + 0x7Cu);
			ecx = MEM32(g_esp + 0x78u);
			MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x74u);
			MEM32(g_esp + 0x24u) = ecx;
		}
		edx = MEM32(g_esp + 0x20u);
		MEMF(g_esp + 8u) = (float)f0;
		eax = MEM32(g_esp + 0x24u);
		MEM32(g_esp) = edx;
		MEM32(g_esp + 4u) = eax;
		MEM32(g_esp + 0x1Cu) = esi + 8u;
		stack = g_esp;
		MEM32(g_esp + 0x18u) = g_esp + 0xCu;
		ebx = stack;
		ecx = MEM32(g_esp + 0x1Cu);
		eax = MEM32(g_esp + 0x18u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		f0_2 = MatrixGetForwardHeading(esi + 0x30u);
		stack = float_to_bits((float)f0_2);
		player = RadarElement_player(radar_element);
		if (player != GameObjectLastHandle)
			GameObjectFromHandle(player, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		MatrixSetEulerAngles(g_esp + 0x2Cu, float_to_bits((float)x87_round(x87_float(stack) + FLOAT_AT(player + 0x388u))), 0u, 0u);
		Matrix3x3MultiplyVectorTransposed(g_esp, g_esp + 0x2Cu, g_esp + 0xCu, &ignored_3, &ecx);
		MEM32(g_esp + 4u) = 0u;
		VectorNormalize(ecx, g_esp, &ignored_3, &ebx, &radar_element, &ignored64);
		OrthonormalBasisBuildFromDirection(g_esp + 0x2Cu, g_esp, &ignored_3, &ignored, &radar_element);
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		ModelDrawWithStateOverride(edi, MEM32(radar_element + 0x2Cu), g_esp + 0x2Cu, g_esp + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(saved_proximity))));
	}
	g_esp = g_esp + 0x80u;
}

/* For the radar: of the Entities of the type entity_type, the largest closeness to the player's target
   object: 1 inside the radius near_radius, 0 beyond far_radius, a straight ramp between; starts from
   start. RadarElementDraw uses it. */
double RadarElementMaxProximityOfType(uint32_t target_handle, uint32_t entity_type, uint32_t start, uint32_t near_radius, uint32_t far_radius)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0, saved_far_radius = 0, saved_near_radius = 0, stack_1FFFFC = 0, saved_entity_type = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_entity_type = entity_type;
	stack_1FFFFC = start;
	saved_near_radius = near_radius;
	saved_far_radius = far_radius;
	if (target_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &ignored_3, &ignored, &ignored_2);
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (MEM32(eax + 0x44u) != ecx)
	{
		esi = MEM32(esi + 0x28u);
		if (esi != ecx)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	if (eax == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	esi = MEM32(GameObjectFamilies(2) + saved_entity_type * 4u + 0x10u);
	ebp = MEM32(esi + 0x28u);
	edi = 0u;
	if ((int32_t)ebp <= 0)
	{
		f0 = x87_float(stack_1FFFFC);
		return f0;
	}
	do
	{
		eax = MEM32((MEM32(esi) + 0x1Cu) * edi + MEM32(esi + 0x24u));
		if ((int32_t)(eax & 0x7F800000u) > 0)
		{
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			stack_8 = saved_eax + 8u;
			stack = eax + 8u;
			ebx = stack;
			ecx = stack_8;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack_C = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
			if (!(x87_float(stack_C) >= x87_float(saved_far_radius)))
			{
				if (!(x87_float(stack_C) <= x87_float(saved_near_radius)))
					f0 = x87_round(1.0 - x87_round(x87_round(x87_float(stack_C) - x87_float(saved_near_radius)) / x87_round(x87_float(saved_far_radius) - x87_float(saved_near_radius))));
				else
					f0 = 1.0;
			}
			else
				f0 = 0.0f;
			if (f0 > x87_float(stack_1FFFFC))
				stack_1FFFFC = float_to_bits((float)f0);
		}
		edi++;
	} while ((int32_t)edi < (int32_t)ebp);
	f0 = x87_float(stack_1FFFFC);
	return f0;
}

/* Resolves the radar element's object and its model caches with GameObjectFromHandle and
   vcObjectCacheResolve and draws both with ModelDrawIndexed, using a vcGameTime modulo 6 flicker on the
   first model and a rotation/alpha taken from the stack arguments. */
void RadarElementDrawModels(uint32_t eax, uint32_t proximity)
{
	uint32_t eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_34 = 0, saved_proximity = 0;

	g_esp = g_esp - 0x30u;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != ecx)
	{
		GameObjectFromHandle(eax_2, &ignored_3, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
	}
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != ecx)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
	}
	else
		eax_2 = GameObjectLastObject;
	if (MEM32(eax_2 + 0x44u) != ecx)
	{
		eax_2 = MEM32(esi + 0x28u);
		if (eax_2 != ecx)
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = GameObjectLastObject;
		GameObjectFromHandle(MEM32(eax_2 + 0x44u), &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (eax_2 == 0u || !(x87_float(saved_proximity) > 0.0f))
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	eax_2 = MEM32(esi + 0x54u);
	vcObjectCacheResolve(&eax_2, &ignored_2);
	edx = x86_urem64(0u, (uint32_t)((0x3E0F83E1ull * (uint64_t)vcGameTime) >> 32) >> 3, 6u);
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0x3F800000u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0x3F800000u;
	if (edx > 2u)
	{
		eax_2 = MEM32(esi + 0x38u);
		vcObjectCacheResolve(&eax_2, &ignored_2);
		eax_2 = MEM32(eax_2 + 0xCu);
		vcObjectCacheResolve(&eax_2, &ignored_2);
		edi = eax_2;
		edx = MEM32(edi + 0x30u);
		MEMF(edi + 0x30u) = (float)x87_round(1.0 - x87_float(saved_proximity));
		stack_34 = edx;
		ModelDrawIndexed(MEM32(esi + 0x38u), MEM32(esi), g_esp + 0xCu, g_esp);
		MEM32(edi + 0x30u) = stack_34;
	}
	eax_2 = MEM32(esi + 0x4Cu);
	vcObjectCacheResolve(&eax_2, &ignored_2);
	eax_2 = MEM32(eax_2 + 0xCu);
	vcObjectCacheResolve(&eax_2, &ignored_2);
	edi = eax_2;
	stack_34 = MEM32(edi + 0x30u);
	MEM32(edi + 0x30u) = saved_proximity;
	ModelDrawIndexed(MEM32(esi + 0x4Cu), MEM32(esi), g_esp + 0xCu, g_esp);
	MEM32(edi + 0x30u) = stack_34;
	g_esp = g_esp + 0x30u;
}

/* Clears the depth buffer with vcScreenClearDepth and renders the radar element through
   RadarElementDrawBlips, RadarElementBuildTargetTransform, RadarElementDrawTarget and
   RadarElementDrawContacts, choosing ModelDrawWithStateOverride or RadarElementDrawModels from a float. */
void RadarElementDraw(uint32_t eax, uint32_t ebp, uint32_t esi)
{
	uint32_t eax_2 = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, radar_element = 0;
	uint32_t stack = 0;
	double f0 = 0;

	radar_element = eax;
	g_esp = g_esp - 0x30u;
	if ((uint32_t)HUDVisible != 0u)
	{
		ObjectHandleIsAlive(RadarElement_player(radar_element), &eax_2, &ignored, &ignored_2);
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		f0 = RadarElementMaxProximityOfType(esi, 5u, 0u, RadarScoutNearRadius_BITS, RadarScoutFarRadius_BITS);
		stack = float_to_bits((float)f0);
		f0 = RadarElementMaxProximityOfType(esi, 0x17u, stack, RadarSpaceScoutNearRadius_BITS, RadarSpaceScoutFarRadius_BITS);
		stack = float_to_bits((float)f0);
		ScreenUpdate(ScreenElement_camera(radar_element), &ignored_3, &ignored);
		vcScreenClearDepth(ScreenElement_camera(radar_element) + 0x2C0u, 0x3F800000u);
		edi = stack;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		RadarElementDrawBlips(esi, 0u, edi);
		RadarElementBuildTargetTransform(ebp, esi, edi, &radar_element, &esi, &edi);
		RadarElementDrawTarget(esi, edi);
		if (x87_float(stack) > 0.0f)
		{
			RadarElementDrawModels(esi, edi);
			RadarElementDrawBlips(esi, 1u, edi);
			RadarElementDrawContacts(esi, edi);
			g_esp = g_esp + 0x30u;
			return;
		}
		ebx = MEM32(radar_element + 0x38u);
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0x3F800000u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		MEM32(g_esp + 0x1Cu) = 0x3F800000u;
		MEM32(g_esp + 0x20u) = 0u;
		MEM32(g_esp + 0x24u) = 0u;
		MEM32(g_esp + 0x28u) = 0u;
		MEM32(g_esp + 0x2Cu) = 0x3F800000u;
		ModelDrawWithStateOverride(esi, ebx, g_esp + 0xCu, g_esp, float_to_bits((float)x87_round(1.0 - x87_float(stack))));
		RadarElementDrawBlips(esi, 1u, edi);
		RadarElementDrawContacts(esi, edi);
		g_esp = g_esp + 0x30u;
		return;
	}
	g_esp = g_esp + 0x30u;
}

/* The RadarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RadarElement_StateMachine(uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t ebx = 0, edi_2 = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
	uint32_t saved_object = 0;
	uint32_t t1 = 0;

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
		if (id == 0xFFFEu || id == 0x2EE0u)
			return 1u;
		if (id == 0x2EE1u)
		{
			RadarElementDraw(object, ebp, handle);
			return 1u;
		}
		if (id == 0x2EE2u)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		esi = saved_object + 0x2Cu;
		edi_2 = 0xAu;
		do
		{
			vcObjectRelease(MEM32(esi));
			MEM32(esi) = 0u;
			esi += 4u;
			t1 = edi_2;
			edi_2 = t1 - 1u;
		} while (t1 != 1u);
		return 1u;
	}
	ebx = object;
	RadarElementInit(data, ebx, ebp, handle, edi, game_object_entry, handle, time, sender);
	return 1u;
}

/* The RadarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RadarElement_Startup(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0;

	eax = vcObjectGet(8u, GuiRadarText_VA);
	ebp = eax;
	if (ebp != 0u)
	{
		vcObjectCacheResolve(&eax, &ignored);
		edi = eax;
		ebx = MEM32(edi + 0x104u);
		esi = 0u;
		if ((int32_t)ebx > 0)
		{
			do
			{
				if ((int32_t)esi < 0xA)
				{
					eax = vcObjectClone(MEM32(MEM32(edi + 0x108u) + esi * 8u));
					RadarElementSceneObjects(esi) = eax;
					vcSceneObjectChangeFlags(eax, 4u, 0u);
				}
				esi++;
			} while ((int32_t)esi < (int32_t)ebx);
		}
		vcObjectRelease(ebp);
	}
	eax = vcObjectGetFirstReference(GuiBlipRedText_VA);
	RadarElementGuiBlipRedSceneObject = eax;
	vcSceneObjectChangeFlags(eax, 0x14u, 0u);
	eax = vcObjectGetFirstReference(GuiBlipBlueText_VA);
	RadarElementGuiBlipBlueSceneObject = eax;
	vcSceneObjectChangeFlags(eax, 0x14u, 0u);
	eax = vcObjectGetFirstReference(GuiBlipGreenText_VA);
	RadarElementGuiBlipGreenSceneObject = eax;
	vcSceneObjectChangeFlags(eax, 0x14u, 0u);
	eax = vcObjectGetFirstReference(GuiBlipShadowText_VA);
	RadarElementGuiBlipShadowSceneObject = eax;
	vcSceneObjectChangeFlags(eax, 0x14u, 0u);
	eax = vcObjectGetFirstReference(FxStaticText_VA);
	RadarElementFxStaticSceneObject = eax;
	vcSceneObjectChangeFlags(eax, 0x14u, 0u);
	eax = vcObjectGetFirstReference(GuiBlipYellowText_VA);
	RadarElementGuiBlipYellowSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF055u, 3, eax, 0x14u, 0u);
	eax = g_eax;
	return eax;
}

/* Registers the RadarElement type (ScreenElement 0), its asset gui_radar: fills its GameObjectType and
   stores it in its family. */
void RadarElement_Register(uint32_t family)
{
	GameObjectType_load(RadarElementType_VA) = 0u;
	GameObjectType_collect(RadarElementType_VA) = 0u;
	GameObjectType_version(RadarElementType_VA) = 0u;
	GameObjectType_flags(RadarElementType_VA) = 0u;
	GameObjectType_size(RadarElementType_VA) = 0x58u;
	GameObjectType_startup(RadarElementType_VA) = RadarElement_Startup_VA;
	GameObjectType_shutdown(RadarElementType_VA) = RadarElement_Shutdown_VA;
	GameObjectType_state_machine(RadarElementType_VA) = RadarElement_StateMachine_VA;
	GameObjectFamily_types(family)[0] = RadarElementType_VA;
}

void ScreenElementFamilyRegister_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScreenElementFamilyRegister();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementFamilyShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = ScreenElementFamilyShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementInitialize(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementSelect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementSelect(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementDeselect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementDeselect(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementFreeCamera_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementFreeCamera(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementSetVisible_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	ScreenElementSetVisible(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ScreenElementIsVisible_entry(void)
{
	g_eax = ScreenElementIsVisible(ARG32(0));
	g_esp += 4u;
}

void ScreenElementSendSelect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t esi_out = g_esi;
	ScreenElementSendSelect(ARG32(0), ARG32(1), &eax_out, &ecx_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void ScreenElementIsSelected_entry(void)
{
	g_eax = ScreenElementIsSelected(ARG32(0));
	g_esp += 4u;
}

void ScreenElementSendDeselect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	ScreenElementSendDeselect(ARG32(0), ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void ScreenElementSendDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	ScreenElementSendDraw(ARG32(0), ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void ScreenFadeElementUpdate_entry(void)
{
	g_eax = ScreenFadeElementUpdate(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScreenFadeElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScreenFadeElementStart(g_eax, g_ecx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenFadeElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScreenFadeElementDraw(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenFadeElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenFadeElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenFadeElement_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScreenFadeElement_Register(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenFadeElementSet_entry(void)
{
	ScreenFadeElementSet(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TextDrawCenteredWithShadow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TextDrawCenteredWithShadow(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RectDrawBorderFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RectDrawBorderFrame(g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScrolledTextElementStart(g_eax, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElementDrawChosen_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScrolledTextElementDrawChosen(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElementDrawOpening_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ScrolledTextElementDrawOpening(g_eax, g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScrolledTextElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScrolledTextElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScrolledTextElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScrolledTextElement_Register_entry(void)
{
	ScrolledTextElement_Register(ARG32(0));
	g_esp += 4u;
}

void ScrolledTextElementSetText_entry(void)
{
	g_eax = ScrolledTextElementSetText(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScrolledTextElementSetSize_entry(void)
{
	ScrolledTextElementSetSize(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScreenElementSetOwnPair_entry(void)
{
	g_eax = ScreenElementSetOwnPair(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ScrolledTextElementSetBorders_entry(void)
{
	ScrolledTextElementSetBorders(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void ScreenElementSetHeight_entry(void)
{
	ScreenElementSetHeight(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScreenElementSetWidth_entry(void)
{
	ScreenElementSetWidth(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScrolledTextElementIsChosen_entry(void)
{
	g_eax = ScrolledTextElementIsChosen(ARG32(0));
	g_esp += 4u;
}

void ScreenElementSetPosition_entry(void)
{
	ScreenElementSetPosition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScrolledTextElementSetBackground_entry(void)
{
	ScrolledTextElementSetBackground(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ScrolledTextElementSetOpen_entry(void)
{
	ScrolledTextElementSetOpen(ARG32(0));
	g_esp += 4u;
}

void LetterboxElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LetterboxElementDraw(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LetterboxElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LetterboxElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LetterboxElement_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LetterboxElement_Register(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LetterboxSpriteRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = LetterboxSpriteRelease(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LetterboxDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t esi_out = g_esi;
	LetterboxDraw(&eax_out, &ecx_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void LetterboxDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LetterboxDestroy();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LetterboxCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LetterboxCreate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ButtonPromptElementStart(g_eax, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ButtonPromptElementDraw(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ButtonPromptElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ButtonPromptElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ButtonPromptElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ButtonPromptElement_Register_entry(void)
{
	ButtonPromptElement_Register(ARG32(0));
	g_esp += 4u;
}

void ButtonPromptElementSetButton_entry(void)
{
	g_eax = ButtonPromptElementSetButton(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ButtonPromptElementSetLayout_entry(void)
{
	ButtonPromptElementSetLayout(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TextLabelElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TextLabelElementStart(g_eax, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TextLabelElementDraw(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TextLabelElement_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TextLabelElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TextLabelElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElement_Register_entry(void)
{
	TextLabelElement_Register(ARG32(0));
	g_esp += 4u;
}

void TextLabelElementSetText_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	TextLabelElementSetText(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void TextLabelElementGetText_entry(void)
{
	g_eax = TextLabelElementGetText(ARG32(0));
	g_esp += 4u;
}

void TextLabelElementSetSize_entry(void)
{
	x87_push(TextLabelElementSetSize(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void ScreenElementRefreshTextLength_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	ScreenElementRefreshTextLength(ARG32(0), ARG32(1), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void TextLabelElementSetIcon_entry(void)
{
	TextLabelElementSetIcon(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TextLabelElementSetIconOverlay_entry(void)
{
	TextLabelElementSetIconOverlay(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TextLabelElementSetKind_entry(void)
{
	TextLabelElementSetKind(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TextLabelElementSetEnabled_entry(void)
{
	TextLabelElementSetEnabled(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TextLabelElementGetTextWidth_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(TextLabelElementGetTextWidth(ARG32(0), ARG32(1)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextLabelElementSetString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TextLabelElementSetString(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimerElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TimerElementDraw(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimerElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimerElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimerElement_Register_entry(void)
{
	TimerElement_Register(ARG32(0));
	g_esp += 4u;
}

void TimerElementSetText_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimerElementSetText(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void TimerElementSetVisible_entry(void)
{
	g_eax = TimerElementSetVisible(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MessagePortraitUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessagePortraitUpdate(g_ecx, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MessagePortraitDraw(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessagePortraitElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessagePortraitElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitShow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MessagePortraitShow(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void MessagePortraitPlacePieces_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessagePortraitPlacePieces(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MessagePortraitInit(g_ebx, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessagePortraitElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessagePortraitElement_Register_entry(void)
{
	MessagePortraitElement_Register(ARG32(0));
	g_esp += 4u;
}

void MessageBoxElementUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessageBoxElementUpdate(g_ecx, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessageBoxElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessageBoxElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElementIsShowing_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	MessageBoxElementIsShowing(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void TextDrawWrappedAligned_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = TextDrawWrappedAligned(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextWrapToWidth_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	TextWrapToWidth(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void MessageBoxElementDrawText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MessageBoxElementDrawText(g_ebx, g_ebp, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessageBoxElement_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElement_Register_entry(void)
{
	MessageBoxElement_Register(ARG32(0));
	g_esp += 4u;
}

void MessageBoxElementInitialize_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	MessageBoxElementInitialize(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out, &ebx_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void MissionBoundaryElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionBoundaryElementStart(g_eax, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionBoundaryElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionBoundaryElementDraw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionBoundaryElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionBoundaryElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionBoundaryElement_Register_entry(void)
{
	MissionBoundaryElement_Register(ARG32(0));
	g_esp += 4u;
}

void PackArmorBarInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PackArmorBarInit(g_eax, g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PackArmorBarDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PackArmorBarDraw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PackArmorBarElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PackArmorBarElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PackArmorBarElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PackArmorBarElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PackArmorBarElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PackArmorBarElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PackArmorBarElement_Register_entry(void)
{
	PackArmorBarElement_Register(ARG32(0));
	g_esp += 4u;
}

void FriendlyReticleElementFindTargets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FriendlyReticleElementFindTargets(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElementResetTargetSlot_entry(void)
{
	FriendlyReticleElementResetTargetSlot(g_eax);
	g_esp += 4u;
}

void FriendlyReticleElementInitTargets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FriendlyReticleElementInitTargets(g_eax, g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FriendlyReticleElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FriendlyReticleElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PositionInterpolateClamped_entry(void)
{
	g_ebp = PositionInterpolateClamped(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void FriendlyReticleElementDrawTargetMarker_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FriendlyReticleElementDrawTargetMarker(g_eax, g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElementUpdateTargetSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FriendlyReticleElementUpdateTargetSlot(g_eax, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElementGatherTargets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FriendlyReticleElementGatherTargets(g_edx, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FriendlyReticleElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FriendlyReticleElement_Register_entry(void)
{
	FriendlyReticleElement_Register(ARG32(0));
	g_esp += 4u;
}

void MissileLockElementClearMissLockState_entry(void)
{
	MissileLockElementClearMissLockState();
	g_esp += 4u;
}

void MissileLockElementAcquireTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLockElementAcquireTarget(g_eax, g_ebx, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElementDestroyTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileLockElementDestroyTarget(g_eax, g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElementClearTarget_entry(void)
{
	MissileLockElementClearTarget(ARG32(0));
	g_esp += 4u;
}

void MissileLockElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileLockElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileLockElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElementMissLockSpriteUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLockElementMissLockSpriteUpdate(g_eax, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElementStateTrackTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLockElementStateTrackTarget(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileLockElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLockElement_Register_entry(void)
{
	MissileLockElement_Register(ARG32(0));
	g_esp += 4u;
}

void MissionMenuElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionMenuElement_StateMachine(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionMenuElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionMenuElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuElement_Register_entry(void)
{
	MissionMenuElement_Register(ARG32(0));
	g_esp += 4u;
}

void MissionMenuElementSetPictures_entry(void)
{
	MissionMenuElementSetPictures(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TargetMarkerElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetMarkerElementStart(g_eax, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetMarkerElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetMarkerElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetMarkerElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetMarkerElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PointHistoryAddAndAverage_entry(void)
{
	PointHistoryAddAndAverage(g_edx, ARG32(0));
	g_esp += 4u;
}

void TargetScreenMarkerDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetScreenMarkerDraw(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetMarkerElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetMarkerElement_StateMachine(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetMarkerElement_Register_entry(void)
{
	TargetMarkerElement_Register(ARG32(0));
	g_esp += 4u;
}

void VersusKillsElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VersusKillsElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VersusKillsElement_Register_entry(void)
{
	VersusKillsElement_Register(ARG32(0));
	g_esp += 4u;
}

void TargetLockResetCornerAngles_entry(void)
{
	TargetLockResetCornerAngles(g_eax);
	g_esp += 4u;
}

void TargetReticleElementStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetReticleElementStart(g_eax, g_ecx, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetReticleElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetReticleElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetReticleElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetReticleElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetLockDrawMarker_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetLockDrawMarker(g_eax, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetLockDrawBracket_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetLockDrawBracket(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetLockUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TargetLockUpdate(g_ebx, g_ebp, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetReticleElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetReticleElement_StateMachine(g_ebx, g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetReticleElement_Register_entry(void)
{
	TargetReticleElement_Register(ARG32(0));
	g_esp += 4u;
}

void GunCrosshairElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunCrosshairElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunCrosshairElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunCrosshairElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunCrosshairElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GunCrosshairElementDraw(g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunCrosshairElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunCrosshairElement_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunCrosshairElement_Register_entry(void)
{
	GunCrosshairElement_Register(ARG32(0));
	g_esp += 4u;
}

void PickupReticleElementBuildTargetList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PickupReticleElementBuildTargetList(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_ResetTargets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PickupReticleElement_ResetTargets(g_eax, g_ebx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PickupReticleElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PickupReticleElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_DrawTargetReticle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PickupReticleElement_DrawTargetReticle(g_eax, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_DrawVisibleReticles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PickupReticleElement_DrawVisibleReticles(g_eax, ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PickupReticleElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PickupReticleElement_Register_entry(void)
{
	PickupReticleElement_Register(ARG32(0));
	g_esp += 4u;
}

void IncomingMissileElement_Draw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	IncomingMissileElement_Draw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void IncomingMissileElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = IncomingMissileElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void IncomingMissileElement_Register_entry(void)
{
	IncomingMissileElement_Register(ARG32(0));
	g_esp += 4u;
}

void ItemHeldElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ItemHeldElementDraw(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemHeldElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemHeldElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemHeldElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemHeldElement_Register_entry(void)
{
	ItemHeldElement_Register(ARG32(0));
	g_esp += 4u;
}

void HudGaugeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HudGaugeDraw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnemyTargetElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EnemyTargetElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnemyTargetElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EnemyTargetElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnemyTargetElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EnemyTargetElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EnemyTargetElement_Register_entry(void)
{
	EnemyTargetElement_Register(ARG32(0));
	g_esp += 4u;
}

void HealthBarInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HealthBarInit(g_eax, g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HealthBarDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HealthBarDraw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HealthBarElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HealthBarElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HealthBarElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HealthBarElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HealthBarElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HealthBarElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HealthBarElement_Register_entry(void)
{
	HealthBarElement_Register(ARG32(0));
	g_esp += 4u;
}

void SniperChargeGaugeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SniperChargeGaugeInit(g_eax, g_ecx, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperChargeGaugeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SniperChargeGaugeDraw(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperChargeGaugeElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperChargeGaugeElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperChargeGaugeElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperChargeGaugeElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperChargeGaugeElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperChargeGaugeElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperChargeGaugeElement_Register_entry(void)
{
	SniperChargeGaugeElement_Register(ARG32(0));
	g_esp += 4u;
}

void GunAmmoGaugeElementInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GunAmmoGaugeElementInit(g_eax, g_ecx, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HudDrawObjectGauge_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HudDrawObjectGauge(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunAmmoGaugeElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunAmmoGaugeElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunAmmoGaugeElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunAmmoGaugeElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunAmmoGaugeElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunAmmoGaugeElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunAmmoGaugeElement_Register_entry(void)
{
	GunAmmoGaugeElement_Register(ARG32(0));
	g_esp += 4u;
}

void MissileCountElementDrawSlots_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileCountElementDrawSlots(ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileCountElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileCountElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileCountElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileCountElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileCountElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileCountElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileCountElement_Register_entry(void)
{
	MissileCountElement_Register(ARG32(0));
	g_esp += 4u;
}

void HudPieceDirectionDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HudPieceDirectionDraw(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MenuArrowElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MenuArrowElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MenuArrowElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MenuArrowElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MenuArrowElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MenuArrowElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MenuArrowElement_Register_entry(void)
{
	MenuArrowElement_Register(ARG32(0));
	g_esp += 4u;
}

void RadarElement_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RadarElement_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElementInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementInit(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ModelDrawWithStateOverride_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ModelDrawWithStateOverride(g_eax, g_ebx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDrawRadarMarker_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawRadarMarker(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElementDrawContacts_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementDrawContacts(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElementBuildTargetTransform_entry(void)
{
	uint32_t ebp_kept = g_ebp;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	RadarElementBuildTargetTransform(g_ebp, ARG32(0), ARG32(1), &ebx_out, &esi_out, &edi_out);
	g_ebp = ebp_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void RadarElementDrawTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementDrawTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElementMaxProximityOfType_entry(void)
{
	x87_push(RadarElementMaxProximityOfType(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3)));
	g_esp += 4u;
}

void RadarElementDrawModels_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementDrawModels(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementDraw(g_eax, g_ebp, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RadarElement_StateMachine(g_ebp, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElement_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RadarElement_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElement_Register_entry(void)
{
	RadarElement_Register(ARG32(0));
	g_esp += 4u;
}
