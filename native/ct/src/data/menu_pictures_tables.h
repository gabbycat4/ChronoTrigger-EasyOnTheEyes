/* menu_pictures_tables.h: the menus' tiles and colours. A colour has 15 bits, red lowest; a palette has 16. */
#ifndef CT_MENU_PICTURES_TABLES_H
#define CT_MENU_PICTURES_TABLES_H

#include "data/data.h"
#include "video/picture.h"

enum { LOADED_TILES = 1024, LOADED_FRONT_TILES = 256, LOADED_SPRITE_TILES = 512 };

/* What the menus have from the moment they open. */
extern const Tile *menu_loaded_tiles;           /* 16 colours: letters, windows and small pictures, for layers 1 and
                                                   2 */
extern const Tile *menu_loaded_front_tiles;     /* 4 colours: letters, for layer 3 in front of them */
extern const Tile *menu_loaded_sprite_tiles;    /* 16 colours: the hand, the choices' pictures, the digits that jump */
extern const u16 *menu_first_colours;           /* 256 */

enum { FACES = 8, FACE_SIDE = 6, FACE_TILES = FACE_SIDE * FACE_SIDE };
extern const Tile (*menu_face_tiles)[FACE_TILES];       /* row by row; by character, and the Epoch's */
extern const u16 (*menu_face_colours)[16];

enum { SHOP_NUMBER_TILES = 136, SHOP_HUNDREDS = 110 };
extern const Tile *menu_shop_number_tiles;      /* 0 to 99 in a tile each, with two digits; from 100 on the digits
                                                   0 to 9 alone; from SHOP_HUNDREDS on the left part of a number: its
                                                   tens, and ten tiles on for each hundred */
enum { MODE_TILES = 48, EXCHANGE_TILES = 96 };
extern const Tile *menu_mode_tiles;
extern const Tile *menu_exchange_tiles;         /* 4 colours */

enum { WINDOW_DESIGNS = 8, DESIGN_COLOURS = 8, DESIGN_TILES = 20 };
extern const u16 (*menu_window_colours)[DESIGN_COLOURS];    /* the upper half of the palette of each design */
extern const u16 *menu_hand_colours;            /* 16: the hand and the choices' pictures */
extern const u16 *menu_low_colours;             /* 4: letters of what cannot be chosen */
extern const u16 *menu_letter_colours;          /* 4 */
extern const u16 *menu_second_letter_colours;   /* 4 */
extern const u16 *menu_settings_colours;        /* 24 */
extern const u16 *menu_dull_choice_colours;     /* 8 */
extern const u16 (*menu_choice_colours)[8];     /* of the six choices of the first screen */
extern const u16 *menu_choice_edge_colours;     /* 3 */
extern const u16 (*menu_small_picture_colours)[16];     /* by character */
extern const u16 *menu_technique_colours;       /* 8 */
extern const u16 *menu_second_technique_colours;        /* 8 */
extern const u16 *menu_files_colours;           /* 16 */
extern const u16 *menu_mode_colours;            /* 16 */
extern const u16 *menu_number_colours;          /* 4: numbers that jump out of who is healed */
extern const u16 *menu_exchange_colours;        /* 8 */

/* The pictures of the kinds of magic. Five of 6 by 2 tiles and 16 colours. */
typedef struct ElementPicture { u16 tile; u8 look; u8 unused; } ElementPicture;
extern const ElementPicture *menu_element_pictures;
extern const u16 *menu_element_colours;         /* 16 for each */

#endif
