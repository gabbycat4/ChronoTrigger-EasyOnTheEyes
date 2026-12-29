"""field_scripts.py: the event scripts of the places and all that is said there (src/data/field_scripts_tables.h).

A script stays as the cartridge has it, unpacked: a byte that says how many objects it is for, then for each object where its
sixteen functions begin, then the commands. Every place in it is counted from behind that first byte, and a jump from its own
byte, so nothing has to move. Two kinds of operands led out of the script, and have other bytes of the same number here:

  command $B8          the address of a list of texts: the list's number in dialogue_texts, 0, 0
  commands $48 to $4E  an address in work RAM: what is meant (EventMemory), and which of them, as a word

To find the commands their lengths are needed, and the ways through a script.
"""
import struct

from .text import texts


SCRIPTS = 513
FIRST_WORLD = 0x1F0
FUNCTIONS = 16
SET_TEXT, COPY = 0xB8, 0x4E
FORWARD, BACK = 0x10, 0x11
MEMORY = range(0x48, 0x4F)

LENGTHS = {
    1: (0x00, 0x08, 0x09, 0x0F, 0x17, 0x1B, 0x1D, 0x2A, 0x2B, 0x32, 0x57, 0x5C, 0x62, 0x68, 0x6A, 0x6C, 0x6D, 0x7E, 0x90, 0x91,
        *range(0xAE, 0xB5), 0xB9, 0xBA, 0xBC, 0xBD, 0xDA, 0xED, 0xEE, 0xF2, 0xF3, 0xF8, 0xF9, 0xFA),
    2: (*range(0x0A, 0x0F), 0x10, 0x11, 0x19, 0x1E, 0x1F, 0x20, 0x25, 0x26, 0x29, 0x2D, 0x30, 0x31, *range(0x33, 0x3A), 0x3B,
        0x3C, *range(0x3F, 0x45), 0x47, 0x55, 0x5A, 0x71, 0x72, 0x73, 0x75, 0x76, 0x77, 0x7C, 0x7D, 0x7F, 0x80, 0x81, 0x82, 0x84,
        0x87, 0x89, 0x8A, 0x8E, 0x8F, 0x94, 0x95, 0x9E, 0x9F, *range(0xA6, 0xAE), 0xB5, 0xB6, 0xBB, 0xC1, 0xC2, 0xC7, 0xC8, 0xCA,
        0xCB, 0xD0, 0xD1, 0xD3, 0xD4, 0xD6, 0xE3, 0xE8, 0xEA, 0xF0, 0xF4),
    3: (*range(0x02, 0x08), 0x18, 0x1A, 0x1C, 0x23, 0x24, 0x27, 0x28, 0x2C, 0x2F, 0x4F, 0x51, 0x52, 0x5B, 0x5D, 0x5E, 0x5F, 0x61,
        *range(0x63, 0x68), 0x69, 0x6B, 0x6F, 0x83, 0x8B, 0x8C, 0x92, *range(0x96, 0x9A), 0x9C, 0x9D, 0xA0, 0xA1, 0xB7, 0xC0,
        0xC3, 0xC4, 0xC9, 0xCD, 0xCE, 0xCF, 0xD2, 0xD5, 0xD7, 0xD8, 0xE7, 0xEB),
    4: (0x21, 0x22, 0x50, 0x53, 0x54, 0x56, 0x58, 0x59, 0x60, 0x7A, 0x9A, 0xB8, 0xCC, 0xEC),
    5: (0x12, 0x14, 0x15, 0x16, 0x48, 0x49, 0x4A, 0x4C, 0x4D, 0x7B, 0x8D, *range(0xDC, 0xE3), 0xE6),
    6: (0x13, 0x4B), 7: (0xD9,), 8: (0xE4, 0xE5), 18: (0xFE,),
}
LENGTH = {command: length for length, commands in LENGTHS.items() for command in commands}
# Where the byte lies in a command that says how far it goes on if what it asks is not so.
JUMP_AT = {0x12: 4, 0x13: 5, 0x14: 4, 0x15: 4, 0x16: 4, 0x18: 2, 0x1A: 2, 0x27: 2, 0x28: 2, 0xC9: 2, 0xCC: 3, 0xCF: 2, 0xD2: 2,
           **{command: 1 for command in (0x2D, 0x30, 0x31, *range(0x34, 0x3A), 0x3B, 0x3C, *range(0x3F, 0x45))}}

# The lists of texts, and how many the scripts use of each.
TEXT_LISTS = (
    (0xD8D000, 78), (0xD8DD80, 254), (0xDEC000, 187), (0xDEE300, 145),
    (0xF6A000, 106), (0xF6B230, 144), (0xF70000, 217), (0xF701B2, 110),
    (0xF70290, 128), (0xF74900, 240), (0xF74AE0, 178), (0xF74C44, 179),
    (0xF74DAA, 187), (0xF74F20, 244), (0xF75108, 175), (0xF84650, 247),
    (0xF84850, 256), (0xF84A50, 166), (0xF9B000, 197), (0xF9B18A, 247),
    (0xFCBA00, 203), (0xFCBB96, 196), (0xFF4460, 81), (0xFF5860, 85),
    (0xFF6B00, 186), (0xFF8400, 39))
