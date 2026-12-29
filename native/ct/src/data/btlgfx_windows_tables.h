/*
 * btlgfx_windows_tables.h: what a battle's windows are made of: the font, the small sprites that every battle has, the
 * frames, the words in the windows, and the messages for the text program.
 */
#ifndef CT_BTLGFX_WINDOWS_TABLES_H
#define CT_BTLGFX_WINDOWS_TABLES_H

#include "data/data.h"
#include "video/picture.h"

enum { BATTLE_LETTERS = 256, BATTLE_COMMON_TILES = 0x200 };
extern const Tile *battle_font;         /* of 4 colours: letters, gauges, the hand, the arrows */
extern const Tile *battle_common_tiles; /* of 16: COMMON_TILES. 0 the hand, 2 the shadow, 6 a corner of the marker, 0x190
                                           the digits, from 0x1A0 on the marks of states and what actions share */
extern const u16 (*battle_text_colours)[4];     /* TEXT_WHITE and TEXT_YELLOW: palettes 2 and 3 of layer 3 */

/* ---- the frames, cells of layer 1 ---- */

typedef enum WindowFrame { FRAME_PANEL, FRAME_TECHNIQUES, FRAME_ITEMS, WINDOW_FRAMES } WindowFrame;
extern const Cell (*window_frames)[6][32];
extern const Cell (*message_frame)[32];         /* 3 rows */
extern const Cell (*command_window_frame)[7];   /* 6 rows: over the panel's, for each member who may choose */

/* ---- words, as letters of the font ---- */

typedef enum CommandWords { WORDS_TECHNIQUE, WORDS_COMBO } CommandWords;        /* what the second line says */
extern const u8 (*command_words)[6][7];         /* by CommandWords, the rows of a command window */
extern const u8 (*technique_window_side)[9];    /* 6 rows: the right part of the techniques' window */
enum { HEADING_LETTERS = 18 };
extern const u8 (*technique_headings)[HEADING_LETTERS];        /* for pairs, for three */

/* ---- messages ---- */

extern const u8 *message_times;         /* 8, by the player's setting: frames a message stays */
extern const u8 *message_sounds;        /* 16, by message: SOUND_NO_EFFECT for none */
extern BlockSet battle_messages, enemy_speeches, technique_helps;

#endif
