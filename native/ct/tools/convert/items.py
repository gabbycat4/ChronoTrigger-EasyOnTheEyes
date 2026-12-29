"""items.py: items, gear, techniques and the characters of a new game (src/data/items_tables.h)."""

ITEMS = 242
FIRST_ARMOUR, FIRST_HELMET, FIRST_ACCESSORY, FIRST_USED_ITEM = 0x5A, 0x7B, 0x94, 0xBC
NONE = 0xFF
GIVES_STATE, RAISES, ANSWERS = 0x80, 0x40, 0x40     # what an accessory does
ONE_FRIEND, WHOLE_PARTY = 0x00, 0x01
TECHNIQUES, FIRST_TRIPLE, CHARACTERS, OWN = 117, 0x66, 7, 8
PAIRS, LEARNING_TRIPLES, TRIPLES = 15, 10, 15

# where a field of enum FighterField stands in the cartridge's records, by its place in them
FIELDS = {}
for number, place in enumerate([*range(0x1D, 0x27), 0x29, *range(0x36, 0x43), 0x12]):
    FIELDS[place] = number


def fighter_field(place):
    return FIELDS[place]


def cut(numbers, size):
    return [numbers[at:at + size] for at in range(0, len(numbers), size)]


def items(rom, pack):
    general = cut(rom.u8(0xCC06A4, 6 * FIRST_ACCESSORY), 6)
    accessories = cut(rom.u8(0xCC0A1C, 4 * (FIRST_USED_ITEM - FIRST_ACCESSORY)), 4)
    used = cut(rom.u8(0xCC0ABC, 3 * (ITEMS - FIRST_USED_ITEM)), 3)
    weapon_effects = cut(rom.u8(0xCC0262, 5 * FIRST_ARMOUR), 5)
    armour_effects = cut(rom.u8(0xCC047E, 3 * (FIRST_ACCESSORY - FIRST_ARMOUR)), 3)
    accessory_effects = cut(rom.u8(0xCC052C, 4 * len(accessories)), 4)
    use_effects = cut(rom.u8(0xCC05CC, 4 * len(used)), 4)
    reaches = rom.u8(0xCC1BB5, len(used))
    effects = cut(rom.u8(0xCC2A05, 3 * 57), 3)

    facts = []
    for item, (flags, low, high, wearers, extras, bonus) in enumerate(general):
        strength = (weapon_effects + armour_effects)[item][0]
        facts.append((low | high << 8, flags, wearers, extras, strength, bonus & 0x0F, bonus & 0xF0))
    for (flags, low, high, wearers), effect in zip(accessories, accessory_effects):
        facts.append((low | high << 8, flags, wearers, effect[2] if effect[1] & RAISES else 0, 0, 0, 0))
    for flags, low, high in used:
        facts.append((low | high << 8, flags, 0, 0, 0, 0, 0))
    pack.records('item_facts', 'H6B', facts)

    raises = cut(rom.u8(0xCC29D7, 2 * 22), 2)
    pack.records('figure_raises', '2B', raises)
    pack.records('weapon_records', '3B', [(power, chance, effect) for power, _, chance, effect, _ in weapon_effects])

    rows = []
    for defence, effect, worn in armour_effects:
        field, bits = (fighter_field(effects[effect][0]), effects[effect][1]) if worn else (NONE, 0)
        rows.append((defence, field, bits))
    pack.records('armour_records', '3B', rows)

    rows = []
    for uses, starts, which, value in accessory_effects:
        gives = starts & GIVES_STATE
        rows.append((which if gives else NONE, value if gives else 0, which if starts & RAISES else 0,
                     value if uses & ANSWERS else 0))
    pack.records('accessory_records', '4B', rows)

    rows = []
    for (kind, first, second, third), reach in zip(use_effects, reaches):
        if kind == NONE:                # the last ones have no record of their own
            kind = first = second = third = 0
        if kind == 0:
            reach = ONE_FRIEND
        gives, cures = kind & 0x40, kind & 0x04
        rows.append((kind, 0 if gives else first, 0 if gives else second, 0 if gives else third & 0x3F,
                     bool(cures and third & 0x80), bool(cures and third & 0x40),
                     first if gives else NONE, second if gives else 0, reach))
    pack.records('item_uses', '9B', rows)


