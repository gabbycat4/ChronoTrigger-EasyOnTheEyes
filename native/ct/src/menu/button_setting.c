/* button_setting.c: the player's own buttons on the settings screen: giving buttons to commands, and showing the
   layout. */
#include <string.h>

#include "input/controls.h"
#include "menu/menu_settings.h"

enum { COMMANDS_SHOWN = PLACE_LAST_BUTTON - PLACE_FIRST_BUTTON + 1 };
enum { LETTERS_COLUMN = 26, LETTERS_ROW = 13 };         /* the first command's letter; the others two rows apart */

static MenuPlace letter_place(unsigned command)
{
    return menu_at(LAYER_1, LETTERS_COLUMN, (int)(LETTERS_ROW + 2 * command));
}

static Cell blank(void)
{
    return menu_cell(LETTER_BLANK, 0);
}

/*
 * @routine C2:C5B3 MenuButtonLetter
 * WHAT IT DOES: Finds the letter of a button.
 */
static Cell MenuButtonLetter(u8 button)
{
    enum { LETTERS = 7 };
    static const u8 bits[LETTERS] = { LAYOUT_A, LAYOUT_X, LAYOUT_L, LAYOUT_R, LAYOUT_B, LAYOUT_Y, LAYOUT_SELECT };
    static const u8 letters[LETTERS] = { 0xA0, 0xB7, 0xAB, 0xB1, 0xA1, 0xB8, 0xB2 };

    for (unsigned n = 0; n < LETTERS; n++) {
        if ((button & bits[n]) != 0) {
            return menu_cell(letters[n], 0);
        }
    }
    return blank();
}

/*
 * @routine C2:C57A MenuButtonsWrite
 * WHAT IT DOES: Writes the button of each of the first six commands on the settings screen, and blanks behind it. Where
 * the screen has no buttons it writes nothing.
 */
void MenuButtonsWrite(void)
{
    if (!controls_can_change()) {
        return;
    }
    for (unsigned command = 0; command < COMMANDS_SHOWN; command++) {
        MenuPlace at = letter_place(command);

        menu_cells[at] = MenuButtonLetter(game.settings.buttons[command]);
        menu_cells[at + 1] = blank();
        menu_cells[at + 2] = blank();
    }
}

/*
 * @routine C2:C5C7 MenuButtonsWriteChange
 * WHAT IT DOES: Shows what a change of buttons would do: behind each command whose button is another one stand an arrow
 * and the new one, and always behind the command under the hand.
 */
static void MenuButtonsWriteChange(u8 under_hand)
{
    enum { ARROW = 0x31 };

    for (unsigned command = 0; command < COMMANDS_SHOWN; command++) {
        MenuPlace at = letter_place(command);
        bool changed = command == under_hand || new_layout[command] != game.settings.own_layout[command];

        menu_cells[at + 1] = changed ? menu_cell(ARROW, 0) : blank();
        menu_cells[at + 2] = changed ? MenuButtonLetter(new_layout[command]) : blank();
    }
}

/*
 * @routine C2:C54F MenuButtonsShow
 * @routine C2:C555 MenuButtonsPutInForce
 * WHAT IT DOES: Makes the game use the standard buttons, or the player's own if that is set, and shows them.
 */
void MenuButtonsShow(void)
{
    Settings *settings = &game.settings;

    memcpy(settings->buttons, settings->own_buttons ? settings->own_layout : first_layout, sizeof settings->buttons);
    MenuButtonsWrite();
}

/*
 * @routine C2:C23A MenuButtonsSet
 * @routine C2:C26C MenuButtonsSwap
 * WHAT IT DOES: Sets a command's button and takes it from the commands that may not share it.
 * HOW: For each command a list has the others it must differ from. One of them that has the button gets the one this
 * command had in the layout that is in force; which one that was is handed back, or `other` as it came.
 */
