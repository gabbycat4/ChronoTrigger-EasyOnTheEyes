/*
 * scene.h: the scenes that are programs of their own: the title, the race, the Epoch's flight, the warp, the future
 * that was refused, the endings' pictures, the staff roll. scene_request says which.
 *
 * Whoever wants one puts its number into scene_request and calls SceneRun. The scene has a frame work of its own and
 * gives nothing back to the picture that was there before it: the field is entered anew afterwards, as the original
 * did.
 */
#ifndef CT_SCENE_H
#define CT_SCENE_H

#include "input/touch_game.h"
#include "system/flow.h"
#include "system/game.h"

/* The scenes by number, as the event scripts ask for them ($FF and a number below 0x90). */
typedef enum SceneKind {
    SCENE_RACE, SCENE_STAFF_PAGES, SCENE_TITLE, SCENE_WARP, SCENE_TURNING_PICTURE, SCENE_WHIRL, SCENE_CRAFT,
    SCENE_FUTURE, SCENE_FUTURE_OTHER, SCENE_RACE_OTHER,
    SCENE_FLIGHT, SCENE_FLIGHT_READY, SCENE_ROLL_SLOW, SCENE_ROLL_FAST, SCENE_FLIGHT_SECOND, SCENE_FLIGHT_THIRD,
    SCENE_KINDS
} SceneKind;
/* and what can be added to a number */
enum {
    SCENE_MASK = 0x1F,
    SCENE_KEEPS_MUSIC = 0x20,
    SCENE_SHORT = 0x40,                 /* the warp: its short form; the race: it is only watched */
    SCENE_KEEPS_PICTURE = 0x80          /* the scene begins with the picture that is there */
};

/* The scene, until it is over. The light is off then. */
Flow SceneRun(void);

/* What a scene came to. The event scripts of the race's place read it ($7E0380 to $7E0383). */
typedef struct SceneResult {
    u8 race;                            /* $0380: 1 the race was won, 2 lost; 0 nothing of the kind */
    u8 marks;                           /* $0381: for special numbers of points, and for reaching some */
    u16 points;                         /* $0382: those of the race */
} SceneResult;
extern SceneResult scene_result;

extern bool scene_title_shows;          /* the title: there is no way back to it */

void SceneFrameWork(void);
TouchGame SceneTouchGame(void);

#endif
