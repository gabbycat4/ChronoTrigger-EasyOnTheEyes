/* tech_list.c: the window of the techniques: the lines in view, their headings, and which of them can be used now. */
#include "btlgfx/btlgfx_figures.h"
#include "btlgfx/btlgfx_menus.h"
#include "data/btlgfx_windows_tables.h"
#include "data/text_tables.h"

enum { FIRST_COLUMN = 3 };              /* of a line's text */

/* The entry of the active member's list in a row of the window; an empty one behind the end. */
static TechniqueListEntry entry_in_view(unsigned row)
{
    unsigned line = battle_menu.technique_hand[battle_menu.active].top * list_columns() + row;

    return line < TECHNIQUE_ENTRIES ? technique_list[battle_menu.active][line]
                                    : (TechniqueListEntry){ LINE_EMPTY, 0 };
}

static unsigned column_in_view(unsigned row)
{
    return FIRST_COLUMN + row % list_columns() * TECHNIQUES_APART;
}

/*
 * @routine C1:0AD3 BattleGfxMarkTechLines
 * WHAT IT DOES: Tells whether the hand can stop at an entry of a member's list: at a technique, but not at a heading
 *   nor where nothing is.
 */
bool technique_line_stops_hand(u8 member, unsigned line)
{
    if (!is_member(member) || line >= TECHNIQUE_ENTRIES || line >= technique_list_length[member]) {
        return false;
    }
    return technique_list[member][line].line == LINE_TECHNIQUE;
}

/* "Double technique" and "triple technique", over the whole line. */
static void put_heading(unsigned row, unsigned which)
{
    unsigned line = row / list_columns();

    window_letters(PAGE_TECHNIQUES, 2 * line + 1, column_in_view(row), technique_headings[which], HEADING_LETTERS,
                   TEXT_GREY);
}

/*
 * @routine C1:0B0B BattleGfxBuildTechLine, C1:0BB6 BattleGfxBuildTechHeading
 * WHAT IT DOES: Writes an entry of the list into its place in the window: a technique's name or a heading.
 */
static void BattleGfxBuildTechLine(unsigned row)
{
    enum { INDENT = 3 };
    TechniqueListEntry entry = entry_in_view(row);
    u8 number = technique_menu[battle_menu.active][entry.entry].number;
    unsigned letters = 11;
    NameRow name;

    if (entry.line == LINE_PAIR_HEADING || entry.line == LINE_TRIPLE_HEADING) {
        put_heading(row, entry.line == LINE_PAIR_HEADING ? 0 : 1);
    } else if (entry.line == LINE_TECHNIQUE && number < TECHNIQUE_NAMES) {
        name = BattleGfxNameRow(technique_names[number], letters);
        window_name(PAGE_TECHNIQUES, row / list_columns(), column_in_view(row) + INDENT, &name, letters,
                    TEXT_GREY);
    }
}

/*
 * @routine C1:0A88 BattleGfxBuildTechList, C1:0BD3 BattleGfxBlankTechLeft, C1:0C00 BattleGfxBlankTechRight
 * WHAT IT DOES: Writes the lines in view of the active member's list into the window, on an empty page.
 */
void BattleGfxBuildTechList(void)
{
    window_page_clear(PAGE_TECHNIQUES);
    for (unsigned row = 0; row < list_rows_in_view(); row++) {
        BattleGfxBuildTechLine(row);
    }
}

/*
 * @routine C1:0EBA BattleGfxClearTechHand
 * WHAT IT DOES: Takes the hand off all lines of the window.
 */
void BattleGfxClearTechHand(void)
{
    for (unsigned row = 0; row < list_rows_in_view(); row++) {
        window_hand_away(PAGE_TECHNIQUES, row / list_columns(),
                         HAND_COLUMN + row % list_columns() * TECHNIQUES_APART);
    }
}

/*
 * @routine C1:103E BattleGfxIsHelperReady
 * WHAT IT DOES: Tells whether a member can take part in a technique of another's now: the member's window is open, and
 *   no state forbids techniques.
 */
static bool BattleGfxIsHelperReady(u8 member)
{
    return is_member(member) && battle_menu.window_open[member] && !member_techs_locked[member];
}

/* One technique of three needs the Masamune in Frog's hand. */
static bool weapon_is_there(u8 technique)
{
    enum { NEEDS_MASAMUNE = 0x74, MASAMUNE = 0x42 };

    if (technique != NEEDS_MASAMUNE) {
        return true;
    }
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (figures[member].present && member_figures[member].character == FROG) {
            return party_weapons[member].item == MASAMUNE;
        }
    }
    return false;
}

/* The active member can use it: all who take part have the magic points, those who help are ready, and no state forbids
   it. */
static bool can_use(const TechniqueEntry *technique)
{
    for (unsigned member = 0; member < MEMBERS; member++) {
        if (technique->costs[member] != COST_NONE && fighters[member].mp < technique->costs[member]) {
            return false;
        }
    }
    for (unsigned n = 0; n < COUNT(technique->partners); n++) {
        if (technique->partners[n] != FIGHTER_NONE && !BattleGfxIsHelperReady(technique->partners[n])) {
            return false;
        }
    }
    return !member_techs_locked[battle_menu.active] && weapon_is_there(technique->number);
}

/*
 * @routine C1:0EE1 BattleGfxCheckTechs
 * WHAT IT DOES: Finds out which techniques in view can be used now, and colours them: white if so, grey if not. The
 *   headings are grey while too few members are ready for such techniques.
 */
void BattleGfxCheckTechs(void)
{
    for (unsigned row = 0; row < list_rows_in_view(); row++) {
        TechniqueListEntry entry = entry_in_view(row);
        unsigned line = row / list_columns();
        u8 colour = TEXT_WHITE;

        if (entry.line == LINE_TECHNIQUE) {
            TechniqueEntry *technique = &technique_menu[battle_menu.active][entry.entry];

            technique->unusable = !can_use(technique);
            colour = technique->unusable ? TEXT_GREY : TEXT_WHITE;
        } else if ((entry.line == LINE_PAIR_HEADING && battle_menu.windows_open < 2)
                   || (entry.line == LINE_TRIPLE_HEADING && battle_menu.windows_open < 3)) {
            colour = TEXT_GREY;
        }
        window_colour(PAGE_TECHNIQUES, 2 * line, column_in_view(row), 18, colour);
        window_colour(PAGE_TECHNIQUES, 2 * line + 1, column_in_view(row), 18, colour);
    }
    battle_menu.techniques_checked = true;
}
