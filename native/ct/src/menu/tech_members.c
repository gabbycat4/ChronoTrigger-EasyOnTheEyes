/* tech_members.c: the left side of the technique screen: the characters with their points, gliding through them, and
   the panels that show who takes part in a technique. */
#include "menu/menu_party.h"
#include "menu/menu_tech.h"

u8 tech_member_cursor, tech_member_scroll;
u8 tech_partners[PARTY], tech_partner_techs[PARTY];

enum { PANEL_ROWS = 6, FIRST_PANEL_ROW = 3 };           /* the letters begin a row below a panel's edge */
enum { PANELS_ROW = 2, PANELS_ROWS = PARTY * PANEL_ROWS };      /* all three, with their edges */
enum { FIRST_FIGURE_LINE = 56, PANEL_LINES = PANEL_ROWS * 8 };

static u8 panel_column(void) { return 5; }

static MenuPlace panel_at(int row)
{
    return menu_at(LAYER_1, panel_column(), row);
}

/* ---- a panel ---- */

/*
 * @routine C2:BA2F MenuTechDrawMember
 * WHAT IT DOES: Draws the panel of the one in the copy: name, points, and text_cost, where there is one. Points that
 * run low are in another colour, and so is a cost that they cannot pay.
 */
void MenuTechDrawMember(MenuPlace at)
{
    MenuNameAndColour();
    next_technique_look = member_copy.mp < text_cost ? LOOK_FIRST_PALETTE : 0;
    letter_look = 0;
    menu_base = at;
    MenuCommandsRun(LIST_TECH_MEMBER_PANEL);
}

static void draw_empty(MenuPlace at)
{
    letter_look = 0;
    menu_base = at;
    MenuCommandsRun(LIST_TECH_EMPTY_PANEL);
}

/*
 * @routine C2:BAFC MenuTechPlaceFigure
 * WHAT IT DOES: Puts the figure of the one in the copy beside a panel.
 */
static void MenuTechPlaceFigure(int line)
{
    MenuFigure *figure = &menu_figures[member_copy.number % CHARACTERS];

    figure->x = 28;
    figure->y = (s16)line;
    figure->hidden = false;
}

/* ---- the characters ---- */

/* The figures beside the three panels, and no others. */
static void place_figures(void)
{
    MenuCharactersHide();
    for (u8 n = 0; n < PARTY && tech_member_scroll + n < members_shown_count; n++) {
        member_row = tech_member_scroll + n;
        if (MenuCopyChosenMember()) {
            MenuTechPlaceFigure(FIRST_FIGURE_LINE + n * PANEL_LINES);
        }
    }
}

/*
 * @routine C2:BA4F MenuTechDrawMembers
 * WHAT IT DOES: Draws the panels of the up to three characters that are seen, blanks where there is nobody, and sets
 * up the arrows beside them.
 * HOW: The arrows have twelve positions for each character, for the frames of a glide.
 */
void MenuTechDrawMembers(void)
{
    enum { BAR_LINES = 0x09AA, BAR_COLUMN = 0x78, BAR_LINE = 0x12, POSITIONS = 12 };

    menu_figures[FIGURE_ALONE].hidden = true;
    place_figures();
    text_cost = 0;
    for (u8 n = 0; n < PARTY; n++) {
        MenuPlace at = panel_at(FIRST_PANEL_ROW + n * PANEL_ROWS);

        member_row = tech_member_scroll + n;
        if (member_row < members_shown_count && MenuCopyChosenMember()) {
            MenuTechDrawMember(at);
        } else {
            draw_empty(at);
        }
    }
    list_first_cursor = TECH_MEMBER_PLACES;
    MenuListSize(PARTY, members_shown_count, BAR_LINES);
    scroll_bar_end *= POSITIONS;
    scroll_bar_position = tech_member_scroll * POSITIONS;
    scroll_bar_column = BAR_COLUMN;
    scroll_bar_line = BAR_LINE;
}

