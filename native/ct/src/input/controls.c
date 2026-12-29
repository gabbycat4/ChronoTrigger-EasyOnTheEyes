/* controls.c: the player's keys and controllers, and what each does (controls.h). */
#include <stdio.h>
#include <string.h>

#include "input/controls.h"
#include "input/touch.h"
#include "input/typing.h"
#include "system/settings.h"

enum { CONTROLLERS = 8, KEY_WORDS = 8, KEYS = 256, CONTROLS = 16 };
enum {
    KEY_BACKSPACE = 0x08, KEY_TAB = 0x09, KEY_RETURN = 0x0D, KEY_ALT = 0x12, KEY_ESCAPE = 0x1B, KEY_SPACE = 0x20,
    KEY_LEFT = 0x25, KEY_UP = 0x26, KEY_RIGHT = 0x27, KEY_DOWN = 0x28, KEY_F5 = 0x74, KEY_F6 = 0x75,
    KEY_F11 = 0x7A, KEY_F12 = 0x7B
};
/* The left stick's directions, beside the buttons' own bits. */
enum { STICK_UP = 1 << 16, STICK_DOWN = 1 << 17, STICK_LEFT = 1 << 18, STICK_RIGHT = 1 << 19 };

/* The stick counts as a direction from half way over, and until it is well back. */
#define STICK_ON 0.5f
#define STICK_OFF 0.35f

typedef struct Controller {
    bool on, is_new;                    /* is_new: since this update */
    u32 seq;
    u32 stick;                          /* STICK_ bits */
    u32 down, before;                   /* buttons and STICK_ bits that count, now and at the last update */
    u32 rest;                           /* those that do not until they are let go */
} Controller;

static const Bindings usual = {
    .keys = { KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, 'X', 'Z', 'S', 'A', 'Q', 'W', KEY_TAB, KEY_RETURN },
    .controls = { NSHVC_CTL_UP, NSHVC_CTL_DOWN, NSHVC_CTL_LEFT, NSHVC_CTL_RIGHT, NSHVC_CTL_SOUTH, NSHVC_CTL_EAST,
                  NSHVC_CTL_NORTH, NSHVC_CTL_WEST, NSHVC_CTL_LB, NSHVC_CTL_RB, NSHVC_CTL_BACK, NSHVC_CTL_MENU }
};
Bindings bindings;

/* What has a fixed meaning on the pause screen. */
static const struct { u8 key; u32 controls; u8 does; } screen_controls[] = {
    { KEY_UP, NSHVC_CTL_UP | STICK_UP, PAUSE_UP },
    { KEY_DOWN, NSHVC_CTL_DOWN | STICK_DOWN, PAUSE_DOWN },
    { KEY_LEFT, NSHVC_CTL_LEFT | STICK_LEFT, PAUSE_LEFT },
    { KEY_RIGHT, NSHVC_CTL_RIGHT | STICK_RIGHT, PAUSE_RIGHT },
    { KEY_RETURN, NSHVC_CTL_SOUTH, PAUSE_CHOOSE },
    { KEY_ESCAPE, NSHVC_CTL_EAST | NSHVC_CTL_MENU, PAUSE_BACK }
};

static u32 keys_down[KEY_WORDS], keys_before[KEY_WORDS];    /* that count, now and at the last update */
static u32 keys_rest[KEY_WORDS];                            /* that do not until they are let go */
static Controller controllers[CONTROLLERS];
static int last_used = NO_CONTROLLER;
static u16 held, held_before;
static bool pause_touched, pause_touched_before;        /* on the touch screen */

/* ---- the devices ---- */

static bool key_down(u8 key)
{
    return keys_down[key >> 5] >> (key & 31) & 1;
}

static bool key_pressed(u8 key)
{
    return key_down(key) && !(keys_before[key >> 5] >> (key & 31) & 1);
}

/* What keys do while a name is given; all others are letters, or in Japanese what they are in the game. */
static const struct { u8 key; Action action; } typing_keys[] = {
    { KEY_UP, ACTION_UP }, { KEY_DOWN, ACTION_DOWN }, { KEY_LEFT, ACTION_LEFT }, { KEY_RIGHT, ACTION_RIGHT },
    { KEY_SPACE, ACTION_CONFIRM }, { KEY_TAB, ACTION_NEXT }
};

