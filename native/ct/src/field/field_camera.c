/*
 * field_camera.c: Easy on the Eyes: the camera that is shown of a place (eyes/ease.h).
 *
 * The game's camera goes at full speed from one frame to the next, and starts and stops each way by itself. Whatever goes by
 * it is unchanged: field_map and field_screen are where they were. What is shown stands field_ease from there: the layers that
 * go along with the view, the sprites, and where the picture ends. Only a picture that glides shows it (eyes/glide.h).
 *
 * It goes by the steps that the view makes, and by how the screen stands in the picture near a place's edge. A view that a
 * script puts elsewhere at once has made no step, and is there at once.
 */
#include "eyes/ease.h"
#include "field/field_map.h"

FieldEase field_ease;

static s32 went_x, went_y;              /* what the view has gone, in 16ths of a dot */
static Ease ease_x, ease_y;

void FieldCameraForget(void)
{
    ease_x.known = ease_y.known = false;
    field_ease = (FieldEase){ 0 };
}

void FieldCameraWent(int x, int y)
{
    went_x += x;
    went_y += y;
}

void FieldCameraGoesOn(void)
{
    enum { PARTS_A_STEP = EASE_DOT / STEP_DOT };

    if (field_screen.brightness == 0) {         /* a place that comes out of the dark stands still at once */
        FieldCameraForget();
        return;
    }
    field_ease.x = (s16)FieldEaseWithin(true, ease_goes_on(&ease_x, went_x * PARTS_A_STEP - field_slide_x * EASE_DOT));
    field_ease.y = (s16)FieldEaseWithin(false, ease_goes_on(&ease_y, went_y * PARTS_A_STEP - field_slide_y * EASE_DOT));
    FieldCutEase();
}
