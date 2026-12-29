/* equip_drawing.c: drawing the equipment screen: its panel, the characters' windows, and the values of the one that is
   shown. */
#include "menu/menu_gear.h"

u8 member_cursor, member_scroll, member_last_scroll;

enum { WINDOW_COLUMN = 2, WINDOW_ROW = 2, WINDOW_COLUMNS = 12 };        /* of the characters' windows */
enum { DULL_COLOURS = 64 };             /* the palettes from here on are the first ones at half their brightness */
enum { ALL_BUT_SHADING = 0x64 };        /* the lines of the panel; those of the screen have the shading too */

static void time_write(void)
{
    enum { COLUMN = 8, ROW = 22 };

    (void)MenuTimeWrite(menu_at(LAYER_1, COLUMN, ROW), &game.time);
}

/*
 * @routine C2:A051 MenuEquipShowPanel
 * WHAT IT DOES: Draws the equipment's panel: up to three characters and the values of the one under the hand.
 * HOW: How far the list can scroll is worked out, and row and scroll are cut to what there is. The windows, the
 * characters and the values follow, and at last a second set of colours at half brightness for the characters who are
 * not chosen.
 */
void MenuEquipShowPanel(void)
{
    enum { NUMBER_COLOURS = 36, COLOURS = 4 };

    member_last_scroll = members_shown_count > MEMBERS_IN_SIGHT ? members_shown_count - MEMBERS_IN_SIGHT : 0;
    if (member_scroll > member_last_scroll) {
        member_scroll = member_last_scroll;
    }
    if (member_cursor >= party_count) {
        member_cursor = party_count != 0 ? party_count - 1 : 0;
    }
    menu_cursor = member_cursor;

    MenuCommandsRun(LIST_EQUIP_PANEL);
    MenuShiftColumns(SHIFTS_SECOND, false, WINDOW_COLUMN, WINDOW_COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    MenuShiftColumns(SHIFTS_THIRD, false, WINDOW_COLUMN, WINDOW_COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    MenuShow(SHOW_LAYER_3_BOTTOM);
    MenuDrawMembers();
    MenuBuildWindowShading();
    MenuShowMemberValues();
    menu_lines_on = ALL_BUT_SHADING;
    MenuColours(NUMBER_COLOURS, menu_letter_colours, COLOURS);
    MenuMarkMember();
    MenuHalveColours(DULL_COLOURS);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:A0E7 MenuHalveColours
 * WHAT IT DOES: Makes a copy of the first 24 colours at half brightness.
 */
void MenuHalveColours(unsigned first)
{
    enum { COLOURS = 24 };

    for (unsigned n = 0; n < COLOURS; n++) {
        picture.colours[first + n] = half_as_bright(picture.colours[n]);
    }
}

enum { HELP_COLOURS = 112 };            /* of the help's letters in front of the screen */

/*
 * @routine C2:A101 MenuEquipReturnToPanel
 * WHAT IT DOES: Makes the equipment's panel out of its screen when that is left.
 * HOW: The colours are those of the first screen again, and a bag that was hidden comes back.
 */
void MenuEquipReturnToPanel(void)
{
    enum { COLOURS = 8 };

    MenuColours(HELP_COLOURS, menu_first_colours + HELP_COLOURS, COLOURS);
    MenuShowBagAgain();
    menu_lines_on = ALL_BUT_SHADING;
}

/* The characters' places of the hand: as many as there are to be seen, the last leading round to the first or on. */
static void hand_on_members(void)
{
    u8 last;

    hand_place_count = members_shown_count < MEMBERS_IN_SIGHT ? members_shown_count : MEMBERS_IN_SIGHT;
    if (hand_place_count == 0) {
        hand_place_count = 1;
    }
    last = hand_place_count - 1;
    hand_places[last].down = last | HAND_EDGE;
}

/*
 * @routine C2:A11A MenuEquipOpen
 * WHAT IT DOES: Opens the equipment screen out of its panel.
 * HOW: The bag is hidden if the story wants it. The second half of the first layer's page is cleared, the windows are
 * drawn, and the hand and the arrows of the list come onto the screen.
 */
void MenuEquipOpen(void)
{
    enum { COLOURS = 4, LOWER_ROW = 32 };

    MenuHideBag();
    MenuFill(menu_at(LAYER_1, 0, LOWER_ROW), LOWER_ROW * MENU_ROW, (Cell){ 0 });
    MenuColours(HELP_COLOURS, menu_low_colours, COLOURS);
    MenuColours(HELP_COLOURS + COLOURS, menu_low_colours, COLOURS);
    MenuCommandsRun(LIST_EQUIP_SCREEN);
    hand_on_members();
    help_text_anew = true;
    menu_cursor = member_cursor;
    member_row = member_cursor + member_scroll;
    MenuCursorShow();
    MenuMemberScrollBar();
    menu_lines_on = ALL_BUT_SHADING | 1 << LINES_SHADING;
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuShow(SHOW_LAYER_3_SCREEN);
}

/*
 * @routine C2:A2CD MenuEquipBackToMembers
 * WHAT IT DOES: Goes back from the four places to choosing a character.
 * HOW: What he wears is written as it is now, the windows for the first step and the arrows of the list come back, and
 * the columns stand still.
 */
void MenuEquipBackToMembers(void)
{
    enum { WORN_ROW = 10 };

    menu_cursor = member_cursor;
    member_row = member_cursor + member_scroll;
    (void)MenuCopyChosenMember();
    MenuDrawWorn(menu_at(LAYER_1, 17, WORN_ROW));
    MenuCommandsRun(LIST_EQUIP_BACK);
    hand_on_members();
    help_text_anew = true;
    MenuMemberScrollBar();
    menu_lines[6].runs = slide_table;
    MenuShiftColumns(SHIFTS_SECOND, false, WINDOW_COLUMN, WINDOW_COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    MenuMarkMember();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_3_SCREEN);
}

/*
 * @routine C2:A170 MenuMemberScrollBar
 * WHAT IT DOES: Starts the arrows beside the characters if there are more than three.
 * HOW: They have twelve positions for each place the list can scroll, for the twelve steps of a glide.
 */
void MenuMemberScrollBar(void)
{
    enum { STEPS = 12, BAR_LINES = 0x7400, BAR_COLUMN = 0x68, BAR_LINE = 0x12 };

    if (member_last_scroll == 0) {
        MenuTasksStop(SLOT_BIT(SLOT_BAR));
        return;
    }
    scroll_bar_end = member_last_scroll * STEPS;
    scroll_bar_step = BAR_LINES / scroll_bar_end;
    scroll_bar_column = BAR_COLUMN;
    scroll_bar_line = BAR_LINE;
    scroll_bar_position = member_scroll * STEPS;
    MenuStartScrollBar();
}

/*
 * @routine C2:A1B2 MenuDrawMembers
 * @routine C2:A1E9 MenuDrawEmptyWindow
 * WHAT IT DOES: Writes into the windows of the characters on the screen, from the first one the list shows. A row with
 * nobody gets blanks.
 */
void MenuDrawMembers(void)
{
    for (unsigned n = 0; n < MEMBERS_IN_SIGHT; n++) {
        MenuPlace at = menu_at(LAYER_1, 0, (int)(n * MEMBER_ROWS));

        member_row = (u8)(member_scroll + n);
        if (n != 0 && member_row >= members_shown_count) {
            return;
        }
        if (MenuCopyChosenMember()) {
            MenuDrawMemberWindow(at);
        } else {
            menu_base = at;
            MenuCommandsRun(LIST_EMPTY_WINDOW);
        }
    }
}

/*
 * @routine C2:A1EF MenuNameAndColour
 * WHAT IT DOES: Chooses the sign of a character's weapon, and the colour of his hit points: another one if he has no
 * more than the few that are kept for him. His name is there since his record was copied.
 */
void MenuNameAndColour(void)
{
    enum { FEW = LOOK_FIRST_PALETTE, FIRST_WEAPON = 0x20 };

    text_sign = menu_cell((u16)(FIRST_WEAPON + member_copy.number % CHARACTERS), 0);
    hit_points_look = low_hit_points[member_copy.number % CHARACTERS] >= member_copy.hp ? FEW : 0;
}

/*
 * @routine C2:A216 MenuDrawMemberWindow
 * WHAT IT DOES: Writes a character's name and points into a window.
 */
void MenuDrawMemberWindow(MenuPlace at)
{
    MenuNameAndColour();
    menu_base = at;
    MenuCommandsRun(LIST_MEMBER_WINDOW);
}

/*
 * @routine C2:A21F MenuShowMember
 * WHAT IT DOES: Shows another character on the equipment screen: his values, and his window at the first place.
 */
void MenuShowMember(void)
{
    MenuShowMemberValues();
    MenuDrawMemberWindow(menu_at(LAYER_1, 0, 0));
}

/*
 * @routine C2:A273 MenuDrawElement
 * WHAT IT DOES: Draws the picture of a character's kind of magic beside his face. Who has none gets no picture.
 */
static void MenuDrawElement(void)
{
    enum { COLUMN = 22, ROW = 3, ROWS = 2, NONE = 0xFF };
    static const u8 pictures[CHARACTERS] = { 0, 2, 3, NONE, 2, NONE, 1 };
    MenuPlace at = menu_at(LAYER_1, COLUMN, ROW);
    u8 columns = 6, colours = 16;
    u8 which = pictures[member_copy.number % CHARACTERS];
    const ElementPicture *shown;

    if (which == NONE) {
        MenuFillBox(at, columns, ROWS, (Cell){ 0 });
        return;
    }
    shown = &menu_element_pictures[which];
    for (unsigned n = 0; n < (unsigned)columns * ROWS; n++) {
        menu_cells[at + n / columns * MENU_ROW + n % columns] = menu_cell((u16)(shown->tile + n), shown->look);
    }
    MenuColours(96, &menu_element_colours[which * colours], colours);
}

/*
 * @routine C2:A22F MenuShowMemberValues
 * WHAT IT DOES: Shows the values of the character under the hand, what he wears, his face and his kind of magic. The
 * values are worked out again.
 */
void MenuShowMemberValues(void)
{
    enum { FACE_COLUMN = 15, FACE_ROW = 3, FACE_PALETTE = 3, WORN_ROW = 10 };

    time_write();
    member_row = member_cursor + member_scroll;
    (void)MenuCopyChosenMember();
    MenuUpdateMemberValues();
    MenuCommandsRun(LIST_EQUIP_VALUES);
    MenuDrawWorn(menu_at(LAYER_1, 17, WORN_ROW));
    MenuFaceShow(menu_at(LAYER_1, FACE_COLUMN, FACE_ROW), member_copy.number, FACE_PALETTE);
    MenuDrawElement();
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:9E76 MenuMarkMember
 * @routine C2:9EB0 MenuColourWindow
 * WHAT IT DOES: Shows the chosen one of the three windows bright and the others dull, frames and letters alike.
 */
void MenuMarkMember(void)
{
    enum { DULL = 4 * LOOK_FIRST_PALETTE };

    for (unsigned n = 0; n < MEMBERS_IN_SIGHT; n++) {
        int row = (int)(WINDOW_ROW + n * MEMBER_ROWS);
        u8 look = n == member_cursor ? 0 : DULL;

        MenuTextRowsColour(menu_at(LAYER_1, WINDOW_COLUMN, row), WINDOW_COLUMNS, MEMBER_ROWS, look);
        MenuTextRowsColour(menu_at(LAYER_2, WINDOW_COLUMN, row), WINDOW_COLUMNS, MEMBER_ROWS, look);
    }
    MenuShow(SHOW_LAYER_2_SCREEN);
}
