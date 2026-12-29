"""field_figures.py: what everybody on a place's map looks like (src/data/field_figures_tables.h): the figures' tiles, the poses
put together from them, the animations, the colours, and who has which.

The cartridge has four lists of 256 places in bank E4: tiles, poses, animations' poses and their times. A record of looks names
an entry of each.
"""
import struct

from .pictures import tiles


FIGURES, POSE_SETS, ANIMATIONS, COLOURS = 248, 231, 192, 253
SPRITES = (4, 8, 12, 24)                        # by the two bits of a figure's size
CHARACTER_TILES = 7                             # these are not packed
TILE, FLIPPED = 0x7FF, 0x4000
POSES_FROM, POSES_END = 0x3000, 0xA800          # the animations' poses in bank E4, and behind them their times
TIMES_END = 0xCD00


def sprite_words(size, sprite):
    """The words of a pose that are the four tiles of one of its sprites: upper left, upper right, lower left, lower right.
    A pose lists its tiles in rows of 16, but in rows of 8 where there are only four sprites side by side."""
    if size == 0:
        upper, below = sprite * 2, 8
    elif size == 2:
        upper, below = sprite // 4 * 16 + sprite % 4 * 2, 8
    else:
        upper, below = sprite // 8 * 32 + sprite % 8 * 2, 16
    return upper, upper + 1, upper + below, upper + below + 1


def pose_set(rom, place, size, count):
    """A PoseSprite (src/data/field_figures_tables.h) for each sprite of each pose."""
    sprites = SPRITES[size]
    long = sprites * 10
    out = bytearray()
    for pose in range(count):
        at = place + pose * long
        words = rom.u16(at, sprites * 4)
        apart = rom.s8(at + sprites * 8, sprites * 2)
        for sprite in range(sprites):
            out += struct.pack('<2b4H', apart[sprite * 2], apart[sprite * 2 + 1],
                               *(words[n] & (TILE | FLIPPED) for n in sprite_words(size, sprite)))
    return bytes(out)


def build(rom, pack):
    tile_places, pose_places = rom.u24(0xE42000, 256), rom.u24(0xE42300, 256)
    poses_at, times_at = rom.u16(0xE42600, ANIMATIONS + 1), rom.u16(0xE42800, ANIMATIONS)
    looks = [rom.u8(place + n * step, step) for place, step, count in
             ((0xE4F000, 5, 7), (0xE4F023, 5, 256), (0xE4F600, 10, 256)) for n in range(count)]

    # ---- tiles ----
    starts = sorted(set(tile_places[:FIGURES] + pose_places[:POSE_SETS]))

    def room(place):
        """Bytes up to the next thing there, or the bank's end."""
        end = (place & 0xFF0000) + 0x10000
        return min([start for start in starts if start > place] + [end]) - place

    blocks = []
    for figure in range(FIGURES):
        place = tile_places[figure]
        if figure < CHARACTER_TILES:
            data = rom.bytes(place, min(room(place), (TILE + 1) * 32) & ~31)
        else:
            data = rom.unpack(place)
            data += bytes(-len(data) % 32)
        blocks.append(tiles(data, 4))
    pack.blocks('figure_tiles', blocks)

    # ---- poses: a set is there once for every size it is used in ----
    animation_poses = rom.bytes(0xE40000 + POSES_FROM, POSES_END - POSES_FROM)
    sets, number_of = {}, {}
    for look in looks:
        size, animation = look[4] & 3, look[3]
        listed = rom.u8(0xE40000 + poses_at[animation], poses_at[animation + 1] - poses_at[animation])
        most = max([pose for pose in listed if pose != 0xFF], default=0) + 1
        key = (look[1], size)
        sets[key] = max(sets.get(key, 0), most, min(256, room(pose_places[look[1]]) // (SPRITES[size] * 10)))
    first = {}
    for poses, size in sorted(sets):
        first.setdefault(poses, size)
    order = [(n, first.get(n)) for n in range(POSE_SETS)] + [key for key in sorted(sets) if first[key[0]] != key[1]]
    for number, key in enumerate(order):
        number_of[key] = number
    pack.blocks('figure_poses', [b'' if size is None else pose_set(rom, pose_places[n], size, sets[n, size])
                                 for n, size in order])

    # ---- animations ----
    pack.records('figure_animations', '3H', [(poses_at[n] - POSES_FROM, poses_at[n + 1] - poses_at[n] >> 2,
                                              times_at[n] - POSES_END) for n in range(ANIMATIONS)])
    pack.raw('figure_animation_poses', animation_poses)
    pack.raw('figure_animation_times', rom.bytes(0xE40000 + POSES_END, TIMES_END - POSES_END))

    # ---- colours and looks ----
    pack.raw('figure_colours', rom.bytes(0xE40000, COLOURS * 24), 24)

    def look_row(look):
        return look[0], look[2], number_of[look[1], look[4] & 3], look[3], look[4] & 3, look[4] & 0xFC

    rows = [look_row(look) for look in looks]
    pack.records('character_looks', '2BH2BBx', rows[:7])
    pack.records('person_looks', '2BH2BBx', rows[7:263])
    pack.records('enemy_looks', '2BH2BBx', rows[263:])
    # The rest of an enemy's record is for the battle's display.
    pack.records('enemy_bodies', '2b4B', [(*rom.s8(0xE4F600 + n * 10 + 5, 2), look[7], look[8], look[9] & 7, look[9] >> 4)
                                          for n, look in enumerate(looks[263:])])
