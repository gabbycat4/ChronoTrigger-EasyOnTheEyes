"""scene_race.py: the bike race: the bikes from all sides, the road and the land round it, what stands on the
horizon, and the gauges. The console showed the same few dots of the land and of the horizon again and again;
scene_planes.py makes more of them, and for a wide window, which shows much of the horizon at once, scene_quilt.py."""
from convert.pictures import cells
from convert.scene_planes import panorama, world
from convert.scene_program import PART, Program, dots, whole, words
from convert.scene_quilt import lowered, pack_strip, quilt
from convert.scene_race_land import wide_land

BIKES, WHEELS, RIVAL, COLOURS, SPRITES = 0x06, 0x09, 0x0C, 0x0F, 0x12
LAND, LAND_MAPS = 0x15, (0x18, 0x1B)
CITY, SKY, MOUNTAINS, SMALL_TILES, LARGE_TILES = 0x1E, 0x21, 0x24, 0x27, 0x2A
LAND_WIDE, LAND_HIGH, NO_ROAD_FROM, WORLD = 64, 128, 64, 512    # the road is in the upper half alone
PLAIN_SIDE, PLAIN_TRIES = 2, 40

# places of the bikes' pictures as the console laid them out: lines of 64 dots, half of them used
LINE, SIDE = 64, 32
AT_BIKES, AT_SECOND, AT_RIVAL = 0x0A00, 0x3800, 0x8A00
SECOND_WHEELS = ((0, 0x3808), (0, 0x3E08), (1, 0x4408), (2, 0x4C0C), (3, 0x520C))
MIRRORS = ((0x0A00, 0x5A00, 3), (0x2C00, 0x6C00, 2), (0x3800, 0x7800, 3), (0x8A00, 0xAE00, 4))  # pictures of 24 lines
RIVAL_SIDE, MOST_LINES = 24, 28
PLAYER_PICTURES, PLAYER_SIZES, RIVAL_PICTURES, WAYS = 0x528B, 0x52EB, 0x51B1, 8

STRIP, LONG = 32, 256                   # cells: a layer's map, and what is made of it
CITY_ROWS, MOUNTAIN_ROWS, SKY_ROWS, CLOUD_ROWS = (1, 2), (0, 1, 2), 12, 5
PLAIN_COLUMNS = 6                       # the sky's lower rows come round after so many or fewer
BLOCK = 16                              # cells: a row of the tiles that figures are made of
CITY_FITS, MOUNTAINS_FIT, CLOUDS_FIT = 170, 170, 215
# for a wide window, in dots: what would be known again, and how far apart it is at least: the dome and the round tower,
# the large and the small rays of light
CITY_SELDOM, SKY_SELDOM = ((44, 66, 330), (90, 100, 170)), ((0, 46, 760), (82, 98, 310))
SKY_MOVES, SKY_STAYS = 26, 44           # the sky's lines above the first can lie lower, those from the second on not

LARGE, SMALL, BOOSTS, MARKERS = 0x5395, 0x53AE, (0x5385, 0x5389), (0x5391, 0x538D)
STEER, EQUAL_DIGITS, EQUAL_DIGITS_COUNT = (0x4319, 0x4329), 0x4772, 11


# ---- bikes ----

def bike_lines(program):
    """All pictures of the bikes with their second wheels, a place a dot. Those that were made by turning others
    about are left out: `picture` turns them."""
    room = bytearray(0x10000)
    bikes, wheels, rival = program.piece(BIKES), program.piece(WHEELS), program.piece(RIVAL)
    room[AT_BIKES:AT_BIKES + len(bikes)] = bikes
    room[AT_SECOND:AT_SECOND + len(bikes)] = bikes
    room[AT_RIVAL:AT_RIVAL + len(rival)] = rival
    for tile, to in SECOND_WHEELS:
        for line in range(8):
            room[to + LINE * line:to + LINE * line + 8] = wheels[64 * tile + 8 * line:64 * tile + 8 * line + 8]
    return room


