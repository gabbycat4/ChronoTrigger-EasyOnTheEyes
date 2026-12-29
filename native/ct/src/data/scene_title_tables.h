/* scene_title_tables.h: the title: its pendulum, the word that slides in over the waves, and what is made of
   sprites. */
#ifndef CT_SCENE_TITLE_TABLES_H
#define CT_SCENE_TITLE_TABLES_H

#include "data/scene_core_tables.h"
#include "video/picture.h"

enum {
    TITLE_PICTURE_TILES = 192,          /* of 16 colours */
    TITLE_PLANE_TILES = 160,            /* so many of them the pendulum is made of */
    TITLE_PENDULUM_CELLS = 32,          /* each way */
    TITLE_WORD_COLUMNS = 32, TITLE_WORD_ROWS = 4,
    TITLE_COLOURS = 240,
    TITLE_GROUPS = 5                    /* letters that slide out from behind the first */
};

/* The order of tools/convert/scene_title.py. */
typedef enum TitleParts {
    TITLE_UPPER_HALF, TITLE_LOWER_HALF, /* of the large letter that comes in on an arc */
    TITLE_LINE, TITLE_FOOT, TITLE_FOOT_REST,
    TITLE_LATE_LINE,
    TITLE_GROUP,                        /* the first of TITLE_GROUPS */
    TITLE_PART_LISTS = TITLE_GROUP + TITLE_GROUPS
} TitleParts;

extern const Tile *title_sprite_tiles;
extern u32 title_sprite_tile_count;
extern const Tile *title_picture_tiles;
extern const Cell *title_pendulum, *title_word;
extern const u16 *title_colours;
extern const ScenePart *title_parts;
extern const u16 *title_parts_starts;
extern const u16 *title_group_speeds;   /* sixteenths of a dot a frame */

#endif
