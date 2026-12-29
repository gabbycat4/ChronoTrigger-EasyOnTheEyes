"""scene_core.py: what all scenes share: the scripts of their two objects, the sines, the letters made of sprites."""
import struct

from convert.scene_program import PART, Program

SINES = 0xC0F900                        # 1024 sizes without sign, a full turn

# enum SceneRoutine of data/scene_core_tables.h from 1 on, by their places in the US program
ROUTINES = """
3176 347A 3495 34AB 34C2 34E3 3749 3754 37FA 380B 3843 388B 3D72 3F59 416D 424D 4283 428B 42BD 42CE 4339 43F2
4447 449C 44CE 44FE 4643 464D 4677 4755 485D 4D0D 4F54 5221 55F9 5640 564D 5654 56A9 56EB 579B 5855 5B99 5BBF
5BCF 5C57 5C98 5D01 5D20 5D32 5D71 5DA7 5DB4 5DE9 5E1E 5FFE 6212 63D5 63F5 63FE 6403 6422 6439 64BF 65DD 66DD
6844 69AF 6A23 6A51 6A74 6A97 6BE5 7193 7286 72FF 7325 737E 73AA 73C6 76A5 7721 783C 7868 78AB 79F8 7A35 7BF2
7ED1 7EE8 7F58 7FC4 7FCB 8079 81C4 81F1 8205 824A 82F5 831F 835B 8790 87CC 8850 891B 89C0 8A01 8AF5 8B52 8BAF
8C05 8C14 8CD0 8D56 8DF3 8E44 8E88 9080 90C1 96FB 9702 9897 98AC 98F6 98FB 9900 9919 992A 996F 997D 999C 99B5
99FA 9A0C 9ABD 9AF3 9B4F 9BF9 9C58 9CE2 9D45 9D48 9DBC 9E19 9E2B 9E7B 9EFC 9F2B 9F39 9F47 9F73 9F8A 9FA9 9FC8
9FEA
""".split()

# where the scripts begin: enum SceneScript, in its order
SCRIPTS = (
    0x5B05, 0x5B51,                                                     # title
    0x552A, 0x5568, 0x5604, 0x5635,                                     # turning picture
    0x633D, 0x63A6,                                                     # future refused
    0x7157, 0x71A5, 0x72A4, 0x72C3, 0x72E4, 0x72FC,                     # whirl
    0x6902, 0x693A, 0x6898, 0x68A1,                                     # warp
    0x7C73, 0x7CF3,                                                     # craft
    0x3F14, 0x400A, 0x3F6A, 0x3FAC, 0x404D, 0x40C3, 0x415E, 0x41A6, 0x4211,     # race
    0x90CF, 0x9341, 0x9450, 0x97A6, 0x9613, 0x970F, 0x9317,             # ending flight
    0x93E3, 0x9417,                                                     # staff roll
)

(SET, ADD, SET_FROM, ADD_FROM, LOOP, LOOP_FRAMES, RUN, FRAME_TASK, NO_FRAME_TASK, BLANK_TASK, NO_BLANK_TASK, PUT,
 OTHER_WORD, OTHER_SCRIPT, SCREEN, CALL, RETURN, WAIT_MARK, SOUND, FRAME_ENDS, GO_ON_NEXT_FRAME, GO_ON,
 SCENE_ENDS) = range(23)

OBJECTS = (0x0A00, 0x0B00)              # the pages of the two objects' words
SCRIPT_PLACE = 0x20
# enum SceneNumber: what a script writes outside of its objects
NUMBERS = (0x21, 0x44, 0x49, 0x4A, 0x4B, 0x4C, 0x4E, 0x64, 0x6B, 0x6E, 0x72, 0x7B, 0x7D, 0x7F, 0x81, 0x85, 0x9F, 0xA3,
           0x350, 0x384, 0x38A, 0x38C, 0x38D, 0x38E, 0x390, 0x396, 0x521, 0x523)
# enum SceneScreen: the picture's settings a script changes
SCREEN_SETTINGS = (0x1A, 0x25, 0x26, 0x27, 0x2C, 0x2D, 0x2E, 0x31, 0x33)


