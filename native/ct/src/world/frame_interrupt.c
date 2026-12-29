/* frame_interrupt.c: a frame of the world maps. */
#include "input/pads.h"
#include "menu/menu.h"
#include "system/game.h"
#include "world/world.h"
#include "world/world_craft.h"
#include "world/world_effects.h"
#include "world/world_map.h"
#include "world/world_objects.h"

/*
 * @routine C2:015E WorldVerticalBlank
 *
 * WHAT IT DOES: The whole work of a frame: the buttons, every object's turn, and the picture that comes of it. The
 * world, the dial and the era's map all live in here; the main loop only waits for what they ask of it.
 */
void WorldFrameWork(void)
{
    MenuReadPad();
    play_time_goes_on();
    WorldClearSprites();
    WorldRunObjects();
    WorldRunFades();
    WorldShowLines();
    if (world_shown == SHOWS_WORLD) {
        WorldShowLayers();
    }
    WorldLayOutSprites();
    picture.glides = world_shown == SHOWS_WORLD && !world_tilted_ground.on ? GLIDES_WORLD : GLIDES_NOT;
}
