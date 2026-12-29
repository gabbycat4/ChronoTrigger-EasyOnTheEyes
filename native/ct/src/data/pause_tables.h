/*
 * pause_tables.h: what the pause screen is drawn with: the menus' windows, small letters and hand, the characters'
 * small faces, and the names of the chapters and eras that a saved game is shown with. They are apart from the menus'
 * own tables. The touch controls draw their windows and words with them too (pause/pause_art.h).
 */
#ifndef CT_PAUSE_TABLES_H
#define CT_PAUSE_TABLES_H

#include "data/data.h"
#include "data/text_tables.h"
#include "video/picture.h"

/* ---- letters ---- */

/* The menus' letters by their code, from the first one there is a picture for. The Latin ones are the American
   version's, the kana the Japanese one's, whichever language is shown. Dots are 0 to 3. */
enum { PAUSE_FIRST_LETTER = 0x20, PAUSE_LETTERS = 0x100 - PAUSE_FIRST_LETTER };
extern const Tile *pause_letters_latin, *pause_letters_kana;

/* The colours of dots 0 to 3, 15 bits each, red lowest. */
typedef enum PauseColour {
    COLOUR_WHITE,
    COLOUR_DIM,                         /* a choice that is not in force */
    COLOUR_LARGE,                       /* the large letters */
    COLOUR_YELLOW,                      /* in English: what a setting stands at, in the settings' bottom line */
    PAUSE_COLOURS,
    COLOUR_GREEN = PAUSE_COLOURS        /* not of the game: the yellow with little red (pause/pause_art.c) */
} PauseColour;
enum { PAUSE_LETTER_COLOURS = 4 };
extern const u16 (*pause_letter_colours)[PAUSE_LETTER_COLOURS];

/* The large letters, those of the texts (text_glyphs), of each language, whichever is shown. */
enum { LATIN_GLYPHS = 256, KANA_GLYPHS = 768 };
extern const Glyph *pause_glyphs_latin, *pause_glyphs_kana;
extern const u8 *pause_widths_latin;    /* a kana is 12 dots wide */

/* ---- windows ---- */

/* The eight designs of the settings (Settings.window_design). A frame is its first twelve tiles: the row above, with
   its corners at the ends; two pairs of sides that take turns; the row below. The inside is four by four of the others
   over and over, whose order is the pattern. */
enum {
    PAUSE_WINDOW_DESIGNS = 8, PAUSE_WINDOW_TILES = 20, PAUSE_WINDOW_COLOURS = 8, PAUSE_WINDOW_PATTERN = 4,
    PAUSE_WINDOW_SHADES = 16
};
extern const Tile (*pause_window_tiles)[PAUSE_WINDOW_TILES];
extern const u16 (*pause_window_colours)[PAUSE_WINDOW_COLOURS];
extern const u8 *pause_window_pattern;  /* rows of PAUSE_WINDOW_PATTERN */
extern const s8 *pause_window_shades;   /* grey added to the colours in each sixteenth of a window's height */

/* ---- pictures ---- */

enum { PAUSE_HAND_TILES = 4, PAUSE_HAND_COLOURS = 4 };
extern const Tile *pause_hand;          /* two by two */
extern const u16 *pause_hand_colours;

enum { PAUSE_FACES = 7, PAUSE_FACE_TILES = 4, PAUSE_FACE_COLOURS = 16 };
extern const Tile (*pause_faces)[PAUSE_FACE_TILES];   /* two by two, by CharacterNumber */
extern const u16 (*pause_face_colours)[PAUSE_FACE_COLOURS];

/* ---- a saved game ---- */

/* Names in the present language's large letters, by their numbers, with PAUSE_NO_LETTER behind the shorter ones. */
enum { PAUSE_CHAPTERS = 26, PAUSE_ERAS = 8, PAUSE_PLACES = 512, PAUSE_STORY_NAME = 24, PAUSE_NO_LETTER = 0xFFFF };
extern const u16 (*pause_chapters)[PAUSE_STORY_NAME];
extern const u8 *pause_chapter_starts;  /* how far the story has come (STORY_PROGRESS) when each begins */
extern const u16 (*pause_eras)[PAUSE_STORY_NAME];
extern const u8 *pause_place_eras;      /* by the place's number */

#endif