static u8 MenuButtonsSet(u8 command, u8 button, u8 other)
{
#define RIVAL(action) (1 << (action))
    static const u8 rivals[PAD_ACTIONS] = {
        [BUTTON_FOR_CONFIRM] = 0xFF & ~RIVAL(BUTTON_FOR_CONFIRM),
        [BUTTON_FOR_CANCEL] = 0xFF & ~(RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_DASH)),
        [BUTTON_FOR_MENU] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_DASH)
                          | RIVAL(BUTTON_FOR_MAP) | RIVAL(BUTTON_FOR_WARP),
        [BUTTON_FOR_DASH] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_MENU) | RIVAL(BUTTON_FOR_WARP),
        [BUTTON_FOR_MAP] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_MENU)
                         | RIVAL(BUTTON_FOR_WARP),
        [BUTTON_FOR_WARP] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_MENU)
                          | RIVAL(BUTTON_FOR_DASH) | RIVAL(BUTTON_FOR_MAP),
        [BUTTON_FOR_PAGE_UP] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_PAGE_DOWN),
        [BUTTON_FOR_PAGE_DOWN] = RIVAL(BUTTON_FOR_CONFIRM) | RIVAL(BUTTON_FOR_CANCEL) | RIVAL(BUTTON_FOR_PAGE_UP)
    };
#undef RIVAL
    u8 old = game.settings.buttons[command];

    new_layout[command] = button;
    for (int n = PAD_ACTIONS - 1; n >= 0; n--) {
        if ((rivals[command] >> n & 1) != 0 && new_layout[n] == button) {
            new_layout[n] = old;
            other = (u8)n;
        }
    }
    return other;
}

/*
 * @routine C2:C286 MenuButtonsShoulders
 * WHAT IT DOES: Settles which commands have the two shoulder buttons after a change.
 * HOW: The last two commands of the layout each have one of them. They are swapped back where they came to stand the
 * other way round, and set anew unless one of the first two commands has taken the button.
 */
static void MenuButtonsShoulders(void)
{
    u8 taken = new_layout[BUTTON_FOR_CONFIRM] | new_layout[BUTTON_FOR_CANCEL];
    u8 *up = &new_layout[BUTTON_FOR_PAGE_UP], *down = &new_layout[BUTTON_FOR_PAGE_DOWN];

    if (*down == LAYOUT_R) {
        *down = *up;
    }
    if ((taken & LAYOUT_R) == 0) {
        *up = LAYOUT_R;
    }
    if (*up == LAYOUT_L) {
        *up = *down;
    }
    if ((taken & LAYOUT_L) == 0) {
        *down = LAYOUT_L;
    }
}

/*
 * @routine C2:C20F MenuButtonsGive
 * WHAT IT DOES: Gives a button to the command under the hand and swaps it with the command that had it.
 * HOW: Starts from the layout as it was kept last. What the swap does to the second command is worked out the same way,
 * then the two shoulder buttons are put right and the change is shown.
 */
static void MenuButtonsGive(u8 command, u8 button)
{
    u8 other;

    memcpy(new_layout, game.settings.own_layout, sizeof new_layout);
    other = MenuButtonsSet(command, button, BUTTON_FOR_CONFIRM);
    (void)MenuButtonsSet(other, new_layout[other], other);
    MenuButtonsShoulders();
    MenuButtonsWriteChange(command);
}

/* The button that comes behind another when the player goes through them. */
static u8 next_button(u8 button)
{
    static const u8 round[] = {
        LAYOUT_A, LAYOUT_B, LAYOUT_X, LAYOUT_Y, LAYOUT_R, LAYOUT_L, LAYOUT_SELECT
    };

    for (unsigned n = 0; n < COUNT(round); n++) {
        if ((round[n] & button) != 0) {
            return round[(n + 1) % COUNT(round)];
        }
    }
    return 0;
}

/*
 * @routine C2:C183 MenuButtonsStep
 * WHAT IT DOES: While the player's own buttons are set: changes the button of the command under the hand.
 * HOW: Start takes the standard layout back. Up and down keep what was changed so far. Right goes through the seven
 * buttons, round from the last to the first, and the command that had the button gets the old one.
 */
void MenuButtonsStep(void)
{
    u8 command = menu_cursor - PLACE_FIRST_BUTTON;
    u8 button;

    if ((pad_new & BUTTON_START) != 0) {
        MenuCursorSound();
        memcpy(game.settings.own_layout, first_layout, sizeof game.settings.own_layout);
        memcpy(new_layout, first_layout, sizeof new_layout);
        MenuButtonsShow();
    } else if ((pressed_directions & (PRESSED_UP | PRESSED_DOWN)) != 0) {
        MenuCursorSound();
        memcpy(game.settings.own_layout, new_layout, sizeof game.settings.own_layout);
        MenuButtonsShow();
    }
    if (direction_number == GOES_RIGHT && command < COMMANDS_SHOWN) {
        button = next_button(new_layout[command]);
        if (button != 0) {
            MenuButtonsGive(command, button);
            MenuCursorSound();
        }
    }
    MenuShow(SHOW_LAYER_1_TEXT);
}
