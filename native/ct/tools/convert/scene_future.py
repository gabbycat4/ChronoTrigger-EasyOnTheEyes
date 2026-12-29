"""scene_future.py: the planet of the future that was refused: its picture, the colours it goes through, lights and
words."""
from convert.scene_program import PART, Program, dots, map_cells, whole, words

LETTERS, LIGHTS, TILES, MAP = 0x63, 0x5D, 0xCF, 0xB1
COLOURS, GOALS, LETTER_COLOURS = 0x54, (0x57, 0x5A), 0x60
LIGHT_PART, TEXT, TEXT_ENDS = 0x6640, 0x6644, 0x40


def build(rom, pack):
    program = Program(rom)
    letters = program.piece(LETTERS)                   # of 4 colours, widened with empty planes
    pack.raw('scene_letter_pictures',
             dots(b''.join(letters[at:at + 16] + bytes(16) for at in range(0, len(letters), 16)), 4), 64)
    pack.raw('future_light_tiles', dots(whole(program.piece(LIGHTS), 32), 4), 64)
    pack.raw('future_tiles', dots(program.piece(TILES), 8), 64)
    pack.raw('future_map', map_cells(program.piece(MAP)), 6)
    pack.numbers('future_colours', 'u16', words(program.piece(COLOURS)))
    pack.numbers('future_goals', 'u16', words(program.piece(GOALS[0])) + words(program.piece(GOALS[1])))
    pack.numbers('future_letter_colours', 'u16', words(program.piece(LETTER_COLOURS)))
    pack.records('future_light', PART, [program.part(LIGHT_PART)])
    text, at = [], TEXT
    while not text or text[-1] != TEXT_ENDS:
        text += program.u8(at)
        at += 1
    pack.numbers('future_text', 'u8', text)
