/*
 * pause_art.h: drawing the pause screen as the game draws its own menus: windows of the player's design, light above
 * and dark at their foot, the menus' small letters, the large letters of the texts, the hand and the characters'
 * small faces. All of it is made of the game's own tiles (data/pause_tables.h), dot for dot, on a screen of 256 by
 * 224 that is see-through where nothing is drawn. The touch controls are drawn with it too.
 *
 * It has a screen of its own, and changes nothing of the picture that stands under it.
 */
#ifndef CT_PAUSE_ART_H
#define CT_PAUSE_ART_H

#include "data/pause_tables.h"
#include "system/types.h"
#include "video/picture.h"

typedef struct ArtScreen { u32 dots[SCREEN_LINES][SCREEN_WIDTH]; } ArtScreen;      /* 0xAARRGGBB */

enum { LETTER_DOTS = 8, ART_HAND = 16, ART_FACE = 16 };

void art_clear(ArtScreen *screen);
/* One dot in a 15-bit colour, and a tile in sixteen of them; what is outside the screen is left out. */
void art_dot(ArtScreen *screen, int x, int y, u16 colour);
void art_tile(ArtScreen *screen, int x, int y, const Tile *tile, const u16 *colours, bool mirrored);

/* A window by its upper left dot, so many letters wide and high with its frame, in one of the eight designs. */
typedef struct ArtBox { s16 x, y; u8 columns, rows; } ArtBox;
void art_window(ArtScreen *screen, const ArtBox *box, unsigned design);

/* ---- small letters ---- */

/* A text by the upper left dot of its first letter. It is given in UTF-8: letters, figures and signs. */
void art_text(ArtScreen *screen, int x, int y, const char *text, PauseColour colour);
bool art_has_letters(const char *text);                 /* whether all of it can be written */
unsigned art_letters(const char *text);                 /* how many */
/* So many of the game's own letter codes: a character's name, a number. 0xFF and
   what is below the first letter are blank. */
void art_codes(ArtScreen *screen, int x, int y, const u8 *codes, unsigned count, PauseColour colour);

/* ---- large letters, 12 lines high ---- */

/* The same texts. Gives back where the next letter would be. */
int art_text_large(ArtScreen *screen, int x, int y, const char *text, PauseColour colour);
/* A text in their codes, as the game's own texts have them; '|' is the new line that is given.
   Gives back how many. */
unsigned art_large_codes(const char *text, u8 new_line, u8 *codes, unsigned most);
/* A name of data/pause_tables.h. */
void art_story_name(ArtScreen *screen, int x, int y, const u16 *letters);

/* ---- pictures ---- */

void art_hand(ArtScreen *screen, int x, int y);         /* pointing at a small letter whose upper left dot this is */
void art_face(ArtScreen *screen, int x, int y, unsigned character);
/* Two upright bars as large as a letter, in the letters' white: what a pause is shown by on the touch controls. */
void art_pause(ArtScreen *screen, int x, int y);

#endif
