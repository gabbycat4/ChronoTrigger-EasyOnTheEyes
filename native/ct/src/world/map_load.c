/* map_load.c: a world as it opens: its tiles, colours, maps, places and its first script. */
#include <string.h>

#include "world/world_effects.h"
#include "world/world_map.h"
#include "world/world_objects.h"
#include "world/world_people.h"

enum { GROUND_TILES = 1024, LAYER_3_TILES = 256, SPRITE_TILES = 512, LAYER_3_COLUMNS = 64 };

WorldMap world_map;
TileSet world_ground_tiles = TILES(16, GROUND_TILES);
TileSet world_layer_3_tiles = TILES(4, LAYER_3_TILES);
TileSet world_sprite_tiles = TILES(16, SPRITE_TILES);
TileMap world_layer_maps[2] = { MAP(WORLD_COLUMNS, WORLD_ROWS), MAP(WORLD_COLUMNS, WORLD_ROWS) };
TileMap world_layer_3_map = MAP(LAYER_3_COLUMNS, LAYER_3_ROWS);
TileMap world_long_layer_3_map = MAP(LONG_LAYER_3_COLUMNS, LAYER_3_ROWS);
bool world_layer_3_is_long;
TileSet world_wide_clouds_set = TILES(16, 12288);
TileMap world_wide_clouds_map = MAP(WIDE_CLOUDS_COLUMNS, WIDE_CLOUDS_ROWS);

/* The colours of the texts: line 8, the sprites' first. */
enum { TEXT_COLOURS = 128 };
static const u16 text_colours[4] = { 0x0000, 0x14A5, 0x294A, 0x6B5A };

/*
 * @routine C2:2703 WorldPlaceLeader
 *
 * WHAT IT DOES: Puts the leader at the place where the party arrives.
 */
void WorldPlaceLeader(void)
{
    game.travel.walkers[0] = (Spot){ (u16)(game.arrival.x * 8), (u16)(game.arrival.y * 8) };
}

/*
 * @routine C2:2720 WorldPlacePicture
 *
 * WHAT IT DOES: Places the picture so that the leader is in its middle.
 */
void WorldPlacePicture(void)
{
    enum { MIDDLE_COLUMN = 16, MIDDLE_ROW = 14 };

    for (unsigned layer = 0; layer < 2; layer++) {
        world_map.layers[layer].x = (u16)world_wrap_x((game.arrival.x - MIDDLE_COLUMN) * 8);
        world_map.layers[layer].y = (u16)world_wrap_y((game.arrival.y - MIDDLE_ROW) * 8);
    }
}

/*
 * @routine C2:2D70 WorldSendUnpacked
 *
 * WHAT IT DOES: Puts a block of tiles into a set.
 */
void WorldPutBlock(TileSet *set, u32 first, const BlockSet *blocks, unsigned number, u32 count)
{
    Bytes tiles = block(blocks, number);
    u32 there = tiles.size / sizeof(Tile);

    count = count < there ? count : there;
    if (first < set->count && count != 0) {
        tiles_write(set, first, (const Tile *)(const void *)tiles.at,
                    count < set->count - first ? count : set->count - first);
    }
}

/* ---- tiles and colours ---- */

/* A line of 16 colours of a block. */
static const u16 *colour_line(unsigned number, unsigned line)
{
    return (const u16 *)(const void *)block(&world_colour_blocks, number).at + line * LINE_COLOURS;
}

/*
 * @routine C2:2B61 WorldUnpackCharacters
 * @routine C2:2BBC WorldCopyCharacterTiles
 * @routine C2:2BCF WorldCopyCharacterExtraTiles
 * @routine C2:28ED WorldCopyCharacterColours
 *
 * WHAT IT DOES: Loads the tiles and the colours of the party's members, as they walk about.
 *
 * HOW: The block has 32 tiles for each character, and behind all of those two by two more for each.
 */
void WorldLoadParty(void)
{
    enum { EXTRA_TILES = 224, TILE_LINE = 16, FIRST_LINE = 12 };
    const Tile *tiles = (const Tile *)(const void *)block(&world_sprite_blocks, BLOCK_CHARACTERS).at;

    for (unsigned member = 0; member < PARTY; member++) {
        unsigned character = game.march[member];
        const u16 *colours;

        if (!member_there(member)) {
            continue;
        }
        tiles_write(&world_sprite_tiles, PARTY_TILES + PARTY_MEMBER_TILES * member,
                    tiles + PARTY_MEMBER_TILES * character, PARTY_MEMBER_TILES);
        for (unsigned row = 0; row < 2; row++) {
            tiles_write(&world_sprite_tiles, PARTY_EXTRA_TILES + 2 * member + TILE_LINE * row,
                        tiles + EXTRA_TILES + 2 * character + TILE_LINE * row, 2);
        }
        colours = colour_line(COLOURS_OF_CHARACTERS, character);
        for (unsigned n = 0; n < LINE_COLOURS / 2; n++) {
            unsigned to = (FIRST_LINE + member) * LINE_COLOURS + n;

            world_map.colours[to] = colours[n];
            picture.colours[to] = colours[n];
        }
    }
}

