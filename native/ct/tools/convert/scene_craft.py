"""scene_craft.py: the flight under the ground: the glowing rock, the craft's inside and outside, its sparks and its
turns."""
from convert.pictures import cells
from convert.scene_planes import wider
from convert.scene_program import PART, Program, dots, part_lists, whole, words

ROCK, ROCK_MAP, COLOURS, FAR_COLOURS = 0x66, 0x69, 0x6C, 0x6F
CABIN, CABIN_LOOKS, SIDE, TURNS = 0x72, 0x75, 0x78, 0x7B
BACKDROP = 0x6F69                       # it stands in the program's own instructions
ROCK_SIDE, SIDE_SIZE = 64, 64
CABIN_ROWS, HALF_ROW, CABIN_FIRST = 7, 16, 0x90
METER, METER_ROWS, METER_COLUMN, METER_COLUMNS = (0xB7, 0xC7), (2, 3), 22, 3     # not the mirror of the one at the left
SPARK_TILES, GLOWS, SPARKS, SPARK_COUNT = 0x80E1, 4, 0x80E9, 8
LISTS = (0x8109, 0x8122, 0x819B)        # sparks, the cabin's upper part, its lower one
MOTION = 0x84F8


def cabin(looks):
    """The cabin's lower part: rows of tiles to the middle and back again."""
    rows = []
    for row in range(CABIN_ROWS):
        there = [CABIN_FIRST + 16 * row + column for column in range(HALF_ROW)]
        line = there + there[::-1]
        if row in METER_ROWS:
            first = METER[row - METER_ROWS[0]]
            line[METER_COLUMN:METER_COLUMN + METER_COLUMNS] = [first + n for n in range(METER_COLUMNS)]
        rows += [tile | look << 8 for tile, look in zip(line, looks[32 * row:32 * row + 32])]
    return rows


def side_tiles(picture):
    """The craft from the side: lines of 64 dots, as tiles in rows of eight."""
    out = b''
    for top in range(0, len(picture), 8 * SIDE_SIZE):
        for column in range(0, SIDE_SIZE, 8):
            first = top + column
            out += b''.join(picture[first + line * SIDE_SIZE:first + line * SIDE_SIZE + 8] for line in range(8))
    return out


def motion(program):
    """How long each picture of the craft's turns shows and which it is; and the pictures, each once."""
    at, steps, places = MOTION, [], []
    while program.u8(at)[0] != 0:
        place = program.u16(at + 1)[0]
        if place not in places:
            places.append(place)
        steps += [program.u8(at)[0], places.index(place)]
        at += 3
    return steps, [program.parts(place, 's8', 's8', clipped=True) for place in places]


def build(rom, pack):
    program = Program(rom)
    pack.raw('craft_rock_tiles', program.piece(ROCK), 64)
    pack.numbers('craft_rock_map', 'u8', wider(program.piece(ROCK_MAP), ROCK_SIDE, 2, 4, 40))
    colours = [BACKDROP] + [0] * 15 + words(program.piece(COLOURS))
    pack.numbers('craft_colours', 'u16', colours + colours[0x50:0x70] + words(program.plain(32, FAR_COLOURS)))
    pack.raw('craft_cabin_tiles', dots(whole(program.piece(CABIN), 32), 4), 64)
    pack.raw('craft_cabin_map', cells(cabin(program.piece(CABIN_LOOKS))), 6)
    pack.raw('craft_side_tiles', side_tiles(program.piece(SIDE)), 64)
    pack.raw('craft_turn_tiles', dots(whole(program.piece(TURNS), 32), 4), 64)
    glows = [program.part(SPARK_TILES + 2 * n, clipped=True) for n in range(GLOWS)]     # tiles and looks alone
    pack.records('craft_glows', PART, [(0, 0) + glow[2:] for glow in glows])
    pack.records('craft_sparks', PART,
                 [program.part(SPARKS + 4 * n, 's8', 's8', clipped=True) for n in range(SPARK_COUNT)])
    part_lists(pack, 'craft_parts', [program.parts(place, 's8', 's8', clipped=True) for place in LISTS])
    steps, lists = motion(program)
    pack.numbers('craft_motion', 'u8', steps)
    part_lists(pack, 'craft_turns', lists)
