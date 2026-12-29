/* settings_choices.c: the settings themselves: what each line of the settings screen changes, and how the choices are
   shown. */
#include "input/controls.h"
#include "menu/menu_settings.h"
#include "sound/sound.h"

enum { CHOICES = 8 };                   /* of a speed and of the window's colour */

/* ---- what the lines do ---- */

/*
 * @routine C2:C038 MenuSettingMenuCursor
 * @routine C2:C04A MenuSettingBattleCursor
 * @routine C2:C05C MenuSettingSkillCursor
 * @routine C2:C06E MenuSettingBattleMode
 * @routine C2:C095 MenuSettingExplanations
 * WHAT IT DOES: A line with two choices: confirm turns it round. They are whether the menu keeps its hand's places,
 * whether battles keep the hand's place among the commands, and in the lists; whether battles wait or go on; and
 * whether they explain techniques and items.
 */
static bool switched(bool *setting)
{
    if ((menu_buttons & MENU_CONFIRM) == 0) {
        return false;
    }
    *setting = !*setting;
    return true;
}

/*
 * @routine C2:C017 MenuSettingStereo
 * WHAT IT DOES: The line for stereo or mono sound: the sound is told at once.
 */
static void MenuSettingStereo(void)
{
    if (switched(&game.settings.mono)) {
        SoundRequest(SOUND_MONO, game.settings.mono, 0, 0);
    }
}

/* The hand goes to a line that then is the one that is explained. */
static void go_to(SettingsPlace line)
{
    menu_cursor = (u8)line;
    settings_line = (u8)line;
}

/*
 * @routine C2:C080 MenuSettingGauge
 * WHAT IT DOES: The line for the battle gauge: confirm goes on to its choices, to the one that is set.
 */
static void MenuSettingGauge(void)
{
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        menu_cursor = PLACE_FIRST_GAUGE + game.settings.gauge_form;
        gauge_chosen = true;
        menu_step = SETTINGS_STEP_GAUGE;
        MenuSettingsHand(PLACE_FIRST_GAUGE, PLACE_LAST_GAUGE);
    }
}

/*
 * @routine C2:C0A7 MenuSettingSpeeds
 * WHAT IT DOES: The line for the battle's speeds: confirm goes on to the first of the two.
 */
static void MenuSettingSpeeds(void)
{
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        go_to(PLACE_BATTLE_SPEED);
        speed_chosen = true;
        MenuSettingsHand(PLACE_BATTLE_SPEED, PLACE_MESSAGE_SPEED);
    }
}

/*
 * @routine C2:C164 MenuSettingOneOfEight
 * WHAT IT DOES: Changes a setting with eight choices by left and right, round at both ends. True: it is another one.
 */
static bool MenuSettingOneOfEight(u8 *setting)
{
    if ((pressed_directions & (PRESSED_RIGHT | PRESSED_LEFT)) == 0) {
        return false;
    }
    *setting = (*setting + ((pressed_directions & PRESSED_RIGHT) != 0 ? 1 : CHOICES - 1)) % CHOICES;
    MenuSettingsMarkNumbers();
    MenuCursorSound();
    return true;
}

/*
 * @routine C2:C0B9 MenuSettingGaugeSpeed
 * @routine C2:C0D1 MenuSettingMessageSpeed
 * WHAT IT DOES: The choice of how fast the battle gauge fills, and of how long the messages in battle stay: left and
 * right change it, confirm and cancel go back to the settings.
 */
static void change_speed(u8 *speed)
{
    (void)MenuSettingOneOfEight(speed);
    if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        go_to(PLACE_SPEEDS);
        speed_chosen = false;
        MenuSettingsHand(PLACE_SOUND, PLACE_HELP_WINDOW);
    }
}

/*
 * @routine C2:C0E9 MenuSettingButtons
 * WHAT IT DOES: The line for the buttons: the standard ones or the player's own.
 * HOW: Confirm switches. When the own ones get chosen, or with right while they are, the hand goes on to the buttons,
 * and a copy of the layout is made to work on. Right with the standard ones moves to the line beside.
 */
static void MenuSettingButtons(void)
{
    bool to_buttons = false;

    if (switched(&game.settings.own_buttons)) {
        to_buttons = game.settings.own_buttons;
    } else if (cursor_before == PLACE_OWN_BUTTONS && (pressed_directions & PRESSED_RIGHT) != 0) {
        to_buttons = game.settings.own_buttons;
        if (!to_buttons) {
            go_to(PLACE_COMMAND_CURSOR);
        }
    }
    if (to_buttons) {
        menu_cursor = PLACE_FIRST_BUTTON;
        menu_step = SETTINGS_STEP_BUTTONS;
        MenuSettingsHand(PLACE_FIRST_BUTTON, PLACE_LAST_BUTTON);
        for (unsigned n = 0; n < PAD_ACTIONS; n++) {
            new_layout[n] = game.settings.own_layout[n];
        }
    }
    MenuButtonsShow();
}

