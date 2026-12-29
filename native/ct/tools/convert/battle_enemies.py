"""battle_enemies.py: the kinds of enemies and their scripts (src/data/battle_enemies_tables.h)."""
from convert.items import NONE, cut, fighter_field

KINDS = 256
END_OF_LIST, END = 0xFE, 0xFF
SET, ADD, TAKE = range(3)
WITH_ALL, WITH_HALF, WITH_LEFT = range(3)

# enum TargetChoice by the numbers of the cartridge
TARGETS = {0x00: 0, 0x01: 1, 0x03: 2, 0x04: 3, 0x05: 4, 0x06: 5, 0x07: 6, 0x08: 7, 0x37: 8, 0x0E: 9, 0x15: 10, 0x16: 11,
           0x17: 12, 0x18: 13, 0x38: 14, 0x19: 15}
FIRST_PLACE = 16
for place in range(8):
    TARGETS[0x27 + place] = FIRST_PLACE + place
PARTY, ALL_ENEMIES = 1, 11

ALWAYS, HALF_LIFE, IN_STATE, IS_KIND, PRESENT, FEW_ENEMIES, COUNTER, HP_AT_MOST, AT_LEAST, AT_MOST, IS, WITHIN_32, \
    WITHIN_48, NOT_ON_THE_LEFT, HIT_BY_TECHNIQUE, HIT_BY_NUMBER, HIT_BY_SPECIAL, HIT_BY_ELEMENT, CHANCE, ONLY_KIND, \
    FEW_MEMBERS, STRUCK_DOWN = range(22)

WALK, ATTACK, TECHNIQUE, ONE_OF_FOUR, REPLACE, DIE, CHANGE, COUNT_UP, COUNT_FROM_ZERO, RAISE = range(10)
# the bytes of each action by its number in the cartridge
LENGTHS = {0x00: 4, 0x01: 4, 0x02: 6, 0x04: 1, 0x07: 4, 0x0A: 3, 0x0B: 5, 0x0C: 4, 0x0D: 3, 0x0F: 2, 0x10: 4, 0x11: 10,
           0x12: 16, 0x14: 10, 0x15: 16, 0x16: 12}


def condition(of):
    """One condition of four bytes: kind, who, field, otherwise, special, number."""
    number, first, second, third = of
    who, field, otherwise, special = 0, NONE, 0, 0
    if number == 0x00:
        kind, value = ALWAYS, 0
    elif number == 0x01:
        kind, who, value = HALF_LIFE, TARGETS[first], 0
    elif number == 0x02:
        kind, who, field, value = IN_STATE, ALL_ENEMIES if first else PARTY, fighter_field(0x1D + second), third
    elif number == 0x03:
        kind, who, value = IS_KIND, TARGETS[first], second
    elif number == 0x04:
        kind, value, otherwise = PRESENT, second, third
    elif number == 0x05:
        kind, value = FEW_ENEMIES, first
    elif number == 0x07:
        assert second != 1
        kind, value = COUNTER, first
    elif number == 0x08:
        kind, who, value = HP_AT_MOST, TARGETS[first], second | third << 8
    elif number in (0x09, 0x0B):
        kind, who, field, value = AT_LEAST if number == 0x09 else AT_MOST, TARGETS[first], fighter_field(second), third
    elif number in (0x0C, 0x1F):
        kind, who, otherwise, value = WITHIN_32 if number == 0x0C else WITHIN_48, TARGETS[first], second, 0
    elif number == 0x10:
        assert (second, third) == (1, 1)
        kind, value = NOT_ON_THE_LEFT, 0
    elif number in (0x11, 0x12, 0x13):
        assert not third
        kind, special, value = HIT_BY_TECHNIQUE + number - 0x11, first, second if number == 0x12 else 0
    elif number == 0x15:
        assert not third
        kind, value = HIT_BY_ELEMENT, first
    elif number == 0x17:
        kind, value = CHANCE, first
    elif number == 0x18 or 0x23 <= number <= 0x28:
        kind, who, field, value = IS, TARGETS[second], fighter_field(third), first
    elif number == 0x1A:
        assert not third and second in (0, 1)
        kind, special, value = ONLY_KIND, second, first
    elif number == 0x1B:
        kind, value = FEW_MEMBERS, first
    elif number == 0x20:
        kind, value = STRUCK_DOWN, 0
    else:
        raise ValueError(f'condition {number:02X}')
    return kind, who, field, otherwise, special, value