/* These do it whatever they are in the game, and so do the two that typing.c reads. */
static bool is_typing_key(u8 key)
{
    for (unsigned i = 0; i < COUNT(typing_keys); i++) {
        if (typing_keys[i].key == key) {
            return true;
        }
    }
    return key == KEY_RETURN || key == KEY_BACKSPACE;
}

/* The letters do not count as keys until they are let go. */
static void keep_letters(void)
{
    u32 still[KEY_WORDS] = { [KEY_ESCAPE >> 5] = 1u << (KEY_ESCAPE & 31) };

    for (unsigned i = 0; i < COUNT(typing_keys); i++) {
        still[typing_keys[i].key >> 5] |= 1u << (typing_keys[i].key & 31);
    }
    for (unsigned word = 0; word < KEY_WORDS; word++) {
        keys_rest[word] |= keys_down[word] & ~still[word];
        keys_down[word] &= still[word];
    }
}

/* A key that was tapped between two updates counts as held for one. Alt with Return is the system's own switch between
   full screen and a window. */
static void follow_keys(const nshvc_input *input)
{
    for (unsigned word = 0; word < KEY_WORDS; word++) {
        u32 now = input->keys[word] | input->keys_pressed[word];

        keys_rest[word] &= now;
        keys_before[word] = keys_down[word];
        keys_down[word] = now & ~keys_rest[word];
    }
    if (key_down(KEY_ALT)) {
        keys_down[KEY_RETURN >> 5] &= ~(1u << (KEY_RETURN & 31));
    }
    if (typing_letters()) {
        keep_letters();
    }
}

static u32 stick_way(float value, u32 before, u32 low, u32 high)
{
    if (value <= -(before & low ? STICK_OFF : STICK_ON)) {
        return low;
    }
    return value >= (before & high ? STICK_OFF : STICK_ON) ? high : 0;
}

/* A trigger is a button from half way on, and stays one until it is well back: a finger that rests half way does not press
   it over and over. */
static u32 trigger_stays(float pulled, const Controller *controller, u32 button)
{
    const float well_back = 0.25f;

    return pulled > well_back ? (controller->down | controller->rest) & button : 0;
}

static void follow_controller(const nshvc_input *input, unsigned c)
{
    Controller *controller = &controllers[c];
    u32 now;

    if (!input->controller[c].on) {
        *controller = (Controller){ 0 };
        return;
    }
    controller->is_new = !controller->on || controller->seq != input->controller[c].seq;
    if (controller->is_new) {
        *controller = (Controller){ .on = true, .is_new = true, .seq = input->controller[c].seq };
    }
    controller->stick = stick_way(input->controller[c].lx, controller->stick, STICK_LEFT, STICK_RIGHT)
        | stick_way(input->controller[c].ly, controller->stick, STICK_UP, STICK_DOWN);
    now = input->controller[c].buttons | controller->stick;
    now |= trigger_stays(input->controller[c].lt, controller, NSHVC_CTL_LT);
    now |= trigger_stays(input->controller[c].rt, controller, NSHVC_CTL_RT);
    if (controller->is_new) {
        controller->rest = now;
    }
    controller->rest &= now;
    controller->before = controller->down;
    controller->down = now & ~controller->rest;
}

static int first_controller(void)
{
    for (int c = 0; c < CONTROLLERS; c++) {
        if (controllers[c].on) {
            return c;
        }
    }
    return NO_CONTROLLER;
}

/* A controller that appears is the one that is played with, until something else is used. */
static void find_controller(void)
{
    if (last_used != NO_CONTROLLER && !controllers[last_used].on) {
        last_used = first_controller();
    }
    for (int c = 0; c < CONTROLLERS; c++) {
        if (controllers[c].on && controllers[c].is_new) {
            last_used = c;
        }
    }
}

/* ---- the player ---- */

