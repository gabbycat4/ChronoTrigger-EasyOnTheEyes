/*
 * battle_numbers.c: the sums of the battle's display: numbers as letters, sine and angles, and names split into letters
 * and the marks that stand above them.
 */
#include <string.h>

#include "btlgfx/btlgfx_menus.h"
#include "btlgfx/btlgfx_ways.h"
#include "data/field_numbers_tables.h"

/* ---- numbers ---- */

static u8 digit_letter(unsigned number)
{
    return (u8)(LETTER_ZERO + number % 10);
}

/*
 * @routine C1:011F BattleGfxThreeDigits
 * WHAT IT DOES: Turns a number into the letters of three digits, for the panel and the menus. The place before the
 *   hundreds is blank.
 */
NumberLetters BattleGfxThreeDigits(u16 number)
{
    return (NumberLetters){
        { LETTER_BLANK, digit_letter(number / 100u), digit_letter(number / 10u), digit_letter(number) }
    };
}

/*
 * @routine C1:0174 BattleGfxTwoDigits
 * WHAT IT DOES: Turns a number into the letters of two digits, with two blanks before them.
 */
NumberLetters BattleGfxTwoDigits(u16 number)
{
    return (NumberLetters){ { LETTER_BLANK, LETTER_BLANK, digit_letter(number / 10u), digit_letter(number) } };
}

/*
 * @routine C1:104E BattleGfxBlankZeros
 * WHAT IT DOES: Makes the zeros at the front of a number of three digits blank. The last digit always stays.
 */
void BattleGfxBlankZeros(NumberLetters *number)
{
    if (number->digits[1] == LETTER_ZERO) {
        number->digits[1] = LETTER_BLANK;
    }
    if (number->digits[2] == LETTER_ZERO && number->digits[1] == LETTER_BLANK) {
        number->digits[2] = LETTER_BLANK;
    }
}

/* ---- names ---- */

/*
 * @routine C1:01A9 BattleGfxSplitMarks
 * WHAT IT DOES: Gets a name of up to 16 letters ready for a window, with blanks behind it.
 */
NameRow BattleGfxNameRow(const u8 *name, unsigned count)
{
    NameRow row;

    memset(&row, LETTER_BLANK, sizeof row);
    for (unsigned i = 0; i < count && i < NAME_LETTERS_MOST && name[i] != 0; i++) {
        row.letters[i] = name[i];
    }
    return row;
}

/* ---- sine and angles ---- */

/*
 * @routine C1:01F9 BattleGfxSineTimes, CF:F9FB BattleGfxPathSine
 * WHAT IT DOES: The sine of an angle times a size: how far down to go for a step of that length. With the angle a
 *   quarter turn on it is how far across.
 */
s16 BattleGfxSineTimes(u8 angle, int size)
{
    enum { STEPS_AN_ANGLE = 4 };        /* of the table */
    int sine = fine_sine_table[angle * STEPS_AN_ANGLE];

    if (angle >= HALF_TURN) {
        sine = -sine;
    }
    return (s16)((sine * size) >> 8);
}

/*
 * @routine C1:0222 BattleGfxAngleBetween, CF:FA43 BattleGfxHeadingTo
 * WHAT IT DOES: The angle of the way from one point to another.
 * HOW: The sizes of the way across and the way down, in steps of eight dots, pick an angle of a quarter turn; to which
 *   side the point lies says which quarter it is. From a point to itself is to the left.
 */
u8 BattleGfxAngleBetween(Point from, Point to)
{
    enum { DOTS_A_STEP = 8 };
    int across = to.x > from.x ? to.x - from.x : from.x - to.x;
    int down = to.y > from.y ? to.y - from.y : from.y - to.y;
    u8 angle;

    while (across >= QUARTER_STEPS * DOTS_A_STEP || down >= QUARTER_STEPS * DOTS_A_STEP) {
        across /= 2;
        down /= 2;
    }
    angle = quarter_directions[down / DOTS_A_STEP][across / DOTS_A_STEP];
    if (to.x > from.x) {
        return (u8)(to.y > from.y ? angle : -angle);
    }
    return (u8)(to.y > from.y ? HALF_TURN - angle : HALF_TURN + angle);
}

Facing BattleGfxFacingOf(u8 angle)
{
    return (Facing)facing_of_angle[angle];
}