def changes(pairs, added):
    """The figures an action changes, without those that change nothing."""
    found = []
    for place, value in cut(pairs, 2):
        field = fighter_field(place)
        one = (field, SET, value) if not added else (field, TAKE, value & 0x7F) if value & 0x80 else (field, ADD, value)
        if one not in found and one != (field, ADD, 0):
            found.append(one)
    return found


def action(of):
    number, *rest = of
    who = value = move = line = called = comes_with = 0
    partners, changed = (0, 0), []
    if number == 0x00:
        kind, who, move = WALK, TARGETS[rest[1]], rest[2]
    elif number == 0x01:
        kind, value, who, move = ATTACK, rest[0], TARGETS[rest[1]], rest[2]
    elif number in (0x02, 0x12, 0x15):
        kind, value, who, line = TECHNIQUE, rest[0], TARGETS[rest[1]], rest[-1]
        partners = TARGETS[rest[2]], TARGETS[rest[3]]
        changed = changes(rest[4:-1], number == 0x15)
    elif number == 0x04:
        kind = ONE_OF_FOUR
    elif number == 0x07:
        kind, called, value, comes_with = REPLACE, rest[0], rest[1], WITH_ALL if rest[2] else WITH_LEFT
    elif number == 0x0A:
        kind, value, line = DIE, rest[0], rest[1]
    elif number == 0x0B:
        assert not rest[2]
        kind, changed, line = CHANGE, changes(rest[:2], False), rest[3]
    elif number in (0x0C, 0x14):
        kind, changed, line = CHANGE, changes(rest[:-1], True), rest[-1]
    elif number == 0x11:
        kind, changed, line = CHANGE, changes(rest[:-1], False), rest[-1]
    elif number == 0x0D:
        kind, line = {0x04: COUNT_UP, 0x40: COUNT_FROM_ZERO}[rest[0]], rest[1]
    elif number == 0x0F:
        kind, line = CHANGE, rest[0]
    elif number == 0x10:
        kind, value, line, comes_with = RAISE, rest[1], rest[2], WITH_HALF if rest[0] else WITH_ALL
    elif number == 0x16:
        kind, value, changed, line = RAISE, rest[1], changes(rest[2:-1], False), rest[-1]
        assert not rest[0]
    filled = [byte for one in changed for byte in one] + [NONE, 0, 0] * (5 - len(changed))
    return [kind, who, value, move, *partners, line, called, comes_with, len(changed)] + filled


def scripts(rom, pack):
    places = rom.u16(0xCC8B08, KINDS)
    parts, conditions, actions, rows = [], [], [], []
    for kind, place in enumerate(places + [0x8D08, 0x8D1E]):
        at, first, counts = 0xCC0000 + place, len(parts), []
        for _ in range(2):
            count = 0
            while rom.u8(at)[0] != END:
                first_condition, first_action = len(conditions), len(actions)
                while rom.u8(at)[0] != END_OF_LIST:
                    conditions.append(condition(rom.u8(at, 4)))
                    at += 4
                at += 1
                while rom.u8(at)[0] not in (END_OF_LIST, END):
                    length = LENGTHS[rom.u8(at)[0]]
                    actions.append(action(rom.u8(at, length)))
                    at += length
                broken = rom.u8(at)[0] == END           # one kind that nobody meets has no end to its last list
                parts.append((first_condition, first_action, len(conditions) - first_condition,
                              len(actions) - first_action))
                count += 1
                if broken:
                    break
                at += 1
            at += 1
            counts.append(count)
            if broken:
                counts = (counts + [0])[:2]
                break
        rows.append((first, *counts))
    pack.records('enemy_scripts', 'HBB', rows)
    pack.records('script_parts', 'HHBB', parts)
    pack.records('script_conditions', '5BxH', conditions)
    pack.records('script_actions', '25B', actions)


def build(rom, pack):
    rows = [(low | high << 8, *rest) for low, high, *rest in cut(rom.u8(0xCC4700, 23 * KINDS), 23)]
    pack.records('enemy_records', 'H21Bx', rows)
    rows = [(one[0] | one[1] << 8, one[2] | one[3] << 8, *one[4:])
            for one in cut(rom.u8(0xCC5E00, 7 * KINDS), 7)]
    pack.records('enemy_loot', 'HH3Bx', rows)
    scripts(rom, pack)


