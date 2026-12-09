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
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(ScreenElementFamily_VA, 0u, 0x86u);
	family = ScreenElementFamily_VA;
	GameObjectFamily_name(ScreenElementFamily_VA) = ScreenElementText_VA;
	GameObjectFamily_startup(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_shutdown(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_version(ScreenElementFamily_VA) = 0u;
	GameObjectFamily_type_count(ScreenElementFamily_VA) = 0x1Cu;
	RadarElement_Register(family);
	family = ScreenElementFamily_VA;
	TextLabelElement_Register(family);
	family = ScreenElementFamily_VA;
	ScrolledTextElement_Register(family);
	family = ScreenElementFamily_VA;
	MenuArrowElement_Register(family);
	family = ScreenElementFamily_VA;
	MissileCountElement_Register(family);
	family = ScreenElementFamily_VA;
	GunAmmoGaugeElement_Register(family);
	family = ScreenElementFamily_VA;
	SniperChargeGaugeElement_Register(family);
	family = ScreenElementFamily_VA;
	HealthBarElement_Register(family);
	family = ScreenElementFamily_VA;
	EnemyTargetElement_Register(family);
	family = ScreenElementFamily_VA;
	ItemHeldElement_Register(family);
	family = ScreenElementFamily_VA;
	IncomingMissileElement_Register(family);
	family = ScreenElementFamily_VA;
	TimerElement_Register(family);
	family = ScreenElementFamily_VA;
	PickupReticleElement_Register(family);
	family = ScreenElementFamily_VA;
	GunCrosshairElement_Register(family);
	family = ScreenElementFamily_VA;
	TargetReticleElement_Register(family);
	family = ScreenElementFamily_VA;
	VersusKillsElement_Register(family);
	family = ScreenElementFamily_VA;
	TargetMarkerElement_Register(family);
	family = ScreenElementFamily_VA;
	MissionMenuElement_Register(family);
	family = ScreenElementFamily_VA;
	MissileLockElement_Register(family);
	family = ScreenElementFamily_VA;
	FriendlyReticleElement_Register(family);
	family = ScreenElementFamily_VA;
	LetterboxElement_Register(family);
	family = ScreenElementFamily_VA;
	ButtonPromptElement_Register(family);
	family = ScreenElementFamily_VA;
	MessagePortraitElement_Register(family);
	family = ScreenElementFamily_VA;
	ScreenFadeElement_Register(family);
	family = ScreenElementFamily_VA;
	MessageBoxElement_Register(family);
	family = ScreenElementFamily_VA;
	PackArmorBarElement_Register(family);
	family = ScreenElementFamily_VA;
	MissionBoundaryElement_Register(family);
	definition = ScreenElementFamily_VA;
	family = 0xCu;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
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
	uint32_t camera = 0, camera_2 = 0, eax = 0, ebx = 0, edx = 0, far_plane = 0, field_of_view = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, near_plane = 0, place = 0, rect = 0, screen_element = 0, screen_element_2 = 0, screen_element_handle = 0, screen_element_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, screen_element_start_3 = 0, to = 0;
	uint32_t saved_with_camera = 0, saved_start = 0;

	saved_start = start;
	saved_with_camera = with_camera;
	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		screen_element_handle_2 = screen_element_handle;
		GameObjectFromHandle(screen_element_handle_2, &screen_element, &ignored, &ignored_2);
		screen_element_2 = screen_element;
	}
	else
		screen_element_2 = GameObjectLastObject;
	screen_element_start = saved_start;
	ebx = screen_element_2 + 4u;
	screen_element_start_2 = screen_element_start;
	to = ebx;
	ScreenElement_place(screen_element_2) = ScreenElementStart_place(screen_element_start);
	x86_call(vcRectCopy_entry, 0x0003CAF6u, 2, to, screen_element_start_2);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	place = ScreenElementStart_place(screen_element_start);
	rect = ebx;
	x86_call(vcRectPlace_entry, 0x0003CB00u, 2, rect, place);
	edx = g_edx;
	eax = saved_with_camera;
	if (eax == 0u)
	{
		ScreenElement_camera(screen_element_2) = 0u;
		ScreenElement_flags(screen_element_2) = 0u;
		ScreenElement_owner(screen_element_2) = ScreenElementStart_owner(screen_element_start);
		return eax;
	}
	camera = CameraCreate(edx);
	screen_element_start_3 = screen_element_start;
	field_of_view = 0x42C80000u;
	far_plane = 0x42C80000u;
	near_plane = 0x3F000000u;
	camera_2 = camera;
	ScreenElement_camera(screen_element_2) = camera;
	eax = CameraSetPerspective(camera_2, near_plane, far_plane, field_of_view, screen_element_start_3);
	ScreenElement_flags(screen_element_2) = 0u;
	ScreenElement_owner(screen_element_2) = ScreenElementStart_owner(screen_element_start);
	return eax;
}

/* Sets an element's chosen flag (1) and tells its owner (0x32CC). */
uint32_t ScreenElementSelect(uint32_t element_handle)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	MEM32(eax + 0x18u) = MEM32(eax + 0x18u) | 1u;
	eax = MEM32(eax + 0x1Cu);
	if (eax != 0u)
	{
		data_size = 0u;
		data = 0u;
		receiver = eax;
		sender = esi;
		message_id = 0x32CCu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
	}
	return eax;
}

/* Clears an element's chosen flag if set and tells its owner (0x32CD). */
uint32_t ScreenElementDeselect(uint32_t element_handle)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0x18u);
	if ((ecx & 1u) != 0u)
	{
		MEM32(eax + 0x18u) = ecx & ~1u;
		eax = MEM32(eax + 0x1Cu);
		if (eax != 0u)
		{
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = esi;
			message_id = 0x32CDu;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
		}
	}
	return eax;
}

/* Frees a screen element's camera, if it has one. */
uint32_t ScreenElementFreeCamera(uint32_t edx, uint32_t element_handle)
{
	uint32_t camera = 0, eax = 0, element_handle_2 = 0, handle = 0, ignored = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &edx);
	}
	else
		eax = GameObjectLastObject;
	eax = MEM32(eax);
	if (eax == 0u)
		return eax;
	camera = eax;
	CameraFree(camera, &eax, &edx);
	return eax;
}

/* Shows a screen element (clears its hidden flag, 2) or hides it (sets it): a hidden one gets none of
   its screen's messages. */
void ScreenElementSetVisible(uint32_t element_handle, uint32_t visible, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t flags = 0, ignored = 0, screen_element_handle = 0, screen_element_handle_2 = 0;
	uint32_t saved_visible = 0;
	uint32_t t1 = 0;

	saved_visible = visible;
	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		screen_element_handle_2 = screen_element_handle;
		GameObjectFromHandle(screen_element_handle_2, p_eax, &ignored, p_edx);
	}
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
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax = ~(MEM32(eax + 0x18u) >> 1) & 1u;
		return eax;
	}
	eax = ~(MEM32(GameObjectLastObject + 0x18u) >> 1) & 1u;
	return eax;
}

/* Tells an element it is the one chosen (0x2EE3), from its screen. */
void ScreenElementSendSelect(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, message_id = 0, receiver = 0, sender = 0;

	*p_ecx = element;
	data_size = 0u;
	data = 0u;
	receiver = screen;
	sender = *p_ecx;
	message_id = 0x2EE3u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, p_eax, p_ecx, &ignored, p_esi);
}

/* Whether a screen element is chosen (its flag 1, the one ScreenElementSelect sets and
   ScreenElementDeselect clears): VersusSetupScreenReadPad reads the menu's options with it. */
uint32_t ScreenElementIsSelected(uint32_t element)
{
	uint32_t carry = 0;
	uint32_t eax = 0, element_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

	element_2 = element;
	if (element_2 == GameObjectLastHandle)
	{
		eax = MEM32(GameObjectLastObject + 0x18u);
		eax = eax & ~0xFEu;
		carry = (uint8_t)eax > 0u;
		eax = 0u - (eax - eax - carry);
		return eax;
	}
	handle = element_2;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	eax = MEM32(eax + 0x18u);
	eax = eax & ~0xFEu;
	carry = (uint8_t)eax > 0u;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Tells an element it is no longer the one chosen (0x2EE4), from its screen. */
void ScreenElementSendDeselect(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	data_size = 0u;
	data = 0u;
	receiver = screen;
	sender = element;
	message_id = 0x2EE4u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, p_eax, &ignored, &ignored_2, p_esi);
}

/* Sends the draw message (0x2EE2) to a screen element: the pair of ScreenElementSendSelect and
   ScreenElementSendDeselect. */
void ScreenElementSendDraw(uint32_t element, uint32_t screen, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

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
	message_id = MEM32(g_esp);
	sender = MEM32(g_esp + 4u);
	receiver = MEM32(g_esp + 8u);
	data = MEM32(g_esp + 0xCu);
	data_size = MEM32(g_esp + 0x10u);
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, p_eax, &ignored, &ignored_2, p_esi);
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
	uint32_t element_handle = 0, start = 0, with_camera = 0;

	with_camera = 0u;
	start = eax;
	element_handle = ecx;
	ScreenElementInitialize(element_handle, start, with_camera);
	ScreenFadeElement_alpha(esi) = 0;
	ScreenFadeElement_direction(esi) = 1;
	ScreenFadeElement_colour(esi) = 0u;
	ScreenFadeElement_mode(esi) = 0;
	GameObjectEntry_timer(edi) = -1;
	GameObjectEntry_update(edi) = 0x3CEB0u;
}

/* Draws ScreenFadeSprite over the whole viewport (vcViewportRect) in the fade's colour with its alpha. */
void ScreenFadeElementDraw(uint32_t fade)
{
	uint32_t color = 0, element = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, x = 0, y = 0;
	uint32_t stack = 0;
	double f0 = 0;

	color = (ScreenFadeElement_colour(fade) & 0xFFFFFFu) | ((uint32_t)ScreenFadeElement_alpha(fade) << 24);
	element = ScreenFadeSprite_VA;
	UiElementSetColor(element, color);
	stack = (uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA);
	f0 = (double)(int32_t)stack;
	stack = (uint32_t)vcRect_bottom(vcViewportRect_VA) - vcRect_top(vcViewportRect_VA);
	vcSprite_width(ScreenFadeSprite_VA) = (float)f0;
	vcSprite_height(ScreenFadeSprite_VA) = (float)(double)(int32_t)stack;
	y = float_to_bits((float)(double)(int32_t)vcRect_top(vcViewportRect_VA));
	x = float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA));
	element = ScreenFadeSprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
}

/* The ScreenFadeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ScreenFadeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_fade_element = 0, screen_fade_element_2 = 0, sender = 0;

	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		screen_fade_element_2 = object;
		data_2 = data;
		ScreenFadeElementStart(data_2, handle, screen_fade_element_2, game_object_entry);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2EE2u)
	{
		screen_fade_element = object;
		ScreenFadeElementDraw(screen_fade_element);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	element_handle = handle;
	ScreenElementFreeCamera(sender, element_handle);
	eax = 1u;
	return eax;
}

/* Registers the ScreenFadeElement type (ScreenElement 24), a colour over the whole viewport whose alpha
   goes up, down, or up and back in a time: a cinema's timeline makes it (its event 3) with the mode, the
   colour and the event's length: fills its GameObjectType and stores it in its family. */
void ScreenFadeElement_Register(uint32_t family)
{
	uint32_t element = 0, game_object_family = 0, height = 0, object = 0, width = 0;

	game_object_family = family;
	height = 0x41200000u;
	width = 0x41200000u;
	object = 0u;
	GameObjectType_size(ScreenFadeElementType_VA) = 0x3Cu;
	GameObjectType_startup(ScreenFadeElementType_VA) = 0x59010u;
	GameObjectType_shutdown(ScreenFadeElementType_VA) = 0x59010u;
	GameObjectType_state_machine(ScreenFadeElementType_VA) = 0x3D010u;
	GameObjectType_load(ScreenFadeElementType_VA) = 0u;
	GameObjectType_collect(ScreenFadeElementType_VA) = 0u;
	GameObjectType_version(ScreenFadeElementType_VA) = 0u;
	GameObjectType_flags(ScreenFadeElementType_VA) = 0u;
	element = ScreenFadeSprite_VA;
	GameObjectFamily_types(game_object_family)[24] = ScreenFadeElementType_VA;
	UiElementInit(element, object, width, height);
}

/* Sets a fade's mode, colour and time: from clear with modes 0 and 2 (alpha 0, going up), from the
   colour with mode 1 (alpha 255, going down). */
void ScreenFadeElementSet(uint32_t element, uint32_t mode, uint32_t colour, uint32_t time_ms)
{
	uint32_t ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, screen_fade_element = 0, screen_fade_element_handle = 0, screen_fade_element_handle_2 = 0;
	uint32_t saved_time_ms = 0, saved_colour = 0, saved_mode = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_mode = mode;
	saved_colour = colour;
	saved_time_ms = time_ms;
	screen_fade_element_handle = element;
	if (screen_fade_element_handle != GameObjectLastHandle)
	{
		screen_fade_element_handle_2 = screen_fade_element_handle;
		GameObjectFromHandle(screen_fade_element_handle_2, &screen_fade_element, &ignored, &ignored_2);
	}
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
	uint32_t color = 0, eax = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, number = 0, size = 0, text = 0, text_2 = 0, text_colour = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_8 = 0, stack_10 = 0;
	double f0 = 0;

	stack_10 = ScrolledTextElement_text(esi);
	eax = StringTableGet();
	manager = eax;
	number = stack_10;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	edi = eax;
	if (ScrolledTextElement_text(esi) > 0)
	{
		ecx = ScrolledTextElement_size_BITS(esi);
		size = ecx;
		eax = x86_call(vcTextSetSize_entry, 0x000A425Cu, 1, size);
		x87_pop();
		eax = ScreenElement_rect(esi)[0];
		stack = ((int32_t)(ScreenElement_rect(esi)[2] - eax) >> 1) + eax;
		text = edi;
		stack = float_to_bits((float)(double)(int32_t)stack);
		stack_8 = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ScrolledTextElement_size(esi)) - x87_round((double)ScrolledTextElement_size(esi) * 0.33333334f)));
		x86_call(vcTextWidth_entry, 0x000A4291u, 1, text);
		ecx = g_ecx;
		f0 = x87_pop();
		stack = float_to_bits((float)x87_round(x87_float(stack) - x87_round(f0 * 0.5)));
		x86_call(vcTextGetSize_entry, 0x000A42A7u, 0);
		f0 = x87_pop();
		text_2 = edi;
		color = 0xFF000000u;
		stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) - x87_round(f0 * 0.5)));
		y = float_to_bits((float)x87_round(x87_float(stack_8) + 1.0));
		x = float_to_bits((float)x87_round(x87_float(stack) + 1.0));
		x86_call(vcTextDraw_entry, 0x000A42DEu, 4, x, y, color, text_2);
		ignored_3 = g_eax;
		ignored = g_ecx;
		text_2 = edi;
		text_colour = ScrolledTextElement_text_colour(esi);
		y = stack_8;
		x = stack;
		x86_call(vcTextDraw_entry, 0x000A42F2u, 4, x, y, text_colour, text_2);
		ignored_3 = g_eax;
		ignored = g_ecx;
		size = 0xBF800000u;
		ignored_3 = x86_call(vcTextSetSize_entry, 0x000A42FCu, 1, size);
		x87_pop();
	}
}

/* Draws the border and corner pieces of a rect around the passed rectangle using QuadDrawClipped and
   QuadDrawRotated, picking the edge/corner sub-rects through vcRectSet and vcRectCopy and drawing a
   second, differently-textured frame when the flag bit at edi+0x18 is set and MEM32(0x1AEC90) is
   non-zero. */
void RectDrawBorderFrame(uint32_t esi, uint32_t edi)
{
	uint32_t bottom = 0, degrees = 0, element = 0, field = 0, fill_colour = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, rect = 0, rect_2 = 0, right = 0, to = 0, top = 0, vc_rect = 0, x = 0, y = 0;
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
		vc_rect = esi;
		to = g_esp;
		x86_call(vcRectCopy_entry, 0x000A43AFu, 2, to, vc_rect);
		ignored = g_eax;
		ignored_3 = g_edx;
		f0 = (double)(int32_t)MEM32(g_esp + 4u);
		vcSprite_width_BITS(ScrolledTextFillSprite_VA) = 0x41800000u;
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = 0x41800000u;
		y = float_to_bits((float)f0);
		x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
		element = ScrolledTextTopLeftSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0));
		element = ScrolledTextTopRightSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0));
			element = ScrolledTextBottomRightSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			element = ScrolledTextBottomLeftSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		vcSprite_height_BITS(ScrolledTextTopEdgeSprite_VA) = 0x41800000u;
		f0 = x87_round(x87_float(stack_28) - 32.0);
		vcSprite_height_BITS(ScrolledTextBottomEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextTopEdgeSprite_VA) = (float)f0;
		stack_28 = float_to_bits((float)f0);
		vcSprite_width(ScrolledTextBottomEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_a(edi) != 0u)
		{
			y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
			element = ScrolledTextTopEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		if (ScrolledTextElement_border_b(edi) != 0u && ScrolledTextElement_chosen(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
			element = ScrolledTextBottomEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		vcSprite_width_BITS(ScrolledTextSideEdgeSprite_VA) = 0x41800000u;
		f0 = x87_round(x87_float(stack) - 32.0);
		stack = float_to_bits((float)f0);
		vcSprite_height(ScrolledTextSideEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_d(edi) != 0u)
		{
			degrees = 0x43340000u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) + 1.0));
			element = ScrolledTextSideEdgeSprite_VA;
			QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		}
		if (ScrolledTextElement_border_c(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			element = ScrolledTextSideEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		object = ScrolledTextFillTexture;
		field = ScrolledTextFillSprite_VA;
		vcObjectAssignRef(field, object);
		bottom = 0x6Fu;
		right = 0x20u;
		top = 0x62u;
		left = 0x10u;
		rect = g_esp + 0x10u;
		ignored = x86_call(vcRectSet_entry, 0x000A458Bu, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp + 0x10u;
		object = vcSprite_texture(ScrolledTextFillSprite_VA);
		element = ScrolledTextFillSprite_VA;
		UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = stack;
		vcSprite_width(ScrolledTextFillSprite_VA) = (float)x87_round(x87_float(stack_28) + 1.0);
		y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
		element = ScrolledTextFillSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		if ((MEM8(ScreenElement_flags_VA(edi)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
		y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
		x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
		element = ScrolledTextOverlayTopLeftSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0));
		element = ScrolledTextOverlayTopRightSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		if (ScrolledTextElement_chosen(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 8u) - 16.0));
			element = ScrolledTextOverlayBottomRightSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			element = ScrolledTextOverlayBottomLeftSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		f0 = x87_float(stack_28);
		vcSprite_height_BITS(ScrolledTextOverlayTopEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextOverlayTopEdgeSprite_VA) = (float)f0;
		vcSprite_height_BITS(ScrolledTextOverlayBottomEdgeSprite_VA) = 0x41800000u;
		vcSprite_width(ScrolledTextOverlayBottomEdgeSprite_VA) = (float)f0;
		if (ScrolledTextElement_border_a(edi) != 0u)
		{
			y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
			element = ScrolledTextOverlayTopEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		if (ScrolledTextElement_border_b(edi) != 0u && ScrolledTextElement_chosen(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
			element = ScrolledTextOverlayBottomEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		vcSprite_width_BITS(ScrolledTextOverlaySideEdgeSprite_VA) = 0x41800000u;
		vcSprite_height_BITS(ScrolledTextOverlaySideEdgeSprite_VA) = stack;
		if (ScrolledTextElement_border_d(edi) != 0u)
		{
			degrees = 0x43340000u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) - 16.0));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 8u));
			element = ScrolledTextOverlaySideEdgeSprite_VA;
			QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		}
		if (ScrolledTextElement_border_c(edi) != 0u)
		{
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0));
			x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
			element = ScrolledTextOverlaySideEdgeSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		object = ScrolledTextOverlayFillTexture;
		field = ScrolledTextFillSprite_VA;
		vcObjectAssignRef(field, object);
		bottom = 0x6Fu;
		right = 0x4Du;
		top = 0x62u;
		left = 0x43u;
		rect = g_esp + 0x10u;
		ignored = x86_call(vcRectSet_entry, 0x000A47B2u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp + 0x10u;
		object = vcSprite_texture(ScrolledTextFillSprite_VA);
		element = ScrolledTextFillSprite_VA;
		UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
		f0 = x87_round((double)(int32_t)MEM32(g_esp + 4u) + 16.0);
		vcSprite_width_BITS(ScrolledTextFillSprite_VA) = stack_28;
		vcSprite_height_BITS(ScrolledTextFillSprite_VA) = stack;
		y = float_to_bits((float)f0);
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 16.0));
		element = ScrolledTextFillSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x20u;
		return;
	}
	fill_colour = ScrolledTextElement_fill_colour(edi);
	element = ScrolledTextFillSprite_VA;
	UiElementSetColor(element, fill_colour);
	object = 0u;
	field = ScrolledTextFillSprite_VA;
	vcObjectAssignRef(field, object);
	stack = (uint32_t)vcRect_right(esi) - vcRect_left(esi);
	vcSprite_width(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)stack;
	stack = (uint32_t)vcRect_bottom(esi) - vcRect_top(esi);
	vcSprite_height(ScrolledTextFillSprite_VA) = (float)(double)(int32_t)stack;
	y = float_to_bits((float)(double)(int32_t)vcRect_top(esi));
	x = float_to_bits((float)(double)(int32_t)vcRect_left(esi));
	element = ScrolledTextFillSprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x20u;
}

/* Initializes a screen element by calling ScreenElementInitialize and setting its default state fields,
   then flags the element in edi and calls SoundSlotPlayBuffer when 0x20F78C is set. */
void ScrolledTextElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t screen_start)
{
	uint32_t eax_2 = 0, ebx = 0, element_handle = 0, flags = 0, screen_element_start = 0, screen_element_start_2 = 0, sound_handle = 0, with_camera = 0;

	screen_element_start = screen_start;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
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
	sound_handle = eax_2;
	SoundSlotPlayBuffer(sound_handle);
	ScrolledTextOpenSoundPlayed = ebx;
}

/* Draws the screen element's text by calling QuadDrawClipped when its +0x54 flag is set, then
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawChosen(uint32_t eax)
{
	uint32_t background = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, x = 0, y = 0;

	scrolled_text_element = eax;
	background = ScrolledTextElement_background(scrolled_text_element);
	ScrolledTextOpenSoundPlayed = 0u;
	if (background != 0u)
	{
		y = 0u;
		x = 0u;
		element = ScrolledTextShadeSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	esi = scrolled_text_element + 4u;
	RectDrawBorderFrame(esi, scrolled_text_element);
	scrolled_text_element_2 = scrolled_text_element;
	TextDrawCenteredWithShadow(scrolled_text_element_2);
}

/* Draws the screen element's text with clipping and scrolling by calling QuadDrawClipped, vcRectCopy,
   RectDrawBorderFrame and TextDrawCenteredWithShadow. */
void ScrolledTextElementDrawOpening(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, edx = 0, element = 0, esi = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, opened = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, to = 0, x = 0, y = 0;

	scrolled_text_element = eax;
	g_esp = g_esp - 0x10u;
	if (ScrolledTextElement_background(scrolled_text_element) != 0u)
	{
		y = 0u;
		x = 0u;
		element = ScrolledTextShadeSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	ScrolledTextElement_opened(scrolled_text_element) += 0x20u;
	esi = scrolled_text_element + 4u;
	from = esi;
	to = g_esp;
	x86_call(vcRectCopy_entry, 0x000A4936u, 2, to, from);
	ignored = g_eax;
	ignored_3 = g_edx;
	opened = ScrolledTextElement_opened(scrolled_text_element);
	edx = ScreenElement_rect(scrolled_text_element)[1];
	MEM32(g_esp + 0xCu) = opened + MEM32(g_esp + 4u);
	eax_2 = ScreenElement_rect(scrolled_text_element)[3] - edx;
	if ((int32_t)eax_2 < (int32_t)opened)
	{
		ScrolledTextElement_opened(scrolled_text_element) = eax_2;
		GameObjectEntry_flags(ebx) |= 1u;
		from = esi;
		to = g_esp;
		GameObjectEntry_next_state(ebx) = 1;
		x86_call(vcRectCopy_entry, 0x000A4972u, 2, to, from);
		ignored = g_eax;
		ignored_3 = g_edx;
	}
	esi = g_esp;
	RectDrawBorderFrame(esi, scrolled_text_element);
	scrolled_text_element_2 = scrolled_text_element;
	TextDrawCenteredWithShadow(scrolled_text_element_2);
	g_esp = g_esp + 0x10u;
}

/* The ScrolledTextElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ScrolledTextElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, screen_start = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, state_2 = 0, state_3 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle_2 = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 1u)
		{
			if (state_2 != 0u)
			{
				eax = 0u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				scrolled_text_element = object;
				ScrolledTextElement_opened(scrolled_text_element) = 0xA;
				ScrolledTextElement_chosen(scrolled_text_element) = state_2;
				eax = 1u;
				return eax;
			}
			if (id == 0x2EE0u || id == 0x2EE1u)
			{
				eax = 1u;
				return eax;
			}
			if (id == 0x2EE2u)
			{
				scrolled_text_element = object;
				game_object_entry_2 = game_object_entry;
				ScrolledTextElementDrawOpening(scrolled_text_element, game_object_entry_2);
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			element_handle = handle_2;
			ScreenElementFreeCamera(handle_2, element_handle);
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			ScrolledTextElement_chosen(object) = state_2;
			state_3 = state_2;
			return state_3;
		}
		if (id == 0x2EE0u || id == 0x2EE1u)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0x2EE2u)
		{
			eax = 0u;
			return eax;
		}
		scrolled_text_element = object;
		ScrolledTextElementDrawChosen(scrolled_text_element);
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE3u)
		{
			element_handle = handle_2;
			ScreenElementSelect(element_handle);
			eax = 1u;
			return eax;
		}
		if (id != 0x2EE4u)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle_2;
		ScreenElementDeselect(element_handle);
		eax = 1u;
		return eax;
	}
	scrolled_text_element_2 = object;
	screen_start = data;
	handle = handle_2;
	ScrolledTextElementStart(handle, scrolled_text_element_2, game_object_entry, screen_start);
	eax = 1u;
	return eax;
}

/* The ScrolledTextElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ScrolledTextElement_Startup(void)
{
	uint32_t bottom = 0, color = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, height = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0, width = 0;
	uint32_t stack = 0;
	double f0 = 0;

	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	g_esp = g_esp - 0x20u;
	eax = x86_call(vcObjectGet_entry, 0x000A4B1Fu, 2, type, name);
	bottom = 0x62u;
	right = 0x10u;
	top = 0x52u;
	vcSprite_texture(ScrolledTextTopLeftSprite_VA) = eax;
	left = 0u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4B36u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextTopLeftSprite_VA);
	element = ScrolledTextTopLeftSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4B5Cu, 2, type, name);
	bottom = 0x62u;
	right = 0x30u;
	top = 0x52u;
	vcSprite_texture(ScrolledTextTopRightSprite_VA) = eax;
	left = 0x20u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4B73u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextTopRightSprite_VA);
	element = ScrolledTextTopRightSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4B9Cu, 2, type, name);
	bottom = 0x7Fu;
	right = 0x10u;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextBottomLeftSprite_VA) = eax;
	left = 0u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4BB3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextBottomLeftSprite_VA);
	element = ScrolledTextBottomLeftSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4BDCu, 2, type, name);
	bottom = 0x7Fu;
	right = 0x30u;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextBottomRightSprite_VA) = eax;
	left = 0x20u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4BF3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextBottomRightSprite_VA);
	element = ScrolledTextBottomRightSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4C19u, 2, type, name);
	bottom = 0x6Fu;
	right = 0x10u;
	top = 0x62u;
	vcSprite_texture(ScrolledTextSideEdgeSprite_VA) = eax;
	left = 0u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4C30u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextSideEdgeSprite_VA);
	element = ScrolledTextSideEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4C59u, 2, type, name);
	bottom = 0x62u;
	right = 0x20u;
	top = 0x52u;
	vcSprite_texture(ScrolledTextTopEdgeSprite_VA) = eax;
	left = 0x10u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4C70u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextTopEdgeSprite_VA);
	element = ScrolledTextTopEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4C99u, 2, type, name);
	bottom = 0x7Fu;
	right = 0x20u;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextBottomEdgeSprite_VA) = eax;
	left = 0x10u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4CB0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextBottomEdgeSprite_VA);
	element = ScrolledTextBottomEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextC_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4CD6u, 2, type, name);
	bottom = 0x6Fu;
	right = 0x20u;
	top = 0x62u;
	ScrolledTextFillTexture = eax;
	left = 0x10u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4CEDu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = ScrolledTextFillTexture;
	element = ScrolledTextShadeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	color = 0x96000000u;
	element = ScrolledTextShadeSprite_VA;
	UiElementSetColor(element, color);
	rect = g_esp + 0x10u;
	ignored = x86_call(vcScreenGetRect_entry, 0x000A4D23u, 1, rect);
	stack = MEM32(g_esp + 0x18u) - MEM32(g_esp + 0x10u);
	f0 = (double)(int32_t)stack;
	stack = MEM32(g_esp + 0x1Cu) - MEM32(g_esp + 0x14u);
	vcSprite_width(ScrolledTextShadeSprite_VA) = (float)f0;
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	vcSprite_height(ScrolledTextShadeSprite_VA) = (float)(double)(int32_t)stack;
	eax = x86_call(vcObjectGet_entry, 0x000A4D5Fu, 2, type, name);
	bottom = 0x62u;
	right = 0x43u;
	top = 0x52u;
	vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA) = eax;
	left = 0x33u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4D76u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayTopLeftSprite_VA);
	element = ScrolledTextOverlayTopLeftSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4D9Fu, 2, type, name);
	bottom = 0x62u;
	right = 0x5Du;
	top = 0x52u;
	vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA) = eax;
	left = 0x4Du;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4DB6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayTopRightSprite_VA);
	element = ScrolledTextOverlayTopRightSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4DDCu, 2, type, name);
	bottom = 0x7Fu;
	right = 0x43u;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA) = eax;
	left = 0x33u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4DF3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayBottomLeftSprite_VA);
	element = ScrolledTextOverlayBottomLeftSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextA_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4E1Cu, 2, type, name);
	bottom = 0x7Fu;
	right = 0x5Du;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA) = eax;
	left = 0x4Du;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4E33u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayBottomRightSprite_VA);
	element = ScrolledTextOverlayBottomRightSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4E5Cu, 2, type, name);
	bottom = 0x6Fu;
	right = 0x43u;
	top = 0x62u;
	vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA) = eax;
	left = 0x33u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4E73u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlaySideEdgeSprite_VA);
	element = ScrolledTextOverlaySideEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4E99u, 2, type, name);
	bottom = 0x62u;
	right = 0x4Du;
	top = 0x52u;
	vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA) = eax;
	left = 0x43u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4EB0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayTopEdgeSprite_VA);
	element = ScrolledTextOverlayTopEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextB_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4ED9u, 2, type, name);
	bottom = 0x7Fu;
	right = 0x4Du;
	top = 0x6Fu;
	vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA) = eax;
	left = 0x43u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000A4EF0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ScrolledTextOverlayBottomEdgeSprite_VA);
	element = ScrolledTextOverlayBottomEdgeSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = ScrolledTextGUIMainMenuTgaTextC_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000A4F19u, 2, type, name);
	height = 0x41200000u;
	width = 0x41200000u;
	object = 0u;
	element = ScrolledTextFillSprite_VA;
	ScrolledTextOverlayFillTexture = eax;
	eax = UiElementInit(element, object, width, height);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The ScrolledTextElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ScrolledTextElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = ScrolledTextFillTexture;
	x86_call(vcObjectRelease_entry, 0x000A4F4Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	field = ScrolledTextFillSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextTopLeftSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextTopRightSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextBottomLeftSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextBottomRightSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextSideEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextTopEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextBottomEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	handle = ScrolledTextOverlayFillTexture;
	x86_call(vcObjectRelease_entry, 0x000A4FA7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	field = ScrolledTextOverlayTopLeftSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlayTopRightSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlayBottomLeftSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlayBottomRightSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlaySideEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlayTopEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextOverlayBottomEdgeSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
	field = ScrolledTextShadeSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_3);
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
	GameObjectType_startup(ScrolledTextElementType_VA) = 0xA4B10u;
	GameObjectType_shutdown(ScrolledTextElementType_VA) = 0xA4F40u;
	GameObjectType_state_machine(ScrolledTextElementType_VA) = 0xA49A0u;
	GameObjectFamily_types(family)[2] = ScrolledTextElementType_VA;
}

/* Sets the number of the text a ScrolledTextElement draws (its +0x28): the HUD's "GAME OVER", 0x36C. */
uint32_t ScrolledTextElementSetText(uint32_t element_handle, uint32_t text_number)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_text_number = 0;

	saved_text_number = text_number;
	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_size = 0;

	saved_size = size;
	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0;

	saved_arg1 = arg1;
	saved_arg2 = arg2;
	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_border_b = 0, saved_border_d = 0, saved_border_a = 0, saved_border_c = 0;

	saved_border_c = border_c;
	saved_border_a = border_a;
	saved_border_d = border_d;
	saved_border_b = border_b;
	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
	}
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_height = 0;

	saved_height = height;
	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_width = 0;

	saved_width = width;
	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t chosen = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
		chosen = ScrolledTextElement_chosen(scrolled_text_element);
		return chosen;
	}
	chosen = ScrolledTextElement_chosen(GameObjectLastObject);
	return chosen;
}

