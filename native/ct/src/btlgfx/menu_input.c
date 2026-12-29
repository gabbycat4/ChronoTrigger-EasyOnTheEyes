/* menu_input.c: what the buttons do in a battle's menu: a command is chosen, a technique, an item and a target, and the
   order is given to the battle's rules. A press counts once: the hands, which come behind this in the menu's turn,
   forget it (menu_hands.c). */
#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_screen.h"
#include "data/btlgfx_figures_tables.h"
#include "data/btlgfx_windows_tables.h"
#include "data/items_tables.h"
#include "input/pads.h"

static bool pressed(u16 buttons) { return (battle_buttons.presses & buttons) != 0; }

/* The list's frame is put up again, and its hand and arrows are drawn anew. */
static void show_list(void)
{
    if (battle_menu.level == LEVEL_TECHNIQUES) {
        battle_menu.frame_wanted = true;
    } else if (battle_menu.level == LEVEL_ITEMS) {
        window_frame_put(FRAME_ITEMS);
        battle_menu.item_hand_drawn = (ListPlace){ WINDOW_NONE, WINDOW_NONE };
    }
}

/* A list that has made way for the choice of a target comes back. */
static void bring_list_back(void)
{
    if (battle_menu.put_aside) {
        battle_menu.level = battle_menu.level_kept;
        battle_menu.put_aside = false;
        battle_menu.panel_held = false;
        battle_menu.item_window_redraw = battle_menu.level == LEVEL_ITEMS;  /* one may have been won meanwhile */
        show_list();
    }
}

/* Looks for those that what was picked can be aimed at, and goes on to the choice if there are any. */
static void look_for_targets(u8 reach)
{
    battle_targets.kind = reach;
    BattleGfxFindTargets(battle_menu.active, reach, 0);
    if (battle_targets.nobody) {
        battle_targets.hand = 0;
        bring_list_back();
        return;
    }
    battle_targets.changed = true;
    battle_targets.picking = true;
}

/* ---- the commands ---- */

/* The next open window to one side becomes the active one. Its hand goes to the same command, or, where the commands
   are kept, the hand that is left goes back to the one kept. */
static void go_to_window(int way)
{
    u8 before = battle_menu.active, member = before;

    if (battle_menu.windows_open != 1) {
        BattleGfxHandSound();
    }
    do {
        member = (u8)((member + MEMBERS + way) % MEMBERS);
    } while (member != before && !battle_menu.window_open[member]);
    if (member == before) {
        return;
    }
    if (battle_menu.keeps_command) {
        battle_menu.command_hand[before] = battle_menu.command_kept[before];
    } else {
        battle_menu.command_hand[member] = battle_menu.command_hand[before];
    }
    battle_menu.active = member;
}

static void go_to_command(int way)
{
    u8 *hand = &battle_menu.command_hand[battle_menu.active];

    BattleGfxHandSound();
    *hand = (u8)((*hand + MENU_COMMANDS + way) % MENU_COMMANDS);
    battle_menu.command_hand_redraw = true;
}

static void begin_attack(void)
{
    BattleGfxHelpMessage11(HELP_NONE);
    battle_menu.command_hand_redraw = true;
    battle_targets.order = ORDER_ATTACK;
    battle_targets.kind = REACH_ONE_ENEMY;
    BattleGfxFindTargets(battle_menu.active, REACH_ONE_ENEMY, 0);
    battle_targets.changed = true;
    battle_targets.picking = true;
}

/* An enemy that lets nobody go does not let anybody use a technique either. */
static bool techniques_are_barred(void)
{
    for (unsigned enemy = 0; enemy < BATTLE_ENEMIES; enemy++) {
        for (unsigned n = 0; n < SPECIAL_ENEMIES && battle_request.enemies[enemy].there; n++) {
            if (special_enemies[n].kind == battle_request.enemies[enemy].kind
                && special_enemies[n].wish == WISH_NO_ESCAPE) {
                return true;
            }
        }
    }
    return false;
}

static void open_techniques(void)
{
    if (techniques_are_barred()) {
        return;
    }
    battle_menu.panel_held = false;
    battle_menu.techniques_checked = false;
    battle_menu.technique = TECHNIQUE_NONE;
    battle_targets.order = ORDER_TECHNIQUE;
    battle_menu.level = LEVEL_TECHNIQUES;
    battle_menu.frame_wanted = true;
}

