/* Reading a text: letters, common words written as one byte, and codes. A code can stop the step, or put a word, a name
   or a number in, whose letters are then drawn before the text goes on. */
#include "data/text_tables.h"
#include "world/text.h"

/* The codes, beside those that TextStop names. */
enum {
    CODE_LETTER_256 = 1,                /* the next byte is a letter of the second 256 */
    CODE_LETTER_512 = 2,                /* or of the third */
    CODE_NUMBER_8 = 13,
    CODE_NUMBER_16 = 14,
    CODE_NUMBER_24 = 15,
    CODE_EXTRA = 18,
    CODE_FIRST_WORD = 33
};

static u8 next_byte(TextWriter *writer)
{
    Bytes text = block(writer->texts, writer->number);

    return writer->at < text.size ? text.at[writer->at++] : TEXT_OVER;
}

/* The word that is written next is this one letter. */
static void say_letter(TextWriter *writer, u16 letter)
{
    writer->word[0] = letter;
    writer->word_letters = 1;
    writer->word_at = 0;
}

/*
 * @routine C2:5953 TextCodeNumber8
 * @routine C2:5985 TextCodeNumber16
 * @routine C2:59C8 TextCodeNumber24
 * WHAT IT DOES: Puts the next of the text's numbers into it, as large as the code says.
 */
static void say_number(TextWriter *writer, u8 code)
{
    static const u32 largest[] = { 0xFF, 0xFFFF, 0xFFFFFF };
    u8 which = writer->inserts_used++ % TEXT_INSERTS;

    TextSayNumber(writer, writer->inserts[which] & largest[code - CODE_NUMBER_8]);
}

/*
 * @routine C2:58B2 TextReadNext
 * @routine C2:58D0 TextWordOrCode
 * @routine C2:5945 TextCodePause
 * @routine C2:594F TextCodeStop
 * @routine C2:5B06 WorldTextSayWideLetter
 * WHAT IT DOES: Reads on until there is a letter to draw, and says whether there is one: false when a code stops the
 * step, which is then the reason in writer->stop.
 * HOW: The upper values of a byte are letters, those from 33 on common words, and the rest codes. A name can have no
 * letter at all; then the text goes on behind it.
 */
bool TextReadOn(TextWriter *writer)
{
    while (writer->word_at >= writer->word_letters) {
        u8 code = next_byte(writer);

        if (code >= 0xA0) {
            say_letter(writer, code);
        } else if (code >= CODE_FIRST_WORD) {
            Bytes word = block(&text_common_words, code - CODE_FIRST_WORD);

            TextSayWord(writer, word.at, word.size, TEXT_WORD_MOST);
        } else if (code == CODE_LETTER_256 || code == CODE_LETTER_512) {
            say_letter(writer, (u16)(code << 8 | next_byte(writer)));
        } else if (code == TEXT_PAUSE) {
            writer->pause = next_byte(writer);
            writer->stop = code;
            return false;
        } else if (code <= TEXT_PAGE_WAITS_INDENTED) {
            writer->stop = code;
            return false;
        } else if (code <= CODE_NUMBER_24) {
            say_number(writer, code);
        } else if (code == CODE_EXTRA) {
            u8 extra = next_byte(writer);

            TextExtraCode(writer, extra);
        } else {
            TextPutIn(writer, code);
        }
    }
    return true;
}