/* Gets the GameObject from object_handle and moves its rect at offset 4 by the delta between the float
   point at point and its top-left corner, so that the top-left becomes the point. */
void ScreenElementSetPosition(uint32_t object_handle, uint32_t point)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_2 = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_point = 0;

	saved_point = point;
	scrolled_text_element_handle = object_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
		scrolled_text_element_2 = scrolled_text_element;
	}
	else
		scrolled_text_element_2 = GameObjectLastObject;
	ebx = ScreenElement_rect(scrolled_text_element_2)[0];
	ebp = ScreenElement_rect(scrolled_text_element_2)[1];
	edi = x87_ftol((double)Vector3_x(saved_point)) - ebx;
	eax = x87_ftol(FLOAT_AT(saved_point + 8u)) - ebp;
	edx = ScreenElement_rect(scrolled_text_element_2)[2] + edi;
	ecx = ScreenElement_rect(scrolled_text_element_2)[3] + eax;
	ScreenElement_rect(scrolled_text_element_2)[0] = ebx + edi;
	ScreenElement_rect(scrolled_text_element_2)[1] = ebp + eax;
	ScreenElement_rect(scrolled_text_element_2)[2] = edx;
	ScreenElement_rect(scrolled_text_element_2)[3] = ecx;
}

/* Sets the background word (+0x54) of the ScrolledTextElement of a handle: 1 makes it draw the
   whole-screen sprite behind its box. ConfirmDialogScreenInit and ObjectivesScreenBuildElements set it
   to 1 on their box; MenuListScreenSetBackground and ControllerScreenSetBackdropShown are given 1 by the
   pause menu to the list's backdrop and the controller screen's text. */
void ScrolledTextElementSetBackground(uint32_t element_handle, uint32_t background)
{
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;
	uint32_t saved_background = 0;

	saved_background = background;
	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t ignored = 0, ignored_2 = 0, scrolled_text_element = 0, scrolled_text_element_handle = 0, scrolled_text_element_handle_2 = 0;

	scrolled_text_element_handle = element_handle;
	if (scrolled_text_element_handle != GameObjectLastHandle)
	{
		scrolled_text_element_handle_2 = scrolled_text_element_handle;
		GameObjectFromHandle(scrolled_text_element_handle_2, &scrolled_text_element, &ignored, &ignored_2);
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
	uint32_t color = 0, eax = 0, edx = 0, element = 0, ignored = 0, ignored_3 = 0, x = 0, y = 0;
	uint32_t stack = 0;

	color = (uint32_t)LetterboxElement_alpha(element_object) << 24;
	element = LetterboxSprite_VA;
	UiElementSetColor(element, color);
	edx = vcRect_bottom(vcViewportRect_VA);
	stack = (uint32_t)vcRect_right(vcViewportRect_VA) - vcRect_left(vcViewportRect_VA);
	vcSprite_width(LetterboxSprite_VA) = (float)(double)(int32_t)stack;
	eax = ScreenElement_rect(element_object)[3];
	stack = edx - eax;
	vcSprite_height(LetterboxSprite_VA) = (float)x87_round((double)(int32_t)stack + 6e+01);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[3] - 6e+01));
	x = float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA));
	element = LetterboxSprite_VA;
	QuadDrawClipped(element, x, y, &eax, &ignored, &ignored_3);
	y = float_to_bits((float)(double)(int32_t)vcRect_top(vcViewportRect_VA));
	x = float_to_bits((float)(double)(int32_t)vcRect_left(vcViewportRect_VA));
	element = LetterboxSprite_VA;
	QuadDrawClipped(element, x, y, &eax, &ignored, &ignored_3);
	return eax;
}

/* The LetterboxElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LetterboxElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, letterbox_element = 0, sender = 0, start = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			letterbox_element = object;
			LetterboxElementDraw(letterbox_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	with_camera = 0u;
	start = data;
	element_handle = handle;
	ScreenElementInitialize(element_handle, start, with_camera);
	MEM32(saved_object + 0x28u) = 0xFFu;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* Registers the LetterboxElement type (ScreenElement 21), two black bars the viewport's width, above and
   below: a camera node with its +0xE4 set keeps one while it is the camera (0x21CE10), and a cinema's
   timeline makes one (its event 5): fills its GameObjectType and stores it in its family. */
void LetterboxElement_Register(uint32_t family)
{
	uint32_t element = 0, game_object_family = 0, height = 0, object = 0, width = 0;

	game_object_family = family;
	height = 0x41200000u;
	width = 0x41200000u;
	object = 0u;
	GameObjectType_size(LetterboxElementType_VA) = 0x2Cu;
	GameObjectType_startup(LetterboxElementType_VA) = 0x59010u;
	GameObjectType_shutdown(LetterboxElementType_VA) = 0x59010u;
	GameObjectType_state_machine(LetterboxElementType_VA) = 0xC62B0u;
	GameObjectType_load(LetterboxElementType_VA) = 0u;
	GameObjectType_collect(LetterboxElementType_VA) = 0u;
	GameObjectType_version(LetterboxElementType_VA) = 0u;
	GameObjectType_flags(LetterboxElementType_VA) = 0u;
	element = LetterboxSprite_VA;
	GameObjectFamily_types(game_object_family)[21] = LetterboxElementType_VA;
	UiElementInit(element, object, width, height);
}

/* Lets go of LetterboxSprite, at the family's shutdown. */
uint32_t LetterboxSpriteRelease(uint32_t edx)
{
	uint32_t field = 0, ignored = 0;

	field = LetterboxSprite_VA;
	vcObjectReleaseField(field, &ignored, &edx);
	return edx;
}

/* Sends the draw message to the camera's letterbox, if there is one. */
void LetterboxDraw(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ignored = 0, letterbox_element_handle = 0, message_id = 0, sender = 0;

	eax = LetterboxElementHandle;
	if (eax != 0u)
	{
		data_size = 0u;
		data = 0u;
		letterbox_element_handle = eax;
		sender = 0u;
		message_id = 0x2EE2u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, letterbox_element_handle, data, data_size, arg5, &eax, p_ecx, &ignored, p_esi);
	}
	*p_eax = eax;
}

/* Destroys the camera's letterbox, if there is one. */
void LetterboxDestroy(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, letterbox_element_handle = 0, letterbox_element_handle_2 = 0;

	letterbox_element_handle = LetterboxElementHandle;
	if (letterbox_element_handle != 0u)
	{
		letterbox_element_handle_2 = letterbox_element_handle;
		GameObjectDestroy(letterbox_element_handle_2, &ignored, &ignored_2, &ignored_3);
		LetterboxElementHandle = 0u;
	}
}

/* Makes the camera's letterbox over vcScreenRect, unless there is one (LetterboxElementHandle). */
void LetterboxCreate(void)
{
	uint32_t eax = 0, family = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, start_data = 0, start_data_size = 0, to = 0, type = 0;

	g_esp = g_esp - 0x1Cu;
	if (LetterboxElementHandle == 0u)
	{
		x86_rep_stos32(g_esp, 0u, 7u);
		from = vcScreenRect_VA;
		to = g_esp;
		x86_call(vcRectCopy_entry, 0x000C6439u, 2, to, from);
		ignored = g_eax;
		ignored_2 = g_edx;
		start_data_size = 0x1Cu;
		start_data = g_esp;
		type = 0x15u;
		family = 0xCu;
		MEM32(g_esp + 0x18u) = 0u;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored_3, &ignored_2);
		LetterboxElementHandle = eax;
	}
	g_esp = g_esp + 0x1Cu;
}

/* Initializes an element with ScreenElementInitialize and sets its fields: +0x28 from the source's
   +0x18, +0x30 to the table 0x21CE60, +0x40 to 0x10, +0x44 to 0xFFC4CAD0, +0x48 to half of the float at
   0x21CE6C minus 7.0, and +0x4C to -1. */
void ButtonPromptElementStart(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t entry)
{
	uint32_t element_handle = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	with_camera = 0u;
	screen_element_start = edi;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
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
	uint32_t across = 0, bottom = 0, caption = 0, color = 0, color_2 = 0, down = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, indent_bits = 0, left = 0, manager = 0, number = 0, rect = 0, right = 0, size = 0, sprite = 0, sprite_2 = 0, text = 0, text_2 = 0, text_3 = 0, text_after = 0, text_colour = 0, top = 0, x = 0, x_2 = 0, y = 0, y_2 = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_44 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x10u;
	stack_44 = ButtonPromptElement_text(esi);
	eax = StringTableGet();
	manager = eax;
	number = stack_44;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
		manager = eax;
		number = stack_44;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
				size = stack_1C;
				eax = x86_call(vcTextSetSize_entry, 0x000C6620u, 1, size);
				x87_pop();
				text = edi;
				g_ecx = ignored;
				x86_call(vcTextWidth_entry, 0x000C6628u, 1, text);
				ignored = g_ecx;
				f0_2 = x87_pop();
				stack_18 = float_to_bits((float)f0_2);
				stack_30 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
				if (ebx != 0u)
				{
					text = ebx;
					g_ecx = ignored;
					x86_call(vcTextWidth_entry, 0x000C664Au, 1, text);
					ignored = g_ecx;
					f0_2 = x87_pop();
					text = edi;
					stack_20 = float_to_bits((float)x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)));
					x86_call(vcTextWidth_entry, 0x000C6657u, 1, text);
					ignored = g_ecx;
					f0_2 = x87_pop();
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round(x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_30)));
				}
			}
			stack_20 = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_20)) + x87_float(stack_18)));
			stack_24 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[1]);
			if (edi != 0u)
			{
				size = float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi));
				eax = x86_call(vcTextSetSize_entry, 0x000C6696u, 1, size);
				x87_pop();
				text_2 = edi;
				color_2 = 0xFF000000u;
				y = float_to_bits((float)x87_round(x87_float(stack_34) + 1.0));
				x = float_to_bits((float)x87_round(x87_float(stack_30) + 1.0));
				x86_call(vcTextDraw_entry, 0x000C66C4u, 4, x, y, color_2, text_2);
				ignored_3 = g_eax;
				ignored = g_ecx;
				text_2 = edi;
				text_colour = ButtonPromptElement_text_colour(esi);
				y = stack_34;
				x = stack_30;
				x86_call(vcTextDraw_entry, 0x000C66D8u, 4, x, y, text_colour, text_2);
				eax = g_eax;
				ignored = g_ecx;
			}
		}
		else
		{
			stack_20 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
			stack_24 = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[1]);
			if (edi != 0u)
			{
				ecx = stack_1C;
				size = ecx;
				eax = x86_call(vcTextSetSize_entry, 0x000C65C4u, 1, size);
				x87_pop();
				text = edi;
				g_ecx = ecx;
				x86_call(vcTextWidth_entry, 0x000C65CCu, 1, text);
				ecx = g_ecx;
				f0_2 = x87_pop();
				stack_18 = float_to_bits((float)f0_2);
				stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
				if (ebx != 0u)
				{
					text = ebx;
					x86_call(vcTextWidth_entry, 0x000C65E7u, 1, text);
					ecx = g_ecx;
					f0_2 = x87_pop();
					stack_28 = stack_34;
					stack_2C = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] - x87_round(f0_2 + x87_float(stack))));
				}
				stack_30 = float_to_bits((float)x87_round(x87_round(x87_float(stack_2C) - x87_float(stack_18)) - (double)(int32_t)ButtonPromptElement_text_size(esi)));
				if (edi != 0u)
				{
					size = float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi));
					eax = x86_call(vcTextSetSize_entry, 0x000C6696u, 1, size);
					x87_pop();
					text_2 = edi;
					color_2 = 0xFF000000u;
					y = float_to_bits((float)x87_round(x87_float(stack_34) + 1.0));
					x = float_to_bits((float)x87_round(x87_float(stack_30) + 1.0));
					x86_call(vcTextDraw_entry, 0x000C66C4u, 4, x, y, color_2, text_2);
					ignored_3 = g_eax;
					ignored = g_ecx;
					text_2 = edi;
					text_colour = ButtonPromptElement_text_colour(esi);
					y = stack_34;
					x = stack_30;
					x86_call(vcTextDraw_entry, 0x000C66D8u, 4, x, y, text_colour, text_2);
					eax = g_eax;
					ignored = g_ecx;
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
			size = ecx;
			eax = x86_call(vcTextSetSize_entry, 0x000C6556u, 1, size);
			x87_pop();
			stack_30 = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + FLOAT_AT(ButtonPromptElement_sprite(esi) + 8u)) + x87_float(stack)));
			stack_34 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + (double)ButtonPromptElement_text_y(esi)));
			if (ebx == 0u)
			{
				if (edi != 0u)
				{
					size = float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi));
					eax = x86_call(vcTextSetSize_entry, 0x000C6696u, 1, size);
					x87_pop();
					text_2 = edi;
					color_2 = 0xFF000000u;
					y = float_to_bits((float)x87_round(x87_float(stack_34) + 1.0));
					x = float_to_bits((float)x87_round(x87_float(stack_30) + 1.0));
					x86_call(vcTextDraw_entry, 0x000C66C4u, 4, x, y, color_2, text_2);
					ignored_3 = g_eax;
					ignored = g_ecx;
					text_2 = edi;
					text_colour = ButtonPromptElement_text_colour(esi);
					y = stack_34;
					x = stack_30;
					x86_call(vcTextDraw_entry, 0x000C66D8u, 4, x, y, text_colour, text_2);
					eax = g_eax;
					ignored = g_ecx;
				}
			}
			else
			{
				text = edi;
				x86_call(vcTextWidth_entry, 0x000C6584u, 1, text);
				ecx = g_ecx;
				f0_2 = x87_pop();
				stack_28 = stack_34;
				stack_2C = float_to_bits((float)x87_round(x87_round(f0_2 + (double)(int32_t)ButtonPromptElement_text_size(esi)) + x87_float(stack_30)));
				if (edi != 0u)
				{
					size = float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi));
					eax = x86_call(vcTextSetSize_entry, 0x000C6696u, 1, size);
					x87_pop();
					text_2 = edi;
					color_2 = 0xFF000000u;
					y = float_to_bits((float)x87_round(x87_float(stack_34) + 1.0));
					x = float_to_bits((float)x87_round(x87_float(stack_30) + 1.0));
					x86_call(vcTextDraw_entry, 0x000C66C4u, 4, x, y, color_2, text_2);
					ignored_3 = g_eax;
					ignored = g_ecx;
					text_2 = edi;
					text_colour = ButtonPromptElement_text_colour(esi);
					y = stack_34;
					x = stack_30;
					x86_call(vcTextDraw_entry, 0x000C66D8u, 4, x, y, text_colour, text_2);
					eax = g_eax;
					ignored = g_ecx;
				}
			}
		}
	}
	if (ebx != 0u)
	{
		size = float_to_bits((float)(double)(int32_t)ButtonPromptElement_text_size(esi));
		eax = x86_call(vcTextSetSize_entry, 0x000C66EBu, 1, size);
		x87_pop();
		text_2 = ebx;
		color_2 = 0xFF000000u;
		y = float_to_bits((float)x87_round(x87_float(stack_28) + 1.0));
		x = float_to_bits((float)x87_round(x87_float(stack_2C) + 1.0));
		x86_call(vcTextDraw_entry, 0x000C6719u, 4, x, y, color_2, text_2);
		ignored_3 = g_eax;
		ignored = g_ecx;
		text_2 = ebx;
		text_colour = ButtonPromptElement_text_colour(esi);
		y = stack_28;
		x = stack_2C;
		x86_call(vcTextDraw_entry, 0x000C672Du, 4, x, y, text_colour, text_2);
		ignored_3 = g_eax;
		ignored = g_ecx;
	}
	y_2 = stack_24;
	x_2 = stack_20;
	sprite = ButtonPromptElement_sprite(esi);
	QuadDrawClipped(sprite, x_2, y_2, &ignored_3, &ignored, &ignored_2);
	if (ButtonPromptElement_caption(esi) >= 0)
	{
		sprite_2 = ButtonPromptElement_sprite(esi);
		bottom = x87_ftol(x87_round(x87_float(stack_24) + FLOAT_AT(sprite_2 + 0xCu)));
		right = x87_ftol(x87_round(x87_float(stack_20) + FLOAT_AT(sprite_2 + 8u)));
		top = x87_ftol(x87_float(stack_24));
		left = x87_ftol(x87_float(stack_20));
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000C678Cu, 5, rect, left, top, right, bottom);
		down = 1u;
		across = 1u;
		rect = g_esp;
		ignored_3 = x86_call(vcRectOffset_entry, 0x000C679Au, 3, rect, across, down);
		caption = ButtonPromptElement_caption(esi);
		manager = ebp;
		vcStringManagerGetText(manager, caption, &eax, &ignored, &ignored_2);
		text_3 = eax;
		color = 0xFF000000u;
		rect = g_esp;
		flags = 3u;
		indent_bits = 0u;
		ignored_3 = x86_call(vcTextDrawInRect_entry, 0x000C67BEu, 5, rect, color, text_3, flags, indent_bits);
		down = 0xFFFFFFFFu;
		across = 0xFFFFFFFFu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectOffset_entry, 0x000C67CCu, 3, rect, across, down);
		caption = ButtonPromptElement_caption(esi);
		manager = ebp;
		vcStringManagerGetText(manager, caption, &eax, &ignored, &ignored_2);
		text_3 = eax;
		color = 0xFFC4CAD0u;
		rect = g_esp;
		flags = 3u;
		indent_bits = 0u;
		ignored_3 = x86_call(vcTextDrawInRect_entry, 0x000C67F0u, 5, rect, color, text_3, flags, indent_bits);
	}
	g_esp = g_esp + 0x10u;
}

/* The ButtonPromptElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ButtonPromptElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t button_prompt_element = 0, data_2 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			button_prompt_element = object;
			ButtonPromptElementDraw(button_prompt_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	button_prompt_element = object;
	game_object_entry_2 = game_object_entry;
	ButtonPromptElementStart(handle, button_prompt_element, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* The ButtonPromptElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ButtonPromptElement_Startup(void)
{
	uint32_t bottom = 0, destination = 0, eax = 0, element = 0, esi = 0, flip_x = 0, flip_y = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, source = 0, top = 0, type = 0;

	name = GUIXboxButtonsTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000C68B0u, 2, type, name);
	bottom = 0x3Fu;
	right = 0x63u;
	top = 0x20u;
	esi = eax;
	left = 0x4Au;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C68C4u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x3Fu;
	right = 0x7Fu;
	top = 0x20u;
	left = 0x66u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C68EAu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(1);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x1Eu;
	right = 0x61u;
	top = 1u;
	left = 0x49u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C6913u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(2);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x3Fu;
	right = 0x2Bu;
	top = 0x20u;
	left = 0x12u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C6939u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(3);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x3Fu;
	right = 0x47u;
	top = 0x20u;
	left = 0x2Eu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C6962u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(4);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x1Eu;
	right = 0x7Fu;
	top = 1u;
	left = 0x67u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C6988u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(5);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x1Au;
	right = 0x14u;
	top = 0u;
	left = 0u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C69B1u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(8);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x1Au;
	right = 0x2Au;
	top = 0u;
	left = 0x16u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C69D7u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(9);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0xEu;
	right = 0x44u;
	top = 2u;
	left = 0x30u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C6A00u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = esi;
	element = ButtonPromptSprites(10);
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	source = ButtonPromptSprites(3);
	destination = ButtonPromptSprites(6);
	vcObjectCopyConstruct(destination, source);
	source = ButtonPromptSprites(4);
	destination = ButtonPromptSprites(7);
	vcObjectCopyConstruct(destination, source);
	source = ButtonPromptSprites(1);
	destination = ButtonPromptSprites(11);
	eax = vcObjectCopyConstruct(destination, source);
	handle = esi;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000C6A4Au, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The ButtonPromptElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ButtonPromptElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = ButtonPromptSprites_VA;
	do
	{
		eax = MEM32(esi);
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000C6A6Eu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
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
	GameObjectType_startup(ButtonPromptElementType_VA) = 0xC68A0u;
	GameObjectType_shutdown(ButtonPromptElementType_VA) = 0xC6A60u;
	GameObjectType_state_machine(ButtonPromptElementType_VA) = 0xC6800u;
	GameObjectFamily_types(family)[22] = ButtonPromptElementType_VA;
}

/* Resolves element_handle through GameObjectFromHandle (or GameObjectLastObject for
   GameObjectLastHandle) and, when button is a valid element index, stores the index at +0x2C, the
   element pointer into the array at 0x21CE60 at +0x30, and -1 at +0x4C. */
uint32_t ButtonPromptElementSetButton(uint32_t element_handle, uint32_t button)
{
	uint32_t button_prompt_element = 0, button_prompt_element_handle = 0, button_prompt_element_handle_2 = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_button = 0;

	saved_button = button;
	button_prompt_element_handle = element_handle;
	if (button_prompt_element_handle != GameObjectLastHandle)
	{
		button_prompt_element_handle_2 = button_prompt_element_handle;
		GameObjectFromHandle(button_prompt_element_handle_2, &button_prompt_element, &ignored, &ignored_2);
	}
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
	uint32_t button_prompt_element = 0, button_prompt_element_handle = 0, button_prompt_element_handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_layout = 0;

	saved_layout = layout;
	button_prompt_element_handle = element_handle;
	if (button_prompt_element_handle != GameObjectLastHandle)
	{
		button_prompt_element_handle_2 = button_prompt_element_handle;
		GameObjectFromHandle(button_prompt_element_handle_2, &button_prompt_element, &ignored, &ignored_2);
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
	uint32_t eax_2 = 0, ecx = 0, element_handle = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;

	screen_element_start = screen_start;
	ebx = 0u;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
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
	uint32_t across = 0, alignment = 0, alpha = 0, color = 0, color_2 = 0, count = 0, destination = 0, down = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, element = 0, enabled = 0, flags = 0, from = 0, game_object_entry = 0, icon_overlay = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, indent_bits = 0, kind = 0, manager = 0, number = 0, rect = 0, shown = 0, shown_2 = 0, size = 0, source = 0, text = 0, text_2 = 0, text_3 = 0, text_label_element = 0, to = 0, vc_sprite = 0, x = 0, x_2 = 0, y = 0, y_2 = 0;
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
		size = MEM32(g_esp + 8u);
		eax_2 = x86_call(vcTextSetSize_entry, 0x000C6C17u, 1, size);
		x87_pop();
		MEM32(g_esp + 8u) = TextLabelElement_text(text_label_element);
		eax_2 = StringTableGet();
		MEM32(g_esp + 4u) = eax_2;
		manager = MEM32(g_esp + 4u);
		number = MEM32(g_esp + 8u);
		vcStringManagerGetText(manager, number, &eax_2, &ignored, &ignored_2);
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
					element = MEM32(g_esp);
					x_2 = MEM32(g_esp + 4u);
					y_2 = MEM32(g_esp + 8u);
					QuadDrawClipped(element, x_2, y_2, &ignored_3, &ignored, &ignored_2);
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
				element = MEM32(g_esp);
				x_2 = MEM32(g_esp + 4u);
				y_2 = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x_2, y_2, &ignored_3, &ignored, &ignored_2);
			}
		}
		eax_2 = ScreenElement_rect(text_label_element)[1];
		MEM32(g_esp + 0x20u) = ((int32_t)(ScreenElement_rect(text_label_element)[3] - eax_2) >> 1) + eax_2;
		MEMF(g_esp + 0x20u) = (float)(double)(int32_t)MEM32(g_esp + 0x20u);
		x86_call(vcTextGetSize_entry, 0x000C6D1Eu, 0);
		f0 = x87_pop();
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
			element = MEM32(g_esp);
			x_2 = MEM32(g_esp + 4u);
			y_2 = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x_2, y_2, &ignored_3, &ignored, &ignored_2);
			icon_overlay = TextLabelElement_icon_overlay(text_label_element);
			if (icon_overlay != 0u)
			{
				MEM32(g_esp + 8u) = edi_2;
				MEM32(g_esp + 4u) = ebx_2;
				MEM32(g_esp) = icon_overlay;
				element = MEM32(g_esp);
				x_2 = MEM32(g_esp + 4u);
				y_2 = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x_2, y_2, &ignored_3, &ignored, &ignored_2);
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
				text = MEM32(g_esp + 8u);
				x86_call(vcTextWidth_entry, 0x000C6E00u, 1, text);
				ecx = g_ecx;
				f0 = x87_pop();
				MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x1Cu) - x87_round(f0 * 0.5));
				L_0C6E5A = true;
			}
		}
		if (!L_0C6E5A && !L_0C6E5A && (alignment == 8u || alignment == 0x10u))
		{
			MEM32(g_esp + 8u) = text_label_element + 4u;
			MEM32(g_esp + 4u) = g_esp + 0x30u;
			edi_2 = 2u;
			to = MEM32(g_esp + 4u);
			from = MEM32(g_esp + 8u);
			x86_call(vcRectCopy_entry, 0x000C7024u, 2, to, from);
			ignored_3 = g_eax;
			ignored_2 = g_edx;
			ecx = MEM32(g_esp + 0x38u);
			alignment = TextLabelElement_alignment(text_label_element);
			MEM32(g_esp + 0x30u) = MEM32(g_esp + 0x24u);
			MEM32(g_esp + 0x38u) = ecx - 0x14u;
			if (alignment == 0x10u)
				edi_2 = 3u;
			MEM32(g_esp + 8u) = 2u;
			MEM32(g_esp + 4u) = 2u;
			MEM32(g_esp) = g_esp + 0x30u;
			rect = MEM32(g_esp);
			across = MEM32(g_esp + 4u);
			down = MEM32(g_esp + 8u);
			ignored_3 = x86_call(vcRectOffset_entry, 0x000C7055u, 3, rect, across, down);
			indent_bits = 0u;
			flags = edi_2;
			text_2 = ebx_2;
			color = 0xFF191919u;
			rect = g_esp + 0x30u;
			ignored_3 = x86_call(vcTextDrawInRect_entry, 0x000C7068u, 5, rect, color, text_2, flags, indent_bits);
			down = 0xFFFFFFFEu;
			across = 0xFFFFFFFEu;
			rect = g_esp + 0x30u;
			ignored_3 = x86_call(vcRectOffset_entry, 0x000C7076u, 3, rect, across, down);
			indent_bits = 0u;
			flags = edi_2;
			text_2 = ebx_2;
			color = ebp_2;
			rect = g_esp + 0x30u;
			ignored_3 = x86_call(vcTextDrawInRect_entry, 0x000C7085u, 5, rect, color, text_2, flags, indent_bits);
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
					text = MEM32(g_esp + 8u);
					x86_call(vcTextWidth_entry, 0x000C6E32u, 1, text);
					vc_sprite = g_ecx;
					f0 = x87_pop();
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
				destination = MEM32(g_esp);
				source = MEM32(g_esp + 4u);
				count = MEM32(g_esp + 8u);
				x86_call(crt_strncpy, 0x000C6EC7u, 3, destination, source, count);
				edx = g_edx;
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x20u) + 1.0);
				shown = TextLabelElement_shown(text_label_element);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = 0x40191919u;
				MEMF(g_esp) = (float)f0_2;
				MEM8(g_esp + 0x40u + shown) = 0u;
				x = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x1Cu) + 1.0));
				y = MEM32(g_esp);
				color_2 = MEM32(g_esp + 4u);
				text_3 = MEM32(g_esp + 8u);
				x86_call(vcTextDraw_entry, 0x000C6EFFu, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ebx_2 = MEM32(g_esp + 0x20u);
				text_3 = g_esp + 0x40u;
				edi_2 = ebp_2 | 0x40000000u;
				color_2 = edi_2;
				y = ebx_2;
				x = MEM32(g_esp + 0x1Cu);
				MEM32(g_esp + 0x24u) = edi_2;
				x86_call(vcTextDraw_entry, 0x000C6F20u, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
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
				x = float_to_bits((float)f0_2);
				y = MEM32(g_esp);
				color_2 = MEM32(g_esp + 4u);
				text_3 = MEM32(g_esp + 8u);
				x86_call(vcTextDraw_entry, 0x000C6FABu, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x1Cu) - 8.0);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = ebp_2 | 0x64000000u;
				MEM32(g_esp) = ebx_2;
				x = float_to_bits((float)f0_2);
				y = MEM32(g_esp);
				color_2 = MEM32(g_esp + 4u);
				text_3 = MEM32(g_esp + 8u);
				x86_call(vcTextDraw_entry, 0x000C6FD0u, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x1Cu) - 5.0);
				MEM32(g_esp + 8u) = g_esp + 0x40u;
				MEM32(g_esp + 4u) = ebp_2 | 0x80000000u;
				MEM32(g_esp) = ebx_2;
				x = float_to_bits((float)f0_2);
				y = MEM32(g_esp);
				color_2 = MEM32(g_esp + 4u);
				text_3 = MEM32(g_esp + 8u);
				x86_call(vcTextDraw_entry, 0x000C6FF5u, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
				text_3 = g_esp + 0x40u;
				color_2 = ebp_2 | 0xC8000000u;
				y = ebx_2;
				x = MEM32(g_esp + 0x1Cu);
				x86_call(vcTextDraw_entry, 0x000C700Cu, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
			}
			else
			{
				f0_2 = x87_round(FLOAT_AT(g_esp + 0x20u) + 1.0);
				edx = (uint32_t)TextLabelElement_alpha(text_label_element) << 24;
				MEM32(g_esp + 8u) = ebx_2;
				MEM32(g_esp + 4u) = edx | 0x191919u;
				MEMF(g_esp) = (float)f0_2;
				x = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x1Cu) + 1.0));
				y = MEM32(g_esp);
				color_2 = MEM32(g_esp + 4u);
				text_3 = MEM32(g_esp + 8u);
				x86_call(vcTextDraw_entry, 0x000C6EA1u, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
				text_3 = ebx_2;
				color_2 = ebp_2;
				y = MEM32(g_esp + 0x20u);
				x = MEM32(g_esp + 0x1Cu);
				x86_call(vcTextDraw_entry, 0x000C6EB2u, 4, x, y, color_2, text_3);
				ignored_3 = g_eax;
				ignored = g_ecx;
			}
		}
		MEM32(g_esp + 8u) = 0xBF800000u;
		size = MEM32(g_esp + 8u);
		ignored_3 = x86_call(vcTextSetSize_entry, 0x000C7092u, 1, size);
		x87_pop();
	}
	g_esp = g_esp + 0x80u;
}

