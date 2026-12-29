"""text.py: the text program's data (src/data/text_tables.h): the letters as dots with their widths, the common words, and the
names that a text can put in.

For every part that has texts for the program:

    pack.blocks('help_texts', texts(rom, 0xCC2EB1, 120))

A text is kept as the cartridge has it, codes and all, cut off behind its end code.
"""

GLYPH_ROWS, GLYPH_COLUMNS = 12, 12

# The codes with a byte behind them: the letters with numbers from 256 and from 512 up, a pause's length, and the second part of
# the common words.
CODES_WITH_OPERAND = (1, 2, 3, 0x12)


def text(rom, place):
    """One text, with its end code."""
    at = place
    while True:
        code = rom.u8(at)[0]
        at += 2 if code in CODES_WITH_OPERAND else 1
        if code == 0:
            return rom.bytes(place, at - place)


def texts(rom, place, count=None):
    """The texts of a list of 16-bit places in the list's own bank. Without a count: as many as there is room for before the
    first of them."""
    bank = place & 0xFF0000
    if count is None:
        count, first = 0, 0x10000
        while (place & 0xFFFF) + count * 2 < first:
            first = min(first, rom.u16(place + count * 2)[0])
            count += 1
    return [text(rom, bank | at) for at in rom.u16(place, count)]


def glyphs(rom):
    """Each letter as 12 rows of 12 dots, 0 to 3. The font is in two parts, the left 8 dots of every letter and the right 4,
    where two letters share a byte. A row is two bytes, one for each bit of the dots."""
    count = 256
    wide = rom.bytes(0xFF2060, count * 24)
    narrow = rom.bytes(0xFF3860, count * 12)
    out = bytearray()
    for glyph in range(count):
        for row in range(GLYPH_ROWS):
            planes = []
            for plane in range(2):
                left = wide[glyph * 24 + row * 2 + plane]
                right = narrow[(glyph >> 1) * 24 + row * 2 + plane]
                planes.append(left << 4 | (right & 15 if glyph & 1 else right >> 4))
            for dot in range(GLYPH_COLUMNS - 1, -1, -1):
                out.append((planes[0] >> dot & 1) | (planes[1] >> dot & 1) << 1)
    return bytes(out), count


def widths(rom, count):
    """How far the pen goes on. The table begins with letter 0xA0; those before
    it are empty and in no text."""
    return [0] * 0xA0 + rom.u8(0xC260E6, 96)


def common_words(rom):
    """The words that a text has as one code: their letters, without the number of letters before them."""
    place = 0xDEFA00
    bank, words, first, n = place & 0xFF0000, [], 0x10000, 0
    while (place & 0xFFFF) + n * 2 < first:
        at = rom.u16(place + n * 2)[0]
        first = min(first, at)
        letters, at = rom.u8(bank | at)[0], (bank | at) + 1
        end = at
        for _ in range(letters):
            end += 2 if rom.u8(end)[0] in (1, 2) else 1
        words.append(rom.bytes(at, end - at))
        n += 1
    return words


def build(rom, pack):
    dots, count = glyphs(rom)
    pack.raw('text_glyphs', dots, GLYPH_ROWS * GLYPH_COLUMNS)
    pack.numbers('text_glyph_widths', 'u8', widths(rom, count))
    pack.blocks('text_common_words', common_words(rom))
    # A name of an item begins with its picture. Those that are shorter end with 0xEF.
    pack.raw('item_names', rom.bytes(0xCC0B5E, 242 * 11), 11)
    pack.raw('technique_names', rom.bytes(0xCC15C4, 117 * 11), 11)
    pack.raw('enemy_names', rom.bytes(0xCC6500, 251 * 11), 11)
    pack.raw('text_second_nickname', rom.bytes(0xC26146, 5))
