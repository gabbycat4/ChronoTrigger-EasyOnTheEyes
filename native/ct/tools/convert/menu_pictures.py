"""menu_pictures.py: the menus' tiles and colours (src/data/menu_pictures_tables.h).

The cartridge has the letters and signs with four colours and other pictures with eight. When the menus opened, their
planes were spread, doubled and filled in the work RAM, a piece at a time, and each piece was sent off before the next
was made in the same place. That is done here in the same order, so that every tile is the one the screens expect
under its number.
"""
from .pictures import tiles


BANK = 0xFF0000
LAYER_TILES, FRONT_TILES, SPRITE_TILES = 1024, 256, 512


class Work:
    """The work RAM the tiles were made in, and the picture's memory."""

    def __init__(self, rom):
        self.rom = rom
        self.ram = bytearray(0x10000)
        self.layer = bytearray(LAYER_TILES * 32)
        self.front = bytearray(FRONT_TILES * 16)
        self.sprites = bytearray(SPRITE_TILES * 32)

    def load(self, to, place, size):
        self.ram[to:to + size] = self.rom.bytes(BANK | place, size)

    def copy(self, to, start, size):
        self.ram[to:to + size] = bytes(self.ram[start:start + size])

    def fill(self, at, count, planes):
        """The dots of the first planes together in the planes named: they move to other colours of the sixteen."""
        for tile in range(at, at + count * 32, 32):
            for line in range(tile, tile + 16, 2):
                dots = self.ram[line] | self.ram[line + 1]
                if planes == (3,):
                    dots |= self.ram[line + 16]
                for plane in (2, 3):
                    if plane in planes:
                        self.ram[line + 14 + (plane & 1) + 2] = dots
                if planes == (2,):
                    self.ram[line + 17] = 0

    def send(self, to, at, start, size):
        to[at:at + size] = self.ram[start:start + size]


def shared_tiles(rom):
    work = Work(rom)
    ram = work.ram
    # The letters, for the layer in front as they are, and spread to sixteen colours for the others.
    work.load(0x5000, 0x8E60, 0x0E00)
    work.load(0x5100, 0xC9FC, 0x0100)
    for n in range(0xF0):
        work.copy(0x3000 + n * 32, 0x4F00 + n * 16, 16)
    work.fill(0x33E0, 1, (2,))
    for at in range(0x4880, 0x49C0, 32):
        work.fill(at, 1, (2,))
    work.send(work.layer, 0, 0x2E00, 0x2000)
    work.send(work.front, 0, 0x4E00, 0x1000)
    # Pictures of eight colours, some of them in the upper half of sixteen.
    work.load(0x4E00, 0xD5E4, 0x0600)
    at, place = 0x5400, 0xDBE4
    for n in range(0x95):
        data = rom.bytes(BANK | place + n * 24, 24)
        ram[at + n * 32:at + n * 32 + 32] = data[:16] + b''.join(bytes((line, 0)) for line in data[16:])
    work.fill(at, 8, (3,))
    work.copy(0x2E00, 0x4E00, 0x12A0)
    work.send(work.layer, 0x100 * 32, 0x2E00, 0x1300)
    # The windows' designs, 20 tiles each. The faces between, which had to share this room, are menu_face_tiles.
    work.load(0x2E00, 0x9E10, 0x1400)
    work.copy(0x4200, 0x5F00, 0x01A0)
    work.fill(0x2E00, 0xA4, (3,))
    work.send(work.layer, 0x300 * 32, 0x2E00, 0x2000)
    work.layer[0x1E0 * 32:0x1E0 * 32 + 0x380] = rom.bytes(BANK | 0xE55C, 0x380)
    # The hand and the other sprites.
    bars = 0x5C00
    ram[0x2E00:0x3E00] = bytes(0x1000)
    work.copy(0x2E80, bars, 0x0180)
    work.copy(0x3080, bars + 0x0180, 0x0180)
    work.copy(0x3200, 0x2E00, 0x0400)
    work.fill(0x3200, 0x20, (3,))
    for to, place in ((0x3200, 0x9CF0), (0x3400, 0x9D30), (0x3240, 0x9D70), (0x3440, 0x9DB0)):
        work.load(to, place, 0x40)
    work.fill(0x3200, 4, (2, 3))
    work.fill(0x3400, 4, (2, 3))
    work.send(work.sprites, 0, 0x2E00, 0x0800)
    # The digits that jump out of who is healed.
    work.load(0x5000, 0x9390, 0xA0)
    ram[0x8E80:0x8E80 + 0x140] = bytes(0x140)
    for n in range(10):
        work.copy(0x8E80 + n * 32, 0x5000 + n * 16, 16)
    work.fill(0x8E80, 10, (2,))
    work.send(work.sprites, 0x174 * 32, 0x8E80, 0x140)
    return tiles(work.layer, 4), tiles(work.front, 2), tiles(work.sprites, 4)


