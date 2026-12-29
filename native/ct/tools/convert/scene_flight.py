"""scene_flight.py: the ending flight: the lands under it by night and by day, the moon over the clouds, balloons,
fireworks and the flyer, the names, and the falling star of the last picture."""
from convert.scene_planes import wider
from convert.scene_program import PART, Program, dots, map_cells, part_lists, whole, words
from convert.scene_quilt import lowered, pack_strip, quilt
from convert.scene_race import strip

LAND, NIGHT_MAPS, DAY_MAP = 0x7E, (0x81, 0xD2), 0x84
NIGHT_COLOURS = 0x96
DAY_COLOURS = (0x99, 0x9C, 0x9F)
SPRITE_COLOURS, MORE_COLOURS = 0x90, 0x8A
SIDE, LARGER = 64, 4
FIREWORKS, FIREWORK_MOTIONS, MOTIONS, PAUSE = 0x87, 0x9C4E, 5, 0xA60A
BALLOONS, BALLOON_ORDER = 0xBD, 0xB4
READY, READY_PICTURES, READY_TILES = 0x9D25, 4, 0xD800
FLYER, FLYER_COLOURS = 0xD8, 0xA5
LINE, LARGE_LINES, SMALL_LINES, SMALL_PICTURES = 64, 32, 16, 17
MOON, MOON_MAP = 0xB7, 0xBA
CLOUDS, CLOUD_MAPS, CLOUD_COLOURS = 0xC6, (0xC9, 0xCC), 0x93
CLOUD_CELLS, CLOUD_ROWS, CLOUDS_LONG, CLOUD_LINES = 32, (4, 6), 1024, 16  # a map's cells; dots; colours of a palette
CLOUD_PALETTES, SKY_FROM = (1, 2), 42   # near and far; the far one's colours from here on are the sky's
STAR_DUST, STAR_COLOURS, DUST_COLOURS, STAR = 0xC0, 0xA2, 0xAB, 0xA1E2
NAMES, NAMES_END = 0xA651, 0xAB1A


def flyer_tiles(picture):
    """The flyer from above and in seventeen steps of a half turn, all 32 dots wide: tiles in rows of sixteen, a
    picture beside the other."""
    rows = []
    at = 0
    for lines, pictures in ((LARGE_LINES, 1),) + 4 * ((SMALL_LINES, 4),) + ((SMALL_LINES, 1),):
        for line in range(lines):
            row = b''.join(picture[at + (n * lines + line) * LINE:][:32] for n in range(pictures))
            rows.append(row + bytes(128 - len(row)))
        at += pictures * lines * LINE
    return b''.join(b''.join(rows[top + line][column:column + 8] for line in range(8))
                    for top in range(0, len(rows), 8) for column in range(0, 128, 8))


