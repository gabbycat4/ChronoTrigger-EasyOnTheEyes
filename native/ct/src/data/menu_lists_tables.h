/* menu_lists_tables.h: the menus' help, the words they draw letter by letter, and the lists they go by. */
#ifndef CT_MENU_LISTS_TABLES_H
#define CT_MENU_LISTS_TABLES_H

#include "data/data.h"

/* For a TextWriter (world/text.h): */
extern BlockSet menu_item_help;                 /* by item */
enum { HELP_TECHNIQUE_KINDS = 0x76 };           /* in menu_technique_help: single, double, triple techniques */
extern BlockSet menu_technique_help;            /* by technique */
enum { HELP_FIRST_SLOT = 0x0E };                /* in menu_setting_help: the numbers of the saved games' places */
extern BlockSet menu_setting_help;              /* names of the settings and what their choices mean */
/* What single screens say. */
typedef enum MenuNotice {
    NOTICE_NAME, NOTICE_FIRST_MODE, NOTICE_SECOND_MODE,
    NOTICE_WHICH_FILE, NOTICE_WHOM_TO_REPLACE, NOTICE_CANNOT_BE_DONE
} MenuNotice;
extern BlockSet menu_notices;
enum { CHAPTER_NAMES = 26, CHAPTER_NO_DATA = 26 };
extern BlockSet menu_chapter_names;
extern BlockSet menu_era_names;                 /* by menu_place_eras */

/* In the menus' own letters: what kind of thing each item is. */
extern BlockSet menu_item_kinds;
/* Weapon, helmet, armour, accessory, as they stand one below the other: ten of the menus' letters each, blanks behind
   them, and TEXT_END. */
enum { PLACE_NAMES = 4 };
extern BlockSet menu_place_names;

enum { NAME_COLUMNS = 10, NAME_LETTER_ROWS = 8 };
extern const u8 *menu_name_letters;             /* the letters a name can have, 10 by 8 */

enum { SHOPS = 24 };
extern BlockSet menu_shop_wares;                /* the items each shop has */

/* What a technique gives back when it is used in the menu, by technique. */
typedef struct TechniqueHeal { u8 heals; u8 amount; } TechniqueHeal;    /* HEALS_HP, HEALS_MP; times the magic */
extern const TechniqueHeal *menu_technique_heals;

enum { LEVELS = 100 };                          /* 0 to 99 */
extern const u16 *menu_bare_hand_attack;        /* by level */
extern const u8 *menu_chapter_starts;           /* how far the story has come where each chapter begins */
enum { PLACES_WITH_ERA = 512 };
extern const u8 *menu_place_eras;               /* by place */
enum { EXCHANGE_WAVES = 64 };
extern const s16 *menu_exchange_waves;          /* a wave, for the picture behind the exchange of members */
enum { NUMBER_HEIGHTS = 84 };
extern const u8 *menu_number_heights;           /* how high the numbers jump, a list for each kind (menu/healing.c) */
extern const u8 *menu_first_techniques;         /* by character: how many of his own he knows in a new game */

#endif
