"""scene_program.py: the scenes' program, a packed piece of the cartridge that holds their scripts, sprite lists and
small tables, and the packed pieces of art beside it. For the scenes' parts (scene_core.py and its like); no part
itself.

"""
import struct

from convert.pictures import cells, tiles

PROGRAM = 0xC31313
PIECES = 0xFE0000                       # 73 places of packed pieces, 3 bytes each
START = 0x3000


def signed(byte):
    return byte - 0x100 if byte & 0x80 else byte


class Program:
    def __init__(self, rom):
        self.rom = rom
        self.data = rom.unpack(PROGRAM)

    def _offset(self, place):
        return place - START

    def u8(self, place, count=1):
        at = self._offset(place)
        return list(self.data[at:at + count])

    def s8(self, place, count=1):
        return [signed(byte) for byte in self.u8(place, count)]

    def u16(self, place, count=1):
        at = self._offset(place)
        return list(struct.unpack('<%dH' % count, self.data[at:at + 2 * count]))

    def s16(self, place, count=1):
        at = self._offset(place)
        return list(struct.unpack('<%dh' % count, self.data[at:at + 2 * count]))

    def piece_place(self, piece):
        """Where a piece lies, by its place in the table as the program gives it: three for each."""
        return self.rom.u24(PIECES + piece)[0]

    def piece(self, piece):
        """A packed piece unpacked."""
        return self.rom.unpack(self.piece_place(piece))

    def plain(self, size, piece):
        """A piece that is not packed."""
        return self.rom.bytes(self.piece_place(piece), size)

    # ---- lists of sprites ----

    def parts(self, place, across='u8', down='u8', clipped=False, large=False):
        """A list: a count, one more than its parts, then for each its tile, looks, column and line. Rows of struct
        ScenePart."""
        count = self.u8(place)[0] - 1
        return [self.part(place + 1 + 4 * n, across, down, clipped, large) for n in range(count)]

    def part(self, place, across='u8', down='u8', clipped=False, large=False):
        tile, looks, x, y = self.u8(place, 4)
        if clipped:                     # the bit for the size is taken from the priority's
            large = bool(looks & 0x10)
            looks &= ~0x10
        return (signed(x) if across == 's8' else x, signed(y) if down == 's8' else y, tile | (looks & 1) << 8,
                looks >> 1 & 7, looks >> 4 & 3, looks >> 6 & 1, looks >> 7, large, 0)


PART = 'hhH6B'


def part_lists(pack, name, lists):
    """Lists of parts one behind the other, and where each begins, with the end of the last."""
    starts, rows = [0], []
    for one in lists:
        rows += one
        starts.append(len(rows))
    pack.numbers(name + '_starts', 'u16', starts)
    pack.records(name, PART, rows)


def dots(data, planes):
    """Tiles of 4 or 8 planes as a byte a dot."""
    if planes == 4:
        return tiles(data, 4)
    low, out = [], []
    for tile in range(0, len(data) // 64 * 64, 64):
        low.append(tiles(data[tile:tile + 32], 4))
        out.append(tiles(data[tile + 32:tile + 64], 4))
    return b''.join(bytes(a | b << 4 for a, b in zip(one, two)) for one, two in zip(low, out))


def whole(data, size):
    """As much of a piece as makes whole elements."""
    return data[:len(data) // size * size]


def words(data):
    data = whole(data, 2)
    return list(struct.unpack('<%dH' % (len(data) // 2), data))


def map_cells(data):
    return cells(words(data))