/* The TextLabelElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TextLabelElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebx_2 = 0, edx = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_3 = 0, manager = 0, number = 0, screen_start = 0, sender = 0, state_2 = 0, text_label_element = 0, text_label_element_2 = 0;
	uint32_t stack = 0, saved_object = 0;

	saved_object = object;
	state_2 = state;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		ebx_2 = 0u;
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				eax = 0u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				text_label_element = object;
				stack = TextLabelElement_text(text_label_element);
				eax = StringTableGet();
				manager = eax;
				number = stack;
				vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_3);
				edx = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != ebx_2);
				TextLabelElement_shown(text_label_element) = eax - edx;
				GameObjectEntry_timer(game_object_entry) = -1;
				eax = 1u;
				return eax;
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
				eax = 1u;
				return eax;
			}
		}
		if (id != 0x2EE3u)
		{
			if (id != 0x2EE4u)
			{
				eax = 0u;
				return eax;
			}
			element_handle = handle;
			ScreenElementDeselect(element_handle);
			eax = 1u;
			return eax;
		}
		edx = GameObjectEntry_flags(game_object_entry) | 1u;
		element_handle = handle;
		GameObjectEntry_next_state(game_object_entry) = ebx_2;
		GameObjectEntry_flags(game_object_entry) = edx;
		ScreenElementSelect(element_handle);
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		text_label_element = object;
		screen_start = data;
		TextLabelElementStart(handle, text_label_element, game_object_entry, screen_start);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu || id == 0x2EE0u || id == 0x2EE1u)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2EE2u)
	{
		text_label_element_2 = object;
		game_object_entry_2 = game_object_entry;
		TextLabelElementDraw(text_label_element_2, ebx, ebp, sender, game_object_entry, game_object_entry_2);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	element_handle = handle;
	ScreenElementFreeCamera(state_2, element_handle);
	text_label_element_2 = saved_object;
	TextLabelElement_icon(text_label_element_2) = 0u;
	TextLabelElement_icon_overlay(text_label_element_2) = 0u;
	eax = 1u;
	return eax;
}

/* The TextLabelElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t TextLabelElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = GUIMainMenuTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000C723Fu, 2, type, name);
	bottom = 0x4Bu;
	right = 0xFEu;
	top = 0x24u;
	vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000C7259u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TextLabelElementGUIMainMenuBackSprite_VA);
	element = TextLabelElementGUIMainMenuBackSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = GUIMainMenuTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000C727Fu, 2, type, name);
	bottom = 0x70u;
	right = 0x51u;
	top = 0x61u;
	vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA) = eax;
	left = 0x3Fu;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000C7296u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TextLabelElementGUIMainMenuAlphaSprite_VA);
	element = TextLabelElementGUIMainMenuAlphaSprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TextLabelElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t TextLabelElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = TextLabelElementGUIMainMenuBackSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = TextLabelElementGUIMainMenuAlphaSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(TextLabelElementType_VA) = 0xC7230u;
	GameObjectType_shutdown(TextLabelElementType_VA) = 0xC72C0u;
	GameObjectType_state_machine(TextLabelElementType_VA) = 0xC70A0u;
	GameObjectFamily_types(family)[1] = TextLabelElementType_VA;
}

/* Resolves the handle element_handle and stores the string id text_number at +0x28 and arg2 at +0x3C
   while clearing the text length +0x30. */
void TextLabelElementSetText(uint32_t element_handle, uint32_t text_number, uint32_t alignment, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_alignment = 0, saved_text_number = 0;

	saved_text_number = text_number;
	saved_alignment = alignment;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
	}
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
	uint32_t ignored = 0, ignored_2 = 0, text = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;

	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		text = TextLabelElement_text(text_label_element);
		return text;
	}
	text = TextLabelElement_text(GameObjectLastObject);
	return text;
}

/* Resolves the handle element_handle, returns the previous value of the float at +0x2C and writes size
   there. */
double TextLabelElementSetSize(uint32_t element_handle, uint32_t size)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_size = 0;
	double size_2 = 0;

	saved_size = size;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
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
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, manager = 0, number = 0, text_label_element = 0, text_label_element_2 = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_eax = 0, saved_clear_length = 0;

	saved_clear_length = clear_length;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		text_label_element_2 = text_label_element;
	}
	else
		text_label_element_2 = GameObjectLastObject;
	eax = saved_clear_length;
	if (eax != 0u)
	{
		TextLabelElement_shown(text_label_element_2) = 0;
		*p_eax = eax;
		return;
	}
	eax = TextLabelElement_text(text_label_element_2);
	if ((int32_t)eax < 0)
	{
		*p_eax = eax;
		return;
	}
	saved_eax = eax;
	eax = StringTableGet();
	manager = eax;
	number = saved_eax;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	eax -= edx;
	TextLabelElement_shown(text_label_element_2) = eax;
	TextLabelElement_alpha(text_label_element_2) = 0xFF;
	*p_eax = eax;
}

/* Sets the sprite a TextLabelElement draws before its text (+0x40). */
void TextLabelElementSetIcon(uint32_t element_handle, uint32_t icon)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_icon = 0;

	saved_icon = icon;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon(text_label_element) = saved_icon;
		return;
	}
	TextLabelElement_icon(GameObjectLastObject) = icon;
}

/* Sets the sprite a TextLabelElement draws over its icon (+0x44). */
void TextLabelElementSetIconOverlay(uint32_t element_handle, uint32_t icon_overlay)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_icon_overlay = 0;

	saved_icon_overlay = icon_overlay;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_icon_overlay(text_label_element) = saved_icon_overlay;
		return;
	}
	TextLabelElement_icon_overlay(GameObjectLastObject) = icon_overlay;
}

/* Sets how a TextLabelElement is drawn while chosen (+0x38: 0 or 2 draw a quad behind it). */
void TextLabelElementSetKind(uint32_t element_handle, uint32_t kind)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_kind = 0;

	saved_kind = kind;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_kind(text_label_element) = saved_kind;
		return;
	}
	TextLabelElement_kind(GameObjectLastObject) = kind;
}

/* Sets whether a TextLabelElement is enabled (+0x48); a disabled one is drawn in a dull teal. */
void TextLabelElementSetEnabled(uint32_t element_handle, uint32_t enabled)
{
	uint32_t ignored = 0, ignored_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_enabled = 0;

	saved_enabled = enabled;
	text_label_element_handle = element_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
		TextLabelElement_enabled(text_label_element) = saved_enabled;
		return;
	}
	TextLabelElement_enabled(GameObjectLastObject) = enabled;
}

/* Reads the game object's text index, fetches the text through StringTableGet and
   vcStringManagerGetText, and returns the width vcTextWidthN measures for it with count. */
double TextLabelElementGetTextWidth(uint32_t object_handle, uint32_t count)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, length = 0, manager = 0, number = 0, text = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t stack = 0, stack_8 = 0, saved_count = 0;
	double f0 = 0;

	saved_count = count;
	text_label_element_handle = object_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored, &ignored_2);
	}
	else
		text_label_element = GameObjectLastObject;
	stack = saved_count;
	stack_8 = TextLabelElement_text(text_label_element);
	eax = StringTableGet();
	manager = eax;
	number = stack_8;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	text = eax;
	length = stack;
	x86_call(vcTextWidthN_entry, 0x000C7539u, 2, text, length);
	f0 = x87_pop();
	return f0;
}

/* Interns text in the string table via StringTableGet, vcObjectCacheFindStringEntryIndex and
   ObjectAddString, then stores the resulting index and arg2 in the game object's text fields and clears
   its third text field. */
uint32_t TextLabelElementSetString(uint32_t object_handle, uint32_t text, uint32_t alignment)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, name = 0, search_handle = 0, text_2 = 0, text_label_element = 0, text_label_element_handle = 0, text_label_element_handle_2 = 0;
	uint32_t saved_ebx = 0, saved_alignment = 0, saved_text = 0, saved_object_handle = 0;

	saved_object_handle = object_handle;
	saved_text = text;
	saved_alignment = alignment;
	eax = StringTableGet();
	ebx = saved_text;
	esi = eax;
	text = ebx;
	object_handle = esi;
	eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		saved_ebx = ebx;
		search_handle = esi;
		eax = vcGenerateUniqueRandomName(search_handle);
		name = eax;
		object_handle = esi;
		text_2 = saved_ebx;
		ObjectAddString(object_handle, name, text_2, &eax, &ignored);
		edi = eax;
	}
	text_label_element_handle = saved_object_handle;
	if (text_label_element_handle != GameObjectLastHandle)
	{
		text_label_element_handle_2 = text_label_element_handle;
		GameObjectFromHandle(text_label_element_handle_2, &text_label_element, &ignored_2, &ignored);
	}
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
	uint32_t color = 0, colour = 0, esi = 0, ignored = 0, ignored_2 = 0, size = 0, text = 0, text_2 = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0;

	esi = timer_element;
	if (TimerElement_visible(esi) != 0u)
	{
		x86_call(vcTextGetSize_entry, 0x000D19EAu, 0);
		f0 = x87_pop();
		stack = float_to_bits((float)f0);
		size = TimerElement_size_BITS(esi);
		timer_element = x86_call(vcTextSetSize_entry, 0x000D19FAu, 1, size);
		x87_pop();
		colour = TimerElement_colour(esi);
		esi += 0x2Cu;
		text = esi;
		x86_call(vcTextWidth_entry, 0x000D1A08u, 1, text);
		ecx = g_ecx;
		f0 = x87_pop();
		stack_8 = 0x140u - x87_ftol(x87_round(f0 * 0.5));
		text_2 = esi;
		color = 0xFF000000u;
		y = 0x42240000u;
		stack_8 = float_to_bits((float)(double)(int32_t)stack_8);
		x = float_to_bits((float)x87_round(x87_float(stack_8) + 1.0));
		x86_call(vcTextDraw_entry, 0x000D1A47u, 4, x, y, color, text_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
		text_2 = esi;
		color = colour;
		y = 0x42200000u;
		x = stack_8;
		x86_call(vcTextDraw_entry, 0x000D1A58u, 4, x, y, color, text_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
		size = stack;
		ignored = x86_call(vcTextSetSize_entry, 0x000D1A62u, 1, size);
		x87_pop();
	}
}

/* The TimerElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TimerElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, data_3 = 0, eax = 0, ecx = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0, start = 0, timer_element = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			data_2 = data;
			timer_element = object;
			TimerElementDraw(timer_element, data_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	data_3 = data;
	with_camera = 0u;
	start = data_3;
	element_handle = handle;
	ScreenElementInitialize(element_handle, start, with_camera);
	ecx = MEM32(data_3 + 0x18u);
	timer_element = saved_object;
	MEM8(TimerElement_text_VA(timer_element)) = 0u;
	TimerElement_colour(timer_element) = 0u;
	TimerElement_size_BITS(timer_element) = 0u;
	TimerElement_visible(timer_element) = 0u;
	TimerElement_player_handle(timer_element) = ecx;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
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
	GameObjectType_startup(TimerElementType_VA) = 0x59010u;
	GameObjectType_shutdown(TimerElementType_VA) = 0x59010u;
	GameObjectType_state_machine(TimerElementType_VA) = 0xD1A70u;
	GameObjectFamily_types(family)[11] = TimerElementType_VA;
}

/* Copies a text of under 80 characters into a TimerElement, with its colour, its size and whether it
   shows. */
void TimerElementSetText(uint32_t element_handle, uint32_t text_buffer, uint32_t colour, uint32_t size, uint32_t visible, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint8_t ecx = 0, edx_2 = 0;
	uint32_t eax = 0, ecx_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, text_buffer_2 = 0, timer_element_handle = 0, timer_element_handle_2 = 0;
	uint32_t saved_visible = 0, saved_size = 0, saved_colour = 0;

	saved_colour = colour;
	saved_size = size;
	saved_visible = visible;
	text_buffer_2 = text_buffer;
	eax = text_buffer_2;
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
	timer_element_handle = element_handle;
	if (timer_element_handle != GameObjectLastHandle)
	{
		timer_element_handle_2 = timer_element_handle;
		GameObjectFromHandle(timer_element_handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx_2 = text_buffer_2;
	esi = eax + 0x2Cu - text_buffer_2;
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
	uint32_t ignored = 0, ignored_2 = 0, timer_element = 0, timer_element_handle = 0, timer_element_handle_2 = 0;
	uint32_t saved_visible = 0;

	saved_visible = visible;
	timer_element_handle = element_handle;
	if (timer_element_handle != GameObjectLastHandle)
	{
		timer_element_handle_2 = timer_element_handle;
		GameObjectFromHandle(timer_element_handle_2, &timer_element, &ignored, &ignored_2);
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
	uint32_t eax = 0, ecx_2 = 0, edi = 0, edx = 0, flash_count = 0, handle = 0, ignored = 0, ignored_2 = 0, message_portrait_element = 0, time_2 = 0;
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
				SpeechIsLoadedThunk(&eax, &ecx);
				MessagePortraitElement_stream_ready(message_portrait_element) = eax;
				eax = time_2 + 0x63u;
				MessagePortraitElement_start_time(message_portrait_element) = eax;
			}
		}
		else
		{
			handle = eax;
			g_eax = eax;
			x86_call(vcObjectRelease_entry, 0x000D1C52u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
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
void MessagePortraitDraw(uint32_t esi)
{
	uint32_t bottom = 0, edi = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, in_cinema = 0, left = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0;

	edi = esi + 0x2Cu;
	g_esp = g_esp - 0x10u;
	if (UiElement_object(MessagePortraitElement_picture_VA(esi)) != 0u && MessagePortraitElement_opening(esi) != 0u)
	{
		bottom = 0x80u;
		right = MessagePortraitElement_picture_width(esi) + 0xFu;
		top = 0u;
		left = 0u;
		rect_2 = g_esp;
		ignored = x86_call(vcRectSet_entry, 0x000D1E37u, 5, rect_2, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect = g_esp;
		object = MEM32(edi);
		element = edi;
		UiElementSetBoundsFromObject(ignored, element, object, rect, flip_x, flip_y);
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
		x = float_to_bits((float)f0);
		element = edi;
		y = stack_1C;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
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
		element = stack_20;
		x = stack_1C;
		y = stack_18;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		y = float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[9] - (double)(int32_t)MessagePortraitElement_corner_slide_y(esi)));
		x = float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[8] + (double)(int32_t)MessagePortraitElement_corner_slide_x(esi)));
		element = MessagePortraitPiece2Sprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		y = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[5]);
		x = float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[4] + (double)(int32_t)MessagePortraitElement_top_slide(esi)));
		element = MessagePortraitPiece3Sprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		if (MessagePortraitElement_flash_on(esi) != 0u)
		{
			y = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[13]);
			x = float_to_bits((float)x87_round((double)(int32_t)MessagePortraitElement_piece_rects(esi)[12] + (double)(int32_t)MessagePortraitElement_top_slide(esi)));
			element = MessagePortraitPiece4Sprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		g_esp = g_esp + 0x10u;
		return;
	}
	element = stack_20;
	x = stack_1C;
	y = stack_18;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	y = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[9]);
	x = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[8]);
	element = MessagePortraitPiece2Sprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	y = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[5]);
	x = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[4]);
	element = MessagePortraitPiece3Sprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	if (MessagePortraitElement_flash_on(esi) == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	y = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[13]);
	x = float_to_bits((float)(double)(int32_t)MessagePortraitElement_piece_rects(esi)[12]);
	element = MessagePortraitPiece4Sprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x10u;
}

/* The MessagePortraitElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MessagePortraitElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000D1FFFu, 2, type, name);
	bottom = 0xF2u;
	right = 0x95u;
	top = 0xC7u;
	vcSprite_texture(MessagePortraitPiece1Sprite_VA) = eax;
	left = 0x75u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000D201Fu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessagePortraitPiece1Sprite_VA);
	element = MessagePortraitPiece1Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000D2045u, 2, type, name);
	bottom = 0xF3u;
	right = 0xBFu;
	top = 0xC7u;
	vcSprite_texture(MessagePortraitPiece3Sprite_VA) = eax;
	left = 0xACu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000D2068u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessagePortraitPiece3Sprite_VA);
	element = MessagePortraitPiece3Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000D2091u, 2, type, name);
	bottom = 0xB9u;
	right = 0x17u;
	top = 0xB3u;
	vcSprite_texture(MessagePortraitPiece2Sprite_VA) = eax;
	left = 0xBu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000D20AEu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessagePortraitPiece2Sprite_VA);
	element = MessagePortraitPiece2Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000D20D7u, 2, type, name);
	bottom = 0x80u;
	right = 0x84u;
	top = 0x7Bu;
	vcSprite_texture(MessagePortraitPiece4Sprite_VA) = eax;
	left = 0x7Fu;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000D20F4u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessagePortraitPiece4Sprite_VA);
	element = MessagePortraitPiece4Sprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MessagePortraitElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MessagePortraitElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = vcSprite_texture(MessagePortraitPiece1Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000D212Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(MessagePortraitPiece3Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000D2137u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(MessagePortraitPiece2Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000D2143u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = vcSprite_texture(MessagePortraitPiece4Sprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000D214Eu, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	return eax;
}

/* Gets the HUD piece object from its handle with GameObjectFromHandle, sets its rect either from a
   default or from the given texture via UiElementSetBoundsFromObject, and sets its display timers from
   vcGameTime. */
void MessagePortraitShow(uint32_t element_handle, uint32_t picture, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t bottom = 0, eax = 0, edi = 0, element = 0, element_handle_2 = 0, esi = 0, flip_x = 0, flip_y = 0, handle = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, width = 0;
	uint32_t saved_delay_ms = 0, saved_picture = 0;

	g_esp = g_esp - 0x10u;
	saved_picture = picture;
	saved_delay_ms = delay_ms;
	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_picture;
	if (edi == 0u)
	{
		height = 0x43030000u;
		width = 0x42C80000u;
		object = 0u;
		element = esi + 0x2Cu;
		UiElementInit(element, object, width, height);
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
	bottom = 0x40u;
	right = 0x40u;
	top = 0u;
	left = 0u;
	rect = g_esp;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D21A0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = edi;
	element = esi + 0x2Cu;
	UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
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
	uint32_t across = 0, bottom = 0, down = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, rect = 0, right = 0, screen_element = 0, screen_element_2 = 0, screen_element_handle = 0, screen_element_handle_2 = 0, top = 0;

	screen_element_handle = element_handle;
	if (screen_element_handle != GameObjectLastHandle)
	{
		screen_element_handle_2 = screen_element_handle;
		GameObjectFromHandle(screen_element_handle_2, &screen_element, &ignored, &ignored_2);
		screen_element_2 = screen_element;
	}
	else
		screen_element_2 = GameObjectLastObject;
	edi = screen_element_2 + 0x8Cu;
	bottom = x87_ftol((double)vcSprite_height(MessagePortraitPiece1Sprite_VA));
	right = x87_ftol((double)vcSprite_width(MessagePortraitPiece1Sprite_VA));
	top = 0u;
	left = 0u;
	rect = edi;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D2279u, 5, rect, left, top, right, bottom);
	down = ScreenElement_rect(screen_element_2)[3] - 0x87u;
	across = ScreenElement_rect(screen_element_2)[0];
	rect = edi;
	ignored_3 = x86_call(vcRectOffset_entry, 0x000D228Cu, 3, rect, across, down);
	edi = screen_element_2 + 0x9Cu;
	bottom = x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA));
	right = x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA));
	top = 0u;
	left = 0u;
	rect = edi;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D22B4u, 5, rect, left, top, right, bottom);
	down = ScreenElement_rect(screen_element_2)[3] - 0x87u;
	across = ScreenElement_rect(screen_element_2)[0] + 0x14u;
	rect = edi;
	ignored_3 = x86_call(vcRectOffset_entry, 0x000D22CBu, 3, rect, across, down);
	edi = screen_element_2 + 0xACu;
	bottom = x87_ftol((double)vcSprite_height(MessagePortraitPiece3Sprite_VA));
	right = x87_ftol((double)vcSprite_width(MessagePortraitPiece3Sprite_VA));
	top = 0u;
	left = 0u;
	rect = edi;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D22F6u, 5, rect, left, top, right, bottom);
	down = ScreenElement_rect(screen_element_2)[3] - 0x87u;
	across = ScreenElement_rect(screen_element_2)[0] + 0xDu;
	rect = edi;
	ignored_3 = x86_call(vcRectOffset_entry, 0x000D230Du, 3, rect, across, down);
	edi = screen_element_2 + 0xBCu;
	bottom = x87_ftol((double)vcSprite_height(MessagePortraitPiece4Sprite_VA));
	right = x87_ftol((double)vcSprite_width(MessagePortraitPiece4Sprite_VA));
	top = 0u;
	left = 0u;
	rect = edi;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D2335u, 5, rect, left, top, right, bottom);
	down = ScreenElement_rect(screen_element_2)[3] - 0x83u;
	across = ScreenElement_rect(screen_element_2)[0] + 0x1Fu;
	rect = edi;
	eax = x86_call(vcRectOffset_entry, 0x000D234Bu, 3, rect, across, down);
	return eax;
}

/* Initializes a HUD piece object: clears its timers, sets its vtable, calls ScreenElementInitialize and
   UiElementInit on its rect, and lays it out with MessagePortraitPlacePieces. */
void MessagePortraitInit(uint32_t ebx, uint32_t esi, uint32_t entry, uint32_t portrait_handle)
{
	uint32_t element = 0, element_handle = 0, height = 0, object = 0, portrait_handle_2 = 0, screen_element_start = 0, width = 0, with_camera = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	portrait_handle_2 = portrait_handle;
	with_camera = 0u;
	screen_element_start = ebx;
	element_handle = portrait_handle_2;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	height = 0x43030000u;
	width = 0x42C80000u;
	object = 0u;
	element = esi + 0x2Cu;
	MessagePortraitElement_player_handle(esi) = ScreenElementStart_own(ebx);
	MessagePortraitElement_shown_until(esi) = 0u;
	MessagePortraitElement_start_time(esi) = 0u;
	MessagePortraitElement_in_cinema(esi) = 0u;
	UiElementInit(element, object, width, height);
	MEM32(saved_entry + 8u) = 0xD1C20u;
	element_handle = portrait_handle_2;
	MessagePortraitElement_flash_on(esi) = 0u;
	MessagePortraitElement_picture_width(esi) = 0;
	MessagePortraitElement_top_slide(esi) = 0;
	MessagePortraitElement_corner_slide_x(esi) = 0;
	MessagePortraitElement_corner_slide_y(esi) = 0;
	MessagePortraitElement_opening(esi) = 0u;
	MessagePortraitElement_flash_count(esi) = 0;
	MessagePortraitElement_flash_time(esi) = 0u;
	MessagePortraitElement_stream_ready(esi) = 0u;
	MessagePortraitPlacePieces(element_handle);
}

/* The MessagePortraitElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MessagePortraitElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t game_message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, edx = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, message_portrait_element = 0, portrait_handle = 0;

	game_object_entry = entry;
	game_object_message = game_message;
	edx = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			message_portrait_element = object;
			MessagePortraitDraw(message_portrait_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		message_portrait_element = object;
		eax = UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element));
		if (eax != 0u)
		{
			handle_2 = eax;
			g_edx = edx;
			x86_call(vcObjectRelease_entry, 0x000D247Au, 1, handle_2);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			UiElement_object(MessagePortraitElement_picture_VA(message_portrait_element)) = 0u;
		}
		element_handle = handle;
		ScreenElementFreeCamera(edx, element_handle);
		eax = 1u;
		return eax;
	}
	message_portrait_element = object;
	data_2 = data;
	portrait_handle = handle;
	game_object_entry_2 = game_object_entry;
	MessagePortraitInit(data_2, message_portrait_element, game_object_entry_2, portrait_handle);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(MessagePortraitElementType_VA) = 0xD1FF0u;
	GameObjectType_shutdown(MessagePortraitElementType_VA) = 0xD2120u;
	GameObjectType_state_machine(MessagePortraitElementType_VA) = 0xD23E0u;
	GameObjectFamily_types(family)[23] = MessagePortraitElementType_VA;
}

/* Advances a sound stream's fade against vcGameTime: ramps the volume at +0x38 up to 0x14A while the
   stream plays, calling SpeechIsLoadedThunk and SpeechIsPlayingThunk to start and end it, and ramps it
   back down to 0 when playback is off. */
uint32_t MessageBoxElementUpdate(uint32_t ecx, uint32_t object, uint32_t time)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t eax = 0, edx = 0, esi = 0, time_2 = 0;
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
	time_2 = time;
	if (eax == 0u)
	{
		SpeechIsLoadedThunk(&eax, &ecx);
		MEM32(esi + 0x4Cu) = eax;
		MEM32(esi + 0x30u) = time_2 + 0x63u;
	}
	if (time_2 < MEM32(esi + 0x30u))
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
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HUDMessageBoxTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000D25CFu, 2, type, name);
	bottom = 0x7Au;
	right = 0x17u;
	top = 4u;
	vcSprite_texture(MessageBoxLeftSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000D25E6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessageBoxLeftSprite_VA);
	element = MessageBoxLeftSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDMessageBoxTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000D260Cu, 2, type, name);
	bottom = 0x7Au;
	right = 0x19u;
	top = 4u;
	vcSprite_texture(MessageBoxMiddleSprite_VA) = eax;
	left = 0x17u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000D2623u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessageBoxMiddleSprite_VA);
	element = MessageBoxMiddleSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDMessageBoxTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000D264Cu, 2, type, name);
	bottom = 0x7Au;
	right = 0x3Fu;
	top = 4u;
	vcSprite_texture(MessageBoxRightSprite_VA) = eax;
	left = 0x28u;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000D2663u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MessageBoxRightSprite_VA);
	element = MessageBoxRightSprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MessageBoxElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MessageBoxElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = MessageBoxLeftSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MessageBoxRightSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MessageBoxMiddleSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
	return eax;
}

/* Whether the message box has a text (+0x2C not 0). */
void MessageBoxElementIsShowing(uint32_t element_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0, message_box_element = 0, message_box_element_handle = 0, message_box_element_handle_2 = 0;

	message_box_element_handle = element_handle;
	if (message_box_element_handle == GameObjectLastHandle)
	{
		zero = (uint32_t)MessageBoxElement_text(GameObjectLastObject) == 0u;
		*p_ecx = zero == 0u;
		*p_eax = *p_ecx;
		return;
	}
	message_box_element_handle_2 = message_box_element_handle;
	GameObjectFromHandle(message_box_element_handle_2, &message_box_element, &ignored, &ignored_2);
	zero = (uint32_t)MessageBoxElement_text(message_box_element) == 0u;
	*p_ecx = zero == 0u;
	*p_eax = *p_ecx;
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
	x86_call(vcTextGetSize_entry, 0x000D273Au, 0);
	f0 = x87_pop();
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
	uint32_t align = 0, bottom = 0, colour = 0, eax = 0, ecx = 0, edi = 0, edx = 0, element = 0, first_line = 0, first_line_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, indent = 0, last_line = 0, left = 0, manager = 0, number = 0, rect = 0, right = 0, size = 0, text = 0, text_2 = 0, top = 0, x = 0, y = 0;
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
		manager = eax;
		number = stack_1C;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		edi = eax;
		edx = ScreenElement_rect(element_object)[0] + 0x19u;
		saved_edx = edx;
		ecx = ScreenElement_rect(element_object)[2];
		eax = MessageBoxElement_in_cinema(element_object);
		ScreenElement_rect(element_object)[0] = edx;
		ScreenElement_rect(element_object)[2] = ecx + 0x19u;
		if (eax == 0u)
		{
			y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
			x = float_to_bits((float)(double)(int32_t)saved_edx);
			element = MessageBoxLeftSprite_VA;
			QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
			vcSprite_width(MessageBoxMiddleSprite_VA) = (float)(double)(int32_t)MessageBoxElement_text_width(element_object);
			y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
			x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(element_object)[0] + (double)vcSprite_width(MessageBoxLeftSprite_VA)));
			element = MessageBoxMiddleSprite_VA;
			QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
			y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
			x = float_to_bits((float)x87_round(x87_round((double)(int32_t)MessageBoxElement_text_width(element_object) + (double)(int32_t)ScreenElement_rect(element_object)[0]) + (double)vcSprite_width(MessageBoxLeftSprite_VA)));
			element = MessageBoxRightSprite_VA;
			QuadDrawClipped(element, x, y, &eax, &ignored, &ignored_2);
		}
		if (MessageBoxElement_text_width(element_object) < 0x14A || edi == 0u)
		{
			ecx = MEM32(element_object + 0xCu) - 0x19u;
			MEM32(element_object + 4u) = MEM32(element_object + 4u) - 0x19u;
			MEM32(element_object + 0xCu) = ecx;
			g_esp = g_esp + 0x10u;
			return;
		}
		size = 0x41800000u;
		eax = x86_call(vcTextSetSize_entry, 0x000D2ABAu, 1, size);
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
		left = eax;
		rect = g_esp;
		top = stack_24;
		right = stack;
		bottom = stack_1C;
		ignored_3 = x86_call(vcRectSet_entry, 0x000D2B26u, 5, rect, left, top, right, bottom);
		first_line = MessageBoxElement_first_line(element_object);
		indent = 0u;
		align = 3u;
		last_line = first_line + 1u;
		first_line_2 = first_line;
		text_2 = edi;
		colour = 0xFFC4CAD0u;
		rect = g_esp;
		element_object = TextDrawWrappedAligned(ebx, ebp, element_object, edi, rect, colour, text_2, first_line_2, last_line, align, indent);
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
	uint32_t data_2 = 0, eax = 0, ecx = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, message_box_element = 0, message_box_element_2 = 0, sender = 0, start = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			message_box_element_2 = object;
			MessageBoxElementDrawText(game_object_entry, ebp, message_box_element_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	with_camera = 0u;
	start = data_2;
	element_handle = handle;
	ScreenElementInitialize(element_handle, start, with_camera);
	ecx = MEM32(data_2 + 0x18u);
	message_box_element = saved_object;
	MessageBoxElement_text(message_box_element) = 0;
	MEM32(message_box_element + 0x34u) = 0u;
	MessageBoxElement_text_width(message_box_element) = 0;
	MessageBoxElement_stream_ready(message_box_element) = 0u;
	MessageBoxElement_in_cinema(message_box_element) = 0u;
	MessageBoxElement_player_handle(message_box_element) = ecx;
	GameObjectEntry_update(game_object_entry) = 0xD24F0u;
	eax = 1u;
	return eax;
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
	GameObjectType_startup(MessageBoxElementType_VA) = 0xD25C0u;
	GameObjectType_shutdown(MessageBoxElementType_VA) = 0xD2690u;
	GameObjectType_state_machine(MessageBoxElementType_VA) = 0xD2B70u;
	GameObjectFamily_types(family)[25] = MessageBoxElementType_VA;
}

/* Sets up a message box element for a GameObjectFromHandle, storing its text id and time fields,
   fetching the text with vcStringManagerGetText, sizing it with vcRectSet and wrapping it via
   TextWrapToWidth to fill its line count and timing fields. */
