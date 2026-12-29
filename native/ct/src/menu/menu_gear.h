/*
 * menu_gear.h: the bag, what the characters wear and what they are worth with it, and the equipment screen.
 *
 * The bag has as many places as game.bag_items; a list made of it has as many rows as there are things, and is drawn
 * whole. 99 of a thing is the game's own rule.
 */
#ifndef CT_MENU_GEAR_H
#define CT_MENU_GEAR_H

#include "menu/menu_core.h"

/* ---- the bag (bag_items.c) ---- */

typedef enum ItemClass {
    CLASS_WEAPON, CLASS_ARMOUR, CLASS_HELMET, CLASS_ACCESSORY, CLASS_OTHER, WORN_PLACES = CLASS_OTHER
} ItemClass;
ItemClass MenuItemClass(u8 item);
enum { NOTHING_WORN = 0 };              /* the number of a class for a place that is empty: the first of its class */
static inline u8 nothing_worn(ItemClass class)
{
    static const u8 nothing[WORN_PLACES] = { 0, FIRST_ARMOUR, FIRST_HELMET, FIRST_ACCESSORY };

    return nothing[class];
}
/* What somebody wears in a place. */
static inline u8 *worn_item(Character *of, ItemClass class)
{
    return class == CLASS_WEAPON ? &of->weapon : class == CLASS_ARMOUR ? &of->armour
         : class == CLASS_HELMET ? &of->helmet : &of->accessory;
}

enum { MOST_OF_ONE = 99, NOT_IN_BAG = -1 };
void MenuBagAdd(u8 item, u8 pieces);    /* nothing worn is nothing to put in */
void MenuBagTake(u8 item, u8 pieces);
int MenuBagFind(u8 item);               /* its place, or NOT_IN_BAG */
u8 MenuCountWearers(u8 item);           /* how many of shop_members wear it: shop_member_wears says who */
/* Something worn goes on, what was there goes back into the bag; the bag's piece of it is taken. `place` by its
   class. */
void MenuPutOn(Character *who, ItemClass place, u8 item);

/* The things of the bag for a place (equipment_place) of the character in the copy, the strongest first. */
extern u8 wearable_items[BAG_PLACES], wearable_counts[BAG_PLACES];
extern u8 wearable_count, wearable_scroll;
void MenuListEquipment(void);

void MenuCopyMember(u8 character);      /* member_copy, member_name, member_shown */
/* The one in row member_row of member_list; false if there is nobody. member_is_waiting says where he stands. */
bool MenuCopyChosenMember(void);

/* ---- values (member_values.c) ---- */

void MenuWorkOutValues(void);           /* of the copy: new_abilities and the three beside them */
void MenuDoubleEvasion(void);           /* behind it, where new_abilities.evasion is shown: an accessory doubles it */
void MenuUpdateMemberValues(void);      /* the same, and into the record too */
bool MenuCanWear(u8 item);              /* the one in the copy */
void MenuHideBag(void);                 /* while bag_hidden: game.bag_items is empty until MenuShowBagAgain */
void MenuShowBagAgain(void);            /* does nothing where the bag is there */

/* ---- the equipment screen (equip_screen.c, equip_choice.c, equip_drawing.c, equip_opening.c) ---- */

enum { MEMBERS_IN_SIGHT = 3, MEMBER_ROWS = 6 };         /* characters on the screen at a time, rows of a window */
extern u8 equipment_place;              /* ItemClass: of the row that the hand is on, equipment_place =
                                           class_in_row(menu_cursor) */
/* The four rows of what is worn stand in another order than the classes: weapon, helmet, armour, accessory. It is its
   own reverse: class_in_row(equipment_place) is the row again. */
static inline ItemClass class_in_row(u8 row)
{
    return row == 1 ? CLASS_HELMET : row == 2 ? CLASS_ARMOUR : (ItemClass)row;
}
extern u8 member_cursor, member_scroll; /* kept while the player wants the cursors kept */
extern u8 member_last_scroll;
extern u8 member_before;                /* the row that was shown before; NO_ROW: drawn anew */
extern u8 place_and_member_before;
extern u8 equipment_place_before;
enum { NO_ROW = 0xFF };

Flow MenuEquipBegin(void);
Flow MenuEquipChooseMember(void);
Flow MenuEquipChoosePlace(void);
Flow MenuEquipChooseItem(void);

void MenuEquipShowPanel(void);          /* the first screen's panel */
void MenuEquipReturnToPanel(void);
void MenuEquipOpen(void);
void MenuEquipBackToMembers(void);      /* from the places to the characters, when the windows have glided back */
bool MenuPageList(void);                /* the page buttons turn a list: list_top, scroll_bar_position and the hand */
Flow MenuEquipScrollItems(void);        /* the list of things to wear: pages, rows, glides */
void MenuMarkMember(void);              /* the window of member_cursor bright, the others dull */

void MenuDrawMembers(void);
void MenuDrawMemberWindow(MenuPlace at);        /* of the copy */
void MenuNameAndColour(void);           /* hit_points_look by low_hit_points; member_name is there with the copy */
void MenuMemberScrollBar(void);
void MenuShowMember(void);
void MenuShowMemberValues(void);

void MenuEquipOpenPlaces(void);
void MenuEquipPlaceName(void);
void MenuEquipMarkPlace(void);
void MenuMarkPlace(MenuPlace at);       /* the four lines of what is worn from there on: equipment_place bright */
void MenuEquipPreviewList(void);
void MenuEquipMakeList(void);
void MenuEquipDrawList(void);
void MenuEquipDrawRow(MenuPlace at, u8 item);
void MenuEquipTryItem(void);
void MenuEquipCompare(void);            /* the values with what the copy wears, beside those of his record */
void MenuEquipHandPlaces(bool on_list); /* which of LIST_EQUIP_PLACES the hand has: the four places, 0 to 3, or the
                                           rows of the list, from 4 on, as many as there are; the others lead
                                           nowhere */
void MenuDrawWorn(MenuPlace at);        /* the names of what the copy wears, two rows apart */
Flow MenuEquipOpenList(void);

Flow MenuEquipListIn(void);
Flow MenuEquipCloseList(void);
Flow MenuEquipMemberUp(void);
Flow MenuEquipMemberDown(void);

#endif
