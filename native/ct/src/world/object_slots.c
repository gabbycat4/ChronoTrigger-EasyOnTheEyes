/* object_slots.c: the objects of the world maps: starting them, and a turn for each in every frame. */
#include <string.h>

#include "system/state.h"
#include "world/world_craft.h"
#include "world/world_effects.h"
#include "world/world_objects.h"
#include "world/world_people.h"
#include "world/world_scripts.h"

WorldObject world_objects[WORLD_OBJECTS];

static WorldObject nobody;              /* whom the main loop's objects take over from: all zeros */
static WorldObject spare;               /* never runs; for an object that finds no place */
WorldObject *world_running = &nobody;
STATE_LINK(world_running);

static WorldObjectRun *const runs[WORLD_OBJECT_KINDS] = {
    [OBJECT_SCRIPT] = WorldRunScript,
    [OBJECT_MUSIC] = WorldMusicRun,
    [OBJECT_TRAVEL] = WorldTravelRun,
    [OBJECT_PLACE_WATCH] = WorldPlaceWatchRun,
    [OBJECT_PLACE_NAME] = WorldPlaceNameRun,
    [OBJECT_LEADER] = WorldLeaderRun,
    [OBJECT_FOLLOWER] = WorldFollowerRun,
    [OBJECT_EPOCH] = WorldEpochRun,
    [OBJECT_EPOCH_SHADOW] = WorldEpochShadowRun,
    [OBJECT_AIR_PLACE_WATCH] = WorldEpochPlaceWatch,
    [OBJECT_DACTYL] = WorldDactylRun,
    [OBJECT_DACTYL_SHADOW] = WorldDactylShadowRun,
    [OBJECT_WING_DACTYL] = WorldWingDactylRun,
    [OBJECT_WING_SHADOW] = WorldWingShadowRun,
    [OBJECT_LAYER_3_DRIFT] = WorldLayer3Drift,
    [OBJECT_LAYER_3_WAVE_DRIFT] = WorldLayer3WaveDrift,
    [OBJECT_LAYER_3_WAVE] = WorldLayer3Wave,
    [OBJECT_LAYER_3_SLIDE] = WorldLayer3Slide,
    [OBJECT_LAYER_3_INTERLACE] = WorldLayer3Interlace,
    [OBJECT_LAYER_3_SLIDE_FAST] = WorldLayer3SlideFast,
    [OBJECT_LAYER_1_CREEP] = WorldLayer1Creep,
    [OBJECT_FADE_OUT] = WorldFadeOutRun,
    [OBJECT_FADE_IN] = WorldFadeInRun,
    [OBJECT_INTO_BLOCKS] = WorldIntoBlocksRun,
    [OBJECT_FROM_BLOCKS] = WorldFromBlocksRun,
    [OBJECT_ERA_TURN] = WorldEraTurnObject,
    [OBJECT_ERA_PARTY] = WorldEraPartyMark,
    [OBJECT_ERA_CRAFT] = WorldEraCraftMark,
    [OBJECT_ERA_NAME] = WorldEraNameMark,
    [OBJECT_NEEDLE] = WorldEpochNeedle,
    [OBJECT_RIPPLE] = WorldEpochRipple,
    [OBJECT_SIGN] = WorldEpochSign
};

/*
 * @routine C2:0471 WorldClearObjects
 *
 * WHAT IT DOES: Ends all objects.
 */
void WorldClearObjects(void)
{
    memset(world_objects, 0, sizeof world_objects);
    world_running = &nobody;
}

/*
 * @routine C2:0494 WorldFillFreeSlot
 *
 * WHAT IT DOES: Finds a free place and puts an object into it.
 *
 * HOW: The object begins in state 0 and takes all else over from the one that is running.
 */
static WorldObject *fill_place(unsigned from, WorldObjectKind kind)
{
    static u16 started;
    WorldObject *object = &spare;

    for (unsigned n = from; n < WORLD_OBJECTS; n++) {
        if (world_objects[n].kind == OBJECT_NONE) {
            object = &world_objects[n];
            break;
        }
    }
    *object = *world_running;
    object->kind = (u8)kind;
    object->state = 0;
    object->frames = 0;
    object->since = ++started;
    return object;
}

/*
 * @routine C2:048A WorldStartObject
 *
 * WHAT IT DOES: Starts an object in the first free place behind the kept ones.
 */
WorldObject *WorldStartObject(WorldObjectKind kind)
{
    return fill_place(WORLD_KEPT_OBJECTS, kind);
}

/*
 * @routine C2:04CD WorldStartObjectInKeptSlot
 *
 * WHAT IT DOES: Starts an object in one of the first places, which are kept for the objects that have to run before the
 * others; when all of those are taken, in any.
 */
WorldObject *WorldStartInKeptPlace(WorldObjectKind kind)
{
    return fill_place(0, kind);
}

static WorldObject *give_script(WorldObject *object, u16 first_step)
{
    object->step = first_step;
    object->wait = 0;
    object->command_state = 0;
    return object;
}

/*
 * @routine C2:04D9 WorldStartScript
 *
 * WHAT IT DOES: Starts an object that runs a script.
 */
WorldObject *WorldStartScript(u16 first_step)
{
    return give_script(WorldStartObject(OBJECT_SCRIPT), first_step);
}

/*
 * @routine C2:04FB WorldStartScriptInKeptSlot
 *
 * WHAT IT DOES: The same in one of the kept places.
 */
WorldObject *WorldStartScriptInKeptPlace(u16 first_step)
{
    return give_script(WorldStartInKeptPlace(OBJECT_SCRIPT), first_step);
}

/* One of the program's own scripts. */
WorldObject *WorldStartEngineScript(WorldEngineScript script)
{
    return WorldStartScript(world_engine_scripts[script]);
}

/*
 * @routine C2:051D WorldRunObjects
 * @routine C2:0553 WorldCallObject
 *
 * WHAT IT DOES: Gives every object its turn: the leader, the followers, the Epoch, the scripts, the fades.
 *
 * HOW: One that starts in a place behind the running one's has its first turn in the same frame. The turn says whether
 * the object is over; if not it is a frame older.
 */
void WorldRunObjects(void)
{
    for (WorldObject *object = world_objects; object < world_objects + WORLD_OBJECTS; object++) {
        if (object->kind == OBJECT_NONE) {
            continue;
        }
        world_running = object;
        if (runs[object->kind](object)) {
            object->kind = OBJECT_NONE;
        } else {
            object->frames++;
        }
    }
    world_running = &nobody;
}
