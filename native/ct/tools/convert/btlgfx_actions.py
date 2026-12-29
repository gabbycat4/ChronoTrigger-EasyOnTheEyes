"""btlgfx_actions.py: what a battle's actions look like (src/data/btlgfx_actions_tables.h): which script, art, colours
and frames each weapon, technique, item and enemy's attack has, the animation scripts, the lists of frames and
colours they play, and how the pictures of the effect sprites are made of tiles.

The cartridge keeps the party's scripts and all lists of frames in bank CE and the enemies' scripts and all lists of
colours in bank CD, each found by pointers of two bytes. Here all scripts are one section: the party's, the
enemies', and the pieces that all of them call."""
import struct


PARTY_BANK, PARTY_END = 0xCE0000, 0x8870                # where its scripts end and the lists of frames begin
ENEMY_BANK, ENEMY_FROM, ENEMY_END = 0xCD0000, 0x6E0C, 0xEE23
COMMON_FROM, COMMON_END, COMMON_PIECES = 0xD428, 0xDC10, 78
NO_PLACE = 0xFFFFFFFF
PARTS, LISTS, LAYOUTS = 16, 16, 32
FRAMES_END = COMMON_FROM                                # the lists of frames lie before the common pieces
COLOURS_FROM, COLOURS_END = 0xEE23, 0xF200


def place_in_scripts(bank, address):
    """Where a pointer of a script leads to in the section of all scripts."""
    if bank == PARTY_BANK:
        if COMMON_FROM <= address < COMMON_END:
            return PARTY_END + ENEMY_END - ENEMY_FROM + address - COMMON_FROM
        return address if address < PARTY_END else NO_PLACE
    if ENEMY_FROM <= address < ENEMY_END:
        return PARTY_END + address - ENEMY_FROM
    return NO_PLACE


def script_head(rom, bank, address):
    """For both sets of parts of a script the place each part begins at. The script has two words of bits, high byte
    first, the first part the highest, and then a pointer for each bit that is set."""
    if place_in_scripts(bank, address) == NO_PLACE:
        return [NO_PLACE] * (2 * PARTS)
    high, low, second_high, second_low = rom.u8(bank + address, 4)
    at, places = address + 4, []
    for bits in (high << 8 | low, second_high << 8 | second_low):
        for part in range(PARTS):
            if bits & 0x8000 >> part:
                places.append(place_in_scripts(bank, rom.u16(bank + at)[0]))
                at += 2
            else:
                places.append(NO_PLACE)
    return places


class Frames:
    """The lists of frames, sixteen for a set: { u8 picture; s8 x, y; u8 frames; bool single; u8 mark }."""

    def __init__(self, rom):
        self.rom, self.rows, self.sets, self.numbers = rom, [], [], {}

    def number(self, address):
        if not PARTY_END <= address < FRAMES_END:
            address = 0
        if address not in self.numbers:
            self.numbers[address] = len(self.sets)
            self.sets.append(self.build(address) if address else [0] * LISTS + [0] * LISTS)
        return self.numbers[address]

    def build(self, at):
        lists, middles, steps = [len(self.rows)], [0] * LISTS, 0
        while True:
            picture, x, y, time = self.rom.u8(PARTY_BANK + at, 4)
            x, y = (value - 256 if value & 0x80 else value for value in (x, y))
            self.rows.append((picture & 0x1F, x, y, time & 0x7F, time >> 7, picture & 0xE0))
            at += 4
            steps += 1
            if not picture & 0xE0:
                continue
            if not picture & 0x80 and picture & 0x40:
                middles[len(lists) - 1] = steps         # each facing has so many
                steps = 0
                continue
            if not picture & 0x80:
                middles[len(lists) - 1] = 0
            steps = 0
            if len(lists) == LISTS:
                return lists + middles
            lists.append(len(self.rows))


def layout_pieces(rom, data):
    """The layouts of a packed set: for each its pieces (x, y, tile, palette, priority, flipped across, flipped
    down)."""
    data += b'\0\0'
    layouts, at = [], 0
    while len(layouts) < LAYOUTS and data[at]:
        rows = data[at] & 0x0F
        masks = data[at + 1:at + 1 + rows]
        at += 1 + rows
        pieces = []
        for row, mask in enumerate(masks):
            for column in range(8):
                if mask & 0x80 >> column:
                    pieces.append(piece(column * 16, row * 16, data[at], data[at + 1]))
                    at += 2
        layouts.append(pieces)
        at += 2
    return layouts


def piece(x, y, tile, marks):
    return x, y, tile | (marks & 1) << 8, marks >> 1 & 7, marks >> 4 & 3, marks >> 6 & 1, marks >> 7


def together(rows, count):
    return [sum(rows[at:at + count], ()) for at in range(0, len(rows), count)]


