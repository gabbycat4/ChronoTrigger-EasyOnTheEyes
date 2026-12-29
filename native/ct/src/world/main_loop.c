/* main_loop.c: a world map from the party's arrival until it leaves. */
#include "data/world_figures_tables.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "system/quick_save.h"
#include "system/system.h"
#include "world/world.h"
#include "world/world_craft.h"
#include "world/world_effects.h"
#include "world/world_map.h"
#include "world/world_objects.h"
#include "world/world_people.h"
#include "world/world_scripts.h"

static const FrameWork world_frame_work = { .run = WorldFrameWork, .frames_late = 0 };

/*
 * @routine C2:000F WorldStart
 * @routine C2:23A8 WorldOpenMap
 *
 * WHAT IT DOES: Opens the world that game.arrival names.
 */
static void open_world(void)
{
    WorldSetScreen();
    WorldClearObjects();
    WorldClearSprites();
    WorldLinesOff();
    WorldClearColours();
    world_tilted_ground.on = false;
    WorldSeedChance();
    WorldLoad();
    system_frame_work(&world_frame_work);
}

/* The party's place by the picture, in small tiles, `rows` below its upper edge; the leader is always in its middle. */
enum { ROWS_TO_LEADER = 14, ROWS_BELOW_DOOR = ROWS_TO_LEADER + 2 };
static Arrival place_in_middle(unsigned rows)
{
    enum { MIDDLE = 16 };

    return (Arrival){
        .place = (u16)(FIRST_WORLD + world_map.number),
        .x = (u8)((world_map.layers[1].x / 8 + MIDDLE) % WORLD_COLUMNS),
        .y = (u8)((world_map.layers[1].y / 8 + rows) % WORLD_ROWS),
        .facing = game.arrival.facing
    };
}

/*
 * WHAT IT DOES: Notes where the party goes, and where it comes from: there it comes back to, two tiles below the door,
 * looking the other way.
 */
void WorldGoTo(Arrival to)
{
    enum { WAY = 3 };
    Arrival here = place_in_middle(ROWS_BELOW_DOOR);

    game.entered.place = here.place;
    game.entered.x = here.x;
    game.entered.y = here.y;
    game.left.place = here.place;
    game.left.x = here.x;
    game.left.y = here.y;
    game.left.facing = world_way_to_look[to.facing & WAY];
    game.arrival = to;
    world_map.main_state = WORLD_LEAVES;
}

/* The name of a place that was shown is shown again. */
static void name_again(void)
{
    world_map.place_name_again = world_map.place_name != 0;
}

/* An exit that leads to no place: its script leads the party. */
static void start_event(u8 number)
{
    for (unsigned member = 0; member < PARTY; member++) {
        world_map.walker_scripts[member] = NO_WORLD_STEP;
    }
    world_map.event_over = false;
    game.travel.guidance = LED_BY_SCRIPT;
    world_map.main_state = WORLD_WALKS;
    WorldStartScript(world_event_scripts[world_map.number][number]);
}

/*
 * @routine C2:2402 WorldMainEnterPlace
 *
 * WHAT IT DOES: Enters the place that the leader stands on.
 */
static Flow enter_place(void)
{
    enum { BEGIN, GETS_DARK };
    enum { FRAMES = 18 };
    struct { u16 left; } *k;
    FlowStep *step = FLOW_ENTER(k);
    const WorldExit *way_out = &world_map.exits[world_map.exit_found];

    switch (step->at) {
    case BEGIN:
        if (way_out->place == EXIT_STARTS_SCRIPT) {
            start_event(way_out->to_x);
            return flow_done();
        }
        WorldStartEngineScript(SCRIPT_FADE_OUT);
        k->left = FRAMES;
        step->at = GETS_DARK;
        /* fall through */
    case GETS_DARK:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        WorldGoTo((Arrival){ way_out->place, way_out->to_x, way_out->to_y, way_out->facing });
    }
    return flow_done();
}

/*
 * @routine C2:251E WorldMainMenu
 *
 * WHAT IT DOES: Opens the menu, or the screen where members are exchanged, and brings the world back when it is closed.
 * When a game was loaded there, game.arrival is where that goes on, and the world is left.
 */
