"""field_moving.py: what moves by itself in a place (src/data/field_moving_tables.h): tiles that go through eight pictures, and
runs of colours that turn or go through pictures of their own.
"""
import struct

from .pictures import tiles


SETS, TILE_SLOTS, COLOUR_SLOTS = 64, 12, 6
STEPS = 8
NO_TILES = 0x80
PICTURES = 0x6000                               # where the two sheets lay unpacked, 0x1000 bytes apart
GROUND_TILES = 0x1000                           # the word of video memory that the ground's tile 0 would have
IN_ORDER, BY_LIST = 1, 8
COLOUR_SETS = 88


def build(rom, pack):
    records = [rom.bytes(0xF60000 + n * 14, 14) for n in range(512)]

    # ---- the pictures' two sheets for each tile set: the second lies over the first's latter half ----
    used = {record[1] for record in records} - {0xFF}
    places = rom.u24(0xF62220, 224)
    sheets = []
    for number in range(SETS):
        room = bytearray(0x2000)
        for part, sheet in enumerate(rom.u8(0xF61C00 + number * 8 + 6, 2)):
            if number in used and sheet != 0xFF:
                data = rom.unpack(places[sheet])
                room[part * 0x1000:part * 0x1000 + len(data)] = data
        sheets.append(tiles(bytes(room[:0x2000]), 4) if any(room) else b'')
    pack.blocks('moving_tile_sheets', sheets)

    # ---- the tiles ----
    rows = []
    starts = rom.u16(0xFDF290, SETS)
    for number in range(SETS):
        at = 0xFDF310 + starts[number]
        for _ in range(TILE_SLOTS):
            pictures = rom.u8(at)[0]
            at += 1
            if number not in used or pictures == NO_TILES:
                rows.append((0xFFFF,) + (0,) * (2 * STEPS))
                continue
            word = rom.u16(at)[0]
            times = rom.u8(at + 2, pictures)
            shown = rom.u16(at + 2 + pictures, pictures)
            at += 2 + pictures * 3
            again = STEPS // pictures
            rows.append((word - GROUND_TILES >> 4, *([time << 2 for time in times] * again),
                         *([address - PICTURES >> 5 for address in shown] * again)))
    pack.raw('place_moving_tiles', b''.join(struct.pack('<17H', *row) for row in rows), TILE_SLOTS * 34)

    # ---- the colours ----
    rows, pictures, lists = [], [], []
    starts = rom.u16(0xFDF9C7, COLOUR_SETS)
    for number in range(COLOUR_SETS):
        at = 0xFDFA77 + starts[number]
        for _ in range(COLOUR_SLOTS):
            kind, first, count, frames = rom.u8(at, 4)
            if kind < 0x10:
                at += 1
                rows.append((0,) * 7)
                continue
            at += 4
            steps, kind = (kind & 15) + 1, kind >> 4
            shown, order = 0, 0
            if kind in (IN_ORDER, BY_LIST):
                source, needed = 0xF60000 | rom.u16(at)[0], steps
                at += 3
                if kind == BY_LIST:
                    listed = rom.u8(at, steps)
                    at += steps
                    order, needed = len(lists), max(listed) + 1
                    lists += listed
                shown = len(pictures)
                pictures += rom.u16(source, needed * count)
            rows.append((kind, steps, first, count, frames, shown, order))
    pack.raw('place_moving_colours', b''.join(struct.pack('<5Bx2H', *row) for row in rows), COLOUR_SLOTS * 10)
    pack.numbers('moving_colour_pictures', 'u16', pictures)
    pack.numbers('moving_colour_lists', 'u8', lists)
