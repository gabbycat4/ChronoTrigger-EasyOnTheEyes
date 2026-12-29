/* pause.c: the pause screen's data (src/data/pause_tables.h): what the menus' windows, letters, hand and small faces are made
 * of, and the names of the chapters and eras that a saved game is shown with (pause.py). It is a part of its own, so that the
 * pause screen asks nothing of the menus. */
#include "take.h"
#include "text.h"

enum { DESIGNS = 8, WINDOW_TILES = 20 };
enum { CHARACTERS = 7, FACE_TILES = 4 };
enum { CHAPTERS = 26, ERAS = 8, PLACES = 512 };
enum { NAME_LETTERS = 24, NO_LETTER = 0xFFFF };

/* The menus' small letters by their code, from 0x20 up. Sixteen of them are each version's own. The Latin letters are in the
 * American version alone, the kana in the Japanese one; both are for both languages. */
static void pack_letters(const Rom *rom, Pack *pack)
{
    enum { LETTER_BYTES = 0xE00, OWN_AT = 0x100, OWN_BYTES = 0x100 };
    u8 *data = get_copy(rom_bytes(rom, 0xFF8E60, LETTER_BYTES), LETTER_BYTES);
    Bytes dots = { 0 };

    memcpy(data + OWN_AT, rom_bytes(rom, VER(rom, 0xFFC9FC, 0xFFC896), OWN_BYTES), OWN_BYTES);
    put_tiles(&dots, data, LETTER_BYTES, 2);
    pack_bytes(pack, "pause_letters", &dots, 64);
}

/* Sets of four, by PauseColour: the letters of a menu, those of a choice that is not in force, the large letters, and what
 * the settings screen says a setting stands at. */
static void pack_letter_colours(const Rom *rom, Pack *pack)
{
    const u32 places[] = { 0xFF9C68, 0xFF9C70, 0xFF9C78, VER(rom, 0xFFCBB4, 0xFFCA4E) };
    Bytes colours = { 0 };
    int i;

    for (i = 0; i < COUNT(places); i++) {
        put_bytes(&colours, rom_bytes(rom, places[i], 8), 8);
    }
    pack_bytes(pack, "pause_letter_colours", &colours, 8);
}

/* The sixteen steps of a window's height as grey that is added to its colours, or taken away. Each is two registers:
 * whether to take away, and how much. */
static void pack_window_shades(const Rom *rom, Pack *pack)
{
    int shades[16], i;

    for (i = 0; i < COUNT(shades); i++) {
        int word = rom_u16(rom, VER(rom, 0xC28771, 0xC2876D) + 2 * i), grey = word >> 8 & 31;

        shades[i] = word & 0x80 ? -grey : grey;
    }
    pack_u8(pack, "pause_window_shades", shades, COUNT(shades));
}

/* Its four tiles, and its four colours, which are the last of the sprites' first sixteen. Only two planes count: the menus
 * make the other two of them (MenuFillUpperPlanes). */
static void pack_hand(const Rom *rom, Pack *pack)
{
    Bytes dots = { 0 };
    size_t i;

    put_tiles(&dots, rom_bytes(rom, 0xFF9CF0, 0x40), 0x40, 4);
    put_tiles(&dots, rom_bytes(rom, 0xFF9D30, 0x40), 0x40, 4);
    for (i = 0; i < dots.n; i++) {
        dots.p[i] &= 3;
    }
    pack_bytes(pack, "pause_hand", &dots, 64);
    take(rom, pack, "pause_hand_colours", 0xFF9DF0 + 12 * 2, 4, 2);
}

static void pack_faces(const Rom *rom, Pack *pack)
{
    enum { TILES = CHARACTERS * FACE_TILES, FACE_BYTES = FACE_TILES * 64 };
    Bytes sheet = { 0 }, faces = { 0 };
    int i;

    put_tiles(&sheet, rom_bytes(rom, VER(rom, 0xFFE55C, 0xFFDD90), TILES * 32), TILES * 32, 4);
    for (i = 0; i < CHARACTERS; i++) {
        int tile = rom_u8(rom, VER(rom, 0xC2D4B4, 0xC2D55D) + i) - 0xE0;

        if (tile < 0 || tile > TILES - FACE_TILES) {
            fail("a small face has no tiles");
        }
        put_bytes(&faces, sheet.p + tile * 64, FACE_BYTES);
    }
    pack_bytes(pack, "pause_faces", &faces, FACE_BYTES);
}

