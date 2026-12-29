/* settings_screen.c: the settings screen: drawing and leaving it, and what the pad does on it from step to step. The
   buttons have their part of it only where there are any: on a phone or a tablet while a controller is connected. */
#include "input/controls.h"
#include "menu/menu_party.h"
#include "menu/menu_settings.h"

u8 settings_line;
bool gauge_chosen, speed_chosen, colour_chosen;
u8 new_layout[PAD_ACTIONS];

static HandPlace all_places[SETTINGS_PLACES];
static bool buttons_drawn;              /* the screen has the buttons' part */

/* ---- the places of the hand ---- */

void MenuSettingsHand(SettingsPlace first, SettingsPlace last)
{
    for (u8 n = 0; n < SETTINGS_PLACES; n++) {
        hand_places[n] = all_places[n];
        if (n < first || n > last) {
            hand_places[n].up = hand_places[n].down = hand_places[n].left = hand_places[n].right = n;
        }
    }
}

/* Without buttons their line is passed over. */
static void pass_over_buttons(void)
{
    HandPlace *own = &all_places[PLACE_OWN_BUTTONS];

    own->up = own->down = own->left = own->right = PLACE_OWN_BUTTONS;
    all_places[PLACE_GAUGE].down = PLACE_HELP_WINDOW;
    all_places[PLACE_HELP_WINDOW].up = PLACE_GAUGE;
    all_places[PLACE_COMMAND_CURSOR].left = all_places[PLACE_COMMAND_CURSOR].right = PLACE_COMMAND_CURSOR;
}

/* ---- drawing ---- */

/* The picture of the buttons' line, the one over the buttons, and the names of what they do. */
static void leave_buttons_out(void)
{
    MenuFillBox(menu_at(LAYER_1, 9, 15), 2, 2, (Cell){ 0 });
    MenuFillBox(menu_at(LAYER_1, 15, 12), 14, 13, (Cell){ 0 });
}

/*
 * @routine C2:C2FF MenuSettingsDraw
 * WHAT IT DOES: Draws the settings screen when it is chosen in the menu's list.
 * HOW: The texts and pictures, the windows, the marks of all settings, the chosen speeds, colour and gauge, the buttons
 * and the colours.
 */
void MenuSettingsDraw(void)
{
    enum { LINES_CLOSED = 0x1C, FIRST_COLUMN = 3, COLUMNS = 12, LAST_COLUMNS = 2, LAST_SCROLL = -5 };
    enum { LETTERS = 24, LOW = 48, PICTURES = 80, FEW_COLOURS = 4, PICTURE_COLOURS = 24 };

    buttons_drawn = controls_can_change();
    gauge_chosen = speed_chosen = colour_chosen = false;

    MenuCommandsRun(LIST_SETTINGS_TEXTS);
    MenuShiftColumns(SHIFTS_SETTINGS, false, FIRST_COLUMN, COLUMNS, SHOW_1, SCROLL_TOP);
    MenuShiftColumns(SHIFTS_SETTINGS, false, FIRST_COLUMN + COLUMNS, LAST_COLUMNS, SHOW_1, LAST_SCROLL);
    MenuShow(SHOW_LAYER_3_SETTINGS);
    MenuCommandsRun(LIST_SETTINGS_WINDOWS);
    if (!buttons_drawn) {
        leave_buttons_out();
    }
    MenuSettingsMark();
    MenuSettingsMarkNumbers();
    MenuSettingsMarkGauge();
    MenuButtonsWrite();

    MenuColours(LOW, menu_low_colours, FEW_COLOURS);
    MenuColours(LOW + FEW_COLOURS, menu_low_colours, FEW_COLOURS);
    MenuColours(LETTERS, menu_second_letter_colours, FEW_COLOURS);
    MenuColours(PICTURES, menu_settings_colours, PICTURE_COLOURS);
    MenuBuildWindowShading();
    menu_lines_on = LINES_CLOSED;
    MenuHideSprites();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
}

/*
 * @routine C2:C397 MenuSettingsClose
 * WHAT IT DOES: Takes the picture of the setting under the hand away when the menu's list gets the hand again.
 */
