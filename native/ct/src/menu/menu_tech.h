/*
 * menu_tech.h: the techniques: who knows which, the screen, and using those that heal.
 *
 * The lists, costs and needs come from technique_records and technique_groups (data/items_tables.h). The menus count
 * groups so: 0 to 6 a character's own techniques, eight each, from technique 1 on; 7 to 21 the pairs, three each, from
 * 57 on; 22 to 36 the threes, from 102 on. game.techniques has a byte for each group, bit 7 the first.
 */
#ifndef CT_MENU_TECH_H
#define CT_MENU_TECH_H

#include "menu/menu_items.h"

typedef enum TechKind { TECH_SINGLE, TECH_DOUBLE, TECH_TRIPLE, TECH_KINDS } TechKind;
enum {
    GROUPS_SINGLE = 0, GROUPS_DOUBLE = CHARACTERS, GROUPS_TRIPLE = GROUPS_DOUBLE + 15,
    OWN_TECHS_EACH = 8, FIRST_DOUBLE_TECH = 57, DOUBLES_EACH = 3, FIRST_TRIPLE_TECH = 102,
    TRIPLES_WITH_STONES = 5             /* the last ones, which take an accessory that somebody wears */
};
static inline u8 first_tech_of(u8 group)
{
    return (u8)(group < GROUPS_DOUBLE ? 1 + group * OWN_TECHS_EACH
              : group < GROUPS_TRIPLE ? FIRST_DOUBLE_TECH + (group - GROUPS_DOUBLE) * DOUBLES_EACH
              : FIRST_TRIPLE_TECH + (group - GROUPS_TRIPLE));
}

extern bool tech_known[TECHNIQUES];             /* and usable by who is with the party ($7E2837) */
extern bool tech_next[TECHNIQUES];              /* the next that will be learnt: named, but in other colours */
extern bool tech_for_menu[TECHNIQUES];          /* it can be used here */
extern u8 tech_needs[CHARACTERS][TECHNIQUES];   /* the own technique, 1 to 8, that a pair's or three's needs of each; 0
                                                   none */
extern bool triples_usable[TRIPLES_WITH_STONES];
void MenuTechListsMake(void);
void MenuTriplesKnown(void);

extern u8 tech_kind, tech_member_cursor, tech_member_scroll;       /* kept like the bag's */
enum { TECH_ROWS_IN_SIGHT = 8 };
extern u8 techs_listed;                 /* rows of the list; as many as there are */
extern u8 tech_list[TECHNIQUES], tech_list_groups[TECHNIQUES];
extern u8 tech_first_cursor;            /* the hand's row in the list */
extern u8 tech_list_scroll;
extern u8 tech_chosen;                  /* the technique under the hand, 0 for none */
extern u8 tech_user_row;                /* who uses it, row of member_list */
extern u8 tech_partners[PARTY];         /* who take part, by character; NOBODY for none */
extern u8 tech_partner_techs[PARTY];

/* The hand's places: the rows of the list from 0 on, then those to be healed, then the characters. */
enum { TECH_TARGET_PLACES = 8, TECH_MEMBER_PLACES = 11 };
/* Which of menu_lines the screen has: as the first screen's panel; with the hand on it; while the characters glide. */
enum { TECH_LINES_PANEL = 0x01, TECH_LINES_SCREEN = 0x6D, TECH_LINES_GLIDE = 0x6B };
/* The character whose techniques are listed: their row of member_list. */
static inline u8 tech_member_row(void) { return tech_member_cursor + tech_member_scroll; }

Flow MenuTechsBegin(void);
Flow MenuTechsDrawWindows(void);
Flow MenuTechsChooseMember(void);
Flow MenuTechsChooseTech(void);
Flow MenuTechsChooseTarget(void);

void MenuTechDraw(void);                /* the first screen's panel */
void MenuTechClose(void);
void MenuTechOpen(void);

void MenuTechCost(void);                /* text_cost: of tech_chosen for the one in the copy */
u8 MenuTechPart(u8 technique);          /* the own technique that the one in the copy does in it; 0 none */
void MenuTechListChoose(void);
void MenuTechListWrite(void);           /* the rows that are seen, from tech_list_scroll on */
void MenuTechWriteRow(MenuPlace at, u8 technique);
void MenuTechShowMark(void);
void MenuTechExplain(void);
void MenuTechNameKind(void);

void MenuTechMarkKind(void);
Flow MenuTechListStep(void);

Flow MenuTechScrollMembers(void);
void MenuTechDrawMember(MenuPlace at);  /* of the copy */
void MenuTechDrawMembers(void);
void MenuTechShowPartners(void);
void MenuTechListBar(void);
enum { TECH_BAR_POSITIONS = 4 };        /* of the arrows for a row of the list: a glide's frames */
void MenuTechPanelsRest(void);          /* the panels stand as the page has them */

void MenuTechCheckTarget(void);         /* target_has_points, target_can_use */
void MenuTargetMove(void);              /* for an item that heals as well */
void MenuTargetKeepHand(void);          /* on the active party, and target_row by it */
void MenuTargetFigure(s16 x, s16 y);    /* the figure of the one in the copy, as MenuDrawMemberWindow has found them */
void MenuTechShowUser(void);
enum { TECH_TARGET_COLUMN = 17, TECH_TARGET_COLUMNS = 12 };     /* where they are seen in place of the list */
void MenuTechOpenTargets(void);

#endif
