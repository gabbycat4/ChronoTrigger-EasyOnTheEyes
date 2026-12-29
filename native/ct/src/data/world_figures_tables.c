/* world_figures_tables.c: the numbers of the world maps, bound to their sections. */
#include "data/world_figures_tables.h"

const u8 (*world_quarter_directions)[DIRECTION_STEPS];
const u8 *world_facing_of_angle;
const s8 *world_sines;
const u8 *world_fine_sines;
const u8 *world_chance_numbers;
const s16 *world_noise;
const u8 *world_way_to_look;
const u8 (*world_walking_pictures)[2];
const u8 *world_standing_pictures;
const WorldPace *world_epoch_speeds;
const u8 (*world_epoch_pictures)[WAYS];
const WorldPace *world_dactyl_speeds;
const u8 *world_dactyl_pictures;
const WorldShadow *world_dactyl_shadows;
const WorldPace (*world_wing_places)[2];
const u8 (*world_wing_pictures)[WAYS];
const WorldSpeed *world_chance_speeds;
const u8 *world_ground_tilts;
const u8 (*world_dot_patterns)[8];

void data_bind_world_figures(void)
{
    world_quarter_directions = data_section("world_quarter_directions", 1, DIRECTION_STEPS * DIRECTION_STEPS, NULL);
    DATA_BIND(world_facing_of_angle, "world_facing_of_angle", 256);
    DATA_BIND(world_sines, "world_sines", 256);
    DATA_BIND(world_fine_sines, "world_fine_sines", 1024);
    DATA_BIND(world_chance_numbers, "world_chance_numbers", 256);
    DATA_BIND(world_noise, "world_noise", WORLD_NOISE_LINES);
    DATA_BIND(world_way_to_look, "world_way_to_look", WAYS);
    DATA_BIND(world_walking_pictures, "world_walking_pictures", WAYS);
    DATA_BIND(world_standing_pictures, "world_standing_pictures", WAYS);
    DATA_BIND(world_epoch_speeds, "world_epoch_speeds", WAYS);
    DATA_BIND(world_epoch_pictures, "world_epoch_pictures", 2);
    DATA_BIND(world_dactyl_speeds, "world_dactyl_speeds", WAYS);
    DATA_BIND(world_dactyl_pictures, "world_dactyl_pictures", WAYS);
    DATA_BIND(world_dactyl_shadows, "world_dactyl_shadows", 2);
    world_wing_places = data_section("world_wing_places", sizeof(WorldPace), WAYS * 2, NULL);
    DATA_BIND(world_wing_pictures, "world_wing_pictures", 2);
    DATA_BIND(world_chance_speeds, "world_chance_speeds", CHANCE_SPEEDS);
    DATA_BIND(world_ground_tilts, "world_ground_tilts", GROUND_TILTS);
    DATA_BIND(world_dot_patterns, "world_dot_patterns", DOT_PATTERNS);
}
