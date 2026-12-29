/* name_entry.c: entering a character's name: the letters on the screen and the hand among them, the name as it grows,
   and the test of the finished one. A name can be typed too (input/typing.h). */
#include <string.h>

#include "data/touch_texts.h"
#include "input/typing.h"
#include "menu/menu_core.h"
#include "menu/menu_gear.h"
#include "menu/menu_party.h"

u8 name_letter_column, name_letter_row;
u8 name_length;

enum { LETTERS_MOST = NAME_LETTERS - 1 };       /* the last of a name's places is its end */
enum { STEP_LETTERS = 1, STEP_MODE = 2 };
/* The sprites of this screen: the marks at the place of the next letter, and the hand behind the notice. */
enum { MARK_ABOVE, MARK_BELOW, HAND_BEHIND_NOTICE };
/* What changes from line to line: the shading, and with it which layers are seen, the mode and the letters' place. */
enum { LINES_OF_LETTERS = 0x1D, LINES_NOTICE_PLACE = 5, LINES_NOTICE_LAYERS = 6,
       LINES_WITH_NOTICE = LINES_OF_LETTERS | 1 << LINES_NOTICE_PLACE | 1 << LINES_NOTICE_LAYERS };

/* ---- the hand among the letters ---- */

static void hand_on_letter(void)
{
    hand_places[0].x = (u8)name_letter_x(name_letter_column);
    hand_places[0].y = (u8)name_letter_y(name_letter_row);
}

/*
 * @routine C2:E2A0 MenuNameUp
 * @routine C2:E2AA MenuNameDown
 * @routine C2:E2B4 MenuNameSetRow
 * WHAT IT DOES: Moves the hand a row up or down among the letters, round from the last to the first.
 */
static void move_row(int way)
{
    name_letter_row = (u8)((name_letter_row + NAME_LETTER_ROWS + way) % NAME_LETTER_ROWS);
}

/*
 * @routine C2:E2CC MenuNameLeft
 * @routine C2:E2D6 MenuNameRight
 * @routine C2:E2E0 MenuNameSetColumn
 * WHAT IT DOES: Moves the hand a letter to the left or the right, round from one end of the row to the other.
 */
static void move_column(int way)
{
    u8 columns = name_letter_columns();

    name_letter_column = (u8)((name_letter_column + columns + way) % columns);
}

/*
 * @routine C2:E267 MenuNameMove
 * WHAT IT DOES: Moves the hand among the letters as the pad says.
 */
static void MenuNameMove(void)
{
    u8 column = name_letter_column, row = name_letter_row;

    switch (direction_number) {
    case GOES_LEFT: move_column(-1); break;
    case GOES_RIGHT: move_column(1); break;
    case GOES_UP: move_row(-1); break;
    case GOES_DOWN: move_row(1); break;
    default: break;
    }
    if (column != name_letter_column || row != name_letter_row) {
        MenuCursorSound();
    }
}

/* ---- the name as it grows ---- */

/*
 * @routine C2:E34A MenuNameMark
 * WHAT IT DOES: Shows the name, and two marks, above and below, where its next letter goes.
 */
