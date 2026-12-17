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
	uint32_t camera = 0, edx = 0, ignored = 0, ignored_2 = 0, rect = 0, result = 0, screen_element = 0, screen_element_2 = 0, screen_element_handle = 0, screen_element_start = 0, with_camera_2 = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &ignored_2);
		screen_element_2 = screen_element;
	}
	else
		screen_element_2 = GameObjectLastObject;
	screen_element_start = start;
	rect = screen_element_2 + 4u;
	ScreenElement_place(screen_element_2) = ScreenElementStart_place(screen_element_start);
	vcRectCopy(rect, screen_element_start);
	vcRectPlace(rect, ScreenElementStart_place(screen_element_start));
	edx = g_edx;
	with_camera_2 = with_camera;
	if (with_camera_2 == 0u)
	{
		ScreenElement_camera(screen_element_2) = 0u;
		ScreenElement_flags(screen_element_2) = 0u;
		ScreenElement_owner(screen_element_2) = ScreenElementStart_owner(screen_element_start);
		return with_camera_2;
	}
	camera = CameraCreate(edx);
	ScreenElement_camera(screen_element_2) = camera;
	result = CameraSetPerspective(camera, 0x3F000000u, 0x42C80000u, 0x42C80000u, screen_element_start);
	ScreenElement_flags(screen_element_2) = 0u;
	ScreenElement_owner(screen_element_2) = ScreenElementStart_owner(screen_element_start);
	return result;
}

/* Sets an element's chosen flag (1) and tells its owner (0x32CC). */
uint32_t ScreenElementSelect(uint32_t element_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, screen_element = 0, screen_element_handle = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &ignored_2);
	else
		screen_element = GameObjectLastObject;
	ScreenElement_flags(screen_element) |= 1u;
	eax = ScreenElement_owner(screen_element);
	if (eax != 0u)
		GameObjectSendMessage(0x32CCu, screen_element_handle, eax, 0u, 0u, 0u, &eax, &ignored, &ignored_2);
	return eax;
}

/* Clears an element's chosen flag if set and tells its owner (0x32CD). */
uint32_t ScreenElementDeselect(uint32_t element_handle)
{
	uint32_t eax = 0, flags = 0, ignored = 0, ignored_2 = 0, screen_element_handle = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(screen_element_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	flags = ScreenElement_flags(eax);
	if ((flags & 1u) != 0u)
	{
		ScreenElement_flags(eax) = flags & ~1u;
		eax = ScreenElement_owner(eax);
		if (eax != 0u)
			GameObjectSendMessage(0x32CDu, screen_element_handle, eax, 0u, 0u, 0u, &eax, &ignored, &ignored_2);
	}
	return eax;
}

/* Frees a screen element's camera, if it has one. */
uint32_t ScreenElementFreeCamera(uint32_t edx, uint32_t element_handle)
{
	uint32_t camera = 0, ignored = 0, screen_element = 0, screen_element_handle = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &edx);
	else
		screen_element = GameObjectLastObject;
	camera = ScreenElement_camera(screen_element);
	if (camera == 0u)
		return camera;
	CameraFree(camera, &camera, &edx);
	return camera;
}

/* Shows a screen element (clears its hidden flag, 2) or hides it (sets it): a hidden one gets none of
   its screen's messages. */
void ScreenElementSetVisible(uint32_t element_handle, uint32_t visible, uint32_t *p_screen_element, uint32_t *p_edx)
{
	uint32_t flags = 0, ignored = 0, screen_element_handle = 0;
	uint32_t t1 = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(screen_element_handle, p_screen_element, &ignored, p_edx);
	else
		*p_screen_element = GameObjectLastObject;
	t1 = visible;
	flags = ScreenElement_flags(*p_screen_element);
	if (t1 == 0u)
	{
		ScreenElement_flags(*p_screen_element) = flags | 2u;
		return;
	}
	ScreenElement_flags(*p_screen_element) = flags & ~2u;
}

/* Whether a screen element is not hidden. */
uint32_t ScreenElementIsVisible(uint32_t element_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, screen_element = 0, screen_element_handle = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &ignored_2);
		return ~(ScreenElement_flags(screen_element) >> 1) & 1u;
	}
	return ~(ScreenElement_flags(GameObjectLastObject) >> 1) & 1u;
}

/* Tells an element it is the one chosen (0x2EE3), from its screen. */
void ScreenElementSendSelect(uint32_t screen, uint32_t element, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ignored = 0, receiver = 0;

	*p_ecx = screen;
	receiver = element;
	GameObjectSendMessage(0x2EE3u, *p_ecx, receiver, 0u, 0u, 0u, p_eax, p_ecx, &ignored);
}

/* Whether a screen element is chosen (its flag 1, the one ScreenElementSelect sets and
   ScreenElementDeselect clears): VersusSetupScreenReadPad reads the menu's options with it. */
uint32_t ScreenElementIsSelected(uint32_t element)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, screen_element = 0, screen_element_handle = 0, selected = 0;

	screen_element_handle = element;
	if (screen_element_handle == GameObjectLastHandle)
	{
		selected = ScreenElement_flags(GameObjectLastObject);
		selected = selected & ~0xFEu;
		carry = (uint8_t)selected > 0u;
		selected = 0u - (selected - selected - carry);
		return selected;
	}
	GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &ignored_2);
	selected = ScreenElement_flags(screen_element);
	selected = selected & ~0xFEu;
	carry = (uint8_t)selected > 0u;
	selected = 0u - (selected - selected - carry);
	return selected;
}

/* Tells an element it is no longer the one chosen (0x2EE4), from its screen. */
uint32_t ScreenElementSendDeselect(uint32_t screen, uint32_t element)
{
	uint32_t answered = 0, ignored = 0, ignored_2 = 0, receiver = 0, sender = 0;

	receiver = element;
	sender = screen;
	GameObjectSendMessage(0x2EE4u, sender, receiver, 0u, 0u, 0u, &answered, &ignored, &ignored_2);
	return answered;
}

typedef volatile struct
{
	uint32_t element;
	uint32_t data;
} ScreenElementSendDraw_Locals;

/* Sends the draw message (0x2EE2) to a screen element: the pair of ScreenElementSendSelect and
   ScreenElementSendDeselect. */
uint32_t ScreenElementSendDraw(uint32_t element, uint32_t screen)
{
	ScreenElementSendDraw_Locals *local = NULL;
	uint32_t answered = 0, element_2 = 0, frame = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (ScreenElementSendDraw_Locals *)XBOX_PTR(frame);
	local->element = element;
	local->data = screen;
	element_2 = local->element;
	local->data = local->data;
	GameObjectSendMessage(0x2EE2u, 0u, element_2, frame + 4u, 4u, 0u, &answered, &ignored, &ignored_2);
	g_esp = g_esp + 8u;
	return answered;
}

/* Moves a fade's alpha by its direction and its time: at 255 going up it stops, or turns back with mode
   2; at 0 going down it stops. */
uint32_t ScreenFadeElementUpdate(uint32_t entry, uint32_t element)
{
	uint32_t alpha = 0, alpha_2 = 0, direction = 0, ebx = 0, game_object_entry = 0, screen_fade_element = 0;
	double f0 = 0;

	screen_fade_element = element;
	direction = ScreenFadeElement_direction(screen_fade_element);
	ebx = 0u;
	if (direction == 0u)
	{
		game_object_entry = entry;
		GameObjectEntry_update(game_object_entry) = ebx;
		return game_object_entry;
	}
	f0 = (double)(int32_t)ScreenFadeElement_time(screen_fade_element);
	if (ScreenFadeElement_time(screen_fade_element) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	alpha = ScreenFadeElement_alpha(screen_fade_element) + x87_ftol(x87_round(x87_round(255.0 / x87_round(f0 * 0.03030303f)) * (double)(int32_t)direction));
	ScreenFadeElement_alpha(screen_fade_element) = alpha;
	game_object_entry = alpha;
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
	alpha_2 = 0xFFu;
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
		ScreenFadeElement_alpha(screen_fade_element) = alpha_2;
		return game_object_entry;
	}
	ScreenFadeElement_direction(screen_fade_element) = -1;
	ScreenFadeElement_alpha(screen_fade_element) = alpha_2;
	return game_object_entry;
}

/* Starts a fade: its rectangle, alpha 0 going up, no colour, mode 0, and ScreenFadeElementUpdate as its
   update. */
void ScreenFadeElementStart(uint32_t data, uint32_t handle, uint32_t element, uint32_t entry)
{
	ScreenElementInitialize(handle, data, 0u);
	ScreenFadeElement_alpha(element) = 0;
	ScreenFadeElement_direction(element) = 1;
	ScreenFadeElement_colour(element) = 0u;
	ScreenFadeElement_mode(element) = 0;
	GameObjectEntry_timer(entry) = -1;
	GameObjectEntry_update(entry) = ScreenFadeElementUpdate_VA;
}

/* Draws ScreenFadeSprite over the whole viewport (vcViewportRect) in the fade's colour with its alpha. */
void ScreenFadeElementDraw(uint32_t fade)
{
	uint32_t height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	UiElementSetColor(ScreenFadeSprite_VA, (ScreenFadeElement_colour(fade) & 0xFFFFFFu) | ((uint32_t)ScreenFadeElement_alpha(fade) << 24));
	height = (uint32_t)vcRect_bottom(vcViewportRect_VA) - vcRect_top(vcViewportRect_VA);
	vcSprite_width(ScreenFadeSprite_VA) = (float)(double)(int32_t)((uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA));
	vcSprite_height(ScreenFadeSprite_VA) = (float)(double)(int32_t)height;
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
	uint32_t alpha = 0, ignored = 0, ignored_2 = 0, mode_2 = 0, mode_left = 0, screen_fade_element = 0, screen_fade_element_handle = 0;
	uint32_t t1 = 0, t2 = 0;

	screen_fade_element_handle = element;
	if (screen_fade_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(screen_fade_element_handle, &screen_fade_element, &ignored, &ignored_2);
	else
		screen_fade_element = GameObjectLastObject;
	mode_2 = mode;
	ScreenFadeElement_colour(screen_fade_element) = colour;
	ScreenFadeElement_time(screen_fade_element) = time_ms;
	alpha = 0u;
	ScreenFadeElement_mode(screen_fade_element) = mode_2;
	t1 = mode_2;
	mode_left = t1;
	if (t1 == 0u)
	{
		ScreenFadeElement_alpha(screen_fade_element) = alpha;
		ScreenFadeElement_direction(screen_fade_element) = 1;
		return;
	}
	t2 = mode_left;
	mode_left = t2 - 1u;
	if (t2 == 1u)
	{
		ScreenFadeElement_alpha(screen_fade_element) = 0xFF;
		ScreenFadeElement_direction(screen_fade_element) = -1;
		return;
	}
	if (mode_left != 1u)
		return;
	ScreenFadeElement_alpha(screen_fade_element) = alpha;
	ScreenFadeElement_direction(screen_fade_element) = 1;
}

/* Draws the string whose id is esi+0x28 (fetched with vcStringManagerGetText) centered in the esi+4..0xC
   rectangle, measuring with vcTextWidth and vcTextGetSize and calling vcTextDraw twice, once black
   offset by 1 for a shadow and once in the esi+0x30 color. */
void TextDrawCenteredWithShadow(uint32_t element)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, left = 0, string_table = 0, text = 0, text_3 = 0;
	uint32_t text_5 = 0;
	float stack = 0, stack_8 = 0;
	double ignored64 = 0, text_size = 0, text_width = 0;

	text_5 = ScrolledTextElement_text(element);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, text_5, &text, &ignored, &ignored_2);
	text_3 = text;
	if (ScrolledTextElement_text(element) > 0)
	{
		ecx = ScrolledTextElement_size_BITS(element);
		ignored64 = vcTextSetSize(ecx);
		left = ScreenElement_rect(element)[0];
		stack = (float)(double)(int32_t)(((int32_t)(ScreenElement_rect(element)[2] - left) >> 1) + left);
		stack_8 = (float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[1] + (double)ScrolledTextElement_size(element)) - x87_round((double)ScrolledTextElement_size(element) * 0.33333334f));
		text_width = vcTextWidth(text_3);
		stack = (float)x87_round(stack - x87_round(text_width * 0.5));
		text_size = vcTextGetSize();
		stack_8 = (float)x87_round(stack_8 - x87_round(text_size * 0.5));
		vcTextDraw(float_to_bits((float)x87_round(stack + 1.0)), float_to_bits((float)x87_round(stack_8 + 1.0)), 0xFF000000u, text_3);
		vcTextDraw(float_to_bits(stack), float_to_bits(stack_8), ScrolledTextElement_text_colour(element), text_3);
		ignored64 = vcTextSetSize(0xBF800000u);
	}
}

typedef volatile struct
{
	uint32_t at_0[4];
} RectDrawBorderFrame_Locals;

/* Draws the border and corner pieces of a rect around the passed rectangle using QuadDrawClipped and
   QuadDrawRotated, picking the edge/corner sub-rects through vcRectSet and vcRectCopy and drawing a
   second, differently-textured frame when the flag bit at edi+0x18 is set and MEM32(0x1AEC90) is
   non-zero. */
void RectDrawBorderFrame(uint32_t rect, uint32_t element)
{
	RectDrawBorderFrame_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	float stack = 0, stack_28 = 0;
	double f0 = 0, height = 0, width = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (RectDrawBorderFrame_Locals *)XBOX_PTR(frame);
	stack_28 = (float)(double)(int32_t)((uint32_t)vcRect_right(rect) - vcRect_left(rect));
	stack = (float)(double)(int32_t)((uint32_t)vcRect_bottom(rect) - vcRect_top(rect));
	if ((uint32_t)ScrolledTextElement_framed(element) != 0u)
	{
		vcRectCopy(frame, rect);
		f0 = (double)(int32_t)local->at_0[1];
		vcSprite_width(ScrolledTextFillSprite_VA) = 16.0;
		vcSprite_height(ScrolledTextFillSprite_VA) = 16.0;
		QuadDrawClipped(ScrolledTextTopLeftSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)f0), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ScrolledTextTopRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[2] - 16.0)), float_to_bits((float)(double)(int32_t)local->at_0[1]), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(element) != 0u)
		{
			QuadDrawClipped(ScrolledTextBottomRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[2] - 16.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
			QuadDrawClipped(ScrolledTextBottomLeftSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
		}
		vcSprite_height(ScrolledTextTopEdgeSprite_VA) = 16.0;
		width = x87_round(stack_28 - 32.0);
		vcSprite_height(ScrolledTextBottomEdgeSprite_VA) = 16.0;
		vcSprite_width(ScrolledTextTopEdgeSprite_VA) = (float)width;
		stack_28 = (float)width;
		vcSprite_width(ScrolledTextBottomEdgeSprite_VA) = (float)width;
		if (ScrolledTextElement_border_a(element) != 0u)
			QuadDrawClipped(ScrolledTextTopEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)(double)(int32_t)local->at_0[1]), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_border_b(element) != 0u && ScrolledTextElement_chosen(element) != 0u)
			QuadDrawClipped(ScrolledTextBottomEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
		vcSprite_width(ScrolledTextSideEdgeSprite_VA) = 16.0;
		height = x87_round(stack - 32.0);
		stack = (float)height;
		vcSprite_height(ScrolledTextSideEdgeSprite_VA) = (float)height;
		if (ScrolledTextElement_border_d(element) != 0u)
			QuadDrawRotated(ScrolledTextSideEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[2] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), 0x43340000u, &ignored, &ignored_2);
		if (ScrolledTextElement_border_c(element) != 0u)
			QuadDrawClipped(ScrolledTextSideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)x87_round((double)(int32_t)local->at_0[1] + 16.0)), &ignored, &ignored_2, &ignored_3);
		vcObjectAssignRef(ScrolledTextFillSprite_VA, ScrolledTextFillTexture);
		vcRectSet(frame + 0x10u, 0x10u, 0x62u, 0x20u, 0x6Fu);
		UiElementSetBoundsFromObject(ignored, ScrolledTextFillSprite_VA, vcSprite_texture(ScrolledTextFillSprite_VA), frame + 0x10u, 0u, 0u);
		vcSprite_height(ScrolledTextFillSprite_VA) = stack;
		vcSprite_width(ScrolledTextFillSprite_VA) = (float)x87_round(stack_28 + 1.0);
		QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[1] + 16.0)), &ignored, &ignored_2, &ignored_3);
		if ((MEM8(ScreenElement_flags_VA(element)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
		QuadDrawClipped(ScrolledTextOverlayTopLeftSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)(double)(int32_t)local->at_0[1]), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ScrolledTextOverlayTopRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[2] - 16.0)), float_to_bits((float)(double)(int32_t)local->at_0[1]), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(element) != 0u)
		{
			QuadDrawClipped(ScrolledTextOverlayBottomRightSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[2] - 16.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
			QuadDrawClipped(ScrolledTextOverlayBottomLeftSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
		}
		width = stack_28;
		vcSprite_height(ScrolledTextOverlayTopEdgeSprite_VA) = 16.0;
		vcSprite_width(ScrolledTextOverlayTopEdgeSprite_VA) = (float)width;
		vcSprite_height(ScrolledTextOverlayBottomEdgeSprite_VA) = 16.0;
		vcSprite_width(ScrolledTextOverlayBottomEdgeSprite_VA) = (float)width;
		if (ScrolledTextElement_border_a(element) != 0u)
			QuadDrawClipped(ScrolledTextOverlayTopEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)(double)(int32_t)local->at_0[1]), &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_border_b(element) != 0u && ScrolledTextElement_chosen(element) != 0u)
			QuadDrawClipped(ScrolledTextOverlayBottomEdgeSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), &ignored, &ignored_2, &ignored_3);
		vcSprite_width(ScrolledTextOverlaySideEdgeSprite_VA) = 16.0;
		vcSprite_height(ScrolledTextOverlaySideEdgeSprite_VA) = stack;
		if (ScrolledTextElement_border_d(element) != 0u)
			QuadDrawRotated(ScrolledTextOverlaySideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[2]), float_to_bits((float)x87_round((double)(int32_t)local->at_0[3] - 16.0)), 0x43340000u, &ignored, &ignored_2);
		if (ScrolledTextElement_border_c(element) != 0u)
			QuadDrawClipped(ScrolledTextOverlaySideEdgeSprite_VA, float_to_bits((float)(double)(int32_t)local->at_0[0]), float_to_bits((float)x87_round((double)(int32_t)local->at_0[1] + 16.0)), &ignored, &ignored_2, &ignored_3);
		vcObjectAssignRef(ScrolledTextFillSprite_VA, ScrolledTextOverlayFillTexture);
		vcRectSet(frame + 0x10u, 0x43u, 0x62u, 0x4Du, 0x6Fu);
		UiElementSetBoundsFromObject(ignored, ScrolledTextFillSprite_VA, vcSprite_texture(ScrolledTextFillSprite_VA), frame + 0x10u, 0u, 0u);
		f0 = x87_round((double)(int32_t)local->at_0[1] + 16.0);
		vcSprite_width(ScrolledTextFillSprite_VA) = stack_28;
		vcSprite_height(ScrolledTextFillSprite_VA) = stack;
		QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->at_0[0] + 16.0)), float_to_bits((float)f0), &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x20u;
		return;
	}
	UiElementSetColor(ScrolledTextFillSprite_VA, ScrolledTextElement_fill_colour(element));
	vcObjectAssignRef(ScrolledTextFillSprite_VA, 0u);
	vcSprite_width(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)((uint32_t)vcRect_right(rect) - vcRect_left(rect));
	vcSprite_height(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)((uint32_t)vcRect_bottom(rect) - vcRect_top(rect));
	QuadDrawClipped(ScrolledTextFillSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(rect)), float_to_bits((float)(double)(int32_t)vcRect_top(rect)), &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x20u;
}

/* Initializes a screen element by calling ScreenElementInitialize and setting its default state fields,
   then flags the element in edi and calls SoundSlotPlayBuffer when 0x20F78C is set. */
void ScrolledTextElementStart(uint32_t handle, uint32_t element, uint32_t entry, uint32_t screen_start)
{
	uint32_t eax = 0, ebx = 0, flags = 0, flags_2 = 0, paused = 0, screen_element_start = 0, sound = 0;

	screen_element_start = screen_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	ebx = 1u;
	eax = 0u;
	ScrolledTextElement_text(element) = 0;
	ScrolledTextElement_size(element) = 18.0;
	ScrolledTextElement_text_colour(element) = 0xFFC4CAD0u;
	ScrolledTextElement_fill_colour(element) = 0xFF103458u;
	ScrolledTextElement_framed(element) = 1;
	ScrolledTextElement_border_a(element) = 1u;
	ScrolledTextElement_border_b(element) = 1u;
	ScrolledTextElement_border_c(element) = 1u;
	ScrolledTextElement_border_d(element) = 1u;
	ScrolledTextElement_background(element) = 0u;
	ScrolledTextElement_chosen(element) = 0u;
	if (ScreenElementStart_own(screen_element_start) == 1u || (uint32_t)ScrolledTextOpeningAnimated == eax)
	{
		ScrolledTextElement_opened(element) = (uint32_t)ScreenElement_rect(element)[3] - ScreenElement_rect(element)[1];
		flags = GameObjectEntry_flags(entry) | ebx;
		GameObjectEntry_next_state(entry) = ebx;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	paused = GameIsPaused();
	if (paused != 0u)
	{
		flags = GameObjectEntry_flags(entry) | ebx;
		GameObjectEntry_next_state(entry) = ebx;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
	flags_2 = GameObjectEntry_flags(entry);
	GameObjectEntry_next_state(entry) = paused;
	sound = MenuCursorSound;
	GameObjectEntry_flags(entry) = flags_2 | ebx;
	if (sound == 0u || (uint32_t)ScrolledTextOpenSoundPlayed != 0u)
		return;
	SoundSlotPlayBuffer(sound);
	ScrolledTextOpenSoundPlayed = ebx;
}

/* Draws the screen element's text by calling QuadDrawClipped when its +0x54 flag is set, then
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawChosen(uint32_t element)
{
	uint32_t background = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scrolled_text_element = 0;

	scrolled_text_element = element;
	background = ScrolledTextElement_background(scrolled_text_element);
	ScrolledTextOpenSoundPlayed = 0u;
	if (background != 0u)
		QuadDrawClipped(ScrolledTextShadeSprite_VA, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	RectDrawBorderFrame(scrolled_text_element + 4u, scrolled_text_element);
	TextDrawCenteredWithShadow(scrolled_text_element);
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
	uint8_t gap_8[4];
	uint32_t at_C;
} ScrolledTextElementDrawOpening_Locals;

/* Draws the screen element's text with clipping and scrolling by calling QuadDrawClipped, vcRectCopy,
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawOpening(uint32_t element, uint32_t entry)
{
	ScrolledTextElementDrawOpening_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, opened = 0, opened_2 = 0, rect = 0, scrolled_text_element = 0, top = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (ScrolledTextElementDrawOpening_Locals *)XBOX_PTR(frame);
	scrolled_text_element = element;
	if (ScrolledTextElement_background(scrolled_text_element) != 0u)
		QuadDrawClipped(ScrolledTextShadeSprite_VA, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	ScrolledTextElement_opened(scrolled_text_element) += 0x20u;
	rect = scrolled_text_element + 4u;
	vcRectCopy(frame, rect);
	opened_2 = ScrolledTextElement_opened(scrolled_text_element);
	top = ScreenElement_rect(scrolled_text_element)[1];
	local->at_C = opened_2 + local->at_4;
	opened = ScreenElement_rect(scrolled_text_element)[3] - top;
	if ((int32_t)opened < (int32_t)opened_2)
	{
		ScrolledTextElement_opened(scrolled_text_element) = opened;
		GameObjectEntry_flags(entry) |= 1u;
		GameObjectEntry_next_state(entry) = 1;
		vcRectCopy(frame, rect);
	}
	RectDrawBorderFrame(frame, scrolled_text_element);
	TextDrawCenteredWithShadow(scrolled_text_element);
	g_esp = g_esp + 0x10u;
}

/* The ScrolledTextElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ScrolledTextElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, scrolled_text_element = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 1u)
		{
			if (state_2 != 0u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				scrolled_text_element = object;
				ScrolledTextElement_opened(scrolled_text_element) = 0xA;
				ScrolledTextElement_chosen(scrolled_text_element) = state_2;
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
			ScrolledTextElement_chosen(object) = state_2;
			return state_2;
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

typedef volatile struct
{
	uint8_t gap_0[16];
	uint32_t rect;
	uint32_t at_14[3];
} ScrolledTextElement_Startup_Locals;

/* The ScrolledTextElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ScrolledTextElement_Startup(void)
{
	ScrolledTextElement_Startup_Locals *local = NULL;
	uint32_t frame = 0, height = 0, ignored = 0, result = 0, scrolled_text_fill_texture = 0, scrolled_text_overlay_fill_texture = 0, texture = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (ScrolledTextElement_Startup_Locals *)XBOX_PTR(frame);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextTopLeftSprite_VA) = texture;
	vcRectSet(frame, 0u, 0x52u, 0x10u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopLeftSprite_VA, vcSprite_texture(ScrolledTextTopLeftSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextTopRightSprite_VA) = texture;
	vcRectSet(frame, 0x20u, 0x52u, 0x30u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopRightSprite_VA, vcSprite_texture(ScrolledTextTopRightSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextBottomLeftSprite_VA) = texture;
	vcRectSet(frame, 0u, 0x6Fu, 0x10u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomLeftSprite_VA, vcSprite_texture(ScrolledTextBottomLeftSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextBottomRightSprite_VA) = texture;
	vcRectSet(frame, 0x20u, 0x6Fu, 0x30u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomRightSprite_VA, vcSprite_texture(ScrolledTextBottomRightSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextSideEdgeSprite_VA) = texture;
	vcRectSet(frame, 0u, 0x62u, 0x10u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextSideEdgeSprite_VA, vcSprite_texture(ScrolledTextSideEdgeSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextTopEdgeSprite_VA) = texture;
	vcRectSet(frame, 0x10u, 0x52u, 0x20u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextTopEdgeSprite_VA, vcSprite_texture(ScrolledTextTopEdgeSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextBottomEdgeSprite_VA) = texture;
	vcRectSet(frame, 0x10u, 0x6Fu, 0x20u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextBottomEdgeSprite_VA, vcSprite_texture(ScrolledTextBottomEdgeSprite_VA), frame, 0u, 0u);
	scrolled_text_fill_texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextC_VA);
	ScrolledTextFillTexture = scrolled_text_fill_texture;
	vcRectSet(frame, 0x10u, 0x62u, 0x20u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextShadeSprite_VA, ScrolledTextFillTexture, frame, 0u, 0u);
	UiElementSetColor(ScrolledTextShadeSprite_VA, 0x96000000u);
	vcScreenGetRect(frame + 0x10u);
	height = local->at_14[2] - local->at_14[0];
	vcSprite_width(ScrolledTextShadeSprite_VA) = (float)(double)(int32_t)(local->at_14[1] - local->rect);
	vcSprite_height(ScrolledTextShadeSprite_VA) = (float)(double)(int32_t)height;
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA) = texture;
	vcRectSet(frame, 0x33u, 0x52u, 0x43u, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopLeftSprite_VA, vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA) = texture;
	vcRectSet(frame, 0x4Du, 0x52u, 0x5Du, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopRightSprite_VA, vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA) = texture;
	vcRectSet(frame, 0x33u, 0x6Fu, 0x43u, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomLeftSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextA_VA);
	vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA) = texture;
	vcRectSet(frame, 0x4Du, 0x6Fu, 0x5Du, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomRightSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA) = texture;
	vcRectSet(frame, 0x33u, 0x62u, 0x43u, 0x6Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlaySideEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA) = texture;
	vcRectSet(frame, 0x43u, 0x52u, 0x4Du, 0x62u);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayTopEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextB_VA);
	vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA) = texture;
	vcRectSet(frame, 0x43u, 0x6Fu, 0x4Du, 0x7Fu);
	UiElementSetBoundsFromObject(ignored, ScrolledTextOverlayBottomEdgeSprite_VA, vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA), frame, 0u, 0u);
	scrolled_text_overlay_fill_texture = vcObjectGet(1u, ScrolledTextGUIMainMenuTgaTextC_VA);
	ScrolledTextOverlayFillTexture = scrolled_text_overlay_fill_texture;
	result = UiElementInit(ScrolledTextFillSprite_VA, 0u, 0x41200000u, 0x41200000u);
	g_esp = g_esp + 0x20u;
	return result;
}

/* The ScrolledTextElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ScrolledTextElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_3 = 0, references = 0;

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
	vcObjectReleaseField(ScrolledTextShadeSprite_VA, &references, &ignored_3);
	return references;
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_text(scrolled_text_element) = text_number;
		return scrolled_text_element;
	}
	scrolled_text_element = GameObjectLastObject;
	ScrolledTextElement_text(scrolled_text_element) = text_number;
	return scrolled_text_element;
}

/* Sets the size a ScrolledTextElement draws its text at (+0x2C, 18 at first). */
void ScrolledTextElementSetSize(uint32_t element_handle, uint32_t size)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_size_BITS(scrolled_text_element) = size;
		return;
	}
	ScrolledTextElement_size_BITS(GameObjectLastObject) = size;
}

/* Sets the two words at +0x34 and +0x38 of the screen element a handle names (a ScreenElement's own
   record starts at +0x28, so these are the 4th and 5th words of each type's own part). What they are
   depends on the type: ScrolledTextElement fill_colour and framed (TimedTextScreenStart gives a box
   0xFF232396 and 1), ButtonPromptElement text and text_after (the prompts of the menu screens). 19
   callers; hands back the element's address. */
uint32_t ScreenElementSetOwnPair(uint32_t element_handle, uint32_t first, uint32_t second)
{
	uint32_t element_handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(element_handle_2, &object, &ignored, &ignored_2);
		MEM32(object + 0x34u) = first;
		MEM32(object + 0x38u) = second;
		return object;
	}
	object = GameObjectLastObject;
	MEM32(object + 0x34u) = first;
	MEM32(object + 0x38u) = second;
	return object;
}

/* Resolves element_handle with GameObjectFromHandle (or GameObjectLastObject) and stores arg1, arg2,
   arg3 and arg4 into the object's four consecutive fields at 0x40-0x4C, returning the object; the four
   values are probably a screen element's rectangle. */
void ScrolledTextElementSetBorders(uint32_t element_handle, uint32_t border_c, uint32_t border_a, uint32_t border_d, uint32_t border_b)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
	else
		scrolled_text_element = GameObjectLastObject;
	ScrolledTextElement_border_b(scrolled_text_element) = border_b;
	ScrolledTextElement_border_a(scrolled_text_element) = border_a;
	ScrolledTextElement_border_d(scrolled_text_element) = border_d;
	ScrolledTextElement_border_c(scrolled_text_element) = border_c;
}

/* Gets the GameObject from object_handle and sets its rect bottom (offset 0x10) to the int value of
   height plus its top (offset 8), setting the rect height. */
void ScreenElementSetHeight(uint32_t object_handle, uint32_t height)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		ScreenElement_rect(scrolled_text_element)[3] = x87_ftol(x87_float(height)) + ScreenElement_rect(scrolled_text_element)[1];
		return;
	}
	scrolled_text_element_2 = GameObjectLastObject;
	ScreenElement_rect(scrolled_text_element_2)[3] = x87_ftol(x87_float(height)) + ScreenElement_rect(scrolled_text_element_2)[1];
}

/* Gets the GameObject from object_handle and sets its rect right (offset 0xC) to the int value of width
   plus its left (offset 4), setting the rect width. */
void ScreenElementSetWidth(uint32_t object_handle, uint32_t width)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		ScreenElement_rect(scrolled_text_element)[2] = x87_ftol(x87_float(width)) + ScreenElement_rect(scrolled_text_element)[0];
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		return ScrolledTextElement_chosen(scrolled_text_element);
	}
	return ScrolledTextElement_chosen(GameObjectLastObject);
}

/* Gets the GameObject from object_handle and moves its rect at offset 4 by the delta between the float
   point at point and its top-left corner, so that the top-left becomes the point. */
void ScreenElementSetPosition(uint32_t object_handle, uint32_t point)
{
	uint32_t bottom = 0, dx = 0, dy = 0, ignored = 0, ignored_2 = 0, left = 0, right = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0, top = 0;

	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		scrolled_text_element_2 = scrolled_text_element;
	}
	else
		scrolled_text_element_2 = GameObjectLastObject;
	left = ScreenElement_rect(scrolled_text_element_2)[0];
	top = ScreenElement_rect(scrolled_text_element_2)[1];
	dx = x87_ftol((double)Vector3_x(point)) - left;
	dy = x87_ftol((double)Vector3_z(point)) - top;
	right = ScreenElement_rect(scrolled_text_element_2)[2] + dx;
	bottom = ScreenElement_rect(scrolled_text_element_2)[3] + dy;
	ScreenElement_rect(scrolled_text_element_2)[0] = left + dx;
	ScreenElement_rect(scrolled_text_element_2)[1] = top + dy;
	ScreenElement_rect(scrolled_text_element_2)[2] = right;
	ScreenElement_rect(scrolled_text_element_2)[3] = bottom;
}

/* Sets the background word (+0x54) of the ScrolledTextElement of a handle: 1 makes it draw the
   whole-screen sprite behind its box. ConfirmDialogScreenInit and ObjectivesScreenBuildElements set it
   to 1 on their box; MenuListScreenSetBackground and ControllerScreenSetBackdropShown are given 1 by the
   pause menu to the list's backdrop and the controller screen's text. */
void ScrolledTextElementSetBackground(uint32_t element_handle, uint32_t background)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
		ScrolledTextElement_background(scrolled_text_element) = background;
		return;
	}
	ScrolledTextElement_background(GameObjectLastObject) = background;
}

/* Sets the game object's count field at +0x3C to the span of its range (object+0x10 - object+8 + 1),
   resolving the handle with GameObjectFromHandle and handling GameObjectLastHandle through
   GameObjectLastObject. */
void ScrolledTextElementSetOpen(uint32_t element_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(scrolled_text_element_handle, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t ignored = 0, ignored_3 = 0, rect_bottom = 0, viewport_bottom = 0;

	UiElementSetColor(LetterboxSprite_VA, (uint32_t)LetterboxElement_alpha(element_object) << 24);
	viewport_bottom = vcRect_bottom(vcViewportRect_VA);
	vcSprite_width(LetterboxSprite_VA) = (float)(double)(int32_t)((uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA));
	rect_bottom = ScreenElement_rect(element_object)[3];
	vcSprite_height(LetterboxSprite_VA) = (float)x87_round((double)(int32_t)(viewport_bottom - rect_bottom) + 6e+01);
	QuadDrawClipped(LetterboxSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[3] - 6e+01)), &rect_bottom, &ignored, &ignored_3);
	QuadDrawClipped(LetterboxSprite_VA, float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA)), float_to_bits((float)(double)(int32_t)vcRect_top(vcViewportRect_VA)), &rect_bottom, &ignored, &ignored_3);
	return rect_bottom;
}

/* The LetterboxElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LetterboxElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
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
	MEM32(object_2 + 0x28u) = 0xFFu;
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
void LetterboxDraw(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ignored = 0;

	eax = LetterboxElementHandle;
	if (eax != 0u)
		GameObjectSendMessage(0x2EE2u, 0u, eax, 0u, 0u, 0u, &eax, p_ecx, &ignored);
	*p_eax = eax;
}

/* Destroys the camera's letterbox, if there is one. */
void LetterboxDestroy(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, letterbox_element_handle = 0;

	letterbox_element_handle = LetterboxElementHandle;
	if (letterbox_element_handle != 0u)
	{
		GameObjectDestroy(letterbox_element_handle, &ignored, &ignored_2, &ignored_3);
		LetterboxElementHandle = 0u;
	}
}

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t at_18;
} LetterboxCreate_Locals;

/* Makes the camera's letterbox over vcScreenRect, unless there is one (LetterboxElementHandle). */
void LetterboxCreate(void)
{
	LetterboxCreate_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_3 = 0, letterbox_element_handle = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (LetterboxCreate_Locals *)XBOX_PTR(frame);
	if (LetterboxElementHandle == 0u)
	{
		x86_rep_stos32(frame, 0u, 7u);
		vcRectCopy(frame, vcScreenRect_VA);
		local->at_18 = 0u;
		GameObjectCreate(0xCu, 0x15u, frame, 0x1Cu, &letterbox_element_handle, &ignored_3, &ignored);
		LetterboxElementHandle = letterbox_element_handle;
	}
	g_esp = g_esp + 0x1Cu;
}

/* Initializes an element with ScreenElementInitialize and sets its fields: +0x28 from the source's
   +0x18, +0x30 to the table 0x21CE60, +0x40 to 0x10, +0x44 to 0xFFC4CAD0, +0x48 to half of the float at
   0x21CE6C minus 7.0, and +0x4C to -1. */
void ButtonPromptElementStart(uint32_t handle, uint32_t element, uint32_t element_start, uint32_t entry)
{
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ScreenElementInitialize(handle, element_start, 0u);
	ButtonPromptElement_own(element) = ScreenElementStart_own(element_start);
	ButtonPromptElement_caption(element) = -1;
	ButtonPromptElement_button(element) = 0;
	ButtonPromptElement_sprite(element) = ButtonPromptSprites_VA;
	ButtonPromptElement_text(element) = 0;
	ButtonPromptElement_layout(element) = 0;
	ButtonPromptElement_text_size(element) = 0x10;
	ButtonPromptElement_text_colour(element) = 0xFFC4CAD0u;
	ButtonPromptElement_text_y(element) = (float)x87_round(x87_round((double)vcSprite_height(ButtonPromptSprites(0)) * 0.5) - 7.0);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Draws the screen element: sets the text size with vcTextSetSize, measures with vcTextWidth, draws the
   background quad with QuadDrawClipped and the label text with vcTextDraw, and draws the value text in
   an offset rect using vcRectSet, vcRectOffset and vcTextDrawInRect. */
void ButtonPromptElementDraw(uint32_t element)
{
	uint32_t ecx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, layout = 0, size_bits = 0, sprite = 0, string_table = 0, string_table_2 = 0, text = 0, text_3 = 0, text_4 = 0, text_after = 0;
	uint32_t stack_18 = 0, stack_20 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, number = 0;
	float stack = 0, stack_1C = 0, stack_24 = 0;
	double f0 = 0, ignored64 = 0, text_width = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	number = ButtonPromptElement_text(element);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, number, &text, &ignored, &ignored_2);
	text_3 = text;
	text_4 = 0u;
	string_table = StringTableGet();
	string_table_2 = string_table;
	stack_30 = 0u;
	stack_34 = 0u;
	stack_18 = 0u;
	stack_20 = 0u;
	stack_2C = 0u;
	stack_28 = 0u;
	if (ButtonPromptElement_sprite(element) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	text_after = ButtonPromptElement_text_after(element);
	if ((int32_t)text_after >= 0)
	{
		number = text_after;
		string_table = StringTableGet();
		vcStringManagerGetText(string_table, number, &text, &ignored, &ignored_2);
		text_4 = text;
	}
	f0 = (double)(int32_t)ButtonPromptElement_text_size(element);
	layout = ButtonPromptElement_layout(element);
	stack_1C = (float)f0;
	stack = (float)x87_round(f0 * 0.5);
	if (layout != 0u)
	{
		if (layout != 2u)
		{
			if (text_3 != 0u)
			{
				ignored64 = vcTextSetSize(float_to_bits(stack_1C));
				text_width = vcTextWidth(text_3);
				stack_18 = float_to_bits((float)text_width);
				stack_30 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] + (double)ButtonPromptElement_text_y(element)));
				if (text_4 != 0u)
				{
					text_width = vcTextWidth(text_4);
					stack_20 = float_to_bits((float)x87_round(text_width + (double)(int32_t)ButtonPromptElement_text_size(element)));
					text_width = vcTextWidth(text_3);
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round(x87_round(text_width + (double)(int32_t)ButtonPromptElement_text_size(element)) + x87_float(stack_30)));
				}
			}
			stack_20 = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[0] + (double)(int32_t)ButtonPromptElement_text_size(element)) + x87_float(stack_20)) + x87_float(stack_18)));
			stack_24 = (float)(double)(int32_t)ScreenElement_rect(element)[1];
			if (text_3 != 0u)
			{
				ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(element)));
				vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, text_3);
				vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(element), text_3);
			}
		}
		else
		{
			stack_20 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]);
			stack_24 = (float)(double)(int32_t)ScreenElement_rect(element)[1];
			if (text_3 != 0u)
			{
				ecx = float_to_bits(stack_1C);
				ignored64 = vcTextSetSize(ecx);
				text_width = vcTextWidth(text_3);
				stack_18 = float_to_bits((float)text_width);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] + (double)ButtonPromptElement_text_y(element)));
				if (text_4 != 0u)
				{
					text_width = vcTextWidth(text_4);
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] - x87_round(text_width + stack)));
				}
				stack_30 = float_to_bits((float)x87_round(x87_round(x87_float(stack_2C) - x87_float(stack_18)) - (double)(int32_t)ButtonPromptElement_text_size(element)));
				if (text_3 != 0u)
				{
					ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(element)));
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, text_3);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(element), text_3);
				}
			}
		}
	}
	else
	{
		stack_20 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]);
		stack_24 = (float)(double)(int32_t)ScreenElement_rect(element)[1];
		if (text_3 != 0u)
		{
			size_bits = float_to_bits(stack_1C);
			ignored64 = vcTextSetSize(size_bits);
			stack_30 = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[0] + FLOAT_AT(ButtonPromptElement_sprite(element) + 8u)) + stack));
			stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] + (double)ButtonPromptElement_text_y(element)));
			if (text_4 == 0u)
			{
				if (text_3 != 0u)
				{
					ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(element)));
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, text_3);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(element), text_3);
				}
			}
			else
			{
				text_width = vcTextWidth(text_3);
				stack_28 = stack_34;
				stack_2C = float_to_bits((float)x87_round(x87_round(text_width + (double)(int32_t)ButtonPromptElement_text_size(element)) + x87_float(stack_30)));
				if (text_3 != 0u)
				{
					ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(element)));
					vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_30) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_34) + 1.0)), 0xFF000000u, text_3);
					vcTextDraw(stack_30, stack_34, ButtonPromptElement_text_colour(element), text_3);
				}
			}
		}
	}
	if (text_4 != 0u)
	{
		ignored64 = vcTextSetSize(float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(element)));
		vcTextDraw(float_to_bits((float)x87_round(x87_float(stack_2C) + 1.0)), float_to_bits((float)x87_round(x87_float(stack_28) + 1.0)), 0xFF000000u, text_4);
		vcTextDraw(stack_2C, stack_28, ButtonPromptElement_text_colour(element), text_4);
	}
	QuadDrawClipped(ButtonPromptElement_sprite(element), stack_20, float_to_bits(stack_24), &ignored_3, &ignored, &ignored_2);
	if (ButtonPromptElement_caption(element) >= 0)
	{
		sprite = ButtonPromptElement_sprite(element);
		vcRectSet(frame, x87_ftol(x87_float(stack_20)), x87_ftol(stack_24), x87_ftol(x87_round(x87_float(stack_20) + FLOAT_AT(sprite + 8u))), x87_ftol(x87_round(stack_24 + FLOAT_AT(sprite + 0xCu))));
		vcRectOffset(frame, 1u, 1u);
		vcStringManagerGetText(string_table_2, ButtonPromptElement_caption(element), &text, &ignored, &ignored_2);
		vcTextDrawInRect(frame, 0xFF000000u, text, 3u, 0u);
		vcRectOffset(frame, 0xFFFFFFFFu, 0xFFFFFFFFu);
		vcStringManagerGetText(string_table_2, ButtonPromptElement_caption(element), &text, &ignored, &ignored_2);
		vcTextDrawInRect(frame, 0xFFC4CAD0u, text, 3u, 0u);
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
	uint32_t frame = 0, ignored = 0, object_handle = 0, object_handle_2 = 0, result = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	object_handle = vcObjectGet(1u, GUIXboxButtonsTgaText_VA);
	object_handle_2 = object_handle;
	vcRectSet(frame, 0x4Au, 0x20u, 0x63u, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites_VA, object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x66u, 0x20u, 0x7Fu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(1), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x49u, 1u, 0x61u, 0x1Eu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(2), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x12u, 0x20u, 0x2Bu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(3), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x2Eu, 0x20u, 0x47u, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(4), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x67u, 1u, 0x7Fu, 0x1Eu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(5), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0u, 0u, 0x14u, 0x1Au);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(8), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x16u, 0u, 0x2Au, 0x1Au);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(9), object_handle_2, frame, 0u, 0u);
	vcRectSet(frame, 0x30u, 2u, 0x44u, 0xEu);
	UiElementSetBoundsFromObject(ignored, ButtonPromptSprites(10), object_handle_2, frame, 0u, 0u);
	vcObjectCopyConstruct(ButtonPromptSprites(6), ButtonPromptSprites(3));
	vcObjectCopyConstruct(ButtonPromptSprites(7), ButtonPromptSprites(4));
	result = vcObjectCopyConstruct(ButtonPromptSprites(11), ButtonPromptSprites(1));
	g_eax = result;
	result = vcObjectRelease(object_handle_2);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The ButtonPromptElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ButtonPromptElement_Shutdown(void)
{
	uint32_t result = 0, vc_sprite = 0;

	vc_sprite = ButtonPromptSprites_VA;
	do
	{
		result = MEM32(vc_sprite);
		g_eax = result;
		result = vcObjectRelease(result);
		MEM32(vc_sprite) = 0u;
		vc_sprite += 0x3Cu;
	} while ((int32_t)vc_sprite < 0x21D130);
	return result;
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
	uint32_t button_prompt_element = 0, button_prompt_element_handle = 0, button_prompt_sprite_index = 0, ignored = 0, ignored_2 = 0, sprite = 0;

	button_prompt_element_handle = element_handle;
	if (button_prompt_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(button_prompt_element_handle, &button_prompt_element, &ignored, &ignored_2);
	else
		button_prompt_element = GameObjectLastObject;
	button_prompt_sprite_index = button;
	if ((int32_t)button_prompt_sprite_index < 0 || (int32_t)button_prompt_sprite_index >= 0xC)
		return button_prompt_element;
	ButtonPromptElement_button(button_prompt_element) = button_prompt_sprite_index;
	sprite = ButtonPromptSprites(button_prompt_sprite_index);
	button_prompt_sprite_index -= 4u;
	ButtonPromptElement_sprite(button_prompt_element) = sprite;
	if (button_prompt_sprite_index <= 5u)
	{
		switch (button_prompt_sprite_index)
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
	uint32_t button_prompt_element = 0, button_prompt_element_handle = 0, ignored = 0, ignored_2 = 0;

	button_prompt_element_handle = element_handle;
	if (button_prompt_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(button_prompt_element_handle, &button_prompt_element, &ignored, &ignored_2);
		ButtonPromptElement_layout(button_prompt_element) = layout;
		return;
	}
	ButtonPromptElement_layout(GameObjectLastObject) = layout;
}

/* Initializes a screen element with ScreenElementInitialize, sets its fields, and sets a flag on the
   element to 1 or 0 from GameIsPaused. */
void TextLabelElementStart(uint32_t handle, uint32_t element, uint32_t entry, uint32_t screen_start)
{
	uint16_t next_state = 0;
	uint32_t flags = 0, flags_2 = 0, paused = 0, screen_element_start = 0;

	screen_element_start = screen_start;
	next_state = 0u;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	TextLabelElement_text(element) = 0;
	TextLabelElement_size(element) = 12.0;
	TextLabelElement_shown(element) = 0;
	TextLabelElement_alpha(element) = 0xFF;
	TextLabelElement_icon(element) = 0u;
	TextLabelElement_icon_overlay(element) = 0u;
	TextLabelElement_enabled(element) = 1;
	TextLabelElement_kind(element) = ScreenElementStart_own(screen_element_start);
	paused = GameIsPaused();
	if (paused != 0u)
	{
		flags_2 = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 1;
		GameObjectEntry_flags(entry) = flags_2;
		TextLabelElement_alpha(element) = 0xFF;
		return;
	}
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = next_state;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	uint32_t at_C[3];
	uint8_t gap_18[4];
	union { uint32_t u; float f; } at_1C[2];
	uint32_t at_24[2];
	union { uint32_t u; float f; } at_2C;
	uint32_t rect;
	uint8_t gap_34[4];
	uint32_t at_38;
} TextLabelElementDraw_Locals;

/* Draws a screen element's string: gets its text with vcStringManagerGetText/StringTableGet, sets the
   size with vcTextSetSize, draws its background quads with QuadDrawClipped, and lays the string out by
   its alignment (centering with vcTextGetSize/vcTextWidth, drawing with vcTextDraw/vcTextDrawInRect,
   clipping with vcRectCopy/vcRectOffset) using the element's rect, alpha and colors. */
void TextLabelElementDraw(uint32_t element, uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry)
{
	TextLabelElementDraw_Locals *local = NULL;
	bool L_0C6E5A = false;
	uint8_t blank_length = 0, character = 0;
	uint32_t alignment = 0, alpha = 0, alpha_bits = 0, blank_ptr = 0, centre_x = 0, cursor_ptr = 0, draw_flags = 0, ecx = 0, enabled = 0, faded_colour = 0, fill_count = 0, flags = 0, frame = 0, game_object_entry = 0, icon_overlay = 0, icon_x = 0, icon_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, label_text = 0, rect_left = 0, rect_right = 0, rect_top = 0, shown = 0, shown_2 = 0, string_table = 0, text = 0, text_colour = 0, text_label_element = 0, text_ptr = 0, text_start = 0, text_y = 0, vc_sprite = 0, x = 0;
	uint32_t entry_2 = 0;
	float size = 0;
	double f0 = 0, ignored64 = 0, text_size = 0, text_width = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (TextLabelElementDraw_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	text_label_element = element;
	local->at_24[0] = ScreenElement_rect(text_label_element)[0] + 0x14u;
	if (TextLabelElement_text(text_label_element) >= 0)
	{
		size = TextLabelElement_size(text_label_element);
		local->at_C[2] = ebx;
		local->at_C[1] = ebp;
		local->at_C[0] = edi;
		local->at_0[2].f = size;
		ignored64 = vcTextSetSize(local->at_0[2].u);
		local->at_0[2].u = TextLabelElement_text(text_label_element);
		string_table = StringTableGet();
		local->at_0[1].u = string_table;
		vcStringManagerGetText(local->at_0[1].u, local->at_0[2].u, &text, &ignored_2, &ignored_3);
		label_text = text;
		local->at_24[1] = label_text;
		if (label_text == 0u)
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
					local->at_1C[1].u = (uint32_t)ScreenElement_rect(text_label_element)[3] - ScreenElement_rect(text_label_element)[1];
					vcSprite_height(TextLabelElementGUIMainMenuAlphaSprite_VA) = (float)(double)(int32_t)local->at_1C[1].u;
					local->at_1C[1].u = (uint32_t)ScreenElement_rect(text_label_element)[2] - ScreenElement_rect(text_label_element)[0];
					vcSprite_width(TextLabelElementGUIMainMenuAlphaSprite_VA) = (float)(double)(int32_t)local->at_1C[1].u;
					local->at_0[2].f = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[1];
					local->at_0[1].f = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[0];
					local->at_0[0].u = TextLabelElementGUIMainMenuAlphaSprite_VA;
					QuadDrawClipped(local->at_0[0].u, local->at_0[1].u, local->at_0[2].u, &ignored, &ignored_2, &ignored_3);
				}
			}
			else
			{
				local->at_1C[1].u = (uint32_t)ScreenElement_rect(text_label_element)[3] - ScreenElement_rect(text_label_element)[1];
				vcSprite_height(TextLabelElementGUIMainMenuBackSprite_VA) = (float)(double)(int32_t)local->at_1C[1].u;
				local->at_1C[1].u = (uint32_t)ScreenElement_rect(text_label_element)[2] - ScreenElement_rect(text_label_element)[0];
				vcSprite_width(TextLabelElementGUIMainMenuBackSprite_VA) = (float)(double)(int32_t)local->at_1C[1].u;
				local->at_0[2].f = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[1];
				local->at_0[1].f = (float)(double)(int32_t)ScreenElement_rect(text_label_element)[0];
				local->at_0[0].u = TextLabelElementGUIMainMenuBackSprite_VA;
				QuadDrawClipped(local->at_0[0].u, local->at_0[1].u, local->at_0[2].u, &ignored, &ignored_2, &ignored_3);
			}
		}
		rect_top = ScreenElement_rect(text_label_element)[1];
		local->at_1C[1].u = ((int32_t)(ScreenElement_rect(text_label_element)[3] - rect_top) >> 1) + rect_top;
		local->at_1C[1].f = (float)(double)(int32_t)local->at_1C[1].u;
		text_size = vcTextGetSize();
		enabled = TextLabelElement_enabled(text_label_element);
		local->at_1C[1].f = (float)x87_round(x87_float(local->at_1C[1].u) - x87_round(text_size * 0.5));
		if (enabled != 0u)
		{
			text_colour = (uint32_t)TextLabelElement_alpha(text_label_element) << 24;
			if ((MEM8(ScreenElement_flags_VA(text_label_element)) & 1u) != 0u)
				text_colour |= 0xC4CAD0u;
			else
				text_colour |= 0x969696u;
		}
		else
			text_colour = 0xFF2E5C80u;
		vc_sprite = TextLabelElement_icon(text_label_element);
		if (vc_sprite != 0u)
		{
			rect_top = ScreenElement_rect(text_label_element)[1];
			local->at_1C[0].u = ((int32_t)(ScreenElement_rect(text_label_element)[3] - rect_top) >> 1) + rect_top;
			local->at_1C[0].f = (float)x87_round((double)(int32_t)local->at_1C[0].u - x87_round((double)vcSprite_height(vc_sprite) * 0.5));
			f0 = (double)(int32_t)local->at_24[0];
			icon_y = local->at_1C[0].u;
			local->at_0[2].u = icon_y;
			local->at_2C.f = (float)f0;
			icon_x = local->at_2C.u;
			local->at_0[1].u = icon_x;
			local->at_0[0].u = vc_sprite;
			QuadDrawClipped(local->at_0[0].u, local->at_0[1].u, local->at_0[2].u, &ignored, &ignored_2, &ignored_3);
			icon_overlay = TextLabelElement_icon_overlay(text_label_element);
			if (icon_overlay != 0u)
			{
				local->at_0[2].u = icon_y;
				local->at_0[1].u = icon_x;
				local->at_0[0].u = icon_overlay;
				QuadDrawClipped(local->at_0[0].u, local->at_0[1].u, local->at_0[2].u, &ignored, &ignored_2, &ignored_3);
			}
			label_text = local->at_24[1];
			vc_sprite = local->at_24[0] + x87_ftol(x87_round((double)vcSprite_width(TextLabelElement_icon(text_label_element)) + 5.0));
			local->at_24[0] = vc_sprite;
		}
		alignment = TextLabelElement_alignment(text_label_element);
		if (alignment == 1u)
		{
			local->at_1C[0].f = (float)(double)(int32_t)local->at_24[0];
			L_0C6E5A = true;
		}
		if (!L_0C6E5A)
		{
			if (alignment == 2u)
			{
				rect_left = ScreenElement_rect(text_label_element)[0];
				centre_x = ((int32_t)(ScreenElement_rect(text_label_element)[2] - rect_left) >> 1) + rect_left;
				local->at_2C.u = centre_x;
				f0 = (double)(int32_t)local->at_2C.u;
				local->at_0[2].u = label_text;
				local->at_1C[0].f = (float)f0;
				text_width = vcTextWidth(local->at_0[2].u);
				local->at_1C[0].f = (float)x87_round(x87_float(local->at_1C[0].u) - x87_round(text_width * 0.5));
				L_0C6E5A = true;
			}
		}
		if (!L_0C6E5A && !L_0C6E5A && (alignment == 8u || alignment == 0x10u))
		{
			local->at_0[2].u = text_label_element + 4u;
			local->at_0[1].u = frame + 0x30u;
			draw_flags = 2u;
			vcRectCopy(local->at_0[1].u, local->at_0[2].u);
			rect_right = local->at_38;
			alignment = TextLabelElement_alignment(text_label_element);
			local->rect = local->at_24[0];
			local->at_38 = rect_right - 0x14u;
			if (alignment == 0x10u)
				draw_flags = 3u;
			local->at_0[2].u = 2u;
			local->at_0[1].u = 2u;
			local->at_0[0].u = frame + 0x30u;
			vcRectOffset(local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
			vcTextDrawInRect(frame + 0x30u, 0xFF191919u, label_text, draw_flags, 0u);
			vcRectOffset(frame + 0x30u, 0xFFFFFFFEu, 0xFFFFFFFEu);
			vcTextDrawInRect(frame + 0x30u, text_colour, label_text, draw_flags, 0u);
		}
		else
		{
			if (!L_0C6E5A)
			{
				if (!L_0C6E5A)
				{
					f0 = (double)(int32_t)ScreenElement_rect(text_label_element)[2];
					local->at_0[2].u = label_text;
					local->at_2C.f = (float)f0;
					text_width = vcTextWidth(local->at_0[2].u);
					local->at_1C[0].f = (float)x87_round(x87_round(x87_float(local->at_2C.u) - text_width) - 2e+01);
					f0 = (double)(int32_t)local->at_24[0];
					if (f0 > x87_float(local->at_1C[0].u))
						local->at_1C[0].f = (float)f0;
				}
			}
			text_ptr = label_text;
			text_start = text_ptr + 1u;
			do
			{
				character = MEM8(text_ptr);
				text_ptr++;
			} while (character != 0u);
			if (TextLabelElement_shown(text_label_element) < (int32_t)(text_ptr - text_start))
			{
				local->at_0[2].u = 0x40u;
				local->at_0[1].u = label_text;
				local->at_0[0].u = frame + 0x40u;
				x86_call(crt_strncpy, 0x000C6EC7u, 3, local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				f0 = x87_round(x87_float(local->at_1C[1].u) + 1.0);
				shown = TextLabelElement_shown(text_label_element);
				local->at_0[2].u = frame + 0x40u;
				local->at_0[1].u = 0x40191919u;
				local->at_0[0].f = (float)f0;
				MEM8(frame + 0x40u + shown) = 0u;
				vcTextDraw(float_to_bits((float)x87_round(x87_float(local->at_1C[0].u) + 1.0)), local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				text_y = local->at_1C[1].u;
				faded_colour = text_colour | 0x40000000u;
				x = local->at_1C[0].u;
				local->at_24[0] = faded_colour;
				vcTextDraw(x, text_y, faded_colour, frame + 0x40u);
				shown = TextLabelElement_shown(text_label_element) + 1u;
				TextLabelElement_shown(text_label_element) = shown;
				shown_2 = shown;
				text_ptr = local->at_24[1];
				local->at_2C.u = text_ptr + 1u;
				do
				{
					character = MEM8(text_ptr);
					text_ptr++;
				} while (character != 0u);
				if ((int32_t)(text_ptr - local->at_2C.u) <= (int32_t)shown_2)
				{
					game_object_entry = entry_2;
					flags = GameObjectEntry_flags(game_object_entry) | 1u;
					GameObjectEntry_next_state(game_object_entry) = 1;
					GameObjectEntry_flags(game_object_entry) = flags;
				}
				shown_2 = TextLabelElement_shown(text_label_element);
				if ((int32_t)shown_2 > 0)
				{
					fill_count = shown_2;
					blank_length = (uint8_t)fill_count;
					fill_count = fill_count >> 2;
					blank_ptr = frame + 0x40u;
					x86_rep_stos32(blank_ptr, 0x20202020u, fill_count);
					x86_rep_stos8(blank_ptr + fill_count * 4u, 0x20u, blank_length & 3u);
					faded_colour = local->at_24[0];
				}
				f0 = x87_round(x87_float(local->at_1C[0].u) - 12.0);
				cursor_ptr = frame + 0x40u + shown_2;
				MEM8(cursor_ptr - 1u) = MEM8(shown_2 + local->at_24[1] - 1u);
				MEM8(cursor_ptr) = 0u;
				local->at_0[2].u = frame + 0x40u;
				local->at_0[1].u = faded_colour;
				local->at_0[0].u = text_y;
				vcTextDraw(float_to_bits((float)f0), local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				f0 = x87_round(x87_float(local->at_1C[0].u) - 8.0);
				local->at_0[2].u = frame + 0x40u;
				local->at_0[1].u = text_colour | 0x64000000u;
				local->at_0[0].u = text_y;
				vcTextDraw(float_to_bits((float)f0), local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				f0 = x87_round(x87_float(local->at_1C[0].u) - 5.0);
				local->at_0[2].u = frame + 0x40u;
				local->at_0[1].u = text_colour | 0x80000000u;
				local->at_0[0].u = text_y;
				vcTextDraw(float_to_bits((float)f0), local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				vcTextDraw(local->at_1C[0].u, text_y, text_colour | 0xC8000000u, frame + 0x40u);
			}
			else
			{
				f0 = x87_round(x87_float(local->at_1C[1].u) + 1.0);
				alpha_bits = (uint32_t)TextLabelElement_alpha(text_label_element) << 24;
				local->at_0[2].u = label_text;
				local->at_0[1].u = alpha_bits | 0x191919u;
				local->at_0[0].f = (float)f0;
				vcTextDraw(float_to_bits((float)x87_round(x87_float(local->at_1C[0].u) + 1.0)), local->at_0[0].u, local->at_0[1].u, local->at_0[2].u);
				vcTextDraw(local->at_1C[0].u, local->at_1C[1].u, text_colour, label_text);
			}
		}
		local->at_0[2].u = 0xBF800000u;
		ignored64 = vcTextSetSize(local->at_0[2].u);
	}
	g_esp = g_esp + 0x80u;
}

/* The TextLabelElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TextLabelElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint8_t character = 0;
	uint32_t ebx_2 = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_3 = 0, state_2 = 0, string_table = 0, text_label_element = 0, text_label_element_2 = 0, text_ptr = 0, text_start = 0;
	uint32_t text = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		ebx_2 = 0u;
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
				return 0u;
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				text_label_element_2 = object;
				text = TextLabelElement_text(text_label_element_2);
				string_table = StringTableGet();
				vcStringManagerGetText(string_table, text, &text_ptr, &ignored, &ignored_3);
				text_start = text_ptr + 1u;
				do
				{
					character = MEM8(text_ptr);
					text_ptr++;
				} while (character != ebx_2);
				TextLabelElement_shown(text_label_element_2) = text_ptr - text_start;
				GameObjectEntry_timer(game_object_entry) = -1;
				return 1u;
			}
		}
		else
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				text_label_element = object;
				TextLabelElement_shown(text_label_element) = ebx_2;
				TextLabelElement_alpha(text_label_element) = 0x40;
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
		flags = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = ebx_2;
		GameObjectEntry_flags(game_object_entry) = flags;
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
		TextLabelElementDraw(object, ebx, ebp, game_object_entry, game_object_entry);
		return 1u;
	}
	if (id != 0xFFFAu)
		return 0u;
	ScreenElementFreeCamera(state_2, handle);
	text_label_element = object;
	TextLabelElement_icon(text_label_element) = 0u;
	TextLabelElement_icon_overlay(text_label_element) = 0u;
	return 1u;
}

/* The TextLabelElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TextLabelElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA) = texture;
	vcRectSet(frame, 1u, 0x24u, 0xFEu, 0x4Bu);
	UiElementSetBoundsFromObject(ignored, TextLabelElementGUIMainMenuBackSprite_VA, vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA) = texture;
	was_set = vcRectSet(frame, 0x3Fu, 0x61u, 0x51u, 0x70u);
	was_set = UiElementSetBoundsFromObject(was_set, TextLabelElementGUIMainMenuAlphaSprite_VA, vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The TextLabelElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TextLabelElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(TextLabelElementGUIMainMenuBackSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(TextLabelElementGUIMainMenuAlphaSprite_VA, &references, &ignored_2);
	return references;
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
void TextLabelElementSetText(uint32_t element_handle, uint32_t text_number, uint32_t alignment, uint32_t *p_label_element, uint32_t *p_ecx)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
	else
		text_label_element = GameObjectLastObject;
	*p_ecx = text_number;
	TextLabelElement_text(text_label_element) = *p_ecx;
	TextLabelElement_alignment(text_label_element) = alignment;
	TextLabelElement_shown(text_label_element) = 0;
	*p_label_element = text_label_element;
}

/* Resolves the handle element_handle and returns the string id stored at +0x28. */
uint32_t TextLabelElementGetText(uint32_t element_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		return TextLabelElement_text(text_label_element);
	}
	return TextLabelElement_text(GameObjectLastObject);
}

/* Resolves the handle element_handle, returns the previous value of the float at +0x2C and writes size
   there. */
double TextLabelElementSetSize(uint32_t element_handle, uint32_t size)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;
	double size_2 = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		size_2 = (double)TextLabelElement_size(text_label_element);
		TextLabelElement_size_BITS(text_label_element) = size;
		return size_2;
	}
	text_label_element = GameObjectLastObject;
	size_2 = (double)TextLabelElement_size(text_label_element);
	TextLabelElement_size_BITS(text_label_element) = size;
	return size_2;
}

/* Resolves the handle arg0, and when arg1 is zero and the string id at +0x28 is non-negative, looks the
   text up with StringTableGet/vcStringManagerGetText and stores its length at +0x30 and 0xFF at +0x34. */
uint32_t ScreenElementRefreshTextLength(uint32_t element_handle, uint32_t clear_length)
{
	uint8_t character = 0;
	uint32_t clear_length_2 = 0, eax = 0, ignored = 0, ignored_2 = 0, string_table = 0, text_label_element = 0, text_label_element_2 = 0, text_label_element_handle = 0, text_start = 0;
	uint32_t number = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		text_label_element_2 = text_label_element;
	}
	else
		text_label_element_2 = GameObjectLastObject;
	clear_length_2 = clear_length;
	if (clear_length_2 != 0u)
	{
		TextLabelElement_shown(text_label_element_2) = 0;
		return clear_length_2;
	}
	eax = TextLabelElement_text(text_label_element_2);
	if ((int32_t)eax < 0)
		return eax;
	number = eax;
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, number, &eax, &ignored, &ignored_2);
	text_start = eax + 1u;
	do
	{
		character = MEM8(eax);
		eax++;
	} while (character != 0u);
	eax -= text_start;
	TextLabelElement_shown(text_label_element_2) = eax;
	TextLabelElement_alpha(text_label_element_2) = 0xFF;
	return eax;
}

/* Sets the sprite a TextLabelElement draws before its text (+0x40). */
void TextLabelElementSetIcon(uint32_t element_handle, uint32_t icon)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon(text_label_element) = icon;
		return;
	}
	TextLabelElement_icon(GameObjectLastObject) = icon;
}

/* Sets the sprite a TextLabelElement draws over its icon (+0x44). */
void TextLabelElementSetIconOverlay(uint32_t element_handle, uint32_t icon_overlay)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon_overlay(text_label_element) = icon_overlay;
		return;
	}
	TextLabelElement_icon_overlay(GameObjectLastObject) = icon_overlay;
}

/* Sets how a TextLabelElement is drawn while chosen (+0x38: 0 or 2 draw a quad behind it). */
void TextLabelElementSetKind(uint32_t element_handle, uint32_t kind)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_kind(text_label_element) = kind;
		return;
	}
	TextLabelElement_kind(GameObjectLastObject) = kind;
}

/* Sets whether a TextLabelElement is enabled (+0x48); a disabled one is drawn in a dull teal. */
void TextLabelElementSetEnabled(uint32_t element_handle, uint32_t enabled)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_enabled(text_label_element) = enabled;
		return;
	}
	TextLabelElement_enabled(GameObjectLastObject) = enabled;
}

/* Reads the game object's text index, fetches the text through StringTableGet and
   vcStringManagerGetText, and returns the width vcTextWidthN measures for it with count. */
double TextLabelElementGetTextWidth(uint32_t object_handle, uint32_t count)
{
	uint32_t ignored = 0, ignored_2 = 0, string_table = 0, text = 0, text_label_element = 0, text_label_element_handle = 0;
	uint32_t count_2 = 0, text_3 = 0;
	double f0 = 0;

	text_label_element_handle = object_handle;
	if (text_label_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored, &ignored_2);
	else
		text_label_element = GameObjectLastObject;
	count_2 = count;
	text_3 = TextLabelElement_text(text_label_element);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, text_3, &text, &ignored, &ignored_2);
	f0 = vcTextWidthN(text, count_2);
	return f0;
}

/* Interns text in the string table via StringTableGet, vcObjectCacheFindStringEntryIndex and
   ObjectAddString, then stores the resulting index and arg2 in the game object's text fields and clears
   its third text field. */
uint32_t TextLabelElementSetString(uint32_t object_handle, uint32_t text, uint32_t alignment)
{
	uint32_t added_index = 0, entry_index = 0, ignored = 0, ignored_2 = 0, name = 0, string_table = 0, string_table_2 = 0, text_2 = 0, text_3 = 0, text_label_element = 0, text_label_element_handle = 0;
	uint32_t alignment_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	alignment_2 = alignment;
	string_table = StringTableGet();
	text_2 = text;
	string_table_2 = string_table;
	entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, text_2);
	text_3 = entry_index;
	if (text_3 == 0xFFFFFFFFu)
	{
		name = vcGenerateUniqueRandomName(string_table_2);
		ObjectAddString(string_table_2, name, text_2, &added_index, &ignored);
		text_3 = added_index;
	}
	text_label_element_handle = object_handle_2;
	if (text_label_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(text_label_element_handle, &text_label_element, &ignored_2, &ignored);
	else
		text_label_element = GameObjectLastObject;
	TextLabelElement_text(text_label_element) = text_3;
	TextLabelElement_alignment(text_label_element) = alignment_2;
	TextLabelElement_shown(text_label_element) = 0;
	return text_label_element;
}

/* Draws a TimerElement's text, if it shows, at its size, centred on x 320 at y 40, black one pixel down
   and right and then in its colour. */
void TimerElementDraw(uint32_t timer_element, uint32_t ecx)
{
	uint32_t colour = 0, element_ptr = 0;
	float size_2 = 0, stack = 0;
	double ignored64 = 0, text_size = 0, text_width = 0;

	element_ptr = timer_element;
	if (TimerElement_visible(element_ptr) != 0u)
	{
		text_size = vcTextGetSize();
		size_2 = (float)text_size;
		ignored64 = vcTextSetSize(TimerElement_size_BITS(element_ptr));
		colour = TimerElement_colour(element_ptr);
		element_ptr += 0x2Cu;
		text_width = vcTextWidth(element_ptr);
		stack = (float)(double)(int32_t)(0x140u - x87_ftol(x87_round(text_width * 0.5)));
		vcTextDraw(float_to_bits((float)x87_round(stack + 1.0)), 0x42240000u, 0xFF000000u, element_ptr);
		vcTextDraw(float_to_bits(stack), 0x42200000u, colour, element_ptr);
		ignored64 = vcTextSetSize(float_to_bits(size_2));
	}
}

/* The TimerElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TimerElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0, timer_element = 0;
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
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	ecx = ScreenElementStart_own(screen_element_start);
	timer_element = object_2;
	MEM8(TimerElement_text_VA(timer_element)) = 0u;
	TimerElement_colour(timer_element) = 0u;
	TimerElement_size(timer_element) = 0.0f;
	TimerElement_visible(timer_element) = 0u;
	TimerElement_player_handle(timer_element) = ecx;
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
uint32_t TimerElementSetText(uint32_t element_handle, uint32_t text_buffer, uint32_t colour, uint32_t size, uint32_t visible)
{
	uint8_t byte_copied = 0, character = 0;
	uint32_t dest_offset = 0, eax = 0, ignored = 0, ignored_2 = 0, source_ptr = 0, text_buffer_2 = 0, text_start = 0, timer_element_handle = 0;

	text_buffer_2 = text_buffer;
	eax = text_buffer_2;
	text_start = eax + 1u;
	do
	{
		character = MEM8(eax);
		eax++;
	} while (character != 0u);
	eax = eax - text_start + 1u;
	if (eax >= 0x50u)
		return eax;
	timer_element_handle = element_handle;
	if (timer_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(timer_element_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	source_ptr = text_buffer_2;
	dest_offset = eax + 0x2Cu - text_buffer_2;
	do
	{
		byte_copied = MEM8(source_ptr);
		MEM8(dest_offset + source_ptr) = byte_copied;
		source_ptr++;
	} while (byte_copied != 0u);
	TimerElement_visible(eax) = visible;
	TimerElement_colour(eax) = colour;
	TimerElement_size_BITS(eax) = size;
	return eax;
}

/* Sets whether a TimerElement draws its text. */
uint32_t TimerElementSetVisible(uint32_t element_handle, uint32_t visible)
{
	uint32_t ignored = 0, ignored_2 = 0, timer_element = 0, timer_element_handle = 0;

	timer_element_handle = element_handle;
	if (timer_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(timer_element_handle, &timer_element, &ignored, &ignored_2);
		TimerElement_visible(timer_element) = visible;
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
	uint32_t corner_slide_x = 0, corner_slide_y = 0, corner_x = 0, corner_x_2 = 0, eax = 0, ecx_2 = 0, edi = 0, flash_count = 0, message_portrait_element = 0, stream_ready = 0, texture = 0, time_2 = 0, top_slide = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	message_portrait_element = object;
	edi = 0u;
	if (CinemaPlaying != 0u)
		MessagePortraitElement_in_cinema(message_portrait_element) = 1u;
	eax = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
	time_2 = time;
	if (eax != edi)
	{
		if (MessagePortraitElement_shown_until(message_portrait_element) != edi)
		{
			if (MessagePortraitElement_stream_ready(message_portrait_element) == edi)
			{
				SpeechIsLoadedThunk(&stream_ready, &ecx);
				MessagePortraitElement_stream_ready(message_portrait_element) = stream_ready;
				eax = time_2 + 0x63u;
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
		if (MessagePortraitElement_start_time(message_portrait_element) < time_2)
			MessagePortraitElement_opening(message_portrait_element) = 1u;
	}
	else
	{
		texture = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
		if (texture != edi)
			L_0D1D0E = true;
		else
		{
			eax = MessagePortraitElement_picture_width(message_portrait_element);
			if ((int32_t)eax <= (int32_t)edi)
				L_0D1D0E = texture != edi;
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
				top_slide = MessagePortraitElement_top_slide(message_portrait_element) - 0x14u;
				t2 = top_slide - edi;
				overflow = x86_overflow_sub32(top_slide, edi, 0u);
				zero = t2 == 0u;
				negative = t2 >> 31;
				MessagePortraitElement_top_slide(message_portrait_element) = top_slide;
				corner_x_2 = MessagePortraitElement_corner_slide_x(message_portrait_element);
				MessagePortraitElement_top_slide(message_portrait_element) = top_slide & (((negative ^ overflow) | zero) - 1u);
				corner_x_2 -= 0x14u;
				corner_x = corner_x_2;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = corner_x_2;
				t3 = corner_x - edi;
				overflow = x86_overflow_sub32(corner_x, edi, 0u);
				zero = t3 == 0u;
				negative = t3 >> 31;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = corner_x & (((negative ^ overflow) | zero) - 1u);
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
				top_slide = MessagePortraitElement_top_slide(message_portrait_element) + 0x14u;
				MessagePortraitElement_top_slide(message_portrait_element) = top_slide;
				if ((int32_t)top_slide >= 0x55)
					top_slide = 0x55u;
				MessagePortraitElement_top_slide(message_portrait_element) = top_slide;
				corner_slide_x = MessagePortraitElement_corner_slide_x(message_portrait_element) + ecx_2;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = corner_slide_x;
				if ((int32_t)corner_slide_x >= 0x34)
					corner_slide_x = 0x34u;
				corner_slide_y = MessagePortraitElement_corner_slide_y(message_portrait_element) + ecx_2;
				MessagePortraitElement_corner_slide_x(message_portrait_element) = corner_slide_x;
				eax = corner_slide_y;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = corner_slide_y;
				if ((int32_t)eax >= 0x55)
					eax = 0x55u;
				MessagePortraitElement_corner_slide_y(message_portrait_element) = eax;
			}
		}
		if (MessagePortraitElement_start_time(message_portrait_element) <= time_2)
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
	if (eax <= time_2 || eax == edi)
	{
		MessagePortraitElement_flash_time(message_portrait_element) = time_2 + 0xA5u;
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
void MessagePortraitDraw(uint32_t element)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, in_cinema = 0, picture = 0;
	float y = 0, stack_1C = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	picture = element + 0x2Cu;
	if (UiElement_object(MessagePortraitElement_picture_VA(element)) != 0u && MessagePortraitElement_opening(element) != 0u)
	{
		vcRectSet(frame, 0u, 0u, MessagePortraitElement_picture_width(element) + 0xFu, 0x80u);
		UiElementSetBoundsFromObject(ignored, picture, MEM32(picture), frame, 0u, 0u);
		in_cinema = MessagePortraitElement_in_cinema(element);
		UiElement_width(MessagePortraitElement_picture_VA(element)) = (float)(double)(int32_t)(MessagePortraitElement_picture_width(element) - 0xDu);
		UiElement_height(MessagePortraitElement_picture_VA(element)) = 131.0;
		if (in_cinema == 0u)
		{
			stack_1C = (float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] - 8e+01);
			f0 = x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 21.0);
		}
		else
		{
			stack_1C = (float)x87_round((double)(int32_t)(vcRect_bottom(vcScreenRect_VA) - 0x3Cu) - 131.0);
			f0 = (double)(int32_t)vcRect_left(vcScreenRect_VA);
		}
		QuadDrawClipped(picture, float_to_bits((float)f0), float_to_bits(stack_1C), &ignored, &ignored_2, &ignored_3);
	}
	if (CinemaPlaying != 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	y = (float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[1];
	stack_1C = (float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[0];
	if (MessagePortraitElement_in_cinema(element) == 0u)
	{
		QuadDrawClipped(MessagePortraitPiece1Sprite_VA, float_to_bits(stack_1C), float_to_bits(y), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(MessagePortraitPiece2Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(element)[8] + (double)(int32_t)MessagePortraitElement_corner_slide_x(element))), float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(element)[9] - (double)(int32_t)MessagePortraitElement_corner_slide_y(element))), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(MessagePortraitPiece3Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(element)[4] + (double)(int32_t)MessagePortraitElement_top_slide(element))), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[5]), &ignored, &ignored_2, &ignored_3);
		if (MessagePortraitElement_flash_on(element) != 0u)
			QuadDrawClipped(MessagePortraitPiece4Sprite_VA, float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(element)[12] + (double)(int32_t)MessagePortraitElement_top_slide(element))), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[13]), &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x10u;
		return;
	}
	QuadDrawClipped(MessagePortraitPiece1Sprite_VA, float_to_bits(stack_1C), float_to_bits(y), &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(MessagePortraitPiece2Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[8]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[9]), &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(MessagePortraitPiece3Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[4]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[5]), &ignored, &ignored_2, &ignored_3);
	if (MessagePortraitElement_flash_on(element) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	QuadDrawClipped(MessagePortraitPiece4Sprite_VA, float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[12]), float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(element)[13]), &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x10u;
}

/* The MessagePortraitElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MessagePortraitElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece1Sprite_VA) = texture;
	vcRectSet(frame, 0x75u, 0xC7u, 0x95u, 0xF2u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece1Sprite_VA, vcSprite_texture(MessagePortraitPiece1Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece3Sprite_VA) = texture;
	vcRectSet(frame, 0xACu, 0xC7u, 0xBFu, 0xF3u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece3Sprite_VA, vcSprite_texture(MessagePortraitPiece3Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece2Sprite_VA) = texture;
	vcRectSet(frame, 0xBu, 0xB3u, 0x17u, 0xB9u);
	UiElementSetBoundsFromObject(ignored, MessagePortraitPiece2Sprite_VA, vcSprite_texture(MessagePortraitPiece2Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MessagePortraitPiece4Sprite_VA) = texture;
	was_set = vcRectSet(frame, 0x7Fu, 0x7Bu, 0x84u, 0x80u);
	was_set = UiElementSetBoundsFromObject(was_set, MessagePortraitPiece4Sprite_VA, vcSprite_texture(MessagePortraitPiece4Sprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The MessagePortraitElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MessagePortraitElement_Shutdown(void)
{
	uint32_t result = 0;

	vcObjectRelease(vcSprite_texture(MessagePortraitPiece1Sprite_VA));
	vcObjectRelease(vcSprite_texture(MessagePortraitPiece3Sprite_VA));
	vcObjectRelease(vcSprite_texture(MessagePortraitPiece2Sprite_VA));
	result = vcSprite_texture(MessagePortraitPiece4Sprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	return result;
}

/* Gets the HUD piece object from its handle with GameObjectFromHandle, sets its rect either from a
   default or from the given texture via UiElementSetBoundsFromObject, and sets its display timers from
   vcGameTime. */
void MessagePortraitShow(uint32_t element_handle, uint32_t picture, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_game_time)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_portrait_element = 0, message_portrait_element_2 = 0, message_portrait_element_handle = 0, picture_2 = 0, until_time = 0;
	uint32_t delay_ms_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	delay_ms_2 = delay_ms;
	message_portrait_element_handle = element_handle;
	if (message_portrait_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(message_portrait_element_handle, &message_portrait_element, &ignored, &ignored_2);
		message_portrait_element_2 = message_portrait_element;
	}
	else
		message_portrait_element_2 = GameObjectLastObject;
	picture_2 = picture;
	if (picture_2 == 0u)
	{
		UiElementInit(message_portrait_element_2 + 0x2Cu, 0u, 0x42C80000u, 0x43030000u);
		*p_game_time = vcGameTime;
		until_time = *p_game_time + delay_ms_2;
		MessagePortraitElement_shown_until(message_portrait_element_2) = until_time;
		MessagePortraitElement_start_time(message_portrait_element_2) = until_time;
		MessagePortraitElement_stream_ready(message_portrait_element_2) = 0u;
		MessagePortraitElement_in_cinema(message_portrait_element_2) = 0u;
		*p_eax = CinemaPlaying;
		if (*p_eax != 0u)
			MessagePortraitElement_in_cinema(message_portrait_element_2) = 1u;
		g_esp = g_esp + 0x10u;
		return;
	}
	vcRectSet(frame, 0u, 0u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored_3, message_portrait_element_2 + 0x2Cu, picture_2, frame, 0u, 0u);
	UiElement_width(MessagePortraitElement_picture_VA(message_portrait_element_2)) = 1e+02;
	UiElement_height(MessagePortraitElement_picture_VA(message_portrait_element_2)) = 131.0;
	*p_game_time = vcGameTime;
	until_time = *p_game_time + delay_ms_2;
	MessagePortraitElement_shown_until(message_portrait_element_2) = until_time;
	MessagePortraitElement_start_time(message_portrait_element_2) = until_time;
	MessagePortraitElement_stream_ready(message_portrait_element_2) = 0u;
	MessagePortraitElement_in_cinema(message_portrait_element_2) = 0u;
	*p_eax = CinemaPlaying;
	if (*p_eax != 0u)
		MessagePortraitElement_in_cinema(message_portrait_element_2) = 1u;
	g_esp = g_esp + 0x10u;
}

/* Sets the four HUD piece rects (at offsets 0x8C, 0x9C, 0xAC, 0xBC) with vcRectSet and vcRectOffset
   using the piece's position fields and the FLOAT_AT globals. */
uint32_t MessagePortraitPlacePieces(uint32_t element_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, piece_rect = 0, screen_element = 0, screen_element_2 = 0, screen_element_handle = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(screen_element_handle, &screen_element, &ignored, &ignored_2);
		screen_element_2 = screen_element;
	}
	else
		screen_element_2 = GameObjectLastObject;
	piece_rect = screen_element_2 + 0x8Cu;
	vcRectSet(piece_rect, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece1Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece1Sprite_VA)));
	vcRectOffset(piece_rect, ScreenElement_rect(screen_element_2)[0], ScreenElement_rect(screen_element_2)[3] - 0x87u);
	piece_rect = screen_element_2 + 0x9Cu;
	vcRectSet(piece_rect, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA)));
	vcRectOffset(piece_rect, ScreenElement_rect(screen_element_2)[0] + 0x14u, ScreenElement_rect(screen_element_2)[3] - 0x87u);
	piece_rect = screen_element_2 + 0xACu;
	vcRectSet(piece_rect, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA)));
	vcRectOffset(piece_rect, ScreenElement_rect(screen_element_2)[0] + 0xDu, ScreenElement_rect(screen_element_2)[3] - 0x87u);
	piece_rect = screen_element_2 + 0xBCu;
	vcRectSet(piece_rect, 0u, 0u, x87_ftol((double)vcSprite_width(MessagePortraitPiece4Sprite_VA)), x87_ftol((double)vcSprite_height(MessagePortraitPiece4Sprite_VA)));
	return vcRectOffset(piece_rect, ScreenElement_rect(screen_element_2)[0] + 0x1Fu, ScreenElement_rect(screen_element_2)[3] - 0x83u);
}

/* Initializes a HUD piece object: clears its timers, sets its vtable, calls ScreenElementInitialize and
   UiElementInit on its rect, and lays it out with MessagePortraitPlacePieces. */
void MessagePortraitInit(uint32_t element_start, uint32_t element, uint32_t entry, uint32_t portrait_handle)
{
	uint32_t portrait_handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	portrait_handle_2 = portrait_handle;
	ScreenElementInitialize(portrait_handle_2, element_start, 0u);
	MessagePortraitElement_player_handle(element) = ScreenElementStart_own(element_start);
	MessagePortraitElement_shown_until(element) = 0u;
	MessagePortraitElement_start_time(element) = 0u;
	MessagePortraitElement_in_cinema(element) = 0u;
	UiElementInit(element + 0x2Cu, 0u, 0x42C80000u, 0x43030000u);
	MEM32(entry_2 + 8u) = MessagePortraitUpdate_VA;
	MessagePortraitElement_flash_on(element) = 0u;
	MessagePortraitElement_picture_width(element) = 0;
	MessagePortraitElement_top_slide(element) = 0;
	MessagePortraitElement_corner_slide_x(element) = 0;
	MessagePortraitElement_corner_slide_y(element) = 0;
	MessagePortraitElement_opening(element) = 0u;
	MessagePortraitElement_flash_count(element) = 0;
	MessagePortraitElement_flash_time(element) = 0u;
	MessagePortraitElement_stream_ready(element) = 0u;
	MessagePortraitPlacePieces(portrait_handle_2);
}

/* The MessagePortraitElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MessagePortraitElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t game_message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, message_portrait_element = 0, picture_object = 0, sender = 0;

	game_object_entry = entry;
	game_object_message = game_message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		picture_object = 0u;
		return picture_object;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		picture_object = 1u;
		return picture_object;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			picture_object = 1u;
			return picture_object;
		}
		if (id == 0x2EE2u)
		{
			MessagePortraitDraw(object);
			picture_object = 1u;
			return picture_object;
		}
		if (id != 0xFFFAu)
		{
			picture_object = 0u;
			return picture_object;
		}
		message_portrait_element = object;
		picture_object = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
		if (picture_object != 0u)
		{
			vcObjectRelease(picture_object);
			UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) = 0u;
		}
		ScreenElementFreeCamera(sender, handle);
		picture_object = 1u;
		return picture_object;
	}
	message_portrait_element = object;
	MessagePortraitInit(data, message_portrait_element, game_object_entry, handle);
	picture_object = 1u;
	return picture_object;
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
	uint32_t eax = 0, first_line = 0, message_box_element = 0, text_width = 0, text_width_2 = 0, time_2 = 0;
	uint32_t saved_ecx = 0, stack_1FFFFC = 0;

	message_box_element = object;
	if (CinemaPlaying != 0u)
		MessageBoxElement_in_cinema(message_box_element) = 1u;
	if (MessageBoxElement_page_end_time(message_box_element) < vcGameTime)
	{
		ecx = MessageBoxElement_line_count(message_box_element);
		first_line = MessageBoxElement_first_line(message_box_element) + 2u;
		saved_ecx = ecx;
		if ((int32_t)first_line < (int32_t)ecx)
		{
			ecx -= first_line;
			MessageBoxElement_first_line(message_box_element) = first_line;
			stack_1FFFFC = 2u;
			if ((int32_t)ecx <= 2)
				stack_1FFFFC = ecx;
			MessageBoxElement_page_end_time(message_box_element) = x87_ftol(x87_round(x87_round((double)(int32_t)stack_1FFFFC / (double)(int32_t)saved_ecx) * (double)(int32_t)MessageBoxElement_duration(message_box_element))) + vcGameTime;
		}
	}
	if ((uint32_t)MessageBoxElement_text(message_box_element) == 0u)
	{
		eax = MessageBoxElement_text_width(message_box_element);
		if ((int32_t)eax > 0)
		{
			overflow = 0u;
			eax -= 0x1Eu;
			zero = eax == 0u;
			negative = eax >> 31;
			MessageBoxElement_text_width(message_box_element) = eax;
			eax &= ((negative ^ overflow) | zero) - 1u;
			MessageBoxElement_text_width(message_box_element) = eax;
		}
		return eax;
	}
	eax = MessageBoxElement_stream_ready(message_box_element);
	time_2 = time;
	if (eax == 0u)
	{
		SpeechIsLoadedThunk(&eax, &ecx);
		MessageBoxElement_stream_ready(message_box_element) = eax;
		MessageBoxElement_grow_time(message_box_element) = time_2 + 0x63u;
	}
	if (time_2 < MessageBoxElement_grow_time(message_box_element))
		return eax;
	text_width_2 = MessageBoxElement_text_width(message_box_element) + 0x1Eu;
	text_width = text_width_2;
	MessageBoxElement_text_width(message_box_element) = text_width_2;
	if ((int32_t)text_width >= 0x14A)
		text_width = 0x14Au;
	MessageBoxElement_text_width(message_box_element) = text_width;
	eax = SpeechIsPlayingThunk();
	if (eax != 0u)
		return eax;
	MessageBoxElement_text(message_box_element) = eax;
	MessageBoxElement_stream_ready(message_box_element) = eax;
	return eax;
}

/* The MessageBoxElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MessageBoxElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxLeftSprite_VA) = texture;
	vcRectSet(frame, 1u, 4u, 0x17u, 0x7Au);
	UiElementSetBoundsFromObject(ignored, MessageBoxLeftSprite_VA, vcSprite_texture(MessageBoxLeftSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxMiddleSprite_VA) = texture;
	vcRectSet(frame, 0x17u, 4u, 0x19u, 0x7Au);
	UiElementSetBoundsFromObject(ignored, MessageBoxMiddleSprite_VA, vcSprite_texture(MessageBoxMiddleSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDMessageBoxTgaText_VA);
	vcSprite_texture(MessageBoxRightSprite_VA) = texture;
	was_set = vcRectSet(frame, 0x28u, 4u, 0x3Fu, 0x7Au);
	was_set = UiElementSetBoundsFromObject(was_set, MessageBoxRightSprite_VA, vcSprite_texture(MessageBoxRightSprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The MessageBoxElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MessageBoxElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(MessageBoxLeftSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MessageBoxRightSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MessageBoxMiddleSprite_VA, &references, &ignored_2);
	return references;
}

/* Whether the message box has a text (+0x2C not 0). */
void MessageBoxElementIsShowing(uint32_t element_handle, uint32_t *p_showing, uint32_t *p_ecx)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0, message_box_element = 0, message_box_element_handle = 0;

	message_box_element_handle = element_handle;
	if (message_box_element_handle == GameObjectLastHandle)
	{
		zero = (uint32_t)MessageBoxElement_text(GameObjectLastObject) == 0u;
		*p_ecx = zero == 0u;
		*p_showing = *p_ecx;
		return;
	}
	GameObjectFromHandle(message_box_element_handle, &message_box_element, &ignored, &ignored_2);
	zero = (uint32_t)MessageBoxElement_text(message_box_element) == 0u;
	*p_ecx = zero == 0u;
	*p_showing = *p_ecx;
}

typedef volatile struct
{
	uint8_t at_0;
} TextDrawWrappedAligned_Locals;

/* Draws text wrapped to a width and aligned using vcTextGetSize, vcTextWidth and vcTextDrawAligned. */
void TextDrawWrappedAligned(uint32_t rect, uint32_t colour, uint32_t text, uint32_t first_line, uint32_t last_line, uint32_t align, uint32_t indent)
{
	TextDrawWrappedAligned_Locals *local = NULL;
	uint8_t character = 0;
	uint32_t align_flags = 0, clear_ptr = 0, ecx = 0, frame = 0, i = 0, last_space = 0, left = 0, line_dest = 0, line_total = 0, read_ptr = 0, text_2 = 0, text_ptr = 0, top = 0, vc_rect = 0, write_ptr = 0;
	uint32_t stack_80C = 0, stack_814 = 0, stack_818 = 0, align_flags_2 = 0, stack_82C = 0, color = 0, y_bits = 0, x_bits = 0, last_line_2 = 0, first_line_2 = 0, colour_2 = 0, rect_2 = 0;
	float stack = 0;
	double f0 = 0, text_size = 0, text_width = 0;

	g_esp = g_esp - 0x804u;
	frame = g_esp;
	local = (TextDrawWrappedAligned_Locals *)XBOX_PTR(frame);
	rect_2 = rect;
	colour_2 = colour;
	first_line_2 = first_line;
	last_line_2 = last_line;
	local->at_0 = 0u;
	clear_ptr = frame + 1u;
	x86_rep_stos32(clear_ptr, 0u, 0xFFu);
	clear_ptr += 0x3FCu;
	MEM16(clear_ptr) = 0u;
	MEM8(clear_ptr + 2u) = 0u;
	last_space = 0u;
	stack_80C = 1u;
	stack_814 = indent;
	text_size = vcTextGetSize();
	text_2 = text;
	stack = (float)text_size;
	if (text_2 == 0u)
	{
		g_esp = g_esp + 0x804u;
		return;
	}
	ecx = frame;
	stack_818 = ecx;
	text_ptr = text_2;
	write_ptr = frame;
	if (MEM8(text_2) != 0u)
	{
		do
		{
			character = MEM8(text_ptr);
			if (character == 0x20u)
				last_space = write_ptr;
			if (character != 0xDu)
			{
				MEM8(write_ptr) = character;
				write_ptr++;
				MEM8(write_ptr) = 0u;
			}
			text_width = vcTextWidth(stack_818);
			ecx = MEM32(rect_2 + 8u) - vcRect_left(rect_2);
			if (x87_round((double)(int32_t)ecx - x87_float(stack_814)) < text_width || MEM8(text_ptr) == 0xAu)
			{
				character = MEM8(text_ptr);
				if (last_space == 0u)
				{
					if (character != 0xAu)
					{
						MEM8(write_ptr) = 0xAu;
						write_ptr++;
					}
					stack_818 = write_ptr;
				}
				else if (character == 0xAu)
					stack_818 = write_ptr;
				else
				{
					MEM8(last_space) = 0xAu;
					stack_818 = last_space;
				}
				stack_80C = stack_80C + 1u;
				stack_814 = 0u;
				last_space = 0u;
			}
			character = MEM8(text_ptr + 1u);
			text_ptr++;
		} while (character != 0u);
	}
	align_flags = align;
	vc_rect = rect_2;
	MEM8(write_ptr) = 0u;
	if ((align_flags & 1u) == 0u)
		f0 = (double)(int32_t)vcRect_left(rect_2);
	else
	{
		left = vcRect_left(vc_rect);
		f0 = (double)(int32_t)(((int32_t)(vcRect_right(vc_rect) - left) >> 1) + left);
	}
	stack_814 = float_to_bits((float)f0);
	if ((align_flags & 2u) == 0u)
		f0 = (double)(int32_t)vcRect_top(vc_rect);
	else
	{
		top = vcRect_top(vc_rect);
		f0 = x87_round((double)(int32_t)(((int32_t)(vcRect_bottom(vc_rect) - top) >> 1) + top) - x87_round(x87_round(x87_round((double)(int32_t)(last_line - first_line + 1u) * stack) * 0.5) - x87_round(stack * 0.5)));
	}
	line_total = stack_80C;
	stack_818 = float_to_bits((float)f0);
	i = 0u;
	read_ptr = frame;
	if ((int32_t)line_total <= 0)
	{
		g_esp = g_esp + 0x804u;
		return;
	}
	do
	{
		character = MEM8(read_ptr);
		line_dest = frame + 0x400u;
		if (character != 0xAu)
		{
			do
			{
				if (character == 0u)
					break;
				MEM8(line_dest) = character;
				character = MEM8(read_ptr + 1u);
				read_ptr++;
				line_dest++;
			} while (character != 0xAu);
		}
		MEM8(line_dest) = 0u;
		if ((int32_t)first_line_2 <= (int32_t)i && (int32_t)i <= (int32_t)last_line_2)
		{
			align_flags_2 = align_flags;
			stack_82C = frame + 0x400u;
			color = colour_2;
			y_bits = stack_818;
			if (i != 0u)
				x_bits = stack_814;
			else
				x_bits = float_to_bits((float)x87_round(x87_float(stack_814) + x87_float(indent)));
			vcTextDrawAligned(x_bits, y_bits, color, stack_82C, align_flags_2);
			align_flags = align;
			stack_818 = float_to_bits((float)x87_round(x87_float(stack_818) + stack));
		}
		i++;
		read_ptr++;
	} while ((int32_t)i < (int32_t)line_total);
	g_esp = g_esp + 0x804u;
}

typedef volatile struct
{
	uint8_t at_0;
} TextWrapToWidth_Locals;

/* Wraps a string to the caller's rectangle width, measuring with vcTextWidth after vcTextSetSize and
   inserting 0x0A line breaks, returning the number of lines produced. */
uint32_t TextWrapToWidth(uint32_t rect, uint32_t text, uint32_t indent)
{
	TextWrapToWidth_Locals *local = NULL;
	uint8_t eax = 0;
	uint32_t clear_ptr = 0, ecx = 0, frame = 0, last_space = 0, read_ptr = 0, write_ptr = 0;
	uint32_t text_3 = 0, stack = 0, stack_414 = 0, rect_2 = 0;
	double ignored64 = 0, text_width = 0;

	g_esp = g_esp - 0x404u;
	frame = g_esp;
	local = (TextWrapToWidth_Locals *)XBOX_PTR(frame);
	rect_2 = rect;
	local->at_0 = 0u;
	clear_ptr = frame + 1u;
	x86_rep_stos32(clear_ptr, 0u, 0xFFu);
	clear_ptr += 0x3FCu;
	MEM16(clear_ptr) = 0u;
	MEM8(clear_ptr + 2u) = 0u;
	read_ptr = text;
	last_space = 0u;
	stack_414 = 1u;
	stack = indent;
	if (read_ptr == 0u)
	{
		g_esp = g_esp + 0x404u;
		return 0u;
	}
	ignored64 = vcTextSetSize(0x41800000u);
	ecx = frame;
	text_3 = ecx;
	write_ptr = frame;
	if (MEM8(read_ptr) == 0u)
	{
		g_esp = g_esp + 0x404u;
		return stack_414;
	}
	do
	{
		eax = MEM8(read_ptr);
		if (eax == 0x20u)
			last_space = write_ptr;
		if (eax != 0xDu)
		{
			MEM8(write_ptr) = eax;
			write_ptr++;
			MEM8(write_ptr) = 0u;
		}
		text_width = vcTextWidth(text_3);
		ecx = MEM32(rect_2 + 8u) - vcRect_left(rect_2);
		if (x87_round((double)(int32_t)ecx - x87_float(stack)) < text_width || MEM8(read_ptr) == 0xAu)
		{
			eax = MEM8(read_ptr);
			if (last_space == 0u)
			{
				if (eax != 0xAu)
				{
					MEM8(write_ptr) = 0xAu;
					write_ptr++;
				}
				text_3 = write_ptr;
			}
			else if (eax == 0xAu)
				text_3 = write_ptr;
			else
			{
				MEM8(last_space) = 0xAu;
				text_3 = last_space;
			}
			stack_414 = stack_414 + 1u;
			stack = 0u;
			last_space = 0u;
		}
		eax = MEM8(read_ptr + 1u);
		read_ptr++;
	} while (eax != 0u);
	g_esp = g_esp + 0x404u;
	return stack_414;
}

/* Draws the wrapped message text of a message box element: fetches the string with StringTableGet and
   vcStringManagerGetText, sets its size with vcTextSetSize and the target rectangle with vcRectSet, and
   renders it with QuadDrawClipped and TextDrawWrappedAligned. */
void MessageBoxElementDrawText(uint32_t element_object)
{
	uint32_t eax = 0, first_line = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, in_cinema = 0, rect_right = 0, shifted_left = 0, string_table = 0, text = 0, text_2 = 0;
	uint32_t shifted_left_2 = 0, stack_1C = 0, right = 0, top = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	if ((uint32_t)SubtitlesOn != 0u || MessageBoxElement_always_shown(element_object) != 0u)
	{
		text = MessageBoxElement_text(element_object);
		if (text == 0u || MessageBoxElement_text_width(element_object) <= 0)
		{
			g_esp = g_esp + 0x10u;
			return;
		}
		stack_1C = text;
		string_table = StringTableGet();
		vcStringManagerGetText(string_table, stack_1C, &text, &ignored, &ignored_2);
		text_2 = text;
		shifted_left = ScreenElement_rect(element_object)[0] + 0x19u;
		shifted_left_2 = shifted_left;
		rect_right = ScreenElement_rect(element_object)[2];
		in_cinema = MessageBoxElement_in_cinema(element_object);
		ScreenElement_rect(element_object)[0] = shifted_left;
		ScreenElement_rect(element_object)[2] = rect_right + 0x19u;
		if (in_cinema == 0u)
		{
			QuadDrawClipped(MessageBoxLeftSprite_VA, float_to_bits((float)(double)(int32_t)shifted_left_2), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
			vcSprite_width(MessageBoxMiddleSprite_VA) = (float)(double)(int32_t)MessageBoxElement_text_width(element_object);
			QuadDrawClipped(MessageBoxMiddleSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[0] + (double)vcSprite_width(MessageBoxLeftSprite_VA))), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
			QuadDrawClipped(MessageBoxRightSprite_VA, float_to_bits((float)x87_round(x87_round((double)(int32_t)MessageBoxElement_text_width(element_object) + (double)(int32_t)ScreenElement_rect(element_object)[0]) + (double)vcSprite_width(MessageBoxLeftSprite_VA))), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
		}
		if (MessageBoxElement_text_width(element_object) < 0x14A || text_2 == 0u)
		{
			rect_right = ScreenElement_rect(element_object)[2] - 0x19u;
			ScreenElement_rect(element_object)[0] -= 0x19u;
			ScreenElement_rect(element_object)[2] = rect_right;
			g_esp = g_esp + 0x10u;
			return;
		}
		ignored64 = vcTextSetSize(0x41800000u);
		if (MessageBoxElement_in_cinema(element_object) == 0u)
		{
			stack_1C = x87_ftol(x87_round(x87_round((double)(int32_t)ScreenElement_rect(element_object)[3] - (double)vcSprite_width(MessageBoxLeftSprite_VA)) + 2e+01));
			right = ScreenElement_rect(element_object)[2] - 0x10u;
			top = x87_ftol(x87_round(x87_round((double)(int32_t)ScreenElement_rect(element_object)[1] + (double)vcSprite_width(MessageBoxLeftSprite_VA)) + 2e+01));
			eax = ScreenElement_rect(element_object)[0] + 0x20u;
		}
		else
		{
			eax = vcRect_bottom(vcScreenRect_VA);
			stack_1C = eax;
			right = vcRect_right(vcScreenRect_VA) - 0x10u;
			top = eax - 0x3Cu;
			eax = vcRect_left(vcScreenRect_VA) + 0x10u;
		}
		vcRectSet(frame, eax, top, right, stack_1C);
		first_line = MessageBoxElement_first_line(element_object);
		TextDrawWrappedAligned(frame, 0xFFC4CAD0u, text_2, first_line, first_line + 1u, 3u, 0u);
		rect_right = ScreenElement_rect(element_object)[2] - 0x19u;
		ScreenElement_rect(element_object)[0] -= 0x19u;
		ScreenElement_rect(element_object)[2] = rect_right;
		g_esp = g_esp + 0x10u;
		return;
	}
	g_esp = g_esp + 0x10u;
}

/* The MessageBoxElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MessageBoxElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t ecx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, message_box_element = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			MessageBoxElementDrawText(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	ecx = ScreenElementStart_own(screen_element_start);
	message_box_element = object_2;
	MessageBoxElement_text(message_box_element) = 0;
	MessageBoxElement_end_time(message_box_element) = 0u;
	MessageBoxElement_text_width(message_box_element) = 0;
	MessageBoxElement_stream_ready(message_box_element) = 0u;
	MessageBoxElement_in_cinema(message_box_element) = 0u;
	MessageBoxElement_player_handle(message_box_element) = ecx;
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
void MessageBoxElementInitialize(uint32_t element_handle, uint32_t text_number, uint32_t duration_ms, uint32_t always_shown, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t duration_ms_2 = 0, eax = 0, edx = 0, first_line = 0, frame = 0, ignored = 0, ignored_2 = 0, message_box_element = 0, string_table = 0, text = 0, text_3 = 0, text_number_2 = 0;
	uint32_t bottom = 0, right = 0, always_shown_2 = 0, saved_eax = 0, stack = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	always_shown_2 = always_shown;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, p_edx);
		message_box_element = eax;
	}
	else
		message_box_element = GameObjectLastObject;
	text_number_2 = text_number;
	if ((int32_t)text_number_2 < 0)
	{
		g_esp = g_esp + 0x10u;
		*p_eax = eax;
		return;
	}
	MessageBoxElement_text(message_box_element) = text_number_2;
	duration_ms_2 = duration_ms;
	eax = vcGameTime + duration_ms_2;
	MessageBoxElement_end_time(message_box_element) = eax;
	MessageBoxElement_grow_time(message_box_element) = eax;
	MessageBoxElement_stream_ready(message_box_element) = 0u;
	MessageBoxElement_in_cinema(message_box_element) = 0u;
	MessageBoxElement_duration(message_box_element) = duration_ms_2;
	if (CinemaPlaying != 0u)
		MessageBoxElement_in_cinema(message_box_element) = 1u;
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, text_number_2, &text, &ignored, &ignored_2);
	text_3 = text;
	if (MessageBoxElement_in_cinema(message_box_element) == 0u)
	{
		bottom = x87_ftol(x87_round((double)(int32_t)ScreenElement_rect(message_box_element)[3] - (double)vcSprite_width(MessageBoxLeftSprite_VA)));
		right = ScreenElement_rect(message_box_element)[2] - 0x10u;
		eax = x87_ftol(x87_round((double)(int32_t)ScreenElement_rect(message_box_element)[1] + (double)vcSprite_width(MessageBoxLeftSprite_VA)));
		edx = ScreenElement_rect(message_box_element)[0] + 0x20u;
	}
	else
	{
		eax = vcRect_bottom(vcScreenRect_VA);
		bottom = eax;
		eax -= 0x3Cu;
		right = vcRect_right(vcScreenRect_VA) - 0x10u;
		edx = vcRect_left(vcScreenRect_VA) + 0x10u;
	}
	vcRectSet(frame, edx, eax, right, bottom);
	MessageBoxElement_first_line(message_box_element) = 0;
	eax = TextWrapToWidth(frame, text_3, 0u);
	first_line = MessageBoxElement_first_line(message_box_element);
	saved_eax = eax;
	MessageBoxElement_line_count(message_box_element) = eax;
	eax -= first_line;
	stack = 2u;
	if ((int32_t)eax <= 2)
		stack = eax;
	f0 = x87_round((double)(int32_t)stack / (double)(int32_t)saved_eax);
	f1 = (double)(int32_t)duration_ms_2;
	if ((int32_t)duration_ms_2 < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	*p_edx = always_shown_2;
	eax = x87_ftol(x87_round(f0 * f1)) + vcGameTime;
	MessageBoxElement_page_end_time(message_box_element) = eax;
	MessageBoxElement_always_shown(message_box_element) = *p_edx;
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Fills the element's text buffer at 0x2C from vcStringManagerGetText for string 0x4A2 (via
   StringTableGet) and resets the element's scroll/offset fields at 0x60, 0x64, 0x68 and 0x6C. */
void MissionBoundaryElementStart(uint32_t handle, uint32_t element, uint32_t element_start, uint32_t entry, uint32_t time)
{
	uint8_t character = 0;
	uint32_t dest_ptr = 0, ignored = 0, ignored_3 = 0, string_table = 0, text_ptr = 0;
	uint32_t time_2 = 0, entry_2 = 0;

	entry_2 = entry;
	time_2 = time;
	ScreenElementInitialize(handle, element_start, 0u);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, 0x4A2u, &text_ptr, &ignored, &ignored_3);
	dest_ptr = element + 0x2Cu;
	do
	{
		character = MEM8(text_ptr);
		text_ptr++;
		MEM8(dest_ptr) = character;
		dest_ptr++;
	} while (character != 0u);
	MissionBoundaryElement_text_alpha(element) = 0u;
	MissionBoundaryElement_pulse_time(element) = time_2;
	MissionBoundaryElement_start_word(element) = ScreenElementStart_own(element_start);
	MissionBoundaryElement_outside_height(element) = 0u;
	MissionBoundaryElement_outside_area(element) = 0u;
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Draws the element's text with vcTextSetSize, vcFormatClear, vcTextWidth and vcTextDraw, and advances
   the fade timer at 0x60/0x64 once the given time passes. */
void MissionBoundaryElementDraw(uint32_t element_object, uint32_t element)
{
	uint32_t element_object_2 = 0, next_alpha = 0, text_2 = 0, warning_colour = 0;
	uint32_t text_4 = 0, warning_colour_2 = 0;
	float stack = 0, y = 0;
	double ignored64 = 0, text_width = 0;

	element_object_2 = element_object;
	if (MissionBoundaryElement_outside_area(element) != 0u || MissionBoundaryElement_outside_height(element) != 0u)
	{
		ignored64 = vcTextSetSize(0x41600000u);
		vcFormatClear();
		text_2 = element + 0x2Cu;
		text_4 = text_2;
		warning_colour = (MissionBoundaryElement_text_alpha(element) << 24) | 0xFF0000u;
		warning_colour_2 = warning_colour;
		y = (float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] + 1e+01);
		stack = (float)(double)(int32_t)ScreenElement_rect(element)[2];
		text_width = vcTextWidth(text_2);
		vcTextDraw(float_to_bits((float)x87_round(x87_round(stack - text_width) - 6e+01)), float_to_bits(y), warning_colour_2, text_4);
		if (MissionBoundaryElement_pulse_time(element) < element_object_2)
		{
			next_alpha = MissionBoundaryElement_text_alpha(element) + 0x20u;
			MissionBoundaryElement_pulse_time(element) = element_object_2 + 0xAu;
			MissionBoundaryElement_text_alpha(element) = x86_srem64((uint32_t)((int32_t)next_alpha >> 31), next_alpha, 0xFFu);
		}
	}
}

/* The MissionBoundaryElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissionBoundaryElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, mission_boundary_element = 0;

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
	mission_boundary_element = object;
	MissionBoundaryElementStart(handle, mission_boundary_element, data, game_object_entry, time);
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
void PackArmorBarInit(uint32_t handle, uint32_t element_start, uint32_t element, uint32_t entry)
{
	uint32_t entity = 0, game_object_entry = 0, ignored = 0, ignored_3 = 0, last_handle = 0, last_object = 0, own_handle = 0, own_handle_2 = 0, player = 0, player_handle = 0, screen_element_start = 0, veritech_pack_armor_index = 0;

	game_object_entry = entry;
	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	PackArmorBarElement_shown_armor(element) = 0.0f;
	PackArmorBarElement_drain_time(element) = 0u;
	own_handle_2 = ScreenElementStart_own(screen_element_start);
	PackArmorBarElement_player_handle(element) = own_handle_2;
	own_handle = own_handle_2;
	PackArmorBarElement_bar_height(element) = (float)x87_round((double)vcSprite_height(PackArmorBarFrameBodySprite_VA) + 75.0);
	last_handle = GameObjectLastHandle;
	if (own_handle != last_handle)
	{
		GameObjectFromHandle(own_handle, &player, &ignored, &ignored_3);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
	{
		last_object = GameObjectLastObject;
		player = last_object;
	}
	if (MEM32(player + 0x44u) != last_handle)
	{
		player_handle = PackArmorBarElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_3);
		else
			player = last_object;
		GameObjectFromHandle(MEM32(player + 0x44u), &entity, &ignored, &ignored_3);
	}
	else
		entity = last_object;
	if (entity != 0u && MEM32(entity) != 0u && Players(1) == 0u)
	{
		veritech_pack_armor_index = MEM32(entity + 0x180u);
		if (FLOAT_AT(veritech_pack_armor_index * 4u + VeritechPackArmor_VA) > 2.5e+04)
			PackArmorBarElement_bar_height(element) = (float)x87_round(x87_round(x87_round(FLOAT_AT(veritech_pack_armor_index * 4u + VeritechPackArmor_VA) * 4e-05f) * 75.0) + (double)vcSprite_height(PackArmorBarFrameBodySprite_VA));
	}
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Draws an entity's health bar from the handle at arg2+0x28: it resolves the object with
   GameObjectFromHandle, reads its current/max health at +0x17C/+0x180, animates the displayed value at
   arg2+0x2C, and paints the bar and its labels with vcRectSet, UiElementSetBoundsFromObject,
   UiElementSetColor and QuadDrawClipped. */
void PackArmorBarDraw(uint32_t time, uint32_t element)
{
	uint32_t drain_time = 0, entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, object = 0, player = 0, player_handle = 0, time_2 = 0;
	uint32_t stack_24 = 0;
	float stack = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, shown_armor = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	last_handle = GameObjectLastHandle;
	time_2 = time;
	player_handle = PackArmorBarElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		object = GameObjectLastObject;
	}
	else
	{
		object = GameObjectLastObject;
		player = object;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = PackArmorBarElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = object;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		object = entity;
	}
	if (object == 0u || FLOAT_AT(object + 0x17Cu) == 0.0f)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (Players(1) != 0u)
		PackArmorBarElement_bar_height(element) = (float)x87_round((double)vcSprite_height(PackArmorBarFrameBodySprite_VA) + 75.0);
	f0 = x87_round(x87_round(FLOAT_AT(object + 0x17Cu) / FLOAT_AT(MEM32(object + 0x180u) * 4u + VeritechPackArmor_VA)) * (double)PackArmorBarElement_bar_height(element));
	stack_24 = float_to_bits((float)f0);
	if (!(f0 >= 95.0))
	{
		f0 = x87_float(stack_24);
		stack = 0.0f;
	}
	else
	{
		f0 = 95.0;
		t1 = x87_float(stack_24);
		f1 = x87_round((double)PackArmorBarElement_bar_height(element) - 95.0);
		if (!(t1 < (double)PackArmorBarElement_bar_height(element)))
			stack = (float)f1;
		else
			stack = (float)x87_round(x87_round(x87_round(x87_float(stack_24) - 95.0) / f1) * f1);
	}
	if ((double)PackArmorBarElement_shown_armor(element) != FLOAT_AT(object + 0x17Cu))
	{
		drain_time = PackArmorBarElement_drain_time(element);
		if (drain_time != 0u)
		{
			if (drain_time <= time_2)
			{
				shown_armor = x87_round((double)PackArmorBarElement_shown_armor(element) - 2e+01);
				PackArmorBarElement_shown_armor(element) = (float)shown_armor;
				if (shown_armor <= FLOAT_AT(object + 0x17Cu))
				{
					PackArmorBarElement_shown_armor(element) = MEMF(object + 0x17Cu);
					PackArmorBarElement_drain_time(element) = 0u;
				}
			}
		}
		else
			PackArmorBarElement_drain_time(element) = time_2 + 0x63u;
	}
	f1 = x87_round(x87_round((double)PackArmorBarElement_shown_armor(element) / FLOAT_AT(MEM32(object + 0x180u) * 4u + VeritechPackArmor_VA)) * (double)PackArmorBarElement_bar_height(element));
	if (!(f1 >= 95.0))
	{
		stack_24 = float_to_bits((float)f1);
		stack_20 = 0.0f;
	}
	else
	{
		stack_24 = 0x42BE0000u;
		if (!(f1 < (double)PackArmorBarElement_bar_height(element)))
			stack_20 = (float)x87_round((double)PackArmorBarElement_bar_height(element) - 95.0);
		else
		{
			t2 = x87_round((double)PackArmorBarElement_bar_height(element) - 95.0);
			stack_20 = (float)x87_round(x87_round(x87_round(f1 - 95.0) / t2) * t2);
		}
	}
	f0 = (double)(int32_t)x87_ftol(f0);
	stack_1C = (float)f0;
	if (f0 < 95.0 || (double)vcSprite_height(PackArmorBarFillBodySprite_VA) < 95.0)
	{
		vcRectSet(frame, 0xDu, 0xF9u - x87_ftol(stack_1C), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, PackArmorBarFillBodySprite_VA, vcSprite_texture(PackArmorBarFillBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(PackArmorBarFillBodySprite_VA, (((((PackArmorBarZeroColours(4) & 0xFFu) | (PackArmorBarAlphaScratch(1) << 8)) << 8) | (PackArmorBarZeroColours(3) & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu));
	}
	f0 = (double)(int32_t)x87_ftol(x87_float(stack_24));
	stack_24 = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(PackArmorBarLagBodySprite_VA) < 95.0)
	{
		vcRectSet(frame, 0xDu, 0xF9u - x87_ftol(x87_float(stack_24)), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, PackArmorBarLagBodySprite_VA, vcSprite_texture(PackArmorBarLagBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(PackArmorBarLagBodySprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	}
	QuadDrawClipped(PackArmorBarFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(PackArmorBarFrameStretchSprite_VA) = (float)x87_round((double)PackArmorBarElement_bar_height(element) - 95.0);
	QuadDrawClipped(PackArmorBarFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu) - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(PackArmorBarFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu) - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(PackArmorBarLagBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - x87_float(stack_24))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(PackArmorBarLagStretchSprite_VA) = stack_20;
	QuadDrawClipped(PackArmorBarLagStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - x87_float(stack_24)) - stack_20)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(PackArmorBarFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(PackArmorBarFillStretchSprite_VA) = stack;
	QuadDrawClipped(PackArmorBarFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C) - stack)), &ignored_3, &ignored, &ignored_2);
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
	uint8_t green = 0;
	uint32_t alpha = 0, color = 0, color_set = 0, frame = 0, ignored = 0, red = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameBodySprite_VA) = texture;
	vcRectSet(frame, 8u, 0x28u, 0x1Au, 0x87u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameBodySprite_VA, vcSprite_texture(PackArmorBarFrameBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameBodySprite_VA) + 0x3u);
	green = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	red = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = alpha;
	UiElementSetColor(PackArmorBarFrameBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameStretchSprite_VA) = texture;
	vcRectSet(frame, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameStretchSprite_VA, vcSprite_texture(PackArmorBarFrameStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameStretchSprite_VA) + 0x3u);
	green = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	red = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu);
	vcSprite_height(PackArmorBarFrameStretchSprite_VA) = 75.0;
	UiElementSetColor(PackArmorBarFrameStretchSprite_VA, color);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(PackArmorBarFrameCapSprite_VA) = texture;
	vcRectSet(frame, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFrameCapSprite_VA, vcSprite_texture(PackArmorBarFrameCapSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameCapSprite_VA) + 0x3u);
	green = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	red = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = alpha;
	UiElementSetColor(PackArmorBarFrameCapSprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(PackArmorBarFillBodySprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x9Au, 0x1Du, 0xF9u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFillBodySprite_VA, vcSprite_texture(PackArmorBarFillBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillBodySprite_VA) + 0x3u);
	green = (uint8_t)PackArmorBarZeroColours(3);
	red = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = alpha;
	UiElementSetColor(PackArmorBarFillBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(PackArmorBarFillStretchSprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, PackArmorBarFillStretchSprite_VA, vcSprite_texture(PackArmorBarFillStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillStretchSprite_VA) + 0x3u);
	green = (uint8_t)PackArmorBarZeroColours(3);
	red = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu);
	vcSprite_height(PackArmorBarFillStretchSprite_VA) = 75.0;
	UiElementSetColor(PackArmorBarFillStretchSprite_VA, color);
	vcObjectCopyConstruct(PackArmorBarLagBodySprite_VA, PackArmorBarFillBodySprite_VA);
	UiElementSetColor(PackArmorBarLagBodySprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(PackArmorBarLagStretchSprite_VA, PackArmorBarFillStretchSprite_VA);
	color_set = UiElementSetColor(PackArmorBarLagStretchSprite_VA, (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu));
	g_esp = g_esp + 0x10u;
	return color_set;
}

/* The PackArmorBarElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PackArmorBarElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(PackArmorBarFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(PackArmorBarLagStretchSprite_VA, &references, &ignored_2);
	return references;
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
void FriendlyReticleElementFindTargets(uint32_t time, uint32_t element, uint32_t force)
{
	uint32_t esi = 0, friendly_reticle_target_index = 0, game_object_family = 0, handle = 0, i = 0, ignored = 0, ignored_2 = 0, last_handle = 0, line_clear = 0, object = 0, object_count = 0, player = 0, player_2 = 0, player_handle = 0, type_index = 0, type_list = 0;
	uint32_t stack = 0, stack_8 = 0, friendly_reticle_target_index_2 = 0, stack_10 = 0;
	double f0 = 0;

	esi = 0u;
	friendly_reticle_target_index_2 = 0u;
	if (time < FriendlyReticleNextFindTime && force == esi)
		return;
	f0 = (double)(int32_t)time;
	x86_rep_stos32(FriendlyReticleTargets_VA, 0u, 6u);
	if ((int32_t)time < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	last_handle = GameObjectLastHandle;
	FriendlyReticleNextFindTime = x87_ftol(x87_round(f0 + 16.5));
	player_handle = FriendlyReticleElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_2, &ignored, &ignored_2);
		stack_10 = player_2;
	}
	else
		stack_10 = GameObjectLastObject;
	if (stack_10 == esi)
		return;
	game_object_family = GameObjectFamilies(2);
	stack = esi;
	if ((int32_t)esi < GameObjectFamily_type_count(game_object_family))
	{
		stack_8 = 0x10u;
		do
		{
			type_list = MEM32(stack_8 + game_object_family);
			if (type_list != 0u)
			{
				object_count = MEM32(type_list + 0x28u);
				i = 0u;
				if ((int32_t)object_count > 0)
				{
					do
					{
						handle = MEM32((MEM32(type_list) + 0x1Cu) * i + MEM32(type_list + 0x24u));
						if ((int32_t)(handle & 0x7F800000u) > 0)
						{
							if (handle != GameObjectLastHandle)
								GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
							else
								object = GameObjectLastObject;
							if (MEM32(object + 0x240u) != 0u)
							{
								player = stack_10;
								EntityLineOfSightClear(object + 8u, PlayerView_camera(Player_view_VA(player)), handle, Player_entity_handle(player), 0x459C4000u, 0x1FFFDu, &line_clear, &i, &handle);
								if (line_clear != 0u)
								{
									friendly_reticle_target_index = friendly_reticle_target_index_2;
									FriendlyReticleTargets(friendly_reticle_target_index) = handle;
									friendly_reticle_target_index++;
									friendly_reticle_target_index_2 = friendly_reticle_target_index;
									if ((int32_t)friendly_reticle_target_index >= 6)
										return;
								}
							}
						}
						i++;
					} while ((int32_t)i < (int32_t)object_count);
					game_object_family = GameObjectFamilies(2);
				}
			}
			type_index = stack + 1u;
			stack = type_index;
			stack_8 = stack_8 + 4u;
		} while ((int32_t)type_index < GameObjectFamily_type_count(game_object_family));
	}
	game_object_family = GameObjectFamilies(5);
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
		return;
	stack_8 = 0x10u;
	do
	{
		type_list = MEM32(stack_8 + game_object_family);
		if (type_list != 0u)
		{
			object_count = MEM32(type_list + 0x28u);
			i = 0u;
			if ((int32_t)object_count > 0)
			{
				do
				{
					handle = MEM32((MEM32(type_list) + 0x1Cu) * i + MEM32(type_list + 0x24u));
					if ((int32_t)(handle & 0x7F800000u) > 0)
					{
						if (handle != GameObjectLastHandle)
							GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
						else
							object = GameObjectLastObject;
						if (MEM32(object + 0x44u) != 0u)
						{
							player = stack_10;
							EntityLineOfSightClear(object, PlayerView_camera(Player_view_VA(player)), handle, Player_entity_handle(player), 0x459C4000u, 0x1FFFDu, &line_clear, &i, &handle);
							if (line_clear != 0u)
							{
								friendly_reticle_target_index = friendly_reticle_target_index_2;
								FriendlyReticleTargets(friendly_reticle_target_index) = handle;
								friendly_reticle_target_index++;
								friendly_reticle_target_index_2 = friendly_reticle_target_index;
								if ((int32_t)friendly_reticle_target_index >= 6)
									return;
							}
						}
					}
					i++;
				} while ((int32_t)i < (int32_t)object_count);
				game_object_family = GameObjectFamilies(5);
			}
		}
		type_index = stack + 1u;
		stack = type_index;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)type_index < GameObjectFamily_type_count(game_object_family));
}

/* Clears the six-entry target slot at 0x222850 indexed by eax (stride 16), setting its angle to 0 and
   its distance to -45.0. */
void FriendlyReticleElementResetTargetSlot(uint32_t slot)
{
	slot = slot << 4;
	MEM32(slot + FriendlyReticleSpins_VA) = 0u;
	MEM32(slot + FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA)) = 0u;
	MEM32(slot + FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA)) = 0xC2340000u;
	MEM32(slot + (FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA) + 0x4u)) = 0u;
}

/* Initializes the FriendlyReticleElement at arg1 by calling ScreenElementInitialize, copying the handle
   from ecx+0x18 into arg1+0x28, clearing its six 20-byte target entries and the six 0x222850 reticle
   slots, then calling FriendlyReticleElementFindTargets to scan for targets and setting arg0+0x18 to -1. */
void FriendlyReticleElementInitTargets(uint32_t handle, uint32_t element_start, uint32_t entry, uint32_t element)
{
	uint32_t ebx = 0, friendly_reticle_element = 0, friendly_reticle_spin_angle_ptr = 0, screen_element_start = 0, target_slot_ptr = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	friendly_reticle_element = element;
	ebx = 0u;
	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	FriendlyReticleElement_player_handle(friendly_reticle_element) = ScreenElementStart_own(screen_element_start);
	friendly_reticle_spin_angle_ptr = FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA);
	target_slot_ptr = friendly_reticle_element + 0x2Cu;
	do
	{
		MEM32(target_slot_ptr + 0x10u) = ebx;
		MEM32(target_slot_ptr) = ebx;
		Vector3Set(target_slot_ptr + 4u, ebx, ebx, ebx);
		MEM32(friendly_reticle_spin_angle_ptr - 4u) = ebx;
		MEM32(friendly_reticle_spin_angle_ptr) = ebx;
		MEM32(friendly_reticle_spin_angle_ptr + 4u) = 0xC2340000u;
		MEM32(friendly_reticle_spin_angle_ptr + 8u) = ebx;
		target_slot_ptr += 0x14u;
		friendly_reticle_spin_angle_ptr += 0x10u;
	} while ((int32_t)friendly_reticle_spin_angle_ptr < 0x2228B4);
	FriendlyReticleElementFindTargets(0u, friendly_reticle_element, 1u);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The FriendlyReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FriendlyReticleElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, result = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, RetFriendly03TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0xDu, 0xDu);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly03Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(FriendlyReticleElementRetFriendly03Sprite_VA);
	UiElementSetColor(FriendlyReticleElementRetFriendly03Sprite_VA, 0xFFFF0000u);
	texture = vcObjectGet(1u, RetFriendly01TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly01Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, RetFriendly02TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x3Du, 0x3Du);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly02Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(FriendlyReticleElementRetFriendly02Sprite_VA);
	texture = vcObjectGet(1u, RetFriendly04TgaText_VA);
	vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, FriendlyReticleElementRetFriendly04Sprite_VA, vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA), frame, 0u, 0u);
	result = QuadCenterOrigin(FriendlyReticleElementRetFriendly04Sprite_VA);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The FriendlyReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FriendlyReticleElement_Shutdown(void)
{
	uint32_t result = 0;

	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA));
	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA));
	vcObjectRelease(vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA));
	result = vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	return result;
}

typedef volatile struct
{
	float direction_x;
	float direction_y;
	float direction_z;
} PositionInterpolateClamped_Locals;

/* Computes the point start_position + (end_position - start_position) * min(t, max_fraction), where t
   comes from VectorNormalize, and writes it to result. */
void PositionInterpolateClamped(uint32_t result, uint32_t start_position, uint32_t end_position, uint32_t max_fraction)
{
	PositionInterpolateClamped_Locals *local = NULL;
	uint32_t direction = 0, direction_2 = 0, frame = 0, ignored = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t stack_1FFFF4 = 0, result_2 = 0;
	double f1 = 0, length = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (PositionInterpolateClamped_Locals *)XBOX_PTR(frame);
	result_2 = result;
	vector3 = end_position;
	vector3_2 = start_position;
	direction_2 = frame;
	f1 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	local->direction_x = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	local->direction_y = (float)f1;
	local->direction_z = (float)t1;
	VectorNormalize(frame, &ignored, &length);
	if (!(length < x87_float(max_fraction)))
		stack_1FFFF4 = max_fraction;
	else
		stack_1FFFF4 = float_to_bits((float)length);
	direction = frame;
	vector3_2 = start_position;
	vector3_3 = result_2;
	t2 = x87_round((double)local->direction_z * x87_float(stack_1FFFF4));
	t3 = x87_round(x87_round((double)local->direction_x * x87_float(stack_1FFFF4)) + (double)Vector3_x(vector3_2));
	t4 = x87_round(x87_round((double)local->direction_y * x87_float(stack_1FFFF4)) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round(t2 + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)t3;
	Vector3_y(vector3_3) = (float)t4;
	g_esp = g_esp + 0xCu;
}

/* For the target at slot arg3, checks the screen position against the element's 0x2C8/0x2CC bounds,
   derives a size factor from the distance to arg2 and an angle from the arg4/arg5 ratio, and draws the
   FriendlyReticleElementRetFriendly01/02/03/04 sprites with vcSprite_width/vcSprite_height and
   QuadCenterOrigin/QuadDrawRotated/QuadDrawClipped/UiElementSetColor. */
void FriendlyReticleElementDrawTargetMarker(uint32_t player_entity, uint32_t screen_position, uint32_t colour, uint32_t view, uint32_t target_position, uint32_t slot, uint32_t hit_points, uint32_t max_hit_points)
{
	uint32_t camera = 0, centre_x = 0, centre_y = 0, half_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, marker_colour = 0, player_position = 0, screen_point = 0, screen_x = 0, screen_y = 0, slot_2 = 0, vector3 = 0;
	uint32_t stack = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, colour_2 = 0;
	float value = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	colour_2 = colour;
	slot_2 = slot;
	screen_point = screen_position;
	player_position = player_entity + 8u;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(player_position) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(player_position + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(player_position + 8u) - (double)Vector3_z(vector3));
	stack_14 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	screen_x = x87_ftol(FLOAT_AT(screen_point));
	screen_y = x87_ftol(FLOAT_AT(screen_point + 8u));
	if ((int32_t)screen_x >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)screen_x || (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
			return;
		stack_C = screen_x;
		stack_10 = screen_y;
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
		half_size = x87_ftol(x87_round(x87_float(stack_18) * 64.0));
		screen_y -= half_size;
		stack = screen_x - half_size;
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
			f0 = x87_round((double)FriendlyReticleSpin_angle(FriendlyReticleSpins(slot_2)) + 5.0);
			if (!(x87_float(stack_14) < f0))
				stack_14 = float_to_bits((float)f0);
		}
		f0 = x87_round(x87_float(stack_18) * 61.0);
		FriendlyReticleSpin_angle_BITS(FriendlyReticleSpins(slot_2)) = stack_14;
		vcSprite_height(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		vcSprite_width(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly02Sprite_VA);
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		stack_C = float_to_bits((float)(double)(int32_t)stack_C);
		centre_x = stack_C;
		QuadDrawRotated(FriendlyReticleElementRetFriendly02Sprite_VA, centre_x, float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 41.0) + x87_float(stack_10))), 0xC2340000u, &ignored, &ignored_2);
		if (x87_round(x87_float(hit_points) / x87_float(max_hit_points)) <= 0.4f)
		{
			f0 = x87_round(x87_float(stack_18) * 13.0);
			vcSprite_height(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			vcSprite_width(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			QuadCenterOrigin(FriendlyReticleElementRetFriendly03Sprite_VA);
			QuadDrawClipped(FriendlyReticleElementRetFriendly03Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 26.0) + (double)(int32_t)stack)), float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 85.0) + (double)(int32_t)screen_y)), &ignored, &ignored_2, &ignored_3);
		}
		f0 = x87_round(x87_float(stack_18) * 128.0);
		vcSprite_height(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		vcSprite_width(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly01Sprite_VA);
		marker_colour = colour_2;
		UiElementSetColor(FriendlyReticleElementRetFriendly01Sprite_VA, marker_colour);
		centre_y = stack_10;
		QuadDrawRotated(FriendlyReticleElementRetFriendly01Sprite_VA, centre_x, centre_y, 0xC2340000u, &ignored, &ignored_2);
		value = (float)f0;
		vcSprite_height(FriendlyReticleElementRetFriendly04Sprite_VA) = value;
		vcSprite_width(FriendlyReticleElementRetFriendly04Sprite_VA) = value;
		QuadCenterOrigin(FriendlyReticleElementRetFriendly04Sprite_VA);
		UiElementSetColor(FriendlyReticleElementRetFriendly04Sprite_VA, marker_colour);
		QuadDrawRotated(FriendlyReticleElementRetFriendly04Sprite_VA, centre_x, centre_y, stack_14, &ignored, &ignored_2);
	}
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	uint32_t at_8;
	union { uint32_t u; float f; } end_position_x;
	uint32_t end_position_y;
	union { uint32_t u; float f; } end_position_z;
} FriendlyReticleElementUpdateTargetSlot_Locals;

/* It updates a friendly reticle target slot by resolving the target object from its handle, projecting
   it to screen with CameraProjectToScreen, clamping the marker position with PositionInterpolateClamped,
   and drawing the marker with FriendlyReticleElementDrawTargetMarker, resetting the slot with
   FriendlyReticleElementResetTargetSlot when off-screen. */
void FriendlyReticleElementUpdateTargetSlot(uint32_t element, uint32_t slot, uint32_t target_handle)
{
	FriendlyReticleElementUpdateTargetSlot_Locals *local = NULL;
	bool L_0E5FF7 = false;
	uint8_t slot_flags_2 = 0;
	uint32_t alive = 0, camera = 0, edx = 0, element_ptr = 0, entity = 0, entity_handle = 0, frame = 0, friendly_reticle_spin_offset = 0, ignored = 0, ignored_2 = 0, last_handle = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, position_y = 0, position_z = 0, screen_x = 0, screen_y = 0, slot_flags = 0, slot_flags_ptr = 0, slot_position = 0, slot_target_ptr = 0, slot_words = 0;
	uint32_t stack = 0, player_4 = 0;
	float max_hit_points_3 = 0;
	double distance = 0, f0 = 0, hit_points = 0, max_hit_points = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (FriendlyReticleElementUpdateTargetSlot_Locals *)XBOX_PTR(frame);
	last_handle = GameObjectLastHandle;
	entity_handle = target_handle;
	element_ptr = element;
	player_handle = FriendlyReticleElement_player_handle(element_ptr);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
		player_4 = player;
		player_3 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player_3 = player_2;
		player_4 = player_3;
	}
	if (player_3 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	player_handle = FriendlyReticleElement_player_handle(element_ptr);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
		player = player_2;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = FriendlyReticleElement_player_handle(element_ptr);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		stack = entity;
	}
	else
		stack = player_2;
	edx = 0u;
	if (stack == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if (entity_handle == edx)
	{
		slot_flags_ptr = element_ptr + slot * 5u * 4u + 0x2Cu;
		MEM32(slot_flags_ptr) = MEM32(slot_flags_ptr) | 1u;
		g_esp = g_esp + 0x24u;
		return;
	}
	slot_target_ptr = element_ptr + (slot * 5u + 0xFu) * 4u;
	if (MEM32(slot_target_ptr) != entity_handle)
	{
		friendly_reticle_spin_offset = slot << 4;
		MEM32(friendly_reticle_spin_offset + FriendlyReticleSpins_VA) = edx;
		MEM32(friendly_reticle_spin_offset + FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA)) = edx;
		MEM32(friendly_reticle_spin_offset + FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA)) = 0xC2340000u;
		MEM32(friendly_reticle_spin_offset + (FriendlyReticleSpin_unused_tail_VA(FriendlyReticleSpins_VA) + 0x4u)) = edx;
	}
	MEM32(slot_target_ptr) = entity_handle;
	slot_words = slot * 5u;
	slot_flags = MEM32(element_ptr + slot_words * 4u + 0x2Cu);
	element_ptr += slot_words * 4u;
	if ((slot_flags & 1u) != 0u)
	{
		MEM32(element_ptr + 0x2Cu) = (slot_flags & ~1u) | 2u;
		MEM32(element_ptr + 0x30u) = 0x43A00000u;
		MEM32(element_ptr + 0x34u) = edx;
		local->at_8 = Camera_viewport(PlayerView_camera(Player_view_VA(player_3)))[3] + 0xAu;
		MEMF(element_ptr + 0x38u) = (float)(double)(int32_t)local->at_8;
	}
	ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	EntityGetPosition(entity_handle, frame + 0x18u);
	CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u, frame, frame + 4u);
	slot_flags_2 = MEM8(element_ptr + 0x2Cu);
	local->end_position_x.f = (float)(double)(int32_t)local->screen_x;
	f0 = (double)(int32_t)local->screen_y;
	local->end_position_y = 0u;
	local->end_position_z.f = (float)f0;
	if ((slot_flags_2 & 2u) == 0u)
	{
		max_hit_points = GameObjectHandleGetMaxHitPoints(entity_handle);
		max_hit_points_3 = (float)max_hit_points;
		hit_points = GameObjectHandleGetHitPoints(entity_handle);
		FriendlyReticleElementDrawTargetMarker(stack, frame + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u, slot, float_to_bits((float)hit_points), float_to_bits(max_hit_points_3));
		g_esp = g_esp + 0x24u;
		return;
	}
	screen_x = local->screen_x;
	L_0E5FF7 = (int32_t)screen_x < 0;
	if (!L_0E5FF7)
	{
		camera = PlayerView_camera(Player_view_VA(player_3));
		L_0E5FF7 = Camera_viewport(camera)[2] < (int32_t)screen_x;
		if (!L_0E5FF7)
		{
			screen_y = local->screen_y;
			L_0E5FF7 = (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y;
			if (!L_0E5FF7)
			{
				slot_position = element_ptr + 0x30u;
				distance = VectorDistance(frame + 0xCu, slot_position);
				if (distance <= 1e+01)
				{
					player_3 = player_4;
					L_0E5FF7 = true;
				}
				if (!L_0E5FF7)
				{
					PositionInterpolateClamped(frame + 0xCu, slot_position, frame + 0xCu, 0x42A00000u);
					position_y = local->end_position_y;
					position_z = local->end_position_z.u;
					MEM32(slot_position) = local->end_position_x.u;
					player_3 = player_4;
					MEM32(element_ptr + 0x34u) = position_y;
					MEM32(element_ptr + 0x38u) = position_z;
					max_hit_points = GameObjectHandleGetMaxHitPoints(entity_handle);
					max_hit_points_3 = (float)max_hit_points;
					hit_points = GameObjectHandleGetHitPoints(entity_handle);
					FriendlyReticleElementDrawTargetMarker(stack, frame + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u, slot, float_to_bits((float)hit_points), float_to_bits(max_hit_points_3));
					g_esp = g_esp + 0x24u;
					return;
				}
			}
		}
	}
	if (L_0E5FF7)
	{
		MEM32(element_ptr + 0x2Cu) = MEM32(element_ptr + 0x2Cu) & ~2u;
		FriendlyReticleElementResetTargetSlot(slot);
		max_hit_points = GameObjectHandleGetMaxHitPoints(entity_handle);
		max_hit_points_3 = (float)max_hit_points;
		hit_points = GameObjectHandleGetHitPoints(entity_handle);
		FriendlyReticleElementDrawTargetMarker(stack, frame + 0xCu, 0xFA0000FFu, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u, slot, float_to_bits((float)hit_points), float_to_bits(max_hit_points_3));
		g_esp = g_esp + 0x24u;
		return;
	}
}

/* Throttled by global 0x2229A0, it walks GameObjectFamilies(2) and GameObjectFamilies(5) with
   GameObjectFromHandle and EntityLineOfSightClear to collect up to six in-range handles into 0x222834,
   then calls FriendlyReticleElementUpdateTargetSlot on each collected object. */
void FriendlyReticleElementGatherTargets(uint32_t time, uint32_t element)
{
	bool L_0E6184 = false, L_0E61A6 = false, L_0E6262 = false;
	uint32_t esi = 0, filled = 0, flags = 0, friendly_reticle_target_index = 0, game_object_family = 0, handle = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, last_handle = 0, line_clear = 0, object = 0, object_count = 0, object_count_2 = 0, player = 0, player_2 = 0, player_handle = 0, type_index = 0, type_list = 0, type_list_2 = 0;
	uint32_t stack = 0, stack_8 = 0, filled_2 = 0, stack_10 = 0, stack_14 = 0, element_2 = 0;
	double f0 = 0;

	element_2 = element;
	esi = 0u;
	filled_2 = 0u;
	stack_10 = 0u;
	if (FriendlyReticleNextFindTime <= time)
	{
		f0 = (double)(int32_t)time;
		x86_rep_stos32(FriendlyReticleTargets_VA, 0u, 6u);
		if ((int32_t)time < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		last_handle = GameObjectLastHandle;
		FriendlyReticleNextFindTime = x87_ftol(x87_round(f0 + 16.5));
		player_handle = FriendlyReticleElement_player_handle(element);
		if (player_handle != last_handle)
		{
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			stack_14 = player;
		}
		else
			stack_14 = GameObjectLastObject;
		if (stack_14 != esi)
		{
			game_object_family = GameObjectFamilies(2);
			stack = esi;
			if (GameObjectFamily_type_count(game_object_family) <= (int32_t)esi)
				L_0E61A6 = true;
			else
			{
				stack_8 = 0x10u;
				for (;;)
				{
					type_list = MEM32(stack_8 + game_object_family);
					L_0E6184 = type_list == 0u;
					if (!L_0E6184)
					{
						object_count_2 = MEM32(type_list + 0x28u);
						i_2 = 0u;
						L_0E6184 = (int32_t)object_count_2 <= 0;
						if (!L_0E6184)
						{
							for (;;)
							{
								handle = MEM32((MEM32(type_list) + 0x1Cu) * i_2 + MEM32(type_list + 0x24u));
								if ((int32_t)(handle & 0x7F800000u) > 0)
								{
									if (handle != GameObjectLastHandle)
										GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
									else
										object = GameObjectLastObject;
									if (MEM32(object + 0x240u) != 0u)
									{
										player_2 = stack_14;
										EntityLineOfSightClear(object + 8u, PlayerView_camera(Player_view_VA(player_2)), handle, Player_entity_handle(player_2), 0x459C4000u, 0x1FFFDu, &line_clear, &i_2, &handle);
										if (line_clear != 0u)
										{
											friendly_reticle_target_index = stack_10;
											FriendlyReticleTargets(friendly_reticle_target_index) = handle;
											friendly_reticle_target_index++;
											stack_10 = friendly_reticle_target_index;
											if ((int32_t)friendly_reticle_target_index >= 6)
												break;
										}
									}
								}
								i_2++;
								if ((int32_t)i_2 < (int32_t)object_count_2)
									continue;
								game_object_family = GameObjectFamilies(2);
								L_0E6184 = true;
								break;
							}
							if (!L_0E6184)
								break;
						}
					}
					if (L_0E6184)
					{
						type_index = stack + 1u;
						stack = type_index;
						stack_8 = stack_8 + 4u;
						if ((int32_t)type_index < GameObjectFamily_type_count(game_object_family))
							continue;
						L_0E61A6 = true;
					}
					if (L_0E61A6)
						break;
				}
			}
			if (L_0E61A6)
			{
				game_object_family = GameObjectFamilies(5);
				stack = 0u;
				if (GameObjectFamily_type_count(game_object_family) > 0)
				{
					stack_8 = 0x10u;
					for (;;)
					{
						type_list = MEM32(stack_8 + game_object_family);
						if (type_list == 0u)
						{
							type_index = stack + 1u;
							stack = type_index;
							stack_8 = stack_8 + 4u;
							if (GameObjectFamily_type_count(game_object_family) <= (int32_t)type_index)
								break;
							continue;
						}
						object_count_2 = MEM32(type_list + 0x28u);
						i_2 = 0u;
						if ((int32_t)object_count_2 <= 0)
						{
							type_index = stack + 1u;
							stack = type_index;
							stack_8 = stack_8 + 4u;
							if (GameObjectFamily_type_count(game_object_family) <= (int32_t)type_index)
								break;
							continue;
						}
						for (;;)
						{
							handle = MEM32((MEM32(type_list) + 0x1Cu) * i_2 + MEM32(type_list + 0x24u));
							if ((int32_t)(handle & 0x7F800000u) > 0)
							{
								if (handle != GameObjectLastHandle)
									GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
								else
									object = GameObjectLastObject;
								if (MEM32(object + 0x44u) != 0u)
								{
									player_2 = stack_14;
									EntityLineOfSightClear(object, PlayerView_camera(Player_view_VA(player_2)), handle, Player_entity_handle(player_2), 0x459C4000u, 0x1FFFDu, &line_clear, &i_2, &handle);
									if (line_clear != 0u)
									{
										friendly_reticle_target_index = stack_10;
										FriendlyReticleTargets(friendly_reticle_target_index) = handle;
										friendly_reticle_target_index++;
										stack_10 = friendly_reticle_target_index;
										if ((int32_t)friendly_reticle_target_index >= 6)
											break;
									}
								}
							}
							i_2++;
							if ((int32_t)i_2 < (int32_t)object_count_2)
								continue;
							game_object_family = GameObjectFamilies(5);
							L_0E6262 = true;
							break;
						}
						if (!L_0E6262)
							break;
						L_0E6262 = false;
						type_index = stack + 1u;
						stack = type_index;
						stack_8 = stack_8 + 4u;
						if ((int32_t)type_index < GameObjectFamily_type_count(game_object_family))
							continue;
						break;
					}
				}
			}
		}
	}
	game_object_family = GameObjectFamilies(2);
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) > 0)
	{
		stack_8 = 0x10u;
		do
		{
			type_list_2 = MEM32(stack_8 + game_object_family);
			if (type_list_2 != 0u)
			{
				object_count = MEM32(type_list_2 + 0x28u);
				i = 0u;
				stack_10 = object_count;
				if ((int32_t)object_count > 0)
				{
					do
					{
						handle = MEM32((MEM32(type_list_2) + 0x1Cu) * i + MEM32(type_list_2 + 0x24u));
						if ((int32_t)(handle & 0x7F800000u) > 0)
						{
							if (handle != GameObjectLastHandle)
								GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
							else
								object = GameObjectLastObject;
							if (MEM32(object + 0x240u) != 0u)
							{
								flags = vcSceneObjectGetFlags(MEM32(object + 0x194u));
								if ((flags & 4u) == 0u)
								{
									friendly_reticle_target_index = 0u;
									do
									{
										if (FriendlyReticleTargets(friendly_reticle_target_index) == handle)
										{
											if (friendly_reticle_target_index == 0xFFFFFFFFu)
												break;
											filled = filled_2;
											FriendlyReticleElementUpdateTargetSlot(element_2, filled, handle);
											filled++;
											filled_2 = filled;
											if ((int32_t)filled >= 6)
												return;
											object_count = stack_10;
											break;
										}
										friendly_reticle_target_index++;
									} while ((int32_t)friendly_reticle_target_index < 6);
								}
							}
						}
						i++;
					} while ((int32_t)i < (int32_t)object_count);
					game_object_family = GameObjectFamilies(2);
				}
			}
			type_index = stack + 1u;
			stack = type_index;
			stack_8 = stack_8 + 4u;
		} while ((int32_t)type_index < GameObjectFamily_type_count(game_object_family));
	}
	game_object_family = GameObjectFamilies(5);
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
		return;
	stack_8 = 0x10u;
	do
	{
		type_list_2 = MEM32(stack_8 + game_object_family);
		if (type_list_2 != 0u)
		{
			object_count = MEM32(type_list_2 + 0x28u);
			i = 0u;
			stack_10 = object_count;
			if ((int32_t)object_count > 0)
			{
				do
				{
					handle = MEM32((MEM32(type_list_2) + 0x1Cu) * i + MEM32(type_list_2 + 0x24u));
					if ((int32_t)(handle & 0x7F800000u) > 0)
					{
						if (handle != GameObjectLastHandle)
							GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
						else
							object = GameObjectLastObject;
						if (MEM32(object + 0x44u) != 0u)
						{
							friendly_reticle_target_index = 0u;
							do
							{
								if (FriendlyReticleTargets(friendly_reticle_target_index) == handle)
								{
									if (friendly_reticle_target_index == 0xFFFFFFFFu)
										break;
									filled = filled_2;
									FriendlyReticleElementUpdateTargetSlot(element_2, filled, handle);
									filled++;
									filled_2 = filled;
									if ((int32_t)filled >= 6)
										return;
									object_count = stack_10;
									break;
								}
								friendly_reticle_target_index++;
							} while ((int32_t)friendly_reticle_target_index < 6);
						}
					}
					i++;
				} while ((int32_t)i < (int32_t)object_count);
				game_object_family = GameObjectFamilies(5);
			}
		}
		type_index = stack + 1u;
		stack = type_index;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)type_index < GameObjectFamily_type_count(game_object_family));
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
void MissileLockElementAcquireTarget(uint32_t element, uint32_t element_handle, uint32_t element_start, uint32_t entry)
{
	uint32_t entity_handle_bits = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, missile_lock_element = 0, player = 0, player_handle = 0;
	uint32_t entry_2 = 0;
	uint32_t jump_target = 0;

	entry_2 = entry;
	missile_lock_element = element;
	ScreenElementInitialize(element_handle, element_start, 0u);
	MissileLockElement_player_handle(missile_lock_element) = ScreenElementStart_own(element_start);
	MissileLockElement_target(missile_lock_element) = 0u;
	last_handle = GameObjectLastHandle;
	MissileLockElementMissLockState = 0u;
	player_handle = MissileLockElement_player_handle(missile_lock_element);
	if (player_handle != last_handle)
		GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
	else
		player = GameObjectLastObject;
	entity_handle_bits = ((int32_t)Player_entity_handle(player) >> 11) & 0x7Fu;
	if (entity_handle_bits <= 0x3Au)
	{
		jump_target = MEM32(MEM8(entity_handle_bits + 0xE65ECu) * 4u + 0xE65E4u);
		switch (jump_target)
		{
		case 0x0E65CFu:
			GameObjectDestroy(element_handle, &ignored, &ignored_2, &ignored_3);
			break;
		case 0x0E65D8u:
			break;
		}
		MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
		return;
	}
	GameObjectDestroy(element_handle, &ignored, &ignored_2, &ignored_3);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* Calls GameObjectDestroy on the passed handle and sets the caller's +0x18 to -1. */
uint32_t MissileLockElementDestroyTarget(uint32_t eax, uint32_t handle, uint32_t entry)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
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
	uint32_t frame = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, MissLock01TgaText_VA);
	vcSprite_texture(MissileLockElementMissLock01Sprite_VA) = texture;
	was_set = vcRectSet(frame, 1u, 1u, 0x40u, 0x40u);
	was_set = UiElementSetBoundsFromObject(was_set, MissileLockElementMissLock01Sprite_VA, vcSprite_texture(MissileLockElementMissLock01Sprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The MissileLockElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissileLockElement_Shutdown(void)
{
	uint32_t result = 0;

	result = vcSprite_texture(MissileLockElementMissLock01Sprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	return result;
}

/* Sizes and places MissileLockElementMissLock01Sprite from the distance between the sprite and the
   target point, setting vcSprite_height/vcSprite_width to a scale clamped between 0.5 and 1.0 and
   calling QuadCenterOrigin, UiElementSetColor and QuadDrawRotated with the screen position. */
void MissileLockElementMissLockSpriteUpdate(uint32_t player_entity, uint32_t screen_position, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, ignored = 0, ignored_2 = 0, player_position = 0, screen_x = 0, screen_y = 0, vector3 = 0;
	uint32_t screen_y_2 = 0, colour_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, f2 = 0, missile_lock_element_miss_lock_lag = 0;

	colour_2 = colour;
	camera = view;
	player_position = player_entity + 8u;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(player_position) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(player_position + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(player_position + 8u) - (double)Vector3_z(vector3));
	stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
	screen_x = x87_ftol((double)Vector3_x(screen_position));
	screen_y = x87_ftol((double)Vector3_z(screen_position));
	screen_y_2 = screen_y;
	if ((int32_t)screen_x < 0 || Camera_viewport(camera)[2] < (int32_t)screen_x || (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
		return;
	f0 = x87_round(fabs(stack) - 5.0);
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
	missile_lock_element_miss_lock_lag = x87_round((double)MissileLockElementMissLockLag + 5.0);
	if (0.0f < missile_lock_element_miss_lock_lag)
		missile_lock_element_miss_lock_lag = 0.0f;
	MissileLockElementMissLockLag = (float)missile_lock_element_miss_lock_lag;
	MissileLockElementMissLockState = 0u;
	f0 = x87_round(f0 * 64.0);
	vcSprite_height(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	vcSprite_width(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	QuadCenterOrigin(MissileLockElementMissLock01Sprite_VA);
	UiElementSetColor(MissileLockElementMissLock01Sprite_VA, colour_2);
	QuadDrawRotated(MissileLockElementMissLock01Sprite_VA, float_to_bits((float)(double)(int32_t)screen_x), float_to_bits((float)(double)(int32_t)screen_y_2), 0u, &ignored, &ignored_2);
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	uint32_t at_8;
	union { uint32_t u; float f; } end_position_x;
	union { uint32_t u; float f; } end_position_y;
	float end_position_z;
} MissileLockElementStateTrackTarget_Locals;

/* For state 0x2EE2 of MissileLockElement_StateMachine, resolves the object and its target from
   GameObject handles, projects the target with CameraProjectToScreen, checks it against the grid bounds
   in +0x2C8/+0x2CC and its distance with VectorDistance, and updates the lock sprite through
   PositionInterpolateClamped and MissileLockElementMissLockSpriteUpdate. */
void MissileLockElementStateTrackTarget(uint32_t element_object)
{
	MissileLockElementStateTrackTarget_Locals *local = NULL;
	uint8_t element_flags = 0;
	uint32_t camera = 0, entity = 0, frame = 0, ignored = 0, ignored_2 = 0, last_handle = 0, player = 0, player_2 = 0, player_3 = 0, player_entity = 0, player_handle = 0, position = 0, screen_x = 0, screen_y = 0, target = 0;
	float position_2 = 0, position_3 = 0;
	double distance = 0, f0 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (MissileLockElementStateTrackTarget_Locals *)XBOX_PTR(frame);
	player_handle = MissileLockElement_player_handle(element_object);
	last_handle = GameObjectLastHandle;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
		player_3 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player_3 = player_2;
	}
	if (player_3 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	player_handle = MissileLockElement_player_handle(element_object);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
		player = player_2;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = MissileLockElement_player_handle(element_object);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		player_entity = entity;
	}
	else
		player_entity = player_2;
	if (player_entity == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	target = VeritechGetMissileTarget(Player_entity_handle(player_3));
	if (target == 0u)
	{
		MissileLockElement_flags(element_object) |= 1u;
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(MissileLockElement_flags_VA(element_object)) & 1u) != 0u || MissileLockElement_target(element_object) != target)
	{
		MissileLockElementClearMissLockState();
		MissileLockElement_flags(element_object) = (MissileLockElement_flags(element_object) & ~1u) | 2u;
		MissileLockElement_position(element_object)[0] = 3.2e+02;
		MissileLockElement_position(element_object)[1] = 0.0f;
		local->at_8 = Camera_viewport(PlayerView_camera(Player_view_VA(player_3)))[3] + 0xAu;
		MissileLockElement_position(element_object)[2] = (float)(double)(int32_t)local->at_8;
	}
	MissileLockElement_target(element_object) = target;
	ObjectHandleGetPosition(target, frame + 0x18u);
	CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u, frame, frame + 4u);
	element_flags = MEM8(MissileLockElement_flags_VA(element_object));
	local->end_position_x.f = (float)(double)(int32_t)local->screen_x;
	f0 = (double)(int32_t)local->screen_y;
	local->end_position_y.u = 0u;
	local->end_position_z = (float)f0;
	if ((element_flags & 2u) == 0u)
	{
		MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	screen_x = local->screen_x;
	if ((int32_t)screen_x < 0)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	camera = PlayerView_camera(Player_view_VA(player_3));
	if (Camera_viewport(camera)[2] < (int32_t)screen_x)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	screen_y = local->screen_y;
	if ((int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	position = element_object + 0x30u;
	distance = VectorDistance(frame + 0xCu, position);
	if (distance <= 1e+01)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	PositionInterpolateClamped(frame + 0xCu, position, frame + 0xCu, 0x42A00000u);
	position_2 = local->end_position_y.f;
	position_3 = local->end_position_z;
	MEM32(position) = local->end_position_x.u;
	MissileLockElement_position(element_object)[1] = position_2;
	MissileLockElement_position(element_object)[2] = position_3;
	MissileLockElementMissLockSpriteUpdate(player_entity, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x18u);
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
uint32_t MissionMenuElement_StateMachine(uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, mission_menu_element = 0, mission_menu_element_3 = 0;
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
		if (id == 0x2EE2u)
		{
			MissionMenuScreenElementDraw(game_object_entry, object, edi);
			return 1u;
		}
		if (id != 0xFFFAu)
		{
			if (id == 0x2EE3u)
			{
				ScreenElementSelect(handle);
				MissionMenuItemUpdateScrollOffsets(object_2);
				return 1u;
			}
			if (id != 0x2EE4u)
				return 0u;
			ScreenElementDeselect(handle);
			MissionMenuItemUpdateScrollOffsets(object_2);
			return 1u;
		}
		mission_menu_element = object;
		MissionMenuElement_first_picture(mission_menu_element) = 0u;
		ScreenElementFreeCamera(mission_menu_element, handle);
		return 1u;
	}
	mission_menu_element_3 = object;
	MissionMenuScreenElementConstruct(handle, mission_menu_element_3, data, game_object_entry, time);
	return 1u;
}

/* The MissionMenuElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissionMenuElement_Startup(void)
{
	uint8_t blue = 0;
	uint16_t colour_low = 0;
	uint32_t color_set = 0, colour_bytes = 0, frame = 0, ignored = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, GUIMissionMenuTgaText_VA);
	vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA) = texture;
	vcRectSet(frame, 0xA7u, 0x3Cu, 0xFFu, 0x7Eu);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementGUIMissionMenuSprite_VA, vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA) = texture;
	vcRectSet(frame, 0x10u, 0x62u, 0x20u, 0x72u);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementGUIMainMenuSprite_VA, vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA), frame, 0u, 0u);
	MissionMenuElementColourRed = MEM8(vcSprite_colour_top_left_VA(MissionMenuElementGUIMainMenuSprite_VA) + 0x2u);
	colour_low = (uint16_t)vcSprite_colour_top_left(MissionMenuElementGUIMainMenuSprite_VA);
	vcSprite_height(MissionMenuElementGUIMainMenuSprite_VA) = 66.0;
	vcSprite_width(MissionMenuElementGUIMainMenuSprite_VA) = 88.0;
	MissionMenuElementColourBlue = (uint8_t)colour_low;
	MissionMenuElementColourGreen = (uint8_t)(colour_low >> 8);
	texture = vcObjectGet(1u, GUIMissionScreens16TgaText_VA);
	vcSprite_texture(MissionMenuElementPictureSprite_VA) = texture;
	vcRectSet(frame, 0x40u, 0x40u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, MissionMenuElementPictureSprite_VA, vcSprite_texture(MissionMenuElementPictureSprite_VA), frame, 0u, 0u);
	blue = (uint8_t)MissionMenuElementColourBlue;
	colour_bytes = (((MissionMenuElementColourRed & 0xFFu) | 0xFFFFDC00u) << 8) | (MissionMenuElementColourGreen & 0xFFu);
	vcSprite_width(MissionMenuElementPictureSprite_VA) = 83.0;
	vcSprite_height(MissionMenuElementPictureSprite_VA) = 61.0;
	color_set = UiElementSetColor(MissionMenuElementGUIMainMenuSprite_VA, (colour_bytes << 8) | (blue & 0xFFu));
	g_esp = g_esp + 0x10u;
	return color_set;
}

/* The MissionMenuElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissionMenuElement_Shutdown(void)
{
	uint32_t result = 0;

	result = vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	g_eax = result;
	result = vcObjectRelease(vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA));
	g_eax = result;
	result = vcObjectRelease(vcSprite_texture(MissionMenuElementPictureSprite_VA));
	return result;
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
	uint32_t esi = 0, first_picture_2 = 0, ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0, second_picture_2 = 0, second_picture_3 = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	second_picture_3 = second_picture;
	first_picture_2 = first_picture;
	esi = 0u;
	MissionMenuElement_first_picture(mission_menu_element) = first_picture_2;
	MissionMenuElement_second_picture(mission_menu_element) = second_picture_3;
	if (second_picture_3 == 0u)
	{
		MissionMenuElement_second_shown(mission_menu_element) = esi;
		MissionMenuElement_first_offset_x(mission_menu_element) = 0.0f;
		MissionMenuElement_first_offset_unused(mission_menu_element) = 0.0f;
		MissionMenuElement_first_offset_y(mission_menu_element) = 0.0f;
		MissionMenuElement_second_offset_x(mission_menu_element) = 0.0f;
		MissionMenuElement_second_offset_unused(mission_menu_element) = 0.0f;
		MissionMenuElement_second_offset_y(mission_menu_element) = 0.0f;
	}
	else
		MissionMenuElement_second_shown(mission_menu_element) = 1u;
	if (first_picture_2 != esi)
	{
		MEM32(first_picture_2 + 8u) = 0x42B00000u;
		vcSprite_height(MissionMenuElement_first_picture(mission_menu_element)) = 66.0;
	}
	second_picture_2 = MissionMenuElement_second_picture(mission_menu_element);
	if (second_picture_2 != esi)
	{
		vcSprite_width(second_picture_2) = 88.0;
		vcSprite_height(MissionMenuElement_second_picture(mission_menu_element)) = 66.0;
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
void TargetMarkerElementStart(uint32_t handle, uint32_t element, uint32_t element_start, uint32_t entry)
{
	uint32_t ebx = 0, point_ptr = 0, points_left = 0;
	uint32_t entry_2 = 0;
	uint32_t t1 = 0;

	entry_2 = entry;
	ebx = 0u;
	ScreenElementInitialize(handle, element_start, 0u);
	TargetMarkerElement_player_handle(element) = ScreenElementStart_own(element_start);
	TargetMarkerElement_point_count(element) = 0;
	point_ptr = element + 0x30u;
	points_left = 0x1Eu;
	do
	{
		MEM32(point_ptr - 4u) = ebx;
		MEM32(point_ptr) = ebx;
		MEM32(point_ptr + 4u) = ebx;
		t1 = points_left;
		points_left = t1 - 1u;
		point_ptr += 0xCu;
	} while (t1 != 1u);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The TargetMarkerElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TargetMarkerElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, result = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, RetTrack2TgaText_VA);
	vcSprite_texture(TargetMarkerTrackSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored, TargetMarkerTrackSprite_VA, vcSprite_texture(TargetMarkerTrackSprite_VA), frame, 0u, 0u);
	result = QuadCenterOrigin(TargetMarkerTrackSprite_VA);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The TargetMarkerElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetMarkerElement_Shutdown(void)
{
	uint32_t result = 0;

	result = vcSprite_texture(TargetMarkerTrackSprite_VA);
	if (result != 0u)
	{
		g_eax = result;
		result = vcObjectRelease(result);
	}
	return result;
}

typedef volatile struct
{
	uint32_t at_0[2];
	union { uint32_t u; float f; } at_8;
	uint32_t at_C[3];
} PointHistoryAddAndAverage_Locals;

/* Appends the three floats at arg0 to the capped point history at edx+0x2C (count in edx+0x194, dropping
   the oldest once 0x1E is reached) and writes the average of the stored points back through arg0. */
void PointHistoryAddAndAverage(uint32_t element, uint32_t point)
{
	PointHistoryAddAndAverage_Locals *local = NULL;
	uint8_t tail_bytes = 0;
	uint32_t count = 0, frame = 0, i = 0, point_count = 0, point_ptr = 0, point_ptr_2 = 0, points = 0, source_ptr = 0, sum = 0, sum_ptr = 0, vector3 = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (PointHistoryAddAndAverage_Locals *)XBOX_PTR(frame);
	count = TargetMarkerElement_point_count(element);
	vector3 = point;
	if (count != 0x1Eu)
	{
		if ((int32_t)count <= 0x1E)
		{
			TargetMarkerElement_points(element)[(int32_t)(count * 3u)] = Vector3_x(vector3);
			ScreenElement_rect(element)[(int32_t)(((TargetMarkerElement_point_count(element) + 4u) * 3u) - 1)] = Vector3_y_BITS(vector3);
			TargetMarkerElement_points(element)[(int32_t)((TargetMarkerElement_point_count(element) * 3u) + 2)] = Vector3_z(vector3);
			point_count = TargetMarkerElement_point_count(element) + 1u;
		}
		else
		{
			count = (count * 3u - 6u) << 2;
			tail_bytes = (uint8_t)count;
			count = count >> 2;
			source_ptr = element + 0x44u;
			points = element + 0x2Cu;
			x86_rep_movs32(points, source_ptr, count);
			x86_rep_movs8(points + count * 4u, source_ptr + count * 4u, 0u);
			MEMF(element + TargetMarkerElement_point_count(element) * 3u * 4u + 0x14u) = Vector3_x(vector3);
			ScreenElement_rect(element)[(int32_t)(((TargetMarkerElement_point_count(element) + 2u) * 3u) - 1)] = Vector3_y_BITS(vector3);
			MEMF(element + TargetMarkerElement_point_count(element) * 3u * 4u + 0x1Cu) = Vector3_z(vector3);
			point_count = TargetMarkerElement_point_count(element) - 1u;
		}
		TargetMarkerElement_point_count(element) = point_count;
	}
	else
	{
		x86_rep_movs32(element + 0x2Cu, element + 0x38u, 0x57u);
		MEMF(element + TargetMarkerElement_point_count(element) * 3u * 4u + 0x20u) = Vector3_x(vector3);
		ScreenElement_rect(element)[(int32_t)(((TargetMarkerElement_point_count(element) + 3u) * 3u) - 1)] = Vector3_y_BITS(vector3);
		TargetMarkerElement_points(element)[(int32_t)((TargetMarkerElement_point_count(element) * 3u) - 1)] = Vector3_z(vector3);
	}
	point_count = TargetMarkerElement_point_count(element);
	i = 0u;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	if ((int32_t)point_count > 0)
	{
		local->at_8.u = frame + 0xCu;
		local->at_0[0] = frame + 0xCu;
		point_ptr_2 = element + 0x2Cu;
		do
		{
			local->at_0[1] = point_ptr_2;
			sum = local->at_8.u;
			point_ptr = local->at_0[1];
			sum_ptr = local->at_0[0];
			f1 = x87_round(FLOAT_AT(sum + 4u) + FLOAT_AT(point_ptr + 4u));
			t1 = x87_round(FLOAT_AT(sum + 8u) + FLOAT_AT(point_ptr + 8u));
			MEMF(sum_ptr) = (float)x87_round(FLOAT_AT(sum) + FLOAT_AT(point_ptr));
			MEMF(sum_ptr + 4u) = (float)f1;
			MEMF(sum_ptr + 8u) = (float)t1;
			point_ptr_2 += 0xCu;
			i++;
		} while ((int32_t)i < TargetMarkerElement_point_count(element));
	}
	f0 = (double)(int32_t)TargetMarkerElement_point_count(element);
	local->at_0[1] = frame + 0xCu;
	local->at_8.f = (float)x87_round(1.0 / f0);
	sum = local->at_0[1];
	vector3 = point;
	y = x87_round(FLOAT_AT(sum + 4u) * x87_float(local->at_8.u));
	t2 = x87_round(FLOAT_AT(sum + 8u) * x87_float(local->at_8.u));
	Vector3_x(vector3) = (float)x87_round(FLOAT_AT(sum) * x87_float(local->at_8.u));
	Vector3_y(vector3) = (float)y;
	Vector3_z(vector3) = (float)t2;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t screen_y;
	union { uint32_t u; float f; } screen_position[3];
	uint8_t gap_10[16];
	uint32_t entry;    /* GameObjectEntry * */
	uint32_t own_handle;
	uint32_t screen_x[4];
} TargetScreenMarkerDraw_Locals;

/* Resolves the object at ebp+0x28 and its target via GameObjectFromHandle and ObjectGetTargetHandle,
   projects the screen rect with CameraProjectToScreen, and passes the result through
   PointHistoryAddAndAverage and ScreenMarkerDrawByDistance to draw the target's screen marker. */
void TargetScreenMarkerDraw(uint32_t entry, uint32_t own_handle, uint32_t element, uint32_t data, uint32_t time, uint32_t sender)
{
	TargetScreenMarkerDraw_Locals *local = NULL;
	uint32_t aim_point = 0, camera = 0, camera_3 = 0, entity = 0, entity_3 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, last_handle = 0, last_object = 0, marker_element = 0, player = 0, player_handle = 0, player_object = 0, screen_x = 0, screen_y = 0, shot_speed = 0;
	double f0 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (TargetScreenMarkerDraw_Locals *)XBOX_PTR(frame);
	local->entry = entry;
	local->own_handle = own_handle;
	local->screen_x[0] = element;
	local->screen_x[1] = data;
	local->screen_x[2] = time;
	local->screen_x[3] = sender;
	last_handle = GameObjectLastHandle;
	marker_element = local->screen_x[0];
	player_handle = TargetMarkerElement_player_handle(marker_element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		player_object = player;
	}
	else
	{
		last_object = GameObjectLastObject;
		player_object = last_object;
	}
	if (player_object == 0u)
	{
		g_esp = g_esp + 0x38u;
		return;
	}
	player_handle = TargetMarkerElement_player_handle(marker_element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player = last_object;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = TargetMarkerElement_player_handle(marker_element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = last_object;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		last_object = entity;
	}
	if (last_object != 0u)
	{
		entity_handle = ObjectGetTargetHandle(last_object);
		if (entity_handle == 0u)
		{
			g_esp = g_esp + 0x38u;
			return;
		}
		if (entity_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
			entity_3 = entity;
		}
		else
			entity_3 = GameObjectLastObject;
		shot_speed = MEM32(MEM32(last_object + 0xACu) + 0x14u);
		if (shot_speed != 0u)
		{
			aim_point = frame + 0x10u;
			WeaponComputeInterceptAimPoint(shot_speed, aim_point, last_object, entity_3, MEM32(shot_speed), aim_point);
		}
		PointHistoryAddAndAverage(marker_element, frame + 0x10u);
		CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_object)), frame + 0x10u, frame + 0x28u, frame);
		screen_x = local->screen_x[0];
		if ((int32_t)screen_x < 0)
		{
			camera = PlayerView_camera(Player_view_VA(player_object));
			if (Camera_viewport(camera)[2] <= (int32_t)screen_x)
			{
				screen_y = local->screen_y;
				if ((int32_t)screen_y < 0 && Camera_viewport(camera)[3] <= (int32_t)screen_y)
				{
					g_esp = g_esp + 0x38u;
					return;
				}
			}
		}
		camera_3 = PlayerView_camera(Player_view_VA(player_object));
		local->screen_position[0].f = (float)(double)(int32_t)local->screen_x[0];
		f0 = (double)(int32_t)local->screen_y;
		local->screen_position[1].u = 0u;
		local->screen_position[2].f = (float)f0;
		ScreenMarkerDrawByDistance(last_object, frame + 4u, camera_3, entity_3 + 8u);
	}
	g_esp = g_esp + 0x38u;
}

/* The TargetMarkerElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TargetMarkerElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0, target_marker_element = 0, time_2 = 0;
	uint32_t data_3 = 0;

	data_3 = data;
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
		time_2 = time;
		target_marker_element = object;
		TargetScreenMarkerDraw(game_object_entry, handle, target_marker_element, data_3, time_2, sender);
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
	MEM32(object_2 + 0x28u) = ScreenElementStart_own(screen_element_start);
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
void TargetLockResetCornerAngles(uint32_t lock_index)
{
	lock_index = lock_index << 4;
	MEM32(lock_index + TargetLockCornerAngles_VA) = 0x42340000u;
	MEM32(lock_index + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) = 0u;
	MEM32(lock_index + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) = 0xC2340000u;
	MEM32(lock_index + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) = 0xC2340000u;
}

/* Attaches the passed handle via ScreenElementInitialize, sets the element's handle/flags, then fills
   the 16-byte default rect slots at 0x222C4C for each child reached by walking GameObjectFromHandle's
   +0x44 chain up to the count at +0x264, and sets the passed element's +0x18 to -1. */
void TargetReticleElementStart(uint32_t handle, uint32_t element_start, uint32_t element, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, flags = 0, i = 0, ignored = 0, ignored_3 = 0, last_handle = 0, last_object = 0, player_handle = 0, screen_element_start = 0, target_lock_bracket_angles_bracket3_angle_ptr = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	i = 0u;
	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	flags = TargetReticleElement_flags(element) | 1u;
	TargetReticleElement_player_handle(element) = ScreenElementStart_own(screen_element_start);
	TargetReticleElement_target(element) = 0u;
	TargetReticleElement_flags(element) = flags;
	TargetReticleElement_lock(element) = 0;
	last_handle = GameObjectLastHandle;
	last_object = GameObjectLastObject;
	target_lock_bracket_angles_bracket3_angle_ptr = TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA);
	ebp = 0xC2340000u;
	for (;;)
	{
		player_handle = TargetReticleElement_player_handle(element);
		if (player_handle != last_handle)
		{
			GameObjectFromHandle(player_handle, &eax, &ignored, &ignored_3);
			last_handle = GameObjectLastHandle;
			last_object = GameObjectLastObject;
		}
		else
			eax = last_object;
		if (MEM32(eax + 0x44u) != last_handle)
		{
			player_handle = TargetReticleElement_player_handle(element);
			if (player_handle != last_handle)
				GameObjectFromHandle(player_handle, &eax, &ignored, &ignored_3);
			else
				eax = last_object;
			GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_3);
			last_handle = GameObjectLastHandle;
			last_object = GameObjectLastObject;
		}
		else
			eax = last_object;
		if ((int32_t)MEM32(eax + 0x264u) <= (int32_t)i)
			break;
		MEM32(target_lock_bracket_angles_bracket3_angle_ptr - 4u) = 0x42340000u;
		MEM32(target_lock_bracket_angles_bracket3_angle_ptr) = 0u;
		MEM32(target_lock_bracket_angles_bracket3_angle_ptr + 4u) = ebp;
		MEM32(target_lock_bracket_angles_bracket3_angle_ptr + 8u) = ebp;
		target_lock_bracket_angles_bracket3_angle_ptr += 0x10u;
		i++;
	}
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The TargetReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TargetReticleElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, result = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, RetCircleActiveDotTgaText_VA);
	vcSprite_texture(TargetReticleActiveDotSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0xDu, 0xDu);
	UiElementSetBoundsFromObject(ignored, TargetReticleActiveDotSprite_VA, vcSprite_texture(TargetReticleActiveDotSprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(TargetReticleActiveDotSprite_VA);
	texture = vcObjectGet(1u, Ret2LockedSolidTgaText_VA);
	vcSprite_texture(TargetReticleLockedSolidSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x10u, 0x10u);
	UiElementSetBoundsFromObject(ignored, TargetReticleLockedSolidSprite_VA, vcSprite_texture(TargetReticleLockedSolidSprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(TargetReticleLockedSolidSprite_VA);
	texture = vcObjectGet(1u, Ret2Piece1TgaText_VA);
	vcSprite_texture(TargetReticleBracket1Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket1Sprite_VA, vcSprite_texture(TargetReticleBracket1Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, Ret2Piece2TgaText_VA);
	vcSprite_texture(TargetReticleBracket2Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket2Sprite_VA, vcSprite_texture(TargetReticleBracket2Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(TargetReticleBracket2Sprite_VA);
	texture = vcObjectGet(1u, Ret2Piece3TgaText_VA);
	vcSprite_texture(TargetReticleBracket3Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket3Sprite_VA, vcSprite_texture(TargetReticleBracket3Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(TargetReticleBracket3Sprite_VA);
	texture = vcObjectGet(1u, Ret2Piece4aTgaText_VA);
	vcSprite_texture(TargetReticleBracket4aSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket4aSprite_VA, vcSprite_texture(TargetReticleBracket4aSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, Ret2Piece4bTgaText_VA);
	vcSprite_texture(TargetReticleBracket4bSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, TargetReticleBracket4bSprite_VA, vcSprite_texture(TargetReticleBracket4bSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, RetTrack2TgaText_VA);
	vcSprite_texture(TargetReticleTrackSprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x40u, 0x40u);
	UiElementSetBoundsFromObject(ignored, TargetReticleTrackSprite_VA, vcSprite_texture(TargetReticleTrackSprite_VA), frame, 0u, 0u);
	result = QuadCenterOrigin(TargetReticleTrackSprite_VA);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The TargetReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetReticleElement_Shutdown(void)
{
	uint32_t result = 0;

	vcObjectRelease(vcSprite_texture(TargetReticleActiveDotSprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket1Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket2Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket3Sprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket4aSprite_VA));
	vcObjectRelease(vcSprite_texture(TargetReticleBracket4bSprite_VA));
	result = vcSprite_texture(TargetReticleTrackSprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	g_eax = result;
	result = vcObjectRelease(vcSprite_texture(TargetReticleLockedSolidSprite_VA));
	return result;
}

/* Projects a 3D point to screen space, rejects it against the TargetLockUpdate manager bounds at
   +0x2C8/+0x2CC, then sizes a quad by distance-derived alpha and draws it with QuadDrawClipped. */
void TargetLockDrawMarker(uint32_t player_entity, uint32_t screen_position, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player_position = 0, screen_x = 0, screen_y = 0, vector3 = 0;
	uint32_t screen_y_2 = 0, colour_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	colour_2 = colour;
	camera = view;
	player_position = player_entity + 8u;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(player_position) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(player_position + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(player_position + 8u) - (double)Vector3_z(vector3));
	stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
	screen_x = x87_ftol((double)Vector3_x(screen_position));
	screen_y = x87_ftol((double)Vector3_z(screen_position));
	screen_y_2 = screen_y;
	if ((int32_t)screen_x < 0 || Camera_viewport(camera)[2] < (int32_t)screen_x || (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
		return;
	f0 = x87_round(fabs(stack) - 5.0);
	if (!(f0 > 5.0))
	{
		f0 = 1.0;
		f0 = x87_round(f0 * 64.0);
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(TargetReticleTrackSprite_VA);
		UiElementSetColor(TargetReticleTrackSprite_VA, colour_2);
		QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)screen_x), float_to_bits((float)(double)(int32_t)screen_y_2), &ignored, &ignored_2, &ignored_3);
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
			UiElementSetColor(TargetReticleTrackSprite_VA, colour_2);
			QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)screen_x), float_to_bits((float)(double)(int32_t)screen_y_2), &ignored, &ignored_2, &ignored_3);
			return;
		}
		f0 = 1.0;
		f0 = x87_round(f0 * 64.0);
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(TargetReticleTrackSprite_VA);
		UiElementSetColor(TargetReticleTrackSprite_VA, colour_2);
		QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)screen_x), float_to_bits((float)(double)(int32_t)screen_y_2), &ignored, &ignored_2, &ignored_3);
		return;
	}
	f0 = 0.5;
	f0 = x87_round(f0 * 64.0);
	vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
	vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
	QuadCenterOrigin(TargetReticleTrackSprite_VA);
	UiElementSetColor(TargetReticleTrackSprite_VA, colour_2);
	QuadDrawClipped(TargetReticleTrackSprite_VA, float_to_bits((float)(double)(int32_t)screen_x), float_to_bits((float)(double)(int32_t)screen_y_2), &ignored, &ignored_2, &ignored_3);
}

/* Computes distance-based bracket alpha and the four clamped corner angles, then draws the four bracket
   edges with QuadDrawRotated and the two corner ticks with QuadDrawClipped. */
void TargetLockDrawBracket(uint32_t lock_index, uint32_t colour, uint32_t view, uint32_t entity, uint32_t target_position, uint32_t screen_position)
{
	uint32_t camera = 0, centre_x = 0, centre_y = 0, colour_2 = 0, entity_2 = 0, gun_spec = 0, half_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launcher_spec = 0, lock_slot = 0, player_position = 0, range = 0, screen_x = 0, screen_y = 0, target_lock_corner_angle_offset = 0, target_lock_corner_angle_offset_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t screen_x_2 = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_1FFFF0 = 0;
	float stack = 0, stack_1FFFF8 = 0;
	float value = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	colour_2 = colour;
	lock_slot = lock_index;
	player_position = entity + 8u;
	vector3_2 = target_position;
	f0 = x87_round(FLOAT_AT(player_position) - (double)Vector3_x(vector3_2));
	f1 = x87_round(FLOAT_AT(player_position + 4u) - (double)Vector3_y(vector3_2));
	f2 = x87_round(FLOAT_AT(player_position + 8u) - (double)Vector3_z(vector3_2));
	vector3 = screen_position;
	stack_18 = float_to_bits((float)fabs((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))))));
	screen_x = x87_ftol((double)Vector3_x(vector3));
	screen_y = x87_ftol((double)Vector3_z(vector3));
	if ((int32_t)screen_x >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)screen_x || (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
			return;
		stack_10 = screen_x;
		f0 = x87_round(x87_float(stack_18) - 5.0);
		stack_14 = screen_y;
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
		stack = (float)f0;
		half_size = x87_ftol(f0);
		f0 = 1.2e+03;
		screen_x -= half_size;
		screen_y -= half_size;
		entity_2 = entity;
		gun_spec = Entity_gun_spec(entity_2);
		screen_x_2 = screen_x;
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
			target_lock_corner_angle_offset = lock_slot << 4;
			stack_1C = float_to_bits((float)x87_round(f0 - 45.0));
			stack_18 = float_to_bits((float)x87_round(-f0 - 45.0));
			f0 = x87_round(FLOAT_AT(target_lock_corner_angle_offset + TargetLockCornerAngles_VA) - 5.0);
			if (!(x87_float(stack_24) > f0))
				stack_24 = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(target_lock_corner_angle_offset + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) + 5.0);
			if (!(x87_float(stack_20) < f0))
				stack_20 = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(target_lock_corner_angle_offset + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) + 5.0);
			if (!(x87_float(stack_1C) < f0))
				stack_1C = float_to_bits((float)f0);
			f0 = x87_round(FLOAT_AT(target_lock_corner_angle_offset + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) - 5.0);
			if (!(x87_float(stack_18) > f0))
				stack_18 = float_to_bits((float)f0);
		}
		f0 = x87_round(x87_float(stack_1FFFF0) * 128.0);
		target_lock_corner_angle_offset_2 = lock_slot << 4;
		MEM32(target_lock_corner_angle_offset_2 + TargetLockCornerAngles_VA) = stack_24;
		vcSprite_height(TargetReticleBracket1Sprite_VA) = (float)f0;
		stack_1FFFF8 = (float)f0;
		MEM32(target_lock_corner_angle_offset_2 + TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA)) = stack_20;
		vcSprite_width(TargetReticleBracket1Sprite_VA) = (float)f0;
		MEM32(target_lock_corner_angle_offset_2 + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) = stack_1C;
		MEM32(target_lock_corner_angle_offset_2 + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) = stack_18;
		QuadCenterOrigin(TargetReticleBracket1Sprite_VA);
		UiElementSetColor(TargetReticleBracket1Sprite_VA, colour_2);
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		centre_y = stack_14;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		centre_x = stack_10;
		QuadDrawRotated(TargetReticleBracket1Sprite_VA, centre_x, centre_y, 0xC2340000u, &ignored, &ignored_2);
		value = stack_1FFFF8;
		vcSprite_height(TargetReticleBracket2Sprite_VA) = value;
		vcSprite_width(TargetReticleBracket2Sprite_VA) = value;
		QuadCenterOrigin(TargetReticleBracket2Sprite_VA);
		UiElementSetColor(TargetReticleBracket2Sprite_VA, colour_2);
		QuadDrawRotated(TargetReticleBracket2Sprite_VA, centre_x, centre_y, stack_24, &ignored, &ignored_2);
		value = stack_1FFFF8;
		vcSprite_height(TargetReticleBracket3Sprite_VA) = value;
		vcSprite_width(TargetReticleBracket3Sprite_VA) = value;
		QuadCenterOrigin(TargetReticleBracket3Sprite_VA);
		UiElementSetColor(TargetReticleBracket3Sprite_VA, colour_2);
		QuadDrawRotated(TargetReticleBracket3Sprite_VA, centre_x, centre_y, stack_20, &ignored, &ignored_2);
		value = stack_1FFFF8;
		vcSprite_height(TargetReticleBracket4aSprite_VA) = value;
		vcSprite_width(TargetReticleBracket4aSprite_VA) = value;
		QuadCenterOrigin(TargetReticleBracket4aSprite_VA);
		UiElementSetColor(TargetReticleBracket4aSprite_VA, colour_2);
		QuadDrawRotated(TargetReticleBracket4aSprite_VA, centre_x, centre_y, stack_1C, &ignored, &ignored_2);
		value = stack_1FFFF8;
		vcSprite_height(TargetReticleBracket4bSprite_VA) = value;
		vcSprite_width(TargetReticleBracket4bSprite_VA) = value;
		QuadCenterOrigin(TargetReticleBracket4bSprite_VA);
		UiElementSetColor(TargetReticleBracket4bSprite_VA, colour_2);
		QuadDrawRotated(TargetReticleBracket4bSprite_VA, centre_x, centre_y, stack_18, &ignored, &ignored_2);
		if (x87_float(stack_24) == -45.0)
		{
			f0 = x87_round(x87_float(stack_1FFFF0) * 13.0);
			vcSprite_height(TargetReticleActiveDotSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleActiveDotSprite_VA) = (float)f0;
			QuadCenterOrigin(TargetReticleActiveDotSprite_VA);
			UiElementSetColor(TargetReticleActiveDotSprite_VA, colour_2);
			stack_1FFFF8 = (float)(double)(int32_t)screen_y;
			stack_18 = float_to_bits((float)(double)(int32_t)screen_x_2);
			QuadDrawClipped(TargetReticleActiveDotSprite_VA, float_to_bits((float)x87_round(x87_float(stack_18) + stack)), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 23.0) + stack_1FFFF8)), &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF0) * 16.0);
			vcSprite_height(TargetReticleLockedSolidSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleLockedSolidSprite_VA) = (float)f0;
			QuadCenterOrigin(TargetReticleLockedSolidSprite_VA);
			UiElementSetColor(TargetReticleLockedSolidSprite_VA, colour_2);
			QuadDrawClipped(TargetReticleLockedSolidSprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 65.0) + x87_float(stack_18))), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 7.0) + stack_1FFFF8)), &ignored, &ignored_2, &ignored_3);
		}
	}
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	uint32_t at_8;
	union { uint32_t u; float f; } at_C[4];
	uint8_t gap_1C[4];
	union { uint32_t u; float f; } at_20;
} TargetLockUpdate_Locals;

/* Updates a lock-on state (flags at +0x2C, target pointer at +0x40, aim vector at +0x34..0x3C, part
   count at +0x30): resolves the handle at esi+0x28 and its linked object at +0x44, finds a lock
   candidate via ObjectGetTargetHandle, then checks the candidate and each of its parts (count at +0x1A4,
   parts via EntityLockOnGetHandle) against the view bounds at +0x2C8/+0x2CC and the distance threshold
   of 10.0 from VectorDistance, storing the aim direction from PositionInterpolateClamped and spawning
   lock effects via TargetLockDrawBracket/TargetLockDrawMarker; clears the lock via
   TargetLockResetCornerAngles when the target is lost. */
void TargetLockUpdate(uint32_t element)
{
	TargetLockUpdate_Locals *local = NULL;
	uint8_t element_flags = 0;
	uint32_t camera = 0, camera_3 = 0, ebp = 0, entity = 0, entity_handle = 0, entity_handle_3 = 0, flags = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, last_handle = 0, lock = 0, locked_handle = 0, missile_count = 0, player = 0, player_2 = 0, player_3 = 0, player_entity = 0, player_handle = 0, position = 0, position_2 = 0, position_x = 0, screen_x = 0, screen_y = 0;
	uint32_t player_entity_3 = 0;
	float position_4 = 0, position_5 = 0, position_6 = 0;
	double distance = 0, f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (TargetLockUpdate_Locals *)XBOX_PTR(frame);
	player_handle = TargetReticleElement_player_handle(element);
	last_handle = GameObjectLastHandle;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
		player_3 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player_3 = player_2;
	}
	ebp = 0u;
	if (player_3 == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	player_handle = TargetReticleElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
		player = player_2;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = TargetReticleElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		player_entity_3 = entity;
		player_entity = entity;
	}
	else
	{
		player_entity = player_2;
		player_entity_3 = player_entity;
	}
	if (player_entity == ebp)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	entity_handle = ObjectGetTargetHandle(player_entity);
	entity_handle_3 = entity_handle;
	if (entity_handle_3 == ebp)
	{
		flags = TargetReticleElement_flags(element);
		TargetReticleElement_lock(element) = ebp;
		TargetReticleElement_flags(element) = flags | 1u;
		g_esp = g_esp + 0x30u;
		return;
	}
	if (TargetReticleElement_target(element) != entity_handle_3)
		TargetLockResetCornerAngles(0u);
	flags = TargetReticleElement_flags(element);
	TargetReticleElement_target(element) = entity_handle_3;
	if ((flags & 1u) != 0u)
	{
		TargetReticleElement_flags(element) = (flags & ~1u) | 2u;
		TargetReticleElement_position(element)[0] = 3.2e+02;
		TargetReticleElement_position(element)[1] = 0.0f;
		local->at_8 = Camera_viewport(PlayerView_camera(Player_view_VA(player_3)))[3] + 0xAu;
		TargetReticleElement_position(element)[2] = (float)(double)(int32_t)local->at_8;
	}
	EntityGetPosition(entity_handle_3, frame + 0x24u);
	CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_3)), frame + 0x24u, frame, frame + 4u);
	f0 = (double)(int32_t)local->screen_x;
	element_flags = MEM8(TargetReticleElement_flags_VA(element));
	local->at_C[0].f = (float)f0;
	f1 = (double)(int32_t)local->screen_y;
	local->at_C[1].u = 0u;
	local->at_C[2].f = (float)f1;
	t1 = f1;
	local->at_C[3].f = (float)f0;
	local->at_20.f = (float)t1;
	if ((element_flags & 2u) != 0u)
	{
		screen_x = local->screen_x;
		if ((int32_t)screen_x < (int32_t)ebp)
		{
			TargetReticleElement_flags(element) &= ~2u;
			TargetLockResetCornerAngles(0u);
			TargetReticleElement_lock(element) = 1;
		}
		else
		{
			camera = PlayerView_camera(Player_view_VA(player_3));
			if (Camera_viewport(camera)[2] < (int32_t)screen_x)
			{
				TargetReticleElement_flags(element) &= ~2u;
				TargetLockResetCornerAngles(0u);
				TargetReticleElement_lock(element) = 1;
			}
			else
			{
				screen_y = local->screen_y;
				if ((int32_t)screen_y < (int32_t)ebp || Camera_viewport(camera)[3] < (int32_t)screen_y)
				{
					TargetReticleElement_flags(element) &= ~2u;
					TargetLockResetCornerAngles(0u);
					TargetReticleElement_lock(element) = 1;
				}
				else
				{
					position = element + 0x34u;
					distance = VectorDistance(frame + 0xCu, position);
					if (distance <= 1e+01)
					{
						TargetReticleElement_flags(element) &= ~2u;
						TargetLockResetCornerAngles(0u);
						TargetReticleElement_lock(element) = 1;
					}
					else
					{
						PositionInterpolateClamped(frame + 0xCu, position, frame + 0xCu, 0x42A00000u);
						position_4 = local->at_C[1].f;
						position_5 = local->at_C[2].f;
						MEM32(position) = local->at_C[0].u;
						TargetReticleElement_position(element)[1] = position_4;
						TargetReticleElement_position(element)[2] = position_5;
					}
				}
			}
		}
	}
	TargetLockDrawBracket(0u, 0xFAFF0000u, PlayerView_camera(Player_view_VA(player_3)), player_entity, frame + 0x24u, frame + 0xCu);
	missile_count = (int16_t)MEM16(player_entity + 0x1A4u);
	lock = TargetReticleElement_lock(element);
	local->at_8 = missile_count;
	if ((int32_t)missile_count <= (int32_t)lock)
		lock = missile_count;
	TargetReticleElement_lock(element) = lock;
	if ((int32_t)missile_count <= 1)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	i = 1u;
	do
	{
		if ((int32_t)MEM32(player_entity + 0x264u) <= (int32_t)i || TargetReticleElement_lock(element) < (int32_t)i)
			break;
		locked_handle = EntityLockOnGetHandle(player_entity, i - 1u);
		if (locked_handle != 0u)
		{
			EntityGetPosition(locked_handle, frame + 0x24u);
			CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_3)), frame + 0x24u, frame, frame + 4u);
			f0 = (double)(int32_t)local->screen_x;
			lock = TargetReticleElement_lock(element);
			local->at_C[0].f = (float)f0;
			f1 = (double)(int32_t)local->screen_y;
			local->at_C[1].u = 0u;
			local->at_C[2].f = (float)f1;
			if (i != lock)
			{
				local->at_20.u = local->at_C[2].u;
				camera_3 = PlayerView_camera(Player_view_VA(player_3));
				local->at_C[3].f = (float)f0;
				TargetLockDrawBracket(i, 0xFAF2FE28u, camera_3, player_entity, frame + 0x24u, frame + 0xCu);
			}
			else
			{
				flags = TargetReticleElement_flags(element);
				if ((flags & 4u) == 0u)
				{
					if ((flags & 8u) == 0u)
					{
						position_x = local->at_C[3].u;
						position_6 = local->at_20.f;
						TargetReticleElement_flags(element) = flags | 8u;
						position_2 = element + 0x34u;
						MEM32(position_2) = position_x;
						TargetReticleElement_position(element)[1] = 0.0f;
						TargetReticleElement_position(element)[2] = position_6;
						TargetLockDrawMarker(player_entity_3, position_2, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x24u);
						player_entity = player_entity_3;
					}
					else
					{
						screen_x = local->screen_x;
						if ((int32_t)screen_x < 0)
							TargetReticleElement_flags(element) = (TargetReticleElement_flags(element) & ~8u) | 4u;
						else
						{
							camera = PlayerView_camera(Player_view_VA(player_3));
							if (Camera_viewport(camera)[2] < (int32_t)screen_x)
								TargetReticleElement_flags(element) = (TargetReticleElement_flags(element) & ~8u) | 4u;
							else
							{
								screen_y = local->screen_y;
								if ((int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
									TargetReticleElement_flags(element) = (TargetReticleElement_flags(element) & ~8u) | 4u;
								else
								{
									position_2 = element + 0x34u;
									distance = VectorDistance(frame + 0xCu, position_2);
									if (distance <= 1e+01)
									{
										player_entity = player_entity_3;
										TargetReticleElement_flags(element) = (TargetReticleElement_flags(element) & ~8u) | 4u;
									}
									else
									{
										PositionInterpolateClamped(frame + 0xCu, position_2, frame + 0xCu, 0x42200000u);
										position_6 = local->at_C[1].f;
										position_4 = local->at_C[2].f;
										MEM32(position_2) = local->at_C[0].u;
										TargetReticleElement_position(element)[2] = position_4;
										TargetReticleElement_position(element)[1] = position_6;
										TargetLockDrawMarker(player_entity_3, frame + 0xCu, 0xFAF2FE28u, PlayerView_camera(Player_view_VA(player_3)), frame + 0x24u);
										player_entity = player_entity_3;
									}
								}
							}
						}
					}
				}
				else
				{
					TargetReticleElement_flags(element) = flags & ~4u;
					TargetLockResetCornerAngles(i);
					TargetReticleElement_lock(element)++;
					local->at_20.u = local->at_C[2].u;
					camera_3 = PlayerView_camera(Player_view_VA(player_3));
					local->at_C[3].f = (float)f0;
					TargetLockDrawBracket(i, 0xFAF2FE28u, camera_3, player_entity, frame + 0x24u, frame + 0xCu);
				}
			}
		}
		i++;
	} while ((int32_t)i < (int32_t)local->at_8);
	g_esp = g_esp + 0x30u;
}

/* The TargetReticleElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TargetReticleElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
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
			TargetLockUpdate(object);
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
	uint32_t frame = 0, ignored = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, GuiReticule03TgaText_VA);
	vcSprite_texture(GunCrosshairTopSprite_VA) = texture;
	vcRectSet(frame, 0x41u, 1u, 0x7Fu, 0x3Fu);
	UiElementSetBoundsFromObject(ignored, GunCrosshairTopSprite_VA, vcSprite_texture(GunCrosshairTopSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, GuiReticule03TgaText_VA);
	vcSprite_texture(GunCrosshairBottomSprite_VA) = texture;
	was_set = vcRectSet(frame, 0x29u, 0x67u, 0x7Fu, 0x7Fu);
	was_set = UiElementSetBoundsFromObject(was_set, GunCrosshairBottomSprite_VA, vcSprite_texture(GunCrosshairBottomSprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The GunCrosshairElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunCrosshairElement_Shutdown(void)
{
	uint32_t result = 0;

	result = vcSprite_texture(GunCrosshairTopSprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	g_eax = result;
	result = vcObjectRelease(vcSprite_texture(GunCrosshairBottomSprite_VA));
	return result;
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	union { uint32_t u; float f; } text_size;
	uint32_t world_point_x;
	uint32_t forward_y;
	uint32_t forward_z;
	uint8_t gap_18[20];
	uint32_t at_2C;
	uint8_t gap_30[8];
	uint32_t at_38;
	uint8_t gap_3C[8];
	uint32_t at_44;
} GunCrosshairElementDraw_Locals;

/* Draws the gun's crosshair for the entity its player controls: where the model (class 12, the entity's
   +0x194) has a "gun effects" node, the point 1500 ahead of it along its third axis is put on the screen
   (CameraProjectToScreen) and the two pieces of gui_reticule03.tga drawn there in yellow. Not while the
   player's +0x48 is 5. */
void GunCrosshairElementDraw(uint32_t element_object)
{
	GunCrosshairElementDraw_Locals *local = NULL;
	uint32_t embedded_child_index = 0, entity = 0, forward_y = 0, forward_z = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, player = 0, player_2 = 0, player_handle = 0, screen_x = 0, screen_y = 0;
	double ignored64 = 0, text_size = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (GunCrosshairElementDraw_Locals *)XBOX_PTR(frame);
	text_size = vcTextGetSize();
	local->text_size.f = (float)text_size;
	player_handle = GunCrosshairElement_player_handle(element_object);
	last_handle = GameObjectLastHandle;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		player_2 = player;
	}
	else
	{
		last_object = GameObjectLastObject;
		player_2 = last_object;
	}
	if (player_2 == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	player_handle = GunCrosshairElement_player_handle(element_object);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player = last_object;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = GunCrosshairElement_player_handle(element_object);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = last_object;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		last_object = entity;
	}
	if (last_object == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	if (Player_controls(player_2) != 5u && MEM16(last_object + 0x196u) == 0xCu)
	{
		embedded_child_index = ObjectFindEmbeddedChildIndex(MEM32(last_object + 0x194u), GunEffectsText_VA);
		if (embedded_child_index != 0xFFFFFFFFu)
		{
			SceneObjectGetAttachedTransform(MEM32(last_object + 0x194u), embedded_child_index, frame + 0x24u, frame + 0x18u, &ignored_3, &ignored);
			forward_y = local->at_38;
			forward_z = local->at_44;
			local->world_point_x = local->at_2C;
			local->forward_y = forward_y;
			local->forward_z = forward_z;
			VectorScale(frame + 0xCu, frame + 0xCu, 0x44BB8000u);
			VectorAdd(frame + 0xCu, frame + 0xCu, frame + 0x18u);
			CameraProjectToScreen(PlayerView_camera(Player_view_VA(player_2)), frame + 0xCu, frame, frame + 4u);
			screen_x = local->screen_x;
			if (screen_x != 0xFFFFFFFFu)
			{
				screen_y = local->screen_y - 0xDu;
				local->screen_x = screen_x - 0x1Du;
				local->screen_y = screen_y;
				UiElementSetColor(GunCrosshairTopSprite_VA, 0xFFF2FE28u);
				QuadDrawClipped(GunCrosshairTopSprite_VA, float_to_bits((float)(double)(int32_t)local->screen_x), float_to_bits((float)(double)(int32_t)local->screen_y), &ignored_3, &ignored, &ignored_2);
				UiElementSetColor(GunCrosshairBottomSprite_VA, 0xFFF2FE28u);
				QuadDrawClipped(GunCrosshairBottomSprite_VA, float_to_bits((float)x87_round((double)(int32_t)local->screen_x + 3e+01)), float_to_bits((float)x87_round((double)(int32_t)local->screen_y + 7.0)), &ignored_3, &ignored, &ignored_2);
			}
		}
	}
	ignored64 = vcTextSetSize(local->text_size.u);
	g_esp = g_esp + 0x48u;
}

/* The GunCrosshairElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t GunCrosshairElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
		if (id == 0x2EE2u)
		{
			GunCrosshairElementDraw(object);
			return 1u;
		}
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		return 1u;
	}
	screen_element_start = data;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	MEM32(object_2 + 0x28u) = ScreenElementStart_own(screen_element_start);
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
void PickupReticleElementBuildTargetList(uint32_t time, uint32_t element, uint32_t force)
{
	uint32_t esi = 0, game_object_family = 0, handle = 0, i = 0, ignored = 0, ignored_2 = 0, last_handle = 0, line_clear = 0, object = 0, object_count = 0, pickup_reticle_target_index = 0, player = 0, player_2 = 0, player_handle = 0, type_index = 0, type_list = 0;
	uint32_t object_count_2 = 0, stack = 0, pickup_reticle_target_index_2 = 0, stack_10 = 0;
	double f0 = 0;

	esi = 0u;
	pickup_reticle_target_index_2 = 0u;
	if (time < PickupReticleNextBuildTime && force == esi)
		return;
	f0 = (double)(int32_t)time;
	x86_rep_stos32(PickupReticleTargets_VA, 0u, 0x28u);
	if ((int32_t)time < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	last_handle = GameObjectLastHandle;
	PickupReticleNextBuildTime = x87_ftol(x87_round(f0 + 16.5));
	player_handle = PickupReticleElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_2 != esi)
	{
		game_object_family = GameObjectFamilies(6);
		stack = esi;
		if (GameObjectFamily_type_count(game_object_family) <= (int32_t)esi)
			return;
		stack_10 = 0x10u;
		do
		{
			type_list = MEM32(stack_10 + game_object_family);
			if (type_list != 0u)
			{
				object_count = MEM32(type_list + 0x28u);
				i = 0u;
				object_count_2 = object_count;
				if ((int32_t)object_count > 0)
				{
					do
					{
						handle = MEM32((MEM32(type_list) + 0x1Cu) * i + MEM32(type_list + 0x24u));
						if ((int32_t)(handle & 0x7F800000u) > 0)
						{
							if (handle != GameObjectLastHandle)
								GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
							else
								object = GameObjectLastObject;
							EntityLineOfSightClear(object + 0xCu, PlayerView_camera(Player_view_VA(player_2)), handle, Player_entity_handle(player_2), 0x459C4000u, 0x1FFFDu, &line_clear, &i, &handle);
							if (line_clear != 0u)
							{
								pickup_reticle_target_index = pickup_reticle_target_index_2;
								PickupReticleTargets(pickup_reticle_target_index) = handle;
								pickup_reticle_target_index++;
								pickup_reticle_target_index_2 = pickup_reticle_target_index;
								if ((int32_t)pickup_reticle_target_index >= 0x28)
									return;
							}
							object_count = object_count_2;
						}
						i++;
					} while ((int32_t)i < (int32_t)object_count);
					game_object_family = GameObjectFamilies(6);
				}
			}
			type_index = stack + 1u;
			stack = type_index;
			stack_10 = stack_10 + 4u;
		} while ((int32_t)type_index < GameObjectFamily_type_count(game_object_family));
	}
}

/* Resets the reticle target arrays at 0x223050, 0x2230F0 and 0x223190, copies the owner handle into
   ebx+0x28, and calls PickupReticleElement_ScanTargets. */
void PickupReticleElement_ResetTargets(uint32_t handle, uint32_t element, uint32_t element_start, uint32_t entry)
{
	uint32_t eax = 0, pickup_reticle_spin_unused_ptr = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ScreenElementInitialize(handle, element_start, 0u);
	PickupReticleElement_player_handle(element) = ScreenElementStart_own(element_start);
	x86_rep_stos32(PickupReticleTimes_VA, 0u, 0x28u);
	x86_rep_stos32(PickupReticleCounters_VA, 0u, 0x28u);
	pickup_reticle_spin_unused_ptr = PickupReticleSpin_unused_VA(PickupReticleSpins_VA);
	eax = 0x43070000u;
	do
	{
		MEM32(pickup_reticle_spin_unused_ptr - 4u) = eax;
		MEM32(pickup_reticle_spin_unused_ptr) = 0u;
		pickup_reticle_spin_unused_ptr += 8u;
	} while ((int32_t)pickup_reticle_spin_unused_ptr < 0x2232D4);
	PickupReticleElementBuildTargetList(0u, element, 1u);
	MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
}

/* The PickupReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PickupReticleElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, result = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, PickUpRet05TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x10u, 0x10u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet05Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet05Sprite_VA);
	texture = vcObjectGet(1u, PickUpRet03TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x20u, 0x20u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet03Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet03Sprite_VA);
	texture = vcObjectGet(1u, PickUpRet01TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet01Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, PickUpRet02TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x80u, 0x80u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet02Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA), frame, 0u, 0u);
	QuadCenterOrigin(PickupReticleElementPickUpRet02Sprite_VA);
	texture = vcObjectGet(1u, PickUpRet04TgaText_VA);
	vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA) = texture;
	vcRectSet(frame, 1u, 1u, 0x20u, 0x20u);
	UiElementSetBoundsFromObject(ignored, PickupReticleElementPickUpRet04Sprite_VA, vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA), frame, 0u, 0u);
	result = QuadCenterOrigin(PickupReticleElementPickUpRet04Sprite_VA);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The PickupReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PickupReticleElement_Shutdown(void)
{
	uint32_t result = 0;

	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA));
	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA));
	vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA));
	result = vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	g_eax = result;
	result = vcObjectRelease(vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA));
	return result;
}

/* Computes distance and angle from arg1 to arg2, clamps to the element's bounds, and draws the
   PickupReticleElementPickUpRet01/02/03/04/05 sprites with QuadCenterOrigin, UiElementSetColor,
   QuadDrawRotated and QuadDrawClipped. */
void PickupReticleElement_DrawTargetReticle(uint32_t player_entity, uint32_t colour, uint32_t view, uint32_t target_position, uint32_t screen_position, uint32_t slot, uint32_t time, uint32_t pickup_range, uint32_t draw_pulse)
{
	uint32_t camera = 0, centre_x = 0, centre_y = 0, half_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pickup_reticle_pulse_offset_in_bytes = 0, player_position = 0, pulse_frame = 0, reticle_slot = 0, screen_point = 0, screen_x = 0, screen_y = 0, time_2 = 0, vector3 = 0;
	uint32_t stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_1C = 0, stack_1FFFF8 = 0;
	float stack = 0, stack_18 = 0;
	float value = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	screen_point = screen_position;
	player_position = player_entity + 8u;
	vector3 = target_position;
	f0 = x87_round(FLOAT_AT(player_position) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(player_position + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(player_position + 8u) - (double)Vector3_z(vector3));
	stack_1C = float_to_bits((float)fabs((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))))));
	screen_x = x87_ftol((double)Vector3_x(screen_point));
	screen_y = x87_ftol((double)Vector3_z(screen_point));
	if ((int32_t)screen_x >= 0)
	{
		camera = view;
		if (Camera_viewport(camera)[2] < (int32_t)screen_x || (int32_t)screen_y < 0 || Camera_viewport(camera)[3] < (int32_t)screen_y)
			return;
		stack_10 = screen_x;
		f0 = x87_round(x87_float(stack_1C) - 5.0);
		stack_14 = screen_y;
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
		stack = (float)f0;
		half_size = x87_ftol(f0);
		stack_8 = screen_x - half_size;
		stack_C = screen_y - half_size;
		if (!(x87_float(stack_1C) <= 1e+03) || !(x87_float(stack_1C) > x87_float(pickup_range)))
		{
			reticle_slot = slot;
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
			reticle_slot = slot;
			stack_1C = float_to_bits((float)x87_round(f0 - 45.0));
			f0 = x87_round((double)PickupReticleSpin_angle(PickupReticleSpins(reticle_slot)) - 5.0);
			if (!(x87_float(stack_1C) > f0))
				stack_1C = float_to_bits((float)f0);
		}
		PickupReticleSpin_angle(PickupReticleSpins(reticle_slot)) = (float)x87_float(stack_1C);
		f0 = x87_round(x87_float(stack_1FFFF8) * 128.0);
		vcSprite_height(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		vcSprite_width(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		QuadCenterOrigin(PickupReticleElementPickUpRet01Sprite_VA);
		UiElementSetColor(PickupReticleElementPickUpRet01Sprite_VA, colour);
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		centre_y = stack_14;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		centre_x = stack_10;
		QuadDrawRotated(PickupReticleElementPickUpRet01Sprite_VA, centre_x, centre_y, 0xC2340000u, &ignored, &ignored_2);
		value = (float)f0;
		vcSprite_height(PickupReticleElementPickUpRet02Sprite_VA) = value;
		vcSprite_width(PickupReticleElementPickUpRet02Sprite_VA) = value;
		QuadCenterOrigin(PickupReticleElementPickUpRet02Sprite_VA);
		UiElementSetColor(PickupReticleElementPickUpRet02Sprite_VA, colour);
		QuadDrawRotated(PickupReticleElementPickUpRet02Sprite_VA, centre_x, centre_y, stack_1C, &ignored, &ignored_2);
		if (x87_float(stack_1C) == -45.0)
		{
			f0 = x87_round(x87_float(stack_1FFFF8) * 16.0);
			vcSprite_height(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet05Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet05Sprite_VA, colour);
			stack_1C = float_to_bits((float)(double)(int32_t)stack_C);
			stack_18 = (float)(double)(int32_t)stack_8;
			QuadDrawClipped(PickupReticleElementPickUpRet05Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 63.0) + stack_18)), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 101.0) + x87_float(stack_1C))), &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF8) * 32.0);
			vcSprite_height(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet03Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet03Sprite_VA, colour);
			QuadDrawRotated(PickupReticleElementPickUpRet03Sprite_VA, float_to_bits((float)x87_round((double)stack_18 + stack)), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * -18.0) + x87_float(stack_1C))), 0xC2340000u, &ignored, &ignored_2);
			if (draw_pulse == 0u)
				return;
			time_2 = time;
			if (PickupReticleTimes(reticle_slot) < time_2)
			{
				pulse_frame = PickupReticleCounters(reticle_slot) + 1u;
				PickupReticleTimes(reticle_slot) = time_2 + 0x14Au;
				PickupReticleCounters(reticle_slot) = pulse_frame;
				if ((int32_t)pulse_frame >= 3)
					PickupReticleCounters(reticle_slot) = 0u;
			}
			f0 = x87_round(x87_round(FLOAT_AT(PickupReticleCounters(reticle_slot) * 4u + PickupReticlePulseSizes_VA) * 32.0) * x87_float(stack_1FFFF8));
			vcSprite_height(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			QuadCenterOrigin(PickupReticleElementPickUpRet04Sprite_VA);
			UiElementSetColor(PickupReticleElementPickUpRet04Sprite_VA, colour);
			pickup_reticle_pulse_offset_in_bytes = (PickupReticleCounters(reticle_slot) * 3u) << 2;
			QuadDrawClipped(PickupReticleElementPickUpRet04Sprite_VA, float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(pickup_reticle_pulse_offset_in_bytes + PickupReticlePulseOffsets_VA)) + stack_18)), float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(pickup_reticle_pulse_offset_in_bytes + Vector3_z_VA(PickupReticlePulseOffsets_VA))) + x87_float(stack_1C))), &ignored, &ignored_2, &ignored_3);
		}
	}
}

typedef volatile struct
{
	uint32_t screen_x;
	uint32_t screen_y;
	uint32_t at_8;
	uint32_t entity;    /* Entity * */
	union { uint32_t u; float f; } at_10;
	uint32_t at_14[2];
	uint32_t reticle_count;
	uint32_t i;
	uint32_t at_24;
	uint32_t object_position;
	float at_2C;
	uint32_t at_30;
	uint32_t at_34;
	union { uint32_t u; float f; } at_38;
	uint32_t position_z;
	float screen_position_x;
	uint32_t screen_position_y;
	float screen_position_z;
} PickupReticleElement_DrawVisibleReticles_Locals;

/* Scans GameObjects in family 6, keeps those with clear line of sight via EntityLineOfSightClear,
   projects them with CameraProjectToScreen, and draws their reticles with
   PickupReticleElement_DrawTargetReticle. */
void PickupReticleElement_DrawVisibleReticles(uint32_t element, uint32_t time)
{
	PickupReticleElement_DrawVisibleReticles_Locals *local = NULL;
	bool L_0E9EA6 = false;
	uint32_t carry = 0;
	uint32_t alive = 0, camera = 0, draw_pulse = 0, ebx = 0, entity = 0, entity_handle = 0, extra_reach = 0, flag_state = 0, flags = 0, frame = 0, game_object_family = 0, game_object_family_2 = 0, grab_reach = 0, handle = 0, i = 0, ignored = 0, ignored_2 = 0, last_handle = 0, line_clear = 0, object = 0, object_count = 0, object_count_2 = 0, object_position = 0, object_position_2 = 0, pickup_reticle_element = 0, pickup_reticle_target_index = 0, player = 0, player_2 = 0, player_3 = 0, player_entity = 0, player_handle = 0, player_handle_2 = 0, position_z = 0, reticle_count = 0, screen_x = 0, screen_y = 0, target = 0, target_2 = 0, time_2 = 0, type_count = 0, type_count_2 = 0, type_index = 0, type_index_2 = 0, type_list = 0, type_list_2 = 0, type_offset = 0;
	uint32_t stack = 0, time_4 = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (PickupReticleElement_DrawVisibleReticles_Locals *)XBOX_PTR(frame);
	time_4 = time;
	pickup_reticle_element = element;
	ebx = 0u;
	player_handle = PickupReticleElement_player_handle(pickup_reticle_element);
	local->reticle_count = 0u;
	ObjectHandleIsAlive(player_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
	if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		stack = player;
	}
	else
		stack = GameObjectLastObject;
	if (stack == ebx)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
	if (player_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	last_handle = GameObjectLastHandle;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
		if (player_handle_2 != last_handle)
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		local->entity = entity;
	}
	else
		local->entity = GameObjectLastObject;
	if (local->entity == ebx)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	time_2 = time;
	t1 = PickupReticleNextBuildTime;
	local->at_10.u = ebx;
	if (t1 <= time_2)
	{
		local->at_30 = time_2;
		f0 = (double)(int32_t)local->at_30;
		x86_rep_stos32(PickupReticleTargets_VA, 0u, 0x28u);
		if ((int32_t)time_2 < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		last_handle = GameObjectLastHandle;
		PickupReticleNextBuildTime = x87_ftol(x87_round(f0 + 16.5));
		player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
		if (player_handle_2 != last_handle)
		{
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
			player_2 = player;
		}
		else
			player_2 = GameObjectLastObject;
		if (player_2 != ebx)
		{
			game_object_family = GameObjectFamilies(6);
			t2 = GameObjectFamily_type_count(game_object_family);
			local->at_14[0] = ebx;
			if ((int32_t)ebx < (int32_t)t2)
			{
				local->at_8 = 0x10u;
				for (;;)
				{
					type_list_2 = MEM32(local->at_8 + game_object_family);
					if (type_list_2 == 0u)
						L_0E9EA6 = true;
					else
					{
						object_count_2 = MEM32(type_list_2 + 0x28u);
						i = 0u;
						local->at_24 = object_count_2;
						if ((int32_t)object_count_2 <= 0)
						{
							type_count_2 = GameObjectFamily_type_count(game_object_family);
							type_offset = local->at_8 + 4u;
							type_index_2 = local->at_14[0] + 1u;
							local->at_14[0] = type_index_2;
							local->at_8 = type_offset;
							if ((int32_t)type_index_2 < (int32_t)type_count_2)
								continue;
							break;
						}
						for (;;)
						{
							handle = MEM32((MEM32(type_list_2) + 0x1Cu) * i + MEM32(type_list_2 + 0x24u));
							if ((int32_t)(handle & 0x7F800000u) > 0)
							{
								if (handle != GameObjectLastHandle)
									GameObjectFromHandle(handle, &target, &ignored, &ignored_2);
								else
									target = GameObjectLastObject;
								EntityLineOfSightClear(target + 0xCu, PlayerView_camera(Player_view_VA(player_2)), handle, Player_entity_handle(player_2), 0x459C4000u, 0x1FFFDu, &line_clear, &i, &handle);
								if (line_clear != 0u)
								{
									pickup_reticle_target_index = local->at_10.u;
									PickupReticleTargets(pickup_reticle_target_index) = handle;
									pickup_reticle_target_index++;
									local->at_10.u = pickup_reticle_target_index;
									if ((int32_t)pickup_reticle_target_index >= 0x28)
										break;
								}
								object_count_2 = local->at_24;
							}
							i++;
							if ((int32_t)i < (int32_t)object_count_2)
								continue;
							game_object_family = GameObjectFamilies(6);
							L_0E9EA6 = true;
							break;
						}
						if (!L_0E9EA6)
							break;
					}
					if (L_0E9EA6)
					{
						L_0E9EA6 = false;
						type_count_2 = GameObjectFamily_type_count(game_object_family);
						type_offset = local->at_8 + 4u;
						type_index_2 = local->at_14[0] + 1u;
						local->at_14[0] = type_index_2;
						local->at_8 = type_offset;
						if ((int32_t)type_index_2 < (int32_t)type_count_2)
							continue;
						break;
					}
				}
			}
		}
	}
	entity_handle = MEM32(stack + 0x44u);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &player_entity, &ignored, &ignored_2);
	else
		player_entity = GameObjectLastObject;
	game_object_family_2 = GameObjectFamilies(6);
	local->at_14[0] = player_entity;
	type_count = GameObjectFamily_type_count(game_object_family_2);
	local->at_14[1] = 0xFA00FF00u;
	local->at_24 = 0u;
	if ((int32_t)type_count <= 0)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	local->at_8 = 0x10u;
	do
	{
		type_list = MEM32(local->at_8 + game_object_family_2);
		if (type_list != 0u)
		{
			object_count = MEM32(type_list + 0x28u);
			i = 0u;
			local->at_30 = object_count;
			local->i = 0u;
			if ((int32_t)object_count > 0)
			{
				do
				{
					handle = MEM32((MEM32(type_list) + 0x1Cu) * i + MEM32(type_list + 0x24u));
					if ((int32_t)(handle & 0x7F800000u) > 0)
					{
						if (handle != GameObjectLastHandle)
						{
							GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
							target_2 = object;
						}
						else
							target_2 = GameObjectLastObject;
						if ((handle & 0x3F800u) == 0x1800u)
							local->at_14[1] = 0xFAFF0000u;
						flags = vcSceneObjectGetFlags(MEM32(target_2 + 0x54u));
						if ((flags & 4u) == 0u)
						{
							pickup_reticle_target_index = 0u;
							for (;;)
							{
								if (PickupReticleTargets(pickup_reticle_target_index) != handle)
								{
									pickup_reticle_target_index++;
									if ((int32_t)pickup_reticle_target_index >= 0x28)
										break;
									continue;
								}
								if (pickup_reticle_target_index == 0xFFFFFFFFu)
									break;
								object_position = target_2 + 0xCu;
								local->at_10.u = MEM32(stack + 0x50u);
								local->object_position = object_position;
								object_position_2 = local->object_position;
								camera = local->at_10.u;
								f0 = x87_round(FLOAT_AT(object_position_2) - FLOAT_AT(camera));
								f1 = x87_round(FLOAT_AT(object_position_2 + 4u) - FLOAT_AT(camera + 4u));
								f2 = x87_round(FLOAT_AT(object_position_2 + 8u) - FLOAT_AT(camera + 8u));
								local->at_2C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
								if ((double)local->at_2C <= 1e+03 && (MEM8(target_2 + 8u) & 2u) == 0u)
								{
									flags = vcSceneObjectGetFlags(MEM32(target_2 + 0x54u));
									if ((flags & 4u) == 0u)
									{
										local->at_34 = MEM32(object_position);
										local->at_38.u = MEM32(target_2 + 0x10u);
										position_z = MEM32(target_2 + 0x14u);
										local->at_38.f = (float)x87_round(x87_float(local->at_38.u) + 0.5);
										local->position_z = position_z;
										CameraProjectToScreen(MEM32(stack + 0x50u), frame + 0x34u, frame, frame + 4u);
										screen_x = local->screen_x;
										if ((int32_t)screen_x >= 0)
										{
											camera = MEM32(stack + 0x50u);
											if ((int32_t)screen_x < (int32_t)MEM32(camera + 0x2C8u))
											{
												screen_y = local->screen_y;
												if ((int32_t)screen_y >= 0 && (int32_t)screen_y < (int32_t)MEM32(camera + 0x2CCu))
												{
													grab_reach = MEM32(MEM32(local->at_14[0] + 0x2C8u) + 0x18u);
													local->screen_position_x = (float)(double)(int32_t)local->screen_x;
													f0 = (double)(int32_t)local->screen_y;
													local->screen_position_y = 0u;
													local->screen_position_z = (float)f0;
													f0 = -2.0;
													if (grab_reach != 0u)
														f0 = x87_round(FLOAT_AT(grab_reach) - 2.0);
													extra_reach = MEM32(MEM32(target_2) + 4u);
													if (extra_reach == 0u)
														f0 = x87_round(f0 + 75.0);
													else
														f0 = x87_round(f0 + FLOAT_AT(extra_reach));
													player_3 = stack;
													local->at_10.f = (float)f0;
													flag_state = GameObjectGetFlagState(Player_entity_handle(player_3));
													reticle_count = local->reticle_count;
													flag_state--;
													carry = flag_state != 0u;
													flag_state = 0u - flag_state;
													draw_pulse = flag_state - flag_state - carry + 1u;
													camera = PlayerView_camera(Player_view_VA(player_3));
													PickupReticleElement_DrawTargetReticle(local->entity, local->at_14[1], camera, frame + 0x34u, frame + 0x40u, reticle_count, time_4, local->at_10.u, draw_pulse);
													reticle_count++;
													local->reticle_count = reticle_count;
													if ((int32_t)reticle_count >= 0x28)
													{
														g_esp = g_esp + 0x4Cu;
														return;
													}
												}
											}
										}
									}
								}
								i = local->i;
								break;
							}
						}
					}
					object_count = local->at_30;
					i++;
					local->i = i;
				} while ((int32_t)i < (int32_t)object_count);
				game_object_family_2 = GameObjectFamilies(6);
			}
		}
		type_count_2 = GameObjectFamily_type_count(game_object_family_2);
		type_offset = local->at_8 + 4u;
		type_index = local->at_24 + 1u;
		local->at_24 = type_index;
		local->at_8 = type_offset;
	} while ((int32_t)type_index < (int32_t)type_count_2);
	g_esp = g_esp + 0x4Cu;
}

/* The PickupReticleElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PickupReticleElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0;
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
		if (id == 0x2EE2u)
		{
			PickupReticleElement_DrawVisibleReticles(object_2, time);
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
void IncomingMissileElement_Draw(uint32_t time, uint32_t element)
{
	uint32_t zero = 0;
	uint32_t entity = 0, entity_2 = 0, flash_time = 0, flash_time_2 = 0, formatted_text = 0, ignored = 0, ignored_2 = 0, last_handle = 0, missile_slot = 0, next_alpha = 0, player = 0, player_handle = 0, text_colour = 0, time_2 = 0;
	uint32_t formatted_text_2 = 0, text_colour_2 = 0;
	float stack = 0, y = 0;
	double ignored64 = 0, text_width = 0;

	time_2 = time;
	player_handle = IncomingMissileElement_player_handle(element);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	last_handle = GameObjectLastHandle;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = IncomingMissileElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
		return;
	if (IncomingMissileElement_showing(element) != 0u)
	{
		ignored64 = vcTextSetSize(0x41600000u);
		vcFormatClear();
		x86_call(vcFormat_entry, 0x000EA308u, 1, IncomingMissileText_VA);
		formatted_text = vcFormatLast();
		formatted_text_2 = formatted_text;
		text_colour = ((uint32_t)IncomingMissileElement_alpha(element) << 24) | 0xFF0000u;
		text_colour_2 = text_colour;
		y = (float)x87_round((double)(int32_t)ScreenElement_rect(element)[1] + 1e+01);
		stack = (float)(double)(int32_t)ScreenElement_rect(element)[2];
		formatted_text = vcFormatLast();
		text_width = vcTextWidth(formatted_text);
		vcTextDraw(float_to_bits((float)x87_round(x87_round(stack - text_width) - 1e+01)), float_to_bits(y), text_colour_2, formatted_text_2);
		if (IncomingMissileElement_flash_time(element) < time_2)
		{
			next_alpha = IncomingMissileElement_alpha(element) + 0x20u;
			IncomingMissileElement_flash_time(element) = time_2 + 0xAu;
			IncomingMissileElement_alpha(element) = x86_srem64((uint32_t)((int32_t)next_alpha >> 31), next_alpha, 0xFFu);
		}
	}
	player_handle = IncomingMissileElement_player_handle(element);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	missile_slot = EntityOldestIncomingMissileSlot(Player_entity_handle(player), entity_2);
	zero = missile_slot + 1u == 0u;
	flash_time_2 = zero == 0u;
	flash_time = flash_time_2;
	IncomingMissileElement_showing(element) = flash_time;
	if (flash_time == 0u)
	{
		IncomingMissileElement_alpha(element) = 0xFF;
		IncomingMissileElement_flash_time(element) = flash_time_2;
	}
}

/* The IncomingMissileElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t IncomingMissileElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, incoming_missile_element = 0, screen_element_start = 0, sender = 0;
	uint32_t time_3 = 0, object_2 = 0;

	object_2 = object;
	time_3 = time;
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
	incoming_missile_element = object_2;
	IncomingMissileElement_player_handle(incoming_missile_element) = ScreenElementStart_own(screen_element_start);
	IncomingMissileElement_showing(incoming_missile_element) = 0u;
	IncomingMissileElement_alpha(incoming_missile_element) = 0xFF;
	IncomingMissileElement_flash_time(incoming_missile_element) = time_3;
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0;

	player_handle = ItemHeldElement_player_handle(element_object);
	last_handle = GameObjectLastHandle;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) == last_handle)
	{
		eax = player_2;
		if (eax != 0u && MEM32(eax + 0x190u) != 0u)
			QuadDrawClipped(ItemHeldPowerUpLogoSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
		return;
	}
	player_handle_3 = ItemHeldElement_player_handle(element_object);
	if (player_handle_3 != last_handle)
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
	else
		player = player_2;
	GameObjectFromHandle(Player_entity_handle(player), &eax, &ignored, &ignored_2);
	if (eax != 0u && MEM32(eax + 0x190u) != 0u)
		QuadDrawClipped(ItemHeldPowerUpLogoSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), &ignored_3, &ignored, &ignored_2);
}

/* The ItemHeldElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ItemHeldElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
	MEM32(object_2 + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The ItemHeldElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ItemHeldElement_Startup(void)
{
	uint32_t frame = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HudLogoPuTgaText_VA);
	vcSprite_texture(ItemHeldPowerUpLogoSprite_VA) = texture;
	was_set = vcRectSet(frame, 0u, 0u, 0x1Fu, 0x1Fu);
	was_set = UiElementSetBoundsFromObject(was_set, ItemHeldPowerUpLogoSprite_VA, vcSprite_texture(ItemHeldPowerUpLogoSprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The ItemHeldElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ItemHeldElement_Shutdown(void)
{
	uint32_t result = 0;

	result = vcSprite_texture(ItemHeldPowerUpLogoSprite_VA);
	g_eax = result;
	result = vcObjectRelease(result);
	return result;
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
void HudGaugeDraw(uint32_t time, uint32_t element)
{
	uint32_t drain_time = 0, eax = 0, edi = 0, enemy_target_category_sprite_index = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_3 = 0, frame = 0, gauge_entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0, time_2 = 0;
	uint32_t stack_1C = 0;
	float stack = 0, stack_18 = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, shown_hp = 0, t1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	last_handle = GameObjectLastHandle;
	time_2 = time;
	player_handle = EnemyTargetElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = player;
		player = GameObjectLastObject;
	}
	else
	{
		player = GameObjectLastObject;
		player_2 = player;
	}
	if (Player_entity_handle(player_2) != last_handle)
	{
		player_handle_3 = EnemyTargetElement_player_handle(element);
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		GameObjectFromHandle(Player_entity_handle(player), &entity_2, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		gauge_entity = entity_2;
	}
	else
		gauge_entity = player;
	if (gauge_entity == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	player_handle_3 = EnemyTargetElement_player_handle(element);
	if (player_handle_3 != last_handle)
		GameObjectFromHandle(player_handle_3, &ignored_3, &ignored, &ignored_2);
	entity_handle = ObjectGetTargetHandle(gauge_entity);
	entity_handle_3 = entity_handle;
	if (entity_handle_3 == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (entity_handle_3 != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle_3, &entity_2, &ignored, &ignored_2);
		entity = entity_2;
	}
	else
		entity = GameObjectLastObject;
	stack_20 = (float)x87_round((double)vcSprite_width(EnemyTargetFrameBodySprite_VA) + 45.0);
	EnemyTargetElement_gauge_height(element) = stack_20;
	f0 = x87_round(x87_round((double)Entity_hit_points(entity) / FLOAT_AT(EntitySpec_hit_points(Entity_spec(entity)))) * stack_20);
	stack_1C = float_to_bits((float)f0);
	if (!(f0 >= 44.0))
	{
		f0 = x87_float(stack_1C);
		stack_18 = 0.0f;
	}
	else
	{
		f0 = 44.0;
		t1 = x87_float(stack_1C);
		f1 = x87_round(stack_20 - 44.0);
		if (!(t1 < stack_20))
			stack_18 = (float)f1;
		else
			stack_18 = (float)x87_round(x87_round(x87_round(x87_float(stack_1C) - 44.0) / f1) * f1);
	}
	if ((double)EnemyTargetElement_shown_hp(element) != (double)Entity_hit_points(entity))
	{
		drain_time = EnemyTargetElement_drain_time(element);
		if (drain_time != 0u)
		{
			if (drain_time <= time_2)
			{
				shown_hp = x87_round((double)EnemyTargetElement_shown_hp(element) - 2e+01);
				EnemyTargetElement_shown_hp(element) = (float)shown_hp;
				if (shown_hp <= (double)Entity_hit_points(entity))
				{
					EnemyTargetElement_shown_hp(element) = Entity_hit_points(entity);
					EnemyTargetElement_drain_time(element) = 0u;
				}
			}
		}
		else
			EnemyTargetElement_drain_time(element) = time_2 + 0x63u;
	}
	f1 = x87_round(x87_round((double)EnemyTargetElement_shown_hp(element) / FLOAT_AT(EntitySpec_hit_points(Entity_spec(entity)))) * (double)EnemyTargetElement_gauge_height(element));
	if (!(f1 >= 44.0))
		stack_1C = float_to_bits((float)f1);
	else
		stack_1C = 0x42300000u;
	f0 = (double)(int32_t)x87_ftol(f0);
	stack = (float)f0;
	if (f0 < 44.0 || (double)vcSprite_height(EnemyTargetFillBodySprite_VA) < 44.0)
	{
		vcRectSet(frame, 0xDu, 0xC6u - x87_ftol(stack), 0x1Du, 0xC6u);
		UiElementSetBoundsFromObject(ignored_3, EnemyTargetFillBodySprite_VA, vcSprite_texture(EnemyTargetFillBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(EnemyTargetFillBodySprite_VA, (((((LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu) | (EnemyTargetAlphaScratch(1) << 8)) << 8) | (EnemyTargetZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu));
	}
	f0 = (double)(int32_t)x87_ftol(x87_float(stack_1C));
	if (f0 < 44.0 || (double)vcSprite_height(EnemyTargetLagBodySprite_VA) < 44.0)
	{
		vcRectSet(frame, 0xDu, 0xC6u - x87_ftol(f0), 0x1Du, 0xC6u);
		UiElementSetBoundsFromObject(ignored_3, EnemyTargetLagBodySprite_VA, vcSprite_texture(EnemyTargetLagBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(EnemyTargetLagBodySprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	}
	eax = entity_handle_3;
	eax = EntityHandleGetCategory(eax);
	enemy_target_category_sprite_index = eax;
	if ((int32_t)enemy_target_category_sprite_index >= 0)
	{
		QuadDrawClipped(EnemyTargetBackPanelSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 5.0)), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[1] + 0xAu)), &ignored_3, &ignored, &ignored_2);
		QuadDrawClipped(EnemyTargetCategoryPanelSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 19.0)), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[1] + 6u)), &ignored_3, &ignored, &ignored_2);
		QuadDrawClipped(EnemyTargetCategorySprites(enemy_target_category_sprite_index), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 13.0) - 3.0)), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[1] + 6u)), &ignored_3, &ignored, &ignored_2);
	}
	stack_20 = (float)(double)(int32_t)(ScreenElement_rect(element)[1] + 0x11u);
	edi = float_to_bits(stack_20);
	QuadDrawClipped(EnemyTargetFrameBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)(ScreenElement_rect(element)[0] + 0x40u) - 2.0)), edi, &ignored_3, &ignored, &ignored_2);
	stack_1C = float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[0] + 0x6Bu));
	vcSprite_height(EnemyTargetFrameStretchSprite_VA) = (float)x87_round((double)EnemyTargetElement_gauge_height(element) - 44.0);
	QuadDrawRotated(EnemyTargetFrameStretchSprite_VA, float_to_bits((float)x87_round((double)vcSprite_width(EnemyTargetFrameBodySprite_VA) + x87_float(stack_1C))), edi, 0x42B40000u, &ignored_3, &ignored);
	QuadDrawRotated(EnemyTargetFrameCapSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_round((double)vcSprite_height(EnemyTargetFrameStretchSprite_VA) + (double)vcSprite_width(EnemyTargetFrameBodySprite_VA)) + x87_float(stack_1C)) - 44.0) - 14.0) + 14.5)), edi, 0x42B40000u, &ignored_3, &ignored);
	stack_20 = (float)x87_round(stack_20 + 1.0);
	QuadDrawRotated(EnemyTargetFillBodySprite_VA, float_to_bits((float)x87_round(x87_float(stack_1C) - x87_round(44.0 - (double)vcSprite_height(EnemyTargetFillBodySprite_VA)))), float_to_bits(stack_20), 0x42B40000u, &ignored_3, &ignored);
	f0 = x87_round(x87_round((double)vcSprite_width(EnemyTargetFillStretchSprite_VA) + stack_20) + 1.0);
	vcSprite_height(EnemyTargetFillStretchSprite_VA) = stack_18;
	QuadDrawRotated(EnemyTargetFillStretchSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_float(stack_1C) + stack) - 44.0) - 14.0) + 11.5)), float_to_bits((float)f0), 0xC2B40000u, &ignored_3, &ignored);
	g_esp = g_esp + 0x10u;
}

/* The EnemyTargetElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EnemyTargetElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t enemy_target_element = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
	enemy_target_element = object_2;
	EnemyTargetElement_shown_hp(enemy_target_element) = 0.0f;
	EnemyTargetElement_drain_time(enemy_target_element) = 0u;
	EnemyTargetElement_player_handle(enemy_target_element) = ScreenElementStart_own(screen_element_start);
	EnemyTargetElement_gauge_height(enemy_target_element) = 0.0f;
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The EnemyTargetElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t EnemyTargetElement_Startup(void)
{
	uint8_t green = 0;
	uint32_t alpha = 0, color = 0, frame = 0, ignored = 0, red = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameBodySprite_VA) = texture;
	vcRectSet(frame, 0x8Bu, 0x7Du, 0xB7u, 0x8Fu);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameBodySprite_VA, vcSprite_texture(EnemyTargetFrameBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameBodySprite_VA) + 0x3u);
	green = (uint8_t)EnemyTargetZeroColours(4);
	red = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = alpha;
	UiElementSetColor(EnemyTargetFrameBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameStretchSprite_VA) = texture;
	vcRectSet(frame, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameStretchSprite_VA, vcSprite_texture(EnemyTargetFrameStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameStretchSprite_VA) + 0x3u);
	green = (uint8_t)EnemyTargetZeroColours(4);
	red = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu);
	vcSprite_height(EnemyTargetFrameStretchSprite_VA) = 45.0;
	UiElementSetColor(EnemyTargetFrameStretchSprite_VA, color);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetFrameCapSprite_VA) = texture;
	vcRectSet(frame, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFrameCapSprite_VA, vcSprite_texture(EnemyTargetFrameCapSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameCapSprite_VA) + 0x3u);
	green = (uint8_t)EnemyTargetZeroColours(4);
	red = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = alpha;
	UiElementSetColor(EnemyTargetFrameCapSprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(EnemyTargetFillBodySprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x9Au, 0x1Du, 0xC6u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFillBodySprite_VA, vcSprite_texture(EnemyTargetFillBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillBodySprite_VA) + 0x3u);
	green = (uint8_t)EnemyTargetZeroColours(3);
	red = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = alpha;
	UiElementSetColor(EnemyTargetFillBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(EnemyTargetFillStretchSprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetFillStretchSprite_VA, vcSprite_texture(EnemyTargetFillStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillStretchSprite_VA) + 0x3u);
	green = (uint8_t)EnemyTargetZeroColours(3);
	red = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu);
	vcSprite_height(EnemyTargetFillStretchSprite_VA) = 45.0;
	UiElementSetColor(EnemyTargetFillStretchSprite_VA, color);
	vcObjectCopyConstruct(EnemyTargetLagBodySprite_VA, EnemyTargetFillBodySprite_VA);
	UiElementSetColor(EnemyTargetLagBodySprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(EnemyTargetLagStretchSprite_VA, EnemyTargetFillStretchSprite_VA);
	UiElementSetColor(EnemyTargetLagStretchSprite_VA, (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu));
	texture = vcObjectGet(1u, HudPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetBackPanelSprite_VA) = texture;
	vcRectSet(frame, 0x9Du, 0x91u, 0xFEu, 0xC1u);
	UiElementSetBoundsFromObject(ignored, EnemyTargetBackPanelSprite_VA, vcSprite_texture(EnemyTargetBackPanelSprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HudPiecesTgaText_VA);
	vcSprite_texture(EnemyTargetCategoryPanelSprite_VA) = texture;
	vcRectSet(frame, 0xCFu, 0xC4u, 0xFDu, 0xFEu);
	UiElementSetBoundsFromObject(ignored, EnemyTargetCategoryPanelSprite_VA, vcSprite_texture(EnemyTargetCategoryPanelSprite_VA), frame, 0u, 0u);
	vcRectSet(frame, 0u, 0u, 0x3Fu, 0x3Fu);
	texture = vcObjectGet(1u, HUDEnemyDsTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(3)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(3), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyDeTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(4)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(4), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyZTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(5)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(5), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyVTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(6)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(6), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyGhmtTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(7)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(7), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyGlmtTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(8)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(8), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyGltTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(9)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(9), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyMpaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(10)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(10), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyRpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(11)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(11), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyTTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(12)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(12), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyHapTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(13)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(13), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyLapTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(14)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(14), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemySpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(15)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(15), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyBpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(1)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(1), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyFpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(2)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(2), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyOpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(0)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites_VA, texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyCTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(16)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(16), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyMTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(17)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(17), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyZwsaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(18)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(18), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyZwhaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(19)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(19), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyZwlaTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(20)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(20), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyZsTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(21)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(21), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HudEnemyShpTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(22)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(22), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyNTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(23)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(23), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyGTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(24)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(24), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemyHTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(25)) = texture;
	UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(25), texture, frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDEnemySTgaText_VA);
	vcSprite_texture(EnemyTargetCategorySprites(26)) = texture;
	texture = UiElementSetBoundsFromObject(texture, EnemyTargetCategorySprites(26), texture, frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return texture;
}

/* The EnemyTargetElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t EnemyTargetElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0, sprite = 0;

	vcObjectReleaseField(EnemyTargetFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetLagStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetBackPanelSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(EnemyTargetCategoryPanelSprite_VA, &ignored, &ignored_2);
	sprite = EnemyTargetCategorySprites_VA;
	do
	{
		vcObjectReleaseField(sprite, &references, &ignored_2);
		sprite += 0x3Cu;
	} while ((int32_t)sprite < 0x223D84);
	return references;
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
void HealthBarInit(uint32_t handle, uint32_t element_start, uint32_t element, uint32_t entry)
{
	uint32_t entity = 0, entity_spec = 0, game_object_entry = 0, hit_points_ptr = 0, ignored = 0, ignored_3 = 0, last_handle = 0, last_object = 0, own_handle = 0, own_handle_2 = 0, player = 0, player_handle = 0, screen_element_start = 0;

	game_object_entry = entry;
	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	HealthBarElement_shown_hp(element) = 0.0f;
	HealthBarElement_drain_time(element) = 0u;
	own_handle_2 = ScreenElementStart_own(screen_element_start);
	HealthBarElement_player_handle(element) = own_handle_2;
	own_handle = own_handle_2;
	HealthBarElement_bar_height(element) = (float)x87_round((double)vcSprite_height(HealthBarFrameBodySprite_VA) + 75.0);
	last_handle = GameObjectLastHandle;
	if (own_handle != last_handle)
	{
		GameObjectFromHandle(own_handle, &player, &ignored, &ignored_3);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
	{
		last_object = GameObjectLastObject;
		player = last_object;
	}
	if (MEM32(player + 0x44u) != last_handle)
	{
		player_handle = HealthBarElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_3);
		else
			player = last_object;
		GameObjectFromHandle(MEM32(player + 0x44u), &entity, &ignored, &ignored_3);
	}
	else
		entity = last_object;
	if (entity != 0u)
	{
		entity_spec = MEM32(entity);
		if (entity_spec != 0u)
		{
			hit_points_ptr = MEM32(entity_spec);
			if (hit_points_ptr != 0u && FLOAT_AT(hit_points_ptr) > 2.5e+04)
				HealthBarElement_bar_height(element) = (float)x87_round(x87_round(x87_round(FLOAT_AT(hit_points_ptr) * 4e-05f) * 75.0) + (double)vcSprite_height(HealthBarFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Resolves the element's tracked object (and its parent at +0x44) through GameObjectFromHandle, clamps
   the object's value to 95-pixel bar segments, and draws the two gauge rectangles with vcRectSet,
   QuadDrawClipped, UiElementSetBoundsFromObject and UiElementSetColor, using Players(1) to reset the
   full width. */
void HealthBarDraw(uint32_t time, uint32_t element)
{
	uint32_t drain_time = 0, entity = 0, entity_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, player = 0, player_2 = 0, player_handle = 0, time_2 = 0;
	float stack = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, shown_hp = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	last_handle = GameObjectLastHandle;
	time_2 = time;
	player_handle = HealthBarElement_player_handle(element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = HealthBarElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity_2, &ignored, &ignored_2);
		entity = entity_2;
	}
	else
		entity = player_2;
	if (entity == 0u || FLOAT_AT(entity + 0x17Cu) > 0.0f)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (!(FLOAT_AT(entity + 0x174u) < 0.0f))
		stack_24 = MEMF(entity + 0x174u);
	else
		stack_24 = 0.0f;
	if (Players(1) != 0u)
		HealthBarElement_bar_height(element) = (float)x87_round((double)vcSprite_height(HealthBarFrameBodySprite_VA) + 75.0);
	f0 = x87_round(x87_round(stack_24 / FLOAT_AT(MEM32(MEM32(entity)))) * (double)HealthBarElement_bar_height(element));
	stack_20 = (float)f0;
	if (!(f0 >= 95.0))
	{
		f0 = stack_20;
		stack = 0.0f;
	}
	else
	{
		f0 = 95.0;
		t1 = stack_20;
		f1 = x87_round((double)HealthBarElement_bar_height(element) - 95.0);
		if (!(t1 < (double)HealthBarElement_bar_height(element)))
			stack = (float)f1;
		else
			stack = (float)x87_round(x87_round(x87_round(stack_20 - 95.0) / f1) * f1);
	}
	if ((double)HealthBarElement_shown_hp(element) != stack_24)
	{
		drain_time = HealthBarElement_drain_time(element);
		if (drain_time != 0u)
		{
			if (drain_time <= time_2)
			{
				shown_hp = x87_round((double)HealthBarElement_shown_hp(element) - 2e+01);
				HealthBarElement_shown_hp(element) = (float)shown_hp;
				if (stack_24 >= shown_hp)
				{
					HealthBarElement_shown_hp(element) = stack_24;
					HealthBarElement_drain_time(element) = 0u;
				}
			}
		}
		else
			HealthBarElement_drain_time(element) = time_2 + 0x63u;
	}
	f1 = x87_round(x87_round((double)HealthBarElement_shown_hp(element) / FLOAT_AT(MEM32(MEM32(entity)))) * (double)HealthBarElement_bar_height(element));
	if (!(f1 >= 95.0))
	{
		stack_24 = (float)f1;
		stack_20 = 0.0f;
	}
	else
	{
		stack_24 = 95.0;
		if (!(f1 < (double)HealthBarElement_bar_height(element)))
			stack_20 = (float)x87_round((double)HealthBarElement_bar_height(element) - 95.0);
		else
		{
			t2 = x87_round((double)HealthBarElement_bar_height(element) - 95.0);
			stack_20 = (float)x87_round(x87_round(x87_round(f1 - 95.0) / t2) * t2);
		}
	}
	f0 = (double)(int32_t)x87_ftol(f0);
	stack_1C = (float)f0;
	if (f0 < 95.0 || (double)vcSprite_height(HealthBarFillBodySprite_VA) < 95.0)
	{
		vcRectSet(frame, 0xDu, 0xF9u - x87_ftol(stack_1C), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, HealthBarFillBodySprite_VA, vcSprite_texture(HealthBarFillBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(HealthBarFillBodySprite_VA, (((((LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu) | (HealthBarAlphaScratch(1) << 8)) << 8) | (HealthBarZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu));
	}
	f0 = (double)(int32_t)x87_ftol(stack_24);
	stack_24 = (float)f0;
	if (f0 < 95.0 || (double)vcSprite_height(HealthBarLagBodySprite_VA) < 95.0)
	{
		vcRectSet(frame, 0xDu, 0xF9u - x87_ftol(stack_24), 0x1Du, 0xF9u);
		UiElementSetBoundsFromObject(ignored_3, HealthBarLagBodySprite_VA, vcSprite_texture(HealthBarLagBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(HealthBarLagBodySprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	}
	QuadDrawClipped(HealthBarFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(HealthBarFrameStretchSprite_VA) = (float)x87_round((double)HealthBarElement_bar_height(element) - 95.0);
	QuadDrawClipped(HealthBarFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu) - (double)vcSprite_height(HealthBarFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(HealthBarFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x5Fu) - (double)vcSprite_height(HealthBarFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(HealthBarLagBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_24)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(HealthBarLagStretchSprite_VA) = stack_20;
	QuadDrawClipped(HealthBarLagStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_24) - stack_20)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(HealthBarFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(HealthBarFillStretchSprite_VA) = stack;
	QuadDrawClipped(HealthBarFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 1.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C) - stack)), &ignored_3, &ignored, &ignored_2);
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
	uint8_t green = 0;
	uint32_t alpha = 0, color = 0, color_set = 0, frame = 0, ignored = 0, red = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameBodySprite_VA) = texture;
	vcRectSet(frame, 8u, 0x28u, 0x1Au, 0x87u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameBodySprite_VA, vcSprite_texture(HealthBarFrameBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameBodySprite_VA) + 0x3u);
	green = (uint8_t)HealthBarZeroColours(4);
	red = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = alpha;
	UiElementSetColor(HealthBarFrameBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameStretchSprite_VA) = texture;
	vcRectSet(frame, 8u, 0x10u, 0x16u, 0x18u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameStretchSprite_VA, vcSprite_texture(HealthBarFrameStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameStretchSprite_VA) + 0x3u);
	green = (uint8_t)HealthBarZeroColours(4);
	red = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu);
	vcSprite_height(HealthBarFrameStretchSprite_VA) = 75.0;
	UiElementSetColor(HealthBarFrameStretchSprite_VA, color);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(HealthBarFrameCapSprite_VA) = texture;
	vcRectSet(frame, 8u, 4u, 0x16u, 7u);
	UiElementSetBoundsFromObject(ignored, HealthBarFrameCapSprite_VA, vcSprite_texture(HealthBarFrameCapSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameCapSprite_VA) + 0x3u);
	green = (uint8_t)HealthBarZeroColours(4);
	red = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = alpha;
	UiElementSetColor(HealthBarFrameCapSprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(HealthBarFillBodySprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x9Au, 0x1Du, 0xF9u);
	UiElementSetBoundsFromObject(ignored, HealthBarFillBodySprite_VA, vcSprite_texture(HealthBarFillBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(HealthBarFillBodySprite_VA) + 0x3u);
	green = (uint8_t)HealthBarZeroColours(3);
	red = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = alpha;
	UiElementSetColor(HealthBarFillBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(HealthBarFillStretchSprite_VA) = texture;
	vcRectSet(frame, 0xDu, 0x10u, 0x18u, 0x93u);
	UiElementSetBoundsFromObject(ignored, HealthBarFillStretchSprite_VA, vcSprite_texture(HealthBarFillStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(HealthBarFillStretchSprite_VA) + 0x3u);
	green = (uint8_t)HealthBarZeroColours(3);
	red = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu);
	vcSprite_height(HealthBarFillStretchSprite_VA) = 75.0;
	UiElementSetColor(HealthBarFillStretchSprite_VA, color);
	vcObjectCopyConstruct(HealthBarLagBodySprite_VA, HealthBarFillBodySprite_VA);
	UiElementSetColor(HealthBarLagBodySprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	vcObjectCopyConstruct(HealthBarLagStretchSprite_VA, HealthBarFillStretchSprite_VA);
	color_set = UiElementSetColor(HealthBarLagStretchSprite_VA, (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu));
	g_esp = g_esp + 0x10u;
	return color_set;
}

/* The HealthBarElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HealthBarElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(HealthBarFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarLagBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(HealthBarLagStretchSprite_VA, &references, &ignored_2);
	return references;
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
void SniperChargeGaugeInit(uint32_t handle, uint32_t element_start, uint32_t entry, uint32_t element)
{
	uint32_t entity = 0, entity_spec = 0, gun_ammo_ptr = 0, ignored = 0, ignored_3 = 0, last_handle = 0, last_object = 0, own_handle = 0, own_handle_2 = 0, player = 0, player_handle = 0, screen_element_start = 0;

	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	own_handle_2 = ScreenElementStart_own(screen_element_start);
	SniperChargeGaugeElement_player_handle(element) = own_handle_2;
	own_handle = own_handle_2;
	SniperChargeGaugeElement_bar_height(element) = (float)x87_round((double)vcSprite_height(SniperChargeGaugeFrameBodySprite_VA) + 65.0);
	last_handle = GameObjectLastHandle;
	if (own_handle != last_handle)
	{
		GameObjectFromHandle(own_handle, &player, &ignored, &ignored_3);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
	{
		last_object = GameObjectLastObject;
		player = last_object;
	}
	if (MEM32(player + 0x44u) != last_handle)
	{
		player_handle = SniperChargeGaugeElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_3);
		else
			player = last_object;
		GameObjectFromHandle(MEM32(player + 0x44u), &entity, &ignored, &ignored_3);
	}
	else
		entity = last_object;
	if (entity != 0u)
	{
		entity_spec = MEM32(entity);
		if (entity_spec != 0u)
		{
			gun_ammo_ptr = MEM32(entity_spec + 8u);
			if (gun_ammo_ptr != 0u && FLOAT_AT(gun_ammo_ptr) > 5e+02)
				SniperChargeGaugeElement_bar_height(element) = (float)x87_round(x87_round(x87_round(FLOAT_AT(gun_ammo_ptr) * 0.002f) * 65.0) + (double)vcSprite_height(SniperChargeGaugeFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the game object from the handle at esi+0x28 (then the handle at its 0x44), computes two bar
   lengths from its 0xA8 and 0x188 values scaled by its vtable+8 scale and esi+0x2C and clamped to 65,
   and draws them at esi+4/esi+0x10 with vcRectSet, UiElementSetBoundsFromObject/UiElementSetColor and
   the globals set by QuadDrawClipped. */
void SniperChargeGaugeDraw(uint32_t element)
{
	uint32_t entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, object = 0, player = 0, player_handle = 0;
	uint32_t stack_24 = 0;
	float stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	player_handle = SniperChargeGaugeElement_player_handle(element);
	last_handle = GameObjectLastHandle;
	stack_24 = 0u;
	stack_20 = 0.0f;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		object = GameObjectLastObject;
	}
	else
	{
		object = GameObjectLastObject;
		player = object;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = SniperChargeGaugeElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = object;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		object = entity;
	}
	if (object == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	f0 = x87_round(1.0 / FLOAT_AT(MEM32(MEM32(object) + 8u)));
	stack = (float)f0;
	f0 = x87_round(x87_round(f0 * FLOAT_AT(object + 0xA8u)) * (double)SniperChargeGaugeElement_bar_height(element));
	stack_1C = (float)f0;
	if (!(f0 >= 65.0))
	{
		f0 = stack_1C;
		stack_18 = 0.0f;
	}
	else
	{
		f0 = 65.0;
		t1 = stack_1C;
		f1 = x87_round((double)SniperChargeGaugeElement_bar_height(element) - 65.0);
		if (!(t1 < (double)SniperChargeGaugeElement_bar_height(element)))
			stack_18 = (float)f1;
		else
			stack_18 = (float)x87_round(x87_round(x87_round(stack_1C - 65.0) / f1) * f1);
	}
	if (FLOAT_AT(object + 0x188u) > 0.0f)
	{
		f1 = x87_round(x87_round(stack * FLOAT_AT(object + 0x188u)) * (double)SniperChargeGaugeElement_bar_height(element));
		if (!(f1 >= 65.0))
		{
			stack_24 = float_to_bits((float)f1);
			stack_20 = 0.0f;
		}
		else
		{
			stack_24 = 0x42820000u;
			if (!(f1 < (double)SniperChargeGaugeElement_bar_height(element)))
				stack_20 = (float)x87_round((double)SniperChargeGaugeElement_bar_height(element) - 65.0);
			else
			{
				t2 = x87_round((double)SniperChargeGaugeElement_bar_height(element) - 65.0);
				stack_20 = (float)x87_round(x87_round(x87_round(f1 - 65.0) / t2) * t2);
			}
		}
	}
	f0 = (double)(int32_t)x87_ftol(f0);
	stack_1C = (float)f0;
	if (f0 < 65.0 || (double)vcSprite_height(SniperChargeGaugeChargeBodySprite_VA) < 65.0)
	{
		vcRectSet(frame, 0x26u, 0xD7u - x87_ftol(stack_1C), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, SniperChargeGaugeChargeBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(SniperChargeGaugeChargeBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu));
	}
	f0 = (double)(int32_t)x87_ftol(x87_float(stack_24));
	stack_24 = float_to_bits((float)f0);
	if (f0 < 65.0 || (double)vcSprite_height(SniperChargeGaugeAmmoBodySprite_VA) < 65.0)
	{
		vcRectSet(frame, 0x26u, 0xD7u - x87_ftol(x87_float(stack_24)), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, SniperChargeGaugeAmmoBodySprite_VA, vcSprite_texture(SniperChargeGaugeAmmoBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(SniperChargeGaugeAmmoBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu));
	}
	QuadDrawClipped(SniperChargeGaugeFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA) = (float)x87_round((double)SniperChargeGaugeElement_bar_height(element) - 65.0);
	QuadDrawClipped(SniperChargeGaugeFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u) - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(SniperChargeGaugeFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u) - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(SniperChargeGaugeChargeBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(SniperChargeGaugeChargeStretchSprite_VA) = stack_18;
	QuadDrawClipped(SniperChargeGaugeChargeStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C) - stack_18)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(SniperChargeGaugeAmmoBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - x87_float(stack_24))), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(SniperChargeGaugeAmmoStretchSprite_VA) = stack_20;
	QuadDrawClipped(SniperChargeGaugeAmmoStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - x87_float(stack_24)) - stack_20)), &ignored_3, &ignored, &ignored_2);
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
	uint8_t blue = 0, green = 0;
	uint32_t alpha = 0, color = 0, color_set = 0, frame = 0, ignored = 0, red = 0, red_2 = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA) = texture;
	vcRectSet(frame, 0x1Eu, 0x28u, 0x2Eu, 0x69u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameBodySprite_VA, vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameBodySprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	red_2 = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = alpha;
	UiElementSetColor(SniperChargeGaugeFrameBodySprite_VA, ((((red_2 | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu));
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA) = texture;
	vcRectSet(frame, 0x18u, 0x10u, 0x28u, 0x18u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameStretchSprite_VA, vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameStretchSprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	red_2 = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = alpha;
	color = ((((red_2 | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu);
	vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA) = 65.0;
	UiElementSetColor(SniperChargeGaugeFrameStretchSprite_VA, color);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA) = texture;
	vcRectSet(frame, 0x18u, 4u, 0x28u, 7u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeFrameCapSprite_VA, vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameCapSprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	red_2 = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = alpha;
	UiElementSetColor(SniperChargeGaugeFrameCapSprite_VA, ((((red_2 | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA) = texture;
	vcRectSet(frame, 0x26u, 0x96u, 0x32u, 0xD7u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeChargeBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeBodySprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(1));
	red_2 = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = alpha;
	UiElementSetColor(SniperChargeGaugeChargeBodySprite_VA, ((((red_2 | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu));
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeAmmoBodySprite_VA, vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA), frame, 0u, 0u);
	UiElementSetColor(SniperChargeGaugeAmmoBodySprite_VA, (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA) = texture;
	vcRectSet(frame, 0x26u, 0x10u, 0x32u, 0x93u);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeChargeStretchSprite_VA, vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeStretchSprite_VA) + 0x3u);
	blue = (uint8_t)HudColourBGR_blue(SniperChargeGaugeColours(1));
	red = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (blue & 0xFFu);
	vcSprite_height(SniperChargeGaugeChargeStretchSprite_VA) = 65.0;
	UiElementSetColor(SniperChargeGaugeChargeStretchSprite_VA, color);
	UiElementSetBoundsFromObject(ignored, SniperChargeGaugeAmmoStretchSprite_VA, vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA), frame, 0u, 0u);
	color = (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu);
	vcSprite_height(SniperChargeGaugeAmmoStretchSprite_VA) = 65.0;
	color_set = UiElementSetColor(SniperChargeGaugeAmmoStretchSprite_VA, color);
	g_esp = g_esp + 0x10u;
	return color_set;
}

/* The SniperChargeGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SniperChargeGaugeElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(SniperChargeGaugeChargeBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeChargeStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeFrameCapSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeAmmoBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(SniperChargeGaugeAmmoStretchSprite_VA, &references, &ignored_2);
	return references;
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
void GunAmmoGaugeElementInit(uint32_t handle, uint32_t element_start, uint32_t entry, uint32_t element)
{
	uint32_t entity = 0, entity_spec = 0, gun_ammo_ptr = 0, ignored = 0, ignored_3 = 0, last_handle = 0, last_object = 0, own_handle = 0, own_handle_2 = 0, player = 0, player_handle = 0, screen_element_start = 0;

	screen_element_start = element_start;
	ScreenElementInitialize(handle, screen_element_start, 0u);
	own_handle_2 = ScreenElementStart_own(screen_element_start);
	GunAmmoGaugeElement_player_handle(element) = own_handle_2;
	own_handle = own_handle_2;
	GunAmmoGaugeElement_bar_height(element) = (float)x87_round((double)vcSprite_height(GunAmmoGaugeFrameBodySprite_VA) + 65.0);
	last_handle = GameObjectLastHandle;
	if (own_handle != last_handle)
	{
		GameObjectFromHandle(own_handle, &player, &ignored, &ignored_3);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
	{
		last_object = GameObjectLastObject;
		player = last_object;
	}
	if (MEM32(player + 0x44u) != last_handle)
	{
		player_handle = GunAmmoGaugeElement_player_handle(element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_3);
		else
			player = last_object;
		GameObjectFromHandle(MEM32(player + 0x44u), &entity, &ignored, &ignored_3);
	}
	else
		entity = last_object;
	if (entity != 0u)
	{
		entity_spec = MEM32(entity);
		if (entity_spec != 0u)
		{
			gun_ammo_ptr = MEM32(entity_spec + 8u);
			if (gun_ammo_ptr != 0u && FLOAT_AT(gun_ammo_ptr) > 5e+02)
				GunAmmoGaugeElement_bar_height(element) = (float)x87_round(x87_round(x87_round(FLOAT_AT(gun_ammo_ptr) * 0.002f) * 65.0) + (double)vcSprite_height(GunAmmoGaugeFrameBodySprite_VA));
		}
	}
	GameObjectEntry_timer(entry) = -1;
}

/* Resolves the game object from the handle in esi+0x28 with GameObjectFromHandle, scales the object's
   FLOAT_AT(+0xA8) by FLOAT_AT(esi+0x2C), clamps it to 65, and lays out the gauge rectangles through
   vcRectSet and QuadDrawClipped (probably the HUD gauge for that object). */
void HudDrawObjectGauge(uint32_t element)
{
	uint32_t entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0;
	float stack = 0, stack_1C = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	player_handle = GunAmmoGaugeElement_player_handle(element);
	last_handle = GameObjectLastHandle;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle_3 = GunAmmoGaugeElement_player_handle(element);
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
	}
	else
		entity = player_2;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	f0 = x87_round(x87_round(FLOAT_AT(entity + 0xA8u) / FLOAT_AT(MEM32(MEM32(entity) + 8u))) * (double)GunAmmoGaugeElement_bar_height(element));
	stack_1C = (float)f0;
	if (!(f0 >= 65.0))
	{
		f0 = stack_1C;
		stack = 0.0f;
	}
	else
	{
		f0 = 65.0;
		t1 = stack_1C;
		f1 = x87_round((double)GunAmmoGaugeElement_bar_height(element) - 65.0);
		if (!(t1 < (double)GunAmmoGaugeElement_bar_height(element)))
			stack = (float)f1;
		else
			stack = (float)x87_round(x87_round(x87_round(stack_1C - 65.0) / f1) * f1);
	}
	f0 = (double)(int32_t)x87_ftol(f0);
	stack_1C = (float)f0;
	if (f0 < 65.0 || (double)vcSprite_height(GunAmmoGaugeFillBodySprite_VA) < 65.0)
	{
		vcRectSet(frame, 0x26u, 0xD7u - x87_ftol(stack_1C), 0x32u, 0xD7u);
		UiElementSetBoundsFromObject(ignored_3, GunAmmoGaugeFillBodySprite_VA, vcSprite_texture(GunAmmoGaugeFillBodySprite_VA), frame, 0u, 0u);
		UiElementSetColor(GunAmmoGaugeFillBodySprite_VA, (((((HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu) | (GunAmmoGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(GunAmmoGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu));
	}
	QuadDrawClipped(GunAmmoGaugeFrameBodySprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)(double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA) = (float)x87_round((double)GunAmmoGaugeElement_bar_height(element) - 65.0);
	QuadDrawClipped(GunAmmoGaugeFrameStretchSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u) - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA))), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(GunAmmoGaugeFrameCapSprite_VA, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element)[0]), float_to_bits((float)x87_round(x87_round((double)(int32_t)(ScreenElement_rect(element)[3] - 0x41u) - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA)) - 1.0)), &ignored_3, &ignored, &ignored_2);
	QuadDrawClipped(GunAmmoGaugeFillBodySprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C)), &ignored_3, &ignored, &ignored_2);
	vcSprite_height(GunAmmoGaugeFillStretchSprite_VA) = stack;
	QuadDrawClipped(GunAmmoGaugeFillStretchSprite_VA, float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element)[0] + 2.0)), float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(element)[3] - stack_1C) - stack)), &ignored_3, &ignored, &ignored_2);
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
	uint8_t green = 0;
	uint32_t alpha = 0, color = 0, color_set = 0, frame = 0, ignored = 0, red = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA) = texture;
	vcRectSet(frame, 0x1Eu, 0x28u, 0x2Eu, 0x69u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameBodySprite_VA, vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameBodySprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	red = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = alpha;
	UiElementSetColor(GunAmmoGaugeFrameBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu));
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA) = texture;
	vcRectSet(frame, 0x18u, 0x10u, 0x28u, 0x18u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameStretchSprite_VA, vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameStretchSprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	red = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu);
	vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA) = 65.0;
	UiElementSetColor(GunAmmoGaugeFrameStretchSprite_VA, color);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA) = texture;
	vcRectSet(frame, 0x18u, 4u, 0x28u, 7u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFrameCapSprite_VA, vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameCapSprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	red = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = alpha;
	UiElementSetColor(GunAmmoGaugeFrameCapSprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFillBodySprite_VA) = texture;
	vcRectSet(frame, 0x26u, 0x96u, 0x32u, 0xD7u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFillBodySprite_VA, vcSprite_texture(GunAmmoGaugeFillBodySprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillBodySprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	red = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = alpha;
	UiElementSetColor(GunAmmoGaugeFillBodySprite_VA, ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu));
	texture = vcObjectGet(1u, HudHealthBarTgaText_VA);
	vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA) = texture;
	vcRectSet(frame, 0x26u, 0x10u, 0x32u, 0x93u);
	UiElementSetBoundsFromObject(ignored, GunAmmoGaugeFillStretchSprite_VA, vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA), frame, 0u, 0u);
	alpha = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillStretchSprite_VA) + 0x3u);
	green = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	red = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = alpha;
	color = ((((red | (alpha << 8)) << 8) | (green & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu);
	vcSprite_height(GunAmmoGaugeFillStretchSprite_VA) = 65.0;
	color_set = UiElementSetColor(GunAmmoGaugeFillStretchSprite_VA, color);
	g_esp = g_esp + 0x10u;
	return color_set;
}

/* The GunAmmoGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunAmmoGaugeElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(GunAmmoGaugeFillBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFillStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameBodySprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameStretchSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(GunAmmoGaugeFrameCapSprite_VA, &references, &ignored_2);
	return references;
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
	uint16_t missile_count = 0;
	uint32_t controls = 0, entity = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, missile_count_element = 0, player = 0, player_2 = 0, player_handle = 0, slot_count = 0, slot_y = 0, sprite_x = 0, sprite_y = 0, vc_pad_offset = 0;
	uint32_t slot_count_2 = 0, stack_C = 0, stack = 0, stack_18 = 0, element_3 = 0;

	element_3 = element;
	last_handle = GameObjectLastHandle;
	missile_count_element = element;
	player_handle = MissileCountElement_player_handle(missile_count_element);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_2, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		stack_18 = player_2;
	}
	else
	{
		last_object = GameObjectLastObject;
		stack_18 = last_object;
	}
	player_handle = MissileCountElement_player_handle(missile_count_element);
	i = 0u;
	stack_C = 0u;
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_2, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player_2 = last_object;
	if (Player_entity_handle(player_2) != last_handle)
	{
		player_handle = MissileCountElement_player_handle(missile_count_element);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_2, &ignored, &ignored_2);
		else
			player_2 = last_object;
		GameObjectFromHandle(Player_entity_handle(player_2), &entity, &ignored, &ignored_2);
		last_object = entity;
	}
	if (last_object == i)
		return;
	slot_count = x87_ftol(FLOAT_AT(last_object + 0xB0u));
	missile_count = MEM16(last_object + 0x1A4u);
	slot_count_2 = slot_count;
	if ((int16_t)missile_count >= 1)
		stack_C = (int16_t)missile_count;
	slot_y = ScreenElement_rect(missile_count_element)[3];
	stack = ScreenElement_rect(missile_count_element)[0];
	if ((int32_t)slot_count > 0)
	{
		do
		{
			if ((int32_t)slot_y <= 0)
				break;
			sprite_y = float_to_bits((float)(double)(int32_t)slot_y);
			sprite_x = float_to_bits((float)(double)(int32_t)stack);
			QuadDrawClipped(MissileCountSlotSprite_VA, sprite_x, sprite_y, &ignored_3, &ignored, &ignored_2);
			if ((int32_t)(slot_count_2 - stack_C) <= (int32_t)i)
			{
				player = stack_18;
				controls = Player_controls(player);
				if ((controls == 3u || controls == 4u) && ControllerItems_b(ControllerItemsDisabled_VA) == 0u)
				{
					vc_pad_offset = Player_pad(player) * 0x210u;
					if (MEM32(vc_pad_offset + vcPad_pressed_b_VA(vcPads_VA)) != 0u || FLOAT_AT(vc_pad_offset + vcPad_b_VA(vcPads_VA)) != 0.0f)
						QuadDrawClipped(MissileCountReadySprite_VA, sprite_x, sprite_y, &ignored_3, &ignored, &ignored_2);
				}
			}
			slot_y -= 8u;
			if ((int32_t)slot_y <= (int32_t)(MEM32(MEM32(stack_18 + 0x50u) + 0x2C4u) + vcRect_top(vcScreenRect_VA)))
			{
				slot_y = MEM32(element_3 + 0x10u);
				stack = stack + x87_ftol((double)vcSprite_width(MissileCountReadySprite_VA)) + 3u;
			}
			i++;
		} while ((int32_t)i < (int32_t)slot_count_2);
	}
}

/* The MissileCountElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissileCountElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;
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
	MEM32(object_2 + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	return 1u;
}

/* The MissileCountElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissileCountElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, texture = 0, was_set = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MissileCountReadySprite_VA) = texture;
	vcRectSet(frame, 9u, 0x9Cu, 0x1Bu, 0xA3u);
	UiElementSetBoundsFromObject(ignored, MissileCountReadySprite_VA, vcSprite_texture(MissileCountReadySprite_VA), frame, 0u, 0u);
	texture = vcObjectGet(1u, HUDPiecesTgaText_VA);
	vcSprite_texture(MissileCountSlotSprite_VA) = texture;
	was_set = vcRectSet(frame, 9u, 0xA5u, 0x1Bu, 0xADu);
	was_set = UiElementSetBoundsFromObject(was_set, MissileCountSlotSprite_VA, vcSprite_texture(MissileCountSlotSprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return was_set;
}

/* The MissileCountElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MissileCountElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(MissileCountSlotSprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MissileCountReadySprite_VA, &references, &ignored_2);
	return references;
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
	uint32_t colour = 0, direction = 0, ignored = 0, ignored_2 = 0, sprite = 0;
	uint32_t degrees_2 = 0;

	direction = MenuArrowElement_direction(element_object);
	sprite = 0u;
	colour = ((uint32_t)MenuArrowElement_alpha(element_object) << 24) | 0xC4CAD0u;
	degrees_2 = 0u;
	if (direction == 0u)
	{
		sprite = MenuArrowDirection0Sprite_VA;
		UiElementSetColor(sprite, colour);
		QuadDrawRotated(sprite, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), degrees_2, &ignored, &ignored_2);
		return;
	}
	if (direction == 1u)
	{
		sprite = MenuArrowDirection1Sprite_VA;
		UiElementSetColor(sprite, colour);
		QuadDrawRotated(sprite, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), degrees_2, &ignored, &ignored_2);
		return;
	}
	if (direction != 2u)
	{
		if (direction != 3u)
		{
			UiElementSetColor(sprite, colour);
			QuadDrawRotated(sprite, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), degrees_2, &ignored, &ignored_2);
			return;
		}
		sprite = MenuArrowDirection3Sprite_VA;
		degrees_2 = 0xC2B40000u;
		UiElementSetColor(sprite, colour);
		QuadDrawRotated(sprite, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), degrees_2, &ignored, &ignored_2);
		return;
	}
	sprite = MenuArrowDirection2Sprite_VA;
	degrees_2 = 0x42B40000u;
	UiElementSetColor(sprite, colour);
	QuadDrawRotated(sprite, float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]), float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]), degrees_2, &ignored, &ignored_2);
}

/* The MenuArrowElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MenuArrowElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint16_t next_state = 0;
	uint32_t alpha = 0, ebx = 0, flags = 0, flags_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, menu_arrow_element = 0, state_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		next_state = 0u;
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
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
				alpha = MenuArrowElement_alpha(menu_arrow_element) - 6u;
				MenuArrowElement_alpha(menu_arrow_element) = alpha;
				if ((int32_t)alpha <= 0x40)
				{
					MenuArrowElement_alpha(menu_arrow_element) = 0x40;
					flags_2 = GameObjectEntry_flags(game_object_entry) | ebx;
					GameObjectEntry_next_state(game_object_entry) = ebx;
					GameObjectEntry_flags(game_object_entry) = flags_2;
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
		flags = GameObjectEntry_flags(game_object_entry) | ebx;
		GameObjectEntry_next_state(game_object_entry) = next_state;
		GameObjectEntry_flags(game_object_entry) = flags;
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
		ScreenElementFreeCamera(state_2, handle);
		return ebx;
	}
	ScreenElementInitialize(handle, data, 0u);
	menu_arrow_element = object_2;
	MEM32(menu_arrow_element + 0x2Cu) = 0u;
	MenuArrowElement_direction(menu_arrow_element) = 0;
	flags_2 = GameObjectEntry_flags(game_object_entry) | ebx;
	GameObjectEntry_next_state(game_object_entry) = 0;
	GameObjectEntry_flags(game_object_entry) = flags_2;
	return ebx;
}

/* The MenuArrowElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MenuArrowElement_Startup(void)
{
	uint32_t frame = 0, ignored = 0, result = 0, texture = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	texture = vcObjectGet(1u, GUIMainMenuTgaText_VA);
	vcSprite_texture(MenuArrowDirection0Sprite_VA) = texture;
	vcRectSet(frame, 0xB5u, 0x54u, 0xBFu, 0x60u);
	UiElementSetBoundsFromObject(ignored, MenuArrowDirection0Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), frame, 0u, 0u);
	UiElementSetBoundsFromObject(ignored, MenuArrowDirection1Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), frame, 1u, 0u);
	result = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	result = UiElementSetBoundsFromObject(result, MenuArrowDirection2Sprite_VA, result, frame, 0u, 0u);
	result = UiElementSetBoundsFromObject(result, MenuArrowDirection3Sprite_VA, vcSprite_texture(MenuArrowDirection0Sprite_VA), frame, 0u, 0u);
	g_esp = g_esp + 0x10u;
	return result;
}

/* The MenuArrowElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MenuArrowElement_Shutdown(void)
{
	uint32_t ignored = 0, ignored_2 = 0, references = 0;

	vcObjectReleaseField(MenuArrowDirection0Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection1Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection2Sprite_VA, &ignored, &ignored_2);
	vcObjectReleaseField(MenuArrowDirection3Sprite_VA, &references, &ignored_2);
	return references;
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
	uint32_t eax = 0, radar_element_scene_object_entry = 0;

	radar_element_scene_object_entry = RadarElementSceneObjects_VA;
	do
	{
		eax = MEM32(radar_element_scene_object_entry);
		g_eax = eax;
		eax = vcObjectRelease(eax);
		radar_element_scene_object_entry += 4u;
	} while ((int32_t)radar_element_scene_object_entry < 0x22456C);
	return eax;
}

typedef volatile struct
{
	uint32_t up_x;
	uint32_t up_y;
	uint32_t up_z;
	uint32_t target_x;
	uint32_t target_y;
	uint32_t target_z;
	uint32_t eye_x;
	float eye_y;
	float eye_z;
	uint8_t gap_24[36];
	uint32_t at_48[3];
	uint8_t gap_54[20];
	uint32_t light_list;
	uint32_t at_6C;
	uint32_t time;
	uint32_t sender;
} RadarElementInit_Locals;

/* Builds the element's matrices with Vector3Set, CameraBuildLookAt and ScreenElementInitialize, attaches
   its ten sub-objects built by vcRefObjectCreateFromObject/MeshWriteVertexColors, and stores the range
   read from the object cache into RadarRange_VA. */
void RadarElementInit(uint32_t element_start, uint32_t element, uint32_t entry, uint32_t own_handle, uint32_t time, uint32_t sender)
{
	RadarElementInit_Locals *local = NULL;
	uint32_t camera = 0, frame = 0, game_object_entry = 0, object_slot = 0, radar_data = 0, radar_element_handle = 0, radar_element_scene_object_entry = 0, radar_object = 0, screen_element_start = 0, vc_class = 0, vc_object_cache_handle = 0;
	float radar_camera_eye_back = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	local = (RadarElementInit_Locals *)XBOX_PTR(frame);
	local->light_list = entry;
	local->at_6C = own_handle;
	local->time = time;
	local->sender = sender;
	game_object_entry = local->light_list;
	screen_element_start = element_start;
	x86_rep_stos32(frame + 0x24u, 0u, 0x10u);
	Vector3Set(frame + 0x30u, 0u, 0xBF800000u, 0u);
	Vector3Set(frame + 0x24u, 0u, 0xBF800000u, 0u);
	radar_element_handle = local->at_6C;
	local->at_48[1] = 1u;
	local->at_48[2] = 2u;
	local->at_48[0] = 8u;
	ScreenElementInitialize(radar_element_handle, screen_element_start, 1u);
	RadarElement_player_handle(element) = ScreenElementStart_own(screen_element_start);
	RadarElement_model_handle(element) = 0u;
	local->light_list = frame + 0x24u;
	radar_element_scene_object_entry = RadarElementSceneObjects_VA;
	object_slot = element + 0x2Cu;
	do
	{
		radar_object = vcRefObjectCreateFromObject(MEM32(radar_element_scene_object_entry));
		MEM32(object_slot) = radar_object;
		MeshWriteVertexColors(radar_object, frame + 0x68u, 1u);
		radar_element_scene_object_entry += 4u;
		object_slot += 4u;
	} while ((int32_t)radar_element_scene_object_entry < 0x22456C);
	radar_camera_eye_back = RadarCameraEyeBack;
	camera = ScreenElement_camera(element);
	local->eye_y = RadarCameraEyeHeight;
	local->eye_z = radar_camera_eye_back;
	local->eye_x = 0u;
	local->target_x = 0u;
	local->target_y = 0u;
	local->target_z = 0u;
	local->up_x = 0u;
	local->up_y = 0x3F800000u;
	local->up_z = 0u;
	CameraBuildLookAt(camera, frame + 0x18u, frame + 0xCu, frame);
	vc_object_cache_handle = LevelInPlay;
	if (vc_object_cache_handle == 0u)
	{
		MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x78u;
		return;
	}
	if (vc_object_cache_handle == vcObjectCacheHandle)
	{
		radar_data = vcObjectCacheData;
		RadarRange = MEMF(radar_data + 0x11Cu);
		MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x78u;
		return;
	}
	if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		radar_data = 0u;
		RadarRange = MEMF(radar_data + 0x11Cu);
		MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x78u;
		return;
	}
	vc_class = vcClassByType(((uint16_t)(LevelInPlay >> 16)));
	vcObjectCacheHandle = vc_object_cache_handle;
	radar_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = radar_data;
	RadarRange = MEMF(radar_data + 0x11Cu);
	MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
	g_esp = g_esp + 0x78u;
}

/* Resolves the model and render-object handles through vcClassByType and vcObjectCacheData, temporarily
   replaces the render object's field 0x30 with arg2, calls ModelDrawIndexed on the model with arg0/arg1,
   then restores the field. */
void ModelDrawWithStateOverride(uint32_t element_handle, uint32_t model, uint32_t matrix, uint32_t position, uint32_t alpha)
{
	uint32_t cached_data = 0, cached_handle = 0, draw_state = 0, ignored = 0, ignored_2 = 0, model_data = 0, model_handle = 0, position_2 = 0, radar_element = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0, matrix_2 = 0;

	matrix_2 = matrix;
	if (element_handle != GameObjectLastHandle)
		GameObjectFromHandle(element_handle, &radar_element, &ignored, &ignored_2);
	else
		radar_element = GameObjectLastObject;
	model_handle = RadarElement_model_handle(radar_element);
	cached_handle = vcObjectCacheHandle;
	if (model_handle == cached_handle || model_handle == 0u || (model_handle & ~0xFFFFFFu) != 0u)
		cached_data = vcObjectCacheData;
	else
	{
		cached_handle = model_handle;
		vc_class = vcClassByType(model_handle >> 16);
		vcObjectCacheHandle = cached_handle;
		cached_data = MEM32((model_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = cached_data;
	}
	if (model != cached_handle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			model_data = 0u;
		else
		{
			vc_class = vcClassByType(model >> 16);
			cached_handle = model;
			vcObjectCacheHandle = cached_handle;
			cached_data = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_data;
			model_data = cached_data;
		}
	}
	else
		model_data = cached_data;
	vc_object_cache_handle = MEM32(model_data + 0xCu);
	if (vc_object_cache_handle != cached_handle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			draw_state = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			draw_state = vc_object_cache_data;
		}
	}
	else
		draw_state = cached_data;
	stack = MEM32(draw_state + 0x30u);
	position_2 = position;
	MEM32(draw_state + 0x30u) = alpha;
	ModelDrawIndexed(model, ScreenElement_camera(radar_element), matrix_2, position_2);
	MEM32(draw_state + 0x30u) = stack;
}

typedef volatile struct
{
	union { uint32_t u; float f; } eye_x;
	union { uint32_t u; float f; } eye_y;
	union { uint32_t u; float f; } eye_z;
	uint32_t eye_x_2;
	uint32_t offset_y;
	uint32_t offset_z;
	float marker_position_x;
	float marker_position_y;
	float marker_position_z;
	float matrix_xx;
	uint8_t gap_28[12];
	float matrix_yy;
	uint8_t gap_38[12];
	float matrix_zz;
} GameObjectDrawRadarMarker_Locals;

/* Draws one object's marker on the radar for RadarElementDrawBlips: its place relative to the player's
   object turned by the player's heading (MatrixGetForwardHeading, Matrix3x3MultiplyVectorTransposed),
   pulled in to the edge when it is past RadarRange, its height above or below clamped to plus or minus
   10, drawn with ModelDrawWithStateOverride and a stalk line (LineVerticesDrawTransformed). */
void GameObjectDrawRadarMarker(uint32_t position, uint32_t element_handle, uint32_t model_index, uint32_t highlight, uint32_t marker_color, uint32_t above, uint32_t proximity)
{
	GameObjectDrawRadarMarker_Locals *local = NULL;
	uint16_t eax = 0;
	uint32_t difference = 0, direction = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, marker_alpha = 0, marker_position = 0, object = 0, offset_x = 0, offset_y = 0, offset_z = 0, offset_z_2 = 0, offset_z_3 = 0, own_position = 0, player_handle = 0, player_object = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, scaled = 0, vector3 = 0;
	uint32_t marker_alpha_2 = 0, stack = 0, stack_78 = 0, proximity_2 = 0, above_2 = 0, marker_color_2 = 0, highlight_2 = 0, model_index_2 = 0;
	float radar_range = 0, y = 0, z = 0;
	double f0 = 0, f1 = 0, heading = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (GameObjectDrawRadarMarker_Locals *)XBOX_PTR(frame);
	model_index_2 = model_index;
	highlight_2 = highlight;
	marker_color_2 = marker_color;
	above_2 = above;
	proximity_2 = proximity;
	last_handle = GameObjectLastHandle;
	radar_element_handle = element_handle;
	vector3 = position;
	if (radar_element_handle != last_handle)
	{
		GameObjectFromHandle(radar_element_handle, &radar_element, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		last_object = GameObjectLastObject;
		radar_element_2 = last_object;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player_object = last_object;
	if (MEM32(player_object + 0x44u) != last_handle)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		else
			player_object = last_object;
		GameObjectFromHandle(MEM32(player_object + 0x44u), &object, &ignored, &ignored_2);
		last_object = object;
	}
	if (last_object == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	y = Vector3_y(vector3);
	z = Vector3_z(vector3);
	local->marker_position_x = Vector3_x(vector3);
	local->marker_position_y = y;
	local->marker_position_z = z;
	marker_position = frame + 0x18u;
	own_position = last_object + 8u;
	difference = frame;
	f1 = x87_round((double)local->marker_position_y - FLOAT_AT(own_position + 4u));
	t1 = x87_round((double)local->marker_position_z - FLOAT_AT(own_position + 8u));
	local->eye_x.f = (float)x87_round((double)local->marker_position_x - FLOAT_AT(own_position));
	local->eye_y.f = (float)f1;
	local->eye_z.f = (float)t1;
	if (!(x87_round((double)RadarRange * (double)RadarRange) < x87_round(x87_round(x87_float(local->eye_z.u) * x87_float(local->eye_z.u)) + x87_round(x87_float(local->eye_x.u) * x87_float(local->eye_x.u)))))
		f0 = x87_float(local->eye_y.u);
	else
	{
		VectorNormalize(frame, &ignored_3, &ignored64);
		radar_range = RadarRange;
		direction = frame;
		scaled = frame;
		f1 = x87_round(FLOAT_AT(direction + 4u) * (double)radar_range);
		t2 = x87_round(FLOAT_AT(direction + 8u) * (double)radar_range);
		MEMF(scaled) = (float)x87_round(FLOAT_AT(direction) * (double)radar_range);
		MEMF(scaled + 4u) = (float)f1;
		MEMF(scaled + 8u) = (float)t2;
		f0 = 0.0f;
		local->eye_y.f = (float)f0;
	}
	eax = (uint16_t)x87_status(f0, 0.0f, 0u);
	if (above == 0u)
	{
		if (((eax >> 8) & 1u) == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
	}
	else if (x86_parity_even((eax >> 8) & 5u) == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	heading = MatrixGetForwardHeading(last_object + 0x30u);
	MatrixSetEulerAngles(frame + 0x24u, float_to_bits((float)heading), 0u, 0u);
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &ignored_3, &ignored, &ignored_2);
	Matrix3x3MultiplyVectorTransposed(frame + 0x18u, frame + 0x24u, frame, &ignored_3, &ignored);
	local->eye_y.f = (float)x87_round(x87_round((double)local->marker_position_y / 7.5e+02) * 15.0);
	f0 = x87_round(1.0 / (double)RadarRange);
	local->eye_x.f = (float)x87_round(x87_round((double)local->marker_position_x * f0) * 16.0);
	local->eye_z.f = (float)x87_round(x87_round(f0 * (double)local->marker_position_z) * 16.0);
	MatrixBuildOrthonormalBasis(frame + 0x24u, frame, ScreenElement_camera(radar_element_2));
	f0 = x87_float(local->eye_y.u);
	offset_z_3 = local->eye_z.u;
	local->eye_x_2 = local->eye_x.u;
	local->offset_y = 0u;
	local->offset_z = offset_z_3;
	if (!(f0 > 1e+01))
	{
		if (x87_float(local->eye_y.u) < -1e+01)
			local->eye_y.u = 0xC1200000u;
	}
	else
		local->eye_y.u = 0x41200000u;
	if (x87_float(proximity) < 0.5)
		LineVerticesDrawTransformed(frame, frame + 0xCu, marker_color_2, 0u, 0u, &ignored_3, &ignored);
	if ((int32_t)highlight_2 >= 0)
	{
		offset_x = local->eye_x.u;
		offset_y = local->eye_y.u;
		offset_z_2 = local->eye_z.u;
		local->matrix_xx = (float)x87_round((double)local->matrix_xx * 1.5);
		local->eye_x_2 = offset_x;
		f0 = (double)local->matrix_yy;
		local->offset_y = offset_y;
		local->offset_z = offset_z_2;
		local->matrix_yy = (float)x87_round(f0 * 1.5);
		local->matrix_zz = (float)x87_round((double)local->matrix_zz * 1.5);
		ModelDrawWithStateOverride(radar_element_handle, RadarElement_objects(radar_element_2)[9], frame + 0x24u, frame + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(proximity_2))));
		local->matrix_xx = (float)x87_round((double)local->matrix_xx * 0.6666667f);
		local->matrix_yy = (float)x87_round((double)local->matrix_yy * 0.6666667f);
		local->matrix_zz = (float)x87_round((double)local->matrix_zz * 0.6666667f);
	}
	marker_alpha = float_to_bits((float)x87_round(1.0 - x87_float(proximity_2)));
	ModelDrawWithStateOverride(radar_element_handle, RadarElement_objects(radar_element_2)[(int32_t)model_index_2], frame + 0x24u, frame, marker_alpha);
	eax = (uint16_t)x87_status(fabs(x87_float(local->eye_y.u)), 1.5, 0u);
	if (above_2 == 0u)
	{
		if (((eax >> 8) & 0x41u) != 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		offset_z_3 = local->eye_z.u;
		local->eye_x_2 = local->eye_x.u;
		local->offset_z = offset_z_3;
		local->offset_y = 0u;
		MatrixBuildOrthonormalBasis(frame + 0x24u, frame + 0xCu, ScreenElement_camera(radar_element_2));
		marker_alpha_2 = marker_alpha;
		stack = frame + 0xCu;
		stack_78 = frame + 0x24u;
	}
	else
	{
		if (((eax >> 8) & 0x41u) != 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		offset_z = local->eye_z.u;
		local->eye_x_2 = local->eye_x.u;
		local->offset_z = offset_z;
		local->offset_y = 0u;
		MatrixBuildOrthonormalBasis(frame + 0x24u, frame + 0xCu, ScreenElement_camera(radar_element_2));
		marker_alpha_2 = marker_alpha;
		stack = frame + 0xCu;
		stack_78 = frame + 0x24u;
	}
	ModelDrawWithStateOverride(radar_element_handle, RadarElement_objects(radar_element_2)[7], stack_78, stack, marker_alpha_2);
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	uint32_t direction_x;
	uint32_t direction_y;
	uint32_t direction_z;
	uint32_t position[3];
} RadarElementDrawContacts_Locals;

/* For the GameObject given by arg0, walks the four handles at offset 0x1DC of its owner (the object
   reached through +0x28/+0x44), resolves each with GameObjectFromHandle, computes the contact offset
   from the owner's position and the owner's heading via MatrixGetForwardHeading, Matrix3x3Identity,
   MatrixSetHeadingPitch and OrthonormalBasisBuildFromDirection, and draws each contact with
   ModelDrawWithStateOverride. */
void RadarElementDrawContacts(uint32_t element_handle, uint32_t proximity)
{
	RadarElementDrawContacts_Locals *local = NULL;
	uint32_t contact_position = 0, difference = 0, difference_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, missile = 0, missile_handle = 0, missile_slot = 0, model = 0, object = 0, own_position = 0, player = 0, player_handle = 0, player_object = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, radar_player = 0, rotated = 0, rotation = 0, slot_ptr = 0;
	uint32_t stack = 0, proximity_2 = 0, element_handle_2 = 0;
	float stack_4C = 0;
	uint32_t t6 = 0;
	double f1 = 0, heading_2 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (RadarElementDrawContacts_Locals *)XBOX_PTR(frame);
	element_handle_2 = element_handle;
	proximity_2 = proximity;
	last_handle = GameObjectLastHandle;
	radar_element_handle = element_handle;
	if (radar_element_handle != last_handle)
	{
		GameObjectFromHandle(radar_element_handle, &radar_element, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		last_object = GameObjectLastObject;
		radar_element_2 = last_object;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		radar_player = player;
	}
	else
		radar_player = last_object;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player_object = last_object;
	if (MEM32(player_object + 0x44u) != last_handle)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		else
			player_object = last_object;
		GameObjectFromHandle(MEM32(player_object + 0x44u), &object, &ignored, &ignored_2);
		last_object = object;
	}
	if (last_object != 0u)
	{
		missile_slot = EntityOldestIncomingMissileSlot(MEM32(radar_player + 0x44u), last_object);
		if ((int32_t)missile_slot < 0)
		{
			g_esp = g_esp + 0x3Cu;
			return;
		}
		slot_ptr = last_object + 0x1DCu;
		stack = 4u;
		do
		{
			missile_handle = MEM32(slot_ptr);
			if (missile_handle != 0u)
			{
				if (missile_handle != GameObjectLastHandle)
					GameObjectFromHandle(missile_handle, &missile, &ignored, &ignored_2);
				else
					missile = GameObjectLastObject;
				local->direction_x = MEM32(missile + 8u);
				local->direction_y = MEM32(missile + 0xCu);
				local->direction_z = MEM32(missile + 0x10u);
				contact_position = frame;
				own_position = last_object + 8u;
				difference_2 = frame + 0xCu;
				f1 = x87_round(FLOAT_AT(contact_position + 4u) - FLOAT_AT(own_position + 4u));
				t1 = x87_round(FLOAT_AT(contact_position + 8u) - FLOAT_AT(own_position + 8u));
				MEMF(difference_2) = (float)x87_round(FLOAT_AT(contact_position) - FLOAT_AT(own_position));
				MEMF(difference_2 + 4u) = (float)f1;
				MEMF(difference_2 + 8u) = (float)t1;
				heading_2 = MatrixGetForwardHeading(last_object + 0x30u);
				stack_4C = (float)heading_2;
				player_handle = RadarElement_player_handle(radar_element_2);
				if (player_handle != GameObjectLastHandle)
					GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
				else
					player = GameObjectLastObject;
				stack_4C = (float)x87_round(stack_4C + (double)PlayerView_turn_around_angle(Player_view_VA(player)));
				Matrix3x3Identity(frame + 0x18u, &ignored_3, &ignored_2);
				MatrixSetHeadingPitch(frame + 0x18u, float_to_bits(stack_4C), 0u, &ignored_3, &ignored);
				rotated = frame;
				rotation = frame + 0x18u;
				difference = frame + 0xCu;
				t2 = x87_round(FLOAT_AT(rotation + 0x18u) * FLOAT_AT(difference + 8u));
				t3 = x87_round(FLOAT_AT(rotation + 0x1Cu) * FLOAT_AT(difference + 8u));
				f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(rotation + 0x10u) * FLOAT_AT(difference + 4u)) + x87_round(FLOAT_AT(rotation + 4u) * FLOAT_AT(difference))));
				t4 = x87_round(FLOAT_AT(rotation + 0x20u) * FLOAT_AT(difference + 8u));
				t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(rotation + 0x14u) * FLOAT_AT(difference + 4u)) + x87_round(FLOAT_AT(rotation + 8u) * FLOAT_AT(difference))));
				MEMF(rotated) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(rotation + 0xCu) * FLOAT_AT(difference + 4u)) + x87_round(FLOAT_AT(rotation) * FLOAT_AT(difference))));
				MEMF(rotated + 4u) = (float)f1;
				MEMF(rotated + 8u) = (float)t5;
				local->direction_y = 0u;
				VectorNormalize(frame, &ignored_3, &ignored64);
				OrthonormalBasisBuildFromDirection(frame + 0x18u, frame, &ignored_3, &ignored);
				model = RadarElement_objects(radar_element_2)[2];
				local->position[0] = 0u;
				local->position[1] = 0u;
				local->position[2] = 0u;
				ModelDrawWithStateOverride(element_handle_2, model, frame + 0x18u, frame + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(proximity_2))));
			}
			slot_ptr += 4u;
			t6 = stack;
			stack = t6 - 1u;
		} while (t6 != 1u);
	}
	g_esp = g_esp + 0x3Cu;
}

typedef volatile struct
{
	uint32_t direction_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t vector3_x;
	uint32_t vector3_y;
	uint32_t vector3_z;
	uint32_t position_x;
	uint32_t position_y_2;
	uint32_t position_z_2;
	uint8_t gap_24[40];
	uint32_t target_handle;
	uint32_t at_50;
} RadarElementBuildTargetTransform_Locals;

/* Resolves a game-object handle and its target, gets the target position with
   ObjectiveGetTargetPosition, and builds the target's orthonormal orientation basis
   (MatrixGetForwardHeading, MatrixSetEulerAngles, Matrix3x3MultiplyVectorTransposed,
   OrthonormalBasisBuildFromDirection, ModelDrawWithStateOverride) into the output pointer used by
   RadarElementDraw. */
void RadarElementBuildTargetTransform(uint32_t element_handle, uint32_t proximity)
{
	RadarElementBuildTargetTransform_Locals *local = NULL;
	uint32_t alpha = 0, difference = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, object = 0, own_position = 0, player = 0, player_handle = 0, player_object = 0, position_y = 0, position_z = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, target_position = 0;
	float stack_4C = 0;
	double f1 = 0, heading = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (RadarElementBuildTargetTransform_Locals *)XBOX_PTR(frame);
	local->target_handle = element_handle;
	local->at_50 = proximity;
	last_handle = GameObjectLastHandle;
	radar_element_handle = local->target_handle;
	if (radar_element_handle != last_handle)
	{
		GameObjectFromHandle(radar_element_handle, &radar_element, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		last_object = GameObjectLastObject;
		radar_element_2 = last_object;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player_object = last_object;
	if (MEM32(player_object + 0x44u) != last_handle)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		else
			player_object = last_object;
		GameObjectFromHandle(MEM32(player_object + 0x44u), &object, &ignored, &ignored_2);
		last_object = object;
	}
	if (last_object != 0u)
	{
		eax = ObjectiveGetTargetPosition(frame + 0x18u, frame + 0x4Cu);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x54u;
			return;
		}
		position_y = local->position_y_2;
		position_z = local->position_z_2;
		local->direction_x = local->position_x;
		local->position_y = position_y;
		local->position_z = position_z;
		target_position = frame;
		own_position = last_object + 8u;
		difference = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(own_position + 4u));
		t1 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(own_position + 8u));
		MEMF(difference) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(own_position));
		MEMF(difference + 4u) = (float)f1;
		MEMF(difference + 8u) = (float)t1;
		heading = MatrixGetForwardHeading(last_object + 0x30u);
		stack_4C = (float)heading;
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		MatrixSetEulerAngles(frame + 0x24u, float_to_bits((float)x87_round(stack_4C + (double)PlayerView_turn_around_angle(Player_view_VA(player)))), 0u, 0u);
		Matrix3x3MultiplyVectorTransposed(frame, frame + 0x24u, frame + 0xCu, &ignored_3, &ignored);
		local->position_y = 0u;
		VectorNormalize(frame, &ignored_3, &ignored64);
		OrthonormalBasisBuildFromDirection(frame + 0x24u, frame, &ignored_3, &ignored);
		alpha = float_to_bits((float)x87_round(1.0 - x87_float(local->at_50)));
		local->vector3_x = 0u;
		local->vector3_y = 0u;
		local->vector3_z = 0u;
		ModelDrawWithStateOverride(radar_element_handle, RadarElement_objects(radar_element_2)[1], frame + 0x24u, frame + 0xCu, alpha);
	}
	g_esp = g_esp + 0x54u;
}

typedef volatile struct
{
	uint32_t direction_x;
	uint32_t position_y;
	float direction_z;
	uint32_t position_x;
	uint32_t position_y_2;
	uint32_t position_z;
	uint32_t at_18[4];
	float at_28;
	uint8_t gap_2C[72];
	uint32_t at_74[2];
	float at_7C;
} RadarElementDrawTarget_Locals;

/* Resolves the object handle in arg0 and its target via ObjectGetTargetHandle, sends message 0xF003 to
   the target with GameObjectSendMessage, computes the forward heading with MatrixGetForwardHeading,
   builds a direction basis with MatrixSetEulerAngles, Matrix3x3MultiplyVectorTransposed and
   OrthonormalBasisBuildFromDirection, and hands the result to ModelDrawWithStateOverride to draw. */
void RadarElementDrawTarget(uint32_t element_handle, uint32_t proximity)
{
	RadarElementDrawTarget_Locals *local = NULL;
	uint32_t answered = 0, difference = 0, entity = 0, entity_handle = 0, entity_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, last_object = 0, object = 0, own_position = 0, player = 0, player_handle = 0, player_object = 0, position_x = 0, position_y = 0, position_y_2 = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, radar_element_handle_4 = 0, target_position = 0;
	uint32_t proximity_2 = 0, element_handle_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, heading_2 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (RadarElementDrawTarget_Locals *)XBOX_PTR(frame);
	element_handle_2 = element_handle;
	proximity_2 = proximity;
	last_handle = GameObjectLastHandle;
	radar_element_handle = element_handle;
	if (radar_element_handle != last_handle)
	{
		GameObjectFromHandle(radar_element_handle, &radar_element, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		last_object = GameObjectLastObject;
		radar_element_2 = last_object;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &ignored_3, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		last_object = GameObjectLastObject;
	}
	else
		player_object = last_object;
	if (MEM32(player_object + 0x44u) != last_handle)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player_object, &ignored, &ignored_2);
		else
			player_object = last_object;
		GameObjectFromHandle(MEM32(player_object + 0x44u), &object, &ignored, &ignored_2);
		last_object = object;
	}
	if (last_object != 0u)
	{
		entity_handle = ObjectGetTargetHandle(last_object);
		entity_handle_3 = entity_handle;
		if (entity_handle_3 == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		if (entity_handle_3 != GameObjectLastHandle)
			GameObjectFromHandle(entity_handle_3, &entity, &ignored, &ignored_2);
		else
			entity = GameObjectLastObject;
		if (entity == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		x86_rep_stos32(frame + 0x50u, 0u, 0xCu);
		radar_element_handle_4 = element_handle_2;
		GameObjectSendMessage(0xF003u, radar_element_handle_4, entity_handle_3, frame + 0x50u, 0x30u, 0u, &answered, &ignored, &ignored_2);
		if (answered == 0u)
			f0 = (double)local->at_28;
		else
		{
			f0 = (double)local->at_7C;
			position_y = local->at_74[1];
			local->at_18[2] = local->at_74[0];
			local->at_18[3] = position_y;
		}
		position_x = local->at_18[2];
		local->direction_z = (float)f0;
		position_y_2 = local->at_18[3];
		local->direction_x = position_x;
		local->position_y = position_y_2;
		local->at_18[1] = last_object + 8u;
		local->at_18[0] = frame + 0xCu;
		target_position = frame;
		own_position = local->at_18[1];
		difference = local->at_18[0];
		f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(own_position + 4u));
		t1 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(own_position + 8u));
		MEMF(difference) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(own_position));
		MEMF(difference + 4u) = (float)f1;
		MEMF(difference + 8u) = (float)t1;
		heading_2 = MatrixGetForwardHeading(last_object + 0x30u);
		stack = (float)heading_2;
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		MatrixSetEulerAngles(frame + 0x2Cu, float_to_bits((float)x87_round(stack + (double)PlayerView_turn_around_angle(Player_view_VA(player)))), 0u, 0u);
		Matrix3x3MultiplyVectorTransposed(frame, frame + 0x2Cu, frame + 0xCu, &ignored_3, &ignored);
		local->position_y = 0u;
		VectorNormalize(frame, &ignored_3, &ignored64);
		OrthonormalBasisBuildFromDirection(frame + 0x2Cu, frame, &ignored_3, &ignored);
		local->position_x = 0u;
		local->position_y_2 = 0u;
		local->position_z = 0u;
		ModelDrawWithStateOverride(radar_element_handle_4, RadarElement_objects(radar_element_2)[0], frame + 0x2Cu, frame + 0xCu, float_to_bits((float)x87_round(1.0 - x87_float(proximity_2))));
	}
	g_esp = g_esp + 0x80u;
}

/* For the radar: of the Entities of the type entity_type, the largest closeness to the player's target
   object: 1 inside the radius near_radius, 0 beyond far_radius, a straight ramp between; starts from
   start. RadarElementDraw uses it. */
double RadarElementMaxProximityOfType(uint32_t element_handle, uint32_t entity_type, uint32_t start, uint32_t near_radius, uint32_t far_radius)
{
	uint32_t ebx = 0, ecx = 0, entity = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, object = 0, object_count = 0, player = 0, player_handle = 0, player_handle_3 = 0, radar_element = 0, radar_element_2 = 0, type_list = 0;
	uint32_t entity_2 = 0, stack_1FFFFC = 0, entity_type_2 = 0;
	float stack_C = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	entity_type_2 = entity_type;
	stack_1FFFFC = start;
	if (element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(element_handle, &radar_element, &ignored, &ignored_2);
		radar_element_2 = radar_element;
	}
	else
		radar_element_2 = GameObjectLastObject;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &ignored_3, &ignored, &ignored_2);
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	last_handle = GameObjectLastHandle;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle_3 = RadarElement_player_handle(radar_element_2);
		if (player_handle_3 != last_handle)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	if (entity == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	type_list = MEM32(GameObjectFamilies(2) + entity_type_2 * 4u + 0x10u);
	object_count = MEM32(type_list + 0x28u);
	i = 0u;
	if ((int32_t)object_count <= 0)
	{
		f0 = x87_float(stack_1FFFFC);
		return f0;
	}
	do
	{
		object = MEM32((MEM32(type_list) + 0x1Cu) * i + MEM32(type_list + 0x24u));
		if ((int32_t)(object & 0x7F800000u) > 0)
		{
			if (object != GameObjectLastHandle)
				GameObjectFromHandle(object, &object, &ignored, &ignored_2);
			else
				object = GameObjectLastObject;
			ebx = object + 8u;
			ecx = entity_2 + 8u;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack_C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
			if (!(stack_C >= x87_float(far_radius)))
			{
				if (!(stack_C <= x87_float(near_radius)))
					f0 = x87_round(1.0 - x87_round(x87_round(stack_C - x87_float(near_radius)) / x87_round(x87_float(far_radius) - x87_float(near_radius))));
				else
					f0 = 1.0;
			}
			else
				f0 = 0.0f;
			if (f0 > x87_float(stack_1FFFFC))
				stack_1FFFFC = float_to_bits((float)f0);
		}
		i++;
	} while ((int32_t)i < (int32_t)object_count);
	f0 = x87_float(stack_1FFFFC);
	return f0;
}

typedef volatile struct
{
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t orientation[9];
} RadarElementDrawModels_Locals;

/* Resolves the radar element's object and its model caches with GameObjectFromHandle and
   vcObjectCacheResolve and draws both with ModelDrawIndexed, using a vcGameTime modulo 6 flicker on the
   first model and a rotation/alpha taken from the stack arguments. */
void RadarElementDrawModels(uint32_t element_handle, uint32_t proximity)
{
	RadarElementDrawModels_Locals *local = NULL;
	uint32_t blink_phase = 0, entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kept_alpha = 0, last_handle = 0, material = 0, material_handle = 0, model_handle = 0, object_handle = 0, player = 0, player_handle = 0, radar_element = 0, radar_element_2 = 0;
	uint32_t stack_34 = 0, proximity_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (RadarElementDrawModels_Locals *)XBOX_PTR(frame);
	proximity_2 = proximity;
	last_handle = GameObjectLastHandle;
	if (element_handle != last_handle)
	{
		GameObjectFromHandle(element_handle, &radar_element, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
		radar_element_2 = radar_element;
	}
	else
		radar_element_2 = GameObjectLastObject;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &ignored_3, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != last_handle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		last_handle = GameObjectLastHandle;
	}
	else
		player = GameObjectLastObject;
	if (Player_entity_handle(player) != last_handle)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != last_handle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	local->position_x = 0u;
	local->position_y = 0u;
	local->position_z = 0u;
	if (entity == 0u || !(x87_float(proximity_2) > 0.0f))
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	model_handle = RadarElement_model_handle(radar_element_2);
	vcObjectCacheResolve(&model_handle, &ignored_2);
	blink_phase = x86_urem64(0u, (uint32_t)((0x3E0F83E1ull * (uint64_t)vcGameTime) >> 32) >> 3, 6u);
	local->orientation[0] = 0x3F800000u;
	local->orientation[1] = 0u;
	local->orientation[2] = 0u;
	local->orientation[3] = 0u;
	local->orientation[4] = 0x3F800000u;
	local->orientation[5] = 0u;
	local->orientation[6] = 0u;
	local->orientation[7] = 0u;
	local->orientation[8] = 0x3F800000u;
	if (blink_phase > 2u)
	{
		object_handle = RadarElement_objects(radar_element_2)[3];
		vcObjectCacheResolve(&object_handle, &ignored_2);
		material_handle = MEM32(object_handle + 0xCu);
		vcObjectCacheResolve(&material_handle, &ignored_2);
		material = material_handle;
		kept_alpha = MEM32(material + 0x30u);
		MEMF(material + 0x30u) = (float)x87_round(1.0 - x87_float(proximity_2));
		stack_34 = kept_alpha;
		ModelDrawIndexed(RadarElement_objects(radar_element_2)[3], ScreenElement_camera(radar_element_2), frame + 0xCu, frame);
		MEM32(material + 0x30u) = stack_34;
	}
	object_handle = RadarElement_objects(radar_element_2)[8];
	vcObjectCacheResolve(&object_handle, &ignored_2);
	material_handle = MEM32(object_handle + 0xCu);
	vcObjectCacheResolve(&material_handle, &ignored_2);
	material = material_handle;
	stack_34 = MEM32(material + 0x30u);
	MEM32(material + 0x30u) = proximity_2;
	ModelDrawIndexed(RadarElement_objects(radar_element_2)[8], ScreenElement_camera(radar_element_2), frame + 0xCu, frame);
	MEM32(material + 0x30u) = stack_34;
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	uint32_t position[3];
	uint32_t matrix[9];
} RadarElementDraw_Locals;

/* Clears the depth buffer with vcScreenClearDepth and renders the radar element through
   RadarElementDrawBlips, RadarElementBuildTargetTransform, RadarElementDrawTarget and
   RadarElementDrawContacts, choosing ModelDrawWithStateOverride or RadarElementDrawModels from a float. */
void RadarElementDraw(uint32_t element, uint32_t element_handle)
{
	RadarElementDraw_Locals *local = NULL;
	uint32_t alive = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, proximity_bits = 0, radar_element = 0;
	float stack = 0;
	double proximity = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (RadarElementDraw_Locals *)XBOX_PTR(frame);
	radar_element = element;
	if ((uint32_t)HUDVisible != 0u)
	{
		ObjectHandleIsAlive(RadarElement_player_handle(radar_element), &alive, &ignored, &ignored_2);
		if (alive == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		proximity = RadarElementMaxProximityOfType(element_handle, 5u, 0u, RadarScoutNearRadius_BITS, RadarScoutFarRadius_BITS);
		proximity = RadarElementMaxProximityOfType(element_handle, 0x17u, float_to_bits((float)proximity), RadarSpaceScoutNearRadius_BITS, RadarSpaceScoutFarRadius_BITS);
		stack = (float)proximity;
		ScreenUpdate(ScreenElement_camera(radar_element), &ignored_3, &ignored);
		vcScreenClearDepth(ScreenElement_camera(radar_element) + 0x2C0u, 0x3F800000u);
		proximity_bits = float_to_bits(stack);
		local->position[0] = 0u;
		local->position[1] = 0u;
		local->position[2] = 0u;
		RadarElementDrawBlips(element_handle, 0u, proximity_bits);
		RadarElementBuildTargetTransform(element_handle, proximity_bits);
		RadarElementDrawTarget(element_handle, proximity_bits);
		if (stack > 0.0f)
		{
			RadarElementDrawModels(element_handle, proximity_bits);
			RadarElementDrawBlips(element_handle, 1u, proximity_bits);
			RadarElementDrawContacts(element_handle, proximity_bits);
			g_esp = g_esp + 0x30u;
			return;
		}
		model = RadarElement_objects(radar_element)[3];
		local->position[0] = 0u;
		local->position[1] = 0u;
		local->position[2] = 0u;
		local->matrix[0] = 0x3F800000u;
		local->matrix[1] = 0u;
		local->matrix[2] = 0u;
		local->matrix[3] = 0u;
		local->matrix[4] = 0x3F800000u;
		local->matrix[5] = 0u;
		local->matrix[6] = 0u;
		local->matrix[7] = 0u;
		local->matrix[8] = 0x3F800000u;
		ModelDrawWithStateOverride(element_handle, model, frame + 0xCu, frame, float_to_bits((float)x87_round(1.0 - stack)));
		RadarElementDrawBlips(element_handle, 1u, proximity_bits);
		RadarElementDrawContacts(element_handle, proximity_bits);
		g_esp = g_esp + 0x30u;
		return;
	}
	g_esp = g_esp + 0x30u;
}

/* The RadarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RadarElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, object_slot = 0, objects_left = 0, radar_element = 0, sender = 0;
	uint32_t t1 = 0;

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
			RadarElementDraw(object, handle);
			return 1u;
		}
		if (id == 0x2EE2u)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		ScreenElementFreeCamera(sender, handle);
		object_slot = object + 0x2Cu;
		objects_left = 0xAu;
		do
		{
			vcObjectRelease(MEM32(object_slot));
			MEM32(object_slot) = 0u;
			object_slot += 4u;
			t1 = objects_left;
			objects_left = t1 - 1u;
		} while (t1 != 1u);
		return 1u;
	}
	radar_element = object;
	RadarElementInit(data, radar_element, game_object_entry, handle, time, sender);
	return 1u;
}

/* The RadarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RadarElement_Startup(void)
{
	uint32_t clone_handle = 0, ignored = 0, object_count = 0, radar_element_fx_static_scene_object = 0, radar_element_gui_blip_blue_scene_object = 0, radar_element_gui_blip_green_scene_object = 0, radar_element_gui_blip_red_scene_object = 0, radar_element_gui_blip_shadow_scene_object = 0, radar_element_gui_blip_yellow_scene_object = 0, radar_element_scene_object_index = 0, radar_handle = 0, radar_handle_2 = 0, radar_object = 0, result = 0;

	radar_handle = vcObjectGet(8u, GuiRadarText_VA);
	radar_handle_2 = radar_handle;
	if (radar_handle_2 != 0u)
	{
		vcObjectCacheResolve(&radar_handle, &ignored);
		radar_object = radar_handle;
		object_count = MEM32(radar_object + 0x104u);
		radar_element_scene_object_index = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				if ((int32_t)radar_element_scene_object_index < 0xA)
				{
					clone_handle = vcObjectClone(MEM32(MEM32(radar_object + 0x108u) + radar_element_scene_object_index * 8u));
					RadarElementSceneObjects(radar_element_scene_object_index) = clone_handle;
					vcSceneObjectChangeFlags(clone_handle, 4u, 0u);
				}
				radar_element_scene_object_index++;
			} while ((int32_t)radar_element_scene_object_index < (int32_t)object_count);
		}
		vcObjectRelease(radar_handle_2);
	}
	radar_element_gui_blip_red_scene_object = vcObjectGetFirstReference(GuiBlipRedText_VA);
	RadarElementGuiBlipRedSceneObject = radar_element_gui_blip_red_scene_object;
	vcSceneObjectChangeFlags(radar_element_gui_blip_red_scene_object, 0x14u, 0u);
	radar_element_gui_blip_blue_scene_object = vcObjectGetFirstReference(GuiBlipBlueText_VA);
	RadarElementGuiBlipBlueSceneObject = radar_element_gui_blip_blue_scene_object;
	vcSceneObjectChangeFlags(radar_element_gui_blip_blue_scene_object, 0x14u, 0u);
	radar_element_gui_blip_green_scene_object = vcObjectGetFirstReference(GuiBlipGreenText_VA);
	RadarElementGuiBlipGreenSceneObject = radar_element_gui_blip_green_scene_object;
	vcSceneObjectChangeFlags(radar_element_gui_blip_green_scene_object, 0x14u, 0u);
	radar_element_gui_blip_shadow_scene_object = vcObjectGetFirstReference(GuiBlipShadowText_VA);
	RadarElementGuiBlipShadowSceneObject = radar_element_gui_blip_shadow_scene_object;
	vcSceneObjectChangeFlags(radar_element_gui_blip_shadow_scene_object, 0x14u, 0u);
	radar_element_fx_static_scene_object = vcObjectGetFirstReference(FxStaticText_VA);
	RadarElementFxStaticSceneObject = radar_element_fx_static_scene_object;
	vcSceneObjectChangeFlags(radar_element_fx_static_scene_object, 0x14u, 0u);
	radar_element_gui_blip_yellow_scene_object = vcObjectGetFirstReference(GuiBlipYellowText_VA);
	RadarElementGuiBlipYellowSceneObject = radar_element_gui_blip_yellow_scene_object;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF055u, 3, radar_element_gui_blip_yellow_scene_object, 0x14u, 0u);
	result = g_eax;
	return result;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ScreenElementSendSelect(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ScreenElementIsSelected_entry(void)
{
	g_eax = ScreenElementIsSelected(ARG32(0));
	g_esp += 4u;
}

void ScreenElementSendDeselect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementSendDeselect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenElementSendDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenElementSendDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	LetterboxDraw(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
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
	TextLabelElementDraw(g_eax, g_ebx, g_ebp, g_edi, ARG32(0));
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
	g_eax = ScreenElementRefreshTextLength(ARG32(0), ARG32(1));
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
	g_eax = TimerElementSetText(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TextDrawWrappedAligned(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TextWrapToWidth_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TextWrapToWidth(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElementDrawText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MessageBoxElementDrawText(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MessageBoxElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MessageBoxElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MessageBoxElementInitialize(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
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
	PositionInterpolateClamped(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	g_eax = MissionMenuElement_StateMachine(g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	TargetScreenMarkerDraw(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetMarkerElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetMarkerElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	TargetLockUpdate(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetReticleElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TargetReticleElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	GunCrosshairElementDraw(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunCrosshairElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunCrosshairElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	RadarElementInit(g_eax, g_ebx, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementBuildTargetTransform(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	RadarElementDraw(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RadarElement_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RadarElement_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
