/* shop_members.c: the party's members in the shop: who can wear a ware and what it would change, and changing what one
   of them wears without leaving the shop. */
#include <string.h>

#include "menu/menu_shops.h"

u8 shop_members[CHARACTERS], shop_member_count;
bool shop_member_wears[CHARACTERS];
u8 shop_member_place;
static u8 choice_place;                 /* buying or selling: where the hand was before it went to the members */

/* The hand's places in the shop, while there are those of somebody's equipment. */
static HandPlace places_put_by[MENU_HANDS];
static u8 place_count_put_by;

/* Each member has four columns on the first layer: signs in the first, numbers behind them. */
enum { MEMBER_COLUMN = 2, MEMBER_COLUMNS = 4, MEMBER_ROW = 24 };
static MenuPlace member_at(u8 member)
{
    return menu_at(LAYER_1, MEMBER_COLUMN + member * MEMBER_COLUMNS, MEMBER_ROW);
}

/* ---- what a ware would be to them ---- */

/*
 * @routine C2:DE56 ShopWriteValue
 * WHAT IT DOES: Writes a number from 0 to 255 in two tiles, in colours that say whether it is more or less than another
 * one or the same.
 * HOW: There are tiles with whole numbers from 0 to 99. Those of 0 to 9 come a second time from 100 on, without the
 * zero before them.
 */
static void ShopWriteValue(MenuPlace at, u8 value, u8 now)
{
    enum { SAME = 0, LESS = 7 * LOOK_FIRST_PALETTE, MORE = 2 * LOOK_FIRST_PALETTE };
    enum { TEN = 10, HUNDRED = 100, WITHOUT_ZERO = 100 };
    u8 look = LOOK_IN_FRONT | (value == now ? SAME : value < now ? LESS : MORE);
    u16 right = value < TEN ? value + WITHOUT_ZERO : value % HUNDRED;

    menu_cells[at] = menu_cell((u16)(TILES_SHOP_NUMBERS + SHOP_HUNDREDS + value / TEN), look);
    menu_cells[at + 1] = menu_cell(TILES_SHOP_NUMBERS + right, look);
}

/*
 * @routine C2:DE21 ShopShowValues
 * WHAT IT DOES: Writes the attack and the defence of the one in the copy as they would be, and a sign for a member who
 * wears the ware.
 */
static void ShopShowValues(u8 member)
{
    enum { SIGN_ROW = 2, SIGN_WORN = 0x38 };
    MenuPlace at = member_at(member) + 1;

    if (shop_member_wears[member]) {
        menu_cells[menu_at(LAYER_1, MEMBER_COLUMN + member * MEMBER_COLUMNS, SIGN_ROW)] =
            menu_cell(SIGN_WORN, LOOK_IN_FRONT);
    }
    ShopWriteValue(at, new_attack, member_copy.attack);
    ShopWriteValue(at + MENU_ROW, new_defence, member_copy.defence);
}

/*
 * @routine C2:DD7C ShopShowMembers
 * WHAT IT DOES: Shows for the ware under the hand who can wear it, who does, and what it would change; above that how
 * many are in the bag and how many are worn. Those who can wear it have their figures move.
 */
void ShopShowMembers(void)
{
    enum { SIGN_COLUMNS = 28, SIGN_ROW = 2, STANDS = 0, MOVES = 0x0B };
    const MenuPlace owned = menu_at(LAYER_1, 9, 14), worn = menu_at(LAYER_1, 10, 17);
    ItemClass class = MenuItemClass(shop_ware);
    u8 wearers = MenuCountWearers(shop_ware);

    MenuFill(menu_at(LAYER_1, MEMBER_COLUMN, SIGN_ROW), SIGN_COLUMNS, menu_cell(0, LOOK_IN_FRONT));
    MenuFill(owned, 2, menu_cell(0, 0));
    MenuFill(worn, 1, menu_cell(0, 0));
    if (shop_ware != 0) {
        (void)MenuNumberWrite(owned, shop_ware_owned, NUMBER_DIGITS(2));
        (void)MenuNumberWrite(worn, wearers, NUMBER_DIGITS(1));
    }
    for (u8 member = 0; member < shop_member_count; member++) {
        MenuFigure *figure = &menu_figures[shop_members[member]];

        MenuCopyMember(shop_members[member]);
        new_attack = member_copy.attack;
        new_defence = member_copy.defence;
        figure->movement = STANDS;
        if (shop_ware != 0 && class < WORN_PLACES && MenuCanWear(shop_ware)) {
            figure->movement = MOVES;
            *worn_item(&member_copy, class) = shop_ware;
            MenuWorkOutValues();
        }
        ShopShowValues(member);
    }
}

