/* save_screen.c: the screen for saving the game: its steps, the question before an old game is written over, the notice
   when it cannot be written, and the mark at the place the hand is on. */
#include "menu/menu_party.h"
#include "menu/menu_saves.h"
#include "sound/sound.h"

enum { STEP_PLACES = 1, STEP_QUESTION, STEP_NOTICE };
enum { ANSWER_YES = SAVED_PLACES };     /* the hand's places behind those of the games: this, and no */

/* What changes from line to line: while only the places are there, and with a window over them. */
enum { LINES_PLACES = 0x19, LINES_MARK = 0x40, LINES_QUESTION = 0x75 };

static bool menu_question_open;

/* ---- the places ---- */

/*
 * @routine C2:CFFB MenuSaveMarkSlot
 * WHAT IT DOES: Marks the place under the hand: the others are half as bright.
 * HOW: The mathematics of the lines go by runs, one for each place. In those of the others each line has a value of its
 * own, for light is added in a window's upper half and taken away in the lower one; the chosen one has the same on all.
 */
void MenuSaveMarkSlot(void)
{
    enum { LINES = 6, HALF = LINE_VALUES / 2 };
    enum { UPPER = MATHS_HALF | 0x07, LOWER = MATHS_DARKER | MATHS_HALF | 0x07, PLAIN = SHOW_2 };

    for (unsigned n = 0; n < LINE_VALUES; n++) {
        menu_line_values[n] = n < HALF ? UPPER : LOWER;
    }
    slide_table = slide_table_before;
    slide_table.run[1 + save_cursor].each = false;
    slide_table.run[1 + save_cursor].value[0] = PLAIN;
    menu_lines[LINES].runs = slide_table;
    menu_lines_on |= LINES_MARK;
}

/* What save_place holds, in place of what was shown before. */
void MenuSaveShowPlace(void)
{
    enum { PARTY_ROW = 16, PARTY_ROWS = 9, ERA_ROW = 17, ERA_ROWS = 2 };

    MenuFillBox(menu_at(LAYER_1, 0, PARTY_ROW), MENU_ROW, PARTY_ROWS, menu_cell(0, 0));
    MenuFillBox(menu_at(LAYER_3, 4, ERA_ROW), 9, ERA_ROWS, menu_cell(0, 0));
    MenuSlotParty();
    MenuShow(SHOW_LAYER_2_TOP);
    MenuShow(SHOW_LAYER_1_PARTY);
    MenuShow(SHOW_LAYER_3_SLOTS);
}

/*
 * @routine C2:CFA2 MenuSaveShow
 * WHAT IT DOES: Shows what the place under the hand holds, when the hand has come to another one.
 */
static void MenuSaveShow(void)
{
    if (menu_cursor == save_cursor) {
        return;
    }
    save_place = save_cursor = menu_cursor;
    MenuCursorSound();
    MenuSaveMarkSlot();
    MenuSaveShowPlace();
}

/*
 * @routine C2:D065 MenuSaveDraw
 * WHAT IT DOES: Draws the save screen: the three places with their chapters, then the party of the one that was used
 * last.
 */
void MenuSaveDraw(void)
{
    enum { LOWER_ROW = 8, LOWER_ROWS = 24, CHOICE_COLOURS = 2 * 16, COLOURS = 8, OF_SAVING = 5 };

    MenuCommandsRun(LIST_SLOTS);
    MenuSlotsDraw();
    MenuFillBox(menu_at(LAYER_1, 0, LOWER_ROW), MENU_ROW, LOWER_ROWS, menu_cell(0, 0));
    save_place = save_cursor = last_saved_place < SAVED_PLACES ? last_saved_place : 0;
    MenuSlotParty();
    picture.layer[LAYER_3].scroll_y = SCROLL_TOP;
    MenuColours(CHOICE_COLOURS, menu_choice_colours[OF_SAVING], COLOURS);
    MenuHideSprites();
    menu_lines_on = LINES_PLACES;
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuShow(SHOW_LAYER_3_SCREEN);
}

