"""field_numbers.py: numbers that the field, the battle's display, the menus and the scenes reckon with
(src/data/field_numbers_tables.h).
"""


SLOPES = 22


def build(rom, pack):
    shifts, beginnings, sides = (rom.u8(place, SLOPES) for place in (0xC09BF5, 0xC09C0B, 0xC09C21))
    pack.records('ground_slopes', '4B', [(shift & 7, shift >> 7, beginning, side != 0)
                                         for shift, beginning, side in zip(shifts, beginnings, sides)])
    pack.raw('quarter_directions', rom.bytes(0xC0F300, 1024), 32)
    pack.numbers('facing_of_angle', 'u8', rom.u8(0xC0F700, 256))
    pack.numbers('sine_table', 's8', rom.s8(0xC0F800, 256))
    pack.numbers('fine_sine_table', 'u8', rom.u8(0xC0F900, 1024))
    pack.numbers('random_numbers', 'u8', rom.u8(0xC0FE00, 256))
    pack.numbers('small_wave_offsets', 's16', rom.s16(0xC0FF30, 64))
