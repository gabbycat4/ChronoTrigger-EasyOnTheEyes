/*
 * event_memory.c: the scripts' way to the game's own state: event commands that read and write any of it, and the one
 * that copies a block out of the script itself.
 *
 * A script says what it means (EventMemory) and which byte of that, counted as the original had them one behind the
 * other. What is a plain number here has a line in `reached`, which says where those bytes are found in it. The few
 * things that have another form, or are asked of another part of the game, are answered by themselves.
 */
#include <string.h>

#include "data/field_moving_tables.h"
#include "data/shell_tables.h"
#include "field/field_colours.h"
#include "field/field_events.h"
#include "field/field_frame.h"
#include "scene/scene.h"
#include "sound/sound.h"

/* The volume that the song goes back to after the exchange of members ($7E04FB); 0: the full one. */
static u8 song_volume;

/* Numbers of one kind that lie one behind the other, or the same ones in each record of an array. */
typedef struct Reached {
    u8 what;                            /* EventMemory */
    u8 bytes;                           /* of each number, as the scripts count */
    u16 first;                          /* the first one's first byte */
    u16 count;
    u16 records, apart;                 /* in so many records, which are so many bytes apart for the scripts */
    u16 record_size;                    /* and here */
    u8 size;                            /* of each number here */
    bool yes_no;
    void *numbers;
} Reached;

#define IS_YES_NO(number) _Generic((number), bool: true, default: false)
#define NUMBERS(what, first, bytes, count, number) \
    { what, bytes, first, count, 1, 0, 0, sizeof(number), IS_YES_NO(number), &(number) }
#define IN_RECORDS(what, first, bytes, count, records, apart, array, member) \
    { what, bytes, first, count, records, apart, sizeof (array)[0], sizeof (array)[0].member, \
      IS_YES_NO((array)[0].member), &(array)[0].member }
#define OF_CHARACTERS(first, bytes, count, member) \
    IN_RECORDS(MEMORY_CHARACTERS, first, bytes, count, CHARACTERS, 80, game.characters, member)

