/*
 * field_interrupts.c: the work of each frame on the map, which the original did in its vertical blank and in a line
 * interrupt near the picture's foot: the pads, the moving tiles, and the picture as the main loop's last turn has left
 * it. Nothing has to wait for its turn to be sent any more, so all of it is shown at once.
 */
#include "field/field.h"
#include "field/field_events.h"
#include "field/field_frame.h"
#include "menu/menu.h"
#include "system/quick_save.h"
#include "system/system.h"

static Buttons bare_before;             /* what was held at the last reading */
static bool tiles_rest;                 /* the moving tiles have every other frame */

/* The picture of the place: from the back to what is laid over all of it. */
static void show(void)
{
    FieldScreenShow();
    FieldLinesShow(false);
    FieldEffectShow();
    FieldSpritesShow();
    FieldCutShow();
    picture.glides = GLIDES_PLACE;
}

/*
 * @routine C0:EA63 FieldVerticalBlank, C0:ECCC FieldLineInterrupt
 * WHAT IT DOES: A frame's work on the map: reads the buttons, counts the time played, moves the hand of a choice and
 *   the moving tiles, and shows the place.
 */
void FieldFrameWork(void)
{
    MenuReadPad();
    pad_pressed = buttons.bare & (Buttons)~bare_before;
    bare_before = buttons.bare;
    play_time_goes_on();
    FieldChoiceShow();
    tiles_rest = !tiles_rest;
    if (!tiles_rest) {
        FieldMoveTiles();
    }
    show();
}

/*
 * @routine C0:0B64 FieldHookBlank, C0:0B75 FieldHookLine, C0:0B4E FieldDarkenScreen
 * WHAT IT DOES: Gives the field the screen: the picture is set up for it, its frame work runs from the next frame on,
 *   and what there is to see is seen in this one. A button held since before is not a new one.
 */
void FieldTakeScreen(void)
{
    static const FrameWork field_frame_work = { .run = FieldFrameWork, .frames_late = 1 };

    (void)system_frame_work(&field_frame_work);
    bare_before = BUTTONS_ALL;
    pad_pressed = 0;
    FieldPictureStart();
    show();
}

/* ---- for the shell ---- */

/* The party stands free on the map: nothing goes on that a place entered anew would not have. */
bool FieldMayQuickSave(void)
{
    enum { FULL_BRIGHTNESS = 15 };

    return field_party.player_control && party_object(0) != NULL && !menu_forbidden && !dialogue_is_open()
           && dialogue.step == DIALOGUE_NONE && dialogue.choice == CHOICE_NONE && field_leaves.way == WAY_NONE
           && !field_requests.battle && !field_requests.leave && !field_requests.menu && !brightness_fade.goes_on
           && field_screen.brightness == FULL_BRIGHTNESS && field_effect.number == EFFECT_NONE
           && (field_party.gathering == PARTY_STAYS || field_party.gathering == PARTY_IS_THERE);
}

void FieldQuickNote(Game *of)
{
    const FieldObject *leader = party_object(0);

    of->arrival = (Arrival){
        .place = game.arrival.place, .x = object_column(leader), .y = object_row(leader), .facing = leader->facing
    };
}

/* What is loaded of a language is loaded anew. A text that is open begins again. */
void FieldLanguageChanged(void)
{
    FieldFindRecord();
    WindowLoadFrameTiles();
    WindowLoadPointerTiles();
    EventLoadScript();
    if (dialogue.step != DIALOGUE_NONE) {
        FieldDialogueAgain();
    }
}
