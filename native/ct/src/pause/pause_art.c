/* pause_art.c: the game's windows, letters and pictures on the pause screen's own screen (pause_art.h). */
#include <string.h>

#include "pause/pause_art.h"

enum { TILE = 8, GREY_MOST = 31 };

/* ---- dots ---- */

/* A 15-bit colour, red lowest, with some grey added or taken away. */
static u32 colour_of(u16 colour, int grey)
{
    u32 whole = 0xFF;

    for (int shift = 0; shift <= 10; shift += 5) {
        int part = (colour >> shift & GREY_MOST) + grey;

        part = part < 0 ? 0 : part > GREY_MOST ? GREY_MOST : part;
        whole = whole << 8 | (u32)(part << 3 | part >> 2);
    }
    return whole;
}

static void put_dot(ArtScreen *screen, int x, int y, u32 colour)
{
    if (y >= 0 && y < SCREEN_LINES && x >= 0 && x < SCREEN_WIDTH) {
        screen->dots[y][x] = colour;
    }
}

void art_dot(ArtScreen *screen, int x, int y, u16 colour)
{
    put_dot(screen, x, y, colour_of(colour, 0));
}

void art_tile(ArtScreen *screen, int x, int y, const Tile *tile, const u16 *colours, bool mirrored)
{
    for (int row = 0; row < TILE; row++) {
        for (int column = 0; column < TILE; column++) {
            u8 dot = tile->dots[row][column];

            if (dot != 0) {
                art_dot(screen, x + (mirrored ? TILE - 1 - column : column), y + row, colours[dot]);
            }
        }
    }
}

void art_clear(ArtScreen *screen)
{
    memset(screen, 0, sizeof *screen);
}

/* ---- windows ---- */

/* Which of a design's tiles stands at a place in the window, counted from its upper left corner. */
static unsigned window_tile(const ArtBox *box, unsigned x, unsigned y)
{
    enum { ABOVE = 0, SIDES = 4, OTHER_SIDES = 6, BELOW = 8, EDGE = 1, LAST_CORNER = 3 };
    bool left = x == 0, right = x == box->columns - 1u;

    if (y == 0 || y == box->rows - 1u) {
        unsigned row = y == 0 ? ABOVE : BELOW;

        return row + (left ? 0 : right ? LAST_CORNER : EDGE + (x - 1) % 2);
    }
    if (left || right) {
        return (y % 2 == 1 ? SIDES : OTHER_SIDES) + right;
    }
    return pause_window_pattern[(y - 1) % PAUSE_WINDOW_PATTERN * PAUSE_WINDOW_PATTERN + (x - 1) % PAUSE_WINDOW_PATTERN];
}

/* A window as the menus have it (MenuFrameDraw, MenuInsideDraw, MenuBuildWindowShading): its height is cut into
   sixteen strips, each with some grey added to the colours or taken away from them. A strip has one line more or less
   than the next where the height is not a multiple of sixteen; the lines over come late. */
void art_window(ArtScreen *screen, const ArtBox *box, unsigned design)
{
    const Tile *tiles = pause_window_tiles[design % PAUSE_WINDOW_DESIGNS];
    const u16 *colours = pause_window_colours[design % PAUSE_WINDOW_DESIGNS];
    int wide = box->columns * TILE, high = box->rows * TILE;

    for (int y = 0; y < high; y++) {
        int grey = pause_window_shades[(y * PAUSE_WINDOW_SHADES + PAUSE_WINDOW_SHADES - 1) / high];

        for (int x = 0; x < wide; x++) {
            const Tile *tile = &tiles[window_tile(box, (unsigned)x / TILE, (unsigned)y / TILE)];
            u8 dot = tile->dots[y % TILE][x % TILE];

            if (dot != 0) {
                put_dot(screen, box->x + x, box->y + y, colour_of(colours[dot], grey));
            }
        }
    }
}

/* ---- signs and letters ---- */

enum { END_OF_TEXT = 0, BLANK = 0xFF };

/* The next sign of a text, and the text on; END_OF_TEXT. */
static u32 next_sign(const char **text)
{
    const u8 *at = (const u8 *)*text;
    unsigned more = at[0] >= 0xE0 ? 2 : at[0] >= 0xC0 ? 1 : 0;
    u32 sign = more == 2 ? at[0] & 0x0Fu : more == 1 ? at[0] & 0x1Fu : at[0];

    if (sign == END_OF_TEXT) {
        return END_OF_TEXT;
    }
    for (at++; more > 0 && *at != 0; at++, more--) {
        sign = sign << 6 | (*at & 0x3Fu);
    }
    *text = (const char *)at;
    return sign;
}

