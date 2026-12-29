/* shop_lists.c: the shop as it opens, with its wares, its prices and who is with the party; and the two lists, of what
   is for sale and of what in the bag can be sold. */
#include <string.h>

#include "menu/menu_shops.h"

u8 shop_wares[BAG_PLACES], shop_wares_owned[BAG_PLACES], ware_count;
u8 buy_cursor, buy_scroll;
u8 sell_items[BAG_PLACES], sell_item_counts[BAG_PLACES], sell_count;
u8 sell_cursor, sell_scroll;

/* ---- opening ---- */

/*
 * @routine C2:DBE8 ShopMakeMembers
 * WHAT IT DOES: Lists who is with the party for the shop, and has the hand go round from the last of them to the first
 * and back.
 */
static void ShopMakeMembers(void)
{
    u8 last = SHOP_FIRST_MEMBER + (members_shown_count != 0 ? members_shown_count - 1 : 0);

    shop_member_count = 0;
    for (unsigned n = 0; n < members_count && shop_member_count < CHARACTERS; n++) {
        shop_members[shop_member_count++] = member_list[n];
    }
    hand_places[SHOP_FIRST_MEMBER].left = last;
    hand_places[last].right = SHOP_FIRST_MEMBER;
    hand_place_count = last + 1;
}

/*
 * @routine C2:DCBE ShopCountWares
 * WHAT IT DOES: Takes the wares of a shop from the list of all shops.
 */
static void ShopCountWares(u8 shop)
{
    Bytes wares = block(&menu_shop_wares, shop < SHOPS ? shop : 0);

    memset(shop_wares, 0, sizeof shop_wares);
    for (ware_count = 0; ware_count < wares.size && wares.at[ware_count] != 0; ware_count++) {
        shop_wares[ware_count] = wares.at[ware_count];
    }
}

/*
 * @routine C2:DB9F ShopMakePrices
 * WHAT IT DOES: Works out the prices of the shop's wares.
 */
static void ShopMakePrices(void)
{
    for (unsigned n = 0; n < ware_count; n++) {
        shop_prices[shop_wares[n]] = ShopPriceOf(shop_wares[n]);
    }
}

/*
 * @routine C2:DC1E ShopPlaceFigures
 * WHAT IT DOES: Puts everybody's figure into the shop's lower part, and beside it the two signs before the numbers: the
 * character's kind of weapon for the attack, and one for the defence.
 */
static void ShopPlaceFigures(void)
{
    enum { FIGURE_X = 32, FIGURE_Y = 192, COLUMN = 2, COLUMNS_APART = 4, ROW = 24 };
    enum { WEAPON_SIGNS = 0x20, DEFENCE_SIGN = 0x2E };

    MenuFiguresClear();
    for (unsigned n = 0; n < shop_member_count; n++) {
        MenuFigure *figure = &menu_figures[shop_members[n]];
        MenuPlace at = menu_at(LAYER_1, (int)(COLUMN + n * COLUMNS_APART), ROW);

        figure->there = true;
        figure->x = (s16)((n + 1) * FIGURE_X);
        figure->y = FIGURE_Y;
        figure->movement = 0;
        menu_cells[at] = menu_cell(WEAPON_SIGNS | shop_members[n], LOOK_IN_FRONT);
        menu_cells[at + MENU_ROW] = menu_cell(DEFENCE_SIGN, 0);
    }
}

/* White letters and grey ones, the lower four colours of a palette and the upper four alike; and all of it half as
   bright for those who are not chosen. */
static void load_colours(void)
{
    enum { COLOURS = 4, LETTERS = 2 * 16, LOW = 7 * 16, HALF_AS_BRIGHT = 4 * 16 };

    for (unsigned half = 0; half <= COLOURS; half += COLOURS) {
        MenuColours(LETTERS + half, menu_letter_colours, COLOURS);
        MenuColours(LOW + half, menu_low_colours, COLOURS);
    }
    MenuHalveColours(HALF_AS_BRIGHT);
}

/*
 * @routine C2:DACA ShopOpen
 * WHAT IT DOES: Draws the shop as it is when it opens. Its number is member_row.
 */
void ShopOpen(void)
{
    enum { FACTS_COLUMN = 2, FACTS_COLUMNS = 11, LINES = 0x2F };
    u8 shop = member_row;

    shop_member_place = SHOP_FIRST_MEMBER;
    menu_cursor = SHOP_BUY;
    buy_cursor = buy_scroll = 0;
    sell_cursor = sell_scroll = 0;
    shop_ware = shop_ware_owned = 0;
    shop_row_shown = NO_ROW;

    MenuHideSprites();
    MenuCommandsRun(LIST_SHOP);
    ShopMakeMembers();
    ShopCountWares(shop);
    ShopMakePrices();
    help_text_anew = true;
    ShopNoExplanation();
    load_colours();
    MenuShiftColumns(SHIFTS_SECOND, false, FACTS_COLUMN, FACTS_COLUMNS, SHOW_1 | SHOW_2, SCROLL_TOP);
    ShopPlaceFigures();
    MenuFiguresTaskStart();
    ShopShowMembers();

    picture.layer[LAYER_2].scroll_y = SCROLL_TOP;
    menu_lines_on = LINES;
    MenuShow(SHOW_LAYER_3_BOTTOM);
    MenuShow(SHOW_LAYER_1);
    MenuShow(SHOW_LAYER_2);
}

/* ---- both lists ---- */

