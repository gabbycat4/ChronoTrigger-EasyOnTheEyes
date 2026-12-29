/* party_panel.c: the panel of a battle: the party's names, hit points, magic points and gauges, and the names of the
   enemies. */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "data/btlgfx_windows_tables.h"

enum {
    LETTER_GAUGE_LEFT = 0x5D, LETTER_GAUGE_RIGHT = 0x5E, LETTER_SIGN = 0x5F,    /* the sign behind a number */
    LETTER_H = 0x64, LETTER_M = 0x65, LETTER_P = 0x66,
    LETTER_GAUGE_EMPTY = 0x67           /* and eight more, the last of them full */
};

/* The columns by the way the gauges are shown. Without gauges there is room for the most hit points. */
typedef struct PanelColumns { u8 name, hp_heading, mp_heading, hp, mp, gauge; } PanelColumns;
enum { HP_CELLS = 3, SIGN_AT = HP_CELLS, MOST_AT = HP_CELLS + 1, MP_CELLS = 2, GAUGE_CELLS = 4 };
static const PanelColumns columns_by_gauges[] = {
    [GAUGES_NONE] = { .name = 13, .hp_heading = 20, .mp_heading = 29, .hp = 20, .mp = 29, .gauge = 0 },
    [GAUGES_WITH_NAMES] = { .name = 20, .hp_heading = 13, .mp_heading = 17, .hp = 13, .mp = 17, .gauge = 25 },
    [GAUGES_AT_THE_END] = { .name = 13, .hp_heading = 19, .mp_heading = 23, .hp = 19, .mp = 23, .gauge = 25 }
};

static const PanelColumns *panel_columns(void) { return &columns_by_gauges[battle_menu.gauges]; }

static void put(unsigned row, unsigned column, u8 letter, u8 colour)
{
    put_letter(PAGE_PANEL, row, column, letter, colour);
}

static void put_headings(void)
{
    const PanelColumns *at = panel_columns();

    put(0, at->hp_heading, LETTER_H, TEXT_WHITE);
    put(0, at->hp_heading + 1u, LETTER_P, TEXT_WHITE);
    put(0, at->mp_heading, LETTER_M, TEXT_WHITE);
    put(0, at->mp_heading + 1u, LETTER_P, TEXT_WHITE);
}

/* A member is in danger who has fallen, or who has no more than an eighth of the hit points left; that blinks. */
static u8 danger_colour(const Fighter *fighter)
{
    bool low = fighter->hp <= fighter->hp_most / 8 && battle_menu.low_life_blink;

    return fighter->hp == 0 || low ? TEXT_YELLOW : TEXT_WHITE;
}

static void put_three_digits(unsigned row, unsigned column, u16 number, u8 colour)
{
    NumberLetters letters = BattleGfxThreeDigits(number);

    BattleGfxBlankZeros(&letters);
    window_letters(PAGE_PANEL, row, column, &letters.digits[1], HP_CELLS, colour);
}

/* A member's hit points and magic points, over those that are there. */
static void put_points(unsigned member)
{
    const Fighter *fighter = &fighters[member];
    const PanelColumns *at = panel_columns();
    unsigned row = 2 * member + 1;
    u8 colour = danger_colour(fighter);
    NumberLetters magic = BattleGfxTwoDigits(fighter->mp);

    put_three_digits(row, at->hp, fighter->hp, colour);
    if (battle_menu.gauges == GAUGES_NONE) {
        put(row, at->hp + SIGN_AT, 0xE0, colour);
        put_three_digits(row, at->hp + MOST_AT, fighter->hp_most, colour);
    } else {
        put(row, at->hp + SIGN_AT, LETTER_SIGN, colour);
    }
    BattleGfxBlankZeros(&magic);
    window_letters(PAGE_PANEL, row, at->mp, &magic.digits[2], MP_CELLS, colour);
}

/*
 * @routine C1:06F0 BattleGfxDrawGauge
 * WHAT IT DOES: Draws a member's gauge: four cells that fill as the member's turn comes nearer.
 * HOW: What is left of the wait, over the whole of it, gives the part that is empty, in 32 steps, eight to a cell. The
 *   gauge is yellow while the member waits and white when it is full.
 */
