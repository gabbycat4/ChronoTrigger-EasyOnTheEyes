/* still.c: a picture that stands still looks as one that moves (still.h). */
#include "eyes/comfort.h"
#include "eyes/glide.h"
#include "eyes/still.h"
#include "video/picture.h"

static u64 step_number;
static float now, before;               /* how still the last step was and the one before: 1 stands, 0 goes */
static float shown;

/* How still the picture is. A plane that is turned in space moves by itself, and is as sharp as it is. */
static float stillness(void)
{
    enum { TURNED_PLANE = 7 };
    float speed = picture.mode == TURNED_PLANE ? 1.0f : glide_speed();

    return speed >= 1.0f ? 0.0f : 1.0f - speed;
}

void still_start(float between)
{
    const float most = 1.0f / 16;       /* a step */
    u64 number = nshvc_updates();

    if (number != step_number) {
        float wanted = stillness();

        step_number = number;
        before = now;
        now = wanted > now + most ? now + most : wanted < now - most ? now - most : wanted;
    }
    shown = before + (now - before) * (between <= 0 ? 0 : between >= 1 ? 1 : between);
}

float still_softening(void)
{
    static const float strengths[] = {
        [SOFTENING_MEDIUM] = 0.4f, [SOFTENING_STRONG] = 0.5f, [SOFTENING_OFF] = 0, [SOFTENING_LIGHT] = 0.3f
    };

    return glide_wanted() ? strengths[comfort_of(COMFORT_SOFTENING)] * shown : 0;
}
