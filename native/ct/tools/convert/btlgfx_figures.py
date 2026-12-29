"""btlgfx_figures.py: numbers that the figures of a battle go by (src/data/btlgfx_figures_tables.h). Their tiles, poses
and animations are in field_figures.py."""
import struct


STATE_LOOKS, STATE_MARKS, TURNS, GLOWS, MOVES = 16, 8, 32, 14, 26


def build(rom, pack):
    # ---- states ----
    rows = rom.u8(0xCCF77F, STATE_LOOKS * 4)
    pack.raw('state_looks', bytes(rows), 4)
    marks = []
    for x, y, tile, attributes in zip(*[iter(rom.u8(0xCCF6D4, STATE_MARKS * 16))] * 4):
        marks.append(struct.pack('<2bHBB', x - 256 if x > 127 else x, y - 256 if y > 127 else y, tile
                                 | (attributes & 1) << 8,
                                 attributes >> 1 & 1, 0))
    pack.raw('state_marks', b''.join(marks), 4 * 6)
    pack.numbers('state_mark_frames', 'u8', rom.u8(0xCCF5FD, 7))
    places = rom.u16(0xCCF754, GLOWS)
    pack.raw('glow_colours', b''.join(rom.bytes(0xCE0100 + place, 62 * 2) for place in places), 62 * 2)
    pack.numbers('state_figure_colours', 'u16', rom.u16(0xCCF77B, 2))

    # ---- colours ----
    pack.numbers('pointer_colours', 'u16', rom.u16(0xD15980, 62))
    pack.raw('mark_colours', rom.bytes(0xD138F2, 6) + rom.bytes(0xD138FA, 6), 6)
    pack.raw('number_colours', rom.bytes(0xD14D80, 16), 8)
    pack.numbers('panel_colours', 'u16', rom.u16(0xFF9E0A, 3))

    # ---- moves ----
    across, down = (rom.u8(place, TURNS * 8) for place in (0xCCF494, 0xCCF594))
    pack.raw('hop_ways', bytes(step for pair in zip(across, down) for step in pair), 16)
    pack.raw('number_bounces', rom.bytes(0xD15E10, 56) + rom.bytes(0xD15E49, 56), 56)
    pack.raw('fallen_pictures', rom.bytes(0xD15F42, 28), 4)
    ways, facings = (rom.u8(place, TURNS) for place in (0xCCF414, 0xCCF434))
    pack.raw('path_turns', bytes(value for pair in zip(ways, facings) for value in pair), 2)
    squares, corners = (rom.s8(place, TURNS) for place in (0xCCF454, 0xCCF474))
    pack.records('path_looks', '6b', [(*squares[n * 8:n * 8 + 3], *corners[n * 8:n * 8 + 3]) for n in range(4)])
    kinds, routines = (rom.u8(place, MOVES) for place in (0xCCFB91, 0xCCFBAB))
    pack.raw('enemy_moves', bytes(value for pair in zip(kinds, routines) for value in pair), 2)
    pack.numbers('strikes_from_near', 'u8', rom.u8(0xCCF63C, 7))
    dots, delays = (rom.u8(place, 8) for place in (0xCCF4BC, 0xCCF5BC))
    pack.raw('speed_steps', bytes(value for pair in zip(dots, delays) for value in pair), 2)
    pack.raw('walk_pauses', rom.bytes(0xCCF544, 16), 4)

    # ---- the screen's shakes and flashes, and how an enemy vanishes ----
    pack.raw('shake_frames', rom.bytes(0xD1F69C, 16), 8)
    pack.raw('shake_layers', rom.bytes(0xD1F6AC, 8), 4)
    pack.raw('dissolve_fade', rom.bytes(0xCEEFE1, 9), 9)
    pack.numbers('dissolve_steps', 'u8', rom.u8(0xCEEFEA, 8))
    pack.raw('flash_times', rom.bytes(0xCEF126, 32), 4)
    pack.raw('flash_steps', rom.bytes(0xCEF146, 16), 2)

    # ---- names, and who is special ----
    pack.raw('special_enemies', rom.bytes(0xE1DE00, 40), 4)
    pack.numbers('enemy_names_hidden', 'u8', rom.u8(0xE1DE80, 251))
