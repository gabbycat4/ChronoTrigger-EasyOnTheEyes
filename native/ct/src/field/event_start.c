/*
 * event_start.c: getting a place's event script ready: taking it from the data, giving every object its first values,
 * and running the start-up part of each object's script.
 */
#include <string.h>

#include "field/field_events.h"
#include "system/game.h"

static u16 script_place;                /* the place whose script lies in script_data, */
static u32 script_size;                 /* and how long it is */

static Bytes place_script(void)
{
    return block(&place_scripts, place_record->script);
}

/* The place's script: the number of its objects, and behind that byte the script itself. */
static void write_place_script(Bytes script)
{
    u32 bytes = script.size == 0 ? 0 : script.size - 1;

    if (bytes > OWN_SCRIPT_GATHER) {
        bytes = OWN_SCRIPT_GATHER;
    }
    memset(script_data, 0, OWN_SCRIPT_GATHER);
    object_count = 0;
    if (script.size != 0) {
        memcpy(script_data, script.at + 1, bytes);
        object_count = script.at[0] < FIELD_OBJECTS ? script.at[0] : FIELD_OBJECTS;
    }
    script_place = game.arrival.place;
    script_size = script.size;
}

/*
 * @routine C0:5CEC EventAddOwnScripts
 * WHAT IT DOES: Puts the game's own little scripts behind the place's: one in which a follower goes to the leader, then
 *   three times the same one, for the three members, in which one walks to a tile that is filled in later and turns,
 *   and the one of what is pushed.
 */
static void add_own_scripts(void)
{
    memset(script_data + OWN_SCRIPT_GATHER, 0, SCRIPT_BYTES - OWN_SCRIPT_GATHER);
    memcpy(script_data + OWN_SCRIPT_GATHER, own_scripts, OWN_GATHER_BYTES);
    for (unsigned member = 0; member < PARTY; member++) {
        memcpy(script_data + OWN_SCRIPT_WALK + member * OWN_SCRIPT_WALK_APART, own_scripts + OWN_WALK_AT,
               OWN_WALK_BYTES);
    }
    memcpy(script_data + OWN_SCRIPT_PUSH, own_scripts + OWN_SHORT_AT, OWN_SHORT_BYTES);
}

/*
 * @routine C0:56D4 EventLoadScript
 * WHAT IT DOES: Takes the event script of the place that game.arrival names.
 * HOW: For a place whose script runs already (after a menu or a battle) the game's own
 *   scripts stay as they are, since a member may be on the way to the tile that is written there. So does the
 *   place's, if it is not of the same length: the objects would not find their positions in it.
 */
void EventLoadScript(void)
{
    Bytes script = place_script();

    if (game.arrival.place == script_place && script.size != script_size) {
        return;
    }
    write_place_script(script);
}

/* Whether a command has left the place. A movie only comes in between. */
static bool place_is_left(void)
{
    return field_leaves.way != WAY_NONE && field_leaves.way != WAY_MOVIE;
}

/* An object as it is before its script has said anything of it. Those that the place has not are out of play. */
static FieldObject new_object(bool there)
{
    enum { TURN_EVERY = 4, USUAL_SPEED = 0x10 };

    return (FieldObject){
        .type = OBJECT_BARE, .out_of_play = !there, .x = NO_PLACE_YET, .y = NO_PLACE_YET, .speed = USUAL_SPEED,
        .keeps_off_closed = true, .stops_for_objects = true, .drawing_state = 1, .animation_kind = ANIMATE_BY_MOVEMENT,
        .pose = NO_POSE, .depth_by_ground = true, .palette_number = NO_PALETTE_NUMBER,
        .colour_effect = NO_COLOUR_EFFECT, .row = NO_ROW, .before = NO_OBJECT, .after = NO_OBJECT,
        .battle_place = NO_OBJECT, .level = EVENT_LEVELS - 1, .script_delay = TURN_EVERY
    };
}

/*
 * @routine C0:5709 EventStartObjects
 * WHAT IT DOES: Gives every object of the place its first values and runs the start-up part of its script, which says
 *   who or what the object is, where it stands and how it looks. The scripts' variables begin at 0, and so does what
 *   the party's own scripts count in.
 */
static void start_objects(void)
{
    memset(event_variables, 0, sizeof event_variables);
    field_party.sending = field_party.gathering = PARTY_STAYS;
    memset(field_party.trail, 0, sizeof field_party.trail);
    for (unsigned n = 0; n < FIELD_OBJECTS; n++) {
        field_objects[n] = new_object(n < object_count);
    }
    for (unsigned n = 0; n < object_count && !place_is_left(); n++) {
        EventRestartObject((u8)n);
    }
}

/*
 * @routine C0:56A6 EventStartPlace
 * WHAT IT DOES: Sets every object of a place going as the party comes in: forgets what the last place has left, runs
 *   the start-up parts, and then what the place's own script has for the state of the story.
 * HOW: The script is taken once more, whatever its length: nobody has a position in it yet. A script that leaves the
 *   place at once is the last to run.
 */
void EventStartPlace(void)
{
    write_place_script(place_script());
    add_own_scripts();
    ObjectPalettesFree();
    ObjectListsClear();
    ObjectStatesClear();
    start_objects();
    if (place_is_left()) {
        return;
    }
    PartyTrailStart();
    EventRunPlaceScript();
}
