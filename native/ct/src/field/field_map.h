/*
 * field_map.h: a place's map: its layers and what lies on their tiles, the view of it and how that scrolls, the leader's
 * step against the walls, and what the map asks for as the leader walks (exits, doors, chests).
 *
 * Three units are in use, and a name says which:
 *
 *   tile        a map tile of 16 dots: columns and rows. A place has 16 to 64 of them each way.
 *   place       where something stands on the map, in 256ths of a tile (16ths of a dot): Spots, and the objects' x and y.
 *   dot         of the picture.
 *
 * A step is what something goes in a frame, in 16ths of a dot, so it is added to a place as it is.
 *
 * The map is drawn whole (field_video.h). So nothing here draws edges as the view moves; whoever changes tiles calls
 * MapDrawTiles, and scrolling is no more than a new x and y of the layers.
 */
#ifndef CT_FIELD_MAP_H
#define CT_FIELD_MAP_H

#include "data/field_places_tables.h"
#include "field/field_video.h"
#include "system/flow.h"
#include "system/game.h"

enum {
    MAP_SIDE = 64,                      /* tiles, the most there are each way */
    TILE_DOTS = 16,
    TILE_PLACES = 0x100,                /* places in a tile */
    STEP_DOT = 0x10,                    /* a step of one dot */
    NO_EXIT = 0x80, NO_CHEST = 0x80     /* on the planes of exits and chests */
};

/* What a tile is to walk on, MapGround, and the ScrollLimits are in data/field_places_tables.h. */

/* ---- the layers ---- */

typedef struct MapLayer {
    u8 columns, rows;                   /* tiles: 16, 32, 48 or 64; $7E0BCB */
    u8 column_mask, row_mask;           /* keep a tile's number inside; a layer of 48 has the mask of 64 */
    bool there;                         /* layer 3 only: $7E0BCA */
    bool on_its_own;                    /* does not go along with the view, only by its drift; $7E1D36 */
    bool half_speed;                    /* layer 2: goes half as far as the view; $7E0BC9 */
    bool goes_round;                    /* it drifts or is on its own: the original had drawn all of it at once and let
                                           it go round; $7E1D35. loop_ says after how many cells */
    u8 loop_columns, loop_rows;         /* cells of 8 dots: 32, 64 or 128 */
    s32 x, y;                           /* the dot of the layer at the screen's upper left corner. For one of half
                                           speed in halves of a dot: MapLayerX, MapLayerY give the dots of any */
    s8 rest_x, rest_y;                  /* what it has still to go, less than a dot, with its sign; $7E1D3B */
    s8 drift_x, drift_y;                /* its own movement, a step; $7E1D37. Layer 1 has none */
    s8 event_x, event_y;                /* the step a script gives it; $7E1D24 */
} MapLayer;

/* A tile of a layer: 0 to 511 in layers 1 and 2, 0 to 255 in layer 3. */
typedef struct FieldMap {
    MapLayer layers[FIELD_LAYERS];
    u16 tiles[FIELD_LAYERS][MAP_SIDE][MAP_SIDE];    /* row, column; $7E3000 */
    MapGround ground[MAP_SIDE][MAP_SIDE];           /* of layer 1's size */
    u8 exits[MAP_SIDE][MAP_SIDE];       /* the number of the exit on the tile among the place's, or NO_EXIT; $7E7080 */
    u8 chests[MAP_SIDE][MAP_SIDE];      /* of the chest, or NO_CHEST; $7E70C0 */

    ScrollLimits limits;                /* $7E1D1A; scripts change them */
    u8 main, sub;                       /* $7E0BD7, $7E0BD8: the layers the place shows; scripts change them */
    ColourMixing mixing;                /* $7E0BDF: the place's own */
    bool layer_3_given_up;              /* $7E01BB: the place has no tiles for it */
    bool scrolls;                       /* $7E0120: else the leader walks through everything (map_scrolling_on) */
    bool shakes;                        /* $7E01BC. No layer moves for it: FieldScreenShow shows them a dot aside,
                                           but for those that are on their own */
    u8 event_scroll_frames;             /* $7E1D4D: how long the layers' event_x and event_y last; 0 for good */

    /* a scrolling that a script has asked for, $7E1D00 */
    u8 goal_state;                      /* ScrollGoal */
    bool goal_column_reached, goal_row_reached;
    u8 goal_left, goal_top;             /* in the units of MapViewLeft */
} FieldMap;
extern FieldMap field_map;
typedef enum ScrollGoal { SCROLL_NO_GOAL, SCROLL_UNDER_WAY, SCROLL_ARRIVED } ScrollGoal;

static inline int MapLayerX(const MapLayer *layer) { return layer->half_speed ? layer->x >> 1 : layer->x; }
static inline int MapLayerY(const MapLayer *layer) { return layer->half_speed ? layer->y >> 1 : layer->y; }

/* The view is layer 1's part on the screen. Its edges in units of 8 dots ($7E1D0A), which is how the original measured
   what is on the screen; the right and the lower one are past the screen. They are bytes: left of the map's edge they
   are high. */
