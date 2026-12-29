/* item_use.c: using an item in the menus: on whom, what it does, and what is left; and the facts of something to
   wear. */
#include <string.h>

#include "data/field_numbers_tables.h"
#include "menu/menu_party.h"
#include "menu/menu_tech.h"

enum { LINE_WINDOW = 1 << 2 };          /* of menu_lines_on: the small window is open */

/* The hand's places at the three characters begin here. */
static u8 first_member_place(void) { return 12; }

/*
 * @routine C2:AFB5 MenuItemWindowPlace
 * WHAT IT DOES: Shifts the columns so that the small window stands where it does not hide the item.
 * HOW: The window is drawn at the left of the pages' lower half. On the lines between the two edges the columns of that
 * side show it: down from there, and on the right side across as well.
 */
static void MenuItemWindowPlace(void)
{
    enum { RIGHT = 16, COLUMNS = 14, ACROSS = 0x90, DOWN = 0xAF };

    MenuShiftsOff(SHIFTS_THIRD, false);
    MenuShiftsOff(SHIFTS_THIRD, true);
    MenuShiftColumns(SHIFTS_THIRD, true, RIGHT, COLUMNS, SHOW_1 | SHOW_2, ACROSS);
    MenuShiftColumns(SHIFTS_THIRD, false, RIGHT, COLUMNS, SHOW_1 | SHOW_2, DOWN);
}

/* ---- the facts of something to wear ---- */

/*
 * @routine C2:AEB6 MenuItemWearers
 * WHAT IT DOES: Lists the names of those who can wear the item, of all who have joined.
 */
static void MenuItemWearers(void)
{
    enum { FIRST_CHARACTER = 0x80 };
    u8 wearers = item_facts[item_chosen].wearers & game.joined;
    unsigned names = 0;

    memset(text_names, 0, sizeof text_names);
    for (unsigned character = 0; character < CHARACTERS; character++) {
        if ((wearers & FIRST_CHARACTER >> character) != 0) {
            memcpy(text_names[names++], game.names[character], sizeof text_names[0]);
        }
    }
}

/*
 * @routine C2:AF0B MenuItemStrength
 * WHAT IT DOES: Gets the item's strength ready for the window, and the word for what it is the strength of. An
 * accessory has none: blanks are written over the number.
 */
static void MenuItemStrength(void)
{
    enum { TEXT_ATTACK = 57, TEXT_DEFENCE = 58, WORD_WIDTH = 11 };
    static const u8 blanks[] = {
        TEXT_BLANKS, WORD_WIDTH, TEXT_NEW_LINE, TEXT_NEW_LINE, TEXT_BLANKS, WORD_WIDTH, TEXT_END
    };
    Bytes word;

    switch (MenuItemClass(item_chosen)) {
    case CLASS_WEAPON:
        word = block(&menu_texts, TEXT_ATTACK);
        break;
    case CLASS_ARMOUR: case CLASS_HELMET:
        word = block(&menu_texts, TEXT_DEFENCE);
        break;
    default:
        word = (Bytes){ blanks, sizeof blanks };
        break;
    }
    text_count = item_facts[item_chosen].strength;
    memset(work_text, TEXT_END, sizeof work_text);
    memcpy(work_text, word.at, word.size < sizeof work_text ? word.size : sizeof work_text - 1);
}

/*
 * @routine C2:AE91 MenuItemFacts
 * WHAT IT DOES: Opens the window with the facts of something to wear: its strength, and who can wear it.
 */
void MenuItemFacts(void)
{
    MenuItemWindowPlace();
    MenuItemWearers();
    MenuItemStrength();
    MenuCommandsRun(LIST_ITEM_FACTS);
    menu_lines_on |= LINE_WINDOW;
    MenuShow(SHOW_LAYER_1_LOWER);
}

/* ---- the window with the characters ---- */

/*
 * @routine C2:AFED MenuItemDrawMembers
 * WHAT IT DOES: Draws the characters of the active party in the small window, each with their figure.
 */
static void MenuItemDrawMembers(void)
{
    enum { FIRST_ROW = 30, ROWS_APART = 5, FIRST_LINE = 120, LINES_APART = 40, RIGHT = 228 };

    for (u8 row = 0; row < PARTY && row < party_count; row++) {
        member_row = row;
        if (MenuCopyChosenMember()) {
            MenuDrawMemberWindow(menu_at(LAYER_1, 0, FIRST_ROW + row * ROWS_APART));
            MenuTargetFigure(RIGHT, (s16)(FIRST_LINE + row * LINES_APART));
        }
    }
    MenuShow(SHOW_LAYER_1_LOWER);
}