static const Reached reached[] = {
    NUMBERS(MEMORY_LEFT, 0, 2, 1, game.left.place),
    NUMBERS(MEMORY_LEFT, 2, 1, 1, game.left.x),
    NUMBERS(MEMORY_LEFT, 3, 1, 1, game.left.y),
    NUMBERS(MEMORY_LEFT, 4, 1, 1, game.left.facing),
    NUMBERS(MEMORY_FORBIDDEN, 0, 1, 1, menu_forbidden),
    NUMBERS(MEMORY_FORBIDDEN, 1, 1, 1, pause_forbidden),
    NUMBERS(MEMORY_NO_FADE_IN, 0, 1, 1, no_fade_in),
    NUMBERS(MEMORY_BATTLE_SONG, 0, 1, 1, battle_song),

    NUMBERS(MEMORY_TRAVEL, 0, 1, 1, game.travel.by),
    NUMBERS(MEMORY_TRAVEL, 1, 1, 1, game.travel.by_before),
    NUMBERS(MEMORY_TRAVEL, 2, 1, 1, game.travel.guidance),
    NUMBERS(MEMORY_TRAVEL, 3, 1, 1, game.travel.guidance_before),
    NUMBERS(MEMORY_TRAVEL, 4, 1, 1, game.travel.place_signs),
    IN_RECORDS(MEMORY_TRAVEL, 5, 2, 1, PARTY, 4, game.travel.walkers, x),
    IN_RECORDS(MEMORY_TRAVEL, 7, 2, 1, PARTY, 4, game.travel.walkers, y),
    NUMBERS(MEMORY_TRAVEL, 17, 1, 1, game.travel.craft),
    NUMBERS(MEMORY_TRAVEL, 18, 2, 1, game.travel.epoch.x),
    NUMBERS(MEMORY_TRAVEL, 20, 2, 1, game.travel.epoch.y),
    NUMBERS(MEMORY_TRAVEL, 22, 1, 1, game.travel.epoch_status),
    NUMBERS(MEMORY_TRAVEL, 23, 2, 1, game.travel.other_craft.x),
    NUMBERS(MEMORY_TRAVEL, 25, 2, 1, game.travel.other_craft.y),
    NUMBERS(MEMORY_TRAVEL, 27, 1, 1, game.travel.other_craft_status),
    NUMBERS(MEMORY_TRAVEL, 28, 2, 1, game.travel.dactyl.x),
    NUMBERS(MEMORY_TRAVEL, 30, 2, 1, game.travel.dactyl.y),
    NUMBERS(MEMORY_TRAVEL, 32, 1, 1, game.travel.dactyl_status),
    NUMBERS(MEMORY_TRAVEL, 33, 2, 1, game.travel.world_of_epoch),
    NUMBERS(MEMORY_TRAVEL, 36, 2, 1, game.travel.air_place.x),
    NUMBERS(MEMORY_TRAVEL, 38, 2, 1, game.travel.air_place.y),
    IN_RECORDS(MEMORY_TRAVEL, 40, 2, 1, PARTY - 1, 4, game.travel.wings, x),
    IN_RECORDS(MEMORY_TRAVEL, 42, 2, 1, PARTY - 1, 4, game.travel.wings, y),
    NUMBERS(MEMORY_TRAVEL, 48, 1, 1, game.travel.song),
    NUMBERS(MEMORY_TRAVEL, 49, 2, 1, game.travel.chosen_time),

    NUMBERS(MEMORY_SCENE_RESULT, 0, 1, 1, scene_result.race),
    NUMBERS(MEMORY_SCENE_RESULT, 1, 1, 1, scene_result.marks),
    NUMBERS(MEMORY_SCENE_RESULT, 2, 2, 1, scene_result.points),
    NUMBERS(MEMORY_SONG_VOLUME, 0, 1, 1, song_volume),
    NUMBERS(MEMORY_LAYERS, 0, 1, 1, field_map.main),
    NUMBERS(MEMORY_LAYERS, 1, 1, 1, field_map.sub),
    NUMBERS(MEMORY_MAP_SUB, 0, 1, 1, field_screen.sub),
    NUMBERS(MEMORY_WAVES, 0, 1, 1, field_screen.waves[LAYER_3]),
    NUMBERS(MEMORY_SCROLL_LIMITS, 0, 1, 1, field_map.limits.left),
    NUMBERS(MEMORY_SCROLL_LIMITS, 1, 1, 1, field_map.limits.right),
    NUMBERS(MEMORY_SCROLL_LIMITS, 2, 1, 1, field_map.limits.top),
    NUMBERS(MEMORY_SCROLL_LIMITS, 3, 1, 1, field_map.limits.bottom),
    NUMBERS(MEMORY_GROUND_PUSH, 0, 1, 1, walk_step.push_x),
    NUMBERS(MEMORY_GROUND_PUSH, 1, 1, 1, walk_step.push_y),
    NUMBERS(MEMORY_DRIFT, 0, 1, 1, field_map.layers[LAYER_2].drift_x),
    NUMBERS(MEMORY_DRIFT, 1, 1, 1, field_map.layers[LAYER_2].drift_y),
    NUMBERS(MEMORY_DRIFT, 2, 1, 1, field_map.layers[LAYER_3].drift_x),
    NUMBERS(MEMORY_DRIFT, 3, 1, 1, field_map.layers[LAYER_3].drift_y),
    IN_RECORDS(MEMORY_TILE_SPEED, 0, 2, MOVING_TILE_STEPS, MOVING_TILES, 32, moving_tiles, speeds[0]),

    IN_RECORDS(MEMORY_OBJECT_TYPE, 1, 1, 1, FIELD_OBJECTS, 2, field_objects, kind),
    IN_RECORDS(MEMORY_OBJECT_FACING, 0, 1, 1, FIELD_OBJECTS, 2, field_objects, facing),
    IN_RECORDS(MEMORY_OBJECT_FACING, 1, 1, 1, FIELD_OBJECTS, 2, field_objects, pose_ticks),
    IN_RECORDS(MEMORY_OBJECT_ANIMATION, 0, 1, 1, FIELD_OBJECTS, 2, field_objects, animation),
    IN_RECORDS(MEMORY_OBJECT_ANIMATION, 1, 1, 1, FIELD_OBJECTS, 2, field_objects, animation_step),

    OF_CHARACTERS(0, 1, 1, number),
    OF_CHARACTERS(2, 1, 1, marks),
    OF_CHARACTERS(3, 2, 1, hp),
    OF_CHARACTERS(5, 2, 1, hp_most),
    OF_CHARACTERS(7, 2, 1, mp),
    OF_CHARACTERS(9, 2, 1, mp_most),
    OF_CHARACTERS(11, 1, 1, abilities.power),
    OF_CHARACTERS(12, 1, 1, abilities.stamina),
    OF_CHARACTERS(13, 1, 1, abilities.speed),
    OF_CHARACTERS(14, 1, 1, abilities.magic),
    OF_CHARACTERS(15, 1, 1, abilities.accuracy),
    OF_CHARACTERS(16, 1, 1, abilities.evasion),
    OF_CHARACTERS(17, 1, 1, abilities.magic_defence),
    OF_CHARACTERS(18, 1, 1, level),
    OF_CHARACTERS(19, 3, 1, experience),
    OF_CHARACTERS(22, 3, 1, technique_points),
    OF_CHARACTERS(25, 1, 1, kind_bits),
    OF_CHARACTERS(26, 1, 1, enemy_kind),
    OF_CHARACTERS(27, 1, 1, own_attack),
    OF_CHARACTERS(29, 1, 5, states[0]),
    OF_CHARACTERS(34, 1, 3, guards[0]),
    OF_CHARACTERS(37, 1, 2, gear_states[0]),
    OF_CHARACTERS(39, 1, 1, helmet),
    OF_CHARACTERS(40, 1, 1, armour),
    OF_CHARACTERS(41, 1, 1, weapon),
    OF_CHARACTERS(42, 1, 1, accessory),
    OF_CHARACTERS(43, 2, 1, experience_wanted),
    OF_CHARACTERS(45, 2, 1, points_wanted),
    OF_CHARACTERS(47, 1, 1, raised.power),
    OF_CHARACTERS(48, 1, 1, raised.stamina),
    OF_CHARACTERS(49, 1, 1, raised.speed),
    OF_CHARACTERS(50, 1, 1, raised.magic),
    OF_CHARACTERS(51, 1, 1, raised.accuracy),
    OF_CHARACTERS(52, 1, 1, raised.evasion),
    OF_CHARACTERS(53, 1, 1, raised.magic_defence),
    OF_CHARACTERS(54, 1, 1, with_gear.power),
    OF_CHARACTERS(55, 1, 1, with_gear.stamina),
    OF_CHARACTERS(56, 1, 1, with_gear.speed),
    OF_CHARACTERS(57, 1, 1, with_gear.magic),
    OF_CHARACTERS(58, 1, 1, with_gear.accuracy),
    OF_CHARACTERS(59, 1, 1, with_gear.evasion),
    OF_CHARACTERS(60, 1, 1, with_gear.magic_defence),
    OF_CHARACTERS(61, 1, 1, attack),
    OF_CHARACTERS(62, 1, 1, defence),
    OF_CHARACTERS(63, 2, 1, hp_most_with_gear),

    NUMBERS(MEMORY_TECHNIQUES_COUNTED, 0, 1, CHARACTERS, game.techniques_counted[0]),
    NUMBERS(MEMORY_TECHNIQUES, 0, 1, TECH_GROUPS, game.techniques[0]),
    NUMBERS(MEMORY_MARCH, 0, 1, MARCHERS, game.march[0]),
    NUMBERS(MEMORY_FIXED_ORDERS, 0, 1, 1, battle_request.fixed_orders),
    NUMBERS(MEMORY_SCENE_MARKS, 0, 1, 1, battle_request.scene_marks),
    NUMBERS(MEMORY_SONG, 0, 1, 1, game.song),
    NUMBERS(MEMORY_NAMES, 0, 1, NAMES * NAME_LETTERS, game.names[0][0]),
    NUMBERS(MEMORY_MONEY, 0, 3, 1, game.money),
    NUMBERS(MEMORY_STORY, 0, 1, STORY_BYTES, game.story[0])
};

