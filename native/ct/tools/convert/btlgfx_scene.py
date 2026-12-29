"""btlgfx_scene.py: the living background of the last battle (src/data/btlgfx_scene_tables.h). Its sheets of tiles are
among the places' own: ground_sheets of field_places.py. With them goes what a wide picture shows beside the pictures
(last_battle_eras.py)."""
import functools
import struct

from . import field_sides, last_battle_eras
from .pictures import cells


PICTURES, SET_COLOURS, SETS, WAVE_LINES = 5, 14, 9, 32


def wide_pictures(rom, words, sheets, colours):
    """Each picture's map with its sides, and the tiles of these."""
    places = field_sides.Maps(rom)

    @functools.lru_cache(None)
    def layer_of(place, layer):
        side, rows = field_sides.whole_layer(places, place, layer)
        return [[side.colours[dot] if dot else None for dot in row] for row in rows]

    for era, picture in enumerate(words):
        art = bytearray(1024 * 64)
        for n, sheet in enumerate(sheets[era * 4:era * 4 + 4]):
            if sheet != 0xFF:
                tiles = places.sheets[0][sheet][:128 * 64]
                art[(256 + n * 128) * 64:(256 + n * 128) * 64 + len(tiles)] = tiles
        own = [struct.unpack('<48H', colours[era])[n:n + 16] for n in range(0, 48, 16)]
        yield last_battle_eras.wide_picture(era, list(struct.iter_unpack('<H4B', cells(picture))), art, own, layer_of)


def build(rom, pack):
    sheets = rom.bytes(0xD1ECDB, PICTURES * 4)
    pack.raw('scene_pictures', sheets, 4)
    maps = [rom.unpack(place) for place in rom.u24(0xD0E000, PICTURES)]
    words = [[data[at] | data[at + 1] << 8 for at in range(0, 0x800, 2)] for data in maps]
    colours = [rom.bytes(0xD0FA00 + first, 0x60) for first in rom.u16(0xD1ECCF, PICTURES)]
    pack.raw('last_battle_maps', b''.join(cells(picture) for picture in words), 32 * 32 * 6)
    wide = list(wide_pictures(rom, words, sheets, colours))
    pack.raw('scene_wide_maps', b''.join(struct.pack('<H4B', *cell) for picture, _ in wide for cell in picture),
             last_battle_eras.CELLS * last_battle_eras.WIDE * 6)
    pack.blocks('scene_side_art', [art for _, art in wide])
    pack.raw('scene_colours', b''.join(colours), 0x60)
    pack.raw('scene_other_colours', rom.bytes(0xD0FD00, 0x60), 0x20)
    pack.raw('scene_colour_sets', b''.join(rom.bytes(0xD0FBE2 + first, SET_COLOURS * 2)
                                           for first in rom.u16(0xD1E9EF, SETS)),
             SET_COLOURS * 2)
    pack.raw('scene_starts', rom.bytes(0xD1EA21, 3 * SET_COLOURS), SET_COLOURS)
    waves = rom.s16(0xCEE08E, WAVE_LINES * 2)
    pack.records('scene_waves', '2b', list(zip(waves[::2], waves[1::2])))
