/* equip_screen.c: the steps of the equipment screen: choosing a character, a place to wear something, and the thing to
   wear. */
#include "menu/menu_gear.h"
#include "menu/menu_party.h"

u8 member_before, place_and_member_before, equipment_place_before;

enum { STEP_MEMBERS = 1, STEP_PLACES };         /* of the screen */

/* ---- pages of a list ---- */

/*
 * @routine C2:93BF MenuPageList
 * WHAT IT DOES: Goes a whole page up or down in a list when one of the two page buttons is pressed. True: the list has
 * moved, and has to be drawn again.
 * HOW: Beyond the beginning or the end it stops there, and the hand goes to the first or the last row.
 */
bool MenuPageList(void)
{
    unsigned top = list_top;

    if ((menu_buttons & (MENU_PAGE_UP | MENU_PAGE_DOWN)) == 0) {
        return false;
    }
    if ((menu_buttons & MENU_PAGE_UP) != 0) {
        if (top >= list_rows_shown) {
            top -= list_rows_shown;
        } else {
            top = 0;
            menu_cursor = list_first_cursor;
        }
    } else {
        top += list_rows_shown;
        if (top >= list_last_top) {
            top = list_last_top;
            menu_cursor = list_last_cursor;
        }
    }
    if (top == list_top) {
        return false;
    }
    list_top = (u8)top;
    scroll_bar_position = list_top;
    cursor_before = NO_ROW;
    return true;
}

/* ---- step 0 ---- */

/*
 * @routine C2:9C31 MenuEquipBegin
 * WHAT IT DOES: Step 0 of the equipment screen: opens it.
 */
Flow MenuEquipBegin(void)
{
    MenuCursorSound();
    menu_step = STEP_MEMBERS;
    MenuEquipOpen();
    member_before = member_row;
    return FLOW_DONE;
}

/* ---- step 1: the characters ---- */

enum { DULL = 4 * LOOK_FIRST_PALETTE };

/*
 * @routine C2:9D5B MenuEquipScrollMembers
 * @routine C2:9DAF MenuEquipGlideMembers
 * WHAT IT DOES: Scrolls the characters by one, up or down, if there is one more that way.
 * HOW: The character who comes in is written above or below the three, into the pages' lower halves, where all of them
 * are copied to. Then the columns with the windows glide there in twelve steps of four lines, and the arrows go along.
 * At the end the windows are at their usual place in the new order, and the columns stand still again.
 */
