"""shell.py: what the program round the game shows of it (src/data/shell_tables.h): the touch controls' pictures and
the letters of a lock, and the names that the game itself gives. The controls' windows and words are
drawn with what the pause screen has (pause.py).

A picture is cut to its dots, with the place of its first dot from the point it stands on, a palette and a byte a dot.
They are all here together because the controls are over every part of the game at once and may not wait for one to load
its art.
"""
import struct

from convert.pictures import tiles
from convert.text import glyphs


TILE = 64                               # bytes of a tile, a dot each
MEMBERS, FACES = 7, 8                   # the last face is the Epoch's
ERAS = 8

# Animations of the seven, by their lists (figure_movements_table).
RUNNING = 6
DANCES = (0x1B, 0x15, 0x1A, 0x09)       # what the buttons X, Y, L and R do in the dance of old, by its script
TENT, TENT_DEEDS = 0x1B2, (4, 3, 6, 5)  # Norstein Bekkler's: which function of a member's object has the pose for the
                                        # left arm, the right one, the laugh and the start
SET_POSE = 0xAC
UP, DOWN, LEFT, RIGHT = 0, 1, 2, 3


def signed(byte):
    return byte - 256 if byte > 127 else byte


def picture(dots, colours):
    """One block: wide, high, the first dot from the point it stands on, the 16 colours, the dots; `dots` is
    {(x, y): colour}. An even number of bytes, so that the next one's colours stand well."""
    left, top = min(x for x, _ in dots), min(y for _, y in dots)
    wide, high = max(x for x, _ in dots) + 1 - left, max(y for _, y in dots) + 1 - top
    rows = bytearray(wide * high)
    for (x, y), dot in dots.items():
        rows[(y - top) * wide + x - left] = dot
    return struct.pack('<BBbb16H', wide, high, left, top, *colours) + bytes(rows) + bytes(wide * high & 1)


def put(dots, x, y, tile, hflip=False, vflip=False):
    for i, dot in enumerate(tile):
        if dot:
            across, down = i % 8, i // 8
            dots[x + (7 - across if hflip else across), y + (7 - down if vflip else down)] = dot


def tile_of(sheet, n):
    return sheet[n * TILE:n * TILE + TILE]


# ---- the menus' ----

