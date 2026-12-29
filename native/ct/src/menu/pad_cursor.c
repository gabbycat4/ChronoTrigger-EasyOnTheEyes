/* pad_cursor.c: the menus' hand: its sprite, reading the pad into buttons and directions, and moving from place to
   place by a table; and lists that are longer than their window. */
#include "menu/menu_core.h"
#include "menu/menu_touch.h"

HandPlace hand_places[MENU_HANDS];
u8 hand_place_count;
u8 menu_cursor, cursor_before;
bool cursor_stays, cursor_hidden, cursor_mirrored;
u8 menu_buttons, pressed_directions, direction_number;
u8 list_top, list_rows_shown, list_last_top, list_first_cursor, list_last_cursor;
bool list_can_scroll;

/* ---- the sprites ---- */

void MenuSpriteShow(unsigned sprite, int x, int y, u16 tile, u8 look)
{
    enum { FRONT = 3, BEHIND_LETTERS = 2 };
    Cell as = menu_cell(tile, look);

    picture.sprites[sprite] = (Sprite){
        .x = (s16)x, .y = (s16)y, .tile = tile, .palette = as.palette, .priority = as.priority ? FRONT : BEHIND_LETTERS,
        .hflip = as.hflip, .vflip = as.vflip, .large = true, .shown = true
    };
}

static void hide_from(unsigned first)
{
    for (unsigned n = first; n < MENU_SPRITES; n++) {
        picture.sprites[n].shown = false;
    }
}

/*
 * @routine C2:984A MenuHideSprites
 * WHAT IT DOES: Takes all the menus' sprites off the screen.
 */
void MenuHideSprites(void)
{
    hide_from(0);
}

/*
 * @routine C2:E954 MenuCursorDraw
 * WHAT IT DOES: Draws the hand at its place, unless it is to be left out for this once.
 */
static void MenuCursorDraw(void)
{
    const HandPlace *place = &hand_places[menu_cursor % MENU_HANDS];
    bool hidden = cursor_hidden;

    cursor_hidden = false;
    if (!hidden) {
        MenuSpriteShow(SPRITE_HAND, place->x, place->y, SPRITE_TILE_HAND,
                       LOOK_IN_FRONT | (cursor_mirrored ? LOOK_HFLIP : 0));
    }
}

/*
 * @routine C2:E91B MenuSpriteTask
 * @routine C2:E92D MenuSpritesClear
 * WHAT IT DOES: Task: takes away, in each frame, the sprites that are shown anew in each, and draws the hand.
 */
Flow MenuSpriteTask(void)
{
    hide_from(SPRITES_CLEARED);
    MenuCursorDraw();
    return FLOW_WAITS;
}

/*
 * @routine C2:E923 MenuCursorShow
 * WHAT IT DOES: Draws the hand at once, and no other sprite.
 */
void MenuCursorShow(void)
{
    MenuHideSprites();
    cursor_mirrored = false;
    MenuCursorDraw();
}

/* ---- the pad ---- */

/*
 * @routine C2:EA36 MenuCursorUp
 * @routine C2:EA3B MenuCursorDown
 * @routine C2:EA40 MenuCursorLeft
 * @routine C2:EA45 MenuCursorRight
 * WHAT IT DOES: Where a direction leads from the hand's place, and whether that is over an edge (HAND_EDGE).
 */
static u8 way_from(const HandPlace *place, u8 direction)
{
    return direction == GOES_UP ? place->up : direction == GOES_DOWN ? place->down
         : direction == GOES_LEFT ? place->left : place->right;
}

/*
 * @routine C2:E9E2 MenuCursorMove
 * @routine C2:EA48 MenuCursorSet
 * WHAT IT DOES: Moves the hand when a direction is pressed, unless a screen keeps it where it is for this once.
 * HOW: The first direction in the order right, left, down, up counts. When the table says that the hand was pushed over
 * an edge, that is noted beside the directions.
 */
static void MenuCursorMove(void)
{
    enum { DIRECTIONS_SHIFT = 8, DIRECTIONS = PRESSED_RIGHT | PRESSED_LEFT | PRESSED_DOWN | PRESSED_UP };

    pressed_directions = pad_again >> DIRECTIONS_SHIFT & DIRECTIONS;
    if (pressed_directions == 0) {
        return;
    }
    direction_number = GOES_RIGHT;
    while ((pressed_directions >> direction_number & 1) == 0) {
        direction_number++;
    }
    if (!cursor_stays) {
        u8 to = way_from(&hand_places[menu_cursor % MENU_HANDS], direction_number);

        menu_cursor = to & (u8)~HAND_EDGE;
        if ((to & HAND_EDGE) != 0) {
            pressed_directions |= PRESSED_EDGE;
        }
    }
}

/*
 * @routine C2:E984 MenuReadButtons
 * WHAT IT DOES: Reads the player's wishes for a menu screen: moves the hand and says which buttons were pressed.
 * HOW: The player's own buttons say what confirms, leads back and changes the page. In the first frame of a new step no
 * button counts. A finger on the picture counts before the pad.
 */
void MenuReadButtons(void)
{
    static u8 step_before;
    bool new_step = menu_step != step_before;

    step_before = menu_step;
    cursor_before = menu_cursor;
    menu_buttons = 0;
    pressed_directions = 0;
    direction_number = GOES_NOWHERE;

    if (new_step || !MenuTouchHand()) {
        MenuCursorMove();
        if (!new_step) {
            menu_buttons = ((buttons.pressed & WORK_CONFIRM) != 0 ? MENU_CONFIRM : 0)
                         | ((buttons.pressed & WORK_CANCEL) != 0 ? MENU_CANCEL : 0)
                         | ((buttons.repeating & WORK_PAGE_UP) != 0 ? MENU_PAGE_UP : 0)
                         | ((buttons.repeating & WORK_PAGE_DOWN) != 0 ? MENU_PAGE_DOWN : 0);
        }
    }
    cursor_stays = false;
    if (leave_button_held) {
        menu_buttons |= MENU_CANCEL;
    }
}

/* ---- long lists ---- */

/*
 * @routine C2:EA53 MenuListEdge
 * WHAT IT DOES: Says whether a list has to go on because the hand was pushed against its edge.
 * HOW: A list that fits its window does not: there the hand goes round, and stays on the rows that exist. While Start
 * is held the list goes on without its movement.
 */
bool MenuListEdge(void)
{
    if (list_can_scroll) {
        if ((pad_now & BUTTON_START) != 0) {
            repeat_afresh = true;
        }
        return (pressed_directions & PRESSED_EDGE) != 0;
    }
    if ((pressed_directions & PRESSED_EDGE) != 0) {
        menu_cursor = (pressed_directions & PRESSED_DOWN) != 0 ? list_first_cursor : list_last_cursor;
    }
    if (menu_cursor > list_last_cursor) {
        menu_cursor = list_first_cursor;
    }
    return false;
}

/*
 * @routine C2:EA81 MenuListSize
 * WHAT IT DOES: Sets a list up by its length: how far it can scroll, where the hand's last place is, and how far the
 * arrows beside it move for a row.
 */
void MenuListSize(u8 rows_shown, u16 length, u16 bar_lines)
{
    u16 more = length > rows_shown ? length - rows_shown : 0;
    u16 seen = more != 0 ? rows_shown : length;

    list_rows_shown = rows_shown;
    list_last_cursor = (u8)(list_first_cursor + (seen != 0 ? seen - 1 : 0));
    list_can_scroll = more != 0;
    list_last_top = (u8)more;
    scroll_bar_end = (u8)more;
    scroll_bar_step = more != 0 ? bar_lines / more : 0;
}