void WorldLoadLongLayer3(unsigned number)
{
    Bytes cells = block(&world_long_layer_3_maps, number);

    world_layer_3_is_long = cells.size == LONG_LAYER_3_COLUMNS * LAYER_3_ROWS * sizeof(Cell);
    if (world_layer_3_is_long) {
        memcpy(map_at(&world_long_layer_3_map, 0, 0), cells.at, cells.size);
        map_changed(&world_long_layer_3_map, 0, LAYER_3_ROWS);
    }
}

/*
 * @routine C2:2768 WorldUnpackSpriteTiles
 * @routine C2:27DE WorldUnpackLayerTiles
 * @routine C2:2826 WorldUnpackTextTiles
 * @routine C2:2854 WorldUnpackLayer3
 *
 * WHAT IT DOES: Loads a world's tiles, and layer 3's map.
 */
static void load_tiles(const WorldRecord *record)
{
    enum { SQUARE = 32 };

    tiles_clear(&world_sprite_tiles, 0, SPRITE_TILES);
    tiles_clear(&world_ground_tiles, 0, GROUND_TILES);
    tiles_clear(&world_layer_3_tiles, 0, LAYER_3_TILES);
    map_fill(&world_layer_3_map, 0, 0, LAYER_3_COLUMNS, LAYER_3_ROWS, (Cell){ 0 });
    world_layer_3_is_long = false;

    for (unsigned part = 0; part < WORLD_SPRITE_PARTS; part++) {
        if (record->sprites[part] != NO_BLOCK) {
            WorldPutBlock(&world_sprite_tiles, WORLD_PART_TILES * part, &world_sprite_blocks, record->sprites[part],
                          WORLD_PART_TILES);
        }
    }
    for (unsigned part = 0; part < WORLD_TILE_PARTS; part++) {
        if (record->tiles[part] != NO_BLOCK) {
            WorldPutBlock(&world_ground_tiles, WORLD_PART_TILES * part, &world_tile_blocks, record->tiles[part],
                          WORLD_PART_TILES);
        }
    }
    if (record->layer_3_tiles != NO_BLOCK) {
        WorldPutBlock(&world_layer_3_tiles, 0, &world_tile_blocks, record->layer_3_tiles, LAYER_3_TILES);
    }
    if (record->layer_3_map != NO_BLOCK) {
        Bytes cells = block(&world_layer_3_maps, record->layer_3_map);
        u32 count = cells.size / sizeof(Cell);

        for (u32 n = 0; n < count && n < LAYER_3_COLUMNS * LAYER_3_ROWS; n++) {
            map_put(&world_layer_3_map, n / (SQUARE * SQUARE) * SQUARE + n % SQUARE, n / SQUARE % SQUARE,
                    ((const Cell *)(const void *)cells.at)[n]);
        }
        WorldLoadLongLayer3(record->layer_3_map);
    }
}

/*
 * WHAT IT DOES: Puts the tiles of the sign with the year again: they lie among those of the party and of what moves.
 */
void WorldLoadYearSign(void)
{
    static const struct { u16 first, count; } RUNS[] = { { 361, 3 }, { 377, 3 }, { 392, 5 }, { 408, 5 }, { 416, 32 } };
    const WorldRecord *record = world_record();

    for (unsigned n = 0; n < COUNT(RUNS); n++) {
        unsigned from = RUNS[n].first % WORLD_PART_TILES;
        Bytes tiles = block(&world_sprite_blocks, record->sprites[RUNS[n].first / WORLD_PART_TILES]);

        tiles_write(&world_sprite_tiles, RUNS[n].first, (const Tile *)(const void *)tiles.at + from, RUNS[n].count);
    }
}

/*
 * @routine C2:2882 WorldUnpackColours
 *
 * WHAT IT DOES: Loads a world's colours, with those of the texts among them; the last line of the sprites' is the same
 * in all worlds.
 */
static void load_colours(const WorldRecord *record)
{
    enum { LAST_LINE = 15 };

    memset(world_map.colours, 0, sizeof world_map.colours);
    if (record->colours != NO_BLOCK) {
        Bytes colours = block(&world_colour_blocks, record->colours);

        memcpy(world_map.colours, colours.at,
               colours.size < sizeof world_map.colours ? colours.size : sizeof world_map.colours);
    }
    memcpy(world_map.colours + TEXT_COLOURS, text_colours, sizeof text_colours);
    memcpy(picture.colours, world_map.colours, sizeof picture.colours);
    memcpy(picture.colours + LAST_LINE * LINE_COLOURS, world_fixed_colours[FIXED_COLOUR_LINES - 1],
           LINE_COLOURS * sizeof(u16));
}

/*
 * @routine C2:2D91 WorldLoadStoryGraphics
 *
 * WHAT IT DOES: From a late point of the story on, puts other sprite tiles and colours in place of some, in four of the
 * worlds.
 */
