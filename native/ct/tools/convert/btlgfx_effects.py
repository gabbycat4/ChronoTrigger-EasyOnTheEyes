"""btlgfx_effects.py: the art and the scripts of a battle's effects (src/data/btlgfx_effects_tables.h): the tiles of
the effect sprites, and for the effects over the whole screen their tiles, maps, colours and scripts.

Tiles are kept once in the cartridge and put together by lists, turned and with more planes made of the ones they
have; here every set of a list is there as it is seen."""
from . import effect_sides
from .pictures import cells, tiles


EFFECTS, SCRIPTS, SPRITE_SETS, SCREEN_SETS, COLOUR_SETS = 139, 148, 256, 128, 71
CODE, CODE_END = 0x6594, 0xA233                 # the scripts in bank D1
MAP_CELLS = 16                                  # a map is so many cells of 16 dots wide and high
EMPTY_CELL = 0x00EE

# How many operands each opcode of the screen's scripts has: one but for these.
OPERANDS = [1] * 122
for opcode, count in {
        0x04: 0, 0x06: 0, 0x09: 4, 0x0A: 4, 0x0E: 7, 0x0F: 3, 0x11: 2, 0x12: 0, 0x13: 3, 0x17: 3, 0x1C: 2, 0x22:
        4, 0x23: 7, 0x24: 7, 0x27: 4, 0x28: 9, 0x29: 2, 0x2C: 2, 0x31: 2, 0x3C: 5, 0x40: 8, 0x42: 5, 0x43: 0,
        0x46: 7, 0x49: 0, 0x4A: 2, 0x4B: 2, 0x55: 2, 0x56: 2, 0x58: 2, 0x59: 2, 0x5A: 2, 0x5F: 3, 0x61: 0, 0x6A:
        2, 0x6F: 0, 0x78: 2, 0x79: 2}.items():
    OPERANDS[opcode] = count
CALL, RETURN, JUMP, LOOP_CALL, JUMP_BY_LOW, JUMP_BY_HIGH = 0x11, 0x12, 0x4A, 0x4B, 0x50, 0x51
GO_BACK = {0x29: 1, 0x3F: 0, 0x55: 1, 0x56: 1, 0x71: 0, 0x76: 0}        # which operand has the way back
END = 0xFF


def turned(tile, entry):
    """A tile of 64 dots as a list's word wants it: bit 14 mirrored, bit 15 upside down."""
    rows = [tile[at:at + 8] for at in range(0, 64, 8)]
    if entry & 0x4000:
        rows = [row[::-1] for row in rows]
    if entry & 0x8000:
        rows.reverse()
    return b''.join(rows)


def sprite_tile(rom, entry, field):
    """A tile of sixteen colours made of the two or three planes that it has. `field` says which of the two upper
    planes
    are filled where the tile has a dot."""
    data = rom.bytes(0xD00000 + ((entry & 0x1FFF) << 3), 24)
    third_mask, fourth_mask = rom.u8(0xCD1300 + field * 2, 2)
    out = bytearray()
    for row in range(8):
        first, second = data[row * 2], data[row * 2 + 1]
        third, fourth = (first | second) & third_mask, (first | second) & fourth_mask
        if not entry & 0x2000:
            own = data[16 + row]
            third, fourth = (fourth & fourth_mask) | own, (third | own) & third_mask
        for dot in range(7, -1, -1):
            out.append((first >> dot & 1) | (second >> dot & 1) << 1 | (third >> dot & 1) << 2
                       | (fourth >> dot & 1) << 3)
    return turned(bytes(out), entry)


def sprite_set(rom, number):
    planes = rom.u8(0xCFE000 + number * 2, 2) * 2
    entries = rom.u16(0xCFA000 + number * 64, 32)
    return b''.join(sprite_tile(rom, entry, planes[n >> 3] >> (n & 6) & 3) for n, entry in enumerate(entries))


def effect_map(rom, number, rows, first_set):
    """One picture of an effect, 16 by 16 cells of layer 3. Its packed form is a step, two bytes a row that say which
    cells are not empty, and a byte for each of those."""
    at = 0xD10000 + rom.u16(0xD1A575 + number * 2)[0]
    step = rom.u8(at)[0]
    masks = rom.u8(at + 1, rows * 2)
    base = at + 1 + rows * 2
    offset = ring = 0
    words = [EMPTY_CELL] * (MAP_CELLS * MAP_CELLS)
    for row in range(rows):
        for column in range(MAP_CELLS):
            if not masks[row * 2 + (column >> 3)] & 0x80 >> (column & 7):
                continue
            value = rom.u8(base + offset)[0]
            if step & 0x80:                             # one after the other, round and round in 32
                ring += 1
                offset = ring & 31
            else:
                offset += step
            tile = (value & 0x38) << 2 | (value & 7) << 1
            half = tile >> 1
            second = rom.u8(0xCFE200 + ((half >> 3) + first_set & 0xFF))[0] & BITS[half & 7]
            words[row * MAP_CELLS + column] = tile | (0x3C if second else 0x38) << 8 | (value & 0xC0) << 8
    return cells(words)