/* Where a byte is found: the number, and which of its bytes. */
typedef struct Found { const Reached *of; void *number; unsigned byte; } Found;

static Found find(EventMemory what, unsigned which)
{
    for (size_t n = 0; n < COUNT(reached); n++) {
        const Reached *of = &reached[n];
        unsigned at = which - of->first, record = 0;

        if (of->what != what || which < of->first) {
            continue;
        }
        if (of->records > 1) {
            record = at / of->apart;
            at %= of->apart;
        }
        if (record < of->records && at < (unsigned)of->bytes * of->count) {
            return (Found){
                of, (char *)of->numbers + record * of->record_size + at / of->bytes * of->size, at % of->bytes
            };
        }
    }
    return (Found){ .of = NULL };
}

static u32 number_get(const Found *found)
{
    switch (found->of->size) {
    case sizeof(u8):
        return found->of->yes_no ? *(const bool *)found->number : *(const u8 *)found->number;
    case sizeof(u16):
        return *(const u16 *)found->number;
    default:
        return *(const u32 *)found->number;
    }
}

static void number_set(const Found *found, u32 value)
{
    switch (found->of->size) {
    case sizeof(u8):
        if (found->of->yes_no) {
            *(bool *)found->number = value != 0;
        } else {
            *(u8 *)found->number = (u8)value;
        }
        break;
    case sizeof(u16):
        *(u16 *)found->number = (u16)value;
        break;
    default:
        *(u32 *)found->number = value;
        break;
    }
}