/*
 * @routine C2:D0DB MenuSaveClose
 * WHAT IT DOES: Takes the mark away when the first screen's choices get the hand again.
 */
void MenuSaveClose(void)
{
    menu_lines_on = LINES_PLACES;
}

/*
 * @routine C2:D0E5 MenuSaveOpen
 * WHAT IT DOES: Gives the hand to the save screen.
 */
static void MenuSaveOpen(void)
{
    menu_cursor = save_cursor;
    menu_question_open = false;
    MenuCommandsRun(LIST_SAVE_CHOOSE);
    menu_lines_on = LINES_PLACES;
    MenuSaveMarkSlot();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuCursorShow();
}

/* ---- the question and the notice ---- */

/*
 * @routine C2:D4BB MenuSaveQuestionOpen
 * WHAT IT DOES: Shows the question whether the old game may be written over, with the hand on yes.
 */
static void MenuSaveQuestionOpen(void)
{
    menu_question_open = true;
    menu_cursor = ANSWER_YES;
    MenuCommandsRun(LIST_SAVE_QUESTION);
    menu_lines_on = LINES_QUESTION;
    MenuShow(SHOW_LAYER_2_SCREEN);
}

/* The words of that window: the question's, or that the game could not be saved, in the menus' own letters. */
static void window_says(bool not_saved)
{
    enum { QUESTION = 17, WINDOW_COLUMN = 22, COLUMN = 23, ROW = 2, ROWS = 11, COLUMNS = 8 };
    static const u8 cannot_save[] = {
        TEXT_LOOK, LOOK_IN_FRONT, 0xA2, 0xBA, 0xC7, 0xE7, 0xCD, TEXT_NEW_LINE,         /* Can't */
        0xCC, 0xBA, 0xCF, 0xBE, 0xDE, TEXT_LOOK, 0, TEXT_END                            /* save! */
    };

    MenuFillBox(menu_at(LAYER_1, WINDOW_COLUMN, ROW - 1), COLUMNS, ROWS, menu_cell(0, 0));
    menu_base = menu_at(LAYER_1, 0, 0);
    if (not_saved) {
        (void)MenuTextWrite(menu_at(LAYER_1, COLUMN, ROW), cannot_save, NO_LIMIT);
    } else {
        MenuTextShow(QUESTION, COLUMN, ROW, NO_LIMIT);
    }
    MenuShow(SHOW_LAYER_1_SCREEN);
}

/*
 * @routine C2:D4D5 MenuSaveQuestionClose
 * WHAT IT DOES: Takes the question away and puts the hand back on the place.
 */
static void MenuSaveQuestionClose(void)
{
    MenuCommandsRun(LIST_QUESTION_DONE);
    menu_question_open = false;
    menu_lines_on = LINES_PLACES | LINES_MARK;
    menu_cursor = save_cursor;
    menu_step = STEP_PLACES;
    MenuShow(SHOW_LAYER_2_SCREEN);
}

/* ---- saving ---- */

/*
 * @routine C2:CF37 MenuSaveDo
 * @routine C2:CF21 MenuSaveShowSlot
 * WHAT IT DOES: Saves the game, with its sound, and shows the place as it is then. When it could not be written the
 * place is as it was, and a notice says so.
 */
static void MenuSaveDo(void)
{
    enum { SOUND_SAVED = 0x8A };

    if (!MenuSaveWrite(save_place)) {
        MenuSoundOne();
        if (!menu_question_open) {
            MenuSaveQuestionOpen();
        }
        window_says(true);
        menu_step = STEP_NOTICE;
        return;
    }
    SoundRequest(SOUND_EFFECT_LOWER, SOUND_SAVED, SOUND_MIDDLE, 0);
    save_places_used[save_place] = true;
    if (menu_question_open) {
        MenuSaveQuestionClose();
    }
    MenuSlotChapter();
    MenuSlotWindow();
    MenuSaveShowPlace();
}

