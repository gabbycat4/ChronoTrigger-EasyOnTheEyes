/*
 * ease.h: Easy on the Eyes: a camera that sets out and stops softly.
 *
 * The camera that is shown is at the middle of the places that the game's camera had in the last frames, those in between
 * counting the most. So its speed grows and shrinks evenly, it is never where the game's camera has not been, and it comes to
 * stand exactly where that one stands. Across and down have the same easing: a slanting way is slanting from the start.
 *
 * Whoever asks keeps the Ease in the game's state: nothing is kept here.
 */
#ifndef CT_EASE_H
#define CT_EASE_H

#include "system/types.h"

/* Places are in 256ths of a dot. */
enum { EASE_DOT = 256, EASE_KEPT = 27, EASE_CUT = 16 * EASE_DOT };      /* a step that is longer is a cut */

typedef struct Ease {
    s32 at[EASE_KEPT];                  /* in the last frames, the newest first */
    bool known;
} Ease;

/* A frame on: the game's camera is at `at` now. Gives back how far from there the shown one is. */
s32 ease_goes_on(Ease *ease, s32 at);

#endif
