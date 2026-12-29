/* order_drawing.c: drawing the party's order: the windows and figures of the active members and of those who wait, and
   which of them can be moved. */
#include <string.h>

#include "menu/menu_core.h"
#include "menu/menu_gear.h"
#include "menu/menu_party.h"

enum { ROWS_IN_SIGHT = 4 };             /* of those who wait */
enum { FIRST_WAITING = 3, FIRST_ALONE = 9, PANELS = 12 };
enum { DULL_COLOURS = 64 };             /* the first palettes at half their brightness, for who has to stay */
enum { COLUMN_ALONE = 0x38 };           /* of the hand where only the active ones are shown */

/* Each panel's window on layer 1, by the cell its text is counted from, and where its figure stands. */
typedef struct Panel { u8 column, row; s16 x, y; } Panel;
static const Panel panels[PANELS] = {
    { 0, 0, 0x74, 0x38 }, { 0, 6, 0x74, 0x68 }, { 0, 12, 0x74, 0x98 },
    { 16, 0, 0x8C, 0x38 }, { 16, 6, 0x8C, 0x68 }, { 16, 12, 0x8C, 0x98 }, { 16, 18, 0x8C, 0xC8 },
    { 16, 30, 0x8C, 0x08 }, { 16, 54, 0x8C, 0xF8 },
    { 6, 0, 0xA8, 0x38 }, { 6, 6, 0xA8, 0x68 }, { 6, 12, 0xA8, 0x98 }
};

/* ---- who is where ---- */

static bool has_to_stay(u8 character)
{
    enum { FIRST_CHARACTER = 0x80 };

    return (game.story[STORY_MEMBERS_WHO_STAY] & FIRST_CHARACTER >> character) != 0;
}

/*
 * @routine C2:CD2B MenuOrderList
 * WHAT IT DOES: Makes the list of the places in the party: who can be moved, who has to stay, and where nobody is.
 * HOW: Of the active members those stay whom the story wants there. Those who wait follow without gaps and can always
 * be moved.
 */
void MenuOrderList(void)
{
    memset(order_places, ORDER_EMPTY, sizeof order_places);
    movable_active = 0;
    movable_reserve = 0;
    for (u8 place = 0, found = 0; place < PARTY; place++) {
        if (member_there(place)) {
            bool fixed = has_to_stay(game.march[place]);

            order_places[found++] = place | (fixed ? ORDER_FIXED : 0);
            movable_active += !fixed;
        }
    }
    for (u8 place = PARTY; !active_members_only && place < MARCHERS; place++) {
        if (member_there(place)) {
            order_places[PARTY + movable_reserve++] = place;
        }
    }
}

/* ---- windows and figures ---- */

static void place_figure(u8 character, const Panel *panel)
{
    MenuFigure *figure = &menu_figures[character];

    figure->there = true;
    figure->x = panel->x;
    figure->y = panel->y;
}

/*
 * @routine C2:CD9B MenuOrderDrawPanel
 * WHAT IT DOES: Writes what a member's window says and gives the member's figure its place. The next one is the next
 * member's.
 */
void MenuOrderDrawPanel(u8 panel)
{
    if (MenuCopyChosenMember()) {
        MenuDrawMemberWindow(menu_at(LAYER_1, panels[panel].column, panels[panel].row));
        place_figure(member_shown, &panels[panel]);
    }
    member_row++;
}

/*
 * @routine C2:CCDB MenuOrderDrawPanels
 * WHAT IT DOES: Draws the windows of up to four of those who wait, from the first row in sight on, then those of the
 * active members.
 */
static void MenuOrderDrawPanels(void)
{
    member_row = party_count + order_list_scroll;
    for (u8 n = 0; n < ROWS_IN_SIGHT && order_list_scroll + n < movable_reserve; n++) {
        MenuOrderDrawPanel(FIRST_WAITING + n);
    }
    member_row = 0;
    for (u8 n = 0; n < party_count; n++) {
        MenuOrderDrawPanel((active_members_only ? FIRST_ALONE : 0) + n);
    }
}

/*
 * @routine C2:CDE3 MenuOrderPlaceFigures
 * @routine C2:CE2A MenuOrderClearFigures
 * @routine C2:CE49 MenuOrderPlaceFigure
 * WHAT IT DOES: Puts the figures of all members shown at their places again, after an exchange or a glide, and takes
 * all others away.
 */
void MenuOrderPlaceFigures(void)
{
    for (unsigned slot = 0; slot < CHARACTERS; slot++) {
        menu_figures[slot].there = false;
        menu_figures[slot].hidden = false;
        menu_figures[slot].movement = 0;
    }
    for (u8 n = 0; n < party_count; n++) {
        place_figure(member_list[n], &panels[(active_members_only ? FIRST_ALONE : 0) + n]);
    }
    for (u8 n = 0; n < ROWS_IN_SIGHT && order_list_scroll + n < movable_reserve; n++) {
        place_figure(game.march[order_places[PARTY + order_list_scroll + n]], &panels[FIRST_WAITING + n]);
    }
}

/*
 * @routine C2:CC4F MenuOrderMarkFixed
 * WHAT IT DOES: Shows the active members who have to stay, and places with nobody, in darker colours: window, letters
 * and figure.
 */
