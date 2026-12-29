/*
 * text_tables.h: the letters of the game's texts, the words they have in common, and the names of items, techniques and
 * enemies, which the menus and the battle write too.
 *
 * A letter is a number: from 0xA0 up, below which are the codes that world/text_codes.c reads.
 */
#ifndef CT_TEXT_TABLES_H
#define CT_TEXT_TABLES_H

#include "data/data.h"

enum { GLYPH_ROWS = 12, GLYPH_COLUMNS = 12 };
typedef struct Glyph { u8 dots[GLYPH_ROWS][GLYPH_COLUMNS]; } Glyph;     /* 0 to 3 */

extern const Glyph *text_glyphs;
extern u32 text_glyph_count;            /* 256 */
extern const u8 *text_glyph_widths;     /* how far the next letter is, in dots */

extern BlockSet text_common_words;      /* the letters of each */

/* Names as they stand in the cartridge, a row each, with NAME_END behind the shorter ones. The first of an item's letters is the picture before its name. */
enum { ITEM_NAMES = 242, TECHNIQUE_NAMES = 117, ENEMY_NAMES = 251, NAME_ROW = 11 };
enum { NAME_END = 0xEF };
enum { NAME_PICTURE = 0x2F };           /* the sign before the names of some techniques, which texts leave out */
extern const u8 (*item_names)[NAME_ROW];
extern const u8 (*technique_names)[NAME_ROW];
extern const u8 (*enemy_names)[NAME_ROW];

enum { SECOND_NICKNAME_LETTERS = 5 };
extern const u8 *text_second_nickname;  /* what Marle calls herself at first */

#endif
