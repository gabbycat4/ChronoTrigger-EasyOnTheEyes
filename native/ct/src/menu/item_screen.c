/* item_screen.c: the item screen: opening it, its steps, and putting the bag in order. */
#include <string.h>

#include "menu/menu_items.h"
#include "menu/menu_party.h"

/* The steps, by menu_step. */
enum { CHOOSE_ACTION = 1, CHOOSE_FIRST = 2, CHOOSE_SECOND = 3, SORT = 4, SHOW_FACTS = 5 };

/* The two words at the top have the hand's places behind those of the rows. */
static u8 use_place(void) { return 10; }
static u8 sort_place(void) { return 11; }

enum {                                  /* menu_lines_on */
    LINES_OF_PANEL = 1 << 0 | 1 << 3 | 1 << 4,
    LINES_OF_SCREEN = LINES_OF_PANEL | 1 << 5,
    LINE_WINDOW = 1 << 2                /* the small window with facts or characters is open */
};

static u8 first_place;                  /* in the bag: the first of two things that are to change places */

/* ---- the panel and the screen ---- */

/*
 * @routine C2:AD50 MenuItemsShowPanel
 * WHAT IT DOES: Draws the panel of the items: the beginning of the bag, unless the story keeps the party's things from
 * them.
 */
void MenuItemsShowPanel(void)
{
    enum { ITEMS_COLOURS = 1, FIRST_COLOUR = 80, COLOURS = 8, USABLE_FIRST_COLOUR = 32, LETTER_COLOURS = 4 };
    enum { HELP_ROW = 2, HELP_ROWS = 8, FRONT_SCROLL = 1 };

    MenuCommandsRun(LIST_ITEM_PANEL);
    letter_look = 0;
    help_text_anew = true;
    MenuColours(FIRST_COLOUR, menu_choice_colours[ITEMS_COLOURS], COLOURS);
    MenuColours(USABLE_FIRST_COLOUR, menu_second_letter_colours, LETTER_COLOURS);
    MenuFill(menu_at(LAYER_3, 0, HELP_ROW), HELP_ROWS * MENU_ROW, (Cell){ 0 });
    if (!bag_hidden) {
        MenuItemListDraw();
    }
    picture.layer[LAYER_3].scroll_y = FRONT_SCROLL;
    menu_lines_on = LINES_OF_PANEL;
    MenuBuildWindowShading();
    MenuHideSprites();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_2_SCREEN);
    MenuShow(SHOW_LAYER_3_SCREEN);
}

/*
 * @routine C2:ADC3 MenuItemsReturnToPanel
 * WHAT IT DOES: Makes the panel out of the item screen when that is left. A bag that was hidden comes back.
 */
void MenuItemsReturnToPanel(void)
{
    MenuShowBagAgain();
    menu_lines_on = LINES_OF_PANEL;
}

/*
 * @routine C2:ADD0 MenuItemsOpen
 * WHAT IT DOES: Opens the item screen out of its panel: the bag's list with its arrows, and the hand where it was.
 * HOW: The bag is hidden if the story wants it.
 */
void MenuItemsOpen(void)
{
    enum { BAR_LINES = 0x6800, BAR_COLUMN = 0xE8, BAR_LINE = 0x50 };

    MenuHideBag();
    MenuCommandsRun(LIST_ITEM_SCREEN);
    MenuShiftsOff(SHIFTS_THIRD, false);
    MenuShiftsOff(SHIFTS_THIRD, true);
    letter_look = 0;
    list_first_cursor = 0;
    MenuListSize(BAG_ROWS_IN_SIGHT, (u16)(BAG_PLACES / bag_places_a_row()), BAR_LINES);
    list_last_cursor = (u8)((BAG_ROWS_IN_SIGHT - 1) * bag_places_a_row());
    scroll_bar_column = BAR_COLUMN;
    scroll_bar_line = BAR_LINE;
    scroll_bar_position = bag_scroll;
    MenuStartScrollBar();
    menu_cursor = bag_cursor;
    MenuFigureColours();
    menu_lines_on = LINES_OF_SCREEN;
    MenuShow(SHOW_LAYER_2);
    MenuCursorShow();
}

