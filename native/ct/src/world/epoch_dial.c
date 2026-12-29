/* epoch_dial.c: the dial on which the Epoch's time is chosen, and the needle that goes by the buttons or by a touch. */
#include "input/pads.h"
#include "input/touch.h"
#include "sound/sound.h"
#include "world/world_craft.h"
#include "world/world_map.h"

WorldDial world_dial;

enum { NEEDLE_SPEED = 4 };
typedef enum NeedleState { NEEDLE_BEGINS, NEEDLE_RESTS, NEEDLE_TURNS } NeedleState;

/*
 * @routine C2:6A34 WorldShowEpochDial
 *
 * WHAT IT DOES: Shows the dial until a time is chosen, or none.
 */
Flow WorldShowEpochDial(void)
{
    enum { BEGIN, COMES, IS_THERE, GOES };
    enum { FRAMES = 18, MODE = 3, SMALL = 8, LARGE = 16, LIGHT = 15 };
    struct { u16 left; } *k;
    FlowStep *step = FLOW_ENTER(k);

    switch (step->at) {
    case BEGIN:
        picture_reset();
        picture.off = false;
        picture.brightness = 0;
        picture.wide = true;
        picture.tall = true;
        picture.mode = MODE;
        picture.sprite_tiles = &world_dial_sprite_tiles;
        picture.sprite_small = SMALL;
        picture.sprite_large = LARGE;
        picture.main = SHOW_1 | SHOW_SPRITES;
        picture.window_use[LAYER_BACKDROP] = NSHVC_WIN1;
        picture.math_off = REGION_OUTSIDE;
        picture.math_layers = SHOW_1 | SHOW_2 | SHOW_3 | SHOW_SPRITES;
        picture.fixed_colour = LIGHT | LIGHT << 5 | LIGHT << 10;
        world_shown = SHOWS_DIAL;
        WorldEpochLoadDial();
        k->left = FRAMES;
        step->at = COMES;
        /* fall through */
    case COMES:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        step->at = IS_THERE;
        /* fall through */
    case IS_THERE:
        if (world_map.main_state == WORLD_OPENS_DIAL) {
            return flow_wait();
        }
        WorldStartEngineScript(SCRIPT_DIAL_LEAVE);
        k->left = FRAMES;
        step->at = GOES;
        /* fall through */
    case GOES:
        if (flow_wait_frames(&k->left) == FLOW_WAITS) {
            return FLOW_WAITS;
        }
        picture_window_edges_off(0);
        picture_ground_off();
    }
    return flow_done();
}

/* ---- the eras ---- */

/*
 * @routine C2:745A WorldEpochEraPlace
 *
 * WHAT IT DOES: The place an era of the dial leads to. Late in the story one of them leads elsewhere.
 */
u16 WorldEpochEraPlace(u8 era)
{
    enum { STORY_LATE = 0xCC };

    return dial_places[game.story[STORY_PROGRESS] >= STORY_LATE][era];
}

/*
 * @routine C2:747A WorldEpochFindEra
 *
 * WHAT IT DOES: Which era of the dial the party is in; the last one when it is in none.
 */
u8 WorldEpochFindEra(void)
{
    u8 era = 0;

    while (era < ERAS - 1 && !world_is(WorldEpochEraPlace(era))) {
        era++;
    }
    return era;
}

/* The Epoch does not leave for where it is. */
static bool is_here(u8 era)
{
    return world_is(WorldEpochEraPlace(era));
}

/* ---- the needle ---- */

/* The needle is to turn to an era, one way or the other. */
static void turn_to(unsigned era, bool forth)
{
    world_dial.goes_to = (u8)era;
    world_dial.goal = dial_angles[era];
    world_dial.speed = forth ? NEEDLE_SPEED : -NEEDLE_SPEED;
}

/*
 * @routine C2:6C14 WorldEpochNeedleTurn
 *
 * WHAT IT DOES: A frame of turning. The needle passes over the era the party is in, and at the end of the dial it comes
 * back from there.
 */