void MenuSettingsClose(void)
{
    enum { LINES_CLOSED = 0x1C, COLUMN = 3, ROW = 25, SIDE = 2 };

    menu_lines_on = LINES_CLOSED;
    MenuFillBox(menu_at(LAYER_1, COLUMN, ROW), SIDE, SIDE, (Cell){ 0 });
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:C3B5 MenuSettingsOpen
 * WHAT IT DOES: Gives the hand to the settings screen, at the line it was on last. The text at the foot is written
 * again.
 */
static void MenuSettingsOpen(void)
{
    enum { LINES_OPEN = 0x5D, NO_TEXT = 0xFF };

    if (settings_line > PLACE_HELP_WINDOW) {
        settings_line = PLACE_SPEEDS;
    } else if (settings_line == PLACE_OWN_BUTTONS && !buttons_drawn) {
        settings_line = PLACE_COMMAND_CURSOR;
    }
    menu_cursor = settings_line;
    cursor_before = settings_line;
    MenuCommandsRun(LIST_SETTINGS_CHOOSE);
    for (unsigned n = 0; n < SETTINGS_PLACES; n++) {
        all_places[n] = hand_places[n];
    }
    if (!buttons_drawn) {
        pass_over_buttons();
    }
    MenuSettingsHand(PLACE_SOUND, PLACE_HELP_WINDOW);
    help_text_shown = NO_TEXT;
    menu_lines_on = LINES_OPEN;
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuCursorShow();
}

/* A controller has come or gone: the screen is drawn with the buttons, or without them, and the hand is on its lines
   again. */
static bool drawn_anew(void)
{
    if (buttons_drawn == controls_can_change()) {
        return false;
    }
    MenuSettingsDraw();
    MenuSettingsOpen();
    menu_step = SETTINGS_STEP_LINES;
    return true;
}

/* ---- the steps ---- */

/*
 * @routine C2:BF3D MenuSettingsStart
 * WHAT IT DOES: First step of the settings screen: it gets the hand.
 */
Flow MenuSettingsStart(void)
{
    MenuCursorSound();
    if (!drawn_anew()) {
        menu_step = SETTINGS_STEP_LINES;
        MenuSettingsOpen();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:BF45 MenuSettingsStep
 * WHAT IT DOES: Second step of the settings screen: the hand goes over the settings and changes them.
 * HOW: The line under the hand does its own work. Cancel leaves only when no speed and no window colour is being
 * chosen.
 */
Flow MenuSettingsStep(void)
{
    if (drawn_anew()) {
        return FLOW_DONE;
    }
    MenuReadButtons();
    if ((menu_buttons & MENU_CANCEL) != 0 && !speed_chosen && !colour_chosen) {
        MenuBackToMain();
        return FLOW_DONE;
    }
    MenuSettingsLine();
    if (cursor_before != menu_cursor) {
        MenuCursorSound();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:BF6D MenuSettingsButtonsStep
 * WHAT IT DOES: Third step of the settings screen: the player's own buttons are given to the commands.
 * HOW: Left keeps the layout and goes back to the settings, cancel goes back without keeping it; all else is for the
 * buttons.
 */
Flow MenuSettingsButtonsStep(void)
{
    if (drawn_anew()) {
        return FLOW_DONE;
    }
    MenuReadButtons();
    if ((pressed_directions & PRESSED_LEFT) != 0) {
        for (unsigned n = 0; n < PAD_ACTIONS; n++) {
            game.settings.own_layout[n] = new_layout[n];
        }
    } else if ((menu_buttons & MENU_CANCEL) == 0) {
        MenuButtonsStep();
        return FLOW_DONE;
    }
    MenuCursorSound();
    menu_cursor = settings_line;
    menu_step = SETTINGS_STEP_LINES;
    MenuSettingsHand(PLACE_SOUND, PLACE_HELP_WINDOW);
    MenuButtonsShow();
    MenuShow(SHOW_LAYER_1_TEXT);
    return FLOW_DONE;
}

/*
 * @routine C2:BF9F MenuSettingsGaugeStep
 * WHAT IT DOES: Fourth step of the settings screen: choosing how the battle gauge looks.
 * HOW: The setting follows the hand. Confirm and cancel both go back to the settings.
 */
Flow MenuSettingsGaugeStep(void)
{
    if (drawn_anew()) {
        return FLOW_DONE;
    }
    MenuReadButtons();
    if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        gauge_chosen = false;
        menu_cursor = settings_line;
        menu_step = SETTINGS_STEP_LINES;
        MenuSettingsHand(PLACE_SOUND, PLACE_HELP_WINDOW);
        MenuCursorSound();
    } else if (menu_cursor != cursor_before) {
        game.settings.gauge_form = menu_cursor - PLACE_FIRST_GAUGE;
        MenuSettingsExplain();
        MenuSettingsMarkGauge();
        MenuShow(SHOW_LAYER_1_TEXT);
        MenuCursorSound();
    }
    return FLOW_DONE;
}