/*
 * @routine C2:CF0A MenuSaveChosen
 * WHAT IT DOES: A place was chosen: an empty one is written at once, for one with a game the question comes first.
 */
static void MenuSaveChosen(void)
{
    MenuSaveShow();
    if (!save_places_used[save_place]) {
        MenuSaveDo();
        return;
    }
    MenuCursorSound();
    menu_step = STEP_QUESTION;
    MenuSaveQuestionOpen();
}

/* ---- the steps ---- */

/*
 * @routine C2:CEDC MenuSaveStart
 * WHAT IT DOES: The save screen gets the hand, if the game can be saved here. If not the sound for no is heard, and the
 * first screen keeps it.
 */
Flow MenuSaveStart(void)
{
    enum { NO_SAVING = 0x40, STEP_CHOICES = 1 };
    const WorldTravel *travel = &game.travel;

    if (no_shelter_here
        || ((travel->epoch_status | travel->other_craft_status | travel->dactyl_status) & NO_SAVING) != 0) {
        menu_screen = SCREEN_MAIN;
        menu_step = STEP_CHOICES;
        MenuSoundOne();
        return FLOW_DONE;
    }
    MenuCursorSound();
    menu_step++;
    MenuSaveOpen();
    return FLOW_DONE;
}

/*
 * @routine C2:CEFD MenuSaveSlotStep
 * @routine C2:CF5E MenuSaveLeave
 * WHAT IT DOES: One of the three places is chosen. Confirm saves, or asks first; cancel goes back to the first screen.
 */
Flow MenuSaveSlotStep(void)
{
    MenuReadButtons();
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        MenuSaveChosen();
    } else if ((menu_buttons & MENU_CANCEL) != 0) {
        MenuBackToMain();
    } else {
        MenuSaveShow();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:CF61 MenuSaveQuestionStep
 * @routine C2:CF88 MenuSaveQuestionBack
 * WHAT IT DOES: The question whether the old game may be written over. Yes saves; no and cancel go back to the places.
 */
Flow MenuSaveQuestionStep(void)
{
    MenuReadButtons();
    if ((menu_buttons & MENU_CONFIRM) != 0 && menu_cursor == ANSWER_YES) {
        MenuSaveDo();
    } else if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        MenuCursorSound();
        MenuSaveQuestionClose();
    } else if (menu_cursor != cursor_before) {
        MenuCursorSound();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:CF92 MenuSaveNoticeStep
 * WHAT IT DOES: The notice that the game could not be saved, without a hand. Confirm or cancel goes back to the places.
 */
Flow MenuSaveNoticeStep(void)
{
    cursor_hidden = true;
    cursor_stays = true;
    MenuReadButtons();
    if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        MenuCursorSound();
        window_says(false);
        MenuSaveQuestionClose();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:D4F8 MenuSaveAloneStart
 * WHAT IT DOES: The save screen when the game opens it by itself, without the menu.
 */
Flow MenuSaveAloneStart(void)
{
    MenuDrawBackground();
    MenuSaveDraw();
    MenuSaveOpen();
    menu_step++;
    MenuStartFadeIn();
    return FLOW_DONE;
}

/*
 * @routine C2:D506 MenuSaveAloneStep
 * WHAT IT DOES: The same as in the menu, but cancel goes back to the game.
 */
Flow MenuSaveAloneStep(void)
{
    enum { CHOOSING, LEAVING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSING) {
        MenuReadButtons();
        if ((menu_buttons & MENU_CONFIRM) != 0) {
            MenuSaveChosen();
            return flow_done();
        }
        if ((menu_buttons & MENU_CANCEL) == 0) {
            MenuSaveShow();
            return flow_done();
        }
        step->at = LEAVING;
    }
    if (MenuLeave() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    return flow_done();
}
