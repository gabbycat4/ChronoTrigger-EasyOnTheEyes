/* btlgfx_windows.c: what a battle's windows are made of (src/data/btlgfx_windows_tables.h): the font, the tiles of the small
 * sprites, the frames, the words in the windows, the messages (btlgfx_windows.py). */
#include "take.h"
#include "text.h"

enum { ROWS = 6, COLUMNS = 32 };
enum { COMMON_TILES = 0x200 };
enum { MESSAGES = 14, SPEECHES = 228, TECHNIQUES = 128 };

/* The sprite tiles that every battle has, by the numbers they had. */
static void common_tiles(const Rom *rom, Pack *pack)
{
    static const struct { int first; u32 place; int count, planes; } sets[] = {
        { 0x00, 0xFF9CF0, 2, 4 }, { 0x10, 0xFF9D30, 2, 4 }, { 0x02, 0xD15E82, 2, 4 },
        { 0x06, 0xD15EC2, 2, 4 }, { 0x190, 0xD14C80, 16, 2 }, { 0x1A0, 0xD13900, 64, 4 },
    };
    u8 *out = NEW(u8, COMMON_TILES * 64);
    int i;

    for (i = 0; i < COUNT(sets); i++) {
        size_t bytes = (size_t)(sets[i].count * sets[i].planes * 8);
        Bytes dots = { 0 };

        put_tiles(&dots, rom_bytes(rom, sets[i].place, bytes), bytes, sets[i].planes);
        memcpy(out + sets[i].first * 64, dots.p, dots.n);
    }
    pack_raw(pack, "battle_common_tiles", out, COMMON_TILES * 64, 64);
}

static void put_cells(Bytes *out, const Rom *rom, u32 place, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        put_cell(out, rom_u16(rom, place + 2 * (u32)i));
    }
}

/* The frames, cells of layer 1. */
static void frames(const Rom *rom, Pack *pack)
{
    enum { CELL = 6 };
    Bytes windows = { 0 }, message = { 0 }, commands = { 0 };

    put_cells(&windows, rom, 0xD15800, ROWS * COLUMNS);
    put_cells(&windows, rom, 0xD15A50, ROWS * COLUMNS);
    put_cells(&windows, rom, 0xD15BD0, ROWS * COLUMNS);
    pack_bytes(pack, "window_frames", &windows, ROWS * COLUMNS * CELL);
    put_cells(&message, rom, 0xD15D50, 3 * COLUMNS);
    pack_bytes(pack, "message_frame", &message, COLUMNS * CELL);
    put_cells(&commands, rom, 0xD159FC, 6 * 7);
    pack_bytes(pack, "command_window_frame", &commands, 7 * CELL);
}

static void headings(const Rom *rom, Pack *pack)
{
    enum { WIDE = 18 };

    pack_raw(pack, "technique_headings", rom_bytes(rom, 0xCCFB4B, 2 * WIDE), 2 * WIDE, WIDE);
}

static void messages(const Rom *rom, Pack *pack, const char *name, u32 place, int count)
{
    Blocks texts = text_list(rom, place, count);

    pack_blocks(pack, name, &texts);
}

void build_btlgfx_windows(const Rom *rom, Pack *pack)
{
    share("window_frames");
    share("message_frame");
    share("command_window_frame");
    share("battle_text_colours");
    share("message_times");
    share("message_sounds");

    take_tiles(rom, pack, "battle_font", 0xFF8C60, 256, 2, 1);
    common_tiles(rom, pack);
    take(rom, pack, "battle_text_colours", 0xFF9C68, 2, 8);
    frames(rom, pack);

    /* ---- the words in them, letters of the battle's font ---- */
    take(rom, pack, "command_words", VER(rom, 0xCCFA41, 0xCCFA5C), 2, 42);
    take(rom, pack, "technique_window_side", VER(rom, 0xCCFA95, 0xCCFAB0), 6, 9);
    headings(rom, pack);

    /* ---- messages ---- */
    take(rom, pack, "message_times", 0xCD019D, 8, 1);
    take(rom, pack, "message_sounds", 0xD1EE99, 16, 1);
    messages(rom, pack, "battle_messages", 0xCEEF11, MESSAGES);
    messages(rom, pack, "enemy_speeches", VER(rom, 0xCCCBC9, 0xCCD000), SPEECHES);
    messages(rom, pack, "technique_helps", VER(rom, 0xCC3A09, 0xCC3800), TECHNIQUES);
}