static u8 byte_of(u32 value, unsigned byte) { return (u8)(value >> byte * 8); }
static u32 with_byte(u32 value, unsigned byte, u8 now)
{
    return (value & ~((u32)0xFF << byte * 8)) | (u32)now << byte * 8;
}

/* ---- what has another form ---- */

/* The colours as they are meant, and behind them those that are shown. */
enum { COLOURS_BYTES = 256 * 2 };

static u16 colour_get(unsigned which)
{
    u8 number = (u8)(which / 2);

    return which < COLOURS_BYTES ? FieldColourMeant(number) : shown_colours[number];
}

static void colour_set(unsigned which, u8 value)
{
    if (which < 2 * COLOURS_BYTES) {
        u16 colour = (u16)with_byte(colour_get(which), which % 2, value);

        FieldColourSet((u8)(which / 2), colour, which < COLOURS_BYTES);
    }
}

/* An object's type, with its top bit for one that is out of play. */
enum { GONE = 0x80 };

static u8 type_get(unsigned object)
{
    return field_objects[object].out_of_play ? GONE : field_objects[object].type;
}

static void type_set(unsigned object, u8 value)
{
    field_objects[object].type = value & (u8)~GONE;
    field_objects[object].out_of_play = (value & GONE) != 0;
}

/* The first byte of a run of colours that moves: what it does in the upper half, its steps less one in the lower. */
enum { MOVE_BYTES = 12 };

static u8 colour_move_get(unsigned which)
{
    const MovingColours *move = &moving_colours[which / MOVE_BYTES % MOVING_COLOURS];

    if (which % MOVE_BYTES != 0 || move->kind == COLOURS_REST) {
        return 0;
    }
    return (u8)(move->kind << 4 | ((move->steps - 1) & 15));
}

static void colour_move_set(unsigned which, u8 value)
{
    if (which % MOVE_BYTES == 0 && which / MOVE_BYTES < MOVING_COLOURS) {
        moving_colours[which / MOVE_BYTES].kind = value >> 4;
        moving_colours[which / MOVE_BYTES].steps = (u8)((value & 15) + 1);
    }
}

/*
 * WHAT IT DOES: A byte of the game's state, for a script. What the game has no use for any more is 0; so is the set of
 *   effects, which is only ever asked for.
 */
u8 EventMemoryGet(EventMemory what, u16 which)
{
    Found found;

    switch (what) {
    case MEMORY_SONG_MARK:
        return SoundSongMark();
    case MEMORY_MIXING:
        return FieldMixingByte(field_screen.mixing);
    case MEMORY_COLOURS:
        return which < 2 * COLOURS_BYTES ? byte_of(colour_get(which), which % 2) : 0;
    case MEMORY_MOVING_COLOURS:
        return colour_move_get(which);
    case MEMORY_OBJECT_TYPE:
        if (which % 2 == 0 && which / 2 < FIELD_OBJECTS) {
            return type_get(which / 2);
        }
        break;
    default:
        break;
    }
    found = find(what, which);
    return found.of != NULL ? byte_of(number_get(&found), found.byte) : 0;
}

/*
 * WHAT IT DOES: The same the other way: a script sets a byte. What the game has no use for any more is passed over;
 *   so is the song's mark, which the sound program alone sets.
 */
void EventMemorySet(EventMemory what, u16 which, u8 value)
{
    Found found;

    switch (what) {
    case MEMORY_SOUND_SET:
        SoundWantEffectSet(value != 0 ? SOUND_SET_OF_BATTLES : SOUND_SET_OF_PLACES);
        return;
    case MEMORY_MIXING:
        field_screen.mixing = FieldMixingOf(value);
        return;
    case MEMORY_COLOURS:
        colour_set(which, value);
        return;
    case MEMORY_MOVING_COLOURS:
        colour_move_set(which, value);
        return;
    case MEMORY_OBJECT_TYPE:
        if (which % 2 == 0 && which / 2 < FIELD_OBJECTS) {
            type_set(which / 2, value);
            return;
        }
        break;
    default:
        break;
    }
    found = find(what, which);
    if (found.of != NULL) {
        number_set(&found, with_byte(number_get(&found), found.byte, value));
    }
}

