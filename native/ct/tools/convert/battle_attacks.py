"""battle_attacks.py: what attacks do (src/data/battle_attacks_tables.h)."""
from convert.items import CHARACTERS, NONE, TECHNIQUES, cut, fighter_field

HEAL, CURE, GIVE_STATE, STRIKE, _, DRAIN, STEAL, HEAL_FOR_LIFE, STRIKE_AGAIN = range(9)
AILMENTS = 1                            # the row of states a blow can give one of
ONE_ENEMY = 0x07
STEP = '24B'
STEPS = 69                              # what the party's techniques and plain attacks name, up to the last

# enum EffectKind by the kinds of the cartridge; those above 14 hex are what armour does, which is with the armour
CRITICAL, SCALE, KIND, STATE_FOR_KIND, STATE, SCALE_ELEMENT = 1, 2, 3, 7, 8, 11
EFFECTS = {0x00: 1, 0x02: 2, 0x03: 3, 0x04: 4, 0x05: 5, 0x06: 6, 0x07: 7, 0x08: 8, 0x09: 9, 0x0A: 10, 0x0B: 11,
           0x0C: 12, 0x0E: 13, 0x0F: 14, 0x10: 15, 0x11: 16, 0x12: 18, 0x13: 19}
CHANCES = (0x08, 0x09, 0x0C, 0x0E, 0x12)


def step(of):
    """One step's twelve bytes as the fields of struct AttackStep."""
    kind, first, second, accuracy, evasion, strength_kind, defence, flags, more, power, spared, looks = of
    heals = strength = lifts = both = bits = chance = divisor = times = 0
    row = NONE
    strikes = kind in (STRIKE, STRIKE_AGAIN)
    if kind in (HEAL, HEAL_FOR_LIFE):
        heals, strength = second, first & 0x1F
    elif kind == CURE:
        heals, strength, lifts, both = second, first & 0x1F, first >> 7, first >> 6 & 1
    elif kind == DRAIN:
        heals, strength = first, second
    elif kind == GIVE_STATE:
        row, bits, chance, divisor = first, second, strength_kind, defence
    elif kind == STEAL:
        chance = first
    elif kind == STRIKE_AGAIN:
        times = first
    elif flags & 0x04:
        row, bits, chance = (AILMENTS, second, first) if second else (NONE, 0, 0)
    field = lambda place: fighter_field(place) if strikes and place else NONE
    always = flags >> 5 & 1 or (strikes and not accuracy)
    return [kind, heals, strength, lifts, both, row, bits, chance, divisor, times, strength_kind if strikes else 0,
            power if strikes else 0, field(accuracy), field(evasion), field(defence), more & 0x03, always,
            flags >> 4 & 1, spared, flags >> 7, flags >> 6 & 1, more >> 7, looks >> 7, looks >> 6 & 1]


def effect(kind, first, second):
    chance = times = over = kinds = bits = 0
    field = NONE
    if (kind, first, second) == (0, 0, 0) or kind not in EFFECTS:
        return (0, 0, 0, 0, 0, NONE, 0)
    number = EFFECTS[kind]
    if number == CRITICAL:
        times = second
    elif number in (SCALE, SCALE_ELEMENT):
        times, over = first, second
    elif number == KIND:
        kinds, times, over = first, second, 2
    elif number == STATE_FOR_KIND:
        chance, kinds, bits = 80, first, second
    elif kind in CHANCES:
        chance, bits = first, second if number == STATE else 0
    elif kind == 0x0F:
        field, bits = fighter_field(first), second
    elif kind == 0x10:
        over = second
    elif kind in (0x11, 0x13):          # the attacker or the target; doubled or the most
        number += second
    return number, chance, times, over, kinds, field, bits


def enemy_attacks(rom, records, reaches, steps, count):
    rows = []
    for number in range(count):
        # The first byte would say that it never misses, that a miss ends it, and how many pages are added to the first.
        flags, note, elements, _, own, *_ = record = rom.u8(records + 11 * number, 11)
        assert own == number and not flags
        reach, area = rom.u8(reaches + 2 * number, 2) if reaches else (ONE_ENEMY, 0)
        rows.append(step(rom.u8(steps + 12 * number, 12)) + [record[7], elements, reach, area, note >> 4 & 1])
    return rows


def build(rom, pack):
    named = [one for record in cut(rom.u8(0xCC1BEB, 11 * (TECHNIQUES + CHARACTERS)), 11)
             for one in record[5:8] if not one & 0x80]
    assert max(named) < STEPS
    pack.records('attack_steps', STEP, [step(one) for one in cut(rom.u8(0xCC213F, 12 * STEPS), 12)])
    pack.records('enemy_techniques', '29B', enemy_attacks(rom, 0xCC6FCA, 0xCC86C9,
                                                          0xCC7AC9, 255))
    pack.records('enemy_blows', '29B', enemy_attacks(rom, 0xCC88CA, 0, 0xCC89C6,
                                                     22))
    pack.records('added_effects', '7B', [effect(*one) for one in cut(rom.u8(0xCC2A05, 3 * 57), 3)])

    shapes = {0: 0, 4: 0, 1: 1, 2: 1, 3: 2, 5: 2, 6: 3}        # line, circle, triangle, row
    middles = {0: 0, 1: 1, 2: 1, 3: 0, 4: 2, 5: 3, 6: 3}       # first, target, second, the one who acts
    rows = [(0, 0, 0, 0)]
    for place in rom.u16(0xCC2AB0, 12)[1:]:
        count, shape, middle, size, _ = rom.u8(0xCC0000 + place, 5)
        assert count == 1
        rows.append((shapes[shape], middles[middle], size & 0x7F, size >> 7))
    pack.records('strike_areas', '4B', rows)