/* The columns of the panels scroll by themselves. */
static void shift_panels(s16 scroll)
{
    enum { FIRST = 3, COLUMNS = 12 };

    MenuShiftColumns(SHIFTS_SECOND, false, FIRST, COLUMNS, SHOW_1, scroll);
    MenuShiftColumns(SHIFTS_THIRD, false, FIRST, COLUMNS, SHOW_1, scroll);
}

void MenuTechPanelsRest(void)
{
    shift_panels(SCROLL_TOP);
}

/* Where a glide keeps the four panels: one behind the other on the lower half of the page, with the new one before or
   behind the three that are seen. */
enum { GLIDE_ROW = 32, GLIDE_ROWS = PANELS_ROWS + PANEL_ROWS };

/*
 * @routine C2:B5C8 MenuTechMembersMove
 * WHAT IT DOES: Gets the glide ready: the new character's panel and figure come in from above or from below.
 */
static void MenuTechMembersMove(bool down)
{
    int old_ones = down ? GLIDE_ROW : GLIDE_ROW + PANEL_ROWS;
    int new_one = down ? GLIDE_ROW + PANELS_ROWS : GLIDE_ROW;

    menu_lines_on = TECH_LINES_GLIDE;
    MenuFillBox(panel_at(GLIDE_ROW), 10, GLIDE_ROWS, (Cell){ 0 });
    MenuCopy(panel_at(old_ones), panel_at(PANELS_ROW), 10, PANELS_ROWS);
    member_row = down ? tech_member_scroll + PARTY - 1 : tech_member_scroll;
    (void)MenuCopyChosenMember();
    MenuTechPlaceFigure(FIRST_FIGURE_LINE + (down ? PARTY : -1) * PANEL_LINES);
    text_cost = 0;
    MenuTechDrawMember(panel_at(new_one + FIRST_PANEL_ROW - PANELS_ROW));
    MenuShow(SHOW_LAYER_1_LOWER);
}

/*
 * @routine C2:B568 MenuTechScrollMembers
 * WHAT IT DOES: Glides the characters on by one when the hand wants to leave the three that are shown. At the first
 * and the last one nothing happens.
 * HOW: Twelve frames of four lines; the arrows go on by a position in each. In the last frame all stands where it
 * belongs, and the hand is free again.
 */
Flow MenuTechScrollMembers(void)
{
    enum { BEGIN, GLIDING };
    enum { STEP = 4, FRAMES = 12, SCROLL_ABOVE = 0xEF };         /* GLIDE_ROW where PANELS_ROW is else */
    struct { s16 scroll; bool down; u8 frames; } *k;
    FlowStep *step = FLOW_ENTER(k);
    s16 way;

    if (step->at == BEGIN) {
        k->down = (pressed_directions & PRESSED_DOWN) != 0;
        if (k->down ? tech_member_scroll + PARTY >= members_shown_count : tech_member_scroll == 0) {
            return flow_done();
        }
        tech_member_scroll += k->down ? 1 : -1;
        MenuTechMembersMove(k->down);
        k->scroll = SCROLL_ABOVE + (k->down ? 0 : FRAMES * STEP);
        k->frames = FRAMES;
        step->at = GLIDING;
    }

    way = k->down ? STEP : -STEP;
    k->scroll += way;
    scroll_bar_position += k->down ? 1 : -1;
    if (--k->frames != 0) {
        shift_panels(k->scroll);
        for (unsigned n = 0; n < CHARACTERS; n++) {
            menu_figures[n].y -= way;
        }
        return flow_wait();
    }
    MenuCopy(panel_at(PANELS_ROW), panel_at(k->down ? GLIDE_ROW + PANEL_ROWS : GLIDE_ROW), 10, PANELS_ROWS);
    MenuTechPanelsRest();
    place_figures();
    menu_lines_on = TECH_LINES_SCREEN;
    repeat_afresh = true;
    MenuShow(SHOW_LAYER_1_TEXT);
    return flow_done();
}