void MessageBoxElementInitialize(uint32_t element_handle, uint32_t text_number, uint32_t duration_ms, uint32_t always_shown, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx)
{
	uint32_t arg2 = 0, bottom = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, indent = 0, left = 0, manager = 0, message_box_element = 0, message_box_element_handle = 0, number = 0, rect = 0, right = 0, text = 0, top = 0;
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
		message_box_element_handle = eax;
		GameObjectFromHandle(message_box_element_handle, &eax, &ignored, p_edx);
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
	manager = eax;
	number = stack;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
	top = eax;
	left = edx;
	rect = g_esp;
	right = stack_24;
	bottom = stack;
	ignored_3 = x86_call(vcRectSet_entry, 0x000D2D54u, 5, rect, left, top, right, bottom);
	indent = 0u;
	arg2 = 3u;
	text = edi;
	rect = g_esp;
	MessageBoxElement_first_line(message_box_element) = 0;
	TextWrapToWidth(edi, rect, text, arg2, indent, &eax, p_ebx, &ebp, &message_box_element);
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
	uint32_t eax_2 = 0, edx = 0, element_handle = 0, ignored = 0, ignored_3 = 0, manager = 0, number = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_time = 0, saved_entry = 0;

	saved_entry = entry;
	saved_time = time;
	with_camera = 0u;
	screen_element_start = edi;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	eax_2 = StringTableGet();
	manager = eax_2;
	number = 0x4A2u;
	vcStringManagerGetText(manager, number, &eax_2, &ignored, &ignored_3);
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
	uint32_t color = 0, eax = 0, ecx = 0, element_object_2 = 0, ignored = 0, ignored_2 = 0, size = 0, text = 0, text_2 = 0, x = 0, y = 0;
	uint32_t stack = 0, saved_eax = 0, saved_ecx = 0, stack_14 = 0;
	double f0 = 0;

	element_object_2 = element_object;
	if (MissionBoundaryElement_outside_area(esi) != 0u || MissionBoundaryElement_outside_height(esi) != 0u)
	{
		size = 0x41600000u;
		element_object = x86_call(vcTextSetSize_entry, 0x000E4A6Cu, 1, size);
		x87_pop();
		ignored = x86_call(vcFormatClear_entry, 0x000E4A76u, 0);
		eax = esi + 0x2Cu;
		saved_eax = eax;
		ecx = (MissionBoundaryElement_text_alpha(esi) << 24) | 0xFF0000u;
		saved_ecx = ecx;
		stack_14 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + 1e+01));
		text = eax;
		stack = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[2]);
		x86_call(vcTextWidth_entry, 0x000E4AA1u, 1, text);
		ecx = g_ecx;
		f0 = x87_pop();
		x = float_to_bits((float)x87_round(x87_round(x87_float(stack) - f0) - 6e+01));
		y = stack_14;
		color = saved_ecx;
		text_2 = saved_eax;
		x86_call(vcTextDraw_entry, 0x000E4AB3u, 4, x, y, color, text_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
		if (MissionBoundaryElement_pulse_time(esi) < element_object_2)
		{
			eax = MissionBoundaryElement_text_alpha(esi) + 0x20u;
			MissionBoundaryElement_pulse_time(esi) = element_object_2 + 0xAu;
			MissionBoundaryElement_text_alpha(esi) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, 0xFFu);
		}
	}
}

/* The MissionBoundaryElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissionBoundaryElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, element_handle = 0, element_object = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, mission_boundary_element = 0, time_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			mission_boundary_element = object;
			element_object = time;
			MissionBoundaryElementDraw(element_object, mission_boundary_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	mission_boundary_element = object;
	time_2 = time;
	game_object_entry_2 = game_object_entry;
	MissionBoundaryElementStart(handle, mission_boundary_element, data_2, game_object_entry_2, time_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(MissionBoundaryElementType_VA) = 0x59010u;
	GameObjectType_shutdown(MissionBoundaryElementType_VA) = 0x59010u;
	GameObjectType_state_machine(MissionBoundaryElementType_VA) = 0xE4AE0u;
	GameObjectFamily_types(family)[27] = MissionBoundaryElementType_VA;
}

/* Initializes a text element's fields at 0x28-0x34 (y position from FLOAT_AT(0x2226B0), parent object
   via GameObjectFromHandle) and scales it from FLOAT_AT(0x2A7200) when Players(1) is 0. */
void PackArmorBarInit(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t entry)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, element_handle = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_3 = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;

	game_object_entry = entry;
	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	PackArmorBarElement_shown_armor_BITS(esi) = 0u;
	PackArmorBarElement_drain_time(esi) = 0u;
	ecx = ScreenElementStart_own(screen_element_start);
	PackArmorBarElement_player_handle(esi) = ecx;
	eax = ecx;
	PackArmorBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(PackArmorBarFrameBodySprite_VA) + 75.0);
	ecx_2 = GameObjectLastHandle;
	if (eax != ecx_2)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
		player_handle_2 = PackArmorBarElement_player_handle(esi);
		if (player_handle_2 != ecx_2)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
		}
		else
			eax_2 = edi;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
	uint32_t bottom = 0, color = 0, drain_time = 0, ecx = 0, edi = 0, edx = 0, element = 0, entity = 0, entity_handle = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, player = 0, player_handle = 0, player_handle_2 = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	edx = GameObjectLastHandle;
	edi = eax;
	player_handle = PackArmorBarElement_player_handle(esi);
	g_esp = g_esp - 0x10u;
	if (player_handle != edx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		ecx = GameObjectLastObject;
	}
	else
	{
		ecx = GameObjectLastObject;
		player = ecx;
	}
	if (Player_entity_handle(player) != edx)
	{
		player_handle = PackArmorBarElement_player_handle(esi);
		if (player_handle != edx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = ecx;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		ecx = entity;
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
		bottom = 0xF9u;
		right = 0x1Du;
		top = 0xF9u - x87_ftol(x87_float(stack_1C));
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000E4EBDu, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(PackArmorBarFillBodySprite_VA);
		element = PackArmorBarFillBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((PackArmorBarZeroColours(4) & 0xFFu) | (PackArmorBarAlphaScratch(1) << 8)) << 8) | (PackArmorBarZeroColours(3) & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu);
		element = PackArmorBarFillBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack_24 = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack_24;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(PackArmorBarLagBodySprite_VA) < 95.0)
	{
		bottom = 0xF9u;
		right = 0x1Du;
		top = 0xF9u - x87_ftol(x87_float(stack_24));
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000E4F79u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(PackArmorBarLagBodySprite_VA);
		element = PackArmorBarLagBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu);
		element = PackArmorBarLagBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)(double)(int32_t)stack);
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = PackArmorBarFrameBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height(PackArmorBarFrameStretchSprite_VA) = (float)x87_round((double)PackArmorBarElement_bar_height(esi) - 95.0);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA)));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = PackArmorBarFrameStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(PackArmorBarFrameStretchSprite_VA)) - 1.0));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = PackArmorBarFrameCapSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = PackArmorBarLagBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(PackArmorBarLagStretchSprite_VA) = stack_20;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = PackArmorBarLagStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = PackArmorBarFillBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(PackArmorBarFillStretchSprite_VA) = stack_18;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = PackArmorBarFillStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The PackArmorBarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t PackArmorBarElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, pack_armor_bar_element = 0, screen_element_start = 0, time_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			pack_armor_bar_element = object;
			time_2 = time;
			PackArmorBarDraw(time_2, pack_armor_bar_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	pack_armor_bar_element = object;
	screen_element_start = data;
	game_object_entry_2 = game_object_entry;
	PackArmorBarInit(handle, screen_element_start, pack_armor_bar_element, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* The PackArmorBarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PackArmorBarElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t bottom = 0, color = 0, destination = 0, eax = 0, ecx = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, source = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E51CFu, 2, type, name);
	bottom = 0x87u;
	right = 0x1Au;
	top = 0x28u;
	vcSprite_texture(PackArmorBarFrameBodySprite_VA) = eax;
	left = 8u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E51E9u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PackArmorBarFrameBodySprite_VA);
	element = PackArmorBarFrameBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu);
	element = PackArmorBarFrameBodySprite_VA;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E5257u, 2, type, name);
	bottom = 0x18u;
	right = 0x16u;
	top = 0x10u;
	left = 8u;
	rect = g_esp;
	vcSprite_texture(PackArmorBarFrameStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000E5271u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PackArmorBarFrameStretchSprite_VA);
	element = PackArmorBarFrameStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu);
	element = PackArmorBarFrameStretchSprite_VA;
	vcSprite_height_BITS(PackArmorBarFrameStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E52E8u, 2, type, name);
	bottom = 7u;
	vcSprite_texture(PackArmorBarFrameCapSprite_VA) = eax;
	right = 0x16u;
	top = 4u;
	left = 8u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E52FFu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PackArmorBarFrameCapSprite_VA);
	element = PackArmorBarFrameCapSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarColours_frame_green(PackArmorBarColours_VA);
	ecx = PackArmorBarZeroColours(5) & 0xFFu;
	PackArmorBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_frame_blue(PackArmorBarColours_VA) & 0xFFu);
	element = PackArmorBarFrameCapSprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E536Fu, 2, type, name);
	bottom = 0xF9u;
	right = 0x1Du;
	top = 0x9Au;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(PackArmorBarFillBodySprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000E538Cu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PackArmorBarFillBodySprite_VA);
	element = PackArmorBarFillBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarZeroColours(3);
	ecx = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu);
	element = PackArmorBarFillBodySprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E53FCu, 2, type, name);
	bottom = 0x93u;
	right = 0x18u;
	top = 0x10u;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(PackArmorBarFillStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000E5416u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PackArmorBarFillStretchSprite_VA);
	element = PackArmorBarFillStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(PackArmorBarFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)PackArmorBarZeroColours(3);
	ecx = PackArmorBarZeroColours(4) & 0xFFu;
	PackArmorBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (PackArmorBarColours_fill_blue(PackArmorBarColours_VA) & 0xFFu);
	element = PackArmorBarFillStretchSprite_VA;
	vcSprite_height_BITS(PackArmorBarFillStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(element, color);
	source = PackArmorBarFillBodySprite_VA;
	destination = PackArmorBarLagBodySprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu);
	element = PackArmorBarLagBodySprite_VA;
	UiElementSetColor(element, color);
	source = PackArmorBarFillStretchSprite_VA;
	destination = PackArmorBarLagStretchSprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((PackArmorBarZeroColours(0) & 0xFFu) | (PackArmorBarColours_lag_alpha(PackArmorBarColours_VA) << 8)) << 8) | (PackArmorBarZeroColours(2) & 0xFFu)) << 8) | (PackArmorBarZeroColours(1) & 0xFFu);
	element = PackArmorBarLagStretchSprite_VA;
	eax = UiElementSetColor(element, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The PackArmorBarElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PackArmorBarElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = PackArmorBarFillBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarFillStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarFrameBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarFrameStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarFrameCapSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarLagBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = PackArmorBarLagStretchSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(PackArmorBarElementType_VA) = 0xE51C0u;
	GameObjectType_shutdown(PackArmorBarElementType_VA) = 0xE5530u;
	GameObjectType_state_machine(PackArmorBarElementType_VA) = 0xE5120u;
	GameObjectFamily_types(family)[26] = PackArmorBarElementType_VA;
}

/* Scans GameObjectFamilies(2) and GameObjectFamilies(5) via GameObjectFromHandle and
   EntityLineOfSightClear within 5000.0 units of the source object, storing up to six target handles in
   the 0x222834 array and the scan threshold in 0x2229A0, unless edx is below the stored threshold and
   arg1 is 0. */
void FriendlyReticleElementFindTargets(uint32_t edx, uint32_t element, uint32_t force)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity_handle = 0, esi = 0, flags = 0, from_position = 0, handle = 0, ignored = 0, ignored_2 = 0, max_distance = 0, target_handle = 0, to_position = 0;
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
							{
								handle = esi;
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							}
							else
								eax = GameObjectLastObject;
							if (MEM32(eax + 0x240u) != 0u)
							{
								ecx = stack_10;
								flags = 0x1FFFDu;
								max_distance = 0x459C4000u;
								target_handle = MEM32(ecx + 0x44u);
								entity_handle = esi;
								to_position = MEM32(ecx + 0x50u);
								from_position = eax + 8u;
								EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags, &eax, &ebx, &ebp, &esi);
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
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						}
						else
							eax = GameObjectLastObject;
						if (MEM32(eax + 0x44u) != 0u)
						{
							ecx = stack_10;
							flags = 0x1FFFDu;
							max_distance = 0x459C4000u;
							target_handle = MEM32(ecx + 0x44u);
							entity_handle = esi;
							to_position = MEM32(ecx + 0x50u);
							from_position = eax;
							EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags, &eax, &ebx, &ebp, &esi);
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
	uint32_t ebx = 0, edi = 0, edx = 0, element_handle = 0, esi = 0, force = 0, friendly_reticle_element = 0, friendly_reticle_element_2 = 0, out = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0, x = 0, y = 0, z = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	friendly_reticle_element = element;
	ebx = 0u;
	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	FriendlyReticleElement_player_handle(friendly_reticle_element) = ScreenElementStart_own(screen_element_start);
	esi = FriendlyReticleSpin_angle_VA(FriendlyReticleSpins_VA);
	edi = friendly_reticle_element + 0x2Cu;
	do
	{
		z = ebx;
		y = ebx;
		x = ebx;
		out = edi + 4u;
		MEM32(edi + 0x10u) = ebx;
		MEM32(edi) = ebx;
		Vector3Set(out, x, y, z);
		MEM32(esi - 4u) = ebx;
		MEM32(esi) = ebx;
		MEM32(esi + 4u) = 0xC2340000u;
		MEM32(esi + 8u) = ebx;
		edi += 0x14u;
		esi += 0x10u;
	} while ((int32_t)esi < 0x2228B4);
	force = 1u;
	friendly_reticle_element_2 = friendly_reticle_element;
	edx = 0u;
	FriendlyReticleElementFindTargets(edx, friendly_reticle_element_2, force);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The FriendlyReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FriendlyReticleElement_Startup(void)
{
	uint32_t bottom = 0, color = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = RetFriendly03TgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E58DFu, 2, type, name);
	bottom = 0xDu;
	right = 0xDu;
	top = 1u;
	vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E58F6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA);
	element = FriendlyReticleElementRetFriendly03Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = FriendlyReticleElementRetFriendly03Sprite_VA;
	QuadCenterOrigin(element);
	color = 0xFFFF0000u;
	element = FriendlyReticleElementRetFriendly03Sprite_VA;
	UiElementSetColor(element, color);
	name = RetFriendly01TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E5935u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E5955u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA);
	element = FriendlyReticleElementRetFriendly01Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = RetFriendly02TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E597Bu, 2, type, name);
	bottom = 0x3Du;
	right = 0x3Du;
	top = 1u;
	vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E5992u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA);
	element = FriendlyReticleElementRetFriendly02Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = FriendlyReticleElementRetFriendly02Sprite_VA;
	QuadCenterOrigin(element);
	name = RetFriendly04TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E59C5u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E59E2u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA);
	element = FriendlyReticleElementRetFriendly04Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = FriendlyReticleElementRetFriendly04Sprite_VA;
	eax = QuadCenterOrigin(element);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The FriendlyReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FriendlyReticleElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = vcSprite_texture(FriendlyReticleElementRetFriendly03Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E5A1Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(FriendlyReticleElementRetFriendly01Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E5A27u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(FriendlyReticleElementRetFriendly02Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E5A33u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = vcSprite_texture(FriendlyReticleElementRetFriendly04Sprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E5A3Eu, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	return eax;
}

/* Computes the point start_position + (end_position - start_position) * min(t, max_fraction), where t
   comes from VectorNormalize, and writes it to result. */
uint32_t PositionInterpolateClamped(uint32_t ebp, uint32_t result, uint32_t start_position, uint32_t end_position, uint32_t max_fraction)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, ignored = 0, start_position_2 = 0, vector = 0;
	uint32_t stack = 0, stack_1FFFF4 = 0, saved_start_position = 0, saved_result = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	saved_result = result;
	saved_start_position = start_position;
	stack_1FFFF4 = max_fraction;
	stack = g_esp;
	ebx = end_position;
	start_position_2 = start_position;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(start_position_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(start_position_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(start_position_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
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
	uint32_t camera = 0, color = 0, degrees = 0, eax_2 = 0, ebx = 0, edi = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, slot_2 = 0, vector3 = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_max_hit_points = 0, saved_hit_points = 0, saved_colour = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_colour = colour;
	saved_hit_points = hit_points;
	saved_max_hit_points = max_hit_points;
	slot_2 = slot;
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
			f0 = x87_round((double)FriendlyReticleSpin_angle(FriendlyReticleSpins(slot_2)) + 5.0);
			if (!(x87_float(stack_14) < f0))
				stack_14 = float_to_bits((float)f0);
		}
		f0 = x87_round(x87_float(stack_18) * 61.0);
		element = FriendlyReticleElementRetFriendly02Sprite_VA;
		FriendlyReticleSpin_angle_BITS(FriendlyReticleSpins(slot_2)) = stack_14;
		vcSprite_height(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		vcSprite_width(FriendlyReticleElementRetFriendly02Sprite_VA) = (float)f0;
		QuadCenterOrigin(element);
		degrees = 0xC2340000u;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		stack_C = float_to_bits((float)(double)(int32_t)stack_C);
		esi = stack_C;
		y = float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 41.0) + x87_float(stack_10)));
		x = esi;
		element = FriendlyReticleElementRetFriendly02Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		if (x87_round(x87_float(saved_hit_points) / x87_float(saved_max_hit_points)) <= 0.4f)
		{
			element = FriendlyReticleElementRetFriendly03Sprite_VA;
			f0 = x87_round(x87_float(stack_18) * 13.0);
			vcSprite_height(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			vcSprite_width(FriendlyReticleElementRetFriendly03Sprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 85.0) + (double)(int32_t)stack_8));
			x = float_to_bits((float)x87_round(x87_round(x87_float(stack_18) * 26.0) + (double)(int32_t)stack));
			element = FriendlyReticleElementRetFriendly03Sprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		}
		element = FriendlyReticleElementRetFriendly01Sprite_VA;
		f0 = x87_round(x87_float(stack_18) * 128.0);
		vcSprite_height(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		stack_18 = float_to_bits((float)f0);
		vcSprite_width(FriendlyReticleElementRetFriendly01Sprite_VA) = (float)f0;
		QuadCenterOrigin(element);
		ebx = saved_colour;
		color = ebx;
		element = FriendlyReticleElementRetFriendly01Sprite_VA;
		UiElementSetColor(element, color);
		edi = stack_10;
		degrees = 0xC2340000u;
		y = edi;
		x = esi;
		element = FriendlyReticleElementRetFriendly01Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		eax_2 = stack_18;
		element = FriendlyReticleElementRetFriendly04Sprite_VA;
		vcSprite_height_BITS(FriendlyReticleElementRetFriendly04Sprite_VA) = eax_2;
		vcSprite_width_BITS(FriendlyReticleElementRetFriendly04Sprite_VA) = eax_2;
		QuadCenterOrigin(element);
		color = ebx;
		element = FriendlyReticleElementRetFriendly04Sprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_14;
		y = edi;
		x = esi;
		element = FriendlyReticleElementRetFriendly04Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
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
	uint32_t a = 0, b = 0, camera = 0, camera_2 = 0, camera_3 = 0, colour = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, end_position = 0, entity = 0, entity_handle = 0, esi = 0, handle = 0, hit_points = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_fraction = 0, max_hit_points = 0, object_handle = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, player_handle_2 = 0, position = 0, result = 0, screen_x = 0, screen_y = 0, slot = 0, start_position = 0, target_position = 0, world_point = 0;
	uint32_t stack = 0, stack_2C = 0, stack_3C = 0;
	double f0 = 0, f0_2 = 0;

	ecx = GameObjectLastHandle;
	ebp = target_handle;
	esi = eax;
	player_handle = FriendlyReticleElement_player_handle(esi);
	g_esp = g_esp - 0x24u;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
		stack_2C = player;
		player_3 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player_3 = player_2;
		stack_2C = player_3;
	}
	if (player_3 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	player_handle = FriendlyReticleElement_player_handle(esi);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
		player = player_2;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = FriendlyReticleElement_player_handle(esi);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = player_2;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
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
		MEM32(g_esp + 8u) = Camera_viewport(PlayerView_camera(Player_view_VA(player_3)))[3] + 0xAu;
		MEMF(esi + 0x38u) = (float)(double)(int32_t)MEM32(g_esp + 8u);
	}
	handle = ebp;
	ObjectHandleIsAlive(handle, &eax_2, &ignored, &ignored_2);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	position = g_esp + 0x18u;
	object_handle = ebp;
	EntityGetPosition(object_handle, position);
	screen_y = g_esp + 4u;
	screen_x = g_esp;
	world_point = g_esp + 0x18u;
	camera_2 = PlayerView_camera(Player_view_VA(player_3));
	CameraProjectToScreen(camera_2, world_point, screen_x, screen_y, &ignored_3, &ebp);
	eax_3 = MEM8(esi + 0x2Cu);
	MEMF(g_esp + 0xCu) = (float)(double)(int32_t)MEM32(g_esp);
	f0 = (double)(int32_t)MEM32(g_esp + 4u);
	MEM32(g_esp + 0x10u) = 0u;
	MEMF(g_esp + 0x14u) = (float)f0;
	if ((eax_3 & 2u) == 0u)
	{
		object_handle = ebp;
		f0_2 = GameObjectHandleGetMaxHitPoints(object_handle);
		stack_3C = float_to_bits((float)f0_2);
		object_handle = ebp;
		f0_2 = GameObjectHandleGetHitPoints(object_handle);
		hit_points = float_to_bits((float)f0_2);
		slot = edi;
		target_position = g_esp + 0x18u;
		eax_2 = stack;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFA0000FFu;
		ecx = g_esp + 0xCu;
		max_hit_points = stack_3C;
		FriendlyReticleElementDrawTargetMarker(eax_2, ecx, colour, camera_3, target_position, slot, hit_points, max_hit_points);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp);
	L_0E5FF7 = (int32_t)ecx < 0;
	if (!L_0E5FF7)
	{
		camera = PlayerView_camera(Player_view_VA(player_3));
		L_0E5FF7 = Camera_viewport(camera)[2] < (int32_t)ecx;
		if (!L_0E5FF7)
		{
			ecx = MEM32(g_esp + 4u);
			L_0E5FF7 = (int32_t)ecx < 0 || Camera_viewport(camera)[3] < (int32_t)ecx;
			if (!L_0E5FF7)
			{
				ebx = esi + 0x30u;
				b = ebx;
				a = g_esp + 0xCu;
				f0_2 = VectorDistance(a, b);
				if (f0_2 <= 1e+01)
				{
					player_3 = stack_2C;
					L_0E5FF7 = true;
				}
				if (!L_0E5FF7)
				{
					max_fraction = 0x42A00000u;
					end_position = g_esp + 0xCu;
					start_position = ebx;
					result = g_esp + 0xCu;
					ebp = PositionInterpolateClamped(ebp, result, start_position, end_position, max_fraction);
					ecx = MEM32(g_esp + 0x10u);
					edx = MEM32(g_esp + 0x14u);
					MEM32(ebx) = MEM32(g_esp + 0xCu);
					player_3 = stack_2C;
					MEM32(esi + 0x34u) = ecx;
					MEM32(esi + 0x38u) = edx;
					object_handle = ebp;
					f0_2 = GameObjectHandleGetMaxHitPoints(object_handle);
					stack_3C = float_to_bits((float)f0_2);
					object_handle = ebp;
					f0_2 = GameObjectHandleGetHitPoints(object_handle);
					hit_points = float_to_bits((float)f0_2);
					slot = edi;
					target_position = g_esp + 0x18u;
					eax_2 = stack;
					camera_3 = PlayerView_camera(Player_view_VA(player_3));
					colour = 0xFA0000FFu;
					ecx = g_esp + 0xCu;
					max_hit_points = stack_3C;
					FriendlyReticleElementDrawTargetMarker(eax_2, ecx, colour, camera_3, target_position, slot, hit_points, max_hit_points);
					g_esp = g_esp + 0x24u;
					return;
				}
			}
		}
	}
	if (L_0E5FF7)
	{
		MEM32(esi + 0x2Cu) = MEM32(esi + 0x2Cu) & ~2u;
		eax_2 = edi;
		FriendlyReticleElementResetTargetSlot(eax_2);
		object_handle = ebp;
		f0_2 = GameObjectHandleGetMaxHitPoints(object_handle);
		stack_3C = float_to_bits((float)f0_2);
		object_handle = ebp;
		f0_2 = GameObjectHandleGetHitPoints(object_handle);
		hit_points = float_to_bits((float)f0_2);
		slot = edi;
		target_position = g_esp + 0x18u;
		eax_2 = stack;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFA0000FFu;
		ecx = g_esp + 0xCu;
		max_hit_points = stack_3C;
		FriendlyReticleElementDrawTargetMarker(eax_2, ecx, colour, camera_3, target_position, slot, hit_points, max_hit_points);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity_handle = 0, esi = 0, flags = 0, friendly_reticle_element = 0, from_position = 0, handle = 0, ignored = 0, ignored_2 = 0, max_distance = 0, target_handle = 0, target_handle_2 = 0, to_position = 0;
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
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
									{
										handle = esi;
										GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
									}
									else
										eax = GameObjectLastObject;
									if (MEM32(eax + 0x240u) != 0u)
									{
										ecx = stack_14;
										flags = 0x1FFFDu;
										max_distance = 0x459C4000u;
										target_handle_2 = MEM32(ecx + 0x44u);
										entity_handle = esi;
										to_position = MEM32(ecx + 0x50u);
										from_position = eax + 8u;
										EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle_2, max_distance, flags, &eax, &ebx, &ebp, &esi);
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
								{
									handle = esi;
									GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								}
								else
									eax = GameObjectLastObject;
								if (MEM32(eax + 0x44u) != 0u)
								{
									ecx = stack_14;
									flags = 0x1FFFDu;
									max_distance = 0x459C4000u;
									target_handle_2 = MEM32(ecx + 0x44u);
									entity_handle = esi;
									to_position = MEM32(ecx + 0x50u);
									from_position = eax;
									EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle_2, max_distance, flags, &eax, &ebx, &ebp, &esi);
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
							{
								handle = esi;
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							}
							else
								eax = GameObjectLastObject;
							if (MEM32(eax + 0x240u) != 0u)
							{
								handle = MEM32(eax + 0x194u);
								x86_call(vcSceneObjectGetFlags_entry, 0x000E630Du, 1, handle);
								eax = g_eax;
								ignored = g_ecx;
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
											friendly_reticle_element = saved_element;
											target_handle = esi;
											FriendlyReticleElementUpdateTargetSlot(friendly_reticle_element, edi, target_handle);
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
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						}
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
									friendly_reticle_element = saved_element;
									target_handle = esi;
									FriendlyReticleElementUpdateTargetSlot(friendly_reticle_element, edi, target_handle);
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
	uint32_t eax = 0, element_handle = 0, friendly_reticle_element = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, time_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			friendly_reticle_element = object;
			time_2 = time;
			FriendlyReticleElementGatherTargets(time_2, friendly_reticle_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	game_object_entry_2 = game_object_entry;
	FriendlyReticleElementInitTargets(handle, screen_element_start, game_object_entry_2, object);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(FriendlyReticleElementType_VA) = 0xE58D0u;
	GameObjectType_shutdown(FriendlyReticleElementType_VA) = 0xE5A10u;
	GameObjectType_state_machine(FriendlyReticleElementType_VA) = 0xE6470u;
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
	uint32_t eax_2 = 0, element_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_lock_element = 0, player = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_entry = 0;
	uint32_t jump_target = 0;

	saved_entry = entry;
	with_camera = 0u;
	screen_element_start = edi;
	element_handle = ebx;
	missile_lock_element = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	MissileLockElement_player_handle(missile_lock_element) = ScreenElementStart_own(edi);
	MissileLockElement_target(missile_lock_element) = 0u;
	eax_2 = GameObjectLastHandle;
	MissileLockElementMissLockState = 0u;
	player_handle_2 = MissileLockElement_player_handle(missile_lock_element);
	if (player_handle_2 != eax_2)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored_3);
	}
	else
		player = GameObjectLastObject;
	eax_2 = ((int32_t)Player_entity_handle(player) >> 11) & 0x7Fu;
	if (eax_2 <= 0x3Au)
	{
		jump_target = MEM32(MEM8(eax_2 + 0xE65ECu) * 4u + 0xE65E4u);
		switch (jump_target)
		{
		case 0x0E65CFu:
			handle = ebx;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			break;
		case 0x0E65D8u:
			break;
		}
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
		return;
	}
	handle = ebx;
	GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* Calls GameObjectDestroy on the passed handle and sets the caller's +0x18 to -1. */
uint32_t MissileLockElementDestroyTarget(uint32_t eax, uint32_t ebx, uint32_t entry)
{
	uint32_t handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	handle = ebx;
	GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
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
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = MissLock01TgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E663Fu, 2, type, name);
	bottom = 0x40u;
	right = 0x40u;
	top = 1u;
	vcSprite_texture(MissileLockElementMissLock01Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000E6656u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissileLockElementMissLock01Sprite_VA);
	element = MissileLockElementMissLock01Sprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissileLockElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissileLockElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(MissileLockElementMissLock01Sprite_VA);
	saved_eax = eax;
	handle = saved_eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E668Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* Sizes and places MissileLockElementMissLock01Sprite from the distance between the sprite and the
   target point, setting vcSprite_height/vcSprite_width to a scale clamped between 0.5 and 1.0 and
   calling QuadCenterOrigin, UiElementSetColor and QuadDrawRotated with the screen position. */
void MissileLockElementMissLockSpriteUpdate(uint32_t eax, uint32_t edi, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, color = 0, degrees = 0, eax_2 = 0, ebx = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, vector3 = 0, x = 0, y = 0;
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
	element = MissileLockElementMissLock01Sprite_VA;
	MissileLockElementMissLockState = 0u;
	f0 = x87_round(f0 * 64.0);
	vcSprite_height(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	vcSprite_width(MissileLockElementMissLock01Sprite_VA) = (float)f0;
	QuadCenterOrigin(element);
	color = saved_colour;
	element = MissileLockElementMissLock01Sprite_VA;
	UiElementSetColor(element, color);
	degrees = 0u;
	y = float_to_bits((float)(double)(int32_t)stack_C);
	x = float_to_bits((float)(double)(int32_t)saved_esi);
	element = MissileLockElementMissLock01Sprite_VA;
	QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
}

/* For state 0x2EE2 of MissileLockElement_StateMachine, resolves the object and its target from
   GameObject handles, projects the target with CameraProjectToScreen, checks it against the grid bounds
   in +0x2C8/+0x2CC and its distance with VectorDistance, and updates the lock sprite through
   PositionInterpolateClamped and MissileLockElementMissLockSpriteUpdate. */
void MissileLockElementStateTrackTarget(uint32_t element_object)
{
	uint8_t eax_2 = 0;
	uint32_t a = 0, b = 0, camera = 0, camera_2 = 0, camera_3 = 0, colour = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, end_position = 0, entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_fraction = 0, object_handle = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, player_handle_2 = 0, result = 0, screen_x = 0, screen_y = 0, start_position = 0, target_position = 0, vector = 0, world_point = 0;
	double f0 = 0, f0_2 = 0;

	player_handle = MissileLockElement_player_handle(element_object);
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x24u;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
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
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
		player = player_2;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = MissileLockElement_player_handle(element_object);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = player_2;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		ebp = entity;
	}
	else
		ebp = player_2;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	entity_handle = Player_entity_handle(player_3);
	eax = VeritechGetMissileTarget(entity_handle);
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
		MEM32(g_esp + 8u) = Camera_viewport(PlayerView_camera(Player_view_VA(player_3)))[3] + 0xAu;
		MissileLockElement_position(element_object)[2] = (float)(double)(int32_t)MEM32(g_esp + 8u);
	}
	vector = g_esp + 0x18u;
	object_handle = eax;
	MissileLockElement_target(element_object) = eax;
	ObjectHandleGetPosition(object_handle, vector);
	screen_y = g_esp + 4u;
	screen_x = g_esp;
	world_point = g_esp + 0x18u;
	camera_2 = PlayerView_camera(Player_view_VA(player_3));
	CameraProjectToScreen(camera_2, world_point, screen_x, screen_y, &ignored_3, &ebp);
	eax_2 = MEM8(MissileLockElement_flags_VA(element_object));
	MEMF(g_esp + 0xCu) = (float)(double)(int32_t)MEM32(g_esp);
	f0 = (double)(int32_t)MEM32(g_esp + 4u);
	MEM32(g_esp + 0x10u) = 0u;
	MEMF(g_esp + 0x14u) = (float)f0;
	if ((eax_2 & 2u) == 0u)
	{
		target_position = g_esp + 0x18u;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFAF2FE28u;
		edi = g_esp + 0xCu;
		eax = ebp;
		MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp);
	if ((int32_t)ecx < 0)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		target_position = g_esp + 0x18u;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFAF2FE28u;
		edi = g_esp + 0xCu;
		eax = ebp;
		MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
		g_esp = g_esp + 0x24u;
		return;
	}
	camera = PlayerView_camera(Player_view_VA(player_3));
	if (Camera_viewport(camera)[2] < (int32_t)ecx)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		target_position = g_esp + 0x18u;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFAF2FE28u;
		edi = g_esp + 0xCu;
		eax = ebp;
		MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx = MEM32(g_esp + 4u);
	if ((int32_t)ecx < 0 || Camera_viewport(camera)[3] < (int32_t)ecx)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		target_position = g_esp + 0x18u;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFAF2FE28u;
		edi = g_esp + 0xCu;
		eax = ebp;
		MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
		g_esp = g_esp + 0x24u;
		return;
	}
	edi = element_object + 0x30u;
	b = edi;
	a = g_esp + 0xCu;
	f0_2 = VectorDistance(a, b);
	if (f0_2 <= 1e+01)
	{
		MissileLockElement_flags(element_object) &= ~2u;
		MissileLockElementClearMissLockState();
		target_position = g_esp + 0x18u;
		camera_3 = PlayerView_camera(Player_view_VA(player_3));
		colour = 0xFAF2FE28u;
		edi = g_esp + 0xCu;
		eax = ebp;
		MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
		g_esp = g_esp + 0x24u;
		return;
	}
	max_fraction = 0x42A00000u;
	end_position = g_esp + 0xCu;
	start_position = edi;
	result = g_esp + 0xCu;
	ebp = PositionInterpolateClamped(ebp, result, start_position, end_position, max_fraction);
	ecx = MEM32(g_esp + 0x10u);
	edx = MEM32(g_esp + 0x14u);
	MEM32(edi) = MEM32(g_esp + 0xCu);
	MissileLockElement_position_BITS(element_object)[1] = ecx;
	MissileLockElement_position_BITS(element_object)[2] = edx;
	target_position = g_esp + 0x18u;
	camera_3 = PlayerView_camera(Player_view_VA(player_3));
	colour = 0xFAF2FE28u;
	edi = g_esp + 0xCu;
	eax = ebp;
	MissileLockElementMissLockSpriteUpdate(eax, edi, colour, camera_3, target_position);
	g_esp = g_esp + 0x24u;
}

