/* tech_steps.c: the steps of the technique screen: choosing a character, one of their techniques, and whom to heal with
   it. */
#include "menu/menu_party.h"
#include "menu/menu_tech.h"

u8 tech_user_row;

/* ---- a character ---- */

/*
 * @routine C2:B35D MenuTechsBegin
 * WHAT IT DOES: Step 0 of the technique screen: opens it.
 */
Flow MenuTechsBegin(void)
{
    MenuCursorSound();
    menu_step++;
    MenuTechOpen();
    return FLOW_DONE;
}

/*
 * @routine C2:B520 MenuTechsMoveMember
 * WHAT IT DOES: Moves the hand along the characters, with their list at its edges, and chooses single, double or triple
 * techniques with left and right. Then the list of the one under the hand is written.
 */
static Flow MenuTechsMoveMember(void)
{
    enum { MOVE, GLIDE, MOVED };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == MOVE) {
        bool scrolls;

        if ((pressed_directions & PRESSED_RIGHT) != 0) {
            tech_kind = (tech_kind + 1) % TECH_KINDS;
        } else if ((pressed_directions & PRESSED_LEFT) != 0) {
            tech_kind = (tech_kind + TECH_KINDS - 1) % TECH_KINDS;
        }
        scrolls = MenuListEdge();
        repeat_afresh = false;
        step->at = scrolls ? GLIDE : MOVED;
    }
    if (step->at == GLIDE && MenuTechScrollMembers() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    tech_member_cursor = menu_cursor - TECH_MEMBER_PLACES;
    MenuTechListChoose();
    MenuTechMarkKind();
    MenuTechNameKind();
    MenuShow(SHOW_LAYER_1_TEXT);
    MenuShow(SHOW_LAYER_3_SCREEN);
    return flow_done();
}

/*
 * @routine C2:B36D MenuTechsChooseMember
 * WHAT IT DOES: Step 2: the player goes along the characters, and between single, double and triple techniques.
 * HOW: Confirming goes into the list, unless it is empty; cancelling goes back to the first screen. A sound if the
 * choice has changed.
 */
