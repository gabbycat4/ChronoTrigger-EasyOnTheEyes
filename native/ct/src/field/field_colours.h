/*
 * field_colours.h: the colours of a place that change by themselves or by its script, and the objects' own palettes.
 *
 * screen_colours has all 256 as they are meant, shown_colours as they are seen (system/game.h). Whatever fades, turns or
 * glows works out the shown ones from the meant ones each time it goes a step on; the meant ones stay.
 *
 * The sprites' half of the two, from SPRITE_COLOURS on, is the original's eight palettes, and scripts know the colours
 * by those numbers. Each object of the place is drawn with a palette of its own, though: object_palettes, sprite
 * palette FIELD_FIGURE_PALETTES + its number in the picture. It has a part in whatever is done to the palette whose
 * number it carries (FieldObject.palette_number); who is seen at the side of a wide picture and has none, in what is done
 * to the palette that they would have on the original's screen. So sprite colours are changed with field_colours_change,
 * field_colours_turn, field_colours_set, FieldColoursPut and FieldColourSet and nothing else: they see to all the places
 * where that colour is.
 *
 * The battles and the scenes move colours with the same slots.
 */
#ifndef CT_FIELD_COLOURS_H
#define CT_FIELD_COLOURS_H

#include "data/field_moving_tables.h"
#include "field/field_objects.h"

enum {
    MOVING_COLOURS = 12,                /* the place's own are the first PLACE_COLOUR_MOVES of them */
    EVENT_COLOUR_MOVES = 8,             /* a script finds itself a free one of these */
    SPRITE_COLOURS = 128
};

/* A run of colours that moves. $7E0520, 12 bytes each. What each kind does: ColourMove (data/field_moving_tables.h). */
typedef struct MovingColours {
    u8 kind;                            /* +0 high half: ColourMove; COLOURS_REST: the slot is free */
    u8 steps;                           /* +0 low half and one: after how many steps an order comes round */
    u8 first, count;                    /* +1, +2: the colours, by the numbers of screen_colours. The run is all in one
                                           palette, or is a fade. For COLOURS_TURN_LEFT and _RIGHT `count` is how far the
                                           last colour is from the first: there is one more */
    u8 step;                            /* +3: the step an order is at; for a fade, how much the level goes on by */
    u8 clock;                           /* +4: frames since the last step */
    u8 frames;                          /* +5: from step to step */
    bool level_fixed;                   /* +5 bit 7, for the fades to a level: `level` stays as it is until the slot is
                                           taken away */
    u8 parts;                           /* +6: which of red, green and blue a fade changes, by the script's number, which
                                           colour_parts_dark or colour_parts_light makes PART_ bits of */
    u8 level;                           /* +7: the fade's strength now: 0 to 255 */
    u8 end_level;                       /* +8: where it ends; how strong a wave is */
    u16 pictures;                       /* +9: the first of an order's colours in moving_colour_pictures */
    u16 list;                           /* COLOURS_BY_LIST: the first of its order in moving_colour_lists */
    u8 object;                          /* the object that a script began it for with command $88, or NO_OBJECT. It
                                           goes by its palette number then, and only by the object where that has none */
    bool unseen;                        /* a fade to a level that takes its time and is not shown (eyes/comfort.h) */
} MovingColours;
extern MovingColours moving_colours[MOVING_COLOURS];

/* An object's colours, 1 to 12 of them its figure's. The others are those of the palette whose number it carries. */
typedef struct ObjectPalette { u16 meant[16], shown[16]; } ObjectPalette;
extern ObjectPalette object_palettes[FIELD_OBJECTS];

/* A step of a move on a run of colours: from the meant ones to the shown ones. `first` is the run's first colour's place
   in `move`'s run, for a run that is done in parts. */
typedef void ColourWork(const u16 *meant, u16 *shown, unsigned count, const MovingColours *move, unsigned first);
/* Does it wherever move's colours are. */
void field_colours_change(const MovingColours *move, ColourWork *work);
/* Has a run change places by one, wherever its colours are, both as they are meant and as they are shown: `turn` does it
   with `count` colours, one place on or `back`. */
typedef void ColourTurn(u16 *colours, unsigned count, bool back);
void field_colours_turn(const MovingColours *move, ColourTurn *turn, bool back);
/* Puts colours wherever those numbers are: only the meant ones, or only the shown ones. */
void field_colours_set(u8 first, const u16 *colours, unsigned count, bool meant);
/* Colours from a script or the data, from `first` on: both the meant and the shown ones. `object` as in MovingColours. */
void FieldColoursPut(u8 first, const u16 *colours, unsigned count, u8 object);
/* One colour as it is meant, and as it is shown, for the scripts' memory commands. */
u16 FieldColourMeant(u8 number);
void FieldColourSet(u8 number, u16 colour, bool meant);         /* else the shown one */

/* ---- palette_animation.c ---- */

void FieldLoadPaletteAnimations(void);  /* the place's; the other slots rest */
void FieldColourMoveStart(MovingColours *move);                 /* nothing yet: kind, colours and level are set, clock
                                                                   0 */
/* FieldMoveColours and FieldClearMovingColours are in field/field.h. */

/* ---- colour_fades.c ---- */

void FieldDarkWave(MovingColours *move);        /* a frame of each, when its turn has come */
void FieldLightWave(MovingColours *move);
void FieldDarkToLevel(MovingColours *move);
void FieldLightToLevel(MovingColours *move);

/* ---- colour_parts.c ---- */

enum { PART_RED = 1, PART_GREEN = 2, PART_BLUE = 4, PARTS_ALL = 7 };
u8 colour_parts_dark(u8 parts);         /* PART_ bits from the number that a script gives: the two sorts of fades */
u8 colour_parts_light(u8 parts);        /* have them in different orders */
u16 colour_darken(u16 colour, u8 parts, u8 level);      /* 255 nearly all of the part, 0 none of it */
u16 colour_lighten(u16 colour, u8 parts, u8 level);     /* 0 as it is, 255 nearly white */

#endif