/* The MissileLockElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissileLockElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, missile_lock_element = 0, missile_lock_element_2 = 0, sender = 0;

	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			missile_lock_element_2 = object;
			MissileLockElementStateTrackTarget(missile_lock_element_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	missile_lock_element = object;
	game_object_entry_2 = game_object_entry;
	MissileLockElementAcquireTarget(missile_lock_element, handle, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(MissileLockElementType_VA) = 0xE6630u;
	GameObjectType_shutdown(MissileLockElementType_VA) = 0xE6680u;
	GameObjectType_state_machine(MissileLockElementType_VA) = 0xE69E0u;
	GameObjectFamily_types(family)[19] = MissileLockElementType_VA;
}

/* The MissionMenuElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MissionMenuElement_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, mission_menu_element = 0, mission_menu_element_2 = 0, mission_menu_element_3 = 0, time_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			mission_menu_element_3 = object;
			MissionMenuScreenElementDraw(game_object_entry, ebx, ebp, mission_menu_element_3, edi);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			if (id == 0x2EE3u)
			{
				element_handle = handle;
				ScreenElementSelect(element_handle);
				mission_menu_element_2 = saved_object;
				MissionMenuItemUpdateScrollOffsets(mission_menu_element_2);
				eax = 1u;
				return eax;
			}
			if (id != 0x2EE4u)
			{
				eax = 0u;
				return eax;
			}
			element_handle = handle;
			ScreenElementDeselect(element_handle);
			mission_menu_element_2 = saved_object;
			MissionMenuItemUpdateScrollOffsets(mission_menu_element_2);
			eax = 1u;
			return eax;
		}
		mission_menu_element = object;
		element_handle = handle;
		MissionMenuElement_first_picture(mission_menu_element) = 0u;
		ScreenElementFreeCamera(mission_menu_element, element_handle);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	mission_menu_element_3 = object;
	time_2 = time;
	game_object_entry_2 = game_object_entry;
	MissionMenuScreenElementConstruct(handle, mission_menu_element_3, data_2, game_object_entry_2, time_2);
	eax = 1u;
	return eax;
}

/* The MissionMenuElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissionMenuElement_Startup(void)
{
	uint8_t edx = 0;
	uint16_t eax_2 = 0;
	uint32_t bottom = 0, color = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = GUIMissionMenuTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E766Fu, 2, type, name);
	bottom = 0x7Eu;
	right = 0xFFu;
	top = 0x3Cu;
	vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA) = eax;
	left = 0xA7u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E768Cu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA);
	element = MissionMenuElementGUIMissionMenuSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = GUIMainMenuTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E76B2u, 2, type, name);
	bottom = 0x72u;
	right = 0x20u;
	top = 0x62u;
	vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA) = eax;
	left = 0x10u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E76C9u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA);
	element = MissionMenuElementGUIMainMenuSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	MissionMenuElementColourRed = MEM8(vcSprite_colour_top_left_VA(MissionMenuElementGUIMainMenuSprite_VA) + 0x2u);
	eax_2 = (uint16_t)vcSprite_colour_top_left(MissionMenuElementGUIMainMenuSprite_VA);
	name = GUIMissionScreens16TgaText_VA;
	type = 1u;
	vcSprite_height_BITS(MissionMenuElementGUIMainMenuSprite_VA) = 0x42840000u;
	vcSprite_width_BITS(MissionMenuElementGUIMainMenuSprite_VA) = 0x42B00000u;
	MissionMenuElementColourBlue = (uint8_t)eax_2;
	MissionMenuElementColourGreen = (uint8_t)(eax_2 >> 8);
	eax = x86_call(vcObjectGet_entry, 0x000E772Cu, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 0x40u;
	vcSprite_texture(MissionMenuElementPictureSprite_VA) = eax;
	left = 0x40u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E7749u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissionMenuElementPictureSprite_VA);
	element = MissionMenuElementPictureSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	edx = (uint8_t)MissionMenuElementColourBlue;
	eax = (((MissionMenuElementColourRed & 0xFFu) | 0xFFFFDC00u) << 8) | (MissionMenuElementColourGreen & 0xFFu);
	vcSprite_width_BITS(MissionMenuElementPictureSprite_VA) = 0x42A60000u;
	vcSprite_height_BITS(MissionMenuElementPictureSprite_VA) = 0x42740000u;
	color = (eax << 8) | (edx & 0xFFu);
	element = MissionMenuElementGUIMainMenuSprite_VA;
	eax = UiElementSetColor(element, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissionMenuElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MissionMenuElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = vcSprite_texture(MissionMenuElementGUIMissionMenuSprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E77CBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = vcSprite_texture(MissionMenuElementGUIMainMenuSprite_VA);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E77D7u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = vcSprite_texture(MissionMenuElementPictureSprite_VA);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E77E3u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
	GameObjectType_startup(MissionMenuElementType_VA) = 0xE7660u;
	GameObjectType_shutdown(MissionMenuElementType_VA) = 0xE77C0u;
	GameObjectType_state_machine(MissionMenuElementType_VA) = 0xE7580u;
	GameObjectFamily_types(family)[18] = MissionMenuElementType_VA;
}

/* Gives a MissionMenuElement its two pictures (+0x2C and +0x30, each set to 88 by 66) and clears its
   state when it has no second one; LevelSelectScreenShowLevel calls it for the level's node. */
void MissionMenuElementSetPictures(uint32_t element_handle, uint32_t first_picture, uint32_t second_picture)
{
	uint32_t ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0, mission_menu_element_handle_2 = 0, second_picture_2 = 0;
	uint32_t saved_second_picture = 0, saved_first_picture = 0;

	saved_first_picture = first_picture;
	saved_second_picture = second_picture;
	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		mission_menu_element_handle_2 = mission_menu_element_handle;
		GameObjectFromHandle(mission_menu_element_handle_2, &mission_menu_element, &ignored, &ignored_2);
	}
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
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, element_handle = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0;

	saved_entry = entry;
	ebx = 0u;
	with_camera = 0u;
	screen_element_start = edi;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	TargetMarkerElement_player_handle(esi) = ScreenElementStart_own(edi);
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
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = RetTrack2TgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E7AEFu, 2, type, name);
	bottom = 0x40u;
	right = 0x40u;
	top = 1u;
	vcSprite_texture(TargetMarkerTrackSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E7B06u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetMarkerTrackSprite_VA);
	element = TargetMarkerTrackSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetMarkerTrackSprite_VA;
	eax = QuadCenterOrigin(element);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TargetMarkerElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetMarkerElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(TargetMarkerTrackSprite_VA);
	if (eax != 0u)
	{
		saved_eax = eax;
		handle = saved_eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000E7B3Fu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
	}
	return eax;
}

/* Appends the three floats at arg0 to the capped point history at edx+0x2C (count in edx+0x194, dropping
   the oldest once 0x1E is reached) and writes the average of the stored points back through arg0. */
void PointHistoryAddAndAverage(uint32_t edx, uint32_t point)
{
	uint8_t ebx = 0;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi = 0, esi = 0, point_2 = 0;
	uint32_t saved_point = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_point = point;
	ecx = MEM32(edx + 0x194u);
	point_2 = point;
	if (ecx != 0x1Eu)
	{
		if ((int32_t)ecx <= 0x1E)
		{
			MEM32(edx + ecx * 3u * 4u + 0x2Cu) = MEM32(point_2);
			MEM32(edx + (MEM32(edx + 0x194u) + 4u) * 3u * 4u) = MEM32(point_2 + 4u);
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x34u) = MEM32(point_2 + 8u);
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
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x14u) = MEM32(point_2);
			MEM32(edx + (MEM32(edx + 0x194u) + 2u) * 3u * 4u) = MEM32(point_2 + 4u);
			MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x1Cu) = MEM32(point_2 + 8u);
			eax = MEM32(edx + 0x194u) - 1u;
		}
		MEM32(edx + 0x194u) = eax;
	}
	else
	{
		x86_rep_movs32(edx + 0x2Cu, edx + 0x38u, 0x57u);
		MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x20u) = MEM32(point_2);
		MEM32(edx + (MEM32(edx + 0x194u) + 3u) * 3u * 4u) = MEM32(point_2 + 4u);
		MEM32(edx + MEM32(edx + 0x194u) * 3u * 4u + 0x28u) = MEM32(point_2 + 8u);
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
	uint32_t aim_point = 0, camera = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity = 0, entity_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, point = 0, position = 0, screen_x = 0, screen_y = 0, shooter = 0, speed = 0, target = 0, target_2 = 0, view = 0, world_point = 0;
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
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(eax + 0x44u);
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			entity_handle = MEM32(g_esp);
			entity = MEM32(g_esp + 4u);
			ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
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
					handle = MEM32(g_esp);
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
					shooter = MEM32(g_esp);
					target_2 = MEM32(g_esp + 4u);
					speed = MEM32(g_esp + 8u);
					aim_point = MEM32(g_esp + 0xCu);
					WeaponComputeInterceptAimPoint(eax, ecx, shooter, target_2, speed, aim_point);
					g_esp = g_esp + 0x10u;
				}
				eax = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				edx = ebp_2;
				point = MEM32(g_esp);
				PointHistoryAddAndAverage(edx, point);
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
				camera = MEM32(g_esp);
				world_point = MEM32(g_esp + 4u);
				screen_x = MEM32(g_esp + 8u);
				screen_y = MEM32(g_esp + 0xCu);
				CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_3, &ebp_2);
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
							edi_2 = g_esp + 0x1Cu;
							target = esi_2;
							MEM32(g_esp + 0x20u) = 0u;
							MEMF(g_esp + 0x24u) = (float)f0;
							view = MEM32(g_esp);
							position = MEM32(g_esp + 4u);
							ScreenMarkerDrawByDistance(target, edi_2, view, position);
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
				edi_2 = g_esp + 0x1Cu;
				target = esi_2;
				MEM32(g_esp + 0x20u) = 0u;
				MEMF(g_esp + 0x24u) = (float)f0;
				view = MEM32(g_esp);
				position = MEM32(g_esp + 4u);
				ScreenMarkerDrawByDistance(target, edi_2, view, position);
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
	uint32_t data_2 = 0, data_3 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, own_handle = 0, sender = 0, sender_2 = 0, target_marker_element = 0, target_marker_element_2 = 0, time_2 = 0, time_3 = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	sender = GameObjectMessage_sender(game_object_message);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0x2EE2u)
		{
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			element_handle = handle;
			ScreenElementFreeCamera(game_object_entry, element_handle);
			eax = 1u;
			return eax;
		}
		time_2 = time;
		sender_2 = sender;
		time_3 = time_2;
		data_3 = saved_data;
		target_marker_element_2 = object;
		own_handle = handle;
		game_object_entry_2 = game_object_entry;
		TargetScreenMarkerDraw(ebx, ebp, sender, edi, game_object_entry_2, own_handle, target_marker_element_2, data_3, time_3, sender_2);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	target_marker_element = object;
	game_object_entry_2 = game_object_entry;
	TargetMarkerElementStart(handle, target_marker_element, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(TargetMarkerElementType_VA) = 0xE7AE0u;
	GameObjectType_shutdown(TargetMarkerElementType_VA) = 0xE7B30u;
	GameObjectType_state_machine(TargetMarkerElementType_VA) = 0xE7F80u;
	GameObjectFamily_types(family)[17] = TargetMarkerElementType_VA;
}

/* The VersusKillsElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t VersusKillsElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, versus_kills_element = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			versus_kills_element = object;
			VersusKillsDraw(versus_kills_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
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
	GameObjectType_startup(VersusKillsElementType_VA) = 0x59010u;
	GameObjectType_shutdown(VersusKillsElementType_VA) = 0x59010u;
	GameObjectType_state_machine(VersusKillsElementType_VA) = 0xE8150u;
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
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edx = 0, element_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ebx = 0u;
	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	eax_2 = TargetReticleElement_flags(edi) | 1u;
	TargetReticleElement_player_handle(edi) = ScreenElementStart_own(screen_element_start);
	TargetReticleElement_target(edi) = 0u;
	TargetReticleElement_flags(edi) = eax_2;
	TargetReticleElement_lock(edi) = 0;
	edx = GameObjectLastObject;
	esi = TargetLockBracketAngles_bracket3_angle_VA(TargetLockCornerAngles_VA);
	ebp = 0xC2340000u;
	ecx_2 = GameObjectLastHandle;
	for (;;)
	{
		player_handle_2 = TargetReticleElement_player_handle(edi);
		if (player_handle_2 != ecx_2)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			edx = GameObjectLastObject;
		}
		else
			eax_2 = edx;
		if (MEM32(eax_2 + 0x44u) != ecx_2)
		{
			player_handle_2 = TargetReticleElement_player_handle(edi);
			if (player_handle_2 != ecx_2)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
			}
			else
				eax_2 = edx;
			handle = MEM32(eax_2 + 0x44u);
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = RetCircleActiveDotTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E835Fu, 2, type, name);
	bottom = 0xDu;
	right = 0xDu;
	top = 1u;
	vcSprite_texture(TargetReticleActiveDotSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E8376u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleActiveDotSprite_VA);
	element = TargetReticleActiveDotSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetReticleActiveDotSprite_VA;
	QuadCenterOrigin(element);
	name = Ret2LockedSolidTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E83A6u, 2, type, name);
	bottom = 0x10u;
	right = 0x10u;
	top = 1u;
	vcSprite_texture(TargetReticleLockedSolidSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E83BDu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleLockedSolidSprite_VA);
	element = TargetReticleLockedSolidSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetReticleLockedSolidSprite_VA;
	QuadCenterOrigin(element);
	name = Ret2Piece1TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E83F0u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(TargetReticleBracket1Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E840Du, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleBracket1Sprite_VA);
	element = TargetReticleBracket1Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = Ret2Piece2TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E8436u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(TargetReticleBracket2Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E8453u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleBracket2Sprite_VA);
	element = TargetReticleBracket2Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetReticleBracket2Sprite_VA;
	QuadCenterOrigin(element);
	name = Ret2Piece3TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E8483u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(TargetReticleBracket3Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E84A0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleBracket3Sprite_VA);
	element = TargetReticleBracket3Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetReticleBracket3Sprite_VA;
	QuadCenterOrigin(element);
	name = Ret2Piece4aTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E84D3u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(TargetReticleBracket4aSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E84F0u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleBracket4aSprite_VA);
	element = TargetReticleBracket4aSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = Ret2Piece4bTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E8519u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(TargetReticleBracket4bSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E8536u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleBracket4bSprite_VA);
	element = TargetReticleBracket4bSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = RetTrack2TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E855Cu, 2, type, name);
	bottom = 0x40u;
	right = 0x40u;
	top = 1u;
	vcSprite_texture(TargetReticleTrackSprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E8573u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(TargetReticleTrackSprite_VA);
	element = TargetReticleTrackSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = TargetReticleTrackSprite_VA;
	eax = QuadCenterOrigin(element);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The TargetReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t TargetReticleElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = vcSprite_texture(TargetReticleActiveDotSprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85ABu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleBracket1Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85B7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleBracket2Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85C3u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleBracket3Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85CEu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleBracket4aSprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85DAu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleBracket4bSprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E85E6u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = vcSprite_texture(TargetReticleTrackSprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E85F1u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(TargetReticleLockedSolidSprite_VA);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E85FDu, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	return eax;
}

/* Projects a 3D point to screen space, rejects it against the TargetLockUpdate manager bounds at
   +0x2C8/+0x2CC, then sizes a quad by distance-derived alpha and draws it with QuadDrawClipped. */
void TargetLockDrawMarker(uint32_t eax, uint32_t edi, uint32_t colour, uint32_t view, uint32_t target_position)
{
	uint32_t camera = 0, color = 0, eax_2 = 0, ebx = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector3 = 0, x = 0, y = 0;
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
		element = TargetReticleTrackSprite_VA;
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(element);
		color = saved_colour;
		element = TargetReticleTrackSprite_VA;
		UiElementSetColor(element, color);
		y = float_to_bits((float)(double)(int32_t)stack_C);
		x = float_to_bits((float)(double)(int32_t)saved_esi);
		element = TargetReticleTrackSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		return;
	}
	f0 = x87_round(1.0 - x87_round(f0 * 0.001f));
	if (f0 > 0.5)
	{
		if (f0 < 1.0)
		{
			f0 = x87_round(f0 * 64.0);
			element = TargetReticleTrackSprite_VA;
			vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = saved_colour;
			element = TargetReticleTrackSprite_VA;
			UiElementSetColor(element, color);
			y = float_to_bits((float)(double)(int32_t)stack_C);
			x = float_to_bits((float)(double)(int32_t)saved_esi);
			element = TargetReticleTrackSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			return;
		}
		f0 = 1.0;
		f0 = x87_round(f0 * 64.0);
		element = TargetReticleTrackSprite_VA;
		vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
		vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
		QuadCenterOrigin(element);
		color = saved_colour;
		element = TargetReticleTrackSprite_VA;
		UiElementSetColor(element, color);
		y = float_to_bits((float)(double)(int32_t)stack_C);
		x = float_to_bits((float)(double)(int32_t)saved_esi);
		element = TargetReticleTrackSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		return;
	}
	f0 = 0.5;
	f0 = x87_round(f0 * 64.0);
	element = TargetReticleTrackSprite_VA;
	vcSprite_height(TargetReticleTrackSprite_VA) = (float)f0;
	vcSprite_width(TargetReticleTrackSprite_VA) = (float)f0;
	QuadCenterOrigin(element);
	color = saved_colour;
	element = TargetReticleTrackSprite_VA;
	UiElementSetColor(element, color);
	y = float_to_bits((float)(double)(int32_t)stack_C);
	x = float_to_bits((float)(double)(int32_t)saved_esi);
	element = TargetReticleTrackSprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
}

/* Computes distance-based bracket alpha and the four clamped corner angles, then draws the four bracket
   edges with QuadDrawRotated and the two corner ticks with QuadDrawClipped. */
void TargetLockDrawBracket(uint32_t eax, uint32_t colour, uint32_t view, uint32_t entity, uint32_t target_position, uint32_t arg4)
{
	uint32_t camera = 0, color = 0, colour_2 = 0, degrees = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, element = 0, entity_2 = 0, esi = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launcher_spec = 0, range = 0, vector3 = 0, x = 0, y = 0;
	uint32_t stack = 0, saved_esi = 0, saved_ebx = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, stack_1FFFF0 = 0, stack_1FFFF8 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_1FFFF8 = entity;
	stack_1FFFF0 = arg4;
	colour_2 = colour;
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
		element = TargetReticleBracket1Sprite_VA;
		MEM32(eax_2 + TargetLockBracketAngles_bracket4a_angle_VA(TargetLockCornerAngles_VA)) = stack_1C;
		MEM32(eax_2 + TargetLockBracketAngles_bracket4b_angle_VA(TargetLockCornerAngles_VA)) = stack_18;
		QuadCenterOrigin(element);
		color = colour_2;
		element = TargetReticleBracket1Sprite_VA;
		UiElementSetColor(element, color);
		degrees = 0xC2340000u;
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		esi = stack_14;
		y = esi;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		edi = stack_10;
		x = edi;
		element = TargetReticleBracket1Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		element = TargetReticleBracket2Sprite_VA;
		vcSprite_height_BITS(TargetReticleBracket2Sprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket2Sprite_VA) = eax_2;
		QuadCenterOrigin(element);
		color = colour_2;
		element = TargetReticleBracket2Sprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_24;
		y = esi;
		x = edi;
		element = TargetReticleBracket2Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		element = TargetReticleBracket3Sprite_VA;
		vcSprite_height_BITS(TargetReticleBracket3Sprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket3Sprite_VA) = eax_2;
		QuadCenterOrigin(element);
		color = colour_2;
		element = TargetReticleBracket3Sprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_20;
		y = esi;
		x = edi;
		element = TargetReticleBracket3Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		element = TargetReticleBracket4aSprite_VA;
		vcSprite_height_BITS(TargetReticleBracket4aSprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket4aSprite_VA) = eax_2;
		QuadCenterOrigin(element);
		color = colour_2;
		element = TargetReticleBracket4aSprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_1C;
		y = esi;
		x = edi;
		element = TargetReticleBracket4aSprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		eax_2 = stack_1FFFF8;
		vcSprite_height_BITS(TargetReticleBracket4bSprite_VA) = eax_2;
		vcSprite_width_BITS(TargetReticleBracket4bSprite_VA) = eax_2;
		element = TargetReticleBracket4bSprite_VA;
		QuadCenterOrigin(element);
		color = colour_2;
		element = TargetReticleBracket4bSprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_18;
		y = esi;
		x = edi;
		element = TargetReticleBracket4bSprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		if (x87_float(stack_24) == -45.0)
		{
			element = TargetReticleActiveDotSprite_VA;
			f0 = x87_round(x87_float(stack_1FFFF0) * 13.0);
			vcSprite_height(TargetReticleActiveDotSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleActiveDotSprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = colour_2;
			element = TargetReticleActiveDotSprite_VA;
			UiElementSetColor(element, color);
			stack_1FFFF8 = float_to_bits((float)(double)(int32_t)saved_ebx);
			stack_18 = float_to_bits((float)(double)(int32_t)saved_esi);
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 23.0) + x87_float(stack_1FFFF8)));
			x = float_to_bits((float)x87_round(x87_float(stack_18) + x87_float(stack)));
			element = TargetReticleActiveDotSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF0) * 16.0);
			element = TargetReticleLockedSolidSprite_VA;
			vcSprite_height(TargetReticleLockedSolidSprite_VA) = (float)f0;
			vcSprite_width(TargetReticleLockedSolidSprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = colour_2;
			element = TargetReticleLockedSolidSprite_VA;
			UiElementSetColor(element, color);
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 7.0) + x87_float(stack_1FFFF8)));
			x = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF0) * 65.0) + x87_float(stack_18)));
			element = TargetReticleLockedSolidSprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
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
	uint32_t a = 0, arg4 = 0, b = 0, camera = 0, colour = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, end_position = 0, entity = 0, entity_2 = 0, entity_handle = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, lock = 0, max_fraction = 0, object_handle = 0, player_handle = 0, position = 0, result = 0, screen_x = 0, screen_y = 0, start_position = 0, target_position = 0, target_position_2 = 0, view = 0, world_point = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0;

	player_handle = TargetReticleElement_player_handle(esi);
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	if (player_handle != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player_handle;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
	player_handle = TargetReticleElement_player_handle(esi);
	if (player_handle != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player_handle;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		player_handle = TargetReticleElement_player_handle(esi);
		if (player_handle != ecx)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = player_handle;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(eax + 0x44u);
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
	entity_handle = MEM32(g_esp);
	entity = MEM32(g_esp + 4u);
	ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
	edx = eax;
	g_esp = g_esp + 8u;
	if (edx != ebp_2)
	{
		if (TargetReticleElement_target(esi) != edx)
		{
			eax = 0u;
			TargetLockResetCornerAngles(eax);
		}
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
		object_handle = MEM32(g_esp);
		position = MEM32(g_esp + 4u);
		EntityGetPosition(object_handle, position);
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
		camera = MEM32(g_esp);
		world_point = MEM32(g_esp + 4u);
		screen_x = MEM32(g_esp + 8u);
		screen_y = MEM32(g_esp + 0xCu);
		CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_3, &ebp_2);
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
				eax = 0u;
				TargetLockResetCornerAngles(eax);
				TargetReticleElement_lock(esi) = 1;
			}
			else
			{
				eax = MEM32(ebx_2 + 0x50u);
				if ((int32_t)MEM32(eax + 0x2C8u) < (int32_t)ecx)
				{
					TargetReticleElement_flags(esi) &= ~2u;
					eax = 0u;
					TargetLockResetCornerAngles(eax);
					TargetReticleElement_lock(esi) = 1;
				}
				else
				{
					ecx = MEM32(g_esp + 0x14u);
					if ((int32_t)ecx < (int32_t)ebp_2 || (int32_t)MEM32(eax + 0x2CCu) < (int32_t)ecx)
					{
						TargetReticleElement_flags(esi) &= ~2u;
						eax = 0u;
						TargetLockResetCornerAngles(eax);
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
						a = MEM32(g_esp);
						b = MEM32(g_esp + 4u);
						f0_2 = VectorDistance(a, b);
						g_esp = g_esp + 8u;
						if (f0_2 <= 1e+01)
						{
							TargetReticleElement_flags(esi) &= ~2u;
							eax = 0u;
							TargetLockResetCornerAngles(eax);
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
							result = MEM32(g_esp);
							start_position = MEM32(g_esp + 4u);
							end_position = MEM32(g_esp + 8u);
							max_fraction = MEM32(g_esp + 0xCu);
							ebp_2 = PositionInterpolateClamped(ebp_2, result, start_position, end_position, max_fraction);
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
		eax = 0u;
		colour = MEM32(g_esp);
		view = MEM32(g_esp + 4u);
		entity_2 = MEM32(g_esp + 8u);
		target_position_2 = MEM32(g_esp + 0xCu);
		arg4 = MEM32(g_esp + 0x10u);
		TargetLockDrawBracket(eax, colour, view, entity_2, target_position_2, arg4);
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
			entity = MEM32(g_esp + 4u);
			index = MEM32(g_esp + 8u);
			eax = EntityLockOnGetHandle(entity, index);
			g_esp = g_esp + 0xCu;
			if (eax != 0u)
			{
				ecx = g_esp + 0x34u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				object_handle = MEM32(g_esp);
				position = MEM32(g_esp + 4u);
				EntityGetPosition(object_handle, position);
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
				camera = MEM32(g_esp);
				world_point = MEM32(g_esp + 4u);
				screen_x = MEM32(g_esp + 8u);
				screen_y = MEM32(g_esp + 0xCu);
				CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_3, &ebp_2);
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
					eax = ebp_2;
					colour = MEM32(g_esp);
					view = MEM32(g_esp + 4u);
					entity_2 = MEM32(g_esp + 8u);
					target_position_2 = MEM32(g_esp + 0xCu);
					arg4 = MEM32(g_esp + 0x10u);
					TargetLockDrawBracket(eax, colour, view, entity_2, target_position_2, arg4);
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
							colour = MEM32(g_esp);
							view = MEM32(g_esp + 4u);
							target_position = MEM32(g_esp + 8u);
							TargetLockDrawMarker(eax, edi_2, colour, view, target_position);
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
										a = MEM32(g_esp);
										b = MEM32(g_esp + 4u);
										f0_2 = VectorDistance(a, b);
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
											result = MEM32(g_esp);
											start_position = MEM32(g_esp + 4u);
											end_position = MEM32(g_esp + 8u);
											max_fraction = MEM32(g_esp + 0xCu);
											ebp_2 = PositionInterpolateClamped(ebp_2, result, start_position, end_position, max_fraction);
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
											edi_2 = g_esp + 0x38u;
											colour = MEM32(g_esp);
											view = MEM32(g_esp + 4u);
											target_position = MEM32(g_esp + 8u);
											TargetLockDrawMarker(eax, edi_2, colour, view, target_position);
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
						eax = ebp_2;
						TargetLockResetCornerAngles(eax);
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
						eax = ebp_2;
						colour = MEM32(g_esp);
						view = MEM32(g_esp + 4u);
						entity_2 = MEM32(g_esp + 8u);
						target_position_2 = MEM32(g_esp + 0xCu);
						arg4 = MEM32(g_esp + 0x10u);
						TargetLockDrawBracket(eax, colour, view, entity_2, target_position_2, arg4);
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
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, target_reticle_element = 0, target_reticle_element_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			target_reticle_element_2 = object;
			TargetLockUpdate(ebx, ebp, target_reticle_element_2, edi);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	target_reticle_element = object;
	screen_element_start = data;
	game_object_entry_2 = game_object_entry;
	TargetReticleElementStart(handle, screen_element_start, target_reticle_element, game_object_entry_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(TargetReticleElementType_VA) = 0xE8350u;
	GameObjectType_shutdown(TargetReticleElementType_VA) = 0xE85A0u;
	GameObjectType_state_machine(TargetReticleElementType_VA) = 0xE90A0u;
	GameObjectFamily_types(family)[15] = TargetReticleElementType_VA;
}

/* The GunCrosshairElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GunCrosshairElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = GuiReticule03TgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E919Fu, 2, type, name);
	bottom = 0x3Fu;
	right = 0x7Fu;
	top = 1u;
	vcSprite_texture(GunCrosshairTopSprite_VA) = eax;
	left = 0x41u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E91B6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunCrosshairTopSprite_VA);
	element = GunCrosshairTopSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = GuiReticule03TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E91DCu, 2, type, name);
	bottom = 0x7Fu;
	right = 0x7Fu;
	top = 0x67u;
	vcSprite_texture(GunCrosshairBottomSprite_VA) = eax;
	left = 0x29u;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000E91F3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunCrosshairBottomSprite_VA);
	element = GunCrosshairBottomSprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The GunCrosshairElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunCrosshairElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = vcSprite_texture(GunCrosshairTopSprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E922Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = vcSprite_texture(GunCrosshairBottomSprite_VA);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E9237u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* Draws the gun's crosshair for the entity its player controls: where the model (class 12, the entity's
   +0x194) has a "gun effects" node, the point 1500 ahead of it along its third axis is put on the screen
   (CameraProjectToScreen) and the two pieces of gui_reticule03.tga drawn there in yellow. Not while the
   player's +0x48 is 5. */
void GunCrosshairElementDraw(uint32_t ebp, uint32_t element_object)
{
	uint32_t a = 0, b = 0, camera = 0, color = 0, ecx = 0, edx = 0, element = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, name = 0, out = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, position = 0, scale = 0, screen_x = 0, screen_y = 0, size = 0, slot = 0, vector = 0, world_point = 0, x = 0, y = 0;
	double f0 = 0;

	g_esp = g_esp - 0x48u;
	x86_call(vcTextGetSize_entry, 0x000E924Au, 0);
	f0 = x87_pop();
	MEMF(g_esp + 8u) = (float)f0;
	player_handle = GunCrosshairElement_player_handle(element_object);
	ecx = GameObjectLastHandle;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		player_2 = player;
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
	player_handle = GunCrosshairElement_player_handle(element_object);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		player = esi;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = GunCrosshairElement_player_handle(element_object);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = esi;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &player, &ignored, &ignored_2);
		esi = player;
	}
	if (esi == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	if (Player_controls(player_2) != 5u && MEM16(esi + 0x196u) == 0xCu)
	{
		name = GunEffectsText_VA;
		handle = MEM32(esi + 0x194u);
		player = ObjectFindEmbeddedChildIndex(handle, name);
		if (player != 0xFFFFFFFFu)
		{
			position = g_esp + 0x18u;
			matrix = g_esp + 0x24u;
			slot = player;
			handle = MEM32(esi + 0x194u);
			SceneObjectGetAttachedTransform(handle, slot, matrix, position, &ignored_3, &ignored);
			ecx = MEM32(g_esp + 0x38u);
			edx = MEM32(g_esp + 0x44u);
			MEM32(g_esp + 0xCu) = MEM32(g_esp + 0x2Cu);
			scale = 0x44BB8000u;
			MEM32(g_esp + 0x10u) = ecx;
			vector = g_esp + 0xCu;
			out = g_esp + 0xCu;
			MEM32(g_esp + 0x14u) = edx;
			VectorScale(out, vector, scale);
			b = g_esp + 0x18u;
			a = g_esp + 0xCu;
			out = g_esp + 0xCu;
			VectorAdd(out, a, b);
			screen_y = g_esp + 4u;
			screen_x = g_esp;
			world_point = g_esp + 0xCu;
			camera = PlayerView_camera(Player_view_VA(player_2));
			CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_3, &ebp);
			player = MEM32(g_esp);
			if (player != 0xFFFFFFFFu)
			{
				edx = MEM32(g_esp + 4u) - 0xDu;
				color = 0xFFF2FE28u;
				element = GunCrosshairTopSprite_VA;
				MEM32(g_esp) = player - 0x1Du;
				MEM32(g_esp + 4u) = edx;
				UiElementSetColor(element, color);
				y = float_to_bits((float)(double)(int32_t)MEM32(g_esp + 4u));
				x = float_to_bits((float)(double)(int32_t)MEM32(g_esp));
				element = GunCrosshairTopSprite_VA;
				QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
				color = 0xFFF2FE28u;
				element = GunCrosshairBottomSprite_VA;
				UiElementSetColor(element, color);
				y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 4u) + 7.0));
				x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp) + 3e+01));
				element = GunCrosshairBottomSprite_VA;
				QuadDrawClipped(element, x, y, &player, &ignored, &ignored_2);
			}
		}
	}
	size = MEM32(g_esp + 8u);
	player = x86_call(vcTextSetSize_entry, 0x000E9403u, 1, size);
	x87_pop();
	g_esp = g_esp + 0x48u;
}

