/*
 * pause.h: the pause screen. Escape, or the pause control, stops the game wherever it is: the updates of the game do
 * not run, the sound holds, and the picture stays as it was under the screen. It looks like the settings of the
 * game's own menu. On its right are the key and the controller button of everything the player can do, each to be
 * chosen anew; on its left the few things that are no part of the game: back to it, the usual controls, the quick
 * save and loading it, full screen or a window, the title, and the end of the program. The line at the
 * foot says what the one is that the hand is on. The quick save is shown, before it is written over or loaded, as the
 * menu shows a saved game.
 */
#ifndef CT_PAUSE_H
#define CT_PAUSE_H

#include "nshvc/nshvc.h"
#include "system/types.h"

/* Once an update, after controls_read. True while the screen is up, and the game is to stand still. */
bool pause_update(const nshvc_input *input);
bool pause_is_up(void);
void pause_draw(void);                  /* over the picture */

#endif
