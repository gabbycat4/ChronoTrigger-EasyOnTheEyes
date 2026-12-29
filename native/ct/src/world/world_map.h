/*
 * world_map.h: the world that is open: its two layers, its ground and places, and what the main loop is to do.
 *
 * Both layers are whole in their tile maps, WORLD_COLUMNS by WORLD_ROWS small tiles, and go round at their edges, so
 * that scrolling is no more than another place of the picture. world_map.map keeps the same in big tiles, for the
 * ground and for scripts that change it; WorldPutBigTile writes both.
 *
 * Tile sets: world_ground_tiles for layers 1 and 2, world_layer_3_tiles for clouds and light, world_sprite_tiles:
 *   tiles 0 to 255    the world's own things, and what its scripts put there
 *   tiles 256 to 383  the party: 32 for each member, and two by two more at 352 and 368 (PARTY_TILES)
 *   tiles 384 to 479  the craft, and things that move (world_sprite_blocks[BLOCK_MOVING_SPRITES])
 *   tiles 480 to 511  the place's name
 * The dial and the era's map have sets of their own (world_craft.h).
 */
#ifndef CT_WORLD_MAP_H
#define CT_WORLD_MAP_H

#include "data/world_map_tables.h"
#include "system/flow.h"
#include "system/game.h"
#include "video/picture.h"

enum { WORLD_COLUMNS = 192, WORLD_ROWS = 128 };         /* small tiles */

/* ---- what the main loop does (main_loop.c) ---- */

typedef enum WorldMainState {           /* $7E027C */
    WORLD_BEGINS,                       /* the world's script has not let the party go yet */
    WORLD_WALKS,                        /* the party goes about */
    WORLD_LEAVES,                       /* to game.arrival */
    WORLD_ENTERS,                       /* the place of the exit underfoot */
    WORLD_RESTS,                        /* for good; no script asks for it */
    WORLD_OPENS_MENU,
    WORLD_OPENS_ERA_MAP,
    WORLD_SCENE,                        /* a script leads */
    WORLD_OPENS_DIAL,
    WORLD_OPENS_EXCHANGE
} WorldMainState;

/* Whose screen it is. */
typedef enum WorldShown { SHOWS_WORLD, SHOWS_DIAL, SHOWS_ERA_MAP } WorldShown;
extern u8 world_shown;                  /* the dial and the era's map set it; WorldBringBack sets it back */

/* ---- the world ---- */

enum { NOTHING_FOUND = -1, TRAIL_PLACES = 16, REGIONS_WITH_SONG = 11 };

typedef struct WorldLayer { u16 x, y; } WorldLayer;     /* the dot of the map in the screen's upper left corner */

typedef struct WorldMap {
    u8 number;                          /* 0 to 7: game.arrival.place less FIRST_WORLD */
    u8 main_state;                      /* WorldMainState */
    WorldLayer layers[2];
    u8 map[2][WORLD_BIG_ROWS][WORLD_BIG_COLUMNS];       /* as scripts have changed it */
    u16 colours[256];                   /* the world's, as it opened */

    /* places */
    WorldExit exits[WORLD_MOST_EXITS];
    WorldEvent events[WORLD_MOST_EVENTS];
    WorldMark marks[WORLD_MOST_MARKS];
    s16 exit_found, event_found, mark_found;    /* what the leader stands on: numbers in those, or NOTHING_FOUND */
    u8 mark_value;                      /* $1B47 */
    u8 place_name;                      /* $1B58: that is to be shown; 0 none */
    bool place_name_again;              /* it has to be drawn anew */

    /* who leads */
    u16 walker_scripts[PARTY];          /* $1B3B: of scripts, for the members to walk by; NO_WORLD_STEP: none */
    u16 other_script;                   /* $1B41: and the character 7, who is nobody */
    bool event_over;                    /* $1B43: the event's script is over and the pad leads again */
    Spot trail[TRAIL_PLACES];           /* $1B5B: the last places of the leader */
    u8 trail_at;                        /* where the next one goes */
    u8 frames_idle[PARTY];              /* $02B1: how long the leader and the followers have stood */
    s16 moved_x, moved_y;               /* $1BF1: how far the party moved in this frame, for what goes along with it */
    bool epoch_is_up, dactyl_is_up;     /* $1BEF, $1BF0 */

    /* what scripts note */
    u8 mark;                            /* $1B48, and the era's map: it is being closed */
    u8 frames_still;                    /* $1BF7: counted by a script; every step of the leader sets it back */
    u8 answer;                          /* $0000: of a routine */
    u8 region_songs[REGIONS_WITH_SONG]; /* $1B9B */
    u8 party_kept[PARTY];               /* $1BA3 */
    u8 chance_place;                    /* $1B30 */

    /* the blocks that scripts asked for, for STEP_PUT_TILES and STEP_COLOURS */
    u8 asked_kind, asked;               /* AskedKind; number of the block */
    u8 asked_colours;                   /* number in world_colour_blocks */
} WorldMap;
extern WorldMap world_map;

typedef enum AskedKind { ASKED_NOTHING, ASKED_TILES, ASKED_LAYER_3, ASKED_SPRITES, ASKED_BLOCK_PATTERN } AskedKind;