def shop_numbers(rom):
    """Tiles with a whole number in each: 0 to 99 with two digits, the digits 0 to 9 alone, then the hundreds none, 1
    and 2, each beside the left part of the ten tens. The digits are five dots wide: the ones fill a tile's right
    side, and the tens, moved left by five, stick out."""
    digits = rom.bytes(BANK | 0xCAFC, 160)
    digit = [digits[n * 16:n * 16 + 16] for n in range(10)]
    hundreds = [bytes(16), digit[1], digit[2]]
    out = [bytes((digit[tens][n] << 5 & 0xFF) | digit[ones][n] for n in range(16))
           for tens in range(10) for ones in range(10)]
    out += digit
    for left in range(3):
        for tens in range(10):
            out.append(bytes(16) if left == tens == 0 else
                       bytes(hundreds[left][n] << 2 & 0xFF | digit[tens][n] >> 3 & 3 for n in range(16)))
    return tiles(b''.join(out)[:0x1100 // 2], 2)


def build(rom, pack):
    layer, front, sprites = shared_tiles(rom)
    pack.raw('menu_loaded_tiles', layer, 64)
    pack.raw('menu_loaded_front_tiles', front, 64)
    pack.raw('menu_loaded_sprite_tiles', sprites, 64)
    pack.raw('menu_shop_number_tiles', shop_numbers(rom), 64)
    # Seven characters, and the Epoch somewhere else.
    faces = rom.bytes(BANK, 7 * 0x480) + rom.bytes(BANK | 0xEB88, 0x480)
    pack.raw('menu_face_tiles', tiles(faces, 4), 36 * 64)
    # The pictures behind the choice of a mode. The last twelve tiles have only four colours.
    mode = 0xF008
    whole = rom.bytes(BANK | mode, 0x480)
    for n in range(12):
        whole += rom.bytes(BANK | mode + 0x480 + n * 16, 16) + bytes(16)
    pack.raw('menu_mode_tiles', tiles(whole, 4), 64)
    pack.raw('menu_exchange_tiles', tiles(rom.unpack(BANK | 0xE8DC)[:0x600], 2), 64)

    # ---- colours ----
    def colours(name, place, count, palettes=None):
        listed = rom.u16(BANK | place, count)
        if palettes:
            pack.records('menu_' + name + '_colours', '%dH' % (count // palettes),
                         [listed[at:at + count // palettes] for at in range(0, count, count // palettes)])
        else:
            pack.numbers('menu_' + name + '_colours', 'u16', listed)

    first = [0] * 256
    for at, place, count in ((0, 0x9C68, 4), (4, 0x9C68, 4), (16, 0x9C78, 4),
                              (20, 0xCBBC, 4), (112, 0xCBC4, 16), (128, 0x9DF0, 16)):
        first[at:at + count] = rom.u16(BANK | place, count)
    pack.numbers('menu_first_colours', 'u16', first)
    colours('window', 0xB210, 64, palettes=8)
    colours('hand', 0x9DF0, 16)
    colours('low', 0x9C70, 4)
    colours('letter', 0xCBAC, 4)
    colours('second_letter', 0xCBB4, 4)
    colours('settings', 0xCBE4, 24)
    colours('dull_choice', 0xCC14, 8)
    colours('choice', 0xCC24, 48, palettes=6)
    colours('small_picture', 0xCC84, 112, palettes=7)
    colours('technique', 0xCDF4, 8)
    colours('second_technique', 0xCE04, 8)
    colours('files', 0xCE30, 16)
    colours('mode', 0xCE9A, 16)
    colours('number', 0xCB9C, 4)
    colours('exchange', 0xF706, 8)
    colours('choice_edge', 0x9E0A, 3)
    pack.records('menu_face_colours', '16H',
                 [rom.u16(BANK | place, 16) for place in rom.u16(BANK | 0xCE78, 8)])
    # A picture for each kind of magic: English has them larger, with twice the colours.
    places = rom.u16(BANK | 0xCE92, 5)
    pack.numbers('menu_element_colours', 'u16',
                 [colour for place in places for colour in rom.u16(BANK | place, 16)])
    pack.records('menu_element_pictures', 'H2B', [(word & 0x3FF, word >> 8 & 0xFC, 0)
                                                    for word in rom.u16(BANK | 0xCE88, 5)])