def menu_sprite(rom, place):
    """Two tiles by two, whose colours are the last four of a palette."""
    sheet = tiles(rom.bytes(place, 0x40) + rom.bytes(place + 0x40, 0x40), 4)
    dots = {}
    for part in range(4):
        put(dots, part % 2 * 8, part // 2 * 8, bytes(dot & 3 for dot in tile_of(sheet, part)))
    return picture(dots, rom.u16(0xFF9DF0 + 2 * 12, 4) + [0] * 12)


def choice(rom, number):
    """The lit picture of one of the main menu's six choices, by the row it stands in there."""
    icons = tiles(rom.bytes(0xFFDBE4, 0x95 * 24), 3)
    dots = {}
    for part in range(4):
        put(dots, part % 2 * 8, part // 2 * 8, tile_of(icons, 64 + part // 2 * 12 + 2 * number + part % 2))
    return picture(dots, rom.u16(0xFFCC24 + 16 * number, 8) + [0] * 8)


def face(rom, number):
    """Six tiles by six. That of the Epoch lies apart."""
    first = 0xFF0000 + number * 36 * 32 if number < MEMBERS else 0xFFEB88
    sheet = tiles(rom.bytes(first, 36 * 32), 4)
    dots = {(x, y): sheet[(y // 8 * 6 + x // 8) * TILE + y % 8 * 8 + x % 8] for y in range(48) for x in range(48)}
    return picture(dots, rom.u16(0xFF0000 + rom.u16(0xFFCE78, FACES)[number], 16))


# ---- figures ----

class Figure:
    """A body of the field's: its tiles, poses, animations and colours, by the record of its looks."""

    def __init__(self, rom, record, packed):
        self.rom = rom
        art, layouts, colours, moves, size = rom.u8(record, 5)
        place = rom.u24(0xE42000 + 3 * art)[0]
        self.art = rom.unpack(place) if packed else rom.bytes(place, 0x10000 - (place & 0xFFFF))
        self.layouts = rom.u24(0xE42300 + 3 * layouts)[0]
        self.sprites = (4, 8, 12)[size & 3]
        self.colours = [0] + rom.u16(0xE40000 + 24 * colours, 12) + [0, 0, 0x7FFF]
        first, end = rom.u16(0xE42600 + 2 * moves, 2)
        self.moves, self.way_bytes = rom.u8(0xE40000 + first, end - first), (end - first) // 4

    def animation(self, way, number):
        """Its poses up to the end of the list."""
        at = way * self.way_bytes + number * 4
        return self.moves[at:self.moves.index(0xFF, at)]

    def pose(self, number):
        """Sprites of two tiles by two: the upper halves of four, then their lower ones; behind all their places."""
        at = self.layouts + number * self.sprites * 10
        words, places = self.rom.u16(at, self.sprites * 4), self.rom.u8(at + self.sprites * 8, self.sprites * 2)
        dots = {}
        for sprite in range(self.sprites):
            for part in range(4):
                word = words[sprite // 4 * 16 + part // 2 * 8 + sprite % 4 * 2 + part % 2]
                art = self.art[(word & 0x3FF) * 32:(word & 0x3FF) * 32 + 32]
                if len(art) == 32:
                    put(dots, signed(places[sprite * 2]) + part % 2 * 8, signed(places[sprite * 2 + 1]) + part // 2 * 8,
                        tiles(art, 4), bool(word & 0x4000))
        return picture(dots, self.colours)


def member_pictures(rom, number, tent):
    """As enum MemberPicture has them."""
    figure = Figure(rom, 0xE4F000 + 5 * number, False)
    run = figure.animation(RIGHT, RUNNING)
    run = run if len(run) == 4 else [run[0], run[1], run[3], run[4]]
    poses = [figure.animation(DOWN, 0)[0]] + run
    for dance in DANCES:
        steps = figure.animation(DOWN, dance)
        poses += [steps[0], steps[1 % len(steps)]]
    return [figure.pose(pose) for pose in poses + tent]


def tent_poses(rom, number):
    """The poses that the clone of a member takes when it is told to, by the place's script: its objects 1 to 7."""
    script = event_script(rom, TENT)
    poses = []
    for deed in TENT_DEEDS:
        at = struct.unpack_from('<H', script, (number + 1) * 32 + deed * 2)[0]
        if script[at] != SET_POSE:
            raise ValueError('object %d of the tent has no pose' % (number + 1))
        poses.append(script[at + 1])
    return poses


def event_script(rom, place):
    """Behind the number of its objects."""
    number = rom.u16(0xF60008 + 14 * place)[0]
    return rom.unpack(rom.u24(0xFCF9F0 + 3 * number)[0])[1:]


# ---- a chest ----

CHEST_PLACE, CHEST_SHUT = 0x2F, 0x1E0   # a wooden one, and the number of its tile on the map


def chest(rom):
    """A map's tile of 16 dots: four small ones out of the place's sheets, which lie from tile 256 on."""
    FIRST_TILE, SHEET = 0x100, 0x1000
    record = rom.u8(0xF60000 + 14 * CHEST_PLACE, 4)
    sheets = bytearray(6 * SHEET)
    for part, number in enumerate(rom.u8(0xF61C00 + 8 * record[1], 6)):
        if number != 0xFF:
            data = block(rom, 0xF62220, number)[:SHEET]
            sheets[part * SHEET:part * SHEET + len(data)] = data
    words = struct.unpack_from('<4H', block(rom, 0xF62100, record[1]), CHEST_SHUT * 8)
    palettes = {word >> 10 & 7 for word in words}
    if len(palettes) != 1:
        raise ValueError('the chest has more than one palette')
    dots = {}
    for part, word in enumerate(words):
        at = ((word & 0x3FF) - FIRST_TILE) * 32
        put(dots, part % 2 * 8, part // 2 * 8, tiles(sheets[at:at + 32], 4), bool(word & 0x4000), bool(word & 0x8000))
    return picture(dots, [0] + rom.u16(0xF624C0 + 210 * record[3] + 30 * (palettes.pop() - 1), 15))


# ---- the worlds ----

def block(rom, table, number):
    return rom.unpack(rom.u24(table + 3 * number)[0])


def world_record(rom, world):
    return rom.u8(0xC60000 + rom.u16(0xC6FD00 + 2 * world)[0], 24)


def world_colours(rom, world):
    return struct.unpack('<256H', block(rom, 0xC6FEA0, world_record(rom, world)[10]))


class Craft:
    """The Epoch and the Dactyls: the pictures that a script of the world's objects shows."""
    KEPT = 0xC800                       # where the tiles lie that such a script fetches one after the other

    def __init__(self, rom, world, palette):
        self.rom = rom
        self.kept = block(rom, 0xC6FDF0, 1)
        self.sheet = bytearray(0x4000)
        for part, number in enumerate(world_record(rom, world)[12:16]):
            if number < 0x80:
                self.sheet[part * 0x1000:(part + 1) * 0x1000] = block(rom, 0xC6FDF0, number)[:0x1000]
        self.colours = world_colours(rom, world)[128 + 16 * palette:144 + 16 * palette]

    def frames(self, script, count):
        """The first pictures of a script, without the one on the craft's back, who sits in the leader's own tiles."""
        SHOW, SEND, BACK = 4, 6, 3
        RIDER = 0x100
        rom, at, out = self.rom, rom_place(self.rom, script), []
        rides = script in DACTYL_SCRIPTS
        while len(out) < count:
            command = rom.u8(at)[0]
            if command == SHOW:
                place = 0xC30000 | rom.u16(at + 1)[0]
                dots = {}
                for part in reversed(range(rom.u8(place)[0])):
                    x, y, word = struct.unpack('<bbH', rom.bytes(place + 1 + 4 * part, 4))
                    if not (rides and word & 0x1FF == RIDER):
                        self.part(dots, x, y, word)
                out.append(picture(dots, self.colours))
                at += 4
            elif command == SEND:
                source, target, size = rom.u16(at + 2, 3)
                self.sheet[target * 2:target * 2 + size] = self.kept[source - self.KEPT:source - self.KEPT + size]
                at += 8
            elif command == BACK:
                at += signed(rom.u8(at + 1)[0])
            else:
                raise ValueError('a craft has no command %d' % command)
        return out

    def part(self, dots, x, y, word):
        hflip, vflip = bool(word & 0x4000), bool(word & 0x8000)
        for part in range(4):
            tile = (word & 0x1FF) + part % 2 + part // 2 * 16
            put(dots, x + (part % 2 ^ hflip) * 8, y + (part // 2 ^ vflip) * 8,
                tiles(self.sheet[tile * 32:tile * 32 + 32], 4), hflip, vflip)


def rom_place(rom, script):
    return 0xC30000 | rom.u16(0xC3E000 + 2 * script)[0]


EPOCH_STANDS, EPOCH_FLIES = 0x18, 28
DACTYL_STANDS, DACTYL_FLIES = 0x24, 37
DACTYL_SCRIPTS = (DACTYL_STANDS, DACTYL_FLIES)
DACTYLS_WORLD = 3


def era_map(rom, world):
    """The whole world, 96 by 64 blocks of 16 dots, each dot of the picture the light of three blocks by three."""
    BLOCKS_WIDE, BLOCKS_HIGH, SIZE, ONE_LAYER = 96, 64, 3, 5
    record = world_record(rom, world)
    sheet = bytearray(0x8000)
    for part, number in enumerate(record[:7]):
        if number < 0x80:
            data = block(rom, 0xC6FE20, number)
            sheet[part * 0x1000:part * 0x1000 + len(data)] = data
    sheet, colours = tiles(sheet, 4), world_colours(rom, world)
    big = struct.unpack('<2048H', block(rom, 0xC6FF00, record[16]))
    maps, seen = block(rom, 0xC6FF20, record[17]), {}

    def block_dots(layer, number):
        """Each dot's colour, None where it is clear."""
        out = []
        for word in big[layer * 1024 + number * 4:layer * 1024 + number * 4 + 4]:
            palette = (word >> 10 & 7) * 16
            out += [colours[palette + dot] if dot else None for dot in tile_of(sheet, word & 0x3FF)]
        return out

    def light(at):
        """The three parts of the colour of one block, summed."""
        pair = maps[at], maps[BLOCKS_WIDE * BLOCKS_HIGH + at]
        if pair not in seen:
            lower = block_dots(0, pair[0])
            upper = block_dots(1, pair[1]) if world != ONE_LAYER else lower
            dots = [over if over is not None else under if under is not None else colours[0]
                    for over, under in zip(upper, lower)]
            seen[pair] = [sum(dot >> shift & 31 for dot in dots) for shift in (0, 5, 10)]
        return seen[pair]

    out = []
    for y in range(BLOCKS_HIGH // SIZE):
        for x in range(BLOCKS_WIDE // SIZE):
            parts = [light((y * SIZE + j) * BLOCKS_WIDE + x * SIZE + i) for j in range(SIZE) for i in range(SIZE)]
            out.append(sum(sum(part[k] for part in parts) // (256 * SIZE * SIZE) << 5 * k for k in range(3)))
    return out


def build(rom, pack):
    names = event_script(rom, 0)
    at = names.index(bytes((0x4E, 0x23, 0x2C, 0x7E, 0x32, 0x00))) + 6     # the command that writes them all
    pack.raw('first_names', names[at:at + 48], 6)
    dots, count = glyphs(rom)
    first = [(0xA0 + ord(letter) - ord('A'))
             for letter, number in (('A', 241), ('B', 242), ('L', 244), ('R', 245), ('X', 125), ('Y', 243))]
    size = len(dots) // count
    pack.raw('lock_letters', b''.join(dots[n * size:n * size + size] for n in first), size)
    epoch, dactyls = Craft(rom, 0, 0), Craft(rom, DACTYLS_WORLD, 4)
    pictures = [menu_sprite(rom, 0xFF9CF0), menu_sprite(rom, 0xFF9D70), choice(rom, 4), choice(rom, 5), chest(rom)]
    light = Figure(rom, 0xE4F023 + 5 * 0x79, True)
    pictures += [light.pose(pose) for pose in light.animation(DOWN, 0)]
    pictures += epoch.frames(EPOCH_STANDS, 1) + epoch.frames(EPOCH_FLIES, 2)
    pictures += dactyls.frames(DACTYL_STANDS, 1) + dactyls.frames(DACTYL_FLIES, 4)
    pictures += [face(rom, number) for number in range(FACES)]
    for number in range(MEMBERS):
        pictures += member_pictures(rom, number, tent_poses(rom, number))
    pack.blocks('touch_pictures', pictures)
    pack.numbers('era_map_pictures', 'u16', [colour for world in range(ERAS) for colour in era_map(rom, world)])