static Flow MenuEquipScrollMembers(void)
{
    enum { BEGIN, GLIDING };
    enum { STEPS = 12, STEP_LINES = 4, COLUMN = 2, COLUMNS = 12, ROW = 2, ROWS = MEMBERS_IN_SIGHT * MEMBER_ROWS,
           UPPER_ROW = 32, LOWER_ROW = UPPER_ROW + MEMBER_ROWS, UPPER_SCROLL = 239, LOWER_SCROLL = 287 };
    struct { s16 scroll; u8 steps; bool down; } *k;
    FlowStep *step = FLOW_ENTER(k);

    if (step->at == BEGIN) {
        int new_row;

        k->down = (pressed_directions & PRESSED_DOWN) != 0;
        if (member_scroll == (k->down ? member_last_scroll : 0)) {
            return flow_done();
        }
        member_scroll = k->down ? member_scroll + 1 : member_scroll - 1;
        member_row = menu_cursor + member_scroll;
        (void)MenuCopyChosenMember();
        new_row = k->down ? UPPER_ROW + ROWS : UPPER_ROW;
        MenuDrawMemberWindow(menu_at(LAYER_1, 0, new_row - ROW));
        for (int layer = LAYER_1; layer <= LAYER_2; layer++) {
            MenuTextRowsColour(menu_at(layer, COLUMN, new_row), COLUMNS, MEMBER_ROWS, DULL);
            MenuCopy(menu_at(layer, COLUMN, k->down ? UPPER_ROW : LOWER_ROW), menu_at(layer, COLUMN, ROW), COLUMNS,
                     ROWS);
        }
        MenuShow(SHOW_LAYER_1_LOWER);
        MenuShow(SHOW_LAYER_2_LOWER);
        k->scroll = k->down ? UPPER_SCROLL : LOWER_SCROLL;
        step->at = GLIDING;
    }

    k->scroll += k->down ? STEP_LINES : -STEP_LINES;
    scroll_bar_position = k->down ? scroll_bar_position + 1 : scroll_bar_position - 1;
    k->steps++;
    if (k->steps < STEPS) {
        MenuShiftColumns(SHIFTS_SECOND, false, COLUMN, COLUMNS, SHOW_1 | SHOW_2, k->scroll);
        return flow_wait();
    }
    for (int layer = LAYER_1; layer <= LAYER_2; layer++) {
        MenuCopy(menu_at(layer, COLUMN, ROW), menu_at(layer, COLUMN, k->down ? LOWER_ROW : UPPER_ROW), COLUMNS, ROWS);
    }
    MenuShiftColumns(SHIFTS_SECOND, false, COLUMN, COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    repeat_afresh = true;
    return flow_done();
}

/* With no more characters than are in sight the hand goes round. */
static void go_round(void)
{
    if (menu_cursor >= members_shown_count) {
        menu_cursor = 0;
    } else if ((pressed_directions & PRESSED_EDGE) != 0) {
        menu_cursor = menu_cursor == 0 ? members_shown_count - 1 : 0;
    }
}

/*
 * @routine C2:9D17 MenuEquipMoveMember
 * WHAT IT DOES: Moves the hand along the characters and shows the one it comes to.
 * HOW: With more than three characters the list scrolls when the hand would leave the screen. The sound is made when
 * the character is another one than before.
 */
static Flow MenuEquipMoveMember(void)
{
    enum { MOVE, SCROLLING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == MOVE) {
        if (member_last_scroll == 0) {
            go_round();
        } else if ((pressed_directions & PRESSED_EDGE) != 0) {
            step->at = SCROLLING;
        }
    }
    if (step->at == SCROLLING && MenuEquipScrollMembers() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    member_cursor = menu_cursor;
    MenuMarkMember();
    MenuShowMemberValues();
    if (member_row != member_before) {
        MenuCursorSound();
    }
    member_before = member_row;
    return flow_done();
}

/*
 * @routine C2:9C39 MenuEquipChooseMember
 * WHAT IT DOES: Step 1: the player goes along the characters.
 * HOW: Confirming, or going right, opens the chosen one's four places and the list of what he can wear. Cancelling
 * goes back to the first screen. Anything else moves the hand or the list.
 */
Flow MenuEquipChooseMember(void)
{
    enum { CHOOSE, MOVING, OPENING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSE) {
        MenuReadButtons();
        if ((pressed_directions & PRESSED_RIGHT) != 0 || (menu_buttons & MENU_CONFIRM) != 0) {
            place_and_member_before = NO_ROW;
            equipment_place_before = 0;
            menu_step = STEP_PLACES;
            MenuCursorSound();
            step->at = OPENING;
        } else if ((menu_buttons & MENU_CANCEL) != 0) {
            MenuBackToMain();
            return flow_done();
        } else {
            step->at = MOVING;
        }
    }
    if (step->at == MOVING) {
        return MenuEquipMoveMember() == FLOW_WAITS ? FLOW_WAITS : flow_done();
    }
    if (MenuEquipMemberUp() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    MenuEquipOpenPlaces();
    MenuCursorSound();
    MenuListEquipment();
    wearable_scroll = 0;
    MenuEquipDrawList();
    MenuShow(SHOW_LAYER_3_SCREEN);
    return flow_done();
}

/* ---- step 2: the places ---- */

/*
 * @routine C2:A00B MenuEquipNextMember
 * WHAT IT DOES: Goes to the next or the previous character with the page buttons, round from the last to the first.
 * HOW: The hand's row and the list's scroll are set to fit, and the character's window, values and equipment are drawn.
 */
static void MenuEquipNextMember(void)
{
    enum { LAST_ROW = MEMBERS_IN_SIGHT - 1 };
    u8 member = member_cursor + member_scroll;

    if ((menu_buttons & (MENU_PAGE_UP | MENU_PAGE_DOWN)) == 0 || members_shown_count < 2) {
        return;
    }
    if ((menu_buttons & MENU_PAGE_UP) != 0) {
        member = member + 1 < members_shown_count ? member + 1 : 0;
    } else {
        member = member != 0 ? member - 1 : members_shown_count - 1;
    }
    member_scroll = member > LAST_ROW ? member - LAST_ROW : 0;
    member_cursor = member - member_scroll;
    member_before = member;
    MenuCursorSound();
    MenuShowMember();
}

/*
 * @routine C2:9ECD MenuEquipMovePlace
 * WHAT IT DOES: Moves the hand along the four places, and shows what could be worn there. The page buttons go on to
 * the next character. The list of things is made again when the place or the character is another one.
 */
static void MenuEquipMovePlace(void)
{
    enum { LINES_OPEN = 0x4D };
    u8 now;

    MenuEquipPlaceName();
    MenuEquipNextMember();
    if (menu_cursor != equipment_place_before) {
        MenuCursorSound();
    }
    equipment_place_before = menu_cursor;
    MenuEquipMarkPlace();
    menu_lines_on = LINES_OPEN;
    MenuShow(SHOW_LAYER_1_TEXT);
    now = member_row * WORN_PLACES + menu_cursor;
    if (now != place_and_member_before) {
        MenuEquipPreviewList();
    }
    place_and_member_before = now;
}

/*
 * @routine C2:9C70 MenuEquipChoosePlace
 * WHAT IT DOES: Step 2: the player goes along the four places where something can be worn.
 * HOW: Confirming goes into the list of things, or makes the sound of refusal if it is empty. Cancelling, or going
 * left, goes back to the characters.
 */
Flow MenuEquipChoosePlace(void)
{
    enum { CHOOSE, OPENING, GOING_BACK };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSE) {
        MenuReadButtons();
        if ((pressed_directions & PRESSED_LEFT) != 0 || (menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) == MENU_CANCEL) {
            menu_step = STEP_MEMBERS;
            MenuCursorSound();
            step->at = GOING_BACK;
        } else if ((menu_buttons & MENU_CONFIRM) == 0) {
            MenuEquipMovePlace();
            return flow_done();
        } else {
            menu_cursor = class_in_row(equipment_place);
            if (wearable_count == 0) {
                MenuSoundOne();
                return flow_done();
            }
            MenuCursorSound();
            menu_step++;
            step->at = OPENING;
        }
    }
    if (step->at == OPENING) {
        return MenuEquipOpenList() == FLOW_WAITS ? FLOW_WAITS : flow_done();
    }
    if (MenuEquipMemberDown() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    MenuEquipBackToMembers();
    return flow_done();
}

/* ---- step 3: the things ---- */

/*
 * @routine C2:9F05 MenuEquipScrollItems
 * WHAT IT DOES: Pages and scrolls the list of things to wear.
 * HOW: A page button draws the whole list again. When the hand wants to leave the screen and there is more that way,
 * the next thing is written behind the last row and the list glides, unless the scrolling is to be quick. Then the list
 * is drawn as it is now.
 */
Flow MenuEquipScrollItems(void)
{
    enum { BEGIN, GLIDING };
    enum { FIRST_PLACE = WORN_PLACES, POSITIONS = 4, COLUMN = 3, ROW_BEHIND = 23, LINES = 6, FIRST_RUN = 1,
           ROWS = 8 };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == BEGIN) {
        unsigned row;

        list_top = wearable_scroll;
        if (MenuPageList()) {
            wearable_scroll = list_top;
            scroll_bar_position = wearable_scroll * POSITIONS;
            MenuEquipDrawList();
            MenuShow(SHOW_LAYER_3_SCREEN);
            MenuCursorSound();
            return flow_done();
        }
        if (!MenuListEdge()) {
            return flow_done();
        }
        row = (unsigned)menu_cursor - FIRST_PLACE + wearable_scroll;
        if (row == 0 || row + 1 >= wearable_count) {
            return flow_done();
        }
        list_slide.lines = LINES;
        list_slide.first_run = FIRST_RUN;
        list_slide.rows = ROWS;
        MenuListSlideStart();
        if ((pressed_directions & PRESSED_DOWN) != 0) {
            wearable_scroll++;
            row++;
        } else {
            wearable_scroll--;
            row--;
        }
        MenuEquipDrawRow(menu_at(LAYER_3, COLUMN, ROW_BEHIND), wearable_items[row]);
        MenuShow(SHOW_LAYER_3_SCREEN);
        MenuCursorSound();
        if (repeat_afresh) {
            list_slide.frames = 0;
        }
        step->at = GLIDING;
    }
    if (list_slide.frames > 1) {
        list_slide.frames--;
        list_slide.distance += list_slide.step;
        scroll_bar_position = list_slide.step > 0 ? scroll_bar_position + 1 : scroll_bar_position - 1;
        MenuListSlideShow();
        return flow_wait();
    }
    MenuListSlideEnd();
    list_top = wearable_scroll;
    scroll_bar_position = wearable_scroll * POSITIONS;
    MenuEquipDrawList();
    MenuShow(SHOW_LAYER_3_SCREEN);
    return flow_done();
}

/*
 * @routine C2:9CFC MenuWeaponChanged
 * WHAT IT DOES: Notes for the story that a character has another weapon now. Magus's mark stays as it is.
 */
static void MenuWeaponChanged(void)
{
    if (equipment_place == CLASS_WEAPON && member_shown < MAGUS) {
        game.story[STORY_FIGHTER_MARKS + member_shown] = 0;
    }
}

/*
 * @routine C2:9CA5 MenuEquipChooseItem
 * WHAT IT DOES: Step 3: the player goes along the things that can be worn in the chosen place, and puts one on.
 * HOW: What the thing would change is shown from a copy of the record. Confirming puts what is worn into the bag and
 * takes the new thing out of it. Then, as after cancelling, step 2 comes again.
 */
Flow MenuEquipChooseItem(void)
{
    enum { CHOOSE, MOVING, CLOSING };
    enum { EFFECT_PUT_ON = 0xB5 };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSE) {
        MenuReadButtons();
        if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) == 0) {
            step->at = MOVING;
        } else {
            if ((menu_buttons & MENU_CONFIRM) != 0) {
                MenuPutOn(&game.characters[member_shown], equipment_place, *worn_item(&member_copy, equipment_place));
                MenuSoundPlay(EFFECT_PUT_ON);
                MenuWeaponChanged();
            }
            MenuCursorSound();
            menu_cursor = equipment_place_before;
            step->at = CLOSING;
        }
    }
    if (step->at == MOVING) {
        if (MenuEquipScrollItems() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        MenuEquipTryItem();
        if (cursor_before != menu_cursor) {
            MenuCursorSound();
        }
        return flow_done();
    }
    if (MenuEquipCloseList() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    place_and_member_before = NO_ROW;
    menu_step = STEP_PLACES;
    MenuTasksStop(SLOT_BIT(SLOT_BAR));
    return flow_done();
}