/* The colour is being chosen, or no longer: the hand stands at the colours meanwhile, else at the line's picture. */
static void choose_colour(bool chosen)
{
    enum { COLOURS_X = 0x88, COLOURS_Y = 0x37, LINE_X = 0x38, LINE_Y = 0x3B };
    HandPlace *place = &hand_places[PLACE_WINDOW_COLOUR];

    colour_chosen = chosen;
    place->x = chosen ? COLOURS_X : LINE_X;
    place->y = chosen ? COLOURS_Y : LINE_Y;
}

/*
 * @routine C2:C12C MenuSettingWindowColour
 * WHAT IT DOES: The line for the window colour: confirm and cancel both begin and end the choosing. While it goes on,
 * left and right change the colour, and the windows get it at once.
 */
static void MenuSettingWindowColour(void)
{
    if (colour_chosen && MenuSettingOneOfEight(&game.settings.window_design)) {
        MenuSettingsLoadWindow();
    }
    if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        choose_colour(!colour_chosen);
        MenuCursorSound();
    }
    cursor_stays = colour_chosen;
}

/*
 * @routine C2:BFD4 MenuSettingsLine
 * WHAT IT DOES: Lets the line that the hand is on do its work, and shows all settings. At the foot of the screen stands
 * what the setting is and how it is set.
 * HOW: A finger can put the hand anywhere. Away from what was being chosen it has left the choosing, and to the buttons
 * it does not go where there are none.
 */
void MenuSettingsLine(void)
{
    Settings *settings = &game.settings;

    if (menu_cursor == PLACE_OWN_BUTTONS && !controls_can_change()) {
        menu_cursor = settings_line;
    }
    if (colour_chosen && menu_cursor != PLACE_WINDOW_COLOUR) {
        choose_colour(false);
    }
    if (speed_chosen && menu_cursor != PLACE_BATTLE_SPEED && menu_cursor != PLACE_MESSAGE_SPEED) {
        speed_chosen = false;
        MenuSettingsHand(PLACE_SOUND, PLACE_HELP_WINDOW);
    }
    settings_line = menu_cursor;
    switch (settings_line) {
    case PLACE_SOUND: MenuSettingStereo(); break;
    case PLACE_BATTLE_MODE: (void)switched(&settings->active_mode); break;
    case PLACE_MENU_CURSOR: (void)switched(&settings->menu_cursor_kept); break;
    case PLACE_COMMAND_CURSOR: (void)switched(&settings->command_cursor_kept); break;
    case PLACE_LIST_CURSORS: (void)switched(&settings->list_cursors_kept); break;
    case PLACE_SPEEDS: MenuSettingSpeeds(); break;
    case PLACE_WINDOW_COLOUR: MenuSettingWindowColour(); break;
    case PLACE_GAUGE: MenuSettingGauge(); break;
    case PLACE_OWN_BUTTONS: MenuSettingButtons(); break;
    case PLACE_HELP_WINDOW: (void)switched(&settings->help_window); break;
    case PLACE_BATTLE_SPEED: change_speed(&settings->battle_speed); break;
    case PLACE_MESSAGE_SPEED: change_speed(&settings->message_speed); break;
    default: break;
    }
    MenuSettingsExplain();
    MenuSettingsMark();
    MenuShow(SHOW_LAYER_1_TEXT);
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        MenuCursorSound();
    }
}

/* ---- how they are shown ---- */

/* Two by two cells whose tiles follow each other. */
static void picture_put(MenuPlace at, u16 tile, u8 look)
{
    menu_cells[at] = menu_cell(tile, look);
    menu_cells[at + 1] = menu_cell(tile + 1, look);
    menu_cells[at + MENU_ROW] = menu_cell(tile + 2, look);
    menu_cells[at + MENU_ROW + 1] = menu_cell(tile + 3, look);
}

/*
 * @routine C2:C3E4 MenuSettingsMark
 * WHAT IT DOES: Draws the mark at each line of the screen that says whether it is on. Sound is on when it is stereo;
 * the lines with more than two choices are on while the hand is at those.
 */
void MenuSettingsMark(void)
{
    enum { LOOK = 5 * LOOK_FIRST_PALETTE, TILES = 4, LEFT = 5, RIGHT = 11, FIRST_ROW = 3, ROWS = 4, LINES = 5 };
    const Settings *settings = &game.settings;
    const bool on[2 * LINES] = {
        [PLACE_SOUND] = !settings->mono, [PLACE_BATTLE_MODE] = settings->active_mode,
        [PLACE_MENU_CURSOR] = settings->menu_cursor_kept, [PLACE_COMMAND_CURSOR] = settings->command_cursor_kept,
        [PLACE_LIST_CURSORS] = settings->list_cursors_kept, [PLACE_SPEEDS] = speed_chosen,
        [PLACE_WINDOW_COLOUR] = colour_chosen, [PLACE_GAUGE] = gauge_chosen,
        [PLACE_OWN_BUTTONS] = settings->own_buttons, [PLACE_HELP_WINDOW] = settings->help_window
    };

    for (unsigned line = 0; line < COUNT(on); line++) {
        int row = (int)(FIRST_ROW + line % LINES * ROWS);

        if (line != PLACE_OWN_BUTTONS || controls_can_change()) {
            picture_put(menu_at(LAYER_1, line < LINES ? LEFT : RIGHT, row),
                        (u16)(0x130 + (on[line] ? TILES : 0)), LOOK);
        }
    }
}