static void MenuOrderMarkFixed(void)
{
    enum { FIRST_ROW = 2, COLUMN = 2, WIDTH = 14, ALONE_COLUMN = 8, ALONE_WIDTH = 16 };
    const u8 look = DULL_COLOURS / 16 * LOOK_FIRST_PALETTE;
    int column = active_members_only ? ALONE_COLUMN : COLUMN;
    u8 width = active_members_only ? ALONE_WIDTH : WIDTH;

    for (int place = 0; place < PARTY; place++) {
        int row = FIRST_ROW + place * MEMBER_ROWS;
        u8 of = order_places[place];

        if ((of & (ORDER_EMPTY | ORDER_FIXED)) == 0) {
            continue;
        }
        if ((of & ORDER_EMPTY) == 0) {
            MenuFigureLight(game.march[of & (u8)~ORDER_FIXED], true);
        }
        MenuTextRowsColour(menu_at(LAYER_1, column, row), width, MEMBER_ROWS, look);
        MenuTextRowsColour(menu_at(LAYER_2, column, row), width, MEMBER_ROWS, look);
    }
}

/* ---- the panel ---- */

/* The question under the active members: whom to replace, or that nobody can be. */
static void write_question(void)
{
    enum { COLUMN = 6, ROW = 21, LINE_ROWS = 2, LINES = 2, WIDTH = 8, MARGIN = 1 };

    (void)MenuTextDraw(&menu_tiles, TILES_QUESTION, LINES, &menu_notices,
                       things_taken_away ? NOTICE_CANNOT_BE_DONE : NOTICE_WHOM_TO_REPLACE);
    (void)MenuTextTilesPlace(menu_at(LAYER_1, COLUMN, ROW), TILES_QUESTION, WIDTH, 0);
    (void)MenuTextTilesPlace(menu_at(LAYER_1, COLUMN, ROW + LINE_ROWS), TILES_QUESTION + HELP_TILES + MARGIN, WIDTH, 0);
}

/*
 * @routine C2:CA67 MenuOrderDrawBoth
 * WHAT IT DOES: Draws the windows for the active members and those who wait, the question below, and the one who asks
 * it beside that.
 */
static void MenuOrderDrawBoth(void)
{
    enum { ASKS = 0x48, X = 0x20, Y = 0xCA };
    MenuFigure *asks = &menu_figures[FIGURE_SHOP];

    MenuCommandsRun(LIST_ORDER);
    write_question();
    asks->list = FIGURES_PERSONS;
    asks->number = ASKS;
    asks->x = X;
    asks->y = Y;
    MenuFigureLoad(FIGURE_SHOP);
}

/*
 * @routine C2:C9E5 MenuOrderDraw
 * @routine C2:CAE0 MenuOrderDrawActive
 * WHAT IT DOES: Draws the party's order, as the first screen's panel and for the exchange of members: all of them, or
 * the active ones alone.
 */
void MenuOrderDraw(void)
{
    enum { CHOICE_COLOURS = 96, SECOND_LETTERS = 32, LETTER_COLOURS = 4, COLOURS = 8 };

    MenuFiguresClear();
    if (active_members_only) {
        MenuCommandsRun(LIST_ACTIVE_ALONE);
    } else {
        MenuOrderDrawBoth();
    }
    MenuColours(CHOICE_COLOURS, menu_choice_colours[CHOICE_ORDER], COLOURS);
    MenuColours(SECOND_LETTERS, menu_second_letter_colours, LETTER_COLOURS);
    MenuFigureColours();
    MenuHalveColours(DULL_COLOURS);
    MenuOrderList();
    MenuOrderDrawPanels();
    MenuFiguresTaskStart();
    MenuOrderMarkFixed();
    MenuBuildWindowShading();
    menu_lines_on = 1u << LINES_SHADING;
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuShow(SHOW_LAYER_3_TITLE);
}

/*
 * @routine C2:CAE6 MenuOrderClose
 * WHAT IT DOES: Makes the panel out of the screen for the order: only the figures have to move again.
 */
void MenuOrderClose(void)
{
    menu_lines_on = 1u << LINES_SHADING;
    MenuFiguresTaskStart();
}

/* ---- the screen ---- */

/* The arrows beside those who wait: six positions for each row that the list can glide, for the steps of its glide. */
static void start_arrows(void)
{
    enum { COLUMN = 0xEC, LINE = 0x12, ALL_LINES = 0xA400 };

    if (movable_reserve <= ROWS_IN_SIGHT) {
        scroll_bar_end = 0;
        return;
    }
    scroll_bar_end = (movable_reserve - ROWS_IN_SIGHT) * MEMBER_ROWS;
    scroll_bar_position = order_list_scroll * MEMBER_ROWS;
    scroll_bar_column = COLUMN;
    scroll_bar_line = LINE;
    scroll_bar_step = ALL_LINES / scroll_bar_end;
    MenuStartScrollBar();
}

/*
 * @routine C2:CAF3 MenuOrderOpen
 * WHAT IT DOES: Gives the hand to the party's order: its places, the arrows of a list that is longer than its window,
 * and the first member who can be moved.
 */
void MenuOrderOpen(void)
{
    enum { TITLE_IN_SIGHT = 0x1F0 };

    MenuCommandsRun(LIST_ORDER_CHOOSE);
    MenuHideSprites();
    menu_lines_on = 1u << LINES_SHADING;
    picture.layer[LAYER_3].scroll_y = TITLE_IN_SIGHT;
    MenuFigureColours();
    MenuHalveColours(DULL_COLOURS);
    MenuOrderMarkFixed();
    if (active_members_only) {
        for (unsigned place = 0; place < PARTY; place++) {
            hand_places[place].x = COLUMN_ALONE;
        }
        hand_place_count = PARTY;
        menu_mix.window[0][0] = 0x40;
        menu_mix.window[0][1] = 0xBF;
    }
    start_arrows();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_3_TITLE);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuOrderSettle();
}