/*
 * @routine C2:AF42 MenuItemOpenMembers
 * WHAT IT DOES: Opens the window with the characters an item can be used on. The hand goes to the first of them.
 */
static void MenuItemOpenMembers(void)
{
    menu_cursor = first_member_place();
    second_hand_row = first_member_place();
    target_first_row = first_member_place();
    scroll_bar_off = true;
    MenuCommandsRun(LIST_ITEM_MEMBERS);
    MenuCharactersHide();
    menu_figures[FIGURE_ALONE].hidden = true;
    MenuItemWindowPlace();
    MenuItemDrawMembers();
    MenuFiguresTaskStart();
    target_row = 0;
    target_can_use = false;
    menu_lines_on |= LINE_WINDOW;
}

/*
 * @routine C2:B1C7 MenuItemCloseMembers
 * WHAT IT DOES: Closes the window with the characters. The hand goes back to the bag.
 */
static void MenuItemCloseMembers(void)
{
    MenuCursorSound();
    menu_cursor = bag_cursor;
    menu_lines_on &= (u8)~LINE_WINDOW;
    scroll_bar_off = false;
    MenuCharactersHide();
    MenuTasksStop(SLOT_BIT(SLOT_SECOND_HAND));
    MenuShow(SHOW_LAYER_2_SCREEN);
}

/* ---- what an item does ---- */

typedef enum ItemWork { WORK_NONE, WORK_HEALS, WORK_RAISES } ItemWork;

/*
 * @routine C2:B10D MenuDrawEffect
 * @routine C2:B149 MenuEffectFillBoth
 * @routine C2:B154 MenuEffectFillHitPoints
 * @routine C2:B15F MenuEffectSomeMagicPoints
 * @routine C2:B16F MenuEffectSomeHitPoints
 * WHAT IT DOES: Draws one of four effects by chance: of a hundred times five fill hit points and magic points, fifteen
 * the hit points, thirty give 30 magic points and the rest 50 hit points.
 */
static void MenuDrawEffect(void)
{
    enum { HUNDRED = 100, WHOLE = 256 };
    static const u8 chance_limits[] = { 5, 20, 50, HUNDRED };
    static const Healing effects[] = {
        { .hp = true, .mp = true, .everything = true, .always_the_same = true },
        { .hp = true, .everything = true, .always_the_same = true },
        { .mp = true, .always_the_same = true, .strength = 10, .times = 3 },
        { .hp = true, .always_the_same = true, .strength = 50, .times = 1 }
    };
    unsigned chance = random_numbers[menu_frame_count] * HUNDRED / WHOLE;
    unsigned effect = 0;

    while (chance >= chance_limits[effect]) {
        effect++;
    }
    healing = effects[effect];
}

/*
 * @routine C2:B107 MenuItemUseByChance
 * @routine C2:B17F MenuItemUseToHeal
 * @routine C2:B1F8 MenuItemUseShelter
 * @routine C2:B0FA MenuHighestBit
 * WHAT IT DOES: Lays out what an item does. It heals, by its amount or by chance; the shelter heals the whole party of
 * everything it lacks; or it raises a figure of a character for good. What gives states does nothing here.
 * HOW: Hit points come in fifties and magic points in tens, always the same.
 */
static ItemWork work_of(u8 item)
{
    const ItemUse *use = &item_uses[item - FIRST_USED_ITEM];
    bool all = (use->reach & REACH_KIND) == REACH_OWN_SIDE;

    healing = (Healing){ 0 };
    if ((use->kind & USE_HEALS) != 0) {
        healing = (Healing){
            .hp = (use->heals & HEALS_HP) != 0, .mp = (use->heals & HEALS_MP) != 0, .for_all = all,
            .everything = use->amount == HEALS_ALL, .always_the_same = true, .strength = use->strength,
            .times = use->amount
        };
        return WORK_HEALS;
    }
    if ((use->kind & USE_GIVES_STATE) != 0) {
        return WORK_NONE;
    }
    if ((use->kind & USE_BY_CHANCE) != 0) {
        MenuDrawEffect();
        return WORK_HEALS;
    }
    if ((use->kind & USE_SHELTER) != 0) {
        healing = (Healing){
            .hp = true, .mp = true, .for_all = true, .everything = use->amount == HEALS_ALL, .always_the_same = true,
            .strength = use->strength, .times = use->amount
        };
        return WORK_HEALS;
    }
    return WORK_RAISES;
}

/* ---- figures raised for good ---- */

