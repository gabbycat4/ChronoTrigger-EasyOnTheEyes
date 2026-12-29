/* The text codes that put something in the place of a letter: names, and words of the second part of the common ones.
   */
#include "data/text_tables.h"
#include "system/game.h"
#include "world/text.h"

enum { GIVEN_NAME_LETTERS = NAME_LETTERS - 1 };

/* The next of the numbers that whoever started the text left for it. */
static u8 next_insert(TextWriter *writer)
{
    return (u8)writer->inserts[writer->inserts_used++ % TEXT_INSERTS];
}

/*
 * @routine C2:5A8E WorldTextSayTechnique
 * WHAT IT DOES: Writes the name of the technique whose number is the next of the text's.
 * HOW: The sign that some names have before them is no letter and is left out.
 */
static void say_technique(TextWriter *writer)
{
    u8 technique = next_insert(writer);
    const u8 *name;

    if (technique >= TECHNIQUE_NAMES) {
        return;
    }
    name = technique_names[technique];
    if (name[0] == NAME_PICTURE) {
        TextSayName(writer, name + 1, NAME_END, NAME_ROW - 1);
    } else {
        TextSayName(writer, name, NAME_END, 11);
    }
}

/*
 * @routine C2:5AD0 WorldTextSayEnemy
 * WHAT IT DOES: Writes the name of the enemy whose number is the next of the text's, with the blanks at its end.
 */
static void say_enemy(TextWriter *writer)
{
    u8 enemy = next_insert(writer);

    if (enemy < ENEMY_NAMES) {
        TextSayWord(writer, enemy_names[enemy], 11, 11);
    }
}

/*
 * @routine C2:5A4C WorldTextExtraCode
 * WHAT IT DOES: Text code 18: the byte after it is either another code, for the name of a technique or an enemy, or a
 * word of the second part of the common ones.
 */
void TextExtraCode(TextWriter *writer, u8 code)
{
    enum { SAY_TECHNIQUE, SAY_ENEMY, FIRST_WORD = 8, WORDS_BEFORE = 31 };

    if (code == SAY_TECHNIQUE) {
        say_technique(writer);
    } else if (code == SAY_ENEMY) {
        say_enemy(writer);
    } else if (code >= FIRST_WORD && (u32)(code - FIRST_WORD + WORDS_BEFORE) < text_common_words.count) {
        Bytes word = block(&text_common_words, code - FIRST_WORD + WORDS_BEFORE);

        TextSayWord(writer, word.at, word.size, TEXT_WORD_MOST);
    }
}

/*
 * @routine C2:5B56 WorldTextSaySecondNickname
 * WHAT IT DOES: Text code 30: the other name of the second character. It is a name of five letters that is always the
 * same.
 */
static void say_second_nickname(TextWriter *writer)
{
    TextSayWord(writer, text_second_nickname, SECOND_NICKNAME_LETTERS, SECOND_NICKNAME_LETTERS);
}

/*
 * @routine C2:5A26 WorldTextSayNumberedMember
 * @routine C2:5B15 WorldTextSayCharacter
 * @routine C2:5B3B WorldTextSayFirstNickname
 * @routine C2:5B70 WorldTextSayPartyMember
 * @routine C2:5B9B WorldTextSayItem
 * @routine C2:5BD6 WorldTextSayCraft
 * WHAT IT DOES: The text codes that name somebody or something: the character whose number is the next of the text's
 * (17), one of the seven (19 to 25), the first as a friend says it (26), whoever stands first, second or third in the
 * party (27 to 29), the second by her other name (30), the item an event has chosen (31), and the Epoch (32).
 * HOW: Where nobody stands in the party nothing is written.
 */
void TextPutIn(TextWriter *writer, u8 code)
{
    enum {
        CODE_NUMBERED = 17, CODE_FIRST_CHARACTER = 19, CODE_LAST_CHARACTER = 25, CODE_FIRST_NICKNAME = 26,
        CODE_MEMBER = 27,
        CODE_LAST_MEMBER = 29, CODE_SECOND_NICKNAME = 30, CODE_ITEM = 31, CODE_EPOCH = 32
    };
    u8 character;

    if (code == CODE_NUMBERED) {
        character = next_insert(writer);
        if (character < CHARACTERS) {
            TextSayGivenName(writer, character, GIVEN_NAME_LETTERS);
        }
    } else if (code >= CODE_FIRST_CHARACTER && code <= CODE_LAST_CHARACTER) {
        TextSayGivenName(writer, code - CODE_FIRST_CHARACTER, GIVEN_NAME_LETTERS);
    } else if (code == CODE_FIRST_NICKNAME) {
        TextSayGivenName(writer, CRONO, GIVEN_NAME_LETTERS);
    } else if (code >= CODE_MEMBER && code <= CODE_LAST_MEMBER) {
        if (member_there(code - CODE_MEMBER)) {
            TextSayGivenName(writer, game.march[code - CODE_MEMBER], GIVEN_NAME_LETTERS);
        }
    } else if (code == CODE_SECOND_NICKNAME) {
        say_second_nickname(writer);
    } else if (code == CODE_ITEM) {
        if (writer->item < ITEM_NAMES) {
            TextSayName(writer, item_names[writer->item] + 1, NAME_END, 10);
        }
    } else if (code == CODE_EPOCH) {
        TextSayGivenName(writer, EPOCH, GIVEN_NAME_LETTERS);
    }
}