Flow MenuTechsChooseMember(void)
{
    enum { CHOOSING, MOVING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSING) {
        member_before = place_and_member_before;
        MenuReadButtons();
        if ((menu_buttons & MENU_CONFIRM) != 0) {
            if (techs_listed == 0) {
                MenuSoundOne();
                return flow_done();
            }
            MenuCursorSound();
            menu_cursor = tech_first_cursor;
            menu_step++;
            help_text_anew = true;
            MenuTechShowUser();
            MenuTechListBar();
            return flow_done();
        }
        if ((menu_buttons & MENU_CANCEL) != 0) {
            MenuBackToMain();
            return flow_done();
        }
        step->at = MOVING;
    }
    if (MenuTechsMoveMember() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    if (place_and_member_before != member_before) {
        member_before = place_and_member_before;
        MenuCursorSound();
    }
    return flow_done();
}

/*
 * @routine C2:B365 MenuTechsDrawWindows
 * WHAT IT DOES: Step 1: sets up which layers are seen while a character is chosen, and goes on into step 2 at once.
 */
Flow MenuTechsDrawWindows(void)
{
    enum { BEGIN, GOING_ON };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == BEGIN) {
        MenuCommandsRun(LIST_TECH_CHOOSE_LAYERS);
        menu_step++;
        step->at = GOING_ON;
    }
    if (MenuTechsChooseMember() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    return flow_done();
}

/* ---- a technique ---- */

/* Back from the list to the characters. */
static void close_list(void)
{
    MenuTasksStop(SLOT_BIT(SLOT_TEXT));
    MenuCursorSound();
    menu_step--;
    MenuCharactersHide();
    menu_figures[FIGURE_ALONE].hidden = true;
    menu_cursor = tech_member_cursor + TECH_MEMBER_PLACES;
    tech_chosen = 0;
    MenuTechDrawMembers();
    MenuShow(SHOW_LAYER_1_TEXT);
}

/* The technique under the hand can be used here: by somebody of the active party who has the points for it. */
static bool can_be_used(void)
{
    if (member_is_waiting || !tech_for_menu[tech_chosen]) {
        return false;
    }
    tech_user_row = tech_member_row();
    member_row = tech_user_row;
    (void)MenuCopyChosenMember();
    MenuTechCost();
    return member_copy.mp >= text_cost;
}

/* What the technique does, and on to choosing whom it is for. Its strength is the user's magic. */
static void open_targets(void)
{
    enum { FOR_ALL = 0x01 };
    const TechniqueHeal *heal = &menu_technique_heals[tech_chosen];

    healing = (Healing){
        .hp = (heal->heals & HEALS_HP) != 0, .mp = (heal->heals & HEALS_MP) != 0,
        .for_all = (technique_records[tech_chosen].reach & FOR_ALL) != 0,
        .strength = member_copy.with_gear.magic, .times = heal->amount
    };
    MenuTaskHold(SLOT_BAR, true);
    menu_step++;
    menu_cursor = TECH_TARGET_PLACES;
    second_hand_row = TECH_TARGET_PLACES;
    target_first_row = TECH_TARGET_PLACES;
    target_row = 0;
    if (healing.for_all) {
        MenuStartAllHands();
    }
    MenuTechOpenTargets();
}

/*
 * @routine C2:B3AE MenuTechsChooseTech
 * WHAT IT DOES: Step 3: the player goes along the list of techniques and uses one that heals, or goes back to the
 * characters. One that cannot be used gets the sound of refusal.
 */
Flow MenuTechsChooseTech(void)
{
    enum { CHOOSING, MOVING };
    FlowStep *step = FLOW_ENTER_PLAIN();

    if (step->at == CHOOSING) {
        menu_lines_on = TECH_LINES_SCREEN;
        MenuReadButtons();
        if ((menu_buttons & MENU_CONFIRM) != 0) {
            menu_cursor = tech_first_cursor;
            if (can_be_used()) {
                MenuCursorSound();
                open_targets();
            } else {
                MenuSoundOne();
            }
            return flow_done();
        }
        if ((menu_buttons & MENU_CANCEL) != 0) {
            close_list();
            return flow_done();
        }
        step->at = MOVING;
    }
    if (MenuTechListStep() == FLOW_WAITS) {
        return FLOW_WAITS;
    }
    return flow_done();
}

/* ---- whom it is for ---- */

/* Back from those to be healed to the list. */
static void close_targets(void)
{
    MenuCursorSound();
    menu_cursor = tech_first_cursor;
    menu_step--;
    MenuCharactersHide();
    member_row = tech_member_row();
    (void)MenuCopyChosenMember();
    MenuTaskHold(SLOT_BAR, false);
    MenuTasksStop(SLOT_BIT(SLOT_SECOND_HAND));
    MenuShiftColumns(SHIFTS_THIRD, false, TECH_TARGET_COLUMN, TECH_TARGET_COLUMNS, 0, 0);
    MenuShow(SHOW_LAYER_1_TEXT);
}

/* The user's figure raises its arms, and holds that until it stands again. */
static void user_casts(bool casts)
{
    enum { CASTING = 0x10 };
    static const u8 held_steps[CHARACTERS] = { 3, 5, 4, 0, 3, 6, 4 };
    MenuFigure *figure = &menu_figures[FIGURE_ALONE];

    figure->movement = casts ? CASTING : 0;
    figure->once = casts;
    figure->step_after = casts ? held_steps[figure->number % CHARACTERS] : 0;
}

/*
 * @routine C2:B48E MenuTechsChooseTarget
 * WHAT IT DOES: Step 4: the player chooses whom the technique is for, and it is used, or goes back to the list.
 * HOW: The user's figure casts for ten frames; then the healing is shown, and the cost is taken from their magic
 * points.
 */
Flow MenuTechsChooseTarget(void)
{
    enum { CHOOSING, CASTING, HEALING };
    enum { CASTING_FRAMES = 10 };
    FlowStep *step = FLOW_ENTER_PLAIN();
    Character *user;

    switch (step->at) {
    case CHOOSING:
        MenuReadButtons();
        MenuTechCheckTarget();
        if ((menu_buttons & MENU_CONFIRM) == 0) {
            if ((menu_buttons & MENU_CANCEL) != 0) {
                close_targets();
            }
            return flow_done();
        }
        if (!target_can_use) {
            MenuSoundOne();
            return flow_done();
        }
        user_casts(true);
        step->at = CASTING;
        /* fall through */
    case CASTING:
        if (MenuTaskPauseFrames(CASTING_FRAMES) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = HEALING;
        /* fall through */
    case HEALING:
        if (MenuHealAndShow() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        user_casts(false);
        user = &game.characters[member_list[tech_user_row] % CHARACTERS];
        user->mp = user->mp > text_cost ? user->mp - text_cost : 0;
        MenuTechOpenTargets();
    }
    return flow_done();
}
