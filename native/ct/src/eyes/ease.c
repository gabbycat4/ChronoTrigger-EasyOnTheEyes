/* ease.c: a camera that sets out and stops softly (ease.h). */
#include <stdlib.h>

#include "eyes/comfort.h"
#include "eyes/ease.h"

/* The frames that count, and how much the newest but `n` does. */
typedef struct Weights { int frames, turn; bool peaks; } Weights;

static Weights weights(void)
{
    enum { TURN = SLANT_TURN };         /* the rests of an even slanting way are in no sum of whole turns */

    switch (comfort_camera()) {
    case CAMERA_INSTANT:
        return comfort_even_slants() ? (Weights){ TURN, TURN, false } : (Weights){ 1, 1, false };
    case CAMERA_SOFT:
        return (Weights){ 4 * TURN - 1, 2 * TURN, true };
    default:
        return (Weights){ 2 * TURN - 1, TURN, true };
    }
}

static int weight(const Weights *of, int n)
{
    return !of->peaks ? 1 : n < of->turn ? n + 1 : of->frames - n;
}

s32 ease_goes_on(Ease *ease, s32 at)
{
    Weights by = weights();
    s32 sum = 0, all = 0;

    if (!ease->known || abs(at - ease->at[0]) > EASE_CUT) {
        for (unsigned n = 0; n < EASE_KEPT; n++) {
            ease->at[n] = at;
        }
        ease->known = true;
        return 0;
    }
    for (unsigned n = EASE_KEPT - 1; n > 0; n--) {
        ease->at[n] = ease->at[n - 1];
    }
    ease->at[0] = at;
    for (int n = 0; n < by.frames; n++) {
        sum += weight(&by, n) * (ease->at[n] - at);
        all += weight(&by, n);
    }
    return sum / all;
}
