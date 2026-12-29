/*
 * world_objects.h: the objects of the world maps: whatever goes about or does something frame by frame. The leader, the
 * followers, the Epoch, birds and smoke of the scripts, but also the music, a fade, the place's name, the needle of the
 * dial.
 *
 * The frame work runs them all once a frame, in the order of their places, and what each does it does at once: to
 * `picture`, the layers, the maps, `game.travel`. An object that is to be seen shows its picture in each frame that it
 * runs.
 */
#ifndef CT_WORLD_OBJECTS_H
#define CT_WORLD_OBJECTS_H

#include "data/world_script_tables.h"
#include "system/game.h"

enum { WORLD_WIDTH = 0x600, WORLD_HEIGHT = 0x400 };     /* dots; the map goes round at its edges */

/* ---- places and angles (geometry.c) ---- */

/* 16.16 */
#define WORLD_DOT 0x10000
static inline int world_whole(s32 value) { return value >> 16; }

/* The short way from one place to another round the world: less than half of it, back is negative. */
static inline int world_way_across(int from, int to)
{
    return (((to - from) % WORLD_WIDTH + WORLD_WIDTH + WORLD_WIDTH / 2) % WORLD_WIDTH) - WORLD_WIDTH / 2;
}
static inline int world_way_down(int from, int to)
{
    return ((to - from + WORLD_HEIGHT / 2) & (WORLD_HEIGHT - 1)) - WORLD_HEIGHT / 2;
}
static inline int world_wrap_x(int x) { return (x % WORLD_WIDTH + WORLD_WIDTH) % WORLD_WIDTH; }
static inline int world_wrap_y(int y) { return y & (WORLD_HEIGHT - 1); }

enum { FINE_TURN = 1024 };
s16 WorldSineFine(int angle);           /* FINE_TURN steps to a turn, any angle: -255 to 255 */
s16 WorldCosineFine(int angle);
s16 WorldSine(u8 angle);                /* 256 steps to a turn: -128 to 128 */
s16 WorldCosine(u8 angle);
/* From one place to another the short way round, 256 steps to a turn; for world_facing_of_angle, too. */
u8 WorldDirectionBetween(Spot from, Spot to);

/* How far something reaches from its place. */
typedef struct WorldBox { u16 left, right, up, down; } WorldBox;
bool WorldThingsTouch(Spot first, const WorldBox *first_box, Spot second, const WorldBox *second_box);

void WorldSeedChance(void);             /* as a world opens: from then on the numbers are the same each time */
u8 WorldChanceNumber(void);

/* ---- an object ---- */

typedef enum WorldWay { WAY_UP, WAY_DOWN, WAY_LEFT, WAY_RIGHT } WorldWay;

/* The four small tiles round a place: bits, as world_ground_kinds has them. Marked: an exit, or something that starts.
   */
enum { GROUND_NO_WALKING = 3, GROUND_MARKED = 4, GROUND_NO_LANDING = 7 };
typedef struct WorldGround { u8 above_left, above_right, left, right; } WorldGround;

/* Of whoever walks, flies or is steered. Which of the followers one is, or which one's Dactyl, is in numbers[2]:
   1 or 2. */
typedef struct WorldWalk {
    u8 way, old_way;                    /* +40, +39: WorldWay */
    bool moves;                         /* +40 bit 7: under way, with the picture for it */
    bool across_first;                  /* +41: a follower's way: which of its two legs comes first */
    u8 legs;                            /* +41: how many of them are left */
    s16 target_x, target_y;             /* +42, +44 */
} WorldWalk;

typedef struct WorldObject {
    u8 kind;                            /* WorldObjectKind; OBJECT_NONE: a free place */
    u8 state;                           /* 0 in its first frame */
    u16 since;                          /* another number for each that has had the place */
    u16 frames;                         /* since it began, or since `frames` was set back */

    /* the script (script_run.c) */
    u16 step, back;                     /* in world_steps: the present one; where to go on after a call */
    u8 wait;                            /* frames left of a command that waits; 0: it has not begun */
    u8 command_state;                   /* of the present command, 0 at its first run */
    s16 goal;                           /* where a STEP_GO_ goes to */
    u8 numbers[WORLD_NUMBERS];          /* the script's own, and for some routines what they work on */

    /* the picture (object_pictures.c) */
    u16 picture_step;                   /* in world_picture_steps */
    u8 picture_left;                    /* frames left; 0: the step has not begun */
    bool stopped;                       /* the picture stays as it is */
    bool on_map;                        /* its place is one on the map, else one on the screen */
    bool in_front, unsorted;            /* before all others; behind all others. Else who is further down is in front */
    bool large;                         /* its sprites are 32 dots, not 16 */
    u8 palette, depth;                  /* 0 to 7; 0 to 3 */
    u16 tile;                           /* added to its pictures' */

    s32 x, y, x_speed, y_speed;         /* 16.16 dots, and a frame */
    WorldWalk walk;
} WorldObject;

/* There are places for far more than the scripts ever start. The first four run before all others, and are only for
   WorldStartInKeptPlace. */
enum { WORLD_OBJECTS = 1024, WORLD_KEPT_OBJECTS = 4 };
extern WorldObject world_objects[WORLD_OBJECTS];
extern WorldObject *world_running;      /* the one whose turn it is; between frames one that is nobody */

/* What an object of a kind does in a frame. True: it is over. */
typedef bool WorldObjectRun(WorldObject *object);

/* ---- starting and running (object_slots.c) ---- */

/* A new object. All but its kind, state and frames it takes over from the one that is running: place, speed, picture,
   look and the numbers. It runs in this very frame when its place comes after the running one's. */
WorldObject *WorldStartObject(WorldObjectKind kind);
WorldObject *WorldStartInKeptPlace(WorldObjectKind kind);
WorldObject *WorldStartScript(u16 first_step);
WorldObject *WorldStartScriptInKeptPlace(u16 first_step);
WorldObject *WorldStartEngineScript(WorldEngineScript script);
void WorldClearObjects(void);
void WorldRunObjects(void);

/* ---- moving and pictures (object_pictures.c, script_motion.c) ---- */

void WorldMoveObject(WorldObject *object);      /* by its speed, for a frame */
void WorldWrapPlace(WorldObject *object);       /* past an edge of the map it comes in at the other */
void WorldTurnSpeedAcross(WorldObject *object);
void WorldTurnSpeedDown(WorldObject *object);
static inline void world_put_object(WorldObject *object, int x, int y)
{
    object->x = x * WORLD_DOT;
    object->y = y * WORLD_DOT;
}
static inline Spot world_spot_of(const WorldObject *object)
{
    return (Spot){ (u16)world_whole(object->x), (u16)world_whole(object->y) };
}

void WorldSetPicture(WorldObject *object, u8 picture);  /* a picture script from its start: below PICTURE_SCRIPTS */
void WorldPictureScript(WorldObject *object);           /* a frame of it, which shows its picture */

/* ---- sprites (sprites.c) ---- */

void WorldClearSprites(void);           /* at the start of a frame */
/* The first `parts` parts of a picture at the object's place, in its look; WorldShowPicture: all of them. */
void WorldShowPicture(const WorldObject *object, u16 picture);
void WorldShowPictureParts(const WorldObject *object, u16 picture, unsigned parts);
void WorldLayOutSprites(void);          /* the frame's pictures, sorted, all of them, into the picture */

#endif