/*
 * @routine C2:DD40 ShopBarSize
 * WHAT IT DOES: Sets a list up by its length and the row it begins with.
 */
static void ShopBarSize(u16 length, u8 *scroll)
{
    enum { BAR_LINES = 0x5400 };

    list_first_cursor = 0;
    MenuListSize(SHOP_ROWS_IN_SIGHT, length, BAR_LINES);
    if (menu_cursor > list_last_cursor) {
        menu_cursor = list_last_cursor;
    }
    if (*scroll > list_last_top) {
        *scroll = list_last_top;
    }
    list_top = *scroll;
    scroll_bar_position = *scroll;
}

static void start_arrows(void)
{
    enum { LINE = 0x2A };

    scroll_bar_column = 0xF0;
    scroll_bar_line = LINE;
    MenuStartScrollBar();
}

/*
 * @routine C2:DD56 ShopWriteWare
 * WHAT IT DOES: Writes the name and the price of a ware, or blanks.
 */
static void ShopWriteWare(MenuPlace at, u8 item, u32 price)
{
    enum { DIGITS = 5 };

    if (item == 0) {
        for (int n = 0; n < 16; n++) {
            at = MenuLetterWrite(at, LETTER_BLANK, 0);
        }
        return;
    }
    at = MenuItemNameWrite(at, item);
    (void)MenuNumberWrite(at, price, NUMBER_DIGITS(DIGITS));
}

/* ---- what is for sale ---- */

/*
 * @routine C2:DC7B ShopBuyOpen
 * WHAT IT DOES: Opens the list of wares to buy. The hand comes back to where it was if the player wants cursors kept,
 * else it goes to the top.
 */
void ShopBuyOpen(void)
{
    help_text_anew = true;
    MenuCommandsRun(LIST_SHOP_BUY);
    if (!game.settings.menu_cursor_kept) {
        buy_cursor = 0;
        buy_scroll = 0;
    }
    menu_cursor = buy_cursor;
    ShopBarSize(ware_count, &buy_scroll);
    ShopCountOwned();
    ShopBuyWrite();
    start_arrows();
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:DCDA ShopCountOwned
 * WHAT IT DOES: Finds how many of each ware are in the bag.
 */
void ShopCountOwned(void)
{
    for (unsigned n = 0; n < ware_count; n++) {
        int place = MenuBagFind(shop_wares[n]);

        shop_wares_owned[n] = place != NOT_IN_BAG ? game.bag_counts[place] : 0;
    }
}

/*
 * @routine C2:DD02 ShopBuyWrite
 * WHAT IT DOES: Writes the rows of the list of wares to buy that are in sight.
 */
void ShopBuyWrite(void)
{
    for (u8 row = 0; row < SHOP_ROWS_IN_SIGHT; row++) {
        ShopBuyWriteRow(shop_row_at(row), row);
    }
}

/*
 * @routine C2:DD20 ShopBuyWriteRow
 * WHAT IT DOES: Writes one row of the list of wares to buy, counted from the first in sight.
 */
void ShopBuyWriteRow(MenuPlace at, u8 row)
{
    unsigned n = (unsigned)buy_scroll + row;
    u8 item = n < ware_count ? shop_wares[n] : 0;

    ShopWriteWare(at, item, shop_prices[item]);
}

/* ---- what can be sold ---- */

/*
 * @routine C2:DE98 ShopSellOpen
 * WHAT IT DOES: Opens the list of what can be sold. The hand comes back to where it was if the player wants cursors
 * kept, else it goes to the top.
 */
void ShopSellOpen(void)
{
    help_text_anew = true;
    MenuCommandsRun(LIST_SHOP_SELL);
    if (!game.settings.menu_cursor_kept) {
        sell_cursor = 0;
        sell_scroll = 0;
    }
    menu_cursor = sell_cursor;
    ShopMakeSellList();
    ShopSellWrite();
    start_arrows();
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:DECC ShopMakeSellList
 * WHAT IT DOES: Lists the things in the bag that the shop buys. The hand and the first row are moved back if the list
 * has become shorter than they are.
 */
void ShopMakeSellList(void)
{
    memset(sell_items, 0, sizeof sell_items);
    memset(sell_item_counts, 0, sizeof sell_item_counts);
    sell_count = 0;
    for (unsigned place = 0; place < BAG_PLACES; place++) {
        u8 item = game.bag_items[place];

        if (item != 0 && item < ITEMS && game.bag_counts[place] != 0
            && (item_facts[item].flags & ITEM_NOT_FOR_SALE) == 0) {
            sell_items[sell_count] = item;
            sell_item_counts[sell_count] = game.bag_counts[place];
            sell_count++;
        }
    }
    ShopBarSize(sell_count, &sell_scroll);
}

/*
 * @routine C2:DF31 ShopSellWrite
 * WHAT IT DOES: Writes the rows of the list of things to sell that are in sight.
 */
void ShopSellWrite(void)
{
    for (u8 row = 0; row < SHOP_ROWS_IN_SIGHT; row++) {
        ShopSellWriteRow(shop_row_at(row), row);
    }
}

/*
 * @routine C2:DF51 ShopSellWriteRow
 * WHAT IT DOES: Writes one row of the list of things to sell, counted from the first in sight, with what the shop pays
 * for one.
 */
void ShopSellWriteRow(MenuPlace at, u8 row)
{
    unsigned n = (unsigned)sell_scroll + row;
    u8 item = n < sell_count ? sell_items[n] : 0;

    ShopWriteWare(at, item, ShopPaysFor(item));
}