/* Nor are there any items where nobody can run. */
static void open_items(void)
{
    if (no_escape) {
        return;
    }
    battle_menu.panel_held = false;
    battle_targets.order = ORDER_ITEM;
    battle_menu.level = LEVEL_ITEMS;
    BattleGfxDrawItemList();
    BattleGfxShowWindowText(PAGE_ITEMS);
    show_list();
}

static void pick_command(void)
{
    battle_targets.framed = FIGHTER_NONE;
    switch ((MenuCommand)battle_menu.command_hand[battle_menu.active]) {
    case COMMAND_ATTACK:
        begin_attack();
        break;
    case COMMAND_TECHNIQUE:
        open_techniques();
        break;
    default:
        open_items();
        break;
    }
}

static void command_buttons(void)
{
    battle_menu.panel_held = false;
    battle_waits = false;
    if (battle_menu.keeps_command && pressed(BUTTON_X)) {
        battle_menu.quick_attack = true;
        battle_menu.command_hand[battle_menu.active] = COMMAND_ATTACK;
        pick_command();
    } else if (pressed(BUTTON_LEFT)) {
        go_to_window(-1);
    } else if (pressed(BUTTON_UP)) {
        go_to_command(-1);
    } else if (pressed(BUTTON_DOWN)) {
        go_to_command(1);
    } else if (pressed(BUTTON_RIGHT)) {
        go_to_window(1);
    } else if (pressed(BUTTON_A)) {
        BattleGfxHandSound();
        pick_command();
    }
}

/* From a list back to the commands. */
static void leave_list(void)
{
    BattleGfxClearWindowLayer();
    battle_menu.level = LEVEL_COMMANDS;
    battle_menu.drawn = WINDOW_NONE;
}

/* ---- the techniques ---- */

/* The hand goes back in the list, `step` entries at a time, past what it cannot stop at, and the list goes along when
   it leaves the window. */
static void technique_back(int step)
{
    int columns = (int)list_columns();
    ListPlace *hand = &battle_menu.technique_hand[battle_menu.active];
    int from = hand->top * columns + hand->row, line = from, row;

    do {
        line -= step;
        if (line < 0) {
            return;
        }
    } while (!technique_line_stops_hand(battle_menu.active, (unsigned)line));
    row = hand->row - (from - line);
    if (row < 0 && hand->top == 0) {
        return;
    }
    for (; row < 0; row += columns) {
        hand->top--;
    }
    hand->row = (u8)row;
}

static void technique_on(int step)
{
    int columns = (int)list_columns(), in_view = (int)list_rows_in_view();
    ListPlace *hand = &battle_menu.technique_hand[battle_menu.active];
    int from = hand->top * columns + hand->row, line = from, row;

    do {
        line += step;
        if (line >= technique_list_length[battle_menu.active]) {
            return;
        }
    } while (!technique_line_stops_hand(battle_menu.active, (unsigned)line));
    row = hand->row + (line - from);
    for (; row >= in_view; row -= columns) {
        hand->top++;
    }
    hand->row = (u8)row;
}

static void pick_technique(void)
{
    const TechniqueEntry *technique = technique_at_hand();

    if (battle_menu.techniques_checked && technique != NULL && !technique->unusable) {
        look_for_targets(technique->reach);
    }
}

static void technique_buttons(void)
{
    int line = (int)list_columns();

    if (pressed(BUTTON_A)) {
        BattleGfxHandSound();
        pick_technique();
    } else if (pressed(BUTTON_B)) {
        BattleGfxHandSound();
        leave_list();
        battle_menu.technique_hand[battle_menu.active] = battle_menu.technique_place_kept[battle_menu.active];
    } else if (pressed(BUTTON_UP)) {
        BattleGfxHandSound();
        technique_back(line);
    } else if (pressed(BUTTON_DOWN) && !pressed(BUTTON_LEFT)) {
        BattleGfxHandSound();
        technique_on(line);
    } else if (pressed(BUTTON_LEFT)) {
        BattleGfxHandSound();
        technique_back(1);
    } else if (pressed(BUTTON_RIGHT)) {
        BattleGfxHandSound();
        technique_on(1);
    }
}

/* ---- the items ---- */

static void pick_item(void)
{
    unsigned place = battle_menu.item_hand.top + battle_menu.item_hand.row;
    const BattleItem *item;

    if (place >= BATTLE_ITEMS) {
        return;
    }
    item = &battle_items[place];
    if (!item->unusable && item->count != 0) {
        battle_menu.item = (u8)place;
        look_for_targets(item->reach);
    }
}