static void BattleGfxDrawGauge(unsigned member)
{
    enum { STEPS = 32, CELL_STEPS = STEPS / GAUGE_CELLS };
    unsigned wait = gauge_wait_shown[member], length = gauge_length_shown[member];
    unsigned empty = length == 0 ? 0 : wait * 256 / length / CELL_STEPS;
    unsigned steps = empty < STEPS ? STEPS - empty : 0;
    u8 colour = wait != 0 ? TEXT_YELLOW : TEXT_WHITE;

    for (unsigned cell = 0; cell < GAUGE_CELLS; cell++) {
        unsigned full = steps < CELL_STEPS ? steps : CELL_STEPS;

        put(2 * member + 1, panel_columns()->gauge + 1 + cell, (u8)(LETTER_GAUGE_EMPTY + full), colour);
        steps -= full;
    }
}

static void put_member(unsigned member)
{
    const PanelColumns *at = panel_columns();

    window_name(PAGE_PANEL, member, at->name, &member_name_rows[member], MEMBER_NAME_LETTERS, TEXT_YELLOW);
    put_points(member);
    if (battle_menu.gauges != GAUGES_NONE) {
        put(2 * member + 1, at->gauge, LETTER_GAUGE_LEFT, TEXT_WHITE);
        put(2 * member + 1, at->gauge + 1u + GAUGE_CELLS, LETTER_GAUGE_RIGHT, TEXT_WHITE);
        BattleGfxDrawGauge(member);
    }
}

/* The names of up to three kinds of enemies, without gaps between them. */
static void put_enemy_names(void)
{
    enum { COLUMN = 1 };
    unsigned line = 0;

    for (unsigned n = 0; n < LISTED_KINDS; n++) {
        if (listed_kind_counts[n] != 0) {
            window_name(PAGE_PANEL, line, COLUMN, &kind_name_rows[n], KIND_NAME_LETTERS, TEXT_WHITE);
            line++;
        }
    }
}

/*
 * @routine C1:0299 BattleGfxDrawPanel
 * WHAT IT DOES: Draws the whole panel: the headings, every member's name, points and gauge, the names of the enemies,
 *   and the command windows that are open.
 * HOW: Where the columns stand depends on how the gauges are shown. While a list has made way for the choice of a
 *   target, the name of the member who is pointed at is marked and no window is drawn, and that is done anew in each
 *   turn. Else the first open window becomes the active one if the one before has closed.
 */
void BattleGfxDrawPanel(void)
{
    window_page_clear(PAGE_PANEL);
    put_headings();
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (figures[member].present) {
            put_member(member);
        }
    }
    put_enemy_names();
    if (battle_menu.windows_open == 0) {
        return;
    }
    if (battle_menu.put_aside) {
        if (battle_targets.shown[0] != battle_targets.framed) {
            battle_menu.drawn = WINDOW_DRAW_AGAIN;
            BattleGfxWhitenName(battle_targets.shown[0]);
        }
        return;
    }
    if (battle_menu.level != LEVEL_COMMANDS) {
        return;
    }
    if (!is_member(battle_menu.active) || !battle_menu.window_open[battle_menu.active]) {
        battle_menu.active = first_open_window();
    }
    for (u8 member = 0; member < MEMBERS; member++) {
        if (battle_menu.window_open[member]) {
            BattleGfxWriteCommands(member);
        }
    }
    BattleGfxDrawCommandWindows();
}

/*
 * @routine C1:05A7 BattleGfxRefreshPanel
 * WHAT IT DOES: Brings the points of one member and all the gauges in the panel up to date.
 * HOW: Each call takes the next member's points. They stay as they are while the third command window lies over
 *   them, which it does where the points stand before the names.
 */
void BattleGfxRefreshPanel(void)
{
    bool covered = battle_menu.window_open[MEMBERS - 1] && !battle_menu.panel_held
                && battle_menu.gauges == GAUGES_WITH_NAMES;

    if (!covered) {
        battle_menu.panel_turn = battle_menu.panel_turn >= MEMBERS - 1 ? 0 : (u8)(battle_menu.panel_turn + 1);
        if (figures[battle_menu.panel_turn].present) {
            put_points(battle_menu.panel_turn);
        }
    }
    for (unsigned member = 0; member < MEMBERS && battle_menu.gauges != GAUGES_NONE; member++) {
        if (figures[member].present) {
            BattleGfxDrawGauge(member);
        }
    }
}
