/*
 * comfort.h: Easy on the Eyes: what the player has chosen on the pause screen's page of that name (pause/pause_panel.h).
 *
 * All of it is about what is shown. The game goes on in the same time and by the same rules whatever is chosen, and "Original"
 * is the picture as the game has it. The choices are a file of their own beside the saved games.
 */
#ifndef CT_COMFORT_H
#define CT_COMFORT_H

#include "system/types.h"

void comfort_start(void);               /* at the start of the program: reads them */

/* The white flashes of a critical blow and of a boss's end are left out. */
bool comfort_calm_flashes(void);
void comfort_switch_flashes(void);

#endif
