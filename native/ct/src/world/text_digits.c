/* Numbers for the texts, as decimal digits. */
#include "world/text.h"

/*
 * @routine C2:59FC TextDigitsStart
 * @routine C2:5D56 WorldTextTrimEight
 * @routine C2:5D91 WorldTextTrimFive
 * @routine C2:5DAD WorldTextTrimThree
 * @routine C2:615E WorldTextDigitsOfByte
 * @routine C2:6180 WorldTextDigitsOfWord
 * @routine C2:61BD WorldTextDigitsOfLong
 * WHAT IT DOES: A number is written next, without zeros before it. A number 0 is one digit.
 */
void TextSayNumber(TextWriter *writer, u32 number)
{
    const u16 digit_0 = 0xD4;        /* its letter; the others follow */
    u8 digits = 1;

    for (u32 rest = number / 10; rest != 0; rest /= 10) {
        digits++;
    }
    writer->word_letters = digits;
    writer->word_at = 0;
    for (u8 at = digits; at != 0; at--) {
        writer->word[at - 1] = (u16)(digit_0 + number % 10);
        number /= 10;
    }
}