/* ---- who takes part in a technique ---- */

/*
 * @routine C2:BBD6 MenuTechFindPartners
 * WHAT IT DOES: Finds the technique under the hand and who takes part in it: first the one whose list it is, then the
 * others by their numbers.
 */
static void MenuTechFindPartners(void)
{
    unsigned row = tech_first_cursor + tech_list_scroll;
    unsigned next = 1;
    u8 group;

    MenuCharactersHide();
    for (unsigned n = 0; n < PARTY; n++) {
        tech_partners[n] = NOBODY;
        tech_partner_techs[n] = 0;
    }
    tech_partners[0] = member_list[tech_member_row()];
    tech_chosen = row < techs_listed ? tech_list[row] : 0;
    group = tech_list_groups[row];
    if (tech_chosen == 0 || group < GROUPS_DOUBLE) {
        return;
    }
    for (unsigned n = 0; n < PARTY; n++) {
        u8 character = technique_groups[group - GROUPS_DOUBLE].characters[n];

        if (character != CHARACTER_NONE && character != tech_partners[0] && next < PARTY) {
            tech_partners[next++] = character;
        }
    }
}

/*
 * @routine C2:BB8C MenuTechPartnerPanels
 * WHAT IT DOES: Draws the panels of those who take part in the technique, from one of the three on, each with what it
 * costs them.
 */
static void MenuTechPartnerPanels(unsigned first)
{
    for (unsigned n = first; n < PARTY; n++) {
        MenuPlace at = panel_at((int)(FIRST_PANEL_ROW + n * PANEL_ROWS));

        if (tech_partners[n] >= CHARACTERS) {
            draw_empty(at);
            continue;
        }
        MenuCopyMember(tech_partners[n]);
        if (n != 0) {                   /* the first one's figure stands there by itself (MenuTechShowUser) */
            MenuTechPlaceFigure((int)(FIRST_FIGURE_LINE + n * PANEL_LINES));
        }
        tech_partner_techs[n] = MenuTechPart(tech_chosen);
        MenuTechCost();
        MenuTechDrawMember(at);
    }
    MenuShow(SHOW_LAYER_1_TEXT);
}

/*
 * @routine C2:BB1F MenuTechShowPartners
 * WHAT IT DOES: Shows what the technique under the hand costs the one in the copy, and the others who take part in it.
 */
void MenuTechShowPartners(void)
{
    enum { COST_COLUMN = 13, COST_ROW = 6 };

    MenuTechFindPartners();
    tech_partner_techs[0] = MenuTechPart(tech_chosen);
    MenuTechCost();
    letter_look = member_copy.mp < text_cost ? LOOK_FIRST_PALETTE : 0;
    (void)MenuNumberWrite(menu_at(LAYER_1, COST_COLUMN, COST_ROW), text_cost, NUMBER_ZERO_BLANK | NUMBER_DIGITS(2));
    letter_look = 0;
    MenuTechPartnerPanels(1);
}

/*
 * @routine C2:BB50 MenuTechListBar
 * WHAT IT DOES: Sets up the arrows beside the list of techniques when somebody is chosen, and shows who takes part in
 * the one under the hand.
 */
void MenuTechListBar(void)
{
    enum { BAR_LINES = 0x1500, BAR_COLUMN = 0xE8, BAR_LINE = 0x32 };

    list_first_cursor = 0;
    MenuListSize(TECH_ROWS_IN_SIGHT, techs_listed, BAR_LINES);
    scroll_bar_end *= TECH_BAR_POSITIONS;
    scroll_bar_position = tech_list_scroll * TECH_BAR_POSITIONS;
    scroll_bar_column = BAR_COLUMN;
    scroll_bar_line = BAR_LINE;
    MenuTechFindPartners();
    MenuTechPartnerPanels(0);
}
