/* tech_known.c: the list of a character's techniques: finding which are known, writing their names, what they cost, and
   the lines at the foot of the screen that explain them. */
#include <string.h>

#include "menu/menu_tech.h"

u8 tech_kind;
u8 techs_listed;
u8 tech_list[TECHNIQUES], tech_list_groups[TECHNIQUES];
u8 tech_first_cursor, tech_list_scroll, tech_chosen;

/* ---- the cost ---- */

/* A single technique is their own; of a pair's or a three's each does an own one, which they pay for. */
u8 MenuTechPart(u8 technique)
{
    u8 character = member_copy.number % CHARACTERS;

    if (technique == 0 || technique >= TECHNIQUES || technique < FIRST_DOUBLE_TECH) {
        return technique < TECHNIQUES ? technique : 0;
    }
    if (tech_needs[character][technique] == 0) {
        return 0;
    }
    return (u8)(first_tech_of(character) + tech_needs[character][technique] - 1);
}

/*
 * @routine C2:BC59 MenuTechCheaper
 * WHAT IT DOES: Lowers a cost for who wears one of the two accessories that save magic points: one halves it, the other
 * quarters it, each half rounded up.
 */
static u8 MenuTechCheaper(u8 cost)
{
    if (member_copy.accessory == ACCESSORY_QUARTER_COST) {
        cost = (cost + 1) / 2;
    }
    if (member_copy.accessory == ACCESSORY_HALF_COST || member_copy.accessory == ACCESSORY_QUARTER_COST) {
        cost = (cost + 1) / 2;
    }
    return cost;
}

static u8 cost_of(u8 technique)
{
    u8 part = MenuTechPart(technique);

    return part != 0 ? MenuTechCheaper(technique_records[part].costs[0]) : 0;
}

/*
 * @routine C2:BC22 MenuTechCost
 * WHAT IT DOES: Finds what the technique under the hand costs the one in the copy.
 */
void MenuTechCost(void)
{
    text_cost = cost_of(tech_chosen);
}

/* ---- the list ---- */

/* Adds what is known of a group's techniques to the list. */
static void add_group(u8 group, unsigned techniques)
{
    for (unsigned n = 0; n < techniques; n++) {
        u8 technique = (u8)(first_tech_of(group) + n);

        if (tech_known[technique]) {
            tech_list[techs_listed] = technique;
            tech_list_groups[techs_listed] = group;
            techs_listed++;
        }
    }
}

static bool takes_part(const TechniqueGroup *group, u8 character)
{
    return group->characters[0] == character || group->characters[1] == character || group->characters[2] == character;
}

/*
 * @routine C2:BCAE MenuTechListMake
 * @routine C2:BCCD MenuTechFindGroups
 * @routine C2:BD00 MenuTechFindKnown
 * WHAT IT DOES: Makes the list of the techniques of one kind that the one in the copy knows, in all groups that they
 * take part in.
 */
static void MenuTechListMake(void)
{
    unsigned first = tech_kind == TECH_TRIPLE ? TECHNIQUE_PAIRS : 0;
    unsigned end = tech_kind == TECH_TRIPLE ? TECHNIQUE_GROUPS : TECHNIQUE_PAIRS;

    memset(tech_list, 0, sizeof tech_list);
    techs_listed = 0;
    if (tech_kind == TECH_SINGLE) {
        add_group(member_copy.number % CHARACTERS, OWN_TECHS_EACH);
        return;
    }
    for (unsigned n = first; n < end; n++) {
        if (takes_part(&technique_groups[n], member_copy.number)) {
            add_group((u8)(GROUPS_DOUBLE + n), technique_groups[n].count);
        }
    }
}

/*
 * @routine C2:BC6F MenuTechListChoose
 * WHAT IT DOES: Makes and writes the list for the character and the kind of technique that are chosen, unless it is
 * there already. The hand and the list go back to the top.
 */
