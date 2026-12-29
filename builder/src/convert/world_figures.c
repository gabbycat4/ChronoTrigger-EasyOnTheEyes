/* world_figures.c: the numbers of the world maps: sines, directions, chance, speeds, pictures by the way one looks. The
 * game goes by the US version's. */
#include "base.h"

enum { WAYS = 4 };

/* A table that goes over as the cartridge has it. */
static void as_it_is(const Rom *rom, Pack *pack, const char *name, u32 place, size_t bytes, size_t element)
{
    pack_raw(pack, name, rom_bytes(rom, place, bytes), bytes, element);
}

void build_world_figures(const Rom *rom, Pack *pack)
{
    share("world_quarter_directions");
    share("world_facing_of_angle");
    share("world_sines");
    share("world_fine_sines");
    share("world_chance_numbers");
    share("world_noise");
    as_it_is(rom, pack, "world_quarter_directions", 0xC0F300, 32 * 32, 1);
    as_it_is(rom, pack, "world_facing_of_angle", 0xC0F700, 256, 1);
    as_it_is(rom, pack, "world_sines", 0xC0F800, 256, 1);
    as_it_is(rom, pack, "world_fine_sines", 0xC0F900, 1024, 1);
    as_it_is(rom, pack, "world_chance_numbers", 0xC0FE00, 256, 1);
    as_it_is(rom, pack, "world_noise", 0xC00000, 224 * 2, 2);

    as_it_is(rom, pack, "world_way_to_look", 0xC22509, WAYS, 1);
    as_it_is(rom, pack, "world_walking_pictures", 0xC2397F, WAYS * 2, 2);
    as_it_is(rom, pack, "world_standing_pictures", 0xC239AA, WAYS, 1);
    as_it_is(rom, pack, "world_epoch_speeds", 0xC24899, WAYS * 4, 4);           /* pairs of 16-bit numbers */
    as_it_is(rom, pack, "world_epoch_pictures", 0xC248C5, 2 * WAYS, WAYS);
    as_it_is(rom, pack, "world_dactyl_speeds", 0xC25037, WAYS * 4, 4);
    as_it_is(rom, pack, "world_dactyl_pictures", 0xC25047, WAYS, 1);
    as_it_is(rom, pack, "world_dactyl_shadows", 0xC2508F, 2 * 4, 4);
    as_it_is(rom, pack, "world_wing_places", 0xC2543C, WAYS * 2 * 4, 4);
    as_it_is(rom, pack, "world_wing_pictures", 0xC2548C, 2 * WAYS, WAYS);

    as_it_is(rom, pack, "world_chance_speeds", 0xC6F640, 16 * 8, 8);            /* pairs of 32-bit ones */
    as_it_is(rom, pack, "world_ground_tilts", 0xC6EB23, 24, 1);
    as_it_is(rom, pack, "world_dot_patterns", VER(rom, 0xC27C28, 0xC27B7C), 4 * 8, 8);
}