static Flow open_menu(MenuCode menu, bool *leaves)
{
    enum { BEGIN, GETS_DARK, IN_MENU, GETS_LIGHT };
    enum { FRAMES = 17 };
    struct { u16 left; MenuAnswer answer; } *k;
    FlowStep *step = FLOW_ENTER(k);

    *leaves = false;
    switch (step->at) {
    case BEGIN:
        WorldStartEngineScript(SCRIPT_FADE_OUT);
        k->left = FRAMES;
        step->at = GETS_DARK;
        /* fall through */
    case GETS_DARK:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        WorldKeep();
        step->at = IN_MENU;
        /* fall through */
    case IN_MENU:
        if (MenuOpen(menu, 0, &k->answer) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        if (k->answer == MENU_GAME_BEGINS) {
            *leaves = true;
            return flow_done();
        }
        WorldBringBack();
        system_frame_work(&world_frame_work);
        WorldStartEngineScript(SCRIPT_FADE_IN);
        name_again();
        k->left = FRAMES;
        step->at = GETS_LIGHT;
        /* fall through */
    case GETS_LIGHT:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        world_map.main_state = WORLD_WALKS;
    }
    return flow_done();
}

/*
 * @routine C2:258D WorldMainEraMap
 *
 * WHAT IT DOES: Shows the map of the whole era, and brings the world back.
 */
static Flow open_era_map(void)
{
    enum { BEGIN, GETS_DARK, SHOWN, GETS_LIGHT };
    enum { FRAMES_OUT = 34, FRAMES_IN = 41 };
    struct { u16 left; } *k;
    FlowStep *step = FLOW_ENTER(k);

    switch (step->at) {
    case BEGIN:
        WorldStartEngineScript(SCRIPT_BLOCKS_OUT);
        k->left = FRAMES_OUT;
        step->at = GETS_DARK;
        /* fall through */
    case GETS_DARK:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        WorldKeep();
        step->at = SHOWN;
        /* fall through */
    case SHOWN:
        if (WorldShowEraMap() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        WorldBringBack();
        WorldStartEngineScript(SCRIPT_BLOCKS_IN);
        name_again();
        k->left = FRAMES_IN;
        step->at = GETS_LIGHT;
        /* fall through */
    case GETS_LIGHT:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        world_map.main_state = WORLD_WALKS;
    }
    return flow_done();
}

/* The story has places in time where the world is not seen again: a scene goes on in the dark. */
static bool world_stays_dark(void)
{
    enum { CLOSED = 0x0A, ANOTHER_SONG = 0x02 };

    return (game.story[STORY_WORLD_CLOSED] & CLOSED) != 0 || (game.story[STORY_WORLD_SONG] & ANOTHER_SONG) != 0;
}

/*
 * @routine C2:261D WorldMainTimeTravel
 *
 * WHAT IT DOES: Shows the Epoch's dial of time, and brings the world back. What was chosen there the Epoch does.
 */
static Flow open_dial(void)
{
    enum { BEGIN, GETS_DARK, SHOWN, GETS_LIGHT };
    enum { FRAMES_OUT = 18, FRAMES_IN = 17 };
    struct { u16 left; } *k;
    FlowStep *step = FLOW_ENTER(k);

    switch (step->at) {
    case BEGIN:
        WorldStartEngineScript(SCRIPT_FADE_OUT);
        k->left = FRAMES_OUT;
        step->at = GETS_DARK;
        /* fall through */
    case GETS_DARK:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        SoundRequest(SOUND_EFFECT_VOLUME, 0, SOUND_FULL, 0);
        WorldKeep();
        step->at = SHOWN;
        /* fall through */
    case SHOWN:
        if (WorldShowEpochDial() == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        WorldBringBack();
        if (world_stays_dark()) {
            return flow_done();
        }
        WorldStartEngineScript(SCRIPT_FADE_IN);
        name_again();
        k->left = FRAMES_IN;
        step->at = GETS_LIGHT;
        /* fall through */
    case GETS_LIGHT:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        world_map.main_state = WORLD_WALKS;
    }
    return flow_done();
}

/* What the main loop does in the present state. `leaves`: a game was loaded, and this world is gone. */
static Flow do_state(WorldMainState state, bool *leaves)
{
    *leaves = false;
    switch (state) {
    case WORLD_ENTERS:
        return enter_place();
    case WORLD_OPENS_MENU:
        return open_menu(MENU_MAIN, leaves);
    case WORLD_OPENS_EXCHANGE:
        return open_menu(MENU_EXCHANGE, leaves);
    case WORLD_OPENS_ERA_MAP:
        return open_era_map();
    case WORLD_OPENS_DIAL:
        return open_dial();
    default:
        return FLOW_DONE;               /* the party walks, or a script leads: the frame work does it all */
    }
}

/*
 * @routine C2:23CF WorldMainLoop
 * @routine C2:24D5 WorldMainLeave
 *
 * WHAT IT DOES: A world map: opens it and waits for what the objects ask for, a place to enter, a menu, the era's map,
 * the dial, until the party leaves.
 */
Flow WorldRun(void)
{
    enum { OPENS, GOES_ROUND, DOES };
    struct { u8 state; } *k;
    FlowStep *step = FLOW_ENTER(k);
    bool leaves;

    switch (step->at) {
    case OPENS:
        open_world();
        step->at = GOES_ROUND;
        return flow_wait();
    case GOES_ROUND:
        if (world_map.main_state == WORLD_LEAVES) {
            SoundRequest(SOUND_EFFECT_VOLUME, 0, SOUND_FULL, 0);
            SoundRequest(SOUND_EFFECT_LOWER_VOLUME, 0, SOUND_FULL, 0);
            WorldLinesOff();
            system_frame_work(NULL);
            return flow_done();
        }
        k->state = world_map.main_state;
        step->at = DOES;
        /* fall through */
    case DOES:
        if (do_state((WorldMainState)k->state, &leaves) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        if (leaves) {
            return flow_done();
        }
        step->at = GOES_ROUND;
    }
    return flow_wait();
}

/* ---- the quick save (system/quick_save.h), and the language ---- */

/* Whether the party stands free: the world can be opened again with it there. */
bool WorldMayQuickSave(void)
{
    u8 by = game.travel.by;

    return world_shown == SHOWS_WORLD && world_map.main_state == WORLD_WALKS && game.travel.guidance == LED_BY_PAD
        && (by == BY_FOOT || by == BY_EPOCH || by == BY_DACTYLS);
}

/* On a craft it is the craft that is there, on a whole tile again. */
void WorldQuickNote(Game *of)
{
    Spot here;

    of->arrival = place_in_middle(ROWS_TO_LEADER);
    here = (Spot){ (u16)(of->arrival.x * 8), (u16)(of->arrival.y * 8) };
    if (of->travel.by == BY_EPOCH) {
        of->travel.epoch = here;
    } else if (of->travel.by == BY_DACTYLS) {
        of->travel.dactyl = here;
    }
}

void WorldLanguageChanged(void)
{
    if (world_shown != SHOWS_WORLD) {
        WorldScreenLanguageChanged();
    }
    WorldLoadYearSign();
    name_again();
}