def picture(room, place, lines, wide):
    """One of them as a square of SIDE dots, in its middle."""
    mirrored = False
    for source, copy, count in MIRRORS:
        if copy <= place < copy + count * 24 * LINE:
            place, mirrored = place - copy + source, True
    rows = []
    for line in range(SIDE):
        row = room[place + LINE * line:][:wide] if line < lines else bytes(wide)
        beside = bytes((SIDE - wide) // 2)
        rows.append(beside + bytes(row[::-1] if mirrored else row) + beside)
    return rows


def sheet(pictures):
    """Squares of SIDE dots as tiles, BLOCK in a row."""
    a_row = BLOCK * 8 // SIDE
    out = b''
    for first in range(0, len(pictures), a_row):
        these = pictures[first:first + a_row]
        these += [[bytes(SIDE)] * SIDE] * (a_row - len(these))
        out += block([b''.join(one[line] for one in these) for line in range(SIDE)])
    return out


def block(rows):
    """Rows of dots, as many as a row of tiles has, as tiles."""
    return b''.join(rows[top + line][column:column + 8] for top in range(0, len(rows), 8)
                    for column in range(0, len(rows[0]), 8) for line in range(8))


def bikes(program, pack):
    room, pictures = bike_lines(program), []
    sizes = program.u16(PLAYER_SIZES, WAYS)
    for name, places, wide in (('player', program.u16(PLAYER_PICTURES, 6 * WAYS), SIDE),
                               ('rival', program.u16(RIVAL_PICTURES, 2 * WAYS), RIVAL_SIDE)):
        which = []
        for number, place in enumerate(places):
            lines = 24 if name == 'rival' else -(-sizes[number % WAYS] // LINE)
            one = picture(room, place, lines, wide)
            if one not in pictures:
                pictures.append(one)
            which.append(pictures.index(one))
        pack.numbers('race_%s_pictures' % name, 'u8', which)
    pack.raw('race_bike_tiles', sheet(pictures), 64)


# ---- the horizon ----

def strip(cells_, rows, tiles, palette):
    """A layer's rows of cells as rows of dots, each the number of its colour, 0 for none."""
    out = []
    for row in rows:
        for line in range(8):
            here = []
            for cell in cells_[STRIP * row:STRIP * row + STRIP]:
                at = 64 * (cell & 0x3FF) + 8 * (7 - line if cell & 0x8000 else line)
                eight = tiles[at:at + 8]
                first = (cell >> 10 & 7) * palette
                here += [first + dot if dot else 0 for dot in (eight[::-1] if cell & 0x4000 else eight)]
            out.append(here)
    return out


def longer(rows, colours, most):
    """A strip that is LONG cells long, by the numbers of the cells' columns in the old one."""
    def edge(column):
        return [colours[row[column]] if row[column] else None for row in rows]
    return list(range(STRIP)) + panorama([(edge(8 * n), edge(8 * n + 7)) for n in range(STRIP)], LONG, most)[STRIP:]


def horizon(program, pack, colours):
    small, large = program.piece(SMALL_TILES), program.piece(LARGE_TILES)
    tiles = dots(whole(small + bytes(BLOCK * 32 - len(small)) + large, 32), 4)
    few = dots(b''.join(small[at:at + 16] + bytes(16) for at in range(0, len(small), 16)), 4)

    city = strip(words(program.piece(CITY)), CITY_ROWS, tiles, 16)
    order = longer(city, colours, CITY_FITS)
    city = [bytes(dot for n in order for dot in row[8 * n:8 * n + 8]) for row in city]
    pack.raw('race_city_tiles', b''.join(block([row[at:at + 8 * BLOCK] for row in city])
                                         for at in range(0, 8 * LONG, 8 * BLOCK)), 64)

    mountains = words(program.piece(MOUNTAINS))
    order = longer(strip(mountains, MOUNTAIN_ROWS, few, 4), colours, MOUNTAINS_FIT)
    pack.raw('race_mountain_tiles', few, 64)
    pack.raw('race_mountains', cells([mountains[STRIP * row + n] for row in MOUNTAIN_ROWS for n in order]), 6)

    sky = words(program.piece(SKY))
    order = longer(strip(sky, range(CLOUD_ROWS), tiles, 16), colours, CLOUDS_FIT)
    pack.raw('race_sky_tiles', tiles, 64)
    pack.raw('race_sky', cells([sky[STRIP * row + (order[n] if row < CLOUD_ROWS else n % PLAIN_COLUMNS)]
                                for row in range(SKY_ROWS) for n in range(LONG)]), 6)


def wide_horizon(program, pack, colours):
    small, large = program.piece(SMALL_TILES), program.piece(LARGE_TILES)
    tiles = dots(whole(small + bytes(BLOCK * 32 - len(small)) + large, 32), 4)
    few = dots(b''.join(small[at:at + 16] + bytes(16) for at in range(0, len(small), 16)), 4)
    wide, long = 8 * STRIP // 2, 8 * LONG

    def colour_of(dot):
        return colours[dot] if dot else None

    city = quilt(lowered(strip(words(program.piece(CITY)), CITY_ROWS, tiles, 16)), wide, colour_of, long, 12, (16, 40),
                 (0, 0, 1, 2, 3), CITY_SELDOM, plainly=30)
    city = [bytes(row) for row in city]
    pack.raw('race_wide_city_tiles', b''.join(block([row[at:at + 8 * BLOCK] for row in city])
                                              for at in range(0, long, 8 * BLOCK)), 64)

    mountains = strip(words(program.piece(MOUNTAINS)), MOUNTAIN_ROWS, few, 4)
    pack_strip(pack, 'race_wide_mountains',
               quilt(lowered(mountains), wide // 2, colour_of, long, 16, (12, 40), range(9), plainly=10), 0, 4)

    sky = strip(words(program.piece(SKY)), range(SKY_ROWS), tiles, 16)

    def at_height(x, height):
        """The clouds lie lower, what is between them and the light below is pressed together."""
        out = []
        for y in range(len(sky)):
            if y < SKY_MOVES + height:
                y = max(y - height, 0)
            elif y < SKY_STAYS:
                y = SKY_MOVES + (y - SKY_MOVES - height) * (SKY_STAYS - SKY_MOVES) // (SKY_STAYS - SKY_MOVES - height)
            out.append(sky[y][x])
        return out

    pack_strip(pack, 'race_wide_sky', quilt(at_height, wide, colour_of, long, 8, (8, 46), range(0, 10, 2), SKY_SELDOM,
                                            plainly=40), 0, 256)


def build(rom, pack):
    program = Program(rom)
    colours = words(program.piece(COLOURS))
    pack.numbers('race_colours', 'u16', colours)
    pack.raw('race_land_tiles', program.piece(LAND), 64)
    land = b''.join(program.piece(one)[:LAND_WIDE * LAND_HIGH // 2] for one in LAND_MAPS)
    pack.numbers('race_land', 'u8',
                 world(land, LAND_WIDE, LAND_HIGH, NO_ROAD_FROM, WORLD, WORLD, PLAIN_SIDE, PLAIN_TRIES))
    cells, tiles = wide_land(land, program.piece(LAND), WORLD)
    pack.numbers('race_wide_land', 'u16', cells)
    pack.raw('race_wide_land_tiles', tiles, 64)
    horizon(program, pack, colours)
    wide_horizon(program, pack, colours)
    bikes(program, pack)
    pack.raw('race_sprite_tiles', dots(program.piece(SPRITES), 4), 64)
    pack.records('race_large_parts', PART, program.parts(LARGE, large=True))
    pack.records('race_small_parts', PART, program.parts(SMALL))
    pack.records('race_boosts', PART, [program.part(place) for place in BOOSTS])
    pack.records('race_markers', PART, [program.part(place) for place in MARKERS])
    pack.numbers('race_steer_buttons', 'u16', [button for place in STEER for button in program.u16(place, WAYS)])
    pack.numbers('race_equal_digits', 'u16', program.u16(EQUAL_DIGITS, EQUAL_DIGITS_COUNT))