static void MenuNameMark(void)
{
    enum { X = 0x9C, ABOVE_Y = 0x16, BELOW_Y = 0x2E, LETTER_DOTS = 8 };
    int at = name_length < LETTERS_MOST ? name_length : LETTERS_MOST - 1;

    MenuCommandsRun(LIST_NAME_ENTERED);
    MenuSpriteShow(MARK_ABOVE, X + at * LETTER_DOTS, ABOVE_Y, SPRITE_TILE_ARROW, LOOK_VFLIP);
    MenuSpriteShow(MARK_BELOW, X + at * LETTER_DOTS, BELOW_Y, SPRITE_TILE_ARROW, 0);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:E316 MenuNameEnter
 * WHAT IT DOES: Puts a letter behind the name. With five letters there already the last one is written over.
 */
static void MenuNameEnter(u8 letter)
{
    if (name_length >= LETTERS_MOST) {
        name_length = LETTERS_MOST - 1;
    }
    text_entered_name[name_length++] = letter;
}

static u8 letter_under_hand(void)
{
    unsigned columns = name_letter_columns();

    return menu_name_letters[name_letter_row * columns + name_letter_column];
}

static void take_letter_away(void)
{
    if (name_length != 0) {
        text_entered_name[--name_length] = LETTER_BLANK;
        MenuCursorSound();
    }
}

/*
 * @routine C2:E2F4 MenuNameButtons
 * WHAT IT DOES: Enters the letter under the hand, or takes the last one away.
 */
static void MenuNameButtons(void)
{
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        MenuNameEnter(letter_under_hand());
        MenuCursorSound();
    } else if ((menu_buttons & MENU_CANCEL) != 0) {
        take_letter_away();
    }
}

/* ---- what is typed ---- */

/* The number of a letter or a sign that was typed; LETTER_BLANK when no name can have it. The signs without a key are
   the opening and closing quotation marks and the number sign. */
static u8 letter_typed(char typed)
{
    enum { CAPITALS = 0xA0, SMALL = 0xBA, FIGURES = 0xD4 };
    static const struct { char sign; u8 letter; } signs[] = {
        { '!', 0xDE }, { '?', 0xDF }, { '/', 0xE0 }, { ':', 0xE3 }, { '&', 0xE4 }, { '(', 0xE5 }, { ')', 0xE6 },
        { '\'', 0xE7 }, { '.', 0xE8 }, { ',', 0xE9 }, { '=', 0xEA }, { '-', 0xEB }, { '+', 0xEC }, { '%', 0xED }
    };

    if (typed >= 'A' && typed <= 'Z') {
        return (u8)(CAPITALS + typed - 'A');
    }
    if (typed >= 'a' && typed <= 'z') {
        return (u8)(SMALL + typed - 'a');
    }
    if (typed >= '0' && typed <= '9') {
        return (u8)(FIGURES + typed - '0');
    }
    for (unsigned n = 0; n < COUNT(signs); n++) {
        if (signs[n].sign == typed) {
            return signs[n].letter;
        }
    }
    return LETTER_BLANK;
}

/* Everything that has been typed since the last frame. The first letter takes the whole old name's place, where one
   chosen with the hand takes only that of the old one's first letter. True: the name is to be finished. */
static bool take_typing(void)
{
    char typed;

    while ((typed = typing_next()) != 0) {
        u8 letter = letter_typed(typed);

        if (typed == TYPED_DONE) {
            return true;
        }
        if (typed == TYPED_ERASE) {
            take_letter_away();
        } else if (letter != LETTER_BLANK) {
            if (name_length == 0) {
                memset(text_entered_name, LETTER_BLANK, LETTERS_MOST);
            }
            MenuNameEnter(letter);
            MenuCursorSound();
        }
    }
    return false;
}

/* ---- the finished name ---- */

/*
 * @routine C2:E390 MenuNameTrim
 * WHAT IT DOES: Copies the name without the blanks at its beginning and its end; those inside it stay. What was taken
 * away counts as a blank.
 */
static void MenuNameTrim(u8 *name)
{
    const u8 blank = 0xEF;
    unsigned length = 0;

    memset(name, 0, NAME_LETTERS);
    for (unsigned n = 0; n < LETTERS_MOST && text_entered_name[n] != 0; n++) {
        u8 letter = text_entered_name[n] == LETTER_BLANK ? blank : text_entered_name[n];

        if (length != 0 || letter != blank) {
            name[length++] = letter;
        }
    }
    while (length != 0 && name[length - 1] == blank) {
        name[--length] = 0;
    }
}

/*
 * @routine C2:E3E0 MenuNameTaken
 * WHAT IT DOES: Says whether one of the others has the name already.
 */