void MenuTechListChoose(void)
{
    enum { KIND_BITS = 4 };
    u8 chosen = (u8)(tech_member_row() << KIND_BITS | tech_kind);

    if (chosen == place_and_member_before) {
        return;
    }
    place_and_member_before = chosen;
    tech_list_scroll = 0;
    tech_first_cursor = 0;
    member_row = tech_member_row();
    (void)MenuCopyChosenMember();
    MenuTechListMake();
    MenuTechListWrite();
}

/*
 * @routine C2:BD6B MenuTechListWrite
 * WHAT IT DOES: Writes the eight techniques of the list that are shown.
 */
void MenuTechListWrite(void)
{
    enum { COLUMN = 18, FIRST_ROW = 8, ROWS_APART = 2 };

    for (unsigned n = 0; n < TECH_ROWS_IN_SIGHT; n++) {
        unsigned row = tech_list_scroll + n;

        MenuTechWriteRow(menu_at(LAYER_1, COLUMN, (int)(FIRST_ROW + n * ROWS_APART)),
                         row < techs_listed ? tech_list[row] : 0);
    }
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:BD99 MenuTechWriteRow
 * @routine C2:BDB2 MenuTechWriteName
 * WHAT IT DOES: Writes one row of the list: the name, or blanks for technique 0.
 * HOW: The next one to be learnt has a colour of its own, and those that can be used here another, unless the character
 * waits outside the active party.
 */
void MenuTechWriteRow(MenuPlace at, u8 technique)
{
    enum { BLANKS = 11, NEXT = 3 * LOOK_FIRST_PALETTE, USABLE = 2 * LOOK_FIRST_PALETTE };
    u8 look;

    letter_look = 0;
    if (technique == 0) {
        for (unsigned n = 0; n < BLANKS; n++) {
            at = MenuLetterWrite(at, LETTER_BLANK, 0);
        }
        return;
    }
    look = tech_next[technique] ? NEXT : tech_for_menu[technique] && !member_is_waiting ? USABLE : 0;
    letter_look = look;
    (void)MenuTechNameWrite(at, technique, true);
    letter_look = 0;
}

/*
 * @routine C2:BDEB MenuTechShowMark
 * WHAT IT DOES: Shows how many points are still wanting when the one under the hand is the next that will be learnt.
 */
void MenuTechShowMark(void)
{
    if (tech_kind == TECH_SINGLE && tech_next[tech_chosen]) {
        MenuCommandsRun(LIST_TECH_MARKED);
    }
}

/* ---- the foot of the screen ---- */

enum { HELP_ROW = 21, HELP_ROWS = 4 };  /* two lines of text */

/*
 * @routine C2:BE44 MenuTechStartText
 * WHAT IT DOES: Starts the task that writes one of the texts about techniques, unless it stands there already.
 */
static void MenuTechStartText(u8 text, u8 column, u8 speed)
{
    u8 usual_speed = help_speed;

    if (!help_text_anew && text == help_text_shown) {
        return;
    }
    help_text_shown = text;
    help_text_anew = false;
    help_speed = speed;
    MenuHelpStart(&menu_technique_help, text, menu_at(LAYER_3, column, HELP_ROW), HELP_ROWS, HELP_ROW);
    help_speed = usual_speed;
}

/*
 * @routine C2:BE01 MenuTechExplain
 * @routine C2:BE33 MenuTechNameEffect
 * WHAT IT DOES: Shows what the technique under the hand does, when the hand has come to another one.
 */
void MenuTechExplain(void)
{
    enum { COLUMN = 2, SPEED = 1 };

    MenuTechStartText(tech_chosen, COLUMN, SPEED);
}

/*
 * @routine C2:BE16 MenuTechNameKind
 * WHAT IT DOES: Names at the foot of the screen the kind of technique that the list is for: single, double or triple.
 */
void MenuTechNameKind(void)
{
    enum { SPEED = 10 };

    menu_lines_on = TECH_LINES_SCREEN;
    MenuTechStartText(HELP_TECHNIQUE_KINDS + tech_kind, 11, SPEED);
}