OWN_TEXTS = 3                                   # an item, money, nothing: what a chest says

# EventMemory (src/data/field_scripts_tables.h): the first address and how many bytes, with the number of what they are.
MEMORY_PLACES = (
    (0x002142, 1), (0x7E0105, 5), (0x7E0110, 2), (0x7E011E, 1), (0x7E01FA, 1), (0x7E0200, 8), (0x7E027E, 51),
    (0x7E0350, 1), (0x7E0380, 4), (0x7E04FB, 1), (0x7E0520, 60), (0x7E0BD7, 2), (0x7E0BE0, 1), (0x7E1100, 128),
    (0x7E1600, 128), (0x7E1680, 128), (0x7E1D1A, 4), (0x7E1D2A, 2), (0x7E1D37, 4), (0x7E1DF9, 1), (0x7E1E10, 1),
    (0x7E2000, 1024), (0x7E2600, 560), (0x7E2830, 7), (0x7E2837, 32), (0x7E2980, 9), (0x7E29AC, 1), (0x7E29AE, 1),
    (0x7E2A21, 1), (0x7E2C23, 48), (0x7E2C53, 3), (0x7F0000, 512), (0x7F0400, 384), (0x7F1521, 1))


def memory(address):
    """The operand for an address: what, and which of them."""
    if address & 0xFFFF < 0x2000 and address >> 16 < 0x40:
        address = 0x7E0000 | address & 0xFFFF
    for what, (first, count) in enumerate(MEMORY_PLACES):
        if first <= address < first + count:
            return bytes([what]) + struct.pack('<H', address - first)
    raise ValueError('a script reaches for %06X' % address)


def length(script, at):
    command = script[at]
    if command == COPY:
        return 4 + struct.unpack_from('<H', script, at + 4)[0]
    if command == 0x2E:
        kind = script[at + 1] >> 4
        return 6 if kind in (4, 5) else 3 + struct.unpack_from('<H', script, at + 3)[0] if kind == 8 else 2
    if command == 0x88:
        kind = script[at + 1] >> 4
        if kind == 8:
            return 2 + struct.unpack_from('<H', script, at + 2)[0]
        return {2: 4, 3: 4, 4: 5, 5: 5}.get(kind, 2)
    if command == 0xF1:
        return 3 if script[at + 1] else 2
    if command == 0xFF:
        return 5 if script[at + 1] in (0x90, 0x97) else 2
    return LENGTH[command]


def commands_of(script, objects):
    """Where every command begins that any way through the script comes to."""
    # Scripts of places that nobody comes to can be too short for their objects.
    head = min(objects * FUNCTIONS * 2, len(script) & ~1)
    ways = [struct.unpack_from('<H', script, at)[0] for at in range(0, head, 2)]
    found = set()
    while ways:
        at = ways.pop()
        while at not in found and at < len(script):
            found.add(at)
            command = script[at]
            if command == FORWARD:
                at += 1 + script[at + 1]
            elif command == BACK:
                at += 1 - script[at + 1]
            else:
                if command in JUMP_AT:
                    jump = at + JUMP_AT[command]
                    ways.append(jump + script[jump])
                at += length(script, at)
    return found


def build(rom, pack):
    records = [rom.bytes(0xF60000 + n * 14, 14) for n in range(FIRST_WORLD)]
    used = {struct.unpack_from('<H', record, 8)[0] for record in records}
    lists = {place: number for number, (place, _) in enumerate(TEXT_LISTS)}

    scripts = []
    for number, place in enumerate(rom.u24(0xFCF9F0, SCRIPTS)):
        # Places that nobody comes to name scripts that are not there.
        if number not in used or 231 <= number <= 235 or 320 <= number <= 322:
            scripts.append(b'')
            continue
        block = bytearray(rom.unpack(place))
        script = memoryview(block)[1:]
        for at in commands_of(script, block[0]):
            command = script[at]
            if command == SET_TEXT:
                script[at + 1:at + 4] = bytes([lists[script[at + 1] | script[at + 2] << 8 | script[at + 3] << 16], 0, 0])
            elif command in MEMORY:
                script[at + 1:at + 4] = memory(script[at + 1] | script[at + 2] << 8 | script[at + 3] << 16)
        scripts.append(bytes(block))
    pack.blocks('place_scripts', scripts)
    pack.raw('own_scripts', rom.bytes(0xC05D37, 25 + 24 + 6))

    for number, (place, count) in enumerate(TEXT_LISTS):
        pack.blocks('dialogue_texts_%02d' % number, texts(rom, place, count))
    pack.blocks('chest_texts', texts(rom, 0xDEFF00, OWN_TEXTS))