static bool MenuNameTaken(const u8 *name)
{
    for (unsigned of = 0; of < COUNT(game.names); of++) {
        unsigned n = 0;

        while (n < LETTERS_MOST && name[n] == game.names[of][n] && name[n] != 0) {
            n++;
        }
        if (of != member_row && (n == LETTERS_MOST || name[n] == game.names[of][n])) {
            return true;
        }
    }
    return false;
}

/*
 * @routine C2:E363 MenuNameFinish
 * WHAT IT DOES: Gives the character the name that was entered and leaves. One that is all blanks is refused, and so is
 * one that somebody else has, with the sound for no; the character then keeps the old one.
 */
static void MenuNameFinish(void)
{
    u8 name[NAME_LETTERS];

    MenuNameTrim(name);
    if (name[0] == 0) {
        return;
    }
    if (MenuNameTaken(name)) {
        MenuSoundOne();
        return;
    }
    memcpy(game.names[member_row], name, NAME_LETTERS);
    menu_screen = SCREEN_LEAVE;
    menu_step = 0;
}

/* ---- drawing ---- */

/*
 * @routine C2:E545 MenuNameMakeTable
 * @routine C2:E54A MenuNameMakePage
 * WHAT IT DOES: Writes the letters that a name can have, each two columns and two rows from the next.
 */
static void write_letters(void)
{
    enum { FIRST_ROW = 11, APART = 2 };
    const u8 *letter = menu_name_letters;

    letter_look = 0;
    for (int row = 0; row < NAME_LETTER_ROWS; row++) {
        MenuPlace at = menu_at(LAYER_1, 6, FIRST_ROW + row * APART);

        for (unsigned column = 0; column < name_letter_columns(); column++) {
            at = MenuLetterWrite(at, *letter++, NO_LIMIT);
            at = MenuLetterWrite(at, LETTER_BLANK, NO_LIMIT);
        }
    }
}

/* The two lines of the notice that says how to enter a name. */
static void write_notice(void)
{
    enum { COLUMN = 5, ROW = 11, LINE_ROWS = 2, WIDTH = 24, MARGIN = 1 };
    const u8 look = LOOK_IN_FRONT | 4 * LOOK_FIRST_PALETTE;
    MenuPlace first = menu_at(LAYER_3, COLUMN, ROW), second = first + LINE_ROWS * MENU_ROW;
    u16 how = NOTICE_NAME;        /* it names the button, or for a finger the tick */
    const BlockSet *how_texts = touch_text(&menu_notices, &how);

    (void)MenuTextDraw(&menu_front_tiles, FRONT_NOTICE, 2, how_texts, (u8)how);
    (void)MenuTextTilesPlace(first, FRONT_NOTICE, WIDTH, look);
    (void)MenuTextTilesPlace(second, FRONT_NOTICE + HELP_TILES + MARGIN, WIDTH, look);
}

/* Below the notice the lines show the layers that they show without it. */
static void layers_below_notice(void)
{
    enum { ABOVE_AND_NOTICE = 2, LETTER_LINES = 64, LAST_LINES = 16 };
    static const RunList below = {
        .count = 2,
        .run = { { .lines = LETTER_LINES, .value = { SHOW_1 | SHOW_2 | SHOW_SPRITES } },
                 { .lines = LAST_LINES, .value = { SHOW_2 | SHOW_SPRITES } } }
    };

    MenuLinesPut(LINES_NOTICE_LAYERS, ABOVE_AND_NOTICE, &below, below.count);
}

/* While the notice lies over the letters the hand is behind it. */
static void hand_behind_notice(void)
{
    cursor_hidden = true;
    MenuSpriteShow(HAND_BEHIND_NOTICE, hand_places[0].x, hand_places[0].y, SPRITE_TILE_HAND, 0);
}

