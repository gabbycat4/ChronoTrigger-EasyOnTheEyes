"""pause.py: the pause screen's data (src/data/pause_tables.h): what the menus' windows, letters, hand and small faces
are made of, and the names of the chapters and eras that a saved game is shown with. It is a part of its own, so that
the pause screen asks nothing of the menus.
"""
import struct

from convert.pictures import tiles
from convert.text import common_words, text

DESIGNS, WINDOW_TILES = 8, 20
CHARACTERS, FACE_TILES = 7, 4
CHAPTERS, ERAS, PLACES = 26, 8, 512
NAME_LETTERS = 24
NO_LETTER = 0xFFFF


def letters(rom):
    """The menus' small letters by their code, from 0x20 up. Sixteen of them lie elsewhere."""
    data = bytearray(rom.bytes(0xFF8E60, 0xE00))
    data[0x100:0x200] = rom.bytes(0xFFC9FC, 0x100)
    return tiles(bytes(data), 2)


def letter_colours(rom):
    """Sets of four, by PauseColour: the letters of a menu, those of a choice that is not in force, the large letters,
    and what the settings screen says a setting stands at."""
    return b''.join(rom.bytes(place, 8) for place in (0xFF9C68, 0xFF9C70, 0xFF9C78, 0xFFCBB4))


def window_shades(rom):
    """The sixteen steps of a window's height as grey that is added to its colours, or taken away. Each is two
    registers: whether to take away, and how much."""
    return [-(word >> 8 & 31) if word & 0x80 else word >> 8 & 31 for word in rom.u16(0xC28771, 16)]


def hand(rom):
    """Its four tiles, and its four colours, which are the last of the sprites' first sixteen. Only two planes count:
    the menus make the other two of them (MenuFillUpperPlanes)."""
    sheet = tiles(rom.bytes(0xFF9CF0, 0x40) + rom.bytes(0xFF9D30, 0x40), 4)
    return bytes(dot & 3 for dot in sheet), rom.u16(0xFF9DF0 + 12 * 2, 4)


def faces(rom):
    first = rom.u8(0xC2D4B4, CHARACTERS)
    sheet = tiles(rom.bytes(0xFFE55C, CHARACTERS * FACE_TILES * 32), 4)
    return b''.join(sheet[(at - 0xE0) * 64:(at - 0xE0 + FACE_TILES) * 64] for at in first)


def spelt(rom, words, place):
    """A text as numbers of the large letters (text_glyphs), the common words in it written out."""
    out, data, at = [], text(rom, place), 0
    first_letter = 0xA0

    def add(of):
        i = 0
        while i < len(of):
            if of[i] in (1, 2):
                out.append(of[i] << 8 | of[i + 1])
                i += 1
            else:
                out.append(of[i])
            i += 1

    while data[at] != 0:
        code = data[at]
        if code >= first_letter:
            add(data[at:at + 1])
        elif code in (1, 2):
            add(data[at:at + 2])
            at += 1
        elif code >= 0x21:
            add(words[code - 0x21])
        elif code == 0x12 and data[at + 1] >= 8:
            add(words[data[at + 1] - 8 + 31])
            at += 1
        else:
            raise ValueError('a name with the code %d in it' % code)
        at += 1
    if len(out) > NAME_LETTERS:
        raise ValueError('a name of %d letters' % len(out))
    return out + [NO_LETTER] * (NAME_LETTERS - len(out))


def names(rom, words, place, count):
    return b''.join(struct.pack('<%dH' % NAME_LETTERS, *spelt(rom, words, 0xFF0000 | at))
                    for at in rom.u16(place, count))


def place_eras(rom):
    """The era of each place: half a byte for one, the lower half first."""
    return [byte >> shift & 15 for byte in rom.u8(0xFFD296, PLACES // 2) for shift in (0, 4)]


def build(rom, pack):
    pack.raw('pause_letters', letters(rom), 64)
    pack.raw('pause_letter_colours', letter_colours(rom), 8)
    pack.raw('pause_window_tiles', tiles(rom.bytes(0xFF9E10, DESIGNS * WINDOW_TILES * 32), 4), WINDOW_TILES * 64)
    pack.raw('pause_window_colours', rom.bytes(0xFFB210, DESIGNS * 16), 16)
    pack.numbers('pause_window_pattern', 'u8', rom.u8(0xC2EEF5, 16))
    pack.numbers('pause_window_shades', 's8', window_shades(rom))
    hand_tiles, hand_colours = hand(rom)
    pack.raw('pause_hand', hand_tiles, 64)
    pack.numbers('pause_hand_colours', 'u16', hand_colours)
    pack.raw('pause_faces', faces(rom), FACE_TILES * 64)
    pack.raw('pause_face_colours', rom.bytes(0xFFCC84, CHARACTERS * 32), 32)

    words = common_words(rom)
    pack.raw('pause_chapters', names(rom, words, 0xFFD03E, CHAPTERS), NAME_LETTERS * 2)
    pack.numbers('pause_chapter_starts', 'u8', rom.u8(0xFFD024, CHAPTERS))
    pack.raw('pause_eras', names(rom, words, 0xFFD396, ERAS), NAME_LETTERS * 2)
    pack.numbers('pause_place_eras', 'u8', place_eras(rom))
