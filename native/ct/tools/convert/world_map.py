"""world_map.py: the eight world maps: tiles, colours, the maps of both layers, the kinds of ground, the regions, the exits
and other places, and the places' names."""
from convert import cloud_field, pictures, world_1999, world_sky
from convert.scene_quilt import pack_strip
from convert.text import CODES_WITH_OPERAND

RECORDS, WORLDS, RECORD_BYTES, NOTHING = 0xC6FD00, 8, 23, 0x80
# the lists of packed blocks, three bytes for each place, and how many are there
SPRITES, TILES, COLOURS = (0xC6FDF0, 14), (0xC6FE20, 37), (0xC6FEA0, 19)
BIG_TILES, MAPS, LAYER_3, KINDS, REGIONS, PLACES = (0xC6FF00, 6), (0xC6FF20, 8), (0xC6FF40, 6), (0xC6FF80, 7), \
    (0xC6FFA0, 3), (0xC6FFC0, 10)
# those of the tiles that are for layer 3, of four colours
LAYER_3_TILES = (20, 21, 34, 35, 36)
MIST_TILES = 20
ON, TO_PLACE = 0x80, 0x1FF
# the world over the clouds: from this line of layer 1 on there are clouds, from that one on they are not pressed flat
FLOATING, CLOUDS_FROM, CLOUDS_FLAT_FROM, CLOUDS_WIDE = 5, 352, 400, 768
FIXED_COLOURS = 0xC6F5E0
NAMES, NAME_COUNT = 0xC6F400, 112


def unpacked(rom, place_and_count):
    place, count = place_and_count
    return [rom.unpack(at) for at in rom.u24(place, count)]


def words(data):
    return [data[at] | data[at + 1] << 8 for at in range(0, len(data), 2)]


def halves(data):
    """Two numbers a byte, the left one in the upper half."""
    return bytes(half for byte in data for half in (byte >> 4, byte & 15))


def place_name(rom, place):
    """A place's name with its end, 0."""
    at = place
    while True:
        code = rom.u8(at)[0]
        at += 2 if code in CODES_WITH_OPERAND else 1
        if code == 0:
            return rom.bytes(place, at - place)


def maps_of(rom):
    maps = unpacked(rom, MAPS)
    tiles, big, colours = unpacked(rom, TILES), unpacked(rom, BIG_TILES), unpacked(rom, COLOURS)
    looks = []
    for world in (world_1999.OLD, world_1999.NEW):
        record = rom.u8(0xC60000 | rom.u16(RECORDS, WORLDS)[world], RECORD_BYTES)
        looks.append(world_1999.big_tiles(record, tiles, words(big[record[16]]), words(colours[record[10]])))
    maps[world_1999.NEW_MAP] = world_1999.whole_map(maps, looks)
    return maps


def clouds_below(rom, pack):
    """Layer 1 of the world over the clouds for a wide window, in which the clouds do not come again."""
    record = rom.u8(0xC60000 | rom.u16(RECORDS, WORLDS)[FLOATING], RECORD_BYTES)
    colours, big = words(unpacked(rom, COLOURS)[record[10]]), words(unpacked(rom, BIG_TILES)[record[16]])
    blocks, one_map = unpacked(rom, TILES), unpacked(rom, MAPS)[record[17]]
    tiles = b''.join(pictures.tiles(blocks[n], 4)[:8192].ljust(8192, b'\0') if n < len(blocks) else bytes(8192)
                     for n in record[:7])

    def dot(x, y):
        cell = big[one_map[(y >> 4) * 96 + (x >> 4)] * 4 + (y >> 3 & 1) * 2 + (x >> 3 & 1)]
        across, down = 7 - x % 8 if cell & 0x4000 else x % 8, 7 - y % 8 if cell & 0x8000 else y % 8
        return (cell >> 10 & 7) * 16 + tiles[(cell & 0x3FF) * 64 + down * 8 + across]

    art = [[dot(x, y) for x in range(cloud_field.SIDE)] for y in range(64 * 16)]
    rows = [row * (CLOUDS_WIDE // cloud_field.SIDE) for row in art[:CLOUDS_FROM]]
    rows += cloud_field.cloud_field(art[CLOUDS_FROM:], CLOUDS_WIDE, CLOUDS_FLAT_FROM - CLOUDS_FROM,
                                    colours.__getitem__)
    pack_strip(pack, 'world_wide_clouds', rows, rows[-1][0] >> 4, 16)


def build(rom, pack):
    clouds_below(rom, pack)
    pack.blocks('world_tile_blocks', [pictures.tiles(data, 2 if n in LAYER_3_TILES else 4)
                                      for n, data in enumerate(unpacked(rom, TILES))])
    pack.blocks('world_sprite_blocks', [pictures.tiles(data, 4) for data in unpacked(rom, SPRITES)])
    pack.blocks('world_colour_blocks', unpacked(rom, COLOURS))
    pack.numbers('world_fixed_colours', 'u16', rom.u16(FIXED_COLOURS, 3 * 16))
    pack.raw('world_big_tiles', b''.join(pictures.cells(words(data)) for data in unpacked(rom, BIG_TILES)), 2 * 256 * 4 * 6)
    pack.raw('world_maps', b''.join(maps_of(rom)), 2 * 64 * 96)
    pack.raw('world_ground_kinds', b''.join(halves(data) for data in unpacked(rom, KINDS)), 256 * 4)
    pack.raw('world_regions', b''.join(halves(data) for data in unpacked(rom, REGIONS)), 64 * 96)
    layer_3 = [words(data) for data in unpacked(rom, LAYER_3)]
    pack.blocks('world_layer_3_maps', [pictures.cells(cells) for cells in layer_3])
    mist = pictures.tiles(unpacked(rom, TILES)[MIST_TILES], 2)
    pack.blocks('world_long_layer_3_maps', [pictures.cells(world_sky.long_map(n, cells, mist))
                                            for n, cells in enumerate(layer_3)])

    rows, exits, events, marks = [], [], [], []
    records = rom.u16(RECORDS, WORLDS)
    packed_places = rom.u24(*PLACES)
    for world in range(WORLDS):
        record = rom.u8(0xC60000 | records[world], RECORD_BYTES)
        places = rom.unpack(packed_places[record[21]])
        at, counts, firsts = 0, [], (len(exits), len(events), len(marks))
        for size, out in ((7, exits), (3, events), (3, marks)):
            count = places[at]
            at += 1
            counts.append(count)
            for n in range(count):
                x, y, *rest = places[at:at + size]
                if size == 7:
                    name, low, high, to_x, to_y = rest
                    out.append((x >> 7, x & 0x7F, y, name, (low | high << 8) & TO_PLACE, high >> 1, to_x, to_y))
                else:
                    out.append((x >> 7, x & 0x7F, y, rest[0]))
                at += size
        rows.append((*record[0:7], record[8], record[10], record[11], *record[12:21], *counts, *firsts))
    pack.records('world_records', '19B3B3H', rows)
    pack.records('world_exits', '4BH4B', [row[:5] + row[5:] + (0,) for row in exits])
    pack.records('world_events', '4B', events)
    pack.records('world_marks', '4B', marks)
    pack.blocks('world_place_names', [place_name(rom, 0xC60000 | at) for at in rom.u16(NAMES, NAME_COUNT)])