/*
 * @routine C2:E40E MenuNameDraw
 * WHAT IT DOES: Draws the screen for a name: the letters, the character's face, the name as it is, and the marks where
 * the next letter goes. The first time in a game the notice that says what to do lies over it until a button is
 * pressed.
 */
static void MenuNameDraw(void)
{
    enum { FACE_COLUMN = 11, FACE_ROW = 2, FACE_PALETTE = 5, STANDS_STILL = 0x1F0, LETTERS_SCROLL = 3 };

    menu_cursor = 0;
    name_length = 0;
    name_letter_column = name_letter_row = 0;
    MenuCommandsRun(LIST_NAME);
    layers_below_notice();
    write_letters();
    picture.layer[LAYER_1].scroll_y = LETTERS_SCROLL;
    hand_on_letter();
    picture.layer[LAYER_3].scroll_y = STANDS_STILL;
    MenuShiftColumns(SHIFTS_THIRD, false, 0, SCREEN_COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    MenuFaceShow(menu_at(LAYER_1, FACE_COLUMN, FACE_ROW), member_row, FACE_PALETTE);
    memcpy(text_entered_name, game.names[member_row], NAME_LETTERS);
    MenuBuildWindowShading();
    write_notice();
    MenuShow(SHOW_LAYER_1);
    MenuShow(SHOW_LAYER_2);
    MenuShow(SHOW_LAYER_3_TITLE);
    MenuShow(SHOW_LAYER_3_SCREEN);
    MenuNameMark();
    menu_lines_on = LINES_OF_LETTERS;
    if (!game.begun) {
        scroll_bar_off = true;
        menu_lines_on = LINES_WITH_NOTICE;
        hand_behind_notice();
    }
    game.begun = true;
}

/* ---- the steps ---- */

/*
 * @routine C2:E201 MenuNameShow
 * WHAT IT DOES: Draws the screen for a name and has it come up out of the dark. From the choice of the battle mode the
 * next step is the notice, else the letters.
 */
Flow MenuNameShow(void)
{
    MenuNameDraw();
    menu_step++;
    MenuStartFadeIn();
    return FLOW_DONE;
}

/*
 * @routine C2:E1ED MenuNameStart
 * WHAT IT DOES: Step 0 of the screen for a name. At the beginning of a new game, which gives its first character a
 * name, the battle mode is chosen before.
 */
Flow MenuNameStart(void)
{
    if (!game.begun && member_row == 0) {
        MenuModeDraw();
        menu_step = STEP_MODE;
        MenuStartFadeIn();
        return FLOW_DONE;
    }
    game.begun = true;
    return MenuNameShow();
}

/*
 * @routine C2:E209 MenuNameNoticeStep
 * WHAT IT DOES: The step in which the notice is read: any button takes it away, and the name can be entered.
 */
Flow MenuNameNoticeStep(void)
{
    MenuReadButtons();
    if (menu_buttons == 0 && pad_new == 0) {
        hand_behind_notice();
        return FLOW_DONE;
    }
    MenuCursorSound();
    picture.sprites[HAND_BEHIND_NOTICE].shown = false;
    menu_lines_on = LINES_OF_LETTERS;
    scroll_bar_off = false;
    menu_step = STEP_LETTERS;
    return FLOW_DONE;
}

/*
 * @routine C2:E21E MenuNameStep
 * WHAT IT DOES: The step in which the name is entered, letter by letter or typed. Start, or the end of what is typed,
 * finishes it.
 */
Flow MenuNameStep(void)
{
    bool finished;

    leave_button_held = false;          /* nobody leaves without a name: it would take the letters away */
    MenuReadButtons();
    MenuNameMove();
    hand_on_letter();
    MenuNameButtons();
    finished = take_typing() || (pad_new & BUTTON_START) != 0;
    MenuNameMark();
    if (finished) {
        MenuNameFinish();
    }
    return FLOW_DONE;
}