static void add_letters(Ints *out, const u8 *of, size_t count)
{
    size_t i;

    for (i = 0; i < count; i++) {
        if (of[i] == 1 || of[i] == 2) {
            add_int(out, of[i] << 8 | of[i + 1]);
            i++;
        } else {
            add_int(out, of[i]);
        }
    }
}

static void add_word(Ints *out, const Blocks *words, int word)
{
    if (word >= words->n) {
        fail("there is no common word %d", word);
    }
    add_letters(out, words->p[word].data, words->p[word].n);
}

/* A text as numbers of the large letters (text_glyphs), the common words in it written out. */
static void put_spelt(Bytes *b, const Rom *rom, const Blocks *words, u32 place)
{
    const u8 *at = rom_bytes(rom, place, text_length(rom, place, -1));
    int first_letter = VER(rom, 0xA0, 0x40), i;
    Ints out = { 0 };

    for (; *at != 0; at++) {
        int code = *at;

        if (code >= first_letter) {
            add_letters(&out, at, 1);
        } else if (code == 1 || code == 2) {
            add_letters(&out, at, 2);
            at++;
        } else if (code >= 0x21) {
            add_word(&out, words, code - 0x21);
        } else if (code == 0x12 && at[1] >= 8) {
            add_word(&out, words, at[1] - 8 + 31);
            at++;
        } else {
            fail("a name with the code %d in it", code);
        }
    }
    if (out.n > NAME_LETTERS) {
        fail("a name of %d letters", out.n);
    }
    for (i = 0; i < NAME_LETTERS; i++) {
        put_u16(b, i < out.n ? out.p[i] : NO_LETTER);
    }
}

static void pack_spelt(const Rom *rom, Pack *pack, const char *name, const Blocks *words, u32 place, int count)
{
    Bytes names = { 0 };
    int i;

    for (i = 0; i < count; i++) {
        put_spelt(&names, rom, words, 0xFF0000 | (u32)rom_u16(rom, place + (u32)i * 2));
    }
    pack_bytes(pack, name, &names, NAME_LETTERS * 2);
}

/* The era of each place: half a byte for one, the lower half first. */
static void pack_place_eras(const Rom *rom, Pack *pack)
{
    const u8 *halves = rom_bytes(rom, VER(rom, 0xFFD296, 0xFFCF90), PLACES / 2);
    int eras[PLACES], i;

    for (i = 0; i < PLACES; i++) {
        eras[i] = halves[i / 2] >> (i % 2 * 4) & 15;
    }
    pack_u8(pack, "pause_place_eras", eras, PLACES);
}

void build_pause(const Rom *rom, Pack *pack)
{
    Blocks words = text_common_words(rom);

    pack_letters(rom, pack);
    pack_letter_colours(rom, pack);
    take_tiles(rom, pack, "pause_window_tiles", 0xFF9E10, DESIGNS * WINDOW_TILES, 4, WINDOW_TILES);
    take(rom, pack, "pause_window_colours", 0xFFB210, DESIGNS, 16);
    take(rom, pack, "pause_window_pattern", VER(rom, 0xC2EEF5, 0xC2F027), 16, 1);
    pack_window_shades(rom, pack);
    pack_hand(rom, pack);
    pack_faces(rom, pack);
    take(rom, pack, "pause_face_colours", VER(rom, 0xFFCC84, 0xFFCB1E), CHARACTERS, 32);

    pack_spelt(rom, pack, "pause_chapters", &words, VER(rom, 0xFFD03E, 0xFFCE34), CHAPTERS);
    take(rom, pack, "pause_chapter_starts", VER(rom, 0xFFD024, 0xFFCE1A), CHAPTERS, 1);
    pack_spelt(rom, pack, "pause_eras", &words, VER(rom, 0xFFD396, 0xFFD090), ERAS);
    pack_place_eras(rom, pack);
}
