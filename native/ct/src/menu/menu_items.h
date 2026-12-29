/*
 * menu_items.h: the item screen, the using of items, and healing with its numbers, which the techniques share.
 */
#ifndef CT_MENU_ITEMS_H
#define CT_MENU_ITEMS_H

#include "menu/menu_gear.h"

extern u8 bag_cursor, bag_scroll;       /* kept while the player wants the cursors kept; bag_scroll in rows */
/* So many places of the bag stand side by side. */
static inline u8 bag_places_a_row(void) { return 1; }
enum { BAG_ROWS_IN_SIGHT = 10 };
extern u8 item_chosen;                  /* the item that a list, a window or a purchase is about; 0 for none */
extern u8 item_place;                   /* its place in the bag */

/* Whether an item does something when it is used here: the shelter only where one may rest. */
static inline bool item_usable_here(u8 item)
{
    return item < ITEMS && (item_facts[item].flags & ITEM_FOR_MENU) != 0
        && !(item >= FIRST_USED_ITEM && (item_uses[item - FIRST_USED_ITEM].kind & USE_SHELTER) != 0 && no_shelter_here);
}

Flow MenuItemsBegin(void);
Flow MenuItemsChooseAction(void);
Flow MenuItemsChooseFirst(void);
Flow MenuItemsChooseSecond(void);
Flow MenuItemsSort(void);
Flow MenuItemsShowFacts(void);

void MenuItemsShowPanel(void);          /* the first screen's panel */
void MenuItemsReturnToPanel(void);
void MenuItemsOpen(void);

Flow MenuItemListMove(void);            /* item_list.c: pages, rows, glides, and the help */
void MenuItemListRedrawRow(void);
void MenuItemListDraw(void);

void MenuItemFacts(void);               /* item_use.c */
Flow MenuItemUse(void);                 /* until the player has done with it */

/* ---- healing (healing.c) ---- */

typedef struct Healing {
    bool hp, mp;                        /* what is given back */
    bool for_all;
    bool everything;                    /* all of it, whatever `times` */
    bool always_the_same;               /* no chance in it */
    u8 strength, times;                 /* so many times so much */
} Healing;
extern Healing healing;                 /* $7E0DBD: of the item or technique that is being used */
extern u8 target_row;                   /* for whom: row of member_list */
extern u8 target_first_row;             /* the hand's place at the first of them */
extern bool target_has_points;          /* the user can pay for it */
extern bool target_can_use;             /* it would do something */
enum { NO_NUMBER = -1 };
extern s16 numbers_shown[2][PARTY];     /* hit points, then magic points, that each has got; or NO_NUMBER */

Flow MenuHealAndShow(void);
Flow MenuShowNumbers(void);             /* numbers_shown jump over the figures */
Flow MenuShowRise(void);                /* a 1 over the one in target_row */
Flow MenuNumbersTask(void);

#endif