enum { ITEM_RAISES_POWER = 0xCD, ITEM_RAISES_MAGIC = 0xCE };            /* and the one behind them the speed */

static u8 *raised_by(u8 item, Abilities *of)
{
    return item == ITEM_RAISES_POWER ? &of->power : item == ITEM_RAISES_MAGIC ? &of->magic : &of->speed;
}

/*
 * @routine C2:B24A MenuItemMoveMember
 * @routine C2:B275 MenuItemAbilityCanRise
 * WHAT IT DOES: Keeps the hand among the characters while one is chosen whose figure is to be raised, and finds out
 * whether it can still rise, without what gear adds.
 */
static void MenuItemMoveMember(u8 item)
{
    enum { MOST = 99, MOST_SPEED = 16 };
    u8 most = item == ITEM_RAISES_POWER || item == ITEM_RAISES_MAGIC ? MOST : MOST_SPEED;

    MenuTargetKeepHand();
    member_row = target_row;
    target_can_use = MenuCopyChosenMember() && *raised_by(item, &member_copy.abilities) < most;
}

/*
 * @routine C2:B2A7 MenuItemAbilityRise
 * WHAT IT DOES: Raises a figure of the chosen character by one, and what they had of it from level 1 on as well, so
 * that it stays when levels are gained. Then their values are worked out again.
 */
static void MenuItemAbilityRise(u8 item)
{
    enum { MOST_GAINED = 99 };
    Character *of = &game.characters[member_list[target_row] % CHARACTERS];
    u8 *raised = raised_by(item, &of->raised);

    ++*raised_by(item, &of->abilities);
    if (*raised < MOST_GAINED) {
        ++*raised;
    }
    member_row = target_row;
    (void)MenuCopyChosenMember();
    MenuUpdateMemberValues();
}

/* ---- the using ---- */

/*
 * @routine C2:B31C MenuItemUsed
 * WHAT IT DOES: Takes the item that was used out of the bag and draws bag and characters again. Whether any are left.
 * HOW: The item whose effect is a matter of chance gets its next one at once. When the last is gone nothing more can be
 * done.
 */
static bool MenuItemUsed(u8 item)
{
    bool left;

    if ((item_uses[item - FIRST_USED_ITEM].kind & (USE_HEALS | USE_GIVES_STATE | USE_BY_CHANCE)) == USE_BY_CHANCE) {
        MenuDrawEffect();
    }
    MenuBagTake(item, 1);
    MenuItemListRedrawRow();
    left = game.bag_counts[item_place] != 0;
    if (!left) {
        healing = (Healing){ 0 };
    }
    MenuHelpShow(game.bag_items[item_place]);
    MenuItemDrawMembers();
    return left;
}

/*
 * @routine C2:B0AB MenuItemUse
 * @routine C2:B18B MenuItemHealMembers
 * @routine_jp C2:B18E MenuItemHealMembersJp
 * @routine C2:B200 MenuItemRaiseAbility
 * WHAT IT DOES: Uses the item in item_chosen: the player chooses on whom, again and again, until they have done with
 * it. Where it would do nothing there is the sound of refusal.
 */
Flow MenuItemUse(void)
{
    enum { OPEN, CHOOSING, HEALING, RAISING };
    struct { u8 item, work; bool none_left; } *k;
    FlowStep *step = FLOW_ENTER(k);

    switch (step->at) {
    case OPEN:
        k->item = item_chosen;
        k->work = work_of(k->item);
        if (k->work == WORK_NONE) {
            return flow_done();
        }
        MenuItemOpenMembers();
        if (healing.for_all) {
            MenuStartAllHands();
        }
        step->at = CHOOSING;
        return flow_wait();
    case CHOOSING:
        MenuReadButtons();
        if (k->work == WORK_HEALS) {
            MenuTargetMove();
        } else {
            MenuItemMoveMember(k->item);
        }
        if ((menu_buttons & MENU_CANCEL) != 0) {
            MenuItemCloseMembers();
            return flow_done();
        }
        if ((menu_buttons & MENU_CONFIRM) == 0) {
            return flow_wait();
        }
        if (!target_can_use || k->none_left) {
            MenuSoundOne();
            return flow_wait();
        }
        step->at = k->work == WORK_HEALS ? HEALING : RAISING;
        break;
    default:
        break;
    }

    if (step->at == HEALING) {
        if (MenuHealAndShow() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
    } else {
        if (MenuShowRise() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        MenuItemAbilityRise(k->item);
    }
    k->none_left = !MenuItemUsed(k->item);
    step->at = CHOOSING;
    return flow_wait();
}