/* ---- the hand among them ---- */

/* The look of the numbers of those who are not chosen: palettes 4 to 7, which are half as bright. */
enum { LOOK_DARK = 4 * LOOK_FIRST_PALETTE };

/*
 * @routine C2:E058 ShopMemberLines
 * WHAT IT DOES: Gives the two lines of a member's numbers their colours.
 */
void ShopMemberLines(u8 member, u8 width, u8 look)
{
    enum { ROWS = 2 };

    MenuTextRowsColour(member_at(member), width, ROWS, look);
}

/*
 * @routine C2:E017 ShopMembersOpen
 * WHAT IT DOES: Takes the hand from the shop's choice to the party's members, to the one it was at last. Those whom it
 * cannot reach are dark.
 */
void ShopMembersOpen(void)
{
    enum { STEP_MEMBERS = 6 };

    choice_place = menu_cursor;
    menu_step = STEP_MEMBERS;
    menu_cursor = shop_member_place;
    for (u8 member = members_shown_count; member < shop_member_count; member++) {
        MenuFigureLight(shop_members[member], true);
        ShopMemberLines(member, MEMBER_COLUMNS, LOOK_DARK);
    }
    MenuCommandsRun(LIST_SHOP_MEMBERS);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/* Goes back to the choice between buying and selling. The place among the members is kept. */
void ShopMembersClose(void)
{
    enum { STEP_COMMAND = 1, ALL_COLUMNS = 28 };

    MenuFigureColours();
    ShopMemberLines(0, ALL_COLUMNS, 0);
    shop_member_place = menu_cursor;
    menu_cursor = choice_place;
    menu_step = STEP_COMMAND;
    MenuCommandsRun(LIST_SHOP_COMMANDS);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:E072 ShopMembersLight
 * WHAT IT DOES: Shows all members alike, or all dark but the one in member_row: the numbers and the figures.
 */
void ShopMembersLight(bool others_dark)
{
    for (u8 member = 0; member < members_shown_count && member < shop_member_count; member++) {
        bool dark = others_dark && member != member_row;

        ShopMemberLines(member, MEMBER_COLUMNS, dark ? LOOK_DARK : 0);
        MenuFigureLight(shop_members[member], dark);
    }
}

/* ---- somebody's equipment ---- */

/* The first of the four lines of what is worn. */
static MenuPlace worn_at(void)
{
    enum { ROW = 32 };

    return menu_at(LAYER_1, 18, ROW);
}

void ShopDrawWorn(void)
{
    MenuDrawWorn(worn_at() + MENU_ROW);
}

/* The one in member_row, with what he wears. */
static void show_equipment(void)
{
    (void)MenuCopyChosenMember();
    MenuCommandsRun(LIST_SHOP_EQUIPMENT);
    ShopDrawWorn();
}

/*
 * @routine C2:E0A5 ShopEquipmentOpen
 * WHAT IT DOES: Opens the equipment of the member under the hand: the four things that are worn, the list of what fits
 * the first place, and everybody else dark.
 */
void ShopEquipmentOpen(void)
{
    enum { LINES = 0x55, WINDOWS_LINE = 255 };

    memset(text_looks, 0, sizeof text_looks);
    memcpy(places_put_by, hand_places, sizeof places_put_by);
    place_count_put_by = hand_place_count;
    member_row = menu_cursor - SHOP_FIRST_MEMBER;
    show_equipment();
    menu_cursor = 0;
    ShopEquipmentList();
    menu_lines_on = LINES;
    picture.layer[LAYER_2].scroll_y = WINDOWS_LINE;
    help_text_anew = true;
    MenuHelpShow(0);
    ShopMembersLight(true);
}

/* The window is taken away, and the hand is at the member again. */
void ShopEquipmentClose(void)
{
    enum { LINES = 0x2F };

    memcpy(hand_places, places_put_by, sizeof places_put_by);
    hand_place_count = place_count_put_by;
    ShopMembersLight(false);
    menu_cursor = member_row + SHOP_FIRST_MEMBER;
    menu_lines_on = LINES;
    picture.layer[LAYER_2].scroll_y = SCROLL_TOP;
    MenuTasksStop(SLOT_BIT(SLOT_BAR));
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:E150 ShopEquipmentMark
 * WHAT IT DOES: Marks the place of the equipment that the hand is on.
 */
static void ShopEquipmentMark(void)
{
    equipment_place = class_in_row(menu_cursor);
    MenuMarkPlace(worn_at());
}

/*
 * @routine C2:E0F1 ShopEquipmentList
 * WHAT IT DOES: Shows the list of what fits the place of the equipment that the hand is on.
 */
void ShopEquipmentList(void)
{
    enum { ARROWS_COLUMN = 0x68, ARROWS_LINE = 0x2A };

    ShopEquipmentMark();
    scroll_bar_column = ARROWS_COLUMN;
    scroll_bar_line = ARROWS_LINE;
    MenuEquipMakeList();
    MenuShow(SHOW_LAYER_1_MIDDLE);
}

/*
 * @routine C2:E108 ShopEquipmentTurn
 * WHAT IT DOES: Goes to the next or the last member with the page buttons while the equipment is open, round at both
 * ends.
 */
bool ShopEquipmentTurn(void)
{
    u8 members = members_shown_count < shop_member_count ? members_shown_count : shop_member_count;
    u8 before = member_row;

    if ((menu_buttons & (MENU_PAGE_UP | MENU_PAGE_DOWN)) == 0 || members == 0) {
        return false;
    }
    member_row = (u8)((member_row + ((menu_buttons & MENU_PAGE_UP) != 0 ? 1 : members - 1)) % members);
    if (member_row == before) {
        return false;
    }
    MenuCursorSound();
    show_equipment();
    ShopMembersLight(true);
    return true;
}

/*
 * @routine C2:E162 ShopTryOn
 * WHAT IT DOES: Shows what the thing under the hand in the list would change if the member wore it.
 */
void ShopTryOn(void)
{
    unsigned n = (unsigned)wearable_scroll + menu_cursor - SHOP_FIRST_TO_WEAR;

    (void)MenuCopyChosenMember();
    if (n < wearable_count) {
        *worn_item(&member_copy, (ItemClass)equipment_place) = wearable_items[n];
        ShopShowChange(wearable_items[n]);
    }
}

/*
 * @routine C2:E18A ShopShowChange
 * WHAT IT DOES: Works out what the member is worth with what the copy wears, and shows which values get better or
 * worse. `item` is explained at the foot.
 */
void ShopShowChange(u8 item)
{
    enum { SAME = 0, BETTER = 2 * LOOK_FIRST_PALETTE, WORSE = 7 * LOOK_FIRST_PALETTE };
    const Abilities now = member_copy.with_gear;

    MenuWorkOutValues();
    MenuDoubleEvasion();
    {
        const u8 compared[][2] = {      /* in the order of text_looks */
            { new_abilities.power, now.power }, { new_abilities.speed, now.speed },
            { new_abilities.evasion, now.evasion }, { new_abilities.magic, now.magic },
            { new_abilities.stamina, now.stamina }, { new_abilities.accuracy, now.accuracy },
            { new_abilities.magic_defence, now.magic_defence }
        };

        for (unsigned n = 0; n < COUNT(compared); n++) {
            text_looks[n] = compared[n][0] == compared[n][1] ? SAME : compared[n][0] > compared[n][1] ? BETTER : WORSE;
        }
    }
    ShopShowValues(member_row);
    MenuCommandsRun(LIST_SHOP_COMPARED);
    MenuHelpShow(item);
    MenuShow(SHOW_LAYER_1_MIDDLE);
}
