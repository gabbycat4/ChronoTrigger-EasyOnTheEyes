"""field_places.py: the places of the game (src/data/field_places_tables.h): a record for each, the layouts their maps are laid
out by, the sets of map tiles, the sheets of dots, the colours, the exits and the chests.
"""
import struct

from .pictures import cells, tiles


PLACES, NOTHING = 512, 0xFF
TILE_SETS, OVER_SETS, SHEETS, LAYOUTS = 64, 32, 224, 201
SHEET_TILES = 128


def drift(setting):
    """A step in 16ths of a dot from four bits: a power of two in the lower three, the way in the fourth."""
    power = setting & 7
    step = 1 << power - 1 if power else 0
    return -step if setting & 8 else step


def ground(shape, first, second):
    """A MapGround (src/data/field_places_tables.h) from the three bytes of a tile."""
    push = (0, 8, 16, 32)[first >> 2 & 3]
    return struct.pack('<12B', shape, first & 3, push, first >> 4 & 1, first >> 6 & 1, first >> 7, second & 3, second >> 2 & 1,
                       second >> 3 & 3, second >> 5 & 1, second >> 6 & 1, second >> 7)


class Layouts:
    def __init__(self):
        self.rows, self.tiles, self.ground = [], [], []
        self.kinds = {}

    def add(self, data):
        """A layout: six bytes of settings, the numbers of the layers' tiles row by row, and three bytes for each tile of
        layer 1's size, with run lengths."""
        sizes, switches, drift_2, drift_3, screens, mixing = data[:6]
        size = [((sizes >> n & 3) + 1) * 16 for n in (0, 2, 4, 6)] + [((switches >> n & 3) + 1) * 16 for n in (0, 2)]
        at, there = 6, bool(switches & 0x80)
        low = []
        for layer in range(3):
            count = size[layer * 2] * size[layer * 2 + 1] if layer < 2 or there else 0
            low.append(data[at:at + count])
            at += count
        tiles_of = size[0] * size[1]
        properties = []
        while len(properties) < tiles_of and at < len(data):
            run, three = 1, data[at:at + 3]
            at += 3
            if three[0] & 0x80:
                run = data[at] or 256
                at += 1
            properties += [(three[0] & 0x7F, three[1], three[2])] * run
        # Five layouts end a few tiles too early: those are closed to all.
        properties = (properties + [(0, 0, 0)] * tiles_of)[:tiles_of]
        starts = []
        for layer in range(3):
            starts.append(len(self.tiles))
            wide = size[layer * 2]
            for n, tile in enumerate(low[layer]):
                # Layers 1 and 2 have a ninth bit of their numbers with the ground.
                more = properties[n // wide * size[0] + n % wide][0] >> layer & 1 if layer < 2 else 0
                self.tiles.append(tile | more << 8)
        ground_first = len(self.ground)
        for extra, one, two in properties:
            kind = ground(extra >> 2, one, two)
            self.ground.append(self.kinds.setdefault(kind, len(self.kinds)))
        moves = (drift(drift_2), drift(drift_2 >> 4), drift(drift_3), drift(drift_3 >> 4))
        self.rows.append((*starts, ground_first, *size, there, bool(switches & 0x10), bool(switches & 0x20),
                          bool(switches & 0x40), *moves, screens & 7 | (screens & 8) << 1,
                          screens >> 4 & 7 | screens >> 3 & 0x10, mixing))


def build(rom, pack):
    records = [rom.bytes(0xF60000 + n * 14, 14) for n in range(PLACES)]

    # ---- the records ----
    rows = []
    for record in records:
        left, top, right, bottom = record[10:14]
        rows.append((record[0], record[1], record[2], record[3], struct.unpack_from('<H', record, 4)[0],
                     struct.unpack_from('<H', record, 8)[0], left & 0x7F, right, top, bottom, left >> 7))
    pack.records('place_records', '4B2H5Bx', rows)

    # ---- the layouts ----
    used = {row[4] for row in rows}
    layouts = Layouts()
    empty = bytes([0, 0, 0, 0, 0x03, 0]) + bytes(512) + bytes([0x80, 0, 0, 0])
    for number, place in enumerate(rom.u24(0xF61E00, LAYOUTS)):
        layouts.add(rom.unpack(place) if number in used else empty)
    pack.records('place_layouts', '4I10B4b3B3x', layouts.rows)
    pack.numbers('layout_tiles', 'u16', layouts.tiles)
    pack.numbers('layout_ground', 'u16', layouts.ground)
    pack.raw('ground_kinds', b''.join(layouts.kinds), 12)

    # ---- map tiles: four cells each, upper left, upper right, lower left, lower right ----
    def tile_sets(at, count, numbers, words):
        sets = []
        for number, place in enumerate(rom.u24(at, count)):
            data = rom.unpack(place) if number in numbers else b''
            sets.append(cells(struct.unpack('<%dH' % (len(data) // 2), data)))
            assert len(data) in (0, words * 2)
        return sets

    ground_sets = {row[1] for row in rows} - {NOTHING}
    over_sets = {row[2] for row in rows} - {NOTHING}
    pack.blocks('place_tile_sets', tile_sets(0xF62100, TILE_SETS, ground_sets, 512 * 4))
    pack.blocks('place_over_sets', tile_sets(0xF621C0, OVER_SETS, over_sets, 256 * 4))

    # ---- sheets of dots ----
    places = rom.u24(0xF62220, SHEETS)
    chosen = [rom.u8(0xF61C00 + n * 8, 8) for n in range(TILE_SETS)]
    pack.raw('ground_sheet_sets', bytes(sheet for row in chosen for sheet in row), 8)
    of_ground = {sheet for number in ground_sets for sheet in chosen[number]} - {NOTHING}

    def sheets(numbers, planes):
        out = []
        for number, place in enumerate(places):
            data = rom.unpack(place) if number in numbers else b''
            out.append(tiles(data + bytes(-len(data) % (planes * 8)), planes))
        return out

    pack.blocks('ground_sheets', sheets(of_ground, 4))
    pack.blocks('over_sheets', sheets(over_sets, 2))

    # ---- colours: 1 to 15 of the palettes 1 to 7 ----
    count = max(row[3] for row in rows if row[3] != NOTHING) + 1
    pack.raw('place_colours', rom.bytes(0xF624C0, count * 210), 210)

    # ---- exits: the place's, seven bytes each ----
    starts = rom.u16(0xE50000, PLACES + 1)
    exits = []
    for start, end in zip(starts, starts[1:]):
        block = b''
        for at in range(start, end, 7):
            column, row, size, low, facing, to_column, to_row = rom.u8(0xE50000 + at, 7)
            block += struct.pack('<4BH4B', column, row, (size & 0x7F) + 1, size >> 7, low | (facing & 1) << 8,
                                 to_column, to_row, facing >> 1 & 0x0F | facing & 0x80, 0)
        exits.append(block)
    pack.blocks('place_exits', exits)

    # ---- chests, four bytes each. A list whose first position is 0 stands for that of another place ----
    starts = rom.u16(0xF5F000, PLACES + 1)
    first = starts[0]
    chests = []
    for number in range(PLACES):
        start, end = starts[number], starts[number + 1]
        while start < end and rom.u16(0xF50000 + start)[0] == 0:
            other = rom.u16(0xF50002 + start)[0]
            start, end = starts[other], starts[other + 1]
        block = b''
        for at in range(start, end, 4):
            position, holds = rom.u16(0xF50000 + at, 2)
            if holds & 0x8000:
                kind, what = 1, (holds & 0x7FFF) * 2
            elif holds & 0x4000:
                kind, what = 2, 0
            else:
                kind, what = 0, holds & 0x1FF
            block += struct.pack('<4B2H', position & 0xFF, position >> 8, kind, 0, what, (at - first) // 4)
        chests.append(block)
    pack.blocks('place_chests', chests)
