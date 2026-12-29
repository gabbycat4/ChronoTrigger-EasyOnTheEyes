/* menu_lists_tables.c: the menus' texts and lists, bound to their sections. */
#include "data/menu_lists_tables.h"
#include "data/items_tables.h"
#include "system/game.h"

BlockSet menu_item_help;
BlockSet menu_technique_help;
BlockSet menu_setting_help;
BlockSet menu_notices;
BlockSet menu_chapter_names;
BlockSet menu_era_names;
BlockSet menu_item_kinds;
BlockSet menu_place_names;
const u8 *menu_name_letters;
BlockSet menu_shop_wares;
const TechniqueHeal *menu_technique_heals;
const u16 *menu_bare_hand_attack;
const u8 *menu_chapter_starts;
const u8 *menu_place_eras;
const s16 *menu_exchange_waves;
const u8 *menu_number_heights;
const u8 *menu_first_techniques;

void data_bind_menu_lists(void)
{
    menu_item_help = data_blocks("menu_item_help", ITEMS);
    menu_technique_help = data_blocks("menu_technique_help", 130);
    menu_setting_help = data_blocks("menu_setting_help", 50);
    menu_notices = data_blocks("menu_notices", 7);
    menu_chapter_names = data_blocks("menu_chapter_names", CHAPTER_NAMES + 1);
    menu_era_names = data_blocks("menu_era_names", 8);
    menu_item_kinds = data_blocks("menu_item_kinds", ITEMS);
    menu_place_names = data_blocks("menu_place_names", PLACE_NAMES);
    DATA_BIND(menu_name_letters, "menu_name_letters",
              (u32)NAME_LETTER_ROWS * NAME_COLUMNS);
    menu_shop_wares = data_blocks("menu_shop_wares", SHOPS);
    DATA_BIND(menu_technique_heals, "menu_technique_heals", TECHNIQUES);
    DATA_BIND(menu_bare_hand_attack, "menu_bare_hand_attack", LEVELS);
    DATA_BIND(menu_chapter_starts, "menu_chapter_starts", CHAPTER_NAMES);
    DATA_BIND(menu_place_eras, "menu_place_eras", PLACES_WITH_ERA);
    DATA_BIND(menu_exchange_waves, "menu_exchange_waves", EXCHANGE_WAVES);
    DATA_BIND(menu_number_heights, "menu_number_heights", NUMBER_HEIGHTS);
    DATA_BIND(menu_first_techniques, "menu_first_techniques", CHARACTERS);
}