static u16 controller_actions(u32 down)
{
    static const u32 stick[] = { STICK_UP, STICK_DOWN, STICK_LEFT, STICK_RIGHT };
    u16 on = 0;

    for (unsigned action = 0; action < ACTIONS; action++) {
        if (down & bindings.controls[action]) {
            on |= (u16)(1u << action);
        }
    }
    for (unsigned way = 0; way < COUNT(stick); way++) {
        if (down & stick[way]) {
            on |= (u16)(1u << (ACTION_UP + way));
        }
    }
    return on;
}

static u16 key_actions(void)
{
    u16 on = 0;

    if (typing_on()) {
        for (unsigned i = 0; i < COUNT(typing_keys); i++) {
            if (key_down(typing_keys[i].key)) {
                on |= (u16)(1u << typing_keys[i].action);
            }
        }
    }
    for (unsigned action = 0; action < ACTIONS && !typing_letters(); action++) {
        if (key_down(bindings.keys[action]) && !(typing_on() && is_typing_key(bindings.keys[action]))) {
            on |= (u16)(1u << action);
        }
    }
    return on;
}

/* A key or a button of a controller puts the touch controls away. */
static void note_device(int device)
{
    last_used = device;
    touch_put_away();
}

/* Which device has just been used. */
static void note_devices(void)
{
    for (unsigned i = 0; i < COUNT(screen_controls); i++) {
        if (key_pressed(screen_controls[i].key)) {
            note_device(NO_CONTROLLER);
        }
    }
    for (unsigned action = 0; action < ACTIONS; action++) {
        if (key_pressed(bindings.keys[action])) {
            note_device(NO_CONTROLLER);
        }
    }
    for (int c = 0; c < CONTROLLERS; c++) {
        if ((controllers[c].down & ~controllers[c].before) != 0) {
            note_device(c);
        }
    }
}

void controls_read(const nshvc_input *input)
{
    typing_read(input);
    follow_keys(input);
    for (unsigned c = 0; c < CONTROLLERS; c++) {
        follow_controller(input, c);
    }
    find_controller();
    touch_read(input);
    note_devices();
    held_before = held;
    held = key_actions();
    for (unsigned c = 0; c < CONTROLLERS; c++) {
        held |= controller_actions(controllers[c].down);
    }
    pause_touched_before = pause_touched;
    pause_touched = touch_holds_pause();
}

void controls_let_go(void)
{
    for (unsigned word = 0; word < KEY_WORDS; word++) {
        keys_rest[word] |= keys_down[word];
        keys_down[word] = 0;
    }
    for (unsigned c = 0; c < CONTROLLERS; c++) {
        controllers[c].rest |= controllers[c].down;
        controllers[c].down = 0;
    }
    touch_let_go();
    held = 0;
    pause_touched = false;
}

u16 controls_held(void)
{
    return held;
}

bool controls_escape_pressed(void)
{
    return key_pressed(KEY_ESCAPE);
}

/* A key, or a button of any controller, that does something beside the actions. One that an action has is that one's. */
static bool shortcut_pressed(u8 key, u16 control)
{
    bool pressed = false;

    for (unsigned action = 0; action < ACTIONS; action++) {
        key = bindings.keys[action] == key ? 0 : key;
        control = bindings.controls[action] == control ? 0 : control;
    }
    for (unsigned c = 0; c < CONTROLLERS; c++) {
        pressed = pressed || (controllers[c].down & ~controllers[c].before & control) != 0;
    }
    return pressed || (key != 0 && key_pressed(key));
}

bool controls_save_pressed(void) { return shortcut_pressed(KEY_F5, NSHVC_CTL_LT); }

bool controls_load_pressed(void) { return shortcut_pressed(KEY_F6, NSHVC_CTL_RT); }

bool controls_pause_pressed(void)
{
    u16 pressed = held & (u16)~held_before;

    return controls_escape_pressed() || ((pressed >> ACTION_PAUSE & 1) && !typing_on())
        || (pause_touched && !pause_touched_before);
}

/* ---- changing them ---- */

/* The keys an action can have: not Escape, which always pauses, nor the system's own. */
static bool key_can_be_used(unsigned key)
{
    enum { MOUSE_BUTTONS = 0x07, NO_KEY = 0xFF };

    return key > MOUSE_BUTTONS && key < NO_KEY && key != KEY_ALT && key != KEY_ESCAPE && key != KEY_F11
        && key != KEY_F12;
}