static void load_late_graphics(void)
{
    enum { LATE_IN_THE_STORY = 0xD4, LATE_TILES = 64, LATE_AT = 192, LAST_AT = 0 };
    enum { FIRST = 0x1F0, SECOND = 0x1F1, THIRD = 0x1F2, SEVENTH = 0x1F6 };
    enum { LINE = 9, SECOND_LINE = 11, SECOND_LINE_FLAGGED = 10, FLAG = 0x80 };
    unsigned line = LINE;

    if (game.story[STORY_PROGRESS] < LATE_IN_THE_STORY) {
        return;
    }
    if (world_is(SEVENTH)) {
        WorldPutBlock(&world_sprite_tiles, LAST_AT, &world_sprite_blocks, BLOCK_LATE_SPRITES, LATE_TILES);
        return;
    }
    if (!world_is(FIRST) && !world_is(SECOND) && !world_is(THIRD)) {
        return;
    }
    WorldPutBlock(&world_sprite_tiles, LATE_AT, &world_sprite_blocks, BLOCK_LATE_SPRITES, LATE_TILES);
    if (world_is(SECOND)) {
        line = (world_event_flags()[1] & FLAG) != 0 ? SECOND_LINE_FLAGGED : SECOND_LINE;
    }
    memcpy(picture.colours + line * LINE_COLOURS, colour_line(COLOURS_LATE, 0),
           block(&world_colour_blocks, COLOURS_LATE).size);
}

/*
 * @routine C2:2CC1 WorldLoadGraphics
 *
 * WHAT IT DOES: Loads all tiles and colours of a world.
 */
static void load_graphics(void)
{
    const WorldRecord *record = world_record();

    load_tiles(record);
    load_colours(record);
    WorldLoadParty();
    load_late_graphics();
}

/* ---- maps and places ---- */

/*
 * @routine C2:298C WorldUnpackMaps
 *
 * WHAT IT DOES: Loads the maps of both layers.
 */
static void load_maps(const WorldRecord *record)
{
    const WorldMaps *maps = record->maps != NO_BLOCK ? &world_maps[record->maps] : NULL;

    for (unsigned layer = 0; layer < 2; layer++) {
        for (unsigned row = 0; row < WORLD_BIG_ROWS; row++) {
            for (unsigned column = 0; column < WORLD_BIG_COLUMNS; column++) {
                WorldPutBigTile(layer, column, row, maps != NULL ? (*maps)[layer][row][column] : 0);
            }
        }
    }
}

static void load_wide_clouds(void)
{
    if (world_is(WORLD_OVER_CLOUDS)) {
        tiles_write(&world_wide_clouds_set, 0, world_wide_clouds_tiles, world_wide_clouds_tile_count);
        memcpy(map_at(&world_wide_clouds_map, 0, 0), world_wide_clouds,
               WIDE_CLOUDS_COLUMNS * WIDE_CLOUDS_ROWS * sizeof(Cell));
        map_changed(&world_wide_clouds_map, 0, WIDE_CLOUDS_ROWS);
    }
}

/*
 * @routine C2:2A44 WorldUnpackPlaces
 *
 * WHAT IT DOES: Loads a world's exits and the two lists of places where something happens. Scripts switch them on and
 * off.
 */
static void load_places(const WorldRecord *record)
{
    memcpy(world_map.exits, world_exits + record->first_exit, record->exits * sizeof(WorldExit));
    memcpy(world_map.events, world_events + record->first_event, record->events * sizeof(WorldEvent));
    memcpy(world_map.marks, world_marks + record->first_mark, record->marks * sizeof(WorldMark));
}

/*
 * @routine C2:2C1D WorldLoad
 * @routine C2:274D WorldFindRecord
 *
 * WHAT IT DOES: Loads the world that game.arrival names: all that belongs to it begins anew, its graphics, maps and
 * places are loaded, and its first script starts.
 */
void WorldLoad(void)
{
    enum { VISIT_ASKED = 0x04 };
    const WorldRecord *record;

    memset(&world_map, 0, sizeof world_map);
    world_map.number = (u8)(game.arrival.place - FIRST_WORLD) % WORLDS;
    world_map.main_state = WORLD_BEGINS;
    world_map.exit_found = NOTHING_FOUND;
    world_map.event_found = NOTHING_FOUND;
    world_map.mark_found = NOTHING_FOUND;
    for (unsigned member = 0; member < PARTY; member++) {
        world_map.walker_scripts[member] = NO_WORLD_STEP;
    }
    world_map.other_script = NO_WORLD_STEP;
    game.travel.guidance = LED_BY_PAD;
    game.travel.guidance_before = LED_BY_PAD;
    game.travel.place_signs = 0;
    game.travel.song = game.song;
    game.travel.epoch_status &= (u8)~VISIT_ASKED;

    record = world_record();
    load_graphics();
    load_maps(record);
    load_wide_clouds();
    load_places(record);
    WorldPlaceLeader();
    WorldPlacePicture();
    WorldStartScript(world_first_steps[world_map.number]);
}