enum { VIEW_COLUMNS = 32, VIEW_ROWS = 28 };
static inline u8 MapViewLeft(void) { return (u8)(field_map.layers[LAYER_1].x >> 3); }
static inline u8 MapViewTop(void) { return (u8)(field_map.layers[LAYER_1].y >> 3); }
static inline u8 MapViewRight(void) { return (u8)(MapViewLeft() + VIEW_COLUMNS); }
static inline u8 MapViewBottom(void) { return (u8)(MapViewTop() + VIEW_ROWS); }

/* A tile kept inside layer 1. */
typedef struct TileSpot { u8 column, row; } TileSpot;
static inline TileSpot MapInside(int column, int row)
{
    const MapLayer *layer = &field_map.layers[LAYER_1];

    return (TileSpot){ (u8)(column & layer->column_mask), (u8)(row & layer->row_mask) };
}
static inline MapGround *MapGroundOf(TileSpot tile) { return &field_map.ground[tile.row][tile.column]; }

/* ---- the leader's step, $7E1D2A to $7E1D73 ---- */

typedef struct WalkStep {
    s8 push_x, push_y;                  /* by the ground the leader stands on; $7E1D2A, scripts set it too */
    s8 pad_x, pad_y;                    /* asked for by the pad; $7E1D2C */
    s16 x, y;                           /* the frame's step: first of both together, then what walls leave of it, then
                                           what the view gets; $7E1D2E */
    s8 leader_x, leader_y;              /* what the leader itself goes; $7E1D32 */
    bool on_ladder, is_pushed;          /* $7E1D34 bits 2 and 3 */
    u8 leader_height;                   /* $7E0155 */
    bool rests;                         /* the party rests in this frame of an even slanting way (map_scroll_frame.c); */
    u8 slant_frame;                     /* which of SLANT_TURN frames it is, from 1 on */
    u8 evened;                          /* so many frames more the party's places are taken together for it */
} WalkStep;
extern WalkStep walk_step;

/* Where in a tile something is: a place across and down, map tiles in the high byte. */
typedef struct Place { u16 x, y; } Place;

/* What the ground is at one exact spot (MapGroundAtSpot). */
typedef struct SpotGround {
    GroundLevel level;
    u8 upper_depth, lower_depth;        /* the priority, 2 or 3, of the sprites of who stands there */
    bool ladder;
} SpotGround;

/* ---- things on the map that open ---- */

enum { DOORS_REMEMBERED = 16 };
typedef struct FieldDoors {
    TileSpot asked;                     /* $7E015B: the door the leader has come to */
    TileSpot opened[DOORS_REMEMBERED];  /* $7F1CC8: since the place was entered */
    u8 opened_count;
    TileSpot chest;                     /* $7E015D: the chest that was opened */
    u8 door_sound, chest_sound;         /* $7E01FC, $7E01FB */
} FieldDoors;
extern FieldDoors field_doors;

/* The exit taken, as an arrival: $7E0112. Its facing has 4 bits and bit 7 of the exit's record. */
extern Arrival exit_taken;

/* ---- a block of the map to copy, $7E013E ---- */

enum MapCopyParts {
    COPY_LAYER_1 = 0x01, COPY_LAYER_2 = 0x02, COPY_LAYER_3 = 0x04,  /* the low eight bits of its tiles' numbers */
    COPY_SHAPES = 0x08,                 /* the ground's shape, and the ninth bits of layers 1 and 2 */
    COPY_PROPERTIES = 0x10,             /* push, door, upper_in_front, square_closed */
    COPY_HEIGHTS = 0x20,                /* levels, lower_in_front, closed_to_objects */
    COPY_LAYER_1_SET = 0x40, COPY_LAYER_2_SET = 0x80    /* the ninth bit alone */
};
typedef struct MapCopy {
    u8 first_column, first_row, last_column, last_row;
    u8 to_column, to_row;
    u8 parts;                           /* COPY_ bits */
} MapCopy;
extern MapCopy map_copy;                /* the one a script has asked for with command $E5 */

/* ---- place_setup.c ---- */

void FieldFindRecord(void);             /* place_record, by game.arrival.place */
void FieldLoadPlace(void);
void FieldLoadTileGraphics(void);       /* the place's tiles of layers 1 and 2 into field_ground_tiles */
void FieldResetState(void);
Flow FieldShowPlace(void);              /* as it is entered: the picture is built and comes up while everybody moves */
Flow FieldShowAgain(void);              /* after a menu: while they stand still */
extern const PlaceRecord *place_record;  /* the present place's (data/field_places_tables.h) */

/* ---- tile_graphics_load.c ---- */

void MapLoadLayer3Tiles(void);          /* the place's, or layer_3_given_up */
void MapLoadOtherLayer3Tiles(void);     /* the credits' in their place */
void WindowLoadFrameTiles(void);        /* the design the player has chosen */
void WindowLoadPointerTiles(void);
void WindowClearLetters(void);          /* the letters' tiles, all four lines */
void FieldLoadSmallSprites(void);