def fireworks(program):
    """Motions, each a list of frames and pictures; the pictures; the motion that is nothing but a pause comes last."""
    steps, starts, places = [], [0], []
    for place in [place for place in program.u16(FIREWORK_MOTIONS, MOTIONS)] + [PAUSE]:
        at = place + 2
        while program.u8(at)[0] != 0:
            picture = program.u16(at + 1)[0]
            if picture not in places:
                places.append(picture)
            steps += [program.u8(at)[0], places.index(picture)]
            at += 3
        starts.append(len(steps) // 2)
    return steps, starts, [program.parts(place, 's8', 's8', large=True) for place in places]


def wide_clouds(program, pack):
    """For a wide window: both rows of clouds so long that nothing is there twice."""
    tiles, colours = dots(program.piece(CLOUDS), 4), words(program.plain(96, CLOUD_COLOURS))
    near, far = (strip(words(program.piece(one)), range(rows), tiles, CLOUD_LINES)
                 for one, rows in zip(CLOUD_MAPS, CLOUD_ROWS))
    skies = [row[0] if len(set(row)) == 1 else SKY_FROM for row in far]
    heads = [next(y for y in range(len(far)) if far[y][x] < SKY_FROM) for x in range(8 * CLOUD_CELLS)]

    def colour_of(dot):
        return colours[dot] if dot else None

    def far_at(x, height):
        return [skies[y] if y - height < heads[x] else far[y - height][x] for y in range(len(far))]

    pack_strip(pack, 'cloud_wide_map', quilt(lowered(near), 4 * CLOUD_CELLS, colour_of, CLOUDS_LONG, 20, (24, 70),
                                             range(0, 14, 2), number=2, plainly=40), CLOUD_PALETTES[0], CLOUD_LINES)
    pack_strip(pack, 'cloud_wide_far_map', quilt(far_at, 2 * CLOUD_CELLS, colour_of, CLOUDS_LONG, 14, (14, 44),
                                                 range(9), number=2, plainly=20), CLOUD_PALETTES[1], CLOUD_LINES)


def build(rom, pack):
    program = Program(rom)
    pack.raw('flight_land_tiles', program.piece(LAND), 64)
    pack.raw('flight_night_map', b''.join(program.piece(one) for one in NIGHT_MAPS))
    pack.numbers('flight_day_map', 'u8', wider(program.piece(DAY_MAP), SIDE, LARGER, 2, 60))
    pack.numbers('flight_night_colours', 'u16', words(program.plain(256, NIGHT_COLOURS)))
    pack.numbers('flight_day_colours', 'u16', sum((words(program.plain(256, one)) for one in DAY_COLOURS), []))
    pack.numbers('flight_sprite_colours', 'u16', words(program.plain(64, SPRITE_COLOURS)))
    pack.numbers('flight_more_colours', 'u16', words(program.piece(MORE_COLOURS)))

    pack.raw('firework_tiles', dots(program.piece(FIREWORKS), 4), 64)
    steps, starts, lists = fireworks(program)
    pack.numbers('firework_steps', 'u8', steps)
    pack.numbers('firework_motions', 'u16', starts)
    part_lists(pack, 'firework_parts', lists)

    tiles = dots(whole(program.piece(BALLOONS), 32), 4)
    # some of the order's numbers lie behind the last tile: they are empty
    ordered = [tiles[64 * tile:64 * tile + 64].ljust(64, b'\0') for tile in program.piece(BALLOON_ORDER)]
    ready = [program.u16(READY + 8 * n, 4) for n in range(READY_PICTURES)]
    pack.raw('ready_tiles', b''.join(ordered), 64)
    pack.numbers('ready_tile_starts', 'u16', [(tile - READY_TILES) // 32 for tile, _, _, _ in ready] + [len(ordered)])
    pack.numbers('ready_sizes', 'u16', [size for _, _, wide, high in ready for size in (wide, high)])
    part_lists(pack, 'ready_parts', [program.parts(place, large=True) for _, place, _, _ in ready])

    pack.raw('flyer_tiles', flyer_tiles(program.piece(FLYER)), 64)
    pack.numbers('flyer_colours', 'u16', words(program.plain(32, FLYER_COLOURS)))

    pack.raw('moon_tiles', whole(b''.join(bytes((two & 15, two >> 4)) for two in program.piece(MOON)), 64), 64)
    pack.raw('moon_map', program.piece(MOON_MAP))
    pack.raw('cloud_tiles', dots(program.piece(CLOUDS), 4), 64)
    pack.raw('cloud_map', map_cells(program.piece(CLOUD_MAPS[0])), 6)
    pack.raw('cloud_far_map', map_cells(program.piece(CLOUD_MAPS[1])), 6)
    wide_clouds(program, pack)
    pack.numbers('cloud_colours', 'u16', words(program.plain(96, CLOUD_COLOURS)))

    dust = program.piece(STAR_DUST)                    # of 4 colours
    pack.raw('star_dust_tiles', dots(b''.join(dust[at:at + 16] + bytes(16) for at in range(0, len(dust), 16)), 4), 64)
    pack.numbers('falling_star_colours', 'u16', words(program.plain(32, STAR_COLOURS)))
    pack.numbers('star_dust_colours', 'u16', words(program.plain(32, DUST_COLOURS)))
    pack.records('falling_star', PART, program.parts(STAR, 's8', 's8', clipped=True))
    pack.numbers('flight_names', 'u8', program.u8(NAMES, NAMES_END - NAMES))