static void turn(WorldObject *needle)
{
    bool forth = world_dial.speed > 0;
    u8 era = world_dial.goes_to;

    if (world_dial.angle != world_dial.goal) {
        world_dial.angle += world_dial.speed;
        return;
    }
    if (!is_here(era)) {
        world_dial.era = era;
        needle->state = NEEDLE_RESTS;
        return;
    }
    if (era == (forth ? ERAS - 1 : 0)) {
        forth = !forth;
    }
    turn_to(forth ? era + 1u : era - 1u, forth);
}

/* Which way the buttons turn the needle: 1, -1 or 0. Of two that are held the first here counts. */
static int turn_of_buttons(void)
{
    static const struct { Buttons button; s8 way; } turns[] = {
        { BUTTON_R, -1 }, { BUTTON_L, 1 }, { BUTTON_RIGHT, -1 }, { BUTTON_LEFT, 1 }, { BUTTON_UP, -1 },
        { BUTTON_DOWN, 1 }
    };

    for (unsigned n = 0; n < COUNT(turns); n++) {
        if ((buttons.held & turns[n].button) != 0) {
            return turns[n].way;
        }
    }
    return 0;
}

static void refuse(void)
{
    enum { REFUSAL = 1 };

    SoundRequest(SOUND_EFFECT, REFUSAL, SOUND_MIDDLE, 0);
}

/* The Epoch leaves for the era that the needle rests on. */
static void go(void)
{
    game.travel.chosen_time = WorldEpochEraPlace(world_dial.era);
    world_map.main_state = WORLD_SCENE;
}

/* An era that was touched: the needle turns there the short way, or the Epoch leaves when it rests there already. */
static void take_touched(WorldObject *needle)
{
    TouchChoice touch = touch_choice();

    if (touch.number == world_dial.touched) {
        return;
    }
    world_dial.touched = touch.number;
    if (touch.taken < 0 || touch.taken >= ERAS) {
        return;
    }
    if (is_here((u8)touch.taken)) {
        refuse();
    } else if (needle->state == NEEDLE_RESTS && touch.taken == world_dial.era) {
        go();
    } else {
        turn_to((unsigned)touch.taken, dial_angles[touch.taken] > world_dial.angle);
        needle->state = NEEDLE_TURNS;
    }
}

/*
 * @routine C2:6B5E WorldEpochNeedleWait
 *
 * WHAT IT DOES: The needle rests on an era and goes by the buttons: turns to the next one, leaves for this one, or
 * closes the dial.
 */
static void rest(WorldObject *needle)
{
    int way = turn_of_buttons();

    if (way != 0) {
        int era = world_dial.goes_to + way;

        turn_to((unsigned)(era < 0 ? 0 : era >= ERAS ? ERAS - 1 : era), way > 0);
        needle->state = NEEDLE_TURNS;
    } else if ((buttons.held & BUTTON_A) != 0 && !is_here(world_dial.era)) {
        go();
    } else if ((buttons.pressed & BUTTON_A) != 0) {
        refuse();
    } else if ((buttons.held & BUTTON_B) != 0) {
        game.travel.chosen_time = STAY_IN_THIS_TIME;
        world_map.main_state = WORLD_SCENE;
    }
}

/*
 * @routine C2:6AC8 WorldEpochNeedle
 * @routine C2:6AD7 WorldEpochNeedleStart
 *
 * WHAT IT DOES: A frame of the needle: it begins on the era the party is in, and does nothing more once a choice is
 * made.
 */
bool WorldEpochNeedle(WorldObject *needle)
{
    if (needle->state == NEEDLE_BEGINS) {
        u8 era = WorldEpochFindEra();

        turn_to(era, true);
        world_dial.era = era;
        world_dial.angle = world_dial.goal;
        world_dial.touched = touch_choice().number;
        needle->state = NEEDLE_RESTS;
    }
    if (world_map.main_state == WORLD_OPENS_DIAL) {
        take_touched(needle);
        if (needle->state == NEEDLE_RESTS && world_map.main_state == WORLD_OPENS_DIAL) {
            rest(needle);
        }
        if (needle->state == NEEDLE_TURNS) {
            turn(needle);
        }
    }
    WorldDrawNeedle(world_dial.angle);
    return false;
}