/* The letters as they follow each other from a code on. */
typedef struct LetterRow { u8 first; const char *signs; } LetterRow;
static const LetterRow letter_rows[] = {
    { 0xA0, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!?/" },
    { 0xE3, ":&()'.,=-+%#" }
};
enum { SPACE_LARGE = 0xEF };

static u8 code_of(u32 sign)             /* BLANK: there is none */
{
    for (size_t i = 0; i < COUNT(letter_rows); i++) {
        const char *signs = letter_rows[i].signs;
        u8 code = letter_rows[i].first;

        for (u32 there = next_sign(&signs); there != END_OF_TEXT; there = next_sign(&signs), code++) {
            if (there == sign) {
                return code;
            }
        }
    }
    return BLANK;
}

bool art_has_letters(const char *text)
{
    for (u32 sign = next_sign(&text); sign != END_OF_TEXT; sign = next_sign(&text)) {
        if (sign != ' ' && code_of(sign) == BLANK) {
            return false;
        }
    }
    return true;
}

unsigned art_letters(const char *text)
{
    unsigned count = 0;

    while (next_sign(&text) != END_OF_TEXT) {
        count++;
    }
    return count;
}

unsigned art_large_codes(const char *text, u8 new_line, u8 *codes, unsigned most)
{
    unsigned count = 0;

    for (u32 sign = next_sign(&text); sign != END_OF_TEXT && count < most; sign = next_sign(&text)) {
        codes[count++] = sign == '|' ? new_line : sign == ' ' ? SPACE_LARGE : code_of(sign);
    }
    return count;
}

/* ---- small ---- */

static const u16 *colours_of(PauseColour colour)
{
    enum { RED = 31, LESS = 3 };
    static u16 green[PAUSE_LETTER_COLOURS];

    if (colour != COLOUR_GREEN) {
        return pause_letter_colours[colour];
    }
    for (unsigned n = 0; n < PAUSE_LETTER_COLOURS; n++) {
        u16 yellow = pause_letter_colours[COLOUR_YELLOW][n];

        green[n] = (u16)((yellow & ~RED) | (yellow & RED) / LESS);
    }
    return green;
}

static void put_letter(ArtScreen *screen, int x, int y, u8 code, PauseColour colour)
{
    if (code >= PAUSE_FIRST_LETTER && code != BLANK) {
        art_tile(screen, x, y, &pause_letters[code - PAUSE_FIRST_LETTER], colours_of(colour), false);
    }
}

void art_text(ArtScreen *screen, int x, int y, const char *text, PauseColour colour)
{
    for (u32 sign = next_sign(&text); sign != END_OF_TEXT; sign = next_sign(&text), x += LETTER_DOTS) {
        put_letter(screen, x, y, code_of(sign), colour);
    }
}

void art_codes(ArtScreen *screen, int x, int y, const u8 *codes, unsigned count, PauseColour colour)
{
    for (unsigned i = 0; i < count; i++, x += LETTER_DOTS) {
        put_letter(screen, x, y, codes[i], colour);
    }
}

/* ---- large ---- */

static void put_glyph(ArtScreen *screen, int x, int y, const Glyph *glyph, PauseColour colour)
{
    const u16 *colours = colours_of(colour);

    for (int row = 0; row < GLYPH_ROWS; row++) {
        for (int column = 0; column < GLYPH_COLUMNS; column++) {
            u8 dot = glyph->dots[row][column];

            if (dot != 0) {
                art_dot(screen, x + column, y + row, colours[dot]);
            }
        }
    }
}

int art_text_large(ArtScreen *screen, int x, int y, const char *text, PauseColour colour)
{
    for (u32 sign = next_sign(&text); sign != END_OF_TEXT; sign = next_sign(&text)) {
        u8 code = code_of(sign);

        if (code != BLANK) {
            put_glyph(screen, x, y, &text_glyphs[code], colour);
        }
        x += text_glyph_widths[code != BLANK ? code : SPACE_LARGE];
    }
    return x;
}

void art_story_name(ArtScreen *screen, int x, int y, const u16 *letters)
{
    for (unsigned i = 0; i < PAUSE_STORY_NAME && letters[i] != PAUSE_NO_LETTER; i++) {
        if (letters[i] < text_glyph_count) {
            put_glyph(screen, x, y, &text_glyphs[letters[i]], COLOUR_LARGE);
            x += text_glyph_widths[letters[i]];
        }
    }
}

/* ---- pictures ---- */

/* Two tiles by two. */
static void put_square(ArtScreen *screen, int x, int y, const Tile *tiles, const u16 *colours)
{
    for (int i = 0; i < 4; i++) {
        art_tile(screen, x + i % 2 * TILE, y + i / 2 * TILE, &tiles[i], colours, false);
    }
}

/* It stands before the letter, a dot higher. */
void art_hand(ArtScreen *screen, int x, int y)
{
    put_square(screen, x - ART_HAND, y - 1, pause_hand, pause_hand_colours);
}

void art_face(ArtScreen *screen, int x, int y, unsigned character)
{
    if (character < PAUSE_FACES) {
        put_square(screen, x, y, pause_faces[character], pause_face_colours[character]);
    }
}

void art_pause(ArtScreen *screen, int x, int y)
{
    enum { TOP = 1, BOTTOM = 6, BAR = 2, FIRST = 1, SECOND = 5, LIT = 3 };
    u16 white = pause_letter_colours[COLOUR_WHITE][LIT];

    for (int row = TOP; row <= BOTTOM; row++) {
        for (int beside = 0; beside < BAR; beside++) {
            art_dot(screen, x + FIRST + beside, y + row, white);
            art_dot(screen, x + SECOND + beside, y + row, white);
        }
    }
}
