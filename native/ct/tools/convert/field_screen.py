"""field_screen.py: what the field draws over a place (src/data/field_screen_tables.h): the dialogue window's frames and
colours, the hand at its answers, two small sprites, the letters of the credits over a map with their text, and the flight
through the tunnel.
"""
from .pictures import tiles


DESIGNS, FRAME_BYTES = 8, 640
CREDITS_SENT = 1024


def build(rom, pack):
    pack.raw('window_frame_tiles', b''.join(tiles(rom.bytes(0xFF0000 | place, FRAME_BYTES), 4)
                                            for place in rom.u16(0xC06EA0, DESIGNS)), FRAME_BYTES * 2)
    pack.raw('window_design_colours', rom.bytes(0xFFB212, DESIGNS * 16), 16)
    pack.raw('window_pointer_tiles', tiles(rom.bytes(0xFF9260, 64), 2), 64)
    pack.raw('small_sprite_tiles', tiles(rom.bytes(0xFF9CF0, 256), 4), 64)
    pack.raw('credits_tiles', tiles(rom.unpack(0xFD0000)[:CREDITS_SENT], 2), 64)

    # Texts end with 0x80, and the last of them with 0xFF. A slash ends a line.
    texts, text, at = [], bytearray(), 0xFDA000
    while True:
        letter = rom.u8(at)[0]
        at += 1
        if letter & 0x80:
            texts.append(bytes(text))
            text = bytearray()
            if letter == 0xFF:
                break
        else:
            text.append(letter)
    pack.blocks('credits_texts', texts)

    pack.numbers('tunnel_window_sizes', 'u8', rom.u8(0xFDDD96, 31))
    pack.numbers('tunnel_flicker_levels', 'u8', rom.u8(0xFDDDF5, 32))
    for name, place, count in (('tunnel_ground_reds', 0xFDF001, 64), ('tunnel_ground_blues', 0xFDF081, 64),
                               ('tunnel_star_blues', 0xFDF101, 16), ('tunnel_tint_shades', 0xFDF181, 32)):
        pack.numbers(name, 'u16', rom.u16(place, count))
