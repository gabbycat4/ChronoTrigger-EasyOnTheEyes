"""battle_party.py: growth, waits, the battles that play by themselves (src/data/battle_party_tables.h)."""
from convert.items import NONE, cut

CHARACTERS, MEMBERS, SHOWS = 7, 3, 3
MENU_WAITS, MENU_ANSWERED = 1, 3
ORDER_NONE, ORDER_TECHNIQUE = 0, 2
BANK = 0xFD0000


def order(of):
    """One member's order: menu, kind, target, two partners, number."""
    menu, kind, _, target, _, partners, number = of
    if menu != 0x41:
        assert menu == 0x01
        return MENU_WAITS, ORDER_NONE, 0, NONE, NONE, 0
    assert kind & 0xF0 == 0x20
    both = [NONE if one == 0x0F else one for one in (partners & 0x0F, partners >> 4)]
    return MENU_ANSWERED, ORDER_TECHNIQUE, target, *both, number


def build(rom, pack):
    for name, place in (('hit_point_gains', 0xCC258A), ('magic_point_gains', 0xCC25C2)):
        pack.records(name, '8B', cut(rom.u8(place, 8 * CHARACTERS), 8))
    rows = [(power, stamina, speed, magic, accuracy, evasion, magic_defence)
            for power, stamina, speed, accuracy, evasion, magic, magic_defence
            in cut(rom.u8(0xCC25FA, 7 * CHARACTERS), 7)]
    pack.records('growth_of_characters', '7B', rows)
    pack.numbers('experience_for_level', 'u16', rom.u16(0xCC2632, 100))
    pack.records('points_for_technique', '8H', cut(rom.u16(0xCC26FA, 8 * CHARACTERS), 8))
    pack.records('wait_added_by_speed', '16b', cut(rom.s8(0xCC2E31, 8 * 16), 16))
    rows = [rom.u16(BANK + at, 4 * CHARACTERS) for at in rom.u16(0xFDB99C, SHOWS)]
    pack.records('show_points', f'{4 * CHARACTERS}H', rows)
    rows = [[byte for one in cut(rom.u8(BANK + at, 7 * MEMBERS), 7) for byte in order(one)]
            for at in rom.u16(0xFDB957, SHOWS)]
    pack.records('show_orders', f'{6 * MEMBERS}B', rows)
    pack.numbers('battle_random_numbers', 'u8', rom.u8(0xFDBA61, 256))