/* The GunCrosshairElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t GunCrosshairElement_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, gun_crosshair_element = 0, handle = 0, id = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			gun_crosshair_element = object;
			GunCrosshairElementDraw(ebp, gun_crosshair_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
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
	GameObjectType_startup(GunCrosshairElementType_VA) = 0xE9190u;
	GameObjectType_shutdown(GunCrosshairElementType_VA) = 0xE9220u;
	GameObjectType_state_machine(GunCrosshairElementType_VA) = 0xE9410u;
	GameObjectFamily_types(family)[14] = GunCrosshairElementType_VA;
}

/* Sets the range global 0x2233FC from edx, clears the 0x222FB0 handle list, and fills it (up to 0x28
   entries) with the handles of GameObjectFamilies(6) objects whose EntityLineOfSightClear against the
   pickup's object (via GameObjectFromHandle) succeeds. */
void PickupReticleElementBuildTargetList(uint32_t edx, uint32_t element, uint32_t force)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity_handle = 0, esi = 0, flags = 0, from_position = 0, handle = 0, ignored = 0, ignored_2 = 0, max_distance = 0, target_handle = 0, to_position = 0;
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
							{
								handle = esi;
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							}
							else
								eax = GameObjectLastObject;
							flags = 0x1FFFDu;
							max_distance = 0x459C4000u;
							target_handle = MEM32(ebp + 0x44u);
							entity_handle = esi;
							to_position = MEM32(ebp + 0x50u);
							from_position = eax + 0xCu;
							EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags, &eax, &ebx, &ebp, &esi);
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
	uint32_t eax_2 = 0, edx = 0, element_handle = 0, force = 0, pickup_reticle_element = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	with_camera = 0u;
	screen_element_start = esi;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	PickupReticleElement_player_handle(ebx) = ScreenElementStart_own(esi);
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
	force = 1u;
	pickup_reticle_element = ebx;
	edx = 0u;
	PickupReticleElementBuildTargetList(edx, pickup_reticle_element, force);
	MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
}

/* The PickupReticleElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PickupReticleElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = PickUpRet05TgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000E96EFu, 2, type, name);
	bottom = 0x10u;
	right = 0x10u;
	top = 1u;
	vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E9706u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA);
	element = PickupReticleElementPickUpRet05Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = PickupReticleElementPickUpRet05Sprite_VA;
	QuadCenterOrigin(element);
	name = PickUpRet03TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E9736u, 2, type, name);
	bottom = 0x20u;
	right = 0x20u;
	top = 1u;
	vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E974Du, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA);
	element = PickupReticleElementPickUpRet03Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = PickupReticleElementPickUpRet03Sprite_VA;
	QuadCenterOrigin(element);
	name = PickUpRet01TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E9780u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E979Du, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA);
	element = PickupReticleElementPickUpRet01Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = PickUpRet02TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E97C6u, 2, type, name);
	bottom = 0x80u;
	right = 0x80u;
	top = 1u;
	vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E97E3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA);
	element = PickupReticleElementPickUpRet02Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = PickupReticleElementPickUpRet02Sprite_VA;
	QuadCenterOrigin(element);
	name = PickUpRet04TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000E9813u, 2, type, name);
	bottom = 0x20u;
	right = 0x20u;
	top = 1u;
	vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA) = eax;
	left = 1u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000E982Au, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA);
	element = PickupReticleElementPickUpRet04Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	element = PickupReticleElementPickUpRet04Sprite_VA;
	eax = QuadCenterOrigin(element);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The PickupReticleElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PickupReticleElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	handle = vcSprite_texture(PickupReticleElementPickUpRet05Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E986Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(PickupReticleElementPickUpRet01Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E9877u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(PickupReticleElementPickUpRet02Sprite_VA);
	x86_call(vcObjectRelease_entry, 0x000E9883u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = vcSprite_texture(PickupReticleElementPickUpRet03Sprite_VA);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E988Eu, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = vcSprite_texture(PickupReticleElementPickUpRet04Sprite_VA);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000E989Au, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	return eax;
}

/* Computes distance and angle from arg1 to arg2, clamps to the element's bounds, and draws the
   PickupReticleElementPickUpRet01/02/03/04/05 sprites with QuadCenterOrigin, UiElementSetColor,
   QuadDrawRotated and QuadDrawClipped. */
void PickupReticleElement_DrawTargetReticle(uint32_t eax, uint32_t edi, uint32_t view, uint32_t target_position, uint32_t arg2, uint32_t slot, uint32_t time, uint32_t pickup_range, uint32_t arg6)
{
	uint32_t camera = 0, color = 0, degrees = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector3 = 0, x = 0, y = 0;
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
		element = PickupReticleElementPickUpRet01Sprite_VA;
		PickupReticleSpin_angle(PickupReticleSpins(esi)) = (float)x87_float(stack_1C);
		f0 = x87_round(x87_float(stack_1FFFF8) * 128.0);
		vcSprite_height(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		stack_18 = float_to_bits((float)f0);
		vcSprite_width(PickupReticleElementPickUpRet01Sprite_VA) = (float)f0;
		QuadCenterOrigin(element);
		color = edi;
		element = PickupReticleElementPickUpRet01Sprite_VA;
		UiElementSetColor(element, color);
		degrees = 0xC2340000u;
		stack_14 = float_to_bits((float)(double)(int32_t)stack_14);
		ebx = stack_14;
		y = ebx;
		stack_10 = float_to_bits((float)(double)(int32_t)stack_10);
		ebp = stack_10;
		x = ebp;
		element = PickupReticleElementPickUpRet01Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		ecx = stack_18;
		element = PickupReticleElementPickUpRet02Sprite_VA;
		vcSprite_height_BITS(PickupReticleElementPickUpRet02Sprite_VA) = ecx;
		vcSprite_width_BITS(PickupReticleElementPickUpRet02Sprite_VA) = ecx;
		QuadCenterOrigin(element);
		color = edi;
		element = PickupReticleElementPickUpRet02Sprite_VA;
		UiElementSetColor(element, color);
		degrees = stack_1C;
		y = ebx;
		x = ebp;
		element = PickupReticleElementPickUpRet02Sprite_VA;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		if (x87_float(stack_1C) == -45.0)
		{
			element = PickupReticleElementPickUpRet05Sprite_VA;
			f0 = x87_round(x87_float(stack_1FFFF8) * 16.0);
			vcSprite_height(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet05Sprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = edi;
			element = PickupReticleElementPickUpRet05Sprite_VA;
			UiElementSetColor(element, color);
			stack_1C = float_to_bits((float)(double)(int32_t)stack_C);
			stack_18 = float_to_bits((float)(double)(int32_t)stack_8);
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 101.0) + x87_float(stack_1C)));
			x = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * 63.0) + x87_float(stack_18)));
			element = PickupReticleElementPickUpRet05Sprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			f0 = x87_round(x87_float(stack_1FFFF8) * 32.0);
			element = PickupReticleElementPickUpRet03Sprite_VA;
			vcSprite_height(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet03Sprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = edi;
			element = PickupReticleElementPickUpRet03Sprite_VA;
			UiElementSetColor(element, color);
			degrees = 0xC2340000u;
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * -18.0) + x87_float(stack_1C)));
			x = float_to_bits((float)x87_round(x87_float(stack_18) + x87_float(stack)));
			element = PickupReticleElementPickUpRet03Sprite_VA;
			QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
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
			element = PickupReticleElementPickUpRet04Sprite_VA;
			f0 = x87_round(x87_round(FLOAT_AT(PickupReticleCounters(esi) * 4u + PickupReticlePulseSizes_VA) * 32.0) * x87_float(stack_1FFFF8));
			vcSprite_height(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			vcSprite_width(PickupReticleElementPickUpRet04Sprite_VA) = (float)f0;
			QuadCenterOrigin(element);
			color = edi;
			element = PickupReticleElementPickUpRet04Sprite_VA;
			UiElementSetColor(element, color);
			eax_2 = (PickupReticleCounters(esi) * 3u) << 2;
			y = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax_2 + Vector3_z_VA(PickupReticlePulseOffsets_VA))) + x87_float(stack_1C)));
			x = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax_2 + PickupReticlePulseOffsets_VA)) + x87_float(stack_18)));
			element = PickupReticleElementPickUpRet04Sprite_VA;
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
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
	uint32_t arg2 = 0, arg6 = 0, camera = 0, camera_2 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, flags = 0, from_position = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_distance = 0, pickup_range = 0, pickup_reticle_element = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, screen_x = 0, screen_y = 0, slot = 0, target_handle = 0, target_position = 0, time_2 = 0, to_position = 0, world_point = 0;
	uint32_t stack = 0, saved_time = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_time = time;
	pickup_reticle_element = eax;
	ebx = 0u;
	player_handle = PickupReticleElement_player_handle(pickup_reticle_element);
	MEM32(g_esp + 0x1Cu) = 0u;
	ObjectHandleIsAlive(player_handle, &eax_2, &ignored, &ignored_2);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return;
	}
	player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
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
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
		if (player_handle_2 != ecx)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		}
		else
			player = GameObjectLastObject;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		MEM32(g_esp + 0xCu) = entity;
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
		player_handle_2 = PickupReticleElement_player_handle(pickup_reticle_element);
		if (player_handle_2 != ecx)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			ebp = player;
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
								{
									handle = esi;
									GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
								}
								else
									eax_2 = GameObjectLastObject;
								flags = 0x1FFFDu;
								max_distance = 0x459C4000u;
								target_handle = MEM32(ebp + 0x44u);
								entity_handle_2 = esi;
								to_position = MEM32(ebp + 0x50u);
								from_position = eax_2 + 0xCu;
								EntityLineOfSightClear(from_position, to_position, entity_handle_2, target_handle, max_distance, flags, &eax_2, &ebx, &ebp, &esi);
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
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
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
							handle = esi;
							GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
							edi = eax_2;
						}
						else
							edi = GameObjectLastObject;
						if ((esi & 0x3F800u) == 0x1800u)
							MEM32(g_esp + 0x18u) = 0xFAFF0000u;
						handle = MEM32(edi + 0x54u);
						x86_call(vcSceneObjectGetFlags_entry, 0x000E9F97u, 1, handle);
						eax_2 = g_eax;
						ignored = g_ecx;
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
									handle = MEM32(edi + 0x54u);
									x86_call(vcSceneObjectGetFlags_entry, 0x000EA029u, 1, handle);
									eax_2 = g_eax;
									ignored = g_ecx;
									if ((eax_2 & 4u) == 0u)
									{
										MEM32(g_esp + 0x34u) = MEM32(esi);
										MEM32(g_esp + 0x38u) = MEM32(edi + 0x10u);
										ecx = MEM32(edi + 0x14u);
										screen_y = g_esp + 4u;
										MEMF(g_esp + 0x38u) = (float)x87_round(FLOAT_AT(g_esp + 0x38u) + 0.5);
										MEM32(g_esp + 0x3Cu) = ecx;
										screen_x = g_esp;
										world_point = g_esp + 0x34u;
										camera = MEM32(stack + 0x50u);
										CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_3, &ebp);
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
													player_2 = stack;
													MEMF(g_esp + 0x10u) = (float)f0;
													entity_handle = Player_entity_handle(player_2);
													eax_2 = GameObjectGetFlagState(entity_handle);
													esi = MEM32(g_esp + 0x1Cu);
													eax_2--;
													carry = eax_2 != 0u;
													eax_2 = 0u - eax_2;
													arg6 = eax_2 - eax_2 - carry + 1u;
													pickup_range = MEM32(g_esp + 0x10u);
													time_2 = saved_time;
													camera_2 = PlayerView_camera(Player_view_VA(player_2));
													edi = MEM32(g_esp + 0x18u);
													slot = esi;
													arg2 = g_esp + 0x40u;
													target_position = g_esp + 0x34u;
													eax_2 = MEM32(g_esp + 0xCu);
													camera = camera_2;
													PickupReticleElement_DrawTargetReticle(eax_2, edi, camera, target_position, arg2, slot, time_2, pickup_range, arg6);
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
	uint32_t data_2 = 0, eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, pickup_reticle_element = 0, pickup_reticle_element_2 = 0, time_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			time_2 = time;
			pickup_reticle_element = saved_object;
			PickupReticleElement_DrawVisibleReticles(pickup_reticle_element, time_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	pickup_reticle_element_2 = object;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	PickupReticleElement_ResetTargets(handle, pickup_reticle_element_2, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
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
	GameObjectType_startup(PickupReticleElementType_VA) = 0xE96E0u;
	GameObjectType_shutdown(PickupReticleElementType_VA) = 0xE9860u;
	GameObjectType_state_machine(PickupReticleElementType_VA) = 0xEA190u;
	GameObjectFamily_types(family)[13] = PickupReticleElementType_VA;
}

/* Draws the incoming missile element's label with vcFormat/vcFormatLast/vcTextWidth/vcTextDraw at the
   element's position and color, then uses EntityOldestIncomingMissileSlot on the target's parent object
   to set the element's show flag and resets its color and timer when the target is gone. */
void IncomingMissileElement_Draw(uint32_t eax, uint32_t esi)
{
	uint32_t zero = 0;
	uint32_t color = 0, eax_2 = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, format = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0, player_handle_2 = 0, size = 0, text = 0, text_2 = 0, x = 0, y = 0;
	uint32_t stack = 0, saved_eax = 0, saved_ecx = 0, stack_18 = 0;
	double f0 = 0;

	ebx = eax;
	player_handle = IncomingMissileElement_player_handle(esi);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = IncomingMissileElement_player_handle(esi);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = GameObjectLastObject;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &player, &ignored, &ignored_2);
		entity = player;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return;
	if (IncomingMissileElement_showing(esi) != 0u)
	{
		size = 0x41600000u;
		player = x86_call(vcTextSetSize_entry, 0x000EA2F7u, 1, size);
		x87_pop();
		ignored_3 = x86_call(vcFormatClear_entry, 0x000EA2FEu, 0);
		format = IncomingMissileText_VA;
		x86_call(vcFormat_entry, 0x000EA308u, 1, format);
		eax_2 = x86_call(vcFormatLast_entry, 0x000EA310u, 0);
		saved_eax = eax_2;
		ecx = ((uint32_t)IncomingMissileElement_alpha(esi) << 24) | 0xFF0000u;
		saved_ecx = ecx;
		stack_18 = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[1] + 1e+01));
		stack = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[2]);
		eax_2 = x86_call(vcFormatLast_entry, 0x000EA337u, 0);
		text = eax_2;
		x86_call(vcTextWidth_entry, 0x000EA33Du, 1, text);
		ecx = g_ecx;
		f0 = x87_pop();
		x = float_to_bits((float)x87_round(x87_round(x87_float(stack) - f0) - 1e+01));
		y = stack_18;
		color = saved_ecx;
		text_2 = saved_eax;
		x86_call(vcTextDraw_entry, 0x000EA34Fu, 4, x, y, color, text_2);
		ignored_3 = g_eax;
		ignored = g_ecx;
		if (IncomingMissileElement_flash_time(esi) < ebx)
		{
			eax_2 = IncomingMissileElement_alpha(esi) + 0x20u;
			IncomingMissileElement_flash_time(esi) = ebx + 0xAu;
			IncomingMissileElement_alpha(esi) = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, 0xFFu);
		}
	}
	player_handle = IncomingMissileElement_player_handle(esi);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	entity_2 = entity;
	entity_handle = Player_entity_handle(player);
	eax_2 = EntityOldestIncomingMissileSlot(entity_handle, entity_2);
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
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, incoming_missile_element = 0, incoming_missile_element_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, time_2 = 0, with_camera = 0;
	uint32_t saved_time = 0, saved_object = 0;

	saved_object = object;
	saved_time = time;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			incoming_missile_element_2 = object;
			time_2 = time;
			IncomingMissileElement_Draw(time_2, incoming_missile_element_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	incoming_missile_element = saved_object;
	IncomingMissileElement_player_handle(incoming_missile_element) = ScreenElementStart_own(screen_element_start);
	IncomingMissileElement_showing(incoming_missile_element) = 0u;
	IncomingMissileElement_alpha(incoming_missile_element) = 0xFF;
	IncomingMissileElement_flash_time(incoming_missile_element) = saved_time;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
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
	GameObjectType_startup(IncomingMissileElementType_VA) = 0x59010u;
	GameObjectType_shutdown(IncomingMissileElementType_VA) = 0x59010u;
	GameObjectType_state_machine(IncomingMissileElementType_VA) = 0xEA3C0u;
	GameObjectFamily_types(family)[10] = IncomingMissileElementType_VA;
}

/* Draws the item held piece (hud_logo_pu.tga) at the element's place while the entity its player
   controls (the player's +0x44) holds an item (the entity's +0x190). */
void ItemHeldElementDraw(uint32_t element_object)
{
	uint32_t eax = 0, edx = 0, element = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, x = 0, y = 0;

	player_handle = ItemHeldElement_player_handle(element_object);
	edx = GameObjectLastHandle;
	if (player_handle != edx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) == edx)
	{
		eax = player_2;
		if (eax != 0u && MEM32(eax + 0x190u) != 0u)
		{
			y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
			x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
			element = ItemHeldPowerUpLogoSprite_VA;
			QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
		}
		return;
	}
	player_handle_3 = ItemHeldElement_player_handle(element_object);
	if (player_handle_3 != edx)
	{
		player_handle_2 = player_handle_3;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = player_2;
	entity_handle = Player_entity_handle(player);
	GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	if (eax != 0u && MEM32(eax + 0x190u) != 0u)
	{
		y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
		x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
		element = ItemHeldPowerUpLogoSprite_VA;
		QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	}
}

/* The ItemHeldElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t ItemHeldElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, item_held_element = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			item_held_element = object;
			ItemHeldElementDraw(item_held_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* The ItemHeldElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ItemHeldElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HudLogoPuTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000EA61Fu, 2, type, name);
	bottom = 0x1Fu;
	right = 0x1Fu;
	top = 0u;
	vcSprite_texture(ItemHeldPowerUpLogoSprite_VA) = eax;
	left = 0u;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000EA636u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(ItemHeldPowerUpLogoSprite_VA);
	element = ItemHeldPowerUpLogoSprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The ItemHeldElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t ItemHeldElement_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0;

	eax = vcSprite_texture(ItemHeldPowerUpLogoSprite_VA);
	saved_eax = eax;
	handle = saved_eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x000EA66Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
	GameObjectType_startup(ItemHeldElementType_VA) = 0xEA610u;
	GameObjectType_shutdown(ItemHeldElementType_VA) = 0xEA660u;
	GameObjectType_state_machine(ItemHeldElementType_VA) = 0xEA560u;
	GameObjectFamily_types(family)[9] = ItemHeldElementType_VA;
}

/* Draws the HUD gauge whose state is at the pointer in esi: resolves the game object from the handle at
   esi+0x28 and its owner at +0x44 with GameObjectFromHandle, clamps the object's field 0x174 and the
   gauge value at esi+0x2C against esi+0x34 into 0..44, and draws the bar rect with vcRectSet and the
   labels with UiElementSetBoundsFromObject, UiElementSetColor, QuadDrawClipped and QuadDrawRotated
   (probably a player status/energy bar). */
void HudGaugeDraw(uint32_t eax, uint32_t esi)
{
	uint32_t bottom = 0, color = 0, degrees = 0, drain_time = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, element = 0, entity = 0, entity_2 = 0, entity_handle = 0, flip_x = 0, flip_y = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	ecx = GameObjectLastHandle;
	ebx = eax;
	player_handle = EnemyTargetElement_player_handle(esi);
	g_esp = g_esp - 0x10u;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = player;
		player = GameObjectLastObject;
	}
	else
	{
		player = GameObjectLastObject;
		player_2 = player;
	}
	if (Player_entity_handle(player_2) != ecx)
	{
		player_handle_3 = EnemyTargetElement_player_handle(esi);
		if (player_handle_3 != ecx)
		{
			player_handle_2 = player_handle_3;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = entity;
		player = GameObjectLastObject;
	}
	else
		edi = player;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	player_handle_3 = EnemyTargetElement_player_handle(esi);
	if (player_handle_3 != ecx)
	{
		player_handle_2 = player_handle_3;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	entity_2 = edi;
	entity_handle = MEM32(player + 0x44u);
	ObjectGetTargetHandle(entity_handle, entity_2, &eax_2, &ignored);
	edi = eax_2;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		bottom = 0xC6u;
		right = 0x1Du;
		top = 0xC6u - x87_ftol(x87_float(stack));
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EAA4Cu, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(EnemyTargetFillBodySprite_VA);
		element = EnemyTargetFillBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu) | (EnemyTargetAlphaScratch(1) << 8)) << 8) | (EnemyTargetZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu);
		element = EnemyTargetFillBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack_1C = x87_ftol(x87_float(stack_1C));
	f0 = (double)(int32_t)stack_1C;
	if (f0 < 44.0 || (double)vcSprite_height(EnemyTargetLagBodySprite_VA) < 44.0)
	{
		bottom = 0xC6u;
		right = 0x1Du;
		top = 0xC6u - x87_ftol(f0);
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EAAFFu, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(EnemyTargetLagBodySprite_VA);
		element = EnemyTargetLagBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu);
		element = EnemyTargetLagBodySprite_VA;
		UiElementSetColor(element, color);
	}
	eax_2 = edi;
	eax_2 = EntityHandleGetCategory(eax_2);
	edi = eax_2;
	if ((int32_t)edi >= 0)
	{
		stack_1C = ScreenElement_rect(esi)[1] + 0xAu;
		y = float_to_bits((float)(double)(int32_t)stack_1C);
		x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 5.0));
		element = EnemyTargetBackPanelSprite_VA;
		QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
		stack_1C = ScreenElement_rect(esi)[1] + 6u;
		y = float_to_bits((float)(double)(int32_t)stack_1C);
		x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 19.0));
		element = EnemyTargetCategoryPanelSprite_VA;
		QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
		stack_1C = ScreenElement_rect(esi)[1] + 6u;
		y = float_to_bits((float)(double)(int32_t)stack_1C);
		x = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 13.0) - 3.0));
		element = EnemyTargetCategorySprites(edi);
		QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	}
	stack_1C = ScreenElement_rect(esi)[1] + 0x11u;
	f0 = (double)(int32_t)stack_1C;
	stack_1C = ScreenElement_rect(esi)[0] + 0x40u;
	stack_20 = float_to_bits((float)f0);
	edi = stack_20;
	y = edi;
	x = float_to_bits((float)x87_round((double)(int32_t)stack_1C - 2.0));
	element = EnemyTargetFrameBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	stack_1C = ScreenElement_rect(esi)[0] + 0x6Bu;
	degrees = 0x42B40000u;
	y = edi;
	stack_1C = float_to_bits((float)(double)(int32_t)stack_1C);
	vcSprite_height(EnemyTargetFrameStretchSprite_VA) = (float)x87_round((double)EnemyTargetElement_gauge_height(esi) - 44.0);
	x = float_to_bits((float)x87_round((double)vcSprite_width(EnemyTargetFrameBodySprite_VA) + x87_float(stack_1C)));
	element = EnemyTargetFrameStretchSprite_VA;
	QuadDrawRotated(element, x, y, degrees, &ignored_3, &ignored);
	degrees = 0x42B40000u;
	y = edi;
	x = float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_round((double)vcSprite_height(EnemyTargetFrameStretchSprite_VA) + (double)vcSprite_width(EnemyTargetFrameBodySprite_VA)) + x87_float(stack_1C)) - 44.0) - 14.0) + 14.5));
	element = EnemyTargetFrameCapSprite_VA;
	QuadDrawRotated(element, x, y, degrees, &ignored_3, &ignored);
	degrees = 0x42B40000u;
	stack_20 = float_to_bits((float)x87_round(x87_float(stack_20) + 1.0));
	y = stack_20;
	x = float_to_bits((float)x87_round(x87_float(stack_1C) - x87_round(44.0 - (double)vcSprite_height(EnemyTargetFillBodySprite_VA))));
	element = EnemyTargetFillBodySprite_VA;
	QuadDrawRotated(element, x, y, degrees, &ignored_3, &ignored);
	degrees = 0xC2B40000u;
	f0 = x87_round(x87_round((double)vcSprite_width(EnemyTargetFillStretchSprite_VA) + x87_float(stack_20)) + 1.0);
	vcSprite_height_BITS(EnemyTargetFillStretchSprite_VA) = stack_18;
	y = float_to_bits((float)f0);
	x = float_to_bits((float)x87_round(x87_round(x87_round(x87_round(x87_float(stack_1C) + x87_float(stack)) - 44.0) - 14.0) + 11.5));
	element = EnemyTargetFillStretchSprite_VA;
	QuadDrawRotated(element, x, y, degrees, &ignored_3, &ignored);
	g_esp = g_esp + 0x10u;
}

