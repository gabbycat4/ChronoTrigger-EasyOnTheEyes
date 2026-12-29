/*
 * comfort.h: Easy on the Eyes: what the player has chosen on the pause screen's page of that name (pause/pause_panel.h).
 *
 * All of it is about what is shown, but for one: even slanting ways change how far the leader goes. "Original" and "Instant"
 * are the picture as the game has it. The choices are a file of their own beside the saved games.
 */
#ifndef CT_COMFORT_H
#define CT_COMFORT_H

#include "system/types.h"

/* The rows of the page. The first choice of each is the usual one, and behind the last comes the first. */
typedef enum Comfort { COMFORT_FLASHES, COMFORT_CAMERA, COMFORT_SLANTS, COMFORT_SOFTENING, COMFORT_PICTURES, COMFORTS } Comfort;
enum { FLASHES_CALM, FLASHES_ORIGINAL };        /* the white flashes of a critical blow and of a boss's end */
enum { CAMERA_GENTLE, CAMERA_SOFT, CAMERA_INSTANT };    /* how the shown camera sets out and stops (eyes/ease.h) */
enum { SLANTS_EVEN, SLANTS_ORIGINAL };          /* as fast as straight on, or full speed both ways at once */
enum { SOFTENING_MEDIUM, SOFTENING_STRONG, SOFTENING_OFF, SOFTENING_LIGHT };   /* of a picture that stands (eyes/still.h) */
enum { PICTURES_SCREEN, PICTURES_60 };          /* a second: as many as the screen shows, or one for each step of the game */
enum { SLANT_TURN = 7, SLANT_RESTS = 2 };       /* on an even slanting way the leader rests in so many frames of so many */

void comfort_start(void);               /* at the start of the program: reads them */
unsigned comfort_of(Comfort row);
unsigned comfort_choices(Comfort row);  /* how many there are */
void comfort_choose(Comfort row, unsigned choice);

static inline bool comfort_calm_flashes(void) { return comfort_of(COMFORT_FLASHES) == FLASHES_CALM; }
static inline unsigned comfort_camera(void) { return comfort_of(COMFORT_CAMERA); }
static inline bool comfort_60_pictures(void) { return comfort_of(COMFORT_PICTURES) == PICTURES_60; }
static inline bool comfort_even_slants(void) { return comfort_of(COMFORT_SLANTS) == SLANTS_EVEN; }

#endif