/* A line up. At the first line of the window the list goes along instead. */
static void item_line_up(void)
{
    u8 *row = &battle_menu.item_hand.row, step = (u8)list_columns();

    if (*row < step) {
        BattleGfxItemListUp();
    } else {
        *row -= step;
    }
}

static void item_line_down(void)
{
    u8 *row = &battle_menu.item_hand.row, step = (u8)list_columns();

    if (*row + step >= (int)list_rows_in_view()) {
        BattleGfxItemListDown();
    } else {
        *row += step;
    }
}

/* A window's height at once. L and R together are held to run away, and turn no page. */
static void item_pages(void)
{
    unsigned in_view = list_rows_in_view(), top = battle_menu.item_hand.top;
    bool runs = (battle_buttons.held & (BUTTON_L | BUTTON_R)) == (BUTTON_L | BUTTON_R);

    if (runs || !pressed(BUTTON_L | BUTTON_R)) {
        return;
    }
    BattleGfxHandSound();
    if (pressed(BUTTON_L)) {
        top = top + in_view < LAST_ITEM_TOP ? top + in_view : LAST_ITEM_TOP;
    } else {
        top = top > in_view ? top - in_view : 0;
    }
    battle_menu.item_hand.top = (u8)top;
    BattleGfxDrawItemList();
}

static void item_buttons(void)
{
    if (battle_menu.item_window_redraw) {
        battle_menu.item_window_redraw = false;
        BattleGfxDrawItemList();
    }
    if (pressed(BUTTON_A)) {
        BattleGfxHandSound();
        pick_item();
    } else if (pressed(BUTTON_B)) {
        BattleGfxHandSound();
        leave_list();
        battle_menu.item_hand_drawn = (ListPlace){ WINDOW_NONE, WINDOW_NONE };
    } else if (pressed(BUTTON_UP) || pressed(BUTTON_LEFT)) {
        BattleGfxHandSound();
        item_line_up();
    } else if (pressed(BUTTON_DOWN) || pressed(BUTTON_RIGHT)) {
        BattleGfxHandSound();
        item_line_down();
    } else {
        item_pages();
    }
}

/* ---- the target ---- */

/* The choice is given up: back to where it began. */
static void leave_targets(void)
{
    battle_targets.hand = 0;
    battle_targets.picking = false;
    battle_menu.quick_attack = false;
    bring_list_back();
    if (battle_menu.level == LEVEL_COMMANDS) {
        battle_menu.command_hand_redraw = true;
    }
    menu_sprite_count = 0;
}

/*
 * @routine C1:176C BattleGfxNextTarget, C1:1786 BattleGfxPreviousTarget
 * WHAT IT DOES: Points at the next target that can be chosen, or at the one before, round the list and past empty
 *   places.
 */
static void BattleGfxNextTarget(int way)
{
    unsigned place = battle_targets.hand;

    battle_targets.changed = true;
    BattleGfxHandSound();
    for (unsigned n = 0; n < FIGHTERS; n++) {
        place = (unsigned)((int)place + FIGHTERS + way) % FIGHTERS;
        if (battle_targets.found[place] != FIGHTER_NONE) {
            battle_targets.hand = (u8)place;
            battle_targets.shown[0] = battle_targets.found[place];
            return;
        }
    }
}

/*
 * @routine C1:174E BattleGfxTakeHelper
 * WHAT IT DOES: Takes a member who helps with a combined technique out of the menu: this time there is no order of
 *   their own.
 */
static void BattleGfxTakeHelper(u8 member)
{
    if (!is_member(member)) {
        return;
    }
    if (battle_menu.window_open[member]) {
        battle_menu.window_open[member] = false;
        battle_menu.windows_open--;
    }
    if (member_orders[member].menu == MENU_OPEN) {
        member_orders[member].menu = MENU_WAITS;
    }
}

/* A technique's part of an order: where it stands in the list is kept if the player wants it, and those who help lose
   their own turn. */
static void order_technique(MemberOrder *order)
{
    const TechniqueEntry *technique = technique_at_hand();
    u8 member = battle_menu.active;

    if (technique == NULL) {
        return;
    }
    order->number = technique->number;
    for (unsigned n = 0; n < COUNT(order->partners); n++) {
        order->partners[n] = technique->partners[n];
        BattleGfxTakeHelper(technique->partners[n]);
    }
    if (battle_menu.keeps_lists) {
        battle_menu.technique_place_kept[member] = battle_menu.technique_hand[member];
        battle_menu.technique_kept[member] = technique->number;
    }
}