/* ---- the steps ---- */

/*
 * @routine C2:AA40 MenuItemsBegin
 * WHAT IT DOES: Step 0 of the item screen: opens it with the hand in the bag.
 */
Flow MenuItemsBegin(void)
{
    MenuCursorSound();
    menu_step = CHOOSE_FIRST;
    MenuItemsOpen();
    return FLOW_DONE;
}

/*
 * @routine C2:AA4A MenuItemsChooseAction
 * WHAT IT DOES: Step 1: the player chooses between using things and putting the bag in order, or goes back to the first
 * screen. Using goes on where the hand was in the bag.
 */
Flow MenuItemsChooseAction(void)
{
    MenuReadButtons();
    if ((menu_buttons & MENU_CONFIRM) != 0) {
        MenuCursorSound();
        if (menu_cursor == use_place()) {
            scroll_bar_off = false;
            menu_cursor = bag_cursor;
            help_text_anew = true;
            menu_step = CHOOSE_FIRST;
        } else if (menu_cursor == sort_place()) {
            menu_step = SORT;
        }
    } else if ((menu_buttons & MENU_CANCEL) != 0) {
        MenuBackToMain();
    } else if (menu_cursor != cursor_before) {
        MenuCursorSound();
    }
    return FLOW_DONE;
}

/*
 * @routine C2:AA86 MenuItemsChooseFirst
 * WHAT IT DOES: Step 2: the player goes along the bag and chooses a thing.
 * HOW: Confirming notes its place and leaves a second hand there for step 3. Cancelling goes back to step 1 and clears
 * the help.
 */