/* The EnemyTargetElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t EnemyTargetElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, element_handle = 0, enemy_target_element = 0, enemy_target_element_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, time_2 = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			enemy_target_element_2 = object;
			time_2 = time;
			HudGaugeDraw(time_2, enemy_target_element_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	enemy_target_element = saved_object;
	EnemyTargetElement_shown_hp_BITS(enemy_target_element) = 0u;
	EnemyTargetElement_drain_time(enemy_target_element) = 0u;
	EnemyTargetElement_player_handle(enemy_target_element) = ScreenElementStart_own(screen_element_start);
	EnemyTargetElement_gauge_height_BITS(enemy_target_element) = 0u;
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* The EnemyTargetElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t EnemyTargetElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t bottom = 0, color = 0, destination = 0, eax = 0, ecx = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, source = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000EAE1Fu, 2, type, name);
	bottom = 0x8Fu;
	right = 0xB7u;
	top = 0x7Du;
	vcSprite_texture(EnemyTargetFrameBodySprite_VA) = eax;
	left = 0x8Bu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EAE3Fu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetFrameBodySprite_VA);
	element = EnemyTargetFrameBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu);
	element = EnemyTargetFrameBodySprite_VA;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EAEADu, 2, type, name);
	bottom = 0x18u;
	right = 0x16u;
	top = 0x10u;
	left = 8u;
	rect = g_esp;
	vcSprite_texture(EnemyTargetFrameStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EAEC7u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetFrameStretchSprite_VA);
	element = EnemyTargetFrameStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu);
	element = EnemyTargetFrameStretchSprite_VA;
	vcSprite_height_BITS(EnemyTargetFrameStretchSprite_VA) = 0x42340000u;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EAF3Eu, 2, type, name);
	bottom = 7u;
	vcSprite_texture(EnemyTargetFrameCapSprite_VA) = eax;
	right = 0x16u;
	top = 4u;
	left = 8u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EAF55u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetFrameCapSprite_VA);
	element = EnemyTargetFrameCapSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(4);
	ecx = LagBarColours_frame_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(EnemyTargetColours_VA) & 0xFFu);
	element = EnemyTargetFrameCapSprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EAFC5u, 2, type, name);
	bottom = 0xC6u;
	right = 0x1Du;
	top = 0x9Au;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(EnemyTargetFillBodySprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EAFE2u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetFillBodySprite_VA);
	element = EnemyTargetFillBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(3);
	ecx = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu);
	element = EnemyTargetFillBodySprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB052u, 2, type, name);
	bottom = 0x93u;
	right = 0x18u;
	top = 0x10u;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(EnemyTargetFillStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EB06Cu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetFillStretchSprite_VA);
	element = EnemyTargetFillStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(EnemyTargetFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)EnemyTargetZeroColours(3);
	ecx = LagBarColours_fill_red(EnemyTargetColours_VA) & 0xFFu;
	EnemyTargetAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(EnemyTargetColours_VA) & 0xFFu);
	element = EnemyTargetFillStretchSprite_VA;
	vcSprite_height_BITS(EnemyTargetFillStretchSprite_VA) = 0x42340000u;
	UiElementSetColor(element, color);
	source = EnemyTargetFillBodySprite_VA;
	destination = EnemyTargetLagBodySprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu);
	element = EnemyTargetLagBodySprite_VA;
	UiElementSetColor(element, color);
	source = EnemyTargetFillStretchSprite_VA;
	destination = EnemyTargetLagStretchSprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((EnemyTargetZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(EnemyTargetColours_VA) << 8)) << 8) | (EnemyTargetZeroColours(2) & 0xFFu)) << 8) | (EnemyTargetZeroColours(1) & 0xFFu);
	element = EnemyTargetLagStretchSprite_VA;
	UiElementSetColor(element, color);
	name = HudPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB188u, 2, type, name);
	bottom = 0xC1u;
	right = 0xFEu;
	top = 0x91u;
	left = 0x9Du;
	rect = g_esp;
	vcSprite_texture(EnemyTargetBackPanelSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EB1ABu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetBackPanelSprite_VA);
	element = EnemyTargetBackPanelSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HudPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB1D4u, 2, type, name);
	bottom = 0xFEu;
	right = 0xFDu;
	top = 0xC4u;
	left = 0xCFu;
	rect = g_esp;
	vcSprite_texture(EnemyTargetCategoryPanelSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EB1F7u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(EnemyTargetCategoryPanelSprite_VA);
	element = EnemyTargetCategoryPanelSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	bottom = 0x3Fu;
	right = 0x3Fu;
	top = 0u;
	left = 0u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EB223u, 5, rect, left, top, right, bottom);
	name = HUDEnemyDsTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB232u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(3);
	vcSprite_texture(EnemyTargetCategorySprites(3)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyDeTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB257u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(4);
	vcSprite_texture(EnemyTargetCategorySprites(4)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyZTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB27Cu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(5);
	vcSprite_texture(EnemyTargetCategorySprites(5)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyVTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB2A4u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(6);
	vcSprite_texture(EnemyTargetCategorySprites(6)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyGhmtTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB2C9u, 2, type, name);
	flip_y = 0u;
	vcSprite_texture(EnemyTargetCategorySprites(7)) = eax;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(7);
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyGlmtTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB2F1u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(8);
	vcSprite_texture(EnemyTargetCategorySprites(8)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyGltTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB316u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(9);
	vcSprite_texture(EnemyTargetCategorySprites(9)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyMpaTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB33Bu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(10);
	vcSprite_texture(EnemyTargetCategorySprites(10)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyRpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB363u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(11);
	vcSprite_texture(EnemyTargetCategorySprites(11)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyTTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB388u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(12);
	vcSprite_texture(EnemyTargetCategorySprites(12)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyHapTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB3B0u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(13);
	vcSprite_texture(EnemyTargetCategorySprites(13)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyLapTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB3D5u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	vcSprite_texture(EnemyTargetCategorySprites(14)) = eax;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(14);
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemySpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB3FAu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(15);
	vcSprite_texture(EnemyTargetCategorySprites(15)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyBpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB422u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(1);
	vcSprite_texture(EnemyTargetCategorySprites(1)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyFpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB447u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(2);
	vcSprite_texture(EnemyTargetCategorySprites(2)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyOpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB46Fu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites_VA;
	vcSprite_texture(EnemyTargetCategorySprites(0)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyCTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB494u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(16);
	vcSprite_texture(EnemyTargetCategorySprites(16)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyMTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB4B9u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(17);
	vcSprite_texture(EnemyTargetCategorySprites(17)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyZwsaTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB4E1u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	vcSprite_texture(EnemyTargetCategorySprites(18)) = eax;
	object = eax;
	element = EnemyTargetCategorySprites(18);
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyZwhaTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB506u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(19);
	vcSprite_texture(EnemyTargetCategorySprites(19)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyZwlaTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB52Eu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(20);
	vcSprite_texture(EnemyTargetCategorySprites(20)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyZsTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB553u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(21);
	vcSprite_texture(EnemyTargetCategorySprites(21)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HudEnemyShpTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB578u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(22);
	vcSprite_texture(EnemyTargetCategorySprites(22)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyNTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB5A0u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(23);
	vcSprite_texture(EnemyTargetCategorySprites(23)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyGTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB5C5u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(24);
	vcSprite_texture(EnemyTargetCategorySprites(24)) = eax;
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemyHTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB5EDu, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	vcSprite_texture(EnemyTargetCategorySprites(25)) = eax;
	element = EnemyTargetCategorySprites(25);
	UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	name = HUDEnemySTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EB612u, 2, type, name);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = EnemyTargetCategorySprites(26);
	vcSprite_texture(EnemyTargetCategorySprites(26)) = eax;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The EnemyTargetElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t EnemyTargetElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = EnemyTargetFillBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetFillStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetFrameBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetFrameStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetFrameCapSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetLagBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetLagStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetBackPanelSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = EnemyTargetCategoryPanelSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	esi = EnemyTargetCategorySprites_VA;
	do
	{
		field = esi;
		vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(EnemyTargetElementType_VA) = 0xEAE10u;
	GameObjectType_shutdown(EnemyTargetElementType_VA) = 0xEB630u;
	GameObjectType_state_machine(EnemyTargetElementType_VA) = 0xEAD50u;
	GameObjectFamily_types(family)[8] = EnemyTargetElementType_VA;
}

/* Sets the element's tracked object handle from the object at ecx+0x18, zeroes its displayed value and
   animation timer, computes its full bar width from FLOAT_AT(0x223E60)+75, and when the object resolved
   through GameObjectFromHandle holds a value above 2.5e+04 scales that width by 4e-05 of the value. */
void HealthBarInit(uint32_t eax, uint32_t ecx, uint32_t esi, uint32_t entry)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, element_handle = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_3 = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;

	game_object_entry = entry;
	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	HealthBarElement_shown_hp_BITS(esi) = 0u;
	HealthBarElement_drain_time(esi) = 0u;
	ecx = ScreenElementStart_own(screen_element_start);
	HealthBarElement_player_handle(esi) = ecx;
	eax = ecx;
	HealthBarElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(HealthBarFrameBodySprite_VA) + 75.0);
	ecx_2 = GameObjectLastHandle;
	if (eax != ecx_2)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
		player_handle_2 = HealthBarElement_player_handle(esi);
		if (player_handle_2 != ecx_2)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
		}
		else
			eax_2 = edi;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
	uint32_t bottom = 0, color = 0, drain_time = 0, ecx = 0, edi = 0, element = 0, entity = 0, entity_handle = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	ecx = GameObjectLastHandle;
	edi = eax;
	player_handle = HealthBarElement_player_handle(esi);
	g_esp = g_esp - 0x10u;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = HealthBarElement_player_handle(esi);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = player_2;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		ecx = entity;
	}
	else
		ecx = player_2;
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
		bottom = 0xF9u;
		right = 0x1Du;
		top = 0xF9u - x87_ftol(x87_float(stack_1C));
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EB9F6u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(HealthBarFillBodySprite_VA);
		element = HealthBarFillBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu) | (HealthBarAlphaScratch(1) << 8)) << 8) | (HealthBarZeroColours(3) & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu);
		element = HealthBarFillBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack_24 = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack_24;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 95.0 || (double)vcSprite_height(HealthBarLagBodySprite_VA) < 95.0)
	{
		bottom = 0xF9u;
		right = 0x1Du;
		top = 0xF9u - x87_ftol(x87_float(stack_24));
		left = 0xDu;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EBAB1u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(HealthBarLagBodySprite_VA);
		element = HealthBarLagBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu);
		element = HealthBarLagBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)(double)(int32_t)stack);
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = HealthBarFrameBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height(HealthBarFrameStretchSprite_VA) = (float)x87_round((double)HealthBarElement_bar_height(esi) - 95.0);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(HealthBarFrameStretchSprite_VA)));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = HealthBarFrameStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x5Fu;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(HealthBarFrameStretchSprite_VA)) - 1.0));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = HealthBarFrameCapSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = HealthBarLagBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(HealthBarLagStretchSprite_VA) = stack_20;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = HealthBarLagStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = HealthBarFillBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(HealthBarFillStretchSprite_VA) = stack_18;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 1.0));
	element = HealthBarFillStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The HealthBarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t HealthBarElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, health_bar_element = 0, id = 0, screen_element_start = 0, time_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			health_bar_element = object;
			time_2 = time;
			HealthBarDraw(time_2, health_bar_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(game_object_entry, element_handle);
		eax = 1u;
		return eax;
	}
	health_bar_element = object;
	screen_element_start = data;
	game_object_entry_2 = game_object_entry;
	HealthBarInit(handle, screen_element_start, health_bar_element, game_object_entry_2);
	eax = 1u;
	return eax;
}

/* The HealthBarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t HealthBarElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t bottom = 0, color = 0, destination = 0, eax = 0, ecx = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, source = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000EBD0Fu, 2, type, name);
	bottom = 0x87u;
	right = 0x1Au;
	top = 0x28u;
	vcSprite_texture(HealthBarFrameBodySprite_VA) = eax;
	left = 8u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EBD29u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(HealthBarFrameBodySprite_VA);
	element = HealthBarFrameBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu);
	element = HealthBarFrameBodySprite_VA;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EBD97u, 2, type, name);
	bottom = 0x18u;
	right = 0x16u;
	top = 0x10u;
	left = 8u;
	rect = g_esp;
	vcSprite_texture(HealthBarFrameStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EBDB1u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(HealthBarFrameStretchSprite_VA);
	element = HealthBarFrameStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu);
	element = HealthBarFrameStretchSprite_VA;
	vcSprite_height_BITS(HealthBarFrameStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EBE28u, 2, type, name);
	bottom = 7u;
	vcSprite_texture(HealthBarFrameCapSprite_VA) = eax;
	right = 0x16u;
	top = 4u;
	left = 8u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EBE3Fu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(HealthBarFrameCapSprite_VA);
	element = HealthBarFrameCapSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(4);
	ecx = LagBarColours_frame_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_frame_blue(HealthBarColours_VA) & 0xFFu);
	element = HealthBarFrameCapSprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EBEAFu, 2, type, name);
	bottom = 0xF9u;
	right = 0x1Du;
	top = 0x9Au;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(HealthBarFillBodySprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EBECCu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(HealthBarFillBodySprite_VA);
	element = HealthBarFillBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(3);
	ecx = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu);
	element = HealthBarFillBodySprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EBF3Cu, 2, type, name);
	bottom = 0x93u;
	right = 0x18u;
	top = 0x10u;
	left = 0xDu;
	rect = g_esp;
	vcSprite_texture(HealthBarFillStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EBF56u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(HealthBarFillStretchSprite_VA);
	element = HealthBarFillStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(HealthBarFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HealthBarZeroColours(3);
	ecx = LagBarColours_fill_red(HealthBarColours_VA) & 0xFFu;
	HealthBarAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (LagBarColours_fill_blue(HealthBarColours_VA) & 0xFFu);
	element = HealthBarFillStretchSprite_VA;
	vcSprite_height_BITS(HealthBarFillStretchSprite_VA) = 0x42960000u;
	UiElementSetColor(element, color);
	source = HealthBarFillBodySprite_VA;
	destination = HealthBarLagBodySprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu);
	element = HealthBarLagBodySprite_VA;
	UiElementSetColor(element, color);
	source = HealthBarFillStretchSprite_VA;
	destination = HealthBarLagStretchSprite_VA;
	vcObjectCopyConstruct(destination, source);
	color = (((((HealthBarZeroColours(0) & 0xFFu) | (LagBarColours_lag_alpha(HealthBarColours_VA) << 8)) << 8) | (HealthBarZeroColours(2) & 0xFFu)) << 8) | (HealthBarZeroColours(1) & 0xFFu);
	element = HealthBarLagStretchSprite_VA;
	eax = UiElementSetColor(element, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The HealthBarElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t HealthBarElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = HealthBarFillBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarFillStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarFrameBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarFrameStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarFrameCapSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarLagBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = HealthBarLagStretchSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(HealthBarElementType_VA) = 0xEBD00u;
	GameObjectType_shutdown(HealthBarElementType_VA) = 0xEC070u;
	GameObjectType_state_machine(HealthBarElementType_VA) = 0xEBC60u;
	GameObjectFamily_types(family)[7] = HealthBarElementType_VA;
}

/* Stores the handle at arg1+0x18 into the screen element's target field (esi+0x28) and computes its size
   (esi+0x2C) from the resolved target entity's distance value via GameObjectFromHandle, then sets
   ebx+0x18 to -1. */
void SniperChargeGaugeInit(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, element_handle = 0, handle = 0, ignored = 0, ignored_3 = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;

	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	ecx = ScreenElementStart_own(screen_element_start);
	SniperChargeGaugeElement_player_handle(esi) = ecx;
	eax = ecx;
	SniperChargeGaugeElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(SniperChargeGaugeFrameBodySprite_VA) + 65.0);
	ecx_2 = GameObjectLastHandle;
	if (eax != ecx_2)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
		player_handle_2 = SniperChargeGaugeElement_player_handle(esi);
		if (player_handle_2 != ecx_2)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
		}
		else
			eax_2 = edi;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
	uint32_t bottom = 0, color = 0, ecx = 0, edx = 0, element = 0, entity = 0, entity_handle = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, player = 0, player_handle = 0, player_handle_2 = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	player_handle = SniperChargeGaugeElement_player_handle(esi);
	edx = GameObjectLastHandle;
	g_esp = g_esp - 0x10u;
	stack_24 = 0u;
	stack_20 = 0u;
	if (player_handle != edx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		ecx = GameObjectLastObject;
	}
	else
	{
		ecx = GameObjectLastObject;
		player = ecx;
	}
	if (Player_entity_handle(player) != edx)
	{
		player_handle = SniperChargeGaugeElement_player_handle(esi);
		if (player_handle != edx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = ecx;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		ecx = entity;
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
		bottom = 0xD7u;
		right = 0x32u;
		top = 0xD7u - x87_ftol(x87_float(stack_1C));
		left = 0x26u;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EC380u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA);
		element = SniperChargeGaugeChargeBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu);
		element = SniperChargeGaugeChargeBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack = x87_ftol(x87_float(stack_24));
	f0 = (double)(int32_t)stack;
	stack_24 = float_to_bits((float)f0);
	if (f0 < 65.0 || (double)vcSprite_height(SniperChargeGaugeAmmoBodySprite_VA) < 65.0)
	{
		bottom = 0xD7u;
		right = 0x32u;
		top = 0xD7u - x87_ftol(x87_float(stack_24));
		left = 0x26u;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000EC43Bu, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(SniperChargeGaugeAmmoBodySprite_VA);
		element = SniperChargeGaugeAmmoBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu);
		element = SniperChargeGaugeAmmoBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)(double)(int32_t)stack);
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = SniperChargeGaugeFrameBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA) = (float)x87_round((double)SniperChargeGaugeElement_bar_height(esi) - 65.0);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA)));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = SniperChargeGaugeFrameStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(SniperChargeGaugeFrameStretchSprite_VA)) - 1.0));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = SniperChargeGaugeFrameCapSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = SniperChargeGaugeChargeBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(SniperChargeGaugeChargeStretchSprite_VA) = stack_18;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = SniperChargeGaugeChargeStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = SniperChargeGaugeAmmoBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(SniperChargeGaugeAmmoStretchSprite_VA) = stack_20;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_24)) - x87_float(stack_20)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = SniperChargeGaugeAmmoStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The SniperChargeGaugeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t SniperChargeGaugeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0, sniper_charge_gauge_element = 0;

	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		sniper_charge_gauge_element = object;
		screen_element_start = data;
		SniperChargeGaugeInit(handle, screen_element_start, game_object_entry, sniper_charge_gauge_element);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2EE2u)
	{
		sniper_charge_gauge_element = object;
		SniperChargeGaugeDraw(sniper_charge_gauge_element);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	element_handle = handle;
	ScreenElementFreeCamera(sender, element_handle);
	eax = 1u;
	return eax;
}

/* The SniperChargeGaugeElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SniperChargeGaugeElement_Startup(void)
{
	uint8_t ecx_2 = 0, edx = 0;
	uint32_t bottom = 0, color = 0, eax = 0, ecx = 0, edx_2 = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000EC68Fu, 2, type, name);
	bottom = 0x69u;
	right = 0x2Eu;
	top = 0x28u;
	vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA) = eax;
	left = 0x1Eu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EC6A6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeFrameBodySprite_VA);
	element = SniperChargeGaugeFrameBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu);
	element = SniperChargeGaugeFrameBodySprite_VA;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EC714u, 2, type, name);
	bottom = 0x18u;
	right = 0x28u;
	top = 0x10u;
	left = 0x18u;
	rect = g_esp;
	vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EC72Eu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeFrameStretchSprite_VA);
	element = SniperChargeGaugeFrameStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu);
	element = SniperChargeGaugeFrameStretchSprite_VA;
	vcSprite_height_BITS(SniperChargeGaugeFrameStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EC7A5u, 2, type, name);
	bottom = 7u;
	vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA) = eax;
	right = 0x28u;
	top = 4u;
	left = 0x18u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000EC7BCu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeFrameCapSprite_VA);
	element = SniperChargeGaugeFrameCapSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(2));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(2)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(2)) & 0xFFu);
	element = SniperChargeGaugeFrameCapSprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EC82Cu, 2, type, name);
	bottom = 0xD7u;
	right = 0x32u;
	top = 0x96u;
	left = 0x26u;
	rect = g_esp;
	vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EC849u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA);
	element = SniperChargeGaugeChargeBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(SniperChargeGaugeColours(1));
	ecx = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(1)) & 0xFFu);
	element = SniperChargeGaugeChargeBodySprite_VA;
	UiElementSetColor(element, color);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeChargeBodySprite_VA);
	element = SniperChargeGaugeAmmoBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	color = (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu);
	element = SniperChargeGaugeAmmoBodySprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000EC915u, 2, type, name);
	bottom = 0x93u;
	right = 0x32u;
	top = 0x10u;
	left = 0x26u;
	rect = g_esp;
	vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000EC92Fu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA);
	element = SniperChargeGaugeChargeStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(SniperChargeGaugeChargeStretchSprite_VA) + 0x3u);
	ecx_2 = (uint8_t)HudColourBGR_blue(SniperChargeGaugeColours(1));
	edx_2 = HudColourBGR_red(SniperChargeGaugeColours(1)) & 0xFFu;
	SniperChargeGaugeAlphaScratch(1) = eax;
	color = ((((edx_2 | (eax << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(1)) & 0xFFu)) << 8) | (ecx_2 & 0xFFu);
	element = SniperChargeGaugeChargeStretchSprite_VA;
	vcSprite_height_BITS(SniperChargeGaugeChargeStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(element, color);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(SniperChargeGaugeChargeStretchSprite_VA);
	element = SniperChargeGaugeAmmoStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	color = (((((HudColourBGR_red(SniperChargeGaugeColours(0)) & 0xFFu) | (SniperChargeGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(SniperChargeGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(SniperChargeGaugeColours(0)) & 0xFFu);
	element = SniperChargeGaugeAmmoStretchSprite_VA;
	vcSprite_height_BITS(SniperChargeGaugeAmmoStretchSprite_VA) = 0x42820000u;
	eax = UiElementSetColor(element, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The SniperChargeGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SniperChargeGaugeElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = SniperChargeGaugeChargeBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeChargeStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeFrameBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeFrameStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeFrameCapSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeAmmoBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = SniperChargeGaugeAmmoStretchSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(SniperChargeGaugeElementType_VA) = 0xEC680u;
	GameObjectType_shutdown(SniperChargeGaugeElementType_VA) = 0xECA10u;
	GameObjectType_state_machine(SniperChargeGaugeElementType_VA) = 0xEC5E0u;
	GameObjectFamily_types(family)[6] = SniperChargeGaugeElementType_VA;
}

/* Initializes a HUD element with ScreenElementInitialize, stores the game object handle at edi+0x18 into
   esi+0x28 and a float position at esi+0x2C based on that object's distance (looked up through
   GameObjectFromHandle, scaled by 0.002 when over 500) and clears ebx+0x18. */
void GunAmmoGaugeElementInit(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi)
{
	uint32_t eax_2 = 0, ecx_2 = 0, edi = 0, element_handle = 0, handle = 0, ignored = 0, ignored_3 = 0, player_handle = 0, player_handle_2 = 0, screen_element_start = 0, screen_element_start_2 = 0, with_camera = 0;

	screen_element_start = ecx;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	ecx = ScreenElementStart_own(screen_element_start);
	GunAmmoGaugeElement_player_handle(esi) = ecx;
	eax = ecx;
	GunAmmoGaugeElement_bar_height(esi) = (float)x87_round((double)vcSprite_height(GunAmmoGaugeFrameBodySprite_VA) + 65.0);
	ecx_2 = GameObjectLastHandle;
	if (eax != ecx_2)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
		player_handle_2 = GunAmmoGaugeElement_player_handle(esi);
		if (player_handle_2 != ecx_2)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &eax_2, &ignored, &ignored_3);
		}
		else
			eax_2 = edi;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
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
	uint32_t bottom = 0, color = 0, eax = 0, edx = 0, element = 0, entity_handle = 0, flip_x = 0, flip_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, rect = 0, rect_2 = 0, right = 0, top = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	player_handle = GunAmmoGaugeElement_player_handle(esi);
	edx = GameObjectLastHandle;
	g_esp = g_esp - 0x10u;
	if (player_handle != edx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		edx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != edx)
	{
		player_handle_3 = GunAmmoGaugeElement_player_handle(esi);
		if (player_handle_3 != edx)
		{
			player_handle_2 = player_handle_3;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = player_2;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = player_2;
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
		bottom = 0xD7u;
		right = 0x32u;
		top = 0xD7u - x87_ftol(x87_float(stack_1C));
		left = 0x26u;
		rect = g_esp;
		ignored_3 = x86_call(vcRectSet_entry, 0x000ECC91u, 5, rect, left, top, right, bottom);
		flip_y = 0u;
		flip_x = 0u;
		rect_2 = g_esp;
		object = vcSprite_texture(GunAmmoGaugeFillBodySprite_VA);
		element = GunAmmoGaugeFillBodySprite_VA;
		UiElementSetBoundsFromObject(ignored_3, element, object, rect_2, flip_x, flip_y);
		color = (((((HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu) | (GunAmmoGaugeAlphaScratch(1) << 8)) << 8) | (HudColourBGR_green(GunAmmoGaugeColours(0)) & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu);
		element = GunAmmoGaugeFillBodySprite_VA;
		UiElementSetColor(element, color);
	}
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)(double)(int32_t)stack);
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = GunAmmoGaugeFrameBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA) = (float)x87_round((double)GunAmmoGaugeElement_bar_height(esi) - 65.0);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)x87_round((double)(int32_t)stack - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA)));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = GunAmmoGaugeFrameStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	stack = ScreenElement_rect(esi)[3] - 0x41u;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)stack - (double)vcSprite_height(GunAmmoGaugeFrameStretchSprite_VA)) - 1.0));
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(esi)[0]);
	element = GunAmmoGaugeFrameCapSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	y = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = GunAmmoGaugeFillBodySprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	vcSprite_height_BITS(GunAmmoGaugeFillStretchSprite_VA) = stack_18;
	y = float_to_bits((float)x87_round(x87_round((double)(int32_t)ScreenElement_rect(esi)[3] - x87_float(stack_1C)) - x87_float(stack_18)));
	x = float_to_bits((float)x87_round((double)(int32_t)ScreenElement_rect(esi)[0] + 2.0));
	element = GunAmmoGaugeFillStretchSprite_VA;
	QuadDrawClipped(element, x, y, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
}

/* The GunAmmoGaugeElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t GunAmmoGaugeElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, gun_ammo_gauge_element = 0, handle = 0, id = 0, screen_element_start = 0, sender = 0;

	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		gun_ammo_gauge_element = object;
		screen_element_start = data;
		GunAmmoGaugeElementInit(handle, screen_element_start, game_object_entry, gun_ammo_gauge_element);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0x2EE2u)
	{
		gun_ammo_gauge_element = object;
		HudDrawObjectGauge(gun_ammo_gauge_element);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	element_handle = handle;
	ScreenElementFreeCamera(sender, element_handle);
	eax = 1u;
	return eax;
}

/* The GunAmmoGaugeElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GunAmmoGaugeElement_Startup(void)
{
	uint8_t edx = 0;
	uint32_t bottom = 0, color = 0, eax = 0, ecx = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000ECE8Fu, 2, type, name);
	bottom = 0x69u;
	right = 0x2Eu;
	top = 0x28u;
	vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA) = eax;
	left = 0x1Eu;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000ECEA6u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunAmmoGaugeFrameBodySprite_VA);
	element = GunAmmoGaugeFrameBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu);
	element = GunAmmoGaugeFrameBodySprite_VA;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000ECF14u, 2, type, name);
	bottom = 0x18u;
	right = 0x28u;
	top = 0x10u;
	left = 0x18u;
	rect = g_esp;
	vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000ECF2Eu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunAmmoGaugeFrameStretchSprite_VA);
	element = GunAmmoGaugeFrameStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu);
	element = GunAmmoGaugeFrameStretchSprite_VA;
	vcSprite_height_BITS(GunAmmoGaugeFrameStretchSprite_VA) = 0x42820000u;
	UiElementSetColor(element, color);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000ECFA5u, 2, type, name);
	bottom = 7u;
	vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA) = eax;
	right = 0x28u;
	top = 4u;
	left = 0x18u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000ECFBCu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunAmmoGaugeFrameCapSprite_VA);
	element = GunAmmoGaugeFrameCapSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFrameCapSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(1));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(1)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(0) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(1)) & 0xFFu);
	element = GunAmmoGaugeFrameCapSprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000ED02Cu, 2, type, name);
	bottom = 0xD7u;
	right = 0x32u;
	top = 0x96u;
	left = 0x26u;
	rect = g_esp;
	vcSprite_texture(GunAmmoGaugeFillBodySprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000ED049u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunAmmoGaugeFillBodySprite_VA);
	element = GunAmmoGaugeFillBodySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillBodySprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu);
	element = GunAmmoGaugeFillBodySprite_VA;
	UiElementSetColor(element, color);
	name = HudHealthBarTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000ED0B9u, 2, type, name);
	bottom = 0x93u;
	right = 0x32u;
	top = 0x10u;
	left = 0x26u;
	rect = g_esp;
	vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA) = eax;
	ignored = x86_call(vcRectSet_entry, 0x000ED0D3u, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(GunAmmoGaugeFillStretchSprite_VA);
	element = GunAmmoGaugeFillStretchSprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = MEM8(vcSprite_colour_top_left_VA(GunAmmoGaugeFillStretchSprite_VA) + 0x3u);
	edx = (uint8_t)HudColourBGR_green(GunAmmoGaugeColours(0));
	ecx = HudColourBGR_red(GunAmmoGaugeColours(0)) & 0xFFu;
	GunAmmoGaugeAlphaScratch(1) = eax;
	color = ((((ecx | (eax << 8)) << 8) | (edx & 0xFFu)) << 8) | (HudColourBGR_blue(GunAmmoGaugeColours(0)) & 0xFFu);
	element = GunAmmoGaugeFillStretchSprite_VA;
	vcSprite_height_BITS(GunAmmoGaugeFillStretchSprite_VA) = 0x42820000u;
	eax = UiElementSetColor(element, color);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The GunAmmoGaugeElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GunAmmoGaugeElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = GunAmmoGaugeFillBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = GunAmmoGaugeFillStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = GunAmmoGaugeFrameBodySprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = GunAmmoGaugeFrameStretchSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = GunAmmoGaugeFrameCapSprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(GunAmmoGaugeElementType_VA) = 0xECE80u;
	GameObjectType_shutdown(GunAmmoGaugeElementType_VA) = 0xED150u;
	GameObjectType_state_machine(GunAmmoGaugeElementType_VA) = 0xECDE0u;
	GameObjectFamily_types(family)[5] = GunAmmoGaugeElementType_VA;
}

/* Walks the item count at the selected object's +0xB0 and the slot count at +0x1A4, positions each slot
   with QuadDrawClipped on the 0x224388 and 0x22434C objects, and when the slot is within the selectable
   range and ControllerItems_b and the vcPad pressed_b/analog state say so, probably highlights it as the
   chosen one. */
void MissileCountElementDrawSlots(uint32_t element)
{
	uint16_t esi_2 = 0;
	uint32_t controls = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, element_2 = 0, entity = 0, entity_handle = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_count_element = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, x = 0, y = 0;
	uint32_t stack = 0, saved_eax = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_element = 0;

	saved_element = element;
	ecx = GameObjectLastHandle;
	missile_count_element = element;
	player_handle = MissileCountElement_player_handle(missile_count_element);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		stack_18 = player_2;
	}
	else
	{
		esi = GameObjectLastObject;
		stack_18 = esi;
	}
	player_handle = MissileCountElement_player_handle(missile_count_element);
	ebp = 0u;
	stack_C = 0u;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		player_2 = esi;
	if (Player_entity_handle(player_2) != ecx)
	{
		player_handle = MissileCountElement_player_handle(missile_count_element);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player_2, &ignored, &ignored_2);
		}
		else
			player_2 = esi;
		entity_handle = Player_entity_handle(player_2);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		esi = entity;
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
			y = esi;
			stack = float_to_bits((float)(double)(int32_t)stack_10);
			edi = stack;
			x = edi;
			element_2 = MissileCountSlotSprite_VA;
			QuadDrawClipped(element_2, x, y, &ignored_3, &ignored, &ignored_2);
			if ((int32_t)(saved_eax - stack_C) <= (int32_t)ebp)
			{
				player = stack_18;
				controls = Player_controls(player);
				if ((controls == 3u || controls == 4u) && ControllerItems_b(ControllerItemsDisabled_VA) == 0u)
				{
					eax = Player_pad(player) * 0x210u;
					if (MEM32(eax + vcPad_pressed_b_VA(vcPads_VA)) != 0u || FLOAT_AT(eax + vcPad_b_VA(vcPads_VA)) != 0.0f)
					{
						y = esi;
						x = edi;
						element_2 = MissileCountReadySprite_VA;
						QuadDrawClipped(element_2, x, y, &ignored_3, &ignored, &ignored_2);
					}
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
	uint32_t eax = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, missile_count_element = 0, screen_element_start = 0, screen_element_start_2 = 0, sender = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			missile_count_element = object;
			MissileCountElementDrawSlots(missile_count_element);
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		eax = 1u;
		return eax;
	}
	screen_element_start = data;
	with_camera = 0u;
	screen_element_start_2 = screen_element_start;
	element_handle = handle;
	ScreenElementInitialize(element_handle, screen_element_start_2, with_camera);
	MEM32(saved_object + 0x28u) = ScreenElementStart_own(screen_element_start);
	GameObjectEntry_timer(game_object_entry) = -1;
	eax = 1u;
	return eax;
}