/* ---- map_layers_load.c ---- */

void MapLayersLoad(void);               /* the place's layout: layers, ground, exits, and its settings */
void MapTreasuresPlane(void);           /* the chests, and those that are open drawn so */
bool MapChestTaken(u16 number);         /* of all the game's chests */
void MapTakeChest(u16 number);

/* ---- map_layer_setup.c ---- */

void MapClearLayerState(void);          /* before MapLayersLoad */
void MapSetSizes(void);
void MapPlacePicture(void);             /* the view with the leader in its middle, as far as the limits allow */
void MapRestartLayer(unsigned layer);   /* MapRestartLayer1 to 3: a layer that goes round begins at its corner again; the
                                           others stay where the view has them */

/* ---- map_tiles_draw.c ---- */

void MapDrawLayer(unsigned layer);      /* a layer's whole map, repeated to fill it */
void MapDrawTiles(unsigned layer, int column, int row, int columns, int rows);  /* some tiles of it that have changed */
void MapDrawAll(void);
void MapSetTile(unsigned layer, TileSpot tile, u16 number);     /* and draws it */
void MapClearLayerPicture(unsigned layer);      /* empty cells: MapClearLayerBuffer */
void MapDrawNumber(unsigned layer, unsigned column, unsigned row, u16 number);  /* any tile, at one place of the map */
void MapDrawOwn(unsigned layer, unsigned column, unsigned row);     /* the one that the layer has there */

/* ---- map_block_copy.c ---- */

void MapCopyBlock(const MapCopy *copy);         /* in the map's numbers alone; then MapDrawCopy where it is to be seen */
void MapDrawCopy(const MapCopy *copy, u8 layers);       /* the target of it, SHOW_1 to SHOW_3 */

/* ---- map_scroll_frame.c, map_scroll_pixels.c, map_scroll_limits.c ---- */

void MapWalkAndScroll(void);            /* a frame of the player's walking and the map's scrolling */
void MapAlignViewToTile(void);          /* while field_view_align is not 0: a dot nearer to a whole tile */
void MapLayerTravel(void);
void MapScrollLayers(int dots_x[FIELD_LAYERS], int dots_y[FIELD_LAYERS]);
void MapViewStepAtLimits(void);
extern u8 field_view_align;             /* $7E0138: 0, 1 is to begin, 2 goes on */

/* ---- walk_pad.c, walk_walls.c, walk_ground.c ---- */

void MapWalkByPad(void);                /* walk_step.pad_x and pad_y, the leader's facing, and x and y */
void MapStepAgainstWalls(void);         /* takes from walk_step.x and y what walls and people do not allow, and takes
                                           the step */
bool MapObjectBlocksStep(Place spot);   /* sets field_party.talk too */
bool MapChestOn(TileSpot tile);
SpotGround MapGroundAtSpot(TileSpot tile, Place spot);  /* the spot's low bytes count */
bool MapHeightCloses(GroundLevel level);
void MapStepTaken(Place leader);        /* exits, doors, height, push of where the leader comes to */

/* ---- map_tile_changes.c ---- */

void MapOpenDoor(TileSpot door);        /* the door on that tile drawn open, by its kind; it is remembered */
void MapOpenChest(TileSpot chest);

/* ---- map_sides.c, map_rooms.c, field_view.c: a wide picture ---- */

void FieldViewFit(void);                /* field_slide_x, field_slide_y and field_cut for the present view and window;
                                           called by the frame work and whenever the window has changed its shape */
bool MapHasSides(void);                 /* the place goes on past its edges with scenery of its own (map_sides.c) */
void MapSidesFit(void);                 /* in FieldViewFit: that scenery into the maps, for as long as there is room */
void MapSidesForget(unsigned layer);    /* the layer is drawn anew, or is empty: nothing stands beside it now */
bool MapSideCovers(unsigned layer, unsigned column, unsigned row);      /* it stands on that tile of the map */
void MapSidesOpen(int *left, int *right);       /* so many dots past the place's left and right edge can be seen */

const MapTile *MapSideLook(unsigned number);    /* one of its new tiles, which have numbers from SET_TILES on */

void MapRoomsFit(void);                 /* in FieldViewFit: of a map with many rooms, the others are dark */
void MapRoomsForget(unsigned layer);    /* the layer is drawn anew, with all that is there */
bool MapRoomCovers(unsigned layer, unsigned column, unsigned row);     /* the tile is dark for it */
bool MapRoomStands(void);               /* a room is shown by itself */
bool MapRoomHides(int x, int y);        /* what stands there on the screen is not in the room that is shown */

/* What may be seen of the place, in dots of layer 1. */
typedef struct ViewBounds { int left, right, top, bottom; } ViewBounds;     /* the last two of each pair are past it */
ViewBounds FieldViewBounds(void);

/* Whether a rectangle of the screen, given in its dots, is in the picture: for sprites and effects at its sides. */
bool FieldInPicture(int x, int y, int width, int height);
/* Whether a spot in that column of the screen is on the place itself, and not on the scenery beside it. */
bool FieldInPlace(int x);

#endif
