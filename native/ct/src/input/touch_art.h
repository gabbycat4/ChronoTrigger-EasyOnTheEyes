/*
 * touch_art.h: the pictures of the touch controls (touch.h). They are the game's own: the leader's face, the leader
 * running, dancing or lifting an arm, the light of a save point, a chest, the Epoch and the Dactyls, the era from
 * above, the menus' hand, their pointer and the signs of their choices (data/shell_tables.h). The few that it has none
 * for are drawn as its menus' signs are (touch_signs.c). Windows and words are the pause screen's.
 *
 * The game's art is given in its own dots. The round windows of the stick are no art but a shape, and are made for the
 * screen's own pixels.
 */
#ifndef CT_TOUCH_ART_H
#define CT_TOUCH_ART_H

#include "input/touch.h"
#include "pause/pause_art.h"

/* All that a control's picture depends on. It is compared byte for byte, and what a control does not use stays 0. */
typedef struct TouchLook {
    s32 dot;                            /* pixels */
    TouchDeed deed;                     /* SPOT_HAND and SPOT_PROMPT */
    Buttons ways;                       /* the stick: BUTTON_ directions */
    u8 design;                          /* of the player's windows */
    u8 beat;                            /* which picture of one that moves */
    u8 member;                          /* whoever leads */
    u8 era;                             /* SPOT_MAP */
    bool held;
    bool hangs;                         /* SPOT_PROMPT */
    bool dactyls;                       /* DEED_LAND: they, not the Epoch */
} TouchLook;

/* Which picture a control shows after so many draws; 0 for one that stands still. */
u8 touch_art_beat(TouchSpot spot, bool held, u32 clock);

/* Each is drawn on an empty screen with its upper left corner there. */
enum { TOUCH_ART_X = 64, TOUCH_ART_Y = 64 };
void touch_art_spot(ArtScreen *screen, TouchSpot spot, const TouchLook *look);
void touch_art_stick(ArtScreen *screen, const TouchLook *look);        /* square: its ground and its arrows */

/* The stick and its ball, once they are as large as on the screen: the first is made round, and the second is drawn
   whole. `row` is how many pixels lie from one line to the next. */
void touch_art_round(u32 *pixels, int row, const TouchLook *look);
void touch_art_knob(u32 *pixels, int row, const TouchLook *look);

/* ---- touch_signs.c ---- */

typedef enum TouchSign {
    SIGN_BACK, SIGN_DONE, SIGN_ERASE, SIGN_KEYBOARD, SIGN_LESS, SIGN_MORE, SIGN_TALK, SIGN_DOOR, SIGN_CLOCK, SIGN_CUP,
    SIGN_BIN, SIGN_RESET, SIGN_CLOSE, SIGN_TURN, SIGN_NEARER, SIGN_FARTHER, TOUCH_SIGNS
} TouchSign;
enum { TOUCH_SIGN = 16 };               /* dots, each way */
typedef enum SignTurned { SIGN_AS_IT_IS, SIGN_MIRRORED, SIGN_UPSIDE_DOWN } SignTurned;
/* By its middle. */
void touch_sign(ArtScreen *screen, int x, int y, TouchSign sign, SignTurned turned);

#endif
