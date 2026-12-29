/* world_figures_tables.h: the numbers of the world maps. A way is 0 up, 1 down, 2 left, 3 right. */
#ifndef CT_WORLD_FIGURES_TABLES_H
#define CT_WORLD_FIGURES_TABLES_H

#include "data/data.h"

enum { WAYS = 4 };

typedef struct WorldPace { s16 x, y; } WorldPace;       /* dots, for each way */
typedef struct WorldShadow { s16 below; u16 picture; } WorldShadow;     /* how far below its Dactyl; picture script */
typedef struct WorldSpeed { s32 x, y; } WorldSpeed;     /* 16.16 dots a frame */

enum {
    DIRECTION_STEPS = 32, WORLD_NOISE_LINES = 224, CHANCE_SPEEDS = 16, GROUND_TILTS = 24, DOT_PATTERNS = 4
};

extern const u8 (*world_quarter_directions)[DIRECTION_STEPS];   /* by distance down and across, 32 steps to half the
                                           map: an angle from 0 to 0x40 */
extern const u8 *world_facing_of_angle;         /* 256: the way for an angle */
extern const s8 *world_sines;                   /* 256 steps to a turn, 127 at the highest */
extern const u8 *world_fine_sines;              /* 1024 steps to a turn, without the sign */
extern const u8 *world_chance_numbers;          /* 256 */
extern const s16 *world_noise;                  /* a scroll across for each line */

extern const u8 *world_way_to_look;             /* the way one looks when one comes back, by the way one went in */
extern const u8 (*world_walking_pictures)[2];   /* by way and foot; the seventh character's come 12 later */
extern const u8 *world_standing_pictures;       /* by way */

extern const WorldPace *world_epoch_speeds;     /* by way */
extern const u8 (*world_epoch_pictures)[WAYS];  /* without wings and with them */
extern const WorldPace *world_dactyl_speeds;    /* by way */
extern const u8 *world_dactyl_pictures;         /* by way */
extern const WorldShadow *world_dactyl_shadows; /* 2: on the ground, in the air */
extern const WorldPace (*world_wing_places)[2]; /* by way: where the other two Dactyls fly, from the leader's */
extern const u8 (*world_wing_pictures)[WAYS];   /* of each of the two */

extern const WorldSpeed *world_chance_speeds;
extern const u8 *world_ground_tilts;            /* how much further away each pair of lines is, for each tilt */
extern const u8 (*world_dot_patterns)[8];       /* ever thicker: 8 rows of 8 dots, a bit each */

#endif
