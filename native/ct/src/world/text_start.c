/* The start of a text and its steps, for all windows of text: the field's, the world's, the menus' and the battle's.
   Each step draws some letters. */
#include "world/text.h"

/* Where letters begin, in dots. */
enum { MARGIN_WINDOW = 8 };

/*
 * @routine C2:57DF TextStart
 * WHAT IT DOES: Begins a text: finds it in its list and sets the state so that the next step draws the first letter.
 * HOW: Letters start 8 dots in, or at the very edge where there is one line only or the first line has no margin.
 */
void TextStart(TextWriter *writer, const BlockSet *texts, u16 number)
{
    writer->texts = texts;
    writer->number = number;
    writer->at = 0;
    writer->dots = writer->margin == TEXT_MARGIN_WINDOW ? MARGIN_WINDOW : 0;
    writer->stop = TEXT_BEGINS;
    writer->pause = 0;
    writer->letters_in_line = 0;
    writer->inserts_used = 0;
    writer->word_letters = 0;
    writer->word_at = 0;
}

/*
 * @routine C2:5823 TextStep
 * @routine C2:58BE TextDrawLetter
 * WHAT IT DOES: One step of a text: draws as many letters as it was asked for, or up to the next stop.
 * HOW: What stopped the text last is dealt with first; it can be over. Then the reader goes on where it was, in a word
 * that the text has put in or in the text itself. Codes are not counted.
 */
void TextStep(TextWriter *writer)
{
    if (!TextResume(writer)) {
        return;
    }
    for (u8 left = writer->letters_a_step; left != 0; left--) {
        if (!TextReadOn(writer)) {
            return;
        }
        TextDrawLetter(writer, TextNextLetter(writer));
    }
    writer->stop = TEXT_STEP_DONE;
}

/*
 * @routine C2:589D TextNewLineAt
 * WHAT IT DOES: The text goes on at the start of a new line.
 * HOW: Where there is one line only, letters start 8 dots further left.
 */
static void TextNewLineAt(TextWriter *writer, u16 margin)
{
    writer->dots = writer->margin == TEXT_MARGIN_NONE ? margin - MARGIN_WINDOW : margin;
    writer->letters_in_line = 0;
}

/*
 * @routine C2:584A TextResume
 * @routine C2:5897 TextNewLine
 * @routine C2:589B TextNewLineIndented
 * WHAT IT DOES: Deals with what stopped the text at the last step: a new line or a new page begins at its margin, a
 * text that is over stays so, and everything else goes on where it stopped.
 */
bool TextResume(TextWriter *writer)
{
    switch (writer->stop) {
    case TEXT_OVER:
        return false;
    case TEXT_LINE_ENDS:
    case TEXT_LINE_WAITS:
    case TEXT_PAGE_ENDS:
    case TEXT_PAGE_WAITS:
        TextNewLineAt(writer, MARGIN_WINDOW);
        return true;
    case TEXT_LINE_ENDS_INDENTED:
    case TEXT_LINE_WAITS_INDENTED:
    case TEXT_PAGE_ENDS_INDENTED:
    case TEXT_PAGE_WAITS_INDENTED:
        TextNewLineAt(writer, 20);
        return true;
    default:
        return true;
    }
}