/* The MissileCountElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MissileCountElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = HUDPiecesTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000ED45Fu, 2, type, name);
	bottom = 0xA3u;
	right = 0x1Bu;
	top = 0x9Cu;
	vcSprite_texture(MissileCountReadySprite_VA) = eax;
	left = 9u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000ED47Cu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissileCountReadySprite_VA);
	element = MissileCountReadySprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	name = HUDPiecesTgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x000ED4A2u, 2, type, name);
	bottom = 0xADu;
	right = 0x1Bu;
	top = 0xA5u;
	vcSprite_texture(MissileCountSlotSprite_VA) = eax;
	left = 9u;
	rect = g_esp;
	eax = x86_call(vcRectSet_entry, 0x000ED4BFu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MissileCountSlotSprite_VA);
	element = MissileCountSlotSprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MissileCountElement type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t MissileCountElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = MissileCountSlotSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MissileCountReadySprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(MissileCountElementType_VA) = 0xED450u;
	GameObjectType_shutdown(MissileCountElementType_VA) = 0xED4E0u;
	GameObjectType_state_machine(MissileCountElementType_VA) = 0xED3A0u;
	GameObjectFamily_types(family)[4] = MissileCountElementType_VA;
}

/* Draws the HUD piece chosen by the element's +0x28 direction field (0..3) through UiElementSetColor and
   QuadDrawRotated, offsetting directions 2 and 3 by minus and plus 90 degrees. */
void HudPieceDirectionDraw(uint32_t element_object)
{
	uint32_t color = 0, degrees = 0, direction = 0, eax = 0, element = 0, esi = 0, ignored = 0, ignored_2 = 0, x = 0, y = 0;
	uint32_t stack = 0;

	direction = MenuArrowElement_direction(element_object);
	esi = 0u;
	eax = ((uint32_t)MenuArrowElement_alpha(element_object) << 24) | 0xC4CAD0u;
	stack = 0u;
	if (direction == 0u)
	{
		esi = MenuArrowDirection0Sprite_VA;
		color = eax;
		element = esi;
		UiElementSetColor(element, color);
		degrees = stack;
		y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
		x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
		element = esi;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		return;
	}
	if (direction == 1u)
	{
		esi = MenuArrowDirection1Sprite_VA;
		color = eax;
		element = esi;
		UiElementSetColor(element, color);
		degrees = stack;
		y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
		x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
		element = esi;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		return;
	}
	if (direction != 2u)
	{
		if (direction != 3u)
		{
			color = eax;
			element = esi;
			UiElementSetColor(element, color);
			degrees = stack;
			y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
			x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
			element = esi;
			QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
			return;
		}
		esi = MenuArrowDirection3Sprite_VA;
		stack = 0xC2B40000u;
		color = eax;
		element = esi;
		UiElementSetColor(element, color);
		degrees = stack;
		y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
		x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
		element = esi;
		QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
		return;
	}
	esi = MenuArrowDirection2Sprite_VA;
	stack = 0x42B40000u;
	color = eax;
	element = esi;
	UiElementSetColor(element, color);
	degrees = stack;
	y = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[1]);
	x = float_to_bits((float)(double)(int32_t)ScreenElement_rect(element_object)[0]);
	element = esi;
	QuadDrawRotated(element, x, y, degrees, &ignored, &ignored_2);
}

/* The MenuArrowElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MenuArrowElement_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint16_t edi = 0;
	uint32_t eax = 0, ebx = 0, edi_2 = 0, edx = 0, element_handle = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, menu_arrow_element = 0, menu_arrow_element_2 = 0, start = 0, state_2 = 0, with_camera = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	ebx = 1u;
	if (state_2 != 0x7FFFu)
	{
		edi = 0u;
		if (state_2 != 0u)
		{
			if (state_2 != ebx)
			{
				eax = 0u;
				return eax;
			}
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				GameObjectEntry_timer(game_object_entry) = -1;
				eax = ebx;
				return eax;
			}
		}
		else
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu)
			{
				MenuArrowElement_alpha(object) = 0xFF;
				GameObjectEntry_timer(game_object_entry) = 0x19;
				eax = ebx;
				return eax;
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
				eax = ebx;
				return eax;
			}
		}
		if (id != 0x2EE3u)
		{
			if (id != 0x2EE4u)
			{
				eax = 0u;
				return eax;
			}
			element_handle = handle;
			ScreenElementDeselect(element_handle);
			eax = ebx;
			return eax;
		}
		edx = GameObjectEntry_flags(game_object_entry) | ebx;
		element_handle = handle;
		GameObjectEntry_next_state(game_object_entry) = edi;
		GameObjectEntry_flags(game_object_entry) = edx;
		ScreenElementSelect(element_handle);
		eax = ebx;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = ebx;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu || id == 0x2EE0u || id == 0x2EE1u)
		{
			eax = ebx;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			menu_arrow_element_2 = object;
			HudPieceDirectionDraw(menu_arrow_element_2);
			eax = ebx;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(state_2, element_handle);
		eax = ebx;
		return eax;
	}
	with_camera = 0u;
	start = data;
	element_handle = handle;
	ScreenElementInitialize(element_handle, start, with_camera);
	menu_arrow_element = saved_object;
	MEM32(menu_arrow_element + 0x2Cu) = 0u;
	MenuArrowElement_direction(menu_arrow_element) = 0;
	eax = GameObjectEntry_flags(game_object_entry) | ebx;
	GameObjectEntry_next_state(game_object_entry) = 0;
	GameObjectEntry_flags(game_object_entry) = eax;
	eax = ebx;
	return eax;
}

/* The MenuArrowElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MenuArrowElement_Startup(void)
{
	uint32_t bottom = 0, eax = 0, element = 0, flip_x = 0, flip_y = 0, ignored = 0, left = 0, name = 0, object = 0, rect = 0, rect_2 = 0, right = 0, top = 0, type = 0;

	name = GUIMainMenuTgaText_VA;
	type = 1u;
	g_esp = g_esp - 0x10u;
	eax = x86_call(vcObjectGet_entry, 0x000ED76Fu, 2, type, name);
	bottom = 0x60u;
	right = 0xBFu;
	top = 0x54u;
	vcSprite_texture(MenuArrowDirection0Sprite_VA) = eax;
	left = 0xB5u;
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x000ED78Cu, 5, rect, left, top, right, bottom);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	element = MenuArrowDirection0Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	flip_y = 0u;
	flip_x = 1u;
	rect_2 = g_esp;
	object = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	element = MenuArrowDirection1Sprite_VA;
	UiElementSetBoundsFromObject(ignored, element, object, rect_2, flip_x, flip_y);
	eax = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = eax;
	element = MenuArrowDirection2Sprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	flip_y = 0u;
	flip_x = 0u;
	rect_2 = g_esp;
	object = vcSprite_texture(MenuArrowDirection0Sprite_VA);
	element = MenuArrowDirection3Sprite_VA;
	eax = UiElementSetBoundsFromObject(eax, element, object, rect_2, flip_x, flip_y);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The MenuArrowElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MenuArrowElement_Shutdown(void)
{
	uint32_t eax = 0, field = 0, ignored = 0, ignored_2 = 0;

	field = MenuArrowDirection0Sprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MenuArrowDirection1Sprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MenuArrowDirection2Sprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_2);
	field = MenuArrowDirection3Sprite_VA;
	vcObjectReleaseField(field, &eax, &ignored_2);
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
	GameObjectType_startup(MenuArrowElementType_VA) = 0xED760u;
	GameObjectType_shutdown(MenuArrowElementType_VA) = 0xED800u;
	GameObjectType_state_machine(MenuArrowElementType_VA) = 0xED5D0u;
	GameObjectFamily_types(family)[3] = MenuArrowElementType_VA;
}

/* The RadarElement type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t RadarElement_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = RadarElementSceneObjects_VA;
	do
	{
		eax = MEM32(esi);
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x000ED8AEu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		esi += 4u;
	} while ((int32_t)esi < 0x22456C);
	return eax;
}

/* Builds the element's matrices with Vector3Set, CameraBuildLookAt and ScreenElementInitialize, attaches
   its ten sub-objects built by vcRefObjectCreateFromObject/MeshWriteVertexColors, and stores the range
   read from the object cache into RadarRange_VA. */
void RadarElementInit(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t own_handle, uint32_t arg2, uint32_t arg3)
{
	uint32_t camera_object = 0, eax_2 = 0, ebp_2 = 0, ecx = 0, edi_2 = 0, edx = 0, element_handle = 0, esi_2 = 0, eye = 0, handle = 0, light_count = 0, light_list = 0, out = 0, screen_element_start = 0, start = 0, target = 0, up = 0, with_camera = 0, x = 0, y = 0, z = 0;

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
	out = MEM32(g_esp);
	x = MEM32(g_esp + 4u);
	y = MEM32(g_esp + 8u);
	z = MEM32(g_esp + 0xCu);
	Vector3Set(out, x, y, z);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xBF800000u;
	ecx = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	out = MEM32(g_esp);
	x = MEM32(g_esp + 4u);
	y = MEM32(g_esp + 8u);
	z = MEM32(g_esp + 0xCu);
	Vector3Set(out, x, y, z);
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
	element_handle = MEM32(g_esp);
	start = MEM32(g_esp + 4u);
	with_camera = MEM32(g_esp + 8u);
	ScreenElementInitialize(element_handle, start, with_camera);
	ecx = g_esp + 0x5Cu;
	RadarElement_player_handle(ebx) = ScreenElementStart_own(screen_element_start);
	MEM32(ebx + 0x54u) = 0u;
	g_esp = g_esp + 0x2Cu;
	MEM32(g_esp + 0x74u) = ecx;
	esi_2 = RadarElementSceneObjects_VA;
	edi_2 = ebx + 0x2Cu;
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2);
		handle = MEM32(g_esp);
		eax_2 = vcRefObjectCreateFromObject(handle);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		ecx = g_esp + 0x7Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		MEM32(edi_2) = eax_2;
		handle = MEM32(g_esp);
		light_list = MEM32(g_esp + 4u);
		light_count = MEM32(g_esp + 8u);
		MeshWriteVertexColors(handle, light_list, light_count, &ebx, &ebp_2);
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
	camera_object = MEM32(g_esp);
	eye = MEM32(g_esp + 4u);
	target = MEM32(g_esp + 8u);
	up = MEM32(g_esp + 0xCu);
	ebp_2 = CameraBuildLookAt(ebp_2, camera_object, eye, target, up);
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
	uint32_t camera = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, orientation = 0, position_2 = 0;
	uint32_t stack = 0, saved_alpha = 0, saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	saved_alpha = alpha;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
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
	position_2 = saved_position;
	MEM32(esi + 0x30u) = saved_alpha;
	orientation = saved_matrix;
	camera = MEM32(eax_2);
	handle = ebx;
	ModelDrawIndexed(handle, camera, orientation, position_2);
	MEM32(esi + 0x30u) = stack;
}

/* Draws one object's marker on the radar for RadarElementDrawBlips: its place relative to the player's
   object turned by the player's heading (MatrixGetForwardHeading, Matrix3x3MultiplyVectorTransposed),
   pulled in to the edge when it is past RadarRange, its height above or below clamped to plus or minus
   10, drawn with ModelDrawWithStateOverride and a stalk line (LineVerticesDrawTransformed). */
void GameObjectDrawRadarMarker(uint32_t eax, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	uint16_t eax_3 = 0;
	uint32_t alpha = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, eye = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_color = 0, line_end = 0, line_start = 0, matrix = 0, matrix_2 = 0, out = 0, pitch = 0, position = 0, roll = 0, rotation = 0, target = 0, translation = 0, vector = 0, vector_2 = 0;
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
		handle = ebp;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
		eax_2 = edi;
	if (MEM32(eax_2 + 0x44u) != ecx)
	{
		eax_2 = MEM32(esi + 0x28u);
		if (eax_2 != ecx)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = edi;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		vector = ecx;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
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
	matrix = edi + 0x30u;
	f0_2 = MatrixGetForwardHeading(matrix);
	stack_200000 = float_to_bits((float)f0_2);
	roll = 0u;
	pitch = 0u;
	heading = stack_200000;
	out = g_esp + 0x24u;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &ignored_3, &ignored, &ignored_2);
	}
	vector_2 = g_esp;
	matrix_2 = g_esp + 0x24u;
	out = g_esp + 0x18u;
	Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_2, &ignored_3, &ignored);
	MEMF(g_esp + 4u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x1Cu) / 7.5e+02) * 15.0);
	f0 = x87_round(1.0 / (double)RadarRange);
	MEMF(g_esp) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x18u) * f0) * 16.0);
	MEMF(g_esp + 8u) = (float)x87_round(x87_round(f0 * FLOAT_AT(g_esp + 0x20u)) * 16.0);
	target = MEM32(esi);
	eye = g_esp;
	out = g_esp + 0x24u;
	ebp = MatrixBuildOrthonormalBasis(ebp, out, eye, target);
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
	{
		translation = 0u;
		rotation = 0u;
		line_color = saved_arg3;
		line_end = g_esp + 0xCu;
		line_start = g_esp;
		LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	}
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
		eax_2 = ebp;
		MEMF(g_esp + 0x44u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) * 1.5);
		ebx = MEM32(esi + 0x50u);
		alpha = float_to_bits((float)x87_round(1.0 - x87_float(saved_arg5)));
		position = g_esp + 0xCu;
		matrix = g_esp + 0x24u;
		ModelDrawWithStateOverride(eax_2, ebx, matrix, position, alpha);
		MEMF(g_esp + 0x24u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) * 0.6666667f);
		MEMF(g_esp + 0x34u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) * 0.6666667f);
		MEMF(g_esp + 0x44u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) * 0.6666667f);
	}
	ebx = MEM32(esi + saved_arg1 * 4u + 0x2Cu);
	stack_200000 = float_to_bits((float)x87_round(1.0 - x87_float(saved_arg5)));
	edi = stack_200000;
	alpha = edi;
	position = g_esp;
	matrix = g_esp + 0x24u;
	eax_2 = ebp;
	ModelDrawWithStateOverride(eax_2, ebx, matrix, position, alpha);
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
		target = MEM32(esi);
		eye = g_esp + 0xCu;
		out = g_esp + 0x24u;
		ebp = MatrixBuildOrthonormalBasis(ebp, out, eye, target);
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
		target = MEM32(esi);
		eye = g_esp + 0xCu;
		out = g_esp + 0x24u;
		ebp = MatrixBuildOrthonormalBasis(ebp, out, eye, target);
		saved_edi = edi;
		stack_74 = g_esp + 0xCu;
		stack_78 = g_esp + 0x24u;
	}
	ebx = MEM32(esi + 0x48u);
	eax_2 = ebp;
	matrix = stack_78;
	position = stack_74;
	alpha = saved_edi;
	ModelDrawWithStateOverride(eax_2, ebx, matrix, position, alpha);
	g_esp = g_esp + 0x48u;
}

/* For the GameObject given by arg0, walks the four handles at offset 0x1DC of its owner (the object
   reached through +0x28/+0x44), resolves each with GameObjectFromHandle, computes the contact offset
   from the owner's position and the owner's heading via MatrixGetForwardHeading, Matrix3x3Identity,
   MatrixSetHeadingPitch and OrthonormalBasisBuildFromDirection, and draws each contact with
   ModelDrawWithStateOverride. */
void RadarElementDrawContacts(uint32_t element_handle, uint32_t proximity)
{
	uint32_t alpha = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, entity = 0, entity_handle = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, position = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, radar_element_handle_2 = 0, vector = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, saved_proximity = 0, saved_element_handle = 0;
	uint32_t t6 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x3Cu;
	saved_element_handle = element_handle;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	radar_element_handle = element_handle;
	if (radar_element_handle != ecx)
	{
		radar_element_handle_2 = radar_element_handle;
		GameObjectFromHandle(radar_element_handle_2, &radar_element, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		esi = GameObjectLastObject;
		radar_element_2 = esi;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		ebx = player;
	}
	else
		ebx = esi;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		eax = esi;
	if (MEM32(eax + 0x44u) != ecx)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &eax, &ignored, &ignored_2);
		}
		else
			eax = esi;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	if (esi != 0u)
	{
		entity = esi;
		entity_handle = MEM32(ebx + 0x44u);
		eax = EntityOldestIncomingMissileSlot(entity_handle, entity);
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
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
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
				matrix = esi + 0x30u;
				f0 = MatrixGetForwardHeading(matrix);
				stack_4C = float_to_bits((float)f0);
				player_handle = RadarElement_player_handle(radar_element_2);
				if (player_handle != GameObjectLastHandle)
				{
					player_handle_2 = player_handle;
					GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
				}
				else
					player = GameObjectLastObject;
				matrix = g_esp + 0x18u;
				stack_4C = float_to_bits((float)x87_round(x87_float(stack_4C) + FLOAT_AT(player + 0x388u)));
				Matrix3x3Identity(matrix, &ignored_3, &ignored_2);
				pitch = 0u;
				heading = stack_4C;
				out = g_esp + 0x18u;
				MatrixSetHeadingPitch(out, heading, pitch, &ignored_3, &ignored);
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
				vector = ecx;
				MEM32(g_esp + 4u) = 0u;
				VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
				direction = g_esp;
				matrix = g_esp + 0x18u;
				OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp);
				ebx = RadarElement_objects(radar_element_2)[2];
				radar_element_handle = saved_element_handle;
				alpha = float_to_bits((float)x87_round(1.0 - x87_float(saved_proximity)));
				position = g_esp + 0xCu;
				matrix = g_esp + 0x18u;
				MEM32(g_esp + 0xCu) = 0u;
				MEM32(g_esp + 0x10u) = 0u;
				MEM32(g_esp + 0x14u) = 0u;
				ModelDrawWithStateOverride(radar_element_handle, ebx, matrix, position, alpha);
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
	uint32_t alpha = 0, direction = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, out = 0, pitch = 0, position = 0, position_2 = 0, roll = 0, target_handle = 0, vector = 0, vector_2 = 0;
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
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(eax + 0x44u);
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		position = MEM32(g_esp);
		target_handle = MEM32(g_esp + 4u);
		eax = ObjectiveGetTargetPosition(position, target_handle);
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
			matrix = MEM32(g_esp);
			f0 = MatrixGetForwardHeading(matrix);
			MEMF(g_esp + 0x1Cu) = (float)f0;
			eax = MEM32(edi_2 + 0x28u);
			ecx = GameObjectLastHandle;
			g_esp = g_esp + 4u;
			if (eax != ecx)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ecx, &ignored_2);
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
			out = MEM32(g_esp);
			heading = MEM32(g_esp + 4u);
			pitch = MEM32(g_esp + 8u);
			roll = MEM32(g_esp + 0xCu);
			MatrixSetEulerAngles(out, heading, pitch, roll);
			ecx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			eax = g_esp + 0x34u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			out = MEM32(g_esp);
			matrix_2 = MEM32(g_esp + 4u);
			vector_2 = MEM32(g_esp + 8u);
			Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_2, &ignored_3, &ignored);
			ecx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x40u) = 0u;
			vector = MEM32(g_esp);
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp_2, &ignored64);
			edx = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			eax = g_esp + 0x64u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			matrix = MEM32(g_esp);
			direction = MEM32(g_esp + 4u);
			OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp_2);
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
			eax = ebp_2;
			matrix = MEM32(g_esp);
			position_2 = MEM32(g_esp + 4u);
			alpha = MEM32(g_esp + 8u);
			ModelDrawWithStateOverride(eax, ebx, matrix, position_2, alpha);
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
	uint32_t alpha = 0, arg5 = 0, data = 0, data_size = 0, direction = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, message_id = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, position = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, radar_element_handle_2 = 0, radar_element_handle_3 = 0, radar_element_handle_4 = 0, receiver = 0, roll = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_9C = 0, saved_proximity = 0, saved_element_handle = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x80u;
	saved_element_handle = element_handle;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	radar_element_handle = element_handle;
	if (radar_element_handle != ecx)
	{
		radar_element_handle_2 = radar_element_handle;
		GameObjectFromHandle(radar_element_handle_2, &radar_element, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		radar_element_2 = radar_element;
	}
	else
	{
		esi = GameObjectLastObject;
		radar_element_2 = esi;
	}
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
		edi = player;
	}
	else
		edi = esi;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
		eax = esi;
	if (MEM32(eax + 0x44u) != ecx)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &eax, &ignored, &ignored_2);
		}
		else
			eax = esi;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	if (esi != 0u)
	{
		entity = esi;
		entity_handle = MEM32(edi + 0x44u);
		ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
		ebx = eax;
		if (ebx == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		if (ebx != GameObjectLastHandle)
		{
			handle = ebx;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x80u;
			return;
		}
		stack_9C = g_esp + 0x50u;
		x86_rep_stos32(g_esp + 0x50u, 0u, 0xCu);
		radar_element_handle_3 = saved_element_handle;
		receiver = ebx;
		radar_element_handle_4 = radar_element_handle_3;
		message_id = 0xF003u;
		data = stack_9C;
		data_size = 0x30u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, radar_element_handle_4, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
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
		matrix = esi + 0x30u;
		f0_2 = MatrixGetForwardHeading(matrix);
		stack = float_to_bits((float)f0_2);
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != GameObjectLastHandle)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = GameObjectLastObject;
		roll = 0u;
		pitch = 0u;
		heading = float_to_bits((float)x87_round(x87_float(stack) + FLOAT_AT(player + 0x388u)));
		out = g_esp + 0x2Cu;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		vector_2 = g_esp + 0xCu;
		matrix_2 = g_esp + 0x2Cu;
		out = g_esp;
		Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_2, &ignored_3, &ecx);
		vector = g_esp;
		MEM32(g_esp + 4u) = 0u;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &radar_element_2, &ignored64);
		direction = g_esp;
		matrix = g_esp + 0x2Cu;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &radar_element_2);
		alpha = float_to_bits((float)x87_round(1.0 - x87_float(saved_proximity)));
		position = g_esp + 0xCu;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		ebx = MEM32(radar_element_2 + 0x2Cu);
		matrix = g_esp + 0x2Cu;
		radar_element_handle = radar_element_handle_3;
		ModelDrawWithStateOverride(radar_element_handle, ebx, matrix, position, alpha);
	}
	g_esp = g_esp + 0x80u;
}

/* For the radar: of the Entities of the type entity_type, the largest closeness to the player's target
   object: 1 inside the radius near_radius, 0 beyond far_radius, a straight ramp between; starts from
   start. RadarElementDraw uses it. */
double RadarElementMaxProximityOfType(uint32_t target_handle, uint32_t entity_type, uint32_t start, uint32_t near_radius, uint32_t far_radius)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0, saved_far_radius = 0, saved_near_radius = 0, stack_1FFFFC = 0, saved_entity_type = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_entity_type = entity_type;
	stack_1FFFFC = start;
	saved_near_radius = near_radius;
	saved_far_radius = far_radius;
	if (target_handle != GameObjectLastHandle)
	{
		handle = target_handle;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &ignored_3, &ignored, &ignored_2);
	}
	eax = MEM32(esi + 0x28u);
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
		esi = MEM32(esi + 0x28u);
		if (esi != ecx)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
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
	uint32_t camera = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, orientation = 0, position = 0;
	uint32_t stack_34 = 0, saved_proximity = 0;

	g_esp = g_esp - 0x30u;
	saved_proximity = proximity;
	ecx = GameObjectLastHandle;
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != ecx)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &ignored_3, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
	}
	eax_2 = MEM32(esi + 0x28u);
	if (eax_2 != ecx)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
	}
	else
		eax_2 = GameObjectLastObject;
	if (MEM32(eax_2 + 0x44u) != ecx)
	{
		eax_2 = MEM32(esi + 0x28u);
		if (eax_2 != ecx)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		handle = MEM32(eax_2 + 0x44u);
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		position = g_esp;
		MEMF(edi + 0x30u) = (float)x87_round(1.0 - x87_float(saved_proximity));
		stack_34 = edx;
		orientation = g_esp + 0xCu;
		camera = MEM32(esi);
		handle = MEM32(esi + 0x38u);
		ModelDrawIndexed(handle, camera, orientation, position);
		MEM32(edi + 0x30u) = stack_34;
	}
	eax_2 = MEM32(esi + 0x4Cu);
	vcObjectCacheResolve(&eax_2, &ignored_2);
	eax_2 = MEM32(eax_2 + 0xCu);
	vcObjectCacheResolve(&eax_2, &ignored_2);
	edi = eax_2;
	position = g_esp;
	stack_34 = MEM32(edi + 0x30u);
	MEM32(edi + 0x30u) = saved_proximity;
	orientation = g_esp + 0xCu;
	camera = MEM32(esi);
	handle = MEM32(esi + 0x4Cu);
	ModelDrawIndexed(handle, camera, orientation, position);
	MEM32(edi + 0x30u) = stack_34;
	g_esp = g_esp + 0x30u;
}

/* Clears the depth buffer with vcScreenClearDepth and renders the radar element through
   RadarElementDrawBlips, RadarElementBuildTargetTransform, RadarElementDrawTarget and
   RadarElementDrawContacts, choosing ModelDrawWithStateOverride or RadarElementDrawModels from a float. */
void RadarElementDraw(uint32_t eax, uint32_t ebp, uint32_t esi)
{
	uint32_t above = 0, alpha = 0, camera = 0, depth = 0, eax_2 = 0, ebx = 0, edi = 0, element_handle = 0, entity_type = 0, far_radius = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, near_radius = 0, player_handle = 0, position = 0, proximity = 0, proximity_2 = 0, proximity_3 = 0, radar_element = 0, rect = 0, start = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0;

	radar_element = eax;
	g_esp = g_esp - 0x30u;
	if ((uint32_t)HUDVisible != 0u)
	{
		player_handle = RadarElement_player_handle(radar_element);
		ObjectHandleIsAlive(player_handle, &eax_2, &ignored, &ignored_2);
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		far_radius = RadarScoutFarRadius_BITS;
		near_radius = RadarScoutNearRadius_BITS;
		start = 0u;
		entity_type = 5u;
		target_handle = esi;
		f0 = RadarElementMaxProximityOfType(target_handle, entity_type, start, near_radius, far_radius);
		stack = float_to_bits((float)f0);
		far_radius = RadarSpaceScoutFarRadius_BITS;
		near_radius = RadarSpaceScoutNearRadius_BITS;
		start = stack;
		entity_type = 0x17u;
		target_handle = esi;
		f0 = RadarElementMaxProximityOfType(target_handle, entity_type, start, near_radius, far_radius);
		stack = float_to_bits((float)f0);
		camera = ScreenElement_camera(radar_element);
		ScreenUpdate(camera, &ignored_3, &ignored);
		depth = 0x3F800000u;
		rect = ScreenElement_camera(radar_element) + 0x2C0u;
		ignored_3 = x86_call(vcScreenClearDepth_entry, 0x000EED6Fu, 2, rect, depth);
		edi = stack;
		proximity_2 = edi;
		above = 0u;
		element_handle = esi;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		RadarElementDrawBlips(element_handle, above, proximity_2);
		proximity_3 = edi;
		element_handle = esi;
		RadarElementBuildTargetTransform(ebp, element_handle, proximity_3, &radar_element, &esi, &edi);
		proximity_3 = edi;
		element_handle = esi;
		RadarElementDrawTarget(element_handle, proximity_3);
		if (x87_float(stack) > 0.0f)
		{
			proximity = edi;
			eax_2 = esi;
			RadarElementDrawModels(eax_2, proximity);
			proximity_2 = edi;
			above = 1u;
			element_handle = esi;
			RadarElementDrawBlips(element_handle, above, proximity_2);
			proximity_3 = edi;
			element_handle = esi;
			RadarElementDrawContacts(element_handle, proximity_3);
			g_esp = g_esp + 0x30u;
			return;
		}
		ebx = MEM32(radar_element + 0x38u);
		alpha = float_to_bits((float)x87_round(1.0 - x87_float(stack)));
		position = g_esp;
		matrix = g_esp + 0xCu;
		eax_2 = esi;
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
		ModelDrawWithStateOverride(eax_2, ebx, matrix, position, alpha);
		proximity_2 = edi;
		above = 1u;
		element_handle = esi;
		RadarElementDrawBlips(element_handle, above, proximity_2);
		proximity_3 = edi;
		element_handle = esi;
		RadarElementDrawContacts(element_handle, proximity_3);
		g_esp = g_esp + 0x30u;
		return;
	}
	g_esp = g_esp + 0x30u;
}

/* The RadarElement type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t RadarElement_StateMachine(uint32_t ebp, uint32_t edi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, edi_2 = 0, element_handle = 0, esi = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, own_handle = 0, radar_element = 0, radar_element_2 = 0, screen_element_start = 0, sender = 0, sender_2 = 0, time_2 = 0;
	uint32_t saved_object = 0;
	uint32_t t1 = 0;

	saved_object = object;
	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu || id == 0x2EE0u)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE1u)
		{
			radar_element = object;
			RadarElementDraw(radar_element, ebp, handle);
			eax = 1u;
			return eax;
		}
		if (id == 0x2EE2u)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		element_handle = handle;
		ScreenElementFreeCamera(sender, element_handle);
		esi = saved_object + 0x2Cu;
		edi_2 = 0xAu;
		do
		{
			handle_2 = MEM32(esi);
			x86_call(vcObjectRelease_entry, 0x000EEF28u, 1, handle_2);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = 0u;
			esi += 4u;
			t1 = edi_2;
			edi_2 = t1 - 1u;
		} while (t1 != 1u);
		eax = 1u;
		return eax;
	}
	radar_element_2 = object;
	sender_2 = sender;
	time_2 = time;
	screen_element_start = data;
	own_handle = handle;
	game_object_entry_2 = game_object_entry;
	RadarElementInit(screen_element_start, radar_element_2, ebp, handle, edi, game_object_entry_2, own_handle, time_2, sender_2);
	eax = 1u;
	return eax;
}

/* The RadarElement type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RadarElement_Startup(void)
{
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, name_2 = 0, set = 0, type = 0;

	name = GuiRadarText_VA;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x000EEF5Du, 2, type, name);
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
					handle = MEM32(MEM32(edi + 0x108u) + esi * 8u);
					eax = x86_call(vcObjectClone_entry, 0x000EEF97u, 1, handle);
					clear = 0u;
					set = 4u;
					handle = eax;
					RadarElementSceneObjects(esi) = eax;
					x86_call(vcSceneObjectChangeFlags_entry, 0x000EEFA8u, 3, handle, set, clear);
					ignored_2 = g_eax;
					ignored_3 = g_ecx;
					ignored = g_edx;
				}
				esi++;
			} while ((int32_t)esi < (int32_t)ebx);
		}
		handle = ebp;
		x86_call(vcObjectRelease_entry, 0x000EEFB6u, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
	}
	name_2 = GuiBlipRedText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementGuiBlipRedSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EEFD5u, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = GuiBlipBlueText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementGuiBlipBlueSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EEFEEu, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = GuiBlipGreenText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementGuiBlipGreenSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF007u, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = GuiBlipShadowText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementGuiBlipShadowSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF020u, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = FxStaticText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementFxStaticSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF03Cu, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	name_2 = GuiBlipYellowText_VA;
	eax = vcObjectGetFirstReference(name_2);
	clear = 0u;
	set = 0x14u;
	handle = eax;
	RadarElementGuiBlipYellowSceneObject = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x000EF055u, 3, handle, set, clear);
	eax = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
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
	GameObjectType_startup(RadarElementType_VA) = 0xEEF50u;
	GameObjectType_shutdown(RadarElementType_VA) = 0xED8A0u;
	GameObjectType_state_machine(RadarElementType_VA) = 0xEEE70u;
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
