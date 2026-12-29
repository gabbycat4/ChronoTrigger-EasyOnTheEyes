/*
 * world_craft.h: the Epoch, the dial on which its time is chosen, the map of the era, the tilted ground, and the names
 * of places.
 *
 * Whatever is turned, tilted or scaled here is given in float and drawn at the window's own resolution: grounds with
 * picture_ground, for every line that is seen, figures with picture_figure, the needle with picture_window_edges.
 */
#ifndef CT_WORLD_CRAFT_H
#define CT_WORLD_CRAFT_H

#include "data/world_dial_tables.h"
#include "data/world_map_tables.h"
#include "system/flow.h"
#include "video/picture.h"
#include "world/text.h"
#include "world/world_objects.h"

/* ---- the Epoch (epoch_flight.c, epoch_travel.c, epoch_shadow.c) ---- */

/* game.travel.epoch_status; the lowest two bits: how many are aboard */
enum {
    EPOCH_VISIT_ASKED = 0x04, EPOCH_PLACE_BELOW = 0x08, EPOCH_IN_TIME = 0x10, EPOCH_CAN_FLY = 0x20,
    EPOCH_UNDER_WAY = 0x40, EPOCH_THERE = 0x80
};
/* game.travel.chosen_time */
enum { NO_TIME_CHOSEN = 0, STAY_IN_THIS_TIME = 0xFFFF };

/* What it is doing: the object's state. */
typedef enum EpochState {
    EPOCH_BEGINS, EPOCH_STANDS, EPOCH_TAKES_OFF, EPOCH_HOVERS, EPOCH_FLIES, EPOCH_LANDS,
    EPOCH_GOES_IN_TIME, EPOCH_COMES, EPOCH_WAITS_EXIT
} EpochState;
enum { PICTURE_EPOCH_ON_GROUND_PLAIN = 0x2D };

/* A look on the map or on the screen, with palette 0 and the pictures' own tiles, as all in here have it. */
static inline void world_craft_look(WorldObject *object, bool on_map, u8 depth)
{
    object->on_map = on_map;
    object->depth = depth;
    object->palette = 0;
    object->tile = 0;
    object->in_front = false;
    object->unsorted = false;
    object->large = false;
    object->stopped = false;
}

WorldObjectRun WorldEpochRun, WorldEpochShadowRun, WorldEpochPlaceWatch;
extern const WorldBox world_craft_box;          /* how far the Epoch, the Dactyls and the place in the air reach */
extern Spot world_epoch_part;                   /* 65536ths of a dot more than game.travel.epoch, for its shadow */
void WorldEpochNotePlace(const WorldObject *epoch);     /* into those two */
void WorldEpochStill(WorldObject *epoch);
bool WorldEpochIsHere(Spot place, const WorldBox *box);         /* where something else wants to come down */
bool WorldDactylsAreHere(Spot place, const WorldBox *box);
void WorldEpochShowPicture(WorldObject *epoch);                 /* for the way it looks */
void WorldEpochMusic(void);
bool WorldEpochFollowScript(WorldObject *epoch);
bool WorldEpochLeaveInTime(WorldObject *epoch);
bool WorldEpochWaitExit(WorldObject *epoch);
bool WorldEpochMayNotLand(Spot place);                          /* some coasts, by the world (native_places.c) */
bool WorldEpochCanLand(void);                                   /* that and all else, for the touch controls too */
bool WorldDactylsCanLand(void);

/* ---- the dial (epoch_dial.c, epoch_dial_graphics.c, epoch_needle.c, epoch_ripple.c, epoch_signs.c) ---- */

/* When this or the era's map begins the screen is dark and the world is kept (WorldKeep): it sets up the whole picture,
   the objects and the colours for itself, and leaves the screen dark. */
Flow WorldShowEpochDial(void);                  /* leaves game.travel.chosen_time */

typedef struct WorldDial {
    u8 era;                                     /* $1BB7: that the needle rests on, for the signs */
    u8 goes_to;                                 /* the era it turns to, or rests on */
    s16 angle, goal;                            /* of the needle, and of that era; FINE_TURN steps */
    s8 speed;                                   /* steps a frame */
    u8 touched;                                 /* the last touch_choice().number that was seen */
} WorldDial;
extern WorldDial world_dial;
extern TileSet world_dial_sprite_tiles, world_dial_ground_tiles;
extern TileMap world_dial_ground_map;           /* 32 by 32: a pattern, which GROUND_REPEATS carries over the picture */

WorldObjectRun WorldEpochNeedle, WorldEpochRipple;
WorldObjectRun WorldEpochSign;                  /* numbers[0] says of which era */
void WorldEpochLoadDial(void);
void WorldEpochLoadDialSprites(void);           /* the signs have writing in them */
void WorldDrawNeedle(s16 angle);                /* the triangle of dial_needle, as window 0 */
enum { DIAL_MIDDLE_X = 0x84, DIAL_MIDDLE_Y = 0x70 };
u16 WorldEpochEraPlace(u8 era);
u8 WorldEpochFindEra(void);                     /* the one the party is in */

/* ---- the era's map (era_map.c, era_map_objects.c) ---- */

Flow WorldShowEraMap(void);
extern TileSet world_era_sprite_tiles;
WorldObjectRun WorldEraTurnObject, WorldEraPartyMark, WorldEraCraftMark, WorldEraNameMark;
/* The backdrop: a blue that grows brighter down the screen. It is the sea of the era's map, and the tilted ground's
   sky. */
void WorldShowEraBackdrop(void);

void WorldDrawEraName(void);

/* ---- the tilted ground (tilted_ground.c): the first world from the air, in one scene ---- */

/* Distances and places are the original's, in dots of its small picture of the world (WorldDrawPlane): in float, since
   scripts move them by fractions a frame, and every line of the picture is worked out for itself. */
typedef struct WorldTiltedGround {
    bool on;                                    /* the plane is picture_ground's, GROUND_ENDS */
    s16 angle;                                  /* FINE_TURN steps to a turn */
    s16 size;
    u8 tilt;                                    /* in world_ground_tilts */
    float near, far;                            /* what divides the size at the screen's middle, across and down */
    float x, y;                                 /* the place of the plane that it turns about */
    float ahead_x, ahead_y;                     /* and how far that lies from the middle of the screen */
} WorldTiltedGround;
extern WorldTiltedGround world_tilted_ground;

/* ---- the name of a place (place_name_banner.c) ---- */

WorldObjectRun WorldPlaceNameRun;               /* shows world_map.place_name */
void WorldPlaceNameClear(void);
extern TextWriter world_name_writer;            /* of the place's name, and of the era's */

#endif
