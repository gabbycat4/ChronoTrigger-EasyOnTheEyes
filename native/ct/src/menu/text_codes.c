/* text_codes.c: the menus' texts: the letters, and the codes among them that place, colour and fill in names and
   numbers. */
#include "menu/menu_core.h"

u8 letter_look;
u32 text_slot_money, text_trade_sum;
u16 text_slot_saves;
u8 text_cost, text_count, text_pieces;
u8 text_entered_name[NAME_LETTERS], text_names[CHARACTERS][NAME_LETTERS];
u8 work_text[32];
Cell text_sign;
u8 text_looks[TEXT_LOOKS];
u8 hit_points_look, next_technique_look;

/* Where a text is written and how. */
typedef struct Writing {
    MenuPlace at;                       /* the next letter's */
    MenuPlace line;                     /* where the line began */
    u8 mode;                            /* TEXT_ONE_ROW */
    u8 left;                            /* letters that may still be written; from 0 it goes round, which is no limit */
} Writing;

/*
 * @routine C2:EF97 MenuTextLetter
 * WHAT IT DOES: Writes one letter as letter_look says.
 * HOW: A blank also blanks the row above, but where there is one row only.
 */
MenuPlace MenuLetterWrite(MenuPlace at, u8 letter, u8 how)
{
    if ((how & TEXT_ONE_ROW) == 0 && letter == LETTER_BLANK) {
        menu_cells[at - MENU_ROW] = menu_letter_cell(LETTER_BLANK, letter_look);
    }
    menu_cells[at] = menu_letter_cell(letter, letter_look);
    return at + 1;
}

/* ---- what the codes put in ---- */

static u32 value_of(u8 value)
{
    const Character *of = &member_copy;

    switch ((MenuValue)value) {
    case VALUE_LEVEL: return of->level;
    case VALUE_HP: return of->hp;
    case VALUE_HP_MOST: return of->hp_most_with_gear;
    case VALUE_MP: return of->mp;
    case VALUE_MP_MOST: return of->mp_most;
    case VALUE_ATTACK: return of->attack;
    case VALUE_DEFENCE: return of->defence;
    case VALUE_POWER: return of->with_gear.power;
    case VALUE_STAMINA: return of->with_gear.stamina;
    case VALUE_SPEED: return of->with_gear.speed;
    case VALUE_MAGIC: return of->with_gear.magic;
    case VALUE_ACCURACY: return of->with_gear.accuracy;
    case VALUE_EVASION: return of->with_gear.evasion;
    case VALUE_MAGIC_DEFENCE: return of->with_gear.magic_defence;
    case VALUE_EXPERIENCE: return of->experience;
    case VALUE_NEXT_LEVEL: return of->experience_wanted;
    case VALUE_NEXT_TECHNIQUE: return of->points_wanted;
    case VALUE_NEW_POWER: return new_abilities.power;
    case VALUE_NEW_STAMINA: return new_abilities.stamina;
    case VALUE_NEW_SPEED: return new_abilities.speed;
    case VALUE_NEW_MAGIC: return new_abilities.magic;
    case VALUE_NEW_ACCURACY: return new_abilities.accuracy;
    case VALUE_NEW_EVASION: return new_abilities.evasion;
    case VALUE_NEW_MAGIC_DEFENCE: return new_abilities.magic_defence;
    case VALUE_NEW_ATTACK: return new_attack;
    case VALUE_NEW_DEFENCE: return new_defence;
    case VALUE_NEW_HP_MOST: return new_most_hit_points;
    case VALUE_MONEY_SHOWN: return money_shown;
    case VALUE_MONEY: return game.money;
    case VALUE_SLOT_MONEY: return text_slot_money;
    case VALUE_SLOT_SAVES: return text_slot_saves;
    case VALUE_COST: return text_cost;
    case VALUE_COUNT: return text_count;
    case VALUE_PIECES: return text_pieces;
    case VALUE_TRADE_SUM: return text_trade_sum;
    default: return 0;
    }
}

static const u8 *name_of(u8 value)
{
    if (value >= VALUE_WEARER) {
        return text_names[value - VALUE_WEARER];
    }
    return value == VALUE_ENTERED_NAME ? text_entered_name : member_name;
}

static u8 look_of(u8 number)
{
    if (number < TEXT_LOOKS) {
        return text_looks[number];
    }
    return number == LOOK_FEW_HP ? hit_points_look : number == LOOK_NEXT_TECHNIQUE ? next_technique_look : 0;
}

/* ---- the codes ---- */

static void run(Writing *to, const u8 *text);

/*
 * @routine C2:F036 MenuTextName
 * WHAT IT DOES: Code 5: writes a name in a field five letters wide. The row above it stays as it is.
 */
