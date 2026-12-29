/* item_list.c: the bag's list on the item screen: moving the hand in it, turning and gliding it, and writing its
   rows. */
#include "menu/menu_items.h"

u8 bag_cursor, bag_scroll, item_chosen, item_place;

enum {
    FIRST_ROW = 5, ROWS_APART = 2,      /* where the rows stand on the page; the one that comes in is behind the last */
    LINES_OF_LIST = 3, FIRST_RUN = 2,   /* which of the screen's lines show them */
    ROW_LINES = 12
};

/* ---- writing ---- */

/*
 * @routine C2:B04B MenuItemListWrite
 * @routine C2:AE75 MenuItemListDrawPlace
 * WHAT IT DOES: Writes the thing at one place of the bag with its count and what kind of thing it is. What
 * can be used in the menus is in another colour. An empty place gets blanks. Hands back the place behind it.
 */
static MenuPlace MenuItemListWrite(MenuPlace at, unsigned place)
{
    enum { USABLE_LOOK = 2 * LOOK_FIRST_PALETTE, COUNT_SIGN = 0x2D, KIND_LETTERS = 9 };
    u8 item = game.bag_items[place % BAG_PLACES];

    if (item == 0 || item >= ITEMS) {
        for (unsigned n = 24; n != 0; n--) {
            at = MenuLetterWrite(at, LETTER_BLANK, 0);
        }
        return at;
    }
    if (item_usable_here(item)) {
        letter_look |= USABLE_LOOK;
    }
    at = MenuItemNameWrite(at, item);
    menu_cells[at++] = menu_letter_cell(COUNT_SIGN, letter_look);
    at = MenuNumberWrite(at, game.bag_counts[place % BAG_PLACES], NUMBER_DIGITS(2));
    at++;
    MenuFill(at, KIND_LETTERS, (Cell){ 0 });
    return MenuTextWrite(at, block(&menu_item_kinds, item).at, KIND_LETTERS);
}

/*
 * @routine C2:AE65 MenuItemListDrawRow
 * WHAT IT DOES: Writes one row of the list, counted from the first that is seen, into a row of the page counted the
 * same way.
 */
static void MenuItemListDrawRow(unsigned row, unsigned page_row)
{
    enum { GAP = 2 };
    unsigned place = (bag_scroll + row) * bag_places_a_row();
    MenuPlace at = menu_at(LAYER_1, 5, (int)(FIRST_ROW + page_row * ROWS_APART));

    for (unsigned n = 0; n < bag_places_a_row(); n++) {
        at = MenuItemListWrite(at, place + n) + GAP;
    }
}

/*
 * @routine C2:AE43 MenuItemListDraw
 * WHAT IT DOES: Writes the ten rows of the bag that are on the screen.
 */
void MenuItemListDraw(void)
{
    for (unsigned row = 0; row < BAG_ROWS_IN_SIGHT; row++) {
        MenuItemListDrawRow(row, row);
    }
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:AE20 MenuItemListRedrawRow
 * WHAT IT DOES: Writes the row of the thing that is used again, after its count has changed.
 */
void MenuItemListRedrawRow(void)
{
    unsigned row = bag_cursor / bag_places_a_row();

    MenuItemListDrawRow(row, row);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/* ---- the hand ---- */

/*
 * @routine C2:AC5C MenuItemListKeepCursor
 * WHAT IT DOES: Keeps the hand's place in the list for the next time. A sound if it has moved.
 */
static void MenuItemListKeepCursor(void)
{
    bag_cursor = menu_cursor;
    if (menu_cursor != cursor_before) {
        MenuCursorSound();
    }
}

/*
 * @routine C2:AC59 MenuItemListShow
 * @routine C2:AD2E MenuItemListHelp
 * WHAT IT DOES: Shows what the thing under the hand is, and keeps the hand's place.
 */
static void MenuItemListShow(void)
{
    item_place = (u8)(bag_scroll * bag_places_a_row() + menu_cursor);
    item_chosen = game.bag_items[item_place];
    MenuHelpShow(item_chosen);
    MenuItemListKeepCursor();
}

/* The hand wants to leave the list downwards. */
static bool goes_down(void)
{
    if ((pressed_directions & (PRESSED_DOWN | PRESSED_UP)) != 0) {
        return (pressed_directions & PRESSED_DOWN) != 0;
    }
    return menu_cursor / bag_places_a_row() != 0;
}

/*
 * @routine C2:AC6E MenuItemListScroll
 * WHAT IT DOES: Takes the list on by a row when the hand wants to leave it: gets the glide ready. False: the bag ends
 * here, and nothing happens.
 * HOW: The row that comes in is written behind the last one. Over the edge sideways the hand changes to the other
 * column. A second hand goes along with the list. While the list jumps from row to row the glide is over at once.
 */
static bool MenuItemListScroll(void)
{
    bool down = goes_down();

    if (down ? bag_scroll >= list_last_top : bag_scroll == 0) {
        return false;
    }
    if ((pressed_directions & (PRESSED_LEFT | PRESSED_RIGHT)) != 0) {
        menu_cursor ^= 1;
        cursor_before = menu_cursor;
    }
    pressed_directions = PRESSED_EDGE | (down ? PRESSED_DOWN : PRESSED_UP);
    list_slide.lines = LINES_OF_LIST;
    list_slide.first_run = FIRST_RUN;
    list_slide.rows = BAG_ROWS_IN_SIGHT;
    MenuListSlideStart();
    if (repeat_afresh) {
        list_slide.frames = 1;
    }
    bag_scroll += down ? 1 : -1;
    scroll_bar_position = bag_scroll;
    second_hand_shift = down ? ROW_LINES : -ROW_LINES;
    MenuItemListDrawRow(down ? BAG_ROWS_IN_SIGHT - 1 : 0, BAG_ROWS_IN_SIGHT);
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuCursorSound();
    return true;
}

/* A frame of the glide. False: the list has come to its place. The last frame is the one in which the hand is free
   again, so that a button that is held goes on without a break. */
static bool glide(void)
{
    list_slide.distance += list_slide.step;
    second_hand_shift -= list_slide.step;
    if (--list_slide.frames == 0) {
        return false;
    }
    MenuListSlideShow();
    return true;
}

/*
 * @routine C2:AC3A MenuItemListMove
 * WHAT IT DOES: Moves the hand in the bag's list, behind MenuReadButtons: by pages, by rows, and with the list at its
 * edges.
 */
Flow MenuItemListMove(void)
{
    enum { MOVE, GLIDE };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == MOVE) {
        u8 column = menu_cursor % bag_places_a_row();

        bool paged;

        list_top = bag_scroll;
        paged = MenuPageList();
        menu_cursor |= column;
        if (paged) {
            bag_scroll = list_top;
            MenuItemListDraw();
            MenuItemListKeepCursor();
            return flow_done();
        }
        if (!MenuListEdge() || !MenuItemListScroll()) {
            MenuItemListShow();
            return flow_done();
        }
        step->at = GLIDE;
    }
    if (glide()) {
        return flow_wait();
    }
    second_hand_shift = 0;
    MenuListSlideEnd();
    MenuItemListDraw();
    MenuItemListShow();
    return flow_done();
}
