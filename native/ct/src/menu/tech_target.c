/* tech_target.c: using a technique or an item that heals: choosing whom it is for, and the figures that show it. */
#include "menu/menu_party.h"
#include "menu/menu_tech.h"

enum { WEAK_MOVEMENT = 0x12 };          /* on the knees, with few hit points */

/* ---- the hand on those to be healed ---- */

/*
 * The hand stays on the active party: beyond the last it goes to the first and the other way round. target_row goes by
 * it, with a sound when it is another one.
 */
void MenuTargetKeepHand(void)
{
    u8 before = target_row;

    if (menu_cursor < target_first_row || menu_cursor >= target_first_row + party_count) {
        menu_cursor = (pressed_directions & PRESSED_UP) != 0 ? target_first_row + party_count - 1 : target_first_row;
    }
    target_row = menu_cursor - target_first_row;
    if (target_row != before) {
        MenuCursorSound();
    }
}

static bool would_heal(const Character *who)
{
    return (healing.hp && who->hp < who->hp_most_with_gear) || (healing.mp && who->mp < who->mp_most);
}

/*
 * @routine C2:B83E MenuTargetMove
 * @routine C2:B870 MenuTargetCheck
 * WHAT IT DOES: Keeps the hand on the party while a target is chosen, and finds out whether the technique or item would
 * do anything for the one under it; or for anybody, if it is for all, where there is no choice.
 */
void MenuTargetMove(void)
{
    if (!healing.for_all) {
        MenuTargetKeepHand();
        target_can_use = would_heal(&game.characters[member_list[target_row] % CHARACTERS]);
        return;
    }
    menu_cursor = target_first_row;
    target_row = 0;
    target_can_use = false;
    for (unsigned row = 0; row < party_count; row++) {
        target_can_use = target_can_use || would_heal(&game.characters[member_list[row] % CHARACTERS]);
    }
}

/*
 * @routine C2:B823 MenuTechCheckTarget
 * WHAT IT DOES: While the target of a technique is chosen: whether it would do something for the one under the hand,
 * and whether its user has the magic points for it.
 */
void MenuTechCheckTarget(void)
{
    MenuTargetMove();
    member_row = tech_user_row;
    (void)MenuCopyChosenMember();
    MenuTechCost();
    target_has_points = member_copy.mp >= text_cost;
    target_can_use = target_can_use && target_has_points;
}

/* ---- the figures ---- */

void MenuTargetFigure(s16 x, s16 y)
{
    MenuFigure *figure = &menu_figures[member_copy.number % CHARACTERS];

    figure->x = x;
    figure->y = y;
    figure->movement = hit_points_look != 0 ? WEAK_MOVEMENT : 0;
    figure->once = false;
    figure->hidden = false;
}

/*
 * @routine C2:B9E1 MenuTechShowUser
 * @routine C2:BA09 MenuTechLoadUserFigure
 * WHAT IT DOES: Shows the figure of the one whose techniques are listed beside the first panel, by itself, so that it
 * can act while the other figures are the ones to be healed.
 */
void MenuTechShowUser(void)
{
    member_row = tech_member_row();
    (void)MenuCopyChosenMember();
    menu_figures[FIGURE_ALONE] = (MenuFigure){
        .there = true, .list = FIGURES_CHARACTERS, .number = member_copy.number, .x = 28, .y = 56,
        .facing = menu_figures[member_copy.number % CHARACTERS].facing, .palette = FIGURE_PALETTE + FIGURE_ALONE
    };
    MenuFigureLoad(FIGURE_ALONE);
}

/*
 * @routine C2:BEDC MenuTechDrawTargets
 * WHAT IT DOES: Draws the active characters, whom the technique can be used on, with their points and figures.
 */
static void MenuTechDrawTargets(void)
{
    enum { COLUMN = 17, FIRST_ROW = 33, ROWS_APART = 4, X = 228, FIRST_LINE = 88, LINES_APART = 32 };

    for (u8 row = 0; row < PARTY && row < party_count; row++) {
        member_row = row;
        if (MenuCopyChosenMember()) {
            MenuNameAndColour();
            letter_look = 0;
            menu_base = menu_at(LAYER_1, COLUMN, FIRST_ROW + row * ROWS_APART);
            MenuCommandsRun(LIST_TECH_TARGET);
            MenuTargetFigure(X, (s16)(FIRST_LINE + row * LINES_APART));
        }
    }
}

/*
 * @routine C2:BE79 MenuTechOpenTargets
 * WHAT IT DOES: Shows the party to choose from in place of the list, and again after the technique was used: the user's
 * panel with the points that are left, then those who can be healed.
 */
void MenuTechOpenTargets(void)
{
    enum { PANEL_ROW = 3, DOWN = 0xC7 };

    member_row = tech_member_row();
    (void)MenuCopyChosenMember();
    MenuTechCost();
    MenuTechDrawMember(menu_at(LAYER_1, 5, PANEL_ROW));
    MenuShiftColumns(SHIFTS_THIRD, false, TECH_TARGET_COLUMN, TECH_TARGET_COLUMNS, SHOW_1, DOWN);
    MenuTechDrawTargets();
    target_can_use = false;
    MenuShow(SHOW_LAYER_1_TARGETS);
    MenuShow(SHOW_LAYER_1_SECOND);
}
