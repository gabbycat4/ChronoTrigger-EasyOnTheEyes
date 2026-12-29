/* menu_pictures_tables.c: the menus' tiles and colours, bound to their sections. */
#include "data/menu_pictures_tables.h"
#include "system/game.h"

const Tile *menu_loaded_tiles;
const Tile *menu_loaded_front_tiles;
const Tile *menu_loaded_sprite_tiles;
const u16 *menu_first_colours;
const Tile (*menu_face_tiles)[FACE_TILES];
const u16 (*menu_face_colours)[16];
const Tile *menu_shop_number_tiles;
const Tile *menu_mode_tiles;
const Tile *menu_exchange_tiles;
const u16 (*menu_window_colours)[DESIGN_COLOURS];
const u16 *menu_hand_colours;
const u16 *menu_low_colours;
const u16 *menu_letter_colours;
const u16 *menu_second_letter_colours;
const u16 *menu_settings_colours;
const u16 *menu_dull_choice_colours;
const u16 (*menu_choice_colours)[8];
const u16 *menu_choice_edge_colours;
const u16 (*menu_small_picture_colours)[16];
const u16 *menu_technique_colours;
const u16 *menu_second_technique_colours;
const u16 *menu_files_colours;
const u16 *menu_mode_colours;
const u16 *menu_number_colours;
const u16 *menu_exchange_colours;
const ElementPicture *menu_element_pictures;
const u16 *menu_element_colours;

void data_bind_menu_pictures(void)
{
    DATA_BIND(menu_loaded_tiles, "menu_loaded_tiles", LOADED_TILES);
    DATA_BIND(menu_loaded_front_tiles, "menu_loaded_front_tiles", LOADED_FRONT_TILES);
    DATA_BIND(menu_loaded_sprite_tiles, "menu_loaded_sprite_tiles", LOADED_SPRITE_TILES);
    DATA_BIND(menu_first_colours, "menu_first_colours", 256);
    DATA_BIND(menu_face_tiles, "menu_face_tiles", FACES);
    DATA_BIND(menu_face_colours, "menu_face_colours", FACES);
    DATA_BIND(menu_shop_number_tiles, "menu_shop_number_tiles", SHOP_NUMBER_TILES);
    DATA_BIND(menu_mode_tiles, "menu_mode_tiles", MODE_TILES);
    DATA_BIND(menu_exchange_tiles, "menu_exchange_tiles", EXCHANGE_TILES);
    DATA_BIND(menu_window_colours, "menu_window_colours", WINDOW_DESIGNS);
    DATA_BIND(menu_hand_colours, "menu_hand_colours", 16);
    DATA_BIND(menu_low_colours, "menu_low_colours", 4);
    DATA_BIND(menu_letter_colours, "menu_letter_colours", 4);
    DATA_BIND(menu_second_letter_colours, "menu_second_letter_colours", 4);
    DATA_BIND(menu_settings_colours, "menu_settings_colours", 24);
    DATA_BIND(menu_dull_choice_colours, "menu_dull_choice_colours", 8);
    DATA_BIND(menu_choice_colours, "menu_choice_colours", 6);
    DATA_BIND(menu_choice_edge_colours, "menu_choice_edge_colours", 3);
    DATA_BIND(menu_small_picture_colours, "menu_small_picture_colours", CHARACTERS);
    DATA_BIND(menu_technique_colours, "menu_technique_colours", 8);
    DATA_BIND(menu_second_technique_colours, "menu_second_technique_colours", 8);
    DATA_BIND(menu_files_colours, "menu_files_colours", 16);
    DATA_BIND(menu_mode_colours, "menu_mode_colours", 16);
    DATA_BIND(menu_number_colours, "menu_number_colours", 4);
    DATA_BIND(menu_exchange_colours, "menu_exchange_colours", 8);
    DATA_BIND(menu_element_pictures, "menu_element_pictures", 5);
    DATA_BIND(menu_element_colours, "menu_element_colours", 5 * 16);
}
