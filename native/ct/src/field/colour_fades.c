/*
 * colour_fades.c: runs of colours that fade toward black or white, to a level that they then keep, or up and down
 * without end. They belong to the slots of moving colours (palette_animation.c). MovingColours.step is how much the
 * level goes on by each time, `level` the strength now, and `end_level` where it ends, or for the endless ones how
 * strong they are.
 */
#include <string.h>

#include "field/field_colours.h"

/*
 * @routine FD:E5E1 FieldDarkenColours
 * WHAT IT DOES: Shows a run of colours darkened to the move's level: 255 is nearly the full colour, 0 is black.
 */
static void show_darkened(const u16 *meant, u16 *shown, unsigned count, const MovingColours *move, unsigned first)
{
    u8 parts = colour_parts_dark(move->parts);

    (void)first;
    for (unsigned n = 0; n < count; n++) {
        shown[n] = colour_darken(meant[n], parts, move->level);
    }
}

/*
 * @routine FD:E869 FieldLightenColours
 * WHAT IT DOES: Shows a run of colours lightened to the move's level: 0 is the plain colour, 255 nearly white.
 */
static void show_lightened(const u16 *meant, u16 *shown, unsigned count, const MovingColours *move, unsigned first)
{
    u8 parts = colour_parts_light(move->parts);

    (void)first;
    for (unsigned n = 0; n < count; n++) {
        shown[n] = colour_lighten(meant[n], parts, move->level);
    }
}

static void show_plain(const u16 *meant, u16 *shown, unsigned count, const MovingColours *move, unsigned first)
{
    (void)move;
    (void)first;
    memcpy(shown, meant, count * sizeof *shown);
}

/* ---- to a level ---- */

typedef enum Passed { ON_THE_WAY, AT_THE_END, PAST_TOP, PAST_BOTTOM } Passed;

/* Moves the level toward its end, where it stops. A step that goes past 255 or 0 is told apart, as that is where one of
   the two sorts of fades has the plain colours. */
static Passed move_level(MovingColours *move)
{
    int level = move->level, end = move->end_level;

    if (move->level_fixed) {
        return ON_THE_WAY;
    }
    if (level < end) {
        level += move->step;
        if (level > 255) {
            return PAST_TOP;
        }
        if (level < end) {
            move->level = (u8)level;
            return ON_THE_WAY;
        }
    } else {
        level -= move->step;
        if (level < 0) {
            return PAST_BOTTOM;
        }
        if (level >= end) {
            move->level = (u8)level;
            return ON_THE_WAY;
        }
    }
    move->level = (u8)end;
    return AT_THE_END;
}

/* A frame of a fade to a level. `plain` is the end of the levels at which its colours are the meant ones. */
static void fade(MovingColours *move, Passed plain, ColourWork *work)
{
    Passed passed = move_level(move);

    if (passed == plain) {
        field_colours_change(move, show_plain);
    } else {
        if (passed != ON_THE_WAY) {
            move->level = move->end_level;
        }
        field_colours_change(move, work);
    }
    if (passed != ON_THE_WAY) {
        move->kind = COLOURS_REST;
    }
}

/*
 * @routine FD:E5A4 FieldDarkToLevel, FD:E624 FieldEndDarkFade
 * WHAT IT DOES: Fades a run of colours toward black, or back from it, until a level is reached. Past 255 it is the
 *   plain colours. At its end the slot is free again.
 */
void FieldDarkToLevel(MovingColours *move)
{
    fade(move, PAST_TOP, show_darkened);
}

/*
 * @routine FD:E82C FieldLightToLevel, FD:E8AC FieldEndLightFade
 * WHAT IT DOES: Fades a run of colours toward white, or back from it, until a level is reached. Past 0 it is the plain
 *   colours. At its end the slot is free again.
 */
void FieldLightToLevel(MovingColours *move)
{
    fade(move, PAST_BOTTOM, move->unseen ? show_plain : show_lightened);
}

/* ---- without end ---- */

/* The strength of an endless fade: the level runs round through 256 numbers and counts up and down again, times the
   strength at the most. */
static unsigned wave_strength(MovingColours *move)
{
    unsigned level;

    move->level = (u8)(move->level + move->step);
    level = move->level & 0x80 ? 256u - move->level : move->level;
    return level * 2 * move->end_level >> 8;
}

/*
 * @routine FD:E57C FieldDarkWave
 * WHAT IT DOES: Lets a run of colours grow darker and lighter again without end. At its lightest it is the plain
 *   colours.
 */
void FieldDarkWave(MovingColours *move)
{
    unsigned strength = wave_strength(move);
    MovingColours now = *move;

    now.level = (u8)(256 - strength);
    field_colours_change(&now, strength == 0 ? show_plain : show_darkened);
}

/*
 * @routine FD:E807 FieldLightWave
 * WHAT IT DOES: Lets a run of colours grow lighter and darker again without end.
 */
void FieldLightWave(MovingColours *move)
{
    MovingColours now = *move;

    now.level = (u8)wave_strength(move);
    field_colours_change(&now, show_lightened);
}
