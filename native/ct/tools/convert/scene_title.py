"""scene_title.py: the title: its pendulum, the word that slides in over the waves, and what is made of sprites."""
from convert.scene_program import Program, dots, map_cells, part_lists, whole, words

# packed pieces, by their places in the table
SPRITES, PICTURE, PENDULUM, WORD, COLOURS = 0x48, 0x45, 0x4B, 0x4E, 0x51

# enum TitleParts of data/scene_title_tables.h
UPPER_HALF, LOWER_HALF, LINE, FOOT, FOOT_REST, LATE_LINE = 0x603F, 0x60BC, 0x61B4, 0x6186, 0x61A7, 0x61D9
GROUPS, GROUP_SPEEDS = 0x5D5D, 0x5D67
GROUP_COUNT = 5


def build(rom, pack):
    program = Program(rom)
    pack.raw('title_sprite_tiles', dots(program.piece(SPRITES), 4), 64)
    pack.raw('title_picture_tiles', dots(program.piece(PICTURE), 4), 64)
    pack.raw('title_pendulum', map_cells(program.piece(PENDULUM)), 6)
    pack.raw('title_word', map_cells(program.piece(WORD)), 6)
    pack.numbers('title_colours', 'u16', words(whole(program.piece(COLOURS), 2)))
    lists = [program.parts(place, 's8', 's8') for place in (UPPER_HALF, LOWER_HALF, LINE, FOOT, FOOT_REST)]
    # the late one is a line about the licence
    lists.append(program.parts(LATE_LINE, large=True))
    lists += [program.parts(place, 's8', 's8') for place in program.u16(GROUPS, GROUP_COUNT)]
    part_lists(pack, 'title_parts', lists)
    pack.numbers('title_group_speeds', 'u16', program.u16(GROUP_SPEEDS, GROUP_COUNT))
