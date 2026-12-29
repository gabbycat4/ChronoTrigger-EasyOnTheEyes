/*
 * field_scripts_tables.h: the event scripts of the places, and all that is said there.
 *
 * A script is a block of place_scripts: a byte that says how many objects it is for, then the script itself, in which every
 * place is counted from its first byte (field/field_events.h reads it). For each object it has where its sixteen functions
 * begin, as words, and then the commands. Two kinds of operands are not the cartridge's:
 *
 *   command $B8            a number in dialogue_texts, then two bytes of 0
 *   commands $48 to $4E    an EventMemory, then a word: which of them
 */
#ifndef CT_FIELD_SCRIPTS_TABLES_H
#define CT_FIELD_SCRIPTS_TABLES_H

#include "data/data.h"

enum { PLACE_SCRIPTS = 513, DIALOGUE_LISTS = 26 };

/* What the scripts read and write of the game's memory. `which` counts bytes from the address the original had it at, and a
   word is two of them. The order is the converter's (MEMORY_PLACES). */
typedef enum EventMemory {
    MEMORY_SONG_MARK,                   /* $002142: SoundSongMark */
    MEMORY_LEFT,                        /* $7E0105: game.left: the place, x, y, facing */
    MEMORY_FORBIDDEN,                   /* $7E0110: menu_forbidden, pause_forbidden */
    MEMORY_NO_FADE_IN,                  /* $7E011E */
    MEMORY_BATTLE_SONG,                 /* $7E01FA */
    MEMORY_TEXT_NUMBERS,                /* $7E0200: numbers a text puts in, each as wide as the text reads it */
    MEMORY_TRAVEL,                      /* $7E027E: game.travel */
    MEMORY_NOTHING,                     /* $7E0350: nobody reads it */
    MEMORY_SCENE_RESULT,                /* $7E0380: scene_result */
    MEMORY_SONG_VOLUME,                 /* $7E04FB */
    MEMORY_MOVING_COLOURS,              /* $7E0520: 12 a record; only the first byte of one is written, with 0: it rests */
    MEMORY_LAYERS,                      /* $7E0BD7: field_map.main, .sub */
    MEMORY_MIXING,                      /* $7E0BE0: field_screen.mixing */
    MEMORY_OBJECT_TYPE,                 /* $7E1100: 2 an object: its type, its kind */
    MEMORY_OBJECT_FACING,               /* $7E1600: 2 an object: its facing, pose_ticks */
    MEMORY_OBJECT_ANIMATION,            /* $7E1680: 2 an object: its animation, animation_step */
    MEMORY_SCROLL_LIMITS,               /* $7E1D1A: left, right, top, bottom */
    MEMORY_GROUND_PUSH,                 /* $7E1D2A: walk_step.push_x, push_y */
    MEMORY_DRIFT,                       /* $7E1D37: layer 2 across, down, layer 3 across, down */
    MEMORY_WAVES,                       /* $7E1DF9: field_screen.waves of layer 3 */
    MEMORY_SOUND_SET,                   /* $7E1E10: SoundWantEffectSet */
    MEMORY_COLOURS,                     /* $7E2000: 2 a colour: screen_colours, then shown_colours */
    MEMORY_CHARACTERS,                  /* $7E2600: 80 a character */
    MEMORY_TECHNIQUES_COUNTED,          /* $7E2830 */
    MEMORY_TECHNIQUES,                  /* $7E2837 */
    MEMORY_MARCH,                       /* $7E2980 */
    MEMORY_FIXED_ORDERS,                /* $7E29AC: battle_request.fixed_orders */
    MEMORY_SONG,                        /* $7E29AE: game.song */
    MEMORY_SCENE_MARKS,                 /* $7E2A21: battle_request.scene_marks */
    MEMORY_NAMES,                       /* $7E2C23: 6 a name */
    MEMORY_MONEY,                       /* $7E2C53: three bytes */
    MEMORY_STORY,                       /* $7F0000: game.story */
    MEMORY_TILE_SPEED,                  /* $7F0400: 32 a moving tile: the speeds of its steps, as words */
    MEMORY_MAP_SUB                      /* $7F1521: field_screen.sub, on the lines of the map */
} EventMemory;

/* The game's own little scripts (event_start.c), one behind the other. */
enum { OWN_GATHER_BYTES = 25, OWN_WALK_BYTES = 24, OWN_SHORT_BYTES = 6,
       OWN_WALK_AT = OWN_GATHER_BYTES, OWN_SHORT_AT = OWN_WALK_AT + OWN_WALK_BYTES,
       OWN_SCRIPT_BYTES = OWN_SHORT_AT + OWN_SHORT_BYTES };

extern BlockSet place_scripts;          /* empty for places that nobody comes to */
extern const u8 *own_scripts;
extern BlockSet dialogue_texts[DIALOGUE_LISTS];         /* for the text program (world/text.h) */
extern BlockSet chest_texts;            /* ChestText (field/field_frame.h) */

void data_bind_field_scripts(void);

#endif