/* The sixteen bytes of the story that are about the worlds; the scripts' VALUE_EVENT_FLAGS. */
enum { STORY_WORLD_FLAGS = 0x1F0 };
static inline u8 *world_event_flags(void) { return &game.story[STORY_WORLD_FLAGS]; }

static inline const WorldRecord *world_record(void) { return &world_records[world_map.number]; }
/* By the number, for what is so in one world alone: 0x1F0 to 0x1F7. */
enum { WORLD_OVER_CLOUDS = 0x1F5 };
static inline bool world_is(u16 place) { return world_map.number == place - FIRST_WORLD; }

/* The party leaves for `to`; what it comes back to is where it is now (main_loop.c). */
void WorldGoTo(Arrival to);

/* ---- the picture's parts (map_load.c) ---- */

enum { PARTY_TILES = 256, PARTY_MEMBER_TILES = 32, PARTY_EXTRA_TILES = 352, NAME_TILES = 480, NAME_COLUMNS = 12 };
extern TileSet world_ground_tiles, world_layer_3_tiles, world_sprite_tiles;
extern TileMap world_layer_maps[2], world_layer_3_map;
/* The long one of layer 3 (world_long_layer_3_maps), and whether there is one: WorldShowLayers shows it in a window
   that is wider than the short one. */
extern TileMap world_long_layer_3_map;
extern bool world_layer_3_is_long;
void WorldLoadLongLayer3(unsigned number);      /* of world_layer_3_maps */
/* Layer 1 of the world over the clouds, for a wide window. */
extern TileSet world_wide_clouds_set;
extern TileMap world_wide_clouds_map;

void WorldLoad(void);                   /* a world opens */
void WorldLoadParty(void);              /* the members' tiles and colours: after a menu too, by who is there now */
void WorldLoadYearSign(void);           /* its tiles: the language can have changed */
/* `count` tiles, or as many as there are, of a block to a set's from `first` on. */
void WorldPutBlock(TileSet *set, u32 first, const BlockSet *blocks, unsigned number, u32 count);
void WorldPlaceLeader(void);            /* by game.arrival */
void WorldPlacePicture(void);

/* ---- the layers (map_draw.c, map_scroll.c) ---- */

void WorldDrawLayer(unsigned layer);    /* the picture stands on a whole small tile again */
void WorldPutBigTile(unsigned layer, unsigned column, unsigned row, u8 big_tile);
/* A layer, 0 or 1, by so many dots; back and up are negative. */
void WorldScrollAcross(unsigned layer, int dots);
void WorldScrollUpOrDown(unsigned layer, int dots);
static inline void WorldScrollBoth(int across, int down)
{
    for (unsigned layer = 0; layer < 2; layer++) {
        WorldScrollAcross(layer, across);
        WorldScrollUpOrDown(layer, down);
    }
}
/* Where a place of the map is on the screen, by layer 2, the short way round from the screen's middle. */
int WorldOnScreenX(int x);
int WorldOnScreenY(int y);

/* ---- the whole world as one plane (map_draw.c) ----
 *
 * For the tilted ground and the era's map, which picture_ground (video/picture.h) shows from any distance and angle:
 * both layers in one, every dot of them, in the world's own 256 colours. The world lies there once, its dot 0, 0 at the
 * plane's; past its edges the plane is see-through. The original had a picture of 96 by 128 dots for both: a dot of
 * that is 16 of the plane's across and 8 down. */
typedef enum WorldPlaneLayers { PLANE_LAYER_1_OVER_2, PLANE_LAYER_2_ALONE } WorldPlaneLayers;
extern TileSet world_plane_tiles;
extern TileMap world_plane_map;         /* WORLD_COLUMNS by WORLD_ROWS */
void WorldDrawPlane(WorldPlaneLayers layers);

/* ---- the ground and the places (map_lookups.c) ---- */

u8 WorldReadGround(int column, int row);        /* small tiles, any: the bits of GROUND_ */
u8 WorldReadRegion(int column, int row);        /* big tiles, any: 0 to 15 */
/* Of what was found under the leader (world_map.exit_found and the two beside it): */
void WorldReadExitName(void);           /* its name is to be shown */
u16 WorldReadEventScript(void);         /* the first step of its script, or NO_WORLD_STEP */
void WorldReadMark(void);               /* into world_map.mark_value */

/* ---- the screen (engine_start.c, map_keep.c) ---- */

void WorldSetScreen(void);              /* the layers, sprites and settings that a world begins with; dark */
/* How far the camera that is shown is from the game's, in 256ths of a dot, for a picture that glides (eyes/ease.h);
   WorldShowLayers finds it. */
typedef struct WorldEase { s16 x, y; } WorldEase;
extern WorldEase world_ease;
void WorldShowLayers(void);             /* each frame: the picture's scrolls by the layers' places */
/* Before another screen, and after it: the objects, the colours and all that scripts have set of the picture. The tiles
   and maps of a world stay in place, since no other screen has them. */
void WorldKeep(void);
void WorldBringBack(void);

#endif