def words_of_scripts(rom):
    """The places in the scripts' code that hold a place in it."""
    def byte(at):
        return rom.u8(0xD10000 | at)[0]

    def word(at):
        return rom.u16(0xD10000 | at)[0]

    seen, words = set(), set()
    ways = [start + 1 for start in rom.u16(0xD1646C, SCRIPTS)]          # a script's first byte is its pace
    while ways:
        at = ways.pop()
        while at not in seen:
            seen.add(at)
            code = byte(at)
            if code < 0x80:
                at += 1
                continue
            if code == END:
                break
            opcode, operands = code & 0x7F, at + 1
            if opcode == JUMP:
                words.add(operands)
                at = word(operands)
                continue
            if opcode in (CALL, LOOP_CALL):
                words.add(operands)
                ways.append(word(operands))
            if opcode == RETURN:
                break
            if opcode in GO_BACK:
                ways.append(operands - byte(operands + GO_BACK[opcode]) + 1)
            if opcode in (JUMP_BY_LOW, JUMP_BY_HIGH):   # a list of places, up to the first of them
                entry, end = operands + 1, operands + 33
                while entry < end:
                    way = word(entry)
                    words.add(entry)
                    ways.append(way)
                    if way > entry:
                        end = min(end, way)
                    entry += 2
                break
            at = operands + OPERANDS[opcode]
    return words


def build(rom, pack):
    global BITS
    BITS = rom.u8(0xCEF03E, 8)

    # ---- tiles ----
    pack.raw('effect_sprite_tiles', b''.join(sprite_set(rom, n) for n in range(SPRITE_SETS)), 32 * 64)
    entries = rom.u16(0xCF8000, SCREEN_SETS * 32)
    pack.raw('effect_screen_tiles', b''.join(turned(tiles(rom.bytes(0xCF0000 + ((entry & 0x1FFF) << 3), 16), 2), entry)
                                             for entry in entries), 32 * 64)

    # ---- effects ----
    records, maps = [], []
    for effect in range(EFFECTS):
        count, first_set, first_map = rom.u8(0xD1A233 + effect * 6, 2) + rom.u16(0xD1A233 + effect * 6 + 2)
        rows = rom.u8(0xD1A233 + effect * 6 + 5)[0]
        first_set |= (count >> 6 & 1) << 8
        count &= 0x3F
        records.append((*rom.u8(0xD16240 + effect * 4, 4), first_set, count))
        maps.append(b''.join(effect_map(rom, first_map + n, rows, first_set) for n in range(count)))
    pack.records('effect_records', '4B2H', records)
    pack.blocks('effect_maps', maps)
    pack.blocks('effect_side_maps', effect_sides.side_blocks(maps))
    pack.raw('effect_colours', b''.join(rom.bytes(0xD16002 + n * 8, 6) for n in range(COLOUR_SETS)), 6)

    # ---- scripts ----
    code = bytearray(rom.bytes(0xD10000 + CODE, CODE_END - CODE))
    for at in words_of_scripts(rom):
        way = rom.u16(0xD10000 | at)[0] - CODE
        code[at - CODE:at - CODE + 2] = bytes((way & 0xFF, way >> 8))
    pack.raw('screen_script_code', code)
    pack.numbers('screen_script_starts', 'u16', [start - CODE for start in rom.u16(0xD1646C, SCRIPTS)])
    pack.numbers('screen_opcode_operands', 'u8', OPERANDS)

    # ---- shapes, curves and colour changes ----
    pack.numbers('fall_curve', 's8', rom.s8(0xCEF1D2, 124))
    pack.raw('screen_edge_points', rom.bytes(0xCEF28E, 512), 2)
    pack.raw('triangle_models', rom.bytes(0xD1EC5F, 112), 16)
    pack.raw('scene_fades', rom.bytes(0xCEEFFE, 64), 16)
    pack.raw('flash_kinds', rom.bytes(0xCEF0E6, 64), 16)
    pack.numbers('battle_sines', 'u8', rom.u8(0xCEF48E, 256))