def build(rom, pack):
    # ---- who has which look ----
    weapons = [rom.u8(0xCD4015 + n * 5, 5) for n in range(95 * 3)]
    techniques = [rom.u8(0xCD45A6 + n * 7, 7) for n in range(128)]
    items = [rom.u8(0xCD5C26 + n * 7, 7) for n in range(32)]             # those that can be used in a battle
    enemy_techniques = [rom.u8(0xCD5526 + n * 7, 7) for n in range(256)]
    enemy_attacks = [rom.u8(0xCD4926 + second * 0x600 + n * 6, 6) + [0xFF] for n in range(256) for second in range(2)]

    script_tables = [(PARTY_BANK, 0xCD5EC6, 21), (PARTY_BANK, 0xCD5EF0, 128), (PARTY_BANK, 0xCD63F0, 96),
                     (ENEMY_BANK, 0xCD5FF0, 256), (ENEMY_BANK, 0xCD61F0, 256)]
    heads, first_head = [], []
    for bank, table, count in script_tables:
        first_head.append(len(heads))
        heads += [script_head(rom, bank, address) for address in rom.u16(table, count)]

    frames = Frames(rom)
    frame_tables = [rom.u16(0xCD64B0, 95), rom.u16(0xCD656E, 128), rom.u16(0xCD666E, 256)]
    colour_tables = [rom.u16(0xCD686E, 95), rom.u16(0xCD692C, 128), rom.u16(0xCD6C2C, 96), rom.u16(0xCD6A2C, 256)]

    def colours_at(table, number):
        address = colour_tables[table][number]
        return (address - COLOURS_FROM) // 2 if COLOURS_FROM <= address < COLOURS_END else 0

    def look(row, script_table, layouts_from, colours, frame_table):
        script, pictures, pictures_2, layouts, colour, frame, layer_effect = row
        return (first_head[script_table] + script, layouts_from + layouts, colours_at(colours, colour),
                frames.number(frame_tables[frame_table][frame]), pictures, pictures_2, layer_effect)

    form = '4H3Bx'                                      # ActionArt
    # A weapon's script is its bearer's: character_attack_scripts.
    # A weapon has three looks, an enemy two attacks: each together is one element.
    pack.records('weapon_looks', form * 3, together([look([0] + row + [0xFF], 0, 0, 0, 0) for row in weapons], 3))
    pack.records('party_technique_looks', form, [look(row, 1, 48, 1, 1) for row in techniques])
    pack.records('item_looks', form, [look(row, 2, 48, 2, 1) for row in items])
    pack.records('enemy_attack_looks', form * 2, together([look(row, 3, 48, 3, 2) for row in enemy_attacks], 2))
    pack.records('enemy_technique_looks', form, [look(row, 4, 48, 3, 2) for row in enemy_techniques])
    pack.raw('character_attack_scripts', rom.bytes(0xCD4000, 21), 7)
    pack.records('weapon_sounds', '2B', zip(rom.u8(0xCD6D4C, 95), rom.u8(0xCD6DAC, 95)))
    sets = rom.u8(0xCD6CEC, 95)
    pack.raw('weapon_colours', b''.join(rom.bytes(0xD14B00 + number * 6, 6) for number in sets), 6)

    # ---- scripts ----
    pack.raw('action_scripts', rom.bytes(PARTY_BANK, PARTY_END) + rom.bytes(ENEMY_BANK + ENEMY_FROM,
                                                                            ENEMY_END - ENEMY_FROM)
             + rom.bytes(PARTY_BANK + COMMON_FROM, COMMON_END - COMMON_FROM))
    pack.records('action_script_heads', '32I', heads)
    pack.numbers('script_common_pieces', 'u32', [place_in_scripts(PARTY_BANK, address)
                                                 for address in rom.u16(PARTY_BANK, COMMON_PIECES)])
    pack.records('action_frames', 'B2b3B', frames.rows)
    pack.records('action_frame_sets', '16I16B', frames.sets)

    # ---- colours ----
    steps = rom.u8(ENEMY_BANK + COLOURS_FROM, COLOURS_END - COLOURS_FROM)
    pack.records('action_colours', '4B', [(number, (where & 3) * 4, where >> 7, 0)
                                          for number, where in zip(steps[::2], steps[1::2])])
    pack.raw('effect_small_colours', rom.bytes(0xD14100, 768), 6)
    pack.raw('effect_large_colours', rom.bytes(0xD14400, 1792), 14)
    pack.raw('fighter_effect_colours', rom.bytes(0xD14D90, 768), 24)

    # ---- layouts ----
    used = {row[2] for row in weapons} | {48 + row[3] for row in techniques + items + enemy_techniques + enemy_attacks}
    pointers = rom.u16(0xD10000, 48) + rom.u16(0xD10060, 256)
    pieces, layouts = [], []
    single = rom.u8(0xD150A2, 96)
    for number in range(16):                            # first the single sprites that every action has
        layouts.append((len(pieces), 1))
        pieces.append(piece(0, 0, single[number * 6], single[number * 6 + 1]))
    for number, pointer in enumerate(pointers):
        found = layout_pieces(rom, rom.unpack(0xD10000 + pointer)) if number in used else []
        for own in found + [[]] * (LAYOUTS - len(found)):
            layouts.append((len(pieces), len(own)))
            pieces += own
    pack.records('effect_pieces', '2BH4B', pieces)
    pack.records('effect_layouts', '2H', layouts)