static void MenuTextName(Writing *to, u8 value)
{
    enum { FIELD = NAME_LETTERS - 1 };
    Writing name = { .at = to->at, .line = to->line, .mode = TEXT_ONE_ROW, .left = FIELD };

    run(&name, name_of(value));
    while (name.at < to->at + FIELD) {
        name.at = MenuLetterWrite(name.at, LETTER_BLANK, name.mode);
    }
    to->at += FIELD;
}

/*
 * @routine C2:F0D1 MenuTextNumberBelow
 * WHAT IT DOES: Code 12: writes a number of two digits, or two marks when it is as high as it can be.
 */
static void MenuTextNumberBelow(Writing *to, u8 limit, u8 value)
{
    static const u8 number_limits[] = { 99, 16, 99, 99, 99, 99, 99 };
    enum { MARK = 0x2F, TWO_DIGITS = 2 };
    u32 number = value_of(value);

    if (number < number_limits[limit % COUNT(number_limits)]) {
        to->at = MenuNumberWrite(to->at, number, NUMBER_DIGITS(TWO_DIGITS));
        return;
    }
    for (unsigned n = 0; n < TWO_DIGITS; n++) {
        menu_cells[to->at++] = menu_letter_cell(MARK, letter_look);
    }
}

/*
 * @routine C2:EFBE MenuTextCode
 * @routine C2:EFF4 MenuTextNewLine
 * @routine C2:F005 MenuTextGoTo
 * @routine C2:F011 MenuTextNumber
 * @routine C2:F022 MenuTextInsert
 * @routine C2:F068 MenuTextAttributes
 * @routine C2:F071 MenuTextTile
 * @routine C2:F08D MenuTextBlanks
 * @routine C2:F0A2 MenuTextPalette
 * @routine C2:F0B8 MenuTextMode
 * WHAT IT DOES: Follows a code in a text and gives back what comes behind it (enum MenuTextCodes).
 */
static const u8 *MenuTextCode(Writing *to, const u8 *text)
{
    enum { LINE_ROWS = 2 };
    u8 code = *text++;

    switch (code) {
    case TEXT_NEW_LINE:
        to->line += (to->mode & TEXT_ONE_ROW) != 0 ? MENU_ROW : LINE_ROWS * MENU_ROW;
        to->at = to->line;
        return text;
    case TEXT_GO_TO:
        to->line = (MenuPlace)(menu_base + text[1] * MENU_ROW + text[0]);
        to->at = to->line;
        return text + 2;
    case TEXT_NUMBER:
        to->at = MenuNumberWrite(to->at, value_of(text[0]), text[1]);
        return text + 2;
    case TEXT_INSERT:
        run(to, work_text);
        return text;
    case TEXT_NAME:
        MenuTextName(to, text[0]);
        return text + 1;
    case TEXT_PALETTE:
        letter_look = (letter_look & (u8)~LOOK_PALETTE) | (look_of(text[0]) & LOOK_PALETTE);
        return text + 1;
    case TEXT_SIGN:
        menu_cells[to->at++] = text_sign;
        to->left--;
        return text;
    case TEXT_BLANKS:
        for (unsigned n = 0; n < text[0]; n++) {
            to->at = MenuLetterWrite(to->at, LETTER_BLANK, to->mode);
        }
        return text + 1;
    case TEXT_MODE:
        to->mode = text[0];
        return text + 1;
    case TEXT_LOOK:
        letter_look = text[0];
        return text + 1;
    case TEXT_NUMBER_BELOW:
        MenuTextNumberBelow(to, text[0], text[1]);
        return text + 2;
    default:
        return text;
    }
}

/*
 * @routine C2:EF7E MenuTextRun
 * WHAT IT DOES: Writes letters and follows codes until the text ends or enough letters are written.
 */
static void run(Writing *to, const u8 *text)
{
    while (*text != TEXT_END) {
        if (*text < TEXT_FIRST_LETTER) {
            text = MenuTextCode(to, text);
            continue;
        }
        to->at = MenuLetterWrite(to->at, *text++, to->mode);
        if (--to->left == 0) {
            break;
        }
    }
}

/*
 * @routine C2:EF65 MenuTextWrite
 * WHAT IT DOES: Writes a text on a page. At the end the letters are plain again, on the same page of tiles and before
 * the layers behind them if they were.
 */
MenuPlace MenuTextWrite(MenuPlace at, const u8 *text, u8 how)
{
    Writing to = { .at = at, .line = at, .mode = how & TEXT_ONE_ROW, .left = how & (u8)~TEXT_ONE_ROW };

    run(&to, text);
    letter_look &= LOOK_PAGE | LOOK_IN_FRONT;
    return to.at;
}

/*
 * @routine C2:EF48 MenuCommandText
 * WHAT IT DOES: Writes one of the menus' fixed texts. Window command 6 does it.
 */
void MenuTextShow(u8 number, u8 column, u8 row, u8 how)
{
    (void)MenuTextWrite((MenuPlace)(menu_base + row * MENU_ROW + column), block(&menu_texts, number).at, how);
}