/* The volume of the song after the exchange of members, for menu/exchange_screen.c. */
u8 FieldSongVolume(void)
{
    return song_volume == 0 ? SOUND_FULL : song_volume;
}

/* ---- the commands ---- */

/* What a command means: the byte and the word behind its own. */
typedef struct Meant { EventMemory what; u16 which; } Meant;

static Meant meant_at(u16 at)
{
    return (Meant){ (EventMemory)EventByte((u16)(at + 1)), EventWord((u16)(at + 2)) };
}

/* Writes a number of one or two bytes. Those that a text puts in lie one behind the other, each as long as the text's
   code for it reads: four bytes for four small numbers, three words for three large ones. */
static void write_number(Meant to, u16 value, unsigned bytes)
{
    if (to.what == MEMORY_TEXT_NUMBERS) {
        dialogue.writer.inserts[to.which / bytes % TEXT_INSERTS] = value;
        return;
    }
    for (unsigned n = 0; n < bytes; n++) {
        EventMemorySet(to.what, (u16)(to.which + n), byte_of(value, n));
    }
}

/*
 * @routine C0:67C7 EventReadWord, C0:67A2 EventReadAddressAndVariable
 * WHAT IT DOES: Event command $49: puts two bytes of the game's state into a variable, as one number. What it is, which
 *   byte of that, and the variable.
 */
EventNext EventReadWord(u16 at)
{
    Meant from = meant_at(at);
    u8 low = EventMemoryGet(from.what, from.which), high = EventMemoryGet(from.what, (u16)(from.which + 1));

    *EventVariableAt((u16)(at + 4)) = (u16)(low | high << 8);
    return event_go_on((u16)(at + 5));
}

/*
 * @routine C0:67D7 EventWriteByte, C0:67E3 EventReadTargetAddress
 * WHAT IT DOES: Event command $4A: writes a byte into the game's state. What it is, which byte of that, and the byte.
 */
EventNext EventWriteByte(u16 at)
{
    write_number(meant_at(at), EventByte((u16)(at + 4)), 1);
    return event_go_on((u16)(at + 5));
}

/*
 * @routine C0:67FB EventWriteWord
 * WHAT IT DOES: Event command $4B: the same with a 16-bit number.
 */
EventNext EventWriteWord(u16 at)
{
    write_number(meant_at(at), EventWord((u16)(at + 4)), 2);
    return event_go_on((u16)(at + 6));
}

/*
 * @routine C0:680C EventWriteVariableByte
 * WHAT IT DOES: Event command $4C: writes a variable's low byte into the game's state. What it is, which byte of that,
 *   and the variable.
 */
EventNext EventWriteVariableByte(u16 at)
{
    write_number(meant_at(at), (u8)*EventVariableAt((u16)(at + 4)), 1);
    return event_go_on((u16)(at + 5));
}

/*
 * @routine C0:6829 EventWriteVariableWord
 * WHAT IT DOES: Event command $4D: the same with a whole variable.
 */
EventNext EventWriteVariableWord(u16 at)
{
    write_number(meant_at(at), *EventVariableAt((u16)(at + 4)), 2);
    return event_go_on((u16)(at + 5));
}

/*
 * @routine C0:6846 EventCopyBlock
 * WHAT IT DOES: Event command $4E: copies the bytes that follow in the script into the game's state. Scripts carry
 *   colours this way. The names of a new game are not taken from the script but are the game's own.
 * HOW: What it is, which byte of that, a length, the bytes. The length counts itself too, so it is 2 more than the
 *   bytes.
 */
EventNext EventCopyBlock(u16 at)
{
    enum { HEAD = 4 };
    Meant to = meant_at(at);
    u16 length = EventWord((u16)(at + HEAD));

    if (to.what == MEMORY_NAMES) {
        memcpy(game.names, first_names, sizeof game.names);
    } else {
        for (unsigned n = 2; n < length; n++) {
            EventMemorySet(to.what, (u16)(to.which + n - 2), EventByte((u16)(at + HEAD + n)));
        }
    }
    return event_go_on((u16)(at + HEAD + length));
}