/* An item is taken at once. */
static void order_item(MemberOrder *order)
{
    BattleItem *item = &battle_items[battle_menu.item];

    order->number = item->item;
    item->count--;
    battle_menu.item_hand_drawn = (ListPlace){ WINDOW_NONE, WINDOW_NONE };
    if (!battle_menu.keeps_lists) {
        battle_menu.item_hand = (ListPlace){ 0, 0 };
    }
}

/* The command stays for the member's next turn, or all hands go back to the first one. */
static void keep_command(void)
{
    battle_menu.command_kept[battle_menu.active] = battle_menu.command_hand[battle_menu.active];
    if (!battle_menu.keeps_command) {
        for (unsigned member = 0; member < MEMBERS; member++) {
            battle_menu.command_hand[member] = battle_menu.command_kept[member] = COMMAND_ATTACK;
        }
    }
}

/*
 * @routine C1:161A BattleGfxGiveOrder
 * WHAT IT DOES: The target is taken: writes the member's order down for the battle's rules and closes the window.
 * HOW: The command is kept for the next turn unless the attack's own button was used. The first window that is still
 *   open becomes the active one.
 */
static void BattleGfxGiveOrder(void)
{
    u8 member = battle_menu.active;
    MemberOrder order = {
        .menu = MENU_ANSWERED, .kind = battle_targets.order, .target = battle_targets.shown[0],
        .partners = { FIGHTER_NONE, FIGHTER_NONE }
    };

    battle_menu.put_aside = false;
    battle_menu.panel_held = false;
    battle_targets.picking = false;
    battle_targets.hand = 0;
    if (order.kind == ORDER_TECHNIQUE) {
        order_technique(&order);
    } else if (order.kind == ORDER_ITEM) {
        order_item(&order);
    }
    if (!battle_menu.quick_attack) {
        keep_command();
    }
    battle_menu.quick_attack = false;

    member_orders[member] = order;
    if (command_queue.length < MEMBERS) {
        command_queue.members[command_queue.length++] = member;
        command_queue.members[command_queue.length] = FIGHTER_NONE;
    }
    battle_menu.level = LEVEL_COMMANDS;
    battle_menu.drawn = WINDOW_DRAW_AGAIN;
    battle_menu.window_open[member] = false;
    battle_menu.windows_open--;
    battle_menu.active = first_open_window();
    battle_waits = false;
}

/*
 * @routine C1:15E8 BattleGfxTargetButtons
 * WHAT IT DOES: Does what the buttons ask for while a target is picked.
 * HOW: Who can be a target is found out anew each time. Two buttons take the one that is pointed at. A group that is as
 *   it is cannot be changed; else the hand goes to the next one or to the one before.
 */
static void BattleGfxTargetButtons(void)
{
    BattleGfxFindTargets(battle_menu.active, battle_targets.kind, 0);
    if (battle_targets.nobody) {
        leave_targets();
    } else if (pressed(BUTTON_B)) {
        BattleGfxHandSound();
        leave_targets();
    } else if (pressed(BUTTON_A | BUTTON_X)) {
        BattleGfxHandSound();
        BattleGfxGiveOrder();
    } else if (!battle_targets.whole_group && pressed(BUTTON_DOWN | BUTTON_RIGHT)) {
        BattleGfxNextTarget(1);
    } else if (!battle_targets.whole_group && pressed(BUTTON_UP | BUTTON_LEFT)) {
        BattleGfxNextTarget(-1);
    }
}

/*
 * @routine C1:1153 BattleGfxMenuButtons
 * WHAT IT DOES: Does what the buttons ask for in the battle's menu.
 * HOW: Items that were won meanwhile come into the list first. Without an active window nothing more happens. While a
 *   target is picked the buttons are for that, and else for the menu's level. Time stands still in the lists if the
 *   player has it so.
 */
void BattleGfxMenuButtons(void)
{
    BattleGfxHandItemBack();
    if (!is_member(battle_menu.active)) {
        battle_buttons.presses = 0;
        return;
    }
    if (battle_targets.picking) {
        BattleGfxTargetButtons();
        return;
    }
    if (battle_menu.level == LEVEL_COMMANDS) {
        command_buttons();
        return;
    }
    battle_waits = battle_menu.waits_in_lists;
    if (battle_menu.level == LEVEL_TECHNIQUES) {
        technique_buttons();
    } else {
        item_buttons();
    }
}