def techniques(rom, pack):
    records = cut(rom.u8(0xCC1BEB, 11 * (TECHNIQUES + CHARACTERS)), 11)
    reaches = cut(rom.u8(0xCC1ACB, 2 * TECHNIQUES), 2) + [[7, 0]] * CHARACTERS
    who = cut(rom.u8(0xCC249F, 3 * 52), 3)
    costs = rom.u8(0xCC253B, 0x80)
    waits = rom.u8(0xCC2BDC, TECHNIQUES)
    third_waits = rom.u8(0xCC2C51, TECHNIQUES - FIRST_TRIPLE)
    rows = []
    for number, ((group, how, note, elements, _, *rest), (reach, area)) in enumerate(zip(records, reaches)):
        steps, effects = rest[:3], rest[3:]
        characters = who[group & 0x7F]
        both = waits[number] if number < TECHNIQUES else 0
        third = third_waits[number - FIRST_TRIPLE] if FIRST_TRIPLE <= number < TECHNIQUES else 0
        rows.append(characters
                    + [costs[step & 0x7F] if one != NONE else 0 for step, one in zip(steps, characters)]
                    + [both >> 4, both & 0x0F, third]
                    + [NONE if step & 0x80 else step for step in steps]
                    + effects
                    + [reach, area & 0x3F, group >> 7, how & 0x07, how >> 6 & 1, how >> 5 & 1, how >> 7,
                       note >> 7, elements])
    pack.records('technique_records', '24B', rows)

    members = rom.u8(0xCC2963, CHARACTERS + PAIRS + TRIPLES)
    learning, at = [], 0xCC2778
    for _ in range(PAIRS + LEARNING_TRIPLES):
        bits, first, count = rom.u8(at, 3)
        learning.append((bits, first, count, rom.u8(0xCC0000 + rom.u16(at + 3)[0], 3 * count)))
        at += 5
    stones = cut(rom.u8(0xCC2935 + 3 * LEARNING_TRIPLES, 3 * (TRIPLES - LEARNING_TRIPLES)), 3)
    last = learning[-1][1] + 1
    rows = []
    for group, bits in enumerate(members[CHARACTERS:]):
        characters = [n for n in range(CHARACTERS) if bits & 0x80 >> n]
        characters += [NONE] * (3 - len(characters))
        if group < len(learning):
            own_bits, first, count, needs = learning[group]
            assert own_bits == bits
        else:
            by_character = {(need - 1) // OWN: (need - 1) % OWN + 1 for need in stones[group - len(learning)]}
            first, count, needs = last + group - len(learning), 1, [by_character[one] for one in characters]
        rows.append(characters + [first, count] + (needs + [0] * 9)[:9])
    pack.records('technique_groups', '14B',
                 [[0 if at >= 5 and n == NONE else n for at, n in enumerate(row)] for row in rows])


def characters(rom, pack):
    rows = []
    for number in range(CHARACTERS):
        place = 0xCC0000 + 80 * number
        one = rom.u8(place, 80)
        word = lambda at: one[at] | one[at + 1] << 8
        long = lambda at: word(at) | one[at + 2] << 16
        # power, stamina, speed, accuracy, evasion, magic, magic defence: magic comes fourth in `Abilities`
        first = [one[0x2F + n] for n in (0, 1, 2, 5, 3, 4, 6)]
        rows.append([one[0], one[2], word(3), word(5), word(7), word(9)] + one[11:18] + [one[18], long(19), long(22)]
                    + one[25:28] + one[29:34] + one[34:37] + one[37:39] + one[39:43] + [word(43), word(45)] + first
                    + one[54:61] + one[61:63] + [word(63)])
    pack.records('start_characters', '2B4H7BB2x2I3B5B3B2B4Bx2H7B7B2BH', rows)
    pack.numbers('character_elements', 'u8',
                 [rom.u8(0xCC0000 + 80 * number + 1)[0] & 0xF0 for number in range(CHARACTERS)])


def build(rom, pack):
    items(rom, pack)
    techniques(rom, pack)
    characters(rom, pack)


