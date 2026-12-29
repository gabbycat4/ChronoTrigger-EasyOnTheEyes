"""scene_staff.py: the staff roll and the five short pages of names: letters, texts, the stars behind them and the
last words."""
from convert.scene_program import PART, Program, dots, map_cells, words

LETTERS, LETTER_BYTES, PAGE_LETTERS, PAGE_LETTER_BYTES = 0xAE, 0x200, 0x300, 0x36 * 16
STARS, STAR_COLOURS = 0x33, 0x39
LAST_WORDS, LAST_WORDS_MAP, LAST_COLOURS, STANDING = 0x8D, 0xD5, 0xA8, 0xA1A1
MAP_ROWS = 8
ROLLS = (0xAB1A, 0xB099)                # over the stars; the longer one of the ending flight
PAGES, PAGE_NAMES, PAGE_DUTIES = 5, 0x6CAC, 0x6CB6
NAMES_MAP = 0x0400                      # where the pages' names lie in video memory
COLUMNS, FIRST_COLUMN = 32, 8


def widened(data):
    """Tiles of 4 colours."""
    return dots(b''.join(data[at:at + 16] + bytes(16) for at in range(0, len(data) // 16 * 16, 16)), 4)


def roll(program, at):
    """Lines of tiles: a line of text ends with a stroke, the text with a backslash; a 0 and the two bytes after it say
    nothing here."""
    lines, line = [], []
    while True:
        letter = program.u8(at)[0]
        at += 1
        if letter == ord('/'):
            lines.append(([0] * FIRST_COLUMN + line + [0] * COLUMNS)[:COLUMNS])
            line = []
        elif letter == ord('\\'):
            return lines
        elif letter == 0:
            at += 2
        else:
            line.append(0 if letter == ord(' ') else letter - ord('@') & 0xFF)


def page_names(program, at):
    """Tiles at their places: column, line, tile."""
    out = []
    while program.u8(at)[0] != 0xFF:
        place = program.u16(at)[0] - NAMES_MAP
        at += 2
        while program.u8(at)[0] != 0:
            letter = program.u8(at)[0]
            if letter != ord(' '):
                out.append((place % COLUMNS, place // COLUMNS, letter - 0x40 & 0xFF, 0))
            place += 1
            at += 1
        at += 1
    return out


def page_duties(program, at):
    """Small sprites: column, line, tile."""
    out = []
    while program.u8(at)[0] != 0xFF:
        x, y = program.u8(at, 2)
        at += 2
        while program.u8(at)[0] != 0:
            letter = program.u8(at)[0]
            if letter != ord(' '):
                out.append((x, y, letter - 0x21 & 0xFF, 0))
            x += 5
            at += 1
        at += 1
    return out


def lists(pack, name, all_lists):
    starts, rows = [0], []
    for one in all_lists:
        rows += one
        starts.append(len(rows))
    pack.numbers(name + '_starts', 'u16', starts)
    pack.records(name, '4B', rows)


def build(rom, pack):
    program = Program(rom)
    letters = program.piece(LETTERS)
    pack.raw('roll_letters', widened(letters[:LETTER_BYTES]), 64)
    pack.raw('page_letters', widened(letters[PAGE_LETTERS - 0x200:][:PAGE_LETTER_BYTES]), 64)
    pack.raw('star_tiles', dots(program.piece(STARS), 4), 64)
    pack.numbers('star_colours', 'u16', words(program.plain(32, STAR_COLOURS)))
    pack.raw('last_words_tiles', dots(program.piece(LAST_WORDS), 4), 64)
    pack.raw('last_words_map', map_cells(program.piece(LAST_WORDS_MAP)[:2 * COLUMNS * MAP_ROWS]), 6)
    pack.numbers('last_words_colours', 'u16', words(program.plain(32, LAST_COLOURS)))
    pack.records('last_words_parts', PART, program.parts(STANDING, large=True))
    for name, at in zip(('roll_short', 'roll_long'), ROLLS):
        pack.numbers(name, 'u8', sum(roll(program, at), []))
    lists(pack, 'page_names', [page_names(program, at) for at in program.u16(PAGE_NAMES, PAGES)])
    lists(pack, 'page_duties', [page_duties(program, at) for at in program.u16(PAGE_DUTIES, PAGES)])
