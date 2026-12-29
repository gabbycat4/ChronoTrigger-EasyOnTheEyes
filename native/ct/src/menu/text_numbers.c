/* text_numbers.c: numbers in the menus' texts, the time played, and the names of items and techniques. */
#include "menu/menu_core.h"

/*
 * @routine C2:F114 MenuNumberWrite
 * @routine C2:F13F MenuNumberToDecimal
 * @routine C2:F1DA MenuDigitsWrite
 * @routine C2:F20B MenuDigitWrite
 * WHAT IT DOES: Writes a number in decimal digits, the highest first. In front of it are blanks, or zeros when `how`
 * asks for them; the last digit is there even when it is 0, unless `how` says otherwise.
 */
MenuPlace MenuNumberWrite(MenuPlace at, u32 number, u8 how)
{
    enum { DIGITS = 4, DIGITS_BITS = 7, BYTE = 8, TEN = 10 };
    unsigned digits = (how >> DIGITS & DIGITS_BITS) + 1u;
    unsigned bytes = how & NUMBER_BYTES;
    bool blanks = (how & NUMBER_ZEROS) == 0;
    u32 place = 1;

    if (bytes != 0) {
        number &= (1u << bytes * BYTE) - 1;
    }
    for (unsigned n = 1; n < digits; n++) {
        place *= TEN;
    }
    for (; place != 0; place /= TEN) {
        u8 digit = number / place % TEN;

        if (place == 1 && (how & NUMBER_ZERO_BLANK) == 0) {
            blanks = false;
        }
        blanks = blanks && digit == 0;
        menu_cells[at++] = menu_letter_cell(blanks ? LETTER_BLANK : (u8)(digit + 0xD4), letter_look);
    }
    return at;
}

/*
 * @routine C2:F28D MenuTimeWrite
 * @routine C2:F2CC MenuTimeTwoDigits
 * WHAT IT DOES: Writes the time played: hours and minutes with a mark between them. From a hundred hours on it stays at
 * 99 and 59.
 */
MenuPlace MenuTimeWrite(MenuPlace at, const PlayTime *time)
{
    enum { MOST_HOURS = 99, MOST_MINUTES = 59, COLON = 0x2D, TEN = 10 };
    const u8 how = NUMBER_ZEROS | NUMBER_DIGITS(2);
    unsigned hours = time->hour_tens * TEN + time->hour_ones, minutes = time->minute_tens * TEN + time->minute_ones;

    if (time->past_hundred_hours) {
        hours = MOST_HOURS;
        minutes = MOST_MINUTES;
    }
    at = MenuNumberWrite(at, hours, how);
    menu_cells[at++] = menu_letter_cell(COLON, letter_look);
    return MenuNumberWrite(at, minutes, how);
}

/*
 * @routine C2:F2DC MenuItemNameWrite
 * @routine C2:F2E2 MenuItemNameFind
 * WHAT IT DOES: Writes an item's name, all the letters it can have. Without the picture before it, a name is
 * item_names[item] + 1 with a letter less.
 */
MenuPlace MenuItemNameWrite(MenuPlace at, u8 item)
{
    return MenuTextWrite(at, item_names[item], 11);
}

/* The same for a technique. The sign that some have as their first letter can be left out. */
MenuPlace MenuTechNameWrite(MenuPlace at, u8 technique, bool picture)
{
    const u8 *name = technique_names[technique];
    u8 letters = 11;

    if (!picture && name[0] == NAME_PICTURE) {
        name++;
        letters--;
    }
    return MenuTextWrite(at, name, letters);
}