enum { DULL_CHOICE = 3 * LOOK_FIRST_PALETTE };

/*
 * @routine C2:C47A MenuSettingsMarkOneOfEight
 * WHAT IT DOES: Marks one of eight choices in a line: the others get the colours of a choice, this one those of plain
 * text.
 */
static void MenuSettingsMarkOneOfEight(int row, u8 choice)
{
    enum { COLUMN = 19 };

    MenuTextLineAttributes(menu_at(LAYER_1, COLUMN, row), CHOICES, DULL_CHOICE);
    MenuTextLineAttributes(menu_at(LAYER_1, COLUMN + choice % CHOICES, row), 1, 0);
}

/*
 * @routine C2:C456 MenuSettingsMarkNumbers
 * WHAT IT DOES: Marks the chosen one of eight at the gauge's speed, the messages' speed and the window colour.
 */
void MenuSettingsMarkNumbers(void)
{
    enum { BATTLE_ROW = 2, MESSAGE_ROW = 5, COLOUR_ROW = 7 };

    MenuSettingsMarkOneOfEight(BATTLE_ROW, game.settings.battle_speed);
    MenuSettingsMarkOneOfEight(MESSAGE_ROW, game.settings.message_speed);
    MenuSettingsMarkOneOfEight(COLOUR_ROW, game.settings.window_design);
}

/*
 * @routine C2:C495 MenuSettingsMarkGauge
 * WHAT IT DOES: Marks how the battle gauge is set. The choices are three letters wide.
 */
void MenuSettingsMarkGauge(void)
{
    enum { ROW = 9, LETTERS = 3 };
    int column = 18;

    MenuTextLineAttributes(menu_at(LAYER_1, column, ROW), 9, DULL_CHOICE);
    MenuTextLineAttributes(menu_at(LAYER_1, column + game.settings.gauge_form * LETTERS, ROW), LETTERS, 0);
}

/* How the line under the hand is set. */
static u8 choice_of_line(void)
{
    const Settings *settings = &game.settings;

    switch (settings_line) {
    case PLACE_SOUND: return settings->mono;
    case PLACE_BATTLE_MODE: return settings->active_mode;
    case PLACE_MENU_CURSOR: return settings->menu_cursor_kept;
    case PLACE_COMMAND_CURSOR: return settings->command_cursor_kept;
    case PLACE_LIST_CURSORS: return settings->list_cursors_kept;
    case PLACE_WINDOW_COLOUR: return settings->window_design;
    case PLACE_GAUGE: return settings->gauge_form;
    case PLACE_OWN_BUTTONS: return settings->own_buttons;
    case PLACE_HELP_WINDOW: return settings->help_window;
    case PLACE_BATTLE_SPEED: return settings->battle_speed;
    case PLACE_MESSAGE_SPEED: return settings->message_speed;
    default: return 0;
    }
}

/*
 * @routine C2:C4BC MenuSettingsExplain
 * WHAT IT DOES: Shows what the line under the hand is about: its picture, its name and how it is set, by the text of
 * its first choice and those behind it.
 */
void MenuSettingsExplain(void)
{
    enum { COLUMN = 3, ROW = 25, LINES = PLACE_MESSAGE_SPEED + 1 };
    enum { PLAIN = 5 * LOOK_FIRST_PALETTE, OTHER = 6 * LOOK_FIRST_PALETTE };
    static const u16 pictures[LINES] = {
        0x13C, 0x144, 0x158, 0x15C, 0x160, 0x138, 0x148, 0x154, 0x14C, 0x140, 0x138, 0x138
    };
    static const u8 first_texts[LINES] = {
        0x28, 0x18, 0x0C, 0x1C, 0x0C, 0x1E, 0x0E, 0x1F, 0x16, 0x1A, 0x20, 0x2A
    };

    picture_put(menu_at(LAYER_1, COLUMN, ROW), pictures[settings_line],
                settings_line == PLACE_LIST_CURSORS ? OTHER : PLAIN);
    setting_name_text = settings_line;
    setting_choice_text = first_texts[settings_line] + choice_of_line();
    MenuSettingTextShow();
}

/*
 * @routine C2:C511 MenuSettingsLoadWindow
 * WHAT IT DOES: Loads the tiles and the colours of the windows for the chosen window colour.
 */
void MenuSettingsLoadWindow(void)
{
    u8 design = game.settings.window_design % WINDOW_DESIGNS;

    tiles_write(&menu_tiles, TILES_WINDOW, tile_at(&menu_tiles, TILES_DESIGNS + design * DESIGN_TILES), DESIGN_TILES);
    MenuWindowColours(design, 0);
}