Flow MenuItemsChooseFirst(void)
{
    enum { CHOOSING, MOVING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSING) {
        MenuReadButtons();
        if ((menu_buttons & MENU_CONFIRM) != 0) {
            MenuCursorSound();
            first_place = item_place;
            second_hand_row = bag_cursor;
            second_hand_scroll = bag_scroll;
            MenuStartBagHand();
            menu_step = CHOOSE_SECOND;
            return flow_done();
        }
        if ((menu_buttons & MENU_CANCEL) != 0) {
            MenuCursorSound();
            menu_step = CHOOSE_ACTION;
            scroll_bar_off = true;
            menu_cursor = use_place();
            help_text_anew = true;
            MenuHelpShow(0);
            return flow_done();
        }
        step->at = MOVING;
    }
    if (MenuItemListMove() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    return flow_done();
}

static void swap(u8 *one, u8 *other)
{
    u8 kept = *one;

    *one = *other;
    *other = kept;
}

static void back_to_first(void)
{
    menu_step = CHOOSE_FIRST;
    MenuTasksStop(SLOT_BIT(SLOT_SECOND_HAND));
}

/*
 * @routine C2:AAC8 MenuItemsChooseSecond
 * WHAT IT DOES: Step 3: the player chooses where the thing goes, or uses it by confirming at the same place again.
 * HOW: At another place the two change places. At the same one, what can be used here is used, and of something to wear
 * the facts are shown, in a step of their own. Everything else goes back to step 2.
 */
Flow MenuItemsChooseSecond(void)
{
    enum { CHOOSING, MOVING, USING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSING) {
        MenuReadButtons();
        if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) == 0) {
            step->at = MOVING;
        } else if ((menu_buttons & MENU_CONFIRM) == 0) {
            back_to_first();
            return flow_done();
        } else {
            MenuCursorSound();
            item_chosen = game.bag_items[first_place];
            if (item_place != first_place) {
                swap(&game.bag_items[first_place], &game.bag_items[item_place]);
                swap(&game.bag_counts[first_place], &game.bag_counts[item_place]);
                MenuItemListDraw();
                back_to_first();
                return flow_done();
            }
            if (!item_usable_here(item_chosen)) {
                back_to_first();
                if (item_chosen != 0 && item_chosen < FIRST_USED_ITEM) {
                    scroll_bar_off = true;
                    menu_step = SHOW_FACTS;
                    MenuItemFacts();
                }
                return flow_done();
            }
            step->at = USING;
        }
    }
    if (step->at == MOVING) {
        if (MenuItemListMove() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        return flow_done();
    }
    if (MenuItemUse() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    back_to_first();
    return flow_done();
}

/*
 * @routine C2:AC1D MenuItemsShowFacts
 * WHAT IT DOES: Step 5: the facts of something to wear stay on the screen until the player has read them.
 */
Flow MenuItemsShowFacts(void)
{
    cursor_stays = true;
    MenuReadButtons();
    if ((menu_buttons & (MENU_CONFIRM | MENU_CANCEL)) != 0) {
        MenuCursorSound();
        menu_lines_on &= (u8)~LINE_WINDOW;
        menu_step = CHOOSE_FIRST;
        scroll_bar_off = false;
    }
    return FLOW_DONE;
}

/* ---- order in the bag ---- */

/* What is to be put back into the bag: how many there are of each item, and the next place. */
typedef struct Sorting { u8 counts[ITEMS]; unsigned place; } Sorting;

static void put_back(Sorting *bag, unsigned item)
{
    if (bag->counts[item] != 0) {
        game.bag_items[bag->place] = (u8)item;
        game.bag_counts[bag->place] = bag->counts[item];
        bag->place++;
    }
}

static bool is_key(unsigned item)
{
    return (item_facts[item].flags & ITEM_KEY) != 0;
}

/*
 * @routine C2:ABE9 MenuSortOneClass
 * WHAT IT DOES: Puts all things of one class back into the bag, but for those of the story.
 */
static void MenuSortOneClass(Sorting *bag, ItemClass class)
{
    static const u8 ends[] = { FIRST_ARMOUR, FIRST_HELMET, FIRST_ACCESSORY, FIRST_USED_ITEM, ITEMS };

    for (unsigned item = class == CLASS_WEAPON ? 0 : ends[class - 1]; item < ends[class]; item++) {
        if (!is_key(item)) {
            put_back(bag, item);
        }
    }
}

/*
 * @routine C2:AB62 MenuSortBag
 * WHAT IT DOES: Puts the bag in order: first the things to use, then those of the story, then weapons, armour, helmets
 * and accessories, each kind in the order of the numbers. The same things come together, at most 99 of each.
 */
static void MenuSortBag(void)
{
    Sorting bag = { .place = 0 };

    for (unsigned place = 0; place < BAG_PLACES; place++) {
        u8 item = game.bag_items[place];

        if (item != 0 && item < ITEMS) {
            unsigned count = (unsigned)bag.counts[item] + game.bag_counts[place];

            bag.counts[item] = (u8)(count < MOST_OF_ONE ? count : MOST_OF_ONE);
        }
    }
    memset(game.bag_items, 0, sizeof game.bag_items);
    memset(game.bag_counts, 0, sizeof game.bag_counts);

    MenuSortOneClass(&bag, CLASS_OTHER);
    for (unsigned item = 0; item < ITEMS; item++) {
        if (is_key(item)) {
            put_back(&bag, item);
        }
    }
    for (ItemClass class = CLASS_WEAPON; class < CLASS_OTHER; class++) {
        MenuSortOneClass(&bag, class);
    }
}

/*
 * @routine C2:AB4A MenuItemsSort
 * WHAT IT DOES: Step 4: puts the bag in order and goes back to step 1.
 */
Flow MenuItemsSort(void)
{
    MenuSortBag();
    MenuItemListDraw();
    menu_cursor = use_place();
    menu_step = CHOOSE_ACTION;
    return FLOW_DONE;
}