void controls_bind_key(Action action, u8 key)
{
    u8 had = bindings.keys[action];

    for (unsigned a = 0; a < ACTIONS; a++) {
        if (bindings.keys[a] == key) {
            bindings.keys[a] = had;
        }
    }
    bindings.keys[action] = key;
    last_used = NO_CONTROLLER;
}

void controls_bind_control(Action action, u16 control)
{
    u16 had = bindings.controls[action];

    for (unsigned a = 0; a < ACTIONS; a++) {
        if (bindings.controls[a] == control) {
            bindings.controls[a] = had;
        }
    }
    bindings.controls[action] = control;
}

void controls_defaults(void)
{
    bindings = usual;
}

bool controls_valid(const Bindings *of)
{
    bool taken[KEYS] = { false };
    u16 buttons_taken = 0;

    for (unsigned action = 0; action < ACTIONS; action++) {
        u8 key = of->keys[action];
        u16 control = of->controls[action];

        if (!key_can_be_used(key) || taken[key]) {
            return false;
        }
        if (control == 0 || (control & (control - 1)) != 0 || (buttons_taken & control) != 0) {
            return false;
        }
        taken[key] = true;
        buttons_taken |= control;
    }
    return true;
}

bool controls_caught(u8 *key, u16 *control)
{
    *key = 0;
    *control = 0;
    for (unsigned k = 0; k < KEYS && settings_has_window(); k++) {
        if (key_can_be_used(k) && key_pressed((u8)k)) {
            *key = (u8)k;
            return true;
        }
    }
    for (int c = 0; c < CONTROLLERS; c++) {
        u32 pressed = controllers[c].down & ~controllers[c].before;

        for (unsigned b = 0; b < CONTROLS; b++) {
            if (pressed >> b & 1) {
                *control = (u16)(1u << b);
                last_used = c;
                return true;
            }
        }
    }
    return false;
}

/* ---- for the pause screen ---- */

static bool fixed_on_screen(u8 key)
{
    for (unsigned i = 0; i < COUNT(screen_controls); i++) {
        if (screen_controls[i].key == key) {
            return true;
        }
    }
    return false;
}

u8 controls_screen_held(void)
{
    static const struct { Action action; u8 does; } by_binding[] = {
        { ACTION_CONFIRM, PAUSE_CHOOSE }, { ACTION_CANCEL, PAUSE_BACK }, { ACTION_PAUSE, PAUSE_BACK }
    };
    u32 down = 0;
    u8 on = 0;

    for (unsigned c = 0; c < CONTROLLERS; c++) {
        down |= controllers[c].down;
    }
    for (unsigned i = 0; i < COUNT(screen_controls); i++) {
        if (key_down(screen_controls[i].key) || (down & screen_controls[i].controls) != 0) {
            on |= screen_controls[i].does;
        }
    }
    for (unsigned i = 0; i < COUNT(by_binding); i++) {
        u8 key = bindings.keys[by_binding[i].action];

        if (!fixed_on_screen(key) && key_down(key)) {
            on |= by_binding[i].does;
        }
    }
    return on;
}

bool controls_can_change(void)
{
    return settings_has_window() || first_controller() != NO_CONTROLLER;
}

int controls_controller(void)
{
    if (!settings_has_window() && last_used == NO_CONTROLLER) {
        return first_controller();
    }
    return last_used;
}

static void control_name(int c, u16 control, char *text, size_t size)
{
    const char *label = nshvc_controller_label((uint32_t)c, control);
    unsigned number = 1;

    while (control >> number != 0) {
        number++;
    }
    if (label[0] != '\0') {
        snprintf(text, size, "%s", label);
    } else {
        snprintf(text, size, "Button %u", number);
    }
}

void controls_name(Action action, char *text, size_t size)
{
    u8 key = bindings.keys[action];
    int device = controls_controller();

    if (device != NO_CONTROLLER) {
        control_name(device, bindings.controls[action], text, size);
    } else if (nshvc_key_name(key)[0] != '\0') {
        snprintf(text, size, "%s", nshvc_key_name(key));
    } else {
        snprintf(text, size, "Key %u", (unsigned)key);
    }
}