class Reader:
    """Follows the scripts from their beginnings and gives each command a number."""

    def __init__(self, program):
        self.program = program
        self.found = {}                 # the commands by place

    def follow(self, place):
        program, todo = self.program, [place]
        while todo:
            at = todo.pop()
            while at not in self.found:
                at, ends, others = self.command(program, at)
                todo += others
                if ends:
                    break

    def command(self, program, at):
        """Notes one command: (does, word, value, target place or None). Gives the next place, whether the script
        does not go on there, and the places it leads to."""
        code = program.u8(at)[0]
        word = lambda n: program.u16(at + n)[0]
        byte = lambda n: program.u8(at + n)[0]
        number = lambda n: program.s16(at + n)[0]
        size, ends, target = 1, False, None
        if code < 0x80:
            kind, one = code & 0xF0, code & 0x0F
            if kind & 0x20:
                size, note = 2, (SET_FROM if kind == 0x20 else ADD_FROM, one, (byte(1) & 0x1E) >> 1)
            else:
                size, note = 3, (SET if kind == 0 else ADD, one, number(1))
        elif code < 0xA0:
            size, note, target = 5, (LOOP if code < 0x90 else LOOP_FRAMES, code & 0x0F, word(1)), word(3)
        elif code == 0xF0:
            size, note = 3, (RUN, 0, self.routine(word(1)))
        elif code == 0xF1:
            size, note = 4, self.put(word(1), byte(3))
        elif code == 0xF2:
            if word(1) in [page + SCRIPT_PLACE for page in OBJECTS]:
                size, note, target = 5, (OTHER_SCRIPT, OBJECTS.index(word(1) - SCRIPT_PLACE), 0), word(3)
            else:
                size, note = 5, self.put(word(1), number(3))
        elif code == 0xF3:
            size, note, target = 3, (CALL, 0, 0), word(1)
        elif code == 0xF4:
            note, ends = (RETURN, 0, 0), True
        elif code == 0xF5:
            size, note = 2, (WAIT_MARK, 0, byte(1))
        elif code == 0xF6:
            size, note = 5, (SOUND, byte(1), struct.unpack('<h', bytes(program.u8(at + 2, 2)))[0])
            self.found[at] = note + (byte(4), None)
            return at + size, False, []
        elif code in (0xF7, 0xF8, 0xF9, 0xFA):
            does = {0xF7: NO_BLANK_TASK, 0xF8: BLANK_TASK, 0xF9: NO_FRAME_TASK, 0xFA: FRAME_TASK}[code]
            size, note = 3, (does, 0, self.routine(word(1)))
        elif code == 0xFB:
            size, note = 3, (SCREEN, SCREEN_SETTINGS.index(byte(2)), byte(1))
        elif code == 0xFC:
            note = (FRAME_ENDS, 0, 0)
        elif code in (0xFD, 0xFE):
            note, target, ends = (GO_ON_NEXT_FRAME if code == 0xFD else GO_ON, 0, 0), word(1), True
        elif code == 0xFF:
            note, ends = (SCENE_ENDS, 0, 0), True
        else:
            raise ValueError('no script command at %04X' % at)
        self.found[at] = note + (0, target)
        # the race's first script goes on where chance sends it
        if note[0] == RUN and ROUTINES[note[2] - 1] == '3F59':
            ends = True
        return at + size, ends, [] if target is None else [target]

    def routine(self, place):
        return ROUTINES.index('%04X' % place) + 1

    def put(self, place, value):
        for number, page in enumerate(OBJECTS):
            if page <= place < page + SCRIPT_PLACE:
                return OTHER_WORD, number << 4 | (place - page) >> 1, value
        return PUT, NUMBERS.index(place), value


def scripts(pack, program):
    reader = Reader(program)
    for place in SCRIPTS:
        reader.follow(place)
    places = sorted(reader.found)
    number = {place: n for n, place in enumerate(places)}
    rows = []
    for place in places:
        does, word, value, last, target = reader.found[place]
        rows.append((does, word, value, last if target is None else number[target]))
    pack.records('scene_scripts', 'BBhH', rows)
    pack.numbers('scene_script_starts', 'u16', [number[place] for place in SCRIPTS])


def letters(pack, program):
    """Those of sprites: a width and a tile for each code from the letter A on."""
    first, count = 0x41, 32               # behind Z a stop, nothing, and four pairs of letters in one
    pack.numbers('scene_letter_widths', 'u8', program.u8(0x662F + first, count))
    pack.numbers('scene_letter_tiles', 'u8', program.u8(0x664F + first, count))


def digits(pack, program):
    """The five sprites a number is drawn with, the last digit's first."""
    pack.records('scene_digits', PART, [program.part(0x3A7E + 4 * n) for n in range(5)])


def build(rom, pack):
    program = Program(rom)
    scripts(pack, program)
    letters(pack, program)
    digits(pack, program)
    pack.numbers('scene_sines', 'u8', rom.u8(SINES, 1024))
