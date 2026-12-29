/*
 * controls.h: the player's controls. Every action of the game has one key and one controller button, which the pause
 * screen changes (pause/pause.h) and the settings keep (system/settings.h). The game is played by one, so every
 * controller that is connected does the same. (The original has the second pad delete a saved game, with both its
 * shoulder buttons: here the choice of files asks for ACTION_PREVIOUS and ACTION_NEXT together.) The left stick always
 * moves, whatever the buttons do.
 *
 * What is held on a controller as it appears, or as the pause screen closes, does not count until it is let go.
 *
 * Where there is a touch screen the player has the controls on it too (input/touch.h).
 */
#ifndef CT_CONTROLS_H
#define CT_CONTROLS_H

#include "nshvc/nshvc.h"
#include "system/types.h"

/* What the player can do. The game's own settings can still give each of its works to another of the buttons that the
   actions stand for (input/pads.h); here they are named for what they do as the game is delivered. */
typedef enum Action {
    ACTION_UP, ACTION_DOWN, ACTION_LEFT, ACTION_RIGHT,
    ACTION_CONFIRM,                     /* A: and talk, open, enter, board, land */
    ACTION_CANCEL,                      /* B: and held on a map, run; in the race, boost */
    ACTION_MENU,                        /* X */
    ACTION_EXCHANGE,                    /* Y: who goes along; in the Epoch the dial of time; a dialogue's window, or a
                                           battle's, to its other place */
    ACTION_PREVIOUS, ACTION_NEXT,       /* L, R: pages and members; both held run from a battle */
    ACTION_MAP,                         /* Select: the map of the era on the world; the end of a name */
    ACTION_PAUSE,                       /* the pause screen; the game itself knows nothing of it */
    ACTIONS
} Action;

typedef struct Bindings {
    u8 keys[ACTIONS];                   /* nshvc_key: no two the same */
    u16 controls[ACTIONS];              /* one NSHVC_CTL_ bit: no two the same */
} Bindings;
extern Bindings bindings;

void controls_defaults(void);                           /* the usual ones; also before the settings are read */
void controls_read(const nshvc_input *input);           /* once an update, before all else */
void controls_let_go(void);                             /* nothing held now counts until it is let go */

/* A bit for each Action, on the keys and the controllers. What the touch controls hold is touch_held. */
u16 controls_held(void);
/* The quick save and its load while the game is played: F5 and F6, and a controller's left and right trigger, unless an
   action has them. */
bool controls_save_pressed(void);
bool controls_load_pressed(void);
bool controls_pause_pressed(void);                      /* Escape, or ACTION_PAUSE, the touch controls' too */

/* ---- changing them ---- */

/* Whatever had the key or the button before gets the one this action had. */
void controls_bind_key(Action action, u8 key);
void controls_bind_control(Action action, u16 control);
bool controls_valid(const Bindings *of);                /* whether a file's can be used */
/* Whether a key, or a controller's button, has just gone down that an action can have. The one that has not is 0. */
bool controls_caught(u8 *key, u16 *control);

/* ---- for the pause screen ---- */

/* What moves about on that screen, whatever the player's controls are: the arrows, Return and Escape; each controller's
   cross, left stick, bottom button, right button and menu button. Beside them the keys of ACTION_CONFIRM, ACTION_CANCEL
   and ACTION_PAUSE do what they say, where they are none of the keys above. */
enum {
    PAUSE_UP = 1, PAUSE_DOWN = 2, PAUSE_LEFT = 4, PAUSE_RIGHT = 8, PAUSE_CHOOSE = 16, PAUSE_BACK = 32,
    PAUSE_DIRECTIONS = 15
};
u8 controls_screen_held(void);
bool controls_escape_pressed(void);

/* Whether there are any to see and change: on a computer always, on a phone or a tablet while a controller is
   connected. */
bool controls_can_change(void);
enum { NO_CONTROLLER = -1 };
/* The controller that was used last; NO_CONTROLLER: the keys. On a phone or a tablet it is a controller as long as
   there is one, since only its buttons can be changed there. */
int controls_controller(void);
/* The name of what does an action, on the device that was used last. */
void controls_name(Action action, char *text, size_t size);

#endif
