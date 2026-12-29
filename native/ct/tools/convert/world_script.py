"""world_script.py: the scripts of the world maps, as steps of numbers (data/world_script_tables.h), and the pictures of
what goes about on them."""
import os
import re

WORLD_BANK, ENGINE_BANK, PICTURE_BANK = 0x7F, 0xC2, 0xC3
FIRST_STORED = 0x0400                   # where the program unpacks a world's scripts to
UNPACKED = 0x9000                       # and what a script asks for
RECORDS, PLACES, SCRIPTS = 0xC6FD00, 0xC6FFC0, 0xC6FFE0
RECORD_PLACES, RECORD_SCRIPTS = 21, 22
PICTURE_LIST, PICTURES = 0xC3E000, 166
MARK_PICTURES, NAME_PARTS = (0xC26A18, 0xC26A20), 0xC257C7
NAME_PART_COUNT = 6
FIRST_WORLD, WORLDS, NO_STEP = 0x1F0, 8, 0xFFFF

# enum WorldEngineScript, in its order
ENGINE_SCRIPTS = (0x2EC1, 0x2EC4, 0x2EC7, 0x2ED0, 0x31A8, 0x4A9B, 0x4AAD, 0x4B8C, 0x4C8F, 0x69F8, 0x69FF, 0x6A0A, 0x74B3,
                  0x74B8, 0x7504, 0x74AE)
TRAIL_SCRIPT = 0x4C48                   # the Epoch's trail: it reads the way it was left with
GROUND_SCRIPT = 0x159E                  # of the first world: the one whose numbers are the tilted ground's

# The commands by number, with their bytes; behind a second colon where in them a jump's distance is.
COMMANDS = [entry.split(':') for entry in """
Reset:1 Palette:2 Depth:2 Upload:10 Colours:6 OpenMap:5 Halt:1 SetTile:5 TakeOver:4 StartScript:4 Clear:2 Up:2 Down:2 Set:3
SetBits:3 ClearBits:3 ClearByte:3 UpByte:3 DownByte:3 SetByte:4 SetByteBits:4 ClearByteBits:4 CopyOut:4 CopyIn:4 CopyField:3
CopyByte:5 GoTo:3 Loop:3:2 IfZero:3:2 IfNotZero:3:2 IfNot:4:3 If:4:3 IfBits:4:3 IfNoBits:4:3 IfByteZero:4:3 IfByteNotZero:4:3
IfByteNot:5:4 IfByte:5:4 IfByteBits:5:4 IfNoByteBits:5:4 FadeOut:2 FadeIn:2 IntoBlocks:3 FromBlocks:3 SetPlace:5 Skip:2
SpeedAcross:5 SpeedDown:5 SetPicture:2 Move:2 ScrollMap:2 SendTiles:8 Run:3 StartObject:3 Call:3 Return:1 Wait:2 Show:2
StopIfOlder:3 Sound:3 SoundOther:3 SongIfFree:2 DrawLayer:2 GoAcross:5 GoDown:5 HaltAgain:1 StartObjectKept:3
StartScriptKept:4 PlaceOn:3 PlaceOff:3 Add:3 Take:3 AddByte:4 TakeByte:4 Song:2 SoundAny:5 IfByteBelow:5:4 IfByteFrom:5:4
RunFar:4 CopyTiles:9 ShowTile:5 ScrollLayer:3 End:1""".split()]
LAST = ('End', 'Return', 'GoTo')

# enum WorldRoutine by their places in the US program, with the number that belongs to some; None: nothing is left to do
ROUTINES = {
    0x26A8: None, 0x27DE: None, 0x6400: None, 0x7B9F: None,
    0x2F0F: 'REGION_SONG', 0x48A9: 'EPOCH_SHOW_WAY', 0x48CD: 'EPOCH_LEAP_AHEAD', 0x65B2: 'ERA_TILE_MAP',
    0x68F4: 'ERA_BACKDROP', 0x754D: 'PLACE_BELOW', 0x7575: 'PLACE_BELOW_AT_SPOT', 0x7598: 'PICK_SPEED', 0x786F: 'KEEP_PARTY',
    0x78A1: 'IS_ON_SCREEN', 0x7911: 'CIRCLE', 0x7957: 'START_WINDOW_2', 0x7981: 'SECOND_CIRCLE', 0x79C8: 'SPEED_UP_DOWN',
    0x79E0: 'NUDGE_RIGHT', 0x7A0C: 'PLACE_IN_FIRST_SQUARE', 0x7A31: 'PLACE_IN_SECOND_SQUARE', 0x7A56: 'NOISE_START',
    0x7AAF: 'NOISE_MOVE', 0x7ADA: 'NOISE_SHOW', 0x7AEB: 'NOISE_REST', 0x7AFC: 'ASK_TILES', 0x7B20: 'ASK_LAYER_3',
    0x7B44: 'FLAG_A', 0x7B4F: 'FLAG_B', 0x7B5A: ('ASK_SPRITES', 3), 0x7BC4: 'ASK_FLAG', 0x7BD1: 'SONG_PLAYING',
    0x7BD8: 'MAKE_BLOCK_PATTERN', 0x7C48: 'BYTE_A', 0x7C4F: 'BYTE_B', 0x7C56: 'SWAY_START', 0x7C97: 'HEAVE_START',
    0x7CD8: 'SWAY_MOVE', 0x7D5E: 'HEAVE_MOVE',
}
FAR_ROUTINES = {
    0xE000: 'START_WINDOW_1', 0xE028: ('ASK_SPRITES', 2), 0xE04D: ('ASK_COLOURS', 1), 0xE072: 'LIGHT_START',
    0xE101: 'PLACE_ON_RIM', 0xE170: 'GROUND_LIGHT_START', 0xE1FF: 'GROUND_LIGHT_MOVE', 0xE237: 'ASK_STORY_NUMBER',
    0xE241: 'WIPE_START', 0xE27E: 'WIPE_STEP', 0xE2AF: 'CLEAR_SHARED', 0xE2B5: 'DRIFT_FASTER', 0xE318: 'START_WINDOW_1',
    0xE340: 'START_WINDOW_2', 0xE368: 'FLAT_CIRCLE_1', 0xE391: 'FLAT_CIRCLE_2', 0xE448: 'START_WINDOW_1',
    0xE470: 'START_WINDOW_2', 0xE498: 'LONG_CIRCLE_1', 0xE4BE: 'LONG_CIRCLE_2', 0xE568: 'LIGHT_MOVE',
    0xE595: 'LAYER_1_HEAVE_START', 0xE5C5: 'LAYER_1_HEAVE_MOVE', 0xE63D: 'KEEP_SONG_IN_BATTLE',
    0xE644: 'CHANGE_SONG_IN_BATTLE', 0xE64A: ('ASK_SPRITES', 13), 0xE66F: ('ASK_COLOURS', 2), 0xE694: 'PLACE_IN_VIEW',
    0xE77F: 'SPEED_UP_BY_SLOT', 0xE7FA: 'DRAW_WORLD_SMALL', 0xE90F: 'GROUND_START', 0xE9F5: 'GROUND_DRAW',
    0xEE23: 'GROUND_TURN', 0xEE31: 'STORY_BYTE',
}
# those that are given a number in the byte at 0, or in the word at 8
GIVEN_BYTE = ('SONG_PLAYING', 'BYTE_A', 'BYTE_B', 'STORY_BYTE')
GIVEN_BLOCK = ('ASK_TILES', 'ASK_LAYER_3')
GIVEN_WORD = ('GROUND_TURN',)

# enum WorldObjectKind by the places of their routines
OBJECTS = {
    0x2F94: 'MUSIC', 0x309E: 'TRAVEL', 0x3264: 'PLACE_WATCH', 0x5628: 'PLACE_NAME', 0x3404: 'LEADER', 0x3AE2: 'FOLLOWER',
    0x42DD: 'EPOCH', 0x495E: 'EPOCH_SHADOW', 0x49CF: 'AIR_PLACE_WATCH', 0x4CC5: 'DACTYL', 0x504B: 'DACTYL_SHADOW',
    0x5097: 'WING_DACTYL', 0x5494: 'WING_SHADOW', 0x75C3: 'LAYER_3_DRIFT', 0x75FD: 'LAYER_3_WAVE_DRIFT',
    0x7652: 'LAYER_3_WAVE', 0x7702: 'LAYER_3_SLIDE', 0x7759: 'LAYER_3_INTERLACE', 0x77F2: 'LAYER_3_SLIDE_FAST',
    0x7849: 'LAYER_1_CREEP', 0x67FA: 'ERA_PARTY', 0x683B: 'ERA_CRAFT', 0x68A3: 'ERA_NAME',
}

# enum WorldColours by where the program keeps them: the first line of each, how many, the set, and which of its lines it is
COLOURS = ((0x7EC000, 48, 'BESIDE', 0), (0x7EC600, 16, 'OF_ALL', 0), (0x7F8C00, 8, 'ASKED_FOR', 0),
           (0x7F8D00, 8, 'OF_WORLD', 8), (0xC6F5E0, 3, 'FIXED', 0))

# Bytes of the program's memory whose names are enum WorldValue's. Words: the place of the lower byte.
BYTES = {
    0x0000: 'ANSWER', 0x0041: 'MAIN', 0x0042: 'SUB', 0x0043: 'WINDOW_MAIN', 0x0044: 'WINDOW_SUB', 0x0047: 'FIXED_BLUE',
    0x0048: 'FIXED_RED', 0x0049: 'FIXED_GREEN', 0x001E: 'MODE', 0x00F0: 'BUTTONS', 0x00F1: 'OTHER_BUTTONS', 0x0102: 'PLACE_X',
    0x0103: 'PLACE_Y', 0x0104: 'PARTY_WAY', 0x027C: 'MAIN_STATE', 0x027E: 'TRAVEL_BY', 0x027F: 'TRAVEL_BY_BEFORE',
    0x028F: 'CRAFT', 0x0294: 'EPOCH_STATUS', 0x029E: 'DACTYL_STATUS', 0x1B30: 'CHANCE', 0x1B43: 'EVENT_OVER', 0x1B48: 'MARK',
    0x1B58: 'PLACE_NAME', 0x1BA6: 'STORY_POINT', 0x1BF7: 'STILL',
}
WORDS = {
    0x0100: 'PLACE', 0x0290: 'EPOCH_X', 0x0292: 'EPOCH_Y', 0x029F: 'WORLD_OF_EPOCH', 0x02A2: 'AIR_PLACE_X',
    0x02A4: 'AIR_PLACE_Y', 0x02AF: 'CHOSEN_TIME', 0x1BF1: 'MOVED_X', 0x1BF3: 'MOVED_Y', 0x00E3: 'LAYER_1_COLUMN',
    0x00E5: 'LAYER_2_COLUMN', 0x00E7: 'LAYER_1_ROW', 0x00E9: 'LAYER_2_ROW', 0x0920: ('COLOUR', 0), 0x0922: ('COLOUR', 1),
    0x0924: ('COLOUR', 2), 0x0926: ('COLOUR', 3),
}
RUNS = ((0x1B9B, 11, 'REGION_SONG'), (0x1BA3, 3, 'PARTY_MEMBER'), (0x1BA7, 16, 'EVENT_FLAGS'))
# written for the original's machine alone: the flag to send the colours, the sprites' own register,
# the windows' left edge, which is always the picture's, and what the small world and the rim are read from
NOTHING_LEFT = {0x003B, 0x004C, 0x2101} | set(range(0x0010, 0x001B)) | {0x0020, 0x0021, 0x0026, 0x0027, 0x0034, 0x0036}

# The slot's bytes
NUMBERS_FROM, NUMBERS, LOOP_BYTE = 34, 16, 30
WAY = 40
GROUND_BYTES = {26: 'GROUND_TILT', 36: 'GROUND_SIZE', 42: 'GROUND_X', 44: 'GROUND_Y'}
LOOK, TILE_LOW, TILE_HIGH, X_LOW, X_HIGH, Y_LOW, Y_HIGH = 15, 16, 17, 20, 21, 24, 25
LOOK_BITS = {0x01: 'IN_FRONT', 0x40: 'STOPPED', 0x80: 'ON_MAP'}
TILE_BITS = {0x40: 'LARGE', 0x80: 'UNSORTED'}


def enums():
    """The numbers of all enums in the header, by name."""
    path = os.path.join(os.path.dirname(__file__), '..', '..', 'src', 'data', 'world_script_tables.h')
    with open(path) as f:
        text = re.sub(r'/\*.*?\*/', '', f.read(), flags=re.S)
    numbers = {}
    for body in re.findall(r'enum(?: \w+)?\s*\{(.*?)\}', text, flags=re.S):
        next_number = 0
        for entry in body.split(','):
            name, _, value = (part.strip() for part in entry.partition('='))
            if not name:
                continue
            if value:
                next_number = eval(value, {'__builtins__': {}}, numbers)
            numbers[name] = next_number
            next_number += 1
    return numbers


def signed(byte):
    return byte - 256 if byte & 0x80 else byte


def leads_to(name, data, jump, at):
    """The place of the other step a command names, if it names one."""
    if name == 'GoTo':
        return (data[1] | data[2] << 8) + 1     # a jump names the byte before
    if name in ('Call', 'TakeOver', 'StartScript', 'StartScriptKept'):
        return data[1] | data[2] << 8
    return at + signed(data[int(jump[0])]) if jump else None


class Script:
    """Follows scripts through one bank and turns them into steps."""

    def __init__(self, get, bank, number, first_label):
        self.get, self.bank, self.number = get, bank, number
        self.found, self.labels = {}, set()
        self.first_label = first_label      # what this bank's places are told apart by from another's

    def follow(self, start):
        todo = [start]
        self.labels.add(start)
        while todo:
            at = todo.pop()
            while at not in self.found:
                data = self.get(at)
                name, size, *jump = COMMANDS[data[0]]
                size = int(size)
                command = (name, data[:size])
                self.found[at] = command + (size,)
                target = leads_to(name, data, jump, at)
                if target is not None:
                    self.labels.add(target)
                    todo.append(target)
                if name in LAST or name in ('Show', 'Wait', 'Move') and data[1] == 0:
                    break
                at += size

    def reached(self, start):
        """What one object does that starts there."""
        seen, todo = set(), [start]
        while todo:
            at = todo.pop()
            while at not in seen and at in self.found:
                seen.add(at)
                name, data, size = self.found[at]
                jump = COMMANDS[data[0]][2:]
                if name in ('GoTo', 'Call') or jump:
                    todo.append(leads_to(name, data, jump, at))
                if name in LAST:
                    break
                at += size
        return seen

    # ---- names ----

    def value(self, name, further=0):
        return self.number['VALUE_' + name] + further

    def of_byte(self, place):
        """(value, whether it is a word's lower byte)"""
        for first, count, name in RUNS:
            if first <= place < first + count:
                return self.value(name, place - first), False
        if place in WORDS:
            name = WORDS[place]
            return (self.value(*name) if isinstance(name, tuple) else self.value(name)), True
        return self.value(BYTES[place]), False

    def of_field(self, field, at):
        if at in self.ground and field in GROUND_BYTES:
            return self.value(GROUND_BYTES[field])
        if self.bank == ENGINE_BANK and field == WAY:
            return self.value('WAY')
        if field == LOOP_BYTE:
            return self.value('NUMBER', NUMBERS)
        if field in (X_LOW, Y_LOW, TILE_LOW):
            return self.value({X_LOW: 'X', Y_LOW: 'Y', TILE_LOW: 'TILE'}[field])
        if NUMBERS_FROM <= field < NUMBERS_FROM + NUMBERS:
            return self.value('NUMBER', field - NUMBERS_FROM)
        raise ValueError('byte %d of a slot at %04X' % (field, at))

    # ---- commands ----

    def steps(self, ground=()):
        """[(place or None, step)] with the places of other steps as ('at', place)."""
        self.ground = ground
        places, out, i = sorted(self.found), [], 0
        while i < len(places):
            at = places[i]
            # as many as follow each other with nobody coming in between
            ahead = [at]
            for later in places[i + 1:i + 6]:
                if later in self.labels or later != ahead[-1] + self.found[ahead[-1]][2]:
                    break
                ahead.append(later)
            made, used = self.convert([self.found[place] for place in ahead], at)
            out.append((at, made))
            last = self.found[places[i + used - 1]]
            i += used
            end = places[i - 1] + last[2]
            goes_on = last[0] not in LAST and not (last[0] in ('Show', 'Wait', 'Move') and last[1][1] == 0)
            if goes_on and (i == len(places) or places[i] != end):
                raise ValueError('a script goes on into nothing at %04X' % end)
        return out

    def step(self, command, what=0, to=0, x=0, y=0):
        return [self.number['STEP_' + command], what, to, x, y]

    def convert(self, ahead, at):
        """The steps for the command there, and how many commands they are for."""
        name, data, _ = ahead[0]
        step, number = self.step, self.number
        word = lambda n: data[n] | data[n + 1] << 8
        there = lambda n: ('at', word(n))
        one = lambda *made: (list(made), 1)
        if name in ('ClearByte', 'SetByte'):
            return self.set_byte(ahead)
        if name in ('Clear', 'Set'):
            return self.set_field(ahead, at)
        if name == 'CopyByte':
            return self.copy_bytes(ahead)
        if name == 'End':
            return one(step('END'))
        if name == 'Reset':
            return one(step('RESET'))
        if name == 'Palette':
            return one(step('SET_PALETTE', data[1] >> 1))
        if name == 'Depth':
            return one(step('SET_DEPTH', data[1] >> 4 & 3, data[1] >> 7, data[1] & 1))
        if name == 'Upload':
            return one(self.put_tiles(data[3] << 16 | word(1), word(4), word(8) * 32))
        if name == 'SendTiles':
            return one(self.put_tiles(data[1] << 16 | word(2), word(4), word(6)))
        if name == 'Colours':
            source = data[3] << 16 | word(1)
            sets = [(first, kind, line) for first, count, kind, line in COLOURS if first <= source < first + 32 * count]
            if self.bank == ENGINE_BANK and data[3] == 0x7E:
                sets = [(0x7EC000, 'OF_DIAL', 0)]
            first, kind, line = sets[0]
            return one(step('COLOURS', data[4], line + (source - first) // 32, number['COLOURS_' + kind], data[5]))
        if name == 'OpenMap':
            return one(step('OPEN_MAP', data[2] >> 1, word(1) & 0x1FF, data[3], data[4]))
        if name == 'SetTile':
            return one(step('SET_TILE', data[1] - 1, data[4], data[2], data[3]))
        if name == 'CopyTiles':
            self.copies.append((data[1] - 1, data[2], data[3], data[4] - 1, data[5], data[6], data[7], data[8]))
            return one(step('COPY_TILES', 0, len(self.copies) - 1))
        if name == 'TakeOver':
            return one(step('TAKE_OVER', data[3], there(1)))
        if name in ('StartScript', 'StartScriptKept'):
            return one(step('START_SCRIPT' if name == 'StartScript' else 'START_SCRIPT_KEPT', 0, there(1)))
        if name == 'StartObject':
            return one(step('START_OBJECT', number['OBJECT_' + OBJECTS[word(1)]]))
        if name in ('Up', 'Down', 'Add', 'Take'):
            more = 1 if name in ('Up', 'Down') else data[2]
            return one(step('ADD', self.of_field(data[1], at), 0, -more if name in ('Down', 'Take') else more))
        if name in ('SetBits', 'ClearBits'):
            bits = LOOK_BITS if data[1] == LOOK else TILE_BITS
            return one(step('SET', self.value(bits[data[2]]), 0, int(name == 'SetBits')))
        if name in ('UpByte', 'DownByte', 'AddByte', 'TakeByte'):
            if word(1) in NOTHING_LEFT:
                return [], 1
            more = 1 if name in ('UpByte', 'DownByte') else data[3]
            return one(step('ADD', self.of_byte(word(1))[0], 0, -more if name in ('DownByte', 'TakeByte') else more))
        if name in ('SetByteBits', 'ClearByteBits'):
            if word(1) in NOTHING_LEFT:
                return [], 1
            if word(1) == 0x004A:
                on = int(name == 'SetByteBits')
                return [step('SET', self.value('LINES_%d' % line), 0, on) for line in (1, 2) if data[3] >> line & 1], 1
            return one(step('SET_BITS' if name == 'SetByteBits' else 'CLEAR_BITS', self.of_byte(word(1))[0], 0, data[3]))
        if name == 'CopyOut':
            if data[1] in (X_HIGH, Y_HIGH):
                return [], 1
            return one(step('COPY', self.of_byte(word(2))[0], self.of_field(data[1], at)))
        if name == 'CopyIn':
            return one(step('COPY', self.of_field(data[1], at), self.of_byte(word(2))[0]))
        if name == 'GoTo':
            return one(step('GO_TO', 0, ('at', word(1) + 1)))
        if name == 'Loop':
            return one(step('LOOP', self.of_field(data[1], at), ('at', at + signed(data[2]))))
        if name in ('IfZero', 'IfNotZero'):
            return one(step('IF' if name == 'IfZero' else 'IF_NOT', self.of_field(data[1], at),
                            ('at', at + signed(data[2]))))
        if name in ('If', 'IfNot', 'IfBits'):
            command = {'If': 'IF', 'IfNot': 'IF_NOT', 'IfBits': 'IF_BITS'}[name]
            return one(step(command, self.of_field(data[1], at), ('at', at + signed(data[3])), data[2]))
        if name in ('IfByteZero', 'IfByteNotZero'):
            return one(step('IF' if name == 'IfByteZero' else 'IF_NOT', self.of_byte(word(1))[0],
                            ('at', at + signed(data[3]))))
        if name in ('IfByte', 'IfByteNot', 'IfByteBits', 'IfNoByteBits', 'IfByteBelow', 'IfByteFrom'):
            command = {'IfByte': 'IF', 'IfByteNot': 'IF_NOT', 'IfByteBits': 'IF_BITS', 'IfNoByteBits': 'IF_NO_BITS',
                       'IfByteBelow': 'IF_BELOW', 'IfByteFrom': 'IF_FROM'}[name]
            value, is_word = self.of_byte(word(1))
            asked = data[3]
            if is_word:                 # a world's number, or -1
                asked = 0xFFFF if asked == 0xFF else 0x100 | asked
            return one(step(command, value, ('at', at + signed(data[4])), asked))
        if name == 'Call':
            return one(step('CALL', 0, there(1)))
        if name == 'Return':
            return one(step('RETURN'))
        if name in ('FadeOut', 'FadeIn'):
            return one(step('FADE_OUT' if name == 'FadeOut' else 'FADE_IN', 0, 0, data[1]))
        if name in ('IntoBlocks', 'FromBlocks'):
            return one(step('INTO_BLOCKS' if name == 'IntoBlocks' else 'FROM_BLOCKS', data[1], 0, data[2]))
        if name == 'SetPlace':
            x, y = word(1), word(3)
            return one(step('SET_PLACE', 0, 0, x - (x >> 15 << 16), y - (y >> 15 << 16)))
        if name in ('SpeedAcross', 'SpeedDown'):
            speed = word(1) | word(3) << 16
            return one(step('SPEED_ACROSS' if name == 'SpeedAcross' else 'SPEED_DOWN', 0, 0, speed - (speed >> 31 << 32)))
        if name == 'SetPicture':
            return one(step('SET_PICTURE', data[1]))
        if name in ('Move', 'Show', 'Wait', 'ScrollMap'):
            command = {'Move': 'MOVE', 'Show': 'SHOW', 'Wait': 'WAIT', 'ScrollMap': 'SCROLL_MAP'}[name]
            return one(step(command, 0, 0, data[1]))
        if name == 'ScrollLayer':
            return one(step('SCROLL_LAYER', data[1] - 1, 0, data[2]))
        if name == 'DrawLayer':
            return one(step('DRAW_LAYER', data[1] - 1))
        if name in ('GoAcross', 'GoDown'):
            return one(step('GO_ACROSS' if name == 'GoAcross' else 'GO_DOWN', data[3], data[4], word(1)))
        if name in ('PlaceOn', 'PlaceOff'):
            return one(step('PLACE_ON' if name == 'PlaceOn' else 'PLACE_OFF',
                            number[('LIST_EXITS', 'LIST_EVENTS')[data[1]]], data[2]))
        if name in ('Sound', 'SoundOther'):
            return one(step('SOUND', 0x18 if name == 'Sound' else 0x19, 0, word(1)))
        if name == 'SoundAny':
            return one(step('SOUND', data[1], 0, data[2] | data[3] << 8 | data[4] << 16))
        if name in ('Song', 'SongIfFree'):
            return one(step('SONG', data[1], int(name == 'SongIfFree')))
        if name in ('Run', 'RunFar'):
            return self.run(data), 1
        raise ValueError('command %s at %04X is used by no script' % (name, at))

    def put_tiles(self, source, target, size):
        asked = source - (0x7F0000 | UNPACKED)
        if target >= 0x7800:
            return self.step('PUT_TILES', self.number['CELLS_TO_LAYER_3'], asked // 2, target - 0x7800, size // 2)
        if target >= 0x7000:
            return self.step('PUT_TILES', self.number['TILES_TO_LAYER_3'], asked // 16, (target - 0x7000) // 8, size // 16)
        # the flight over the tilted ground has the sprites' tiles at 0x6000
        return self.step('PUT_TILES', self.number['TILES_TO_SPRITES'], asked // 32, target % 0x2000 // 16, size // 32)

    def run(self, data, given=0):
        routines = ROUTINES if len(data) == 3 else FAR_ROUTINES
        routine = routines[data[1] | data[2] << 8]
        if routine is None:
            return []
        if isinstance(routine, tuple):
            routine, given = routine
        return [self.step('RUN', self.number['ROUTINE_' + routine], 0, given)]

    def set_byte(self, ahead):
        place = lambda command: command[1][1] | command[1][2] << 8
        new = lambda command: command[1][3] if command[0] == 'SetByte' else 0
        at, value = place(ahead[0]), new(ahead[0])
        sets = [command for command in ahead if command[0] in ('SetByte', 'ClearByte')]
        second = ahead[1] if len(ahead) > 1 and ahead[1] in sets else None
        step = lambda name, number: self.step('SET', self.value(name), 0, number)

        # what a routine is given
        for size in (1, 2):
            if len(ahead) > size and ahead[size][0] in ('Run', 'RunFar'):
                routine = (ROUTINES if ahead[size][0] == 'Run' else FAR_ROUTINES)[place(ahead[size])]
                if size == 1 and at == 0x0000 and routine in GIVEN_BYTE:
                    return self.run(ahead[1][1], value), 2
                if size == 2 and at == 0x0008 and place(ahead[1]) == 0x0009:
                    word = value | new(ahead[1]) << 8
                    if routine in GIVEN_BLOCK:
                        return self.run(ahead[2][1], word // 3), 3
                    if routine in GIVEN_WORD:
                        return self.run(ahead[2][1], word - (word >> 15 << 16)), 3
        if at in NOTHING_LEFT:
            return [], 1
        if at in WORDS:
            if second is None or place(second) != at + 1:
                raise ValueError('half a word is set at %04X' % at)
            return [self.step('SET', self.of_byte(at)[0], 0, value | new(second) << 8)], 2

        # the windows and the mathematics
        use = lambda bits: (bits >> 1 & 1) | (bits & 1) << 1 | (bits >> 3 & 1) << 2 | (bits >> 2 & 1) << 3
        if at == 0x0038:
            return [step('WINDOW_USE_1', use(value)), step('WINDOW_USE_2', use(value >> 4))], 1
        if at == 0x0039:
            return [step('WINDOW_USE_3', use(value))], 1
        if at == 0x003A:
            return [step('WINDOW_USE_SPRITES', use(value)), step('WINDOW_USE_COLOUR', use(value >> 4))], 1
        if at == 0x003C:
            return [step('WINDOW_ALL', int(value == 0xFF))], 1
        if at == 0x0040:
            return [step('WINDOW_JOIN_COLOUR', (value >> 2 & 3) << 4)], 1
        if at == 0x0045:
            if value >> 6:
                raise ValueError('the main screen is made black')
            where = {0: 'REGION_NEVER', 1: 'REGION_OUTSIDE', 2: 'REGION_INSIDE', 3: 'REGION_ALWAYS'}[value >> 4 & 3]
            return [step('MATHS_OFF', ('REGION_NEVER', 'REGION_OUTSIDE', 'REGION_INSIDE', 'REGION_ALWAYS').index(where)),
                    step('MATHS_WITH_SUB', value >> 1 & 1)], 1
        if at == 0x0046:
            return [step('MATHS_SUBTRACT', value >> 7), step('MATHS_HALF', value >> 6 & 1),
                    step('MATHS_LAYERS', value & 0x3F)], 1
        if at in (0x0047, 0x0048, 0x0049):
            value &= 0x1F
        if at == 0x004A:
            return [step('LINES_1', value >> 1 & 1), step('LINES_2', value >> 2 & 1)], 1
        return [self.step('SET', self.of_byte(at)[0], 0, value)], 1

    def set_field(self, ahead, at):
        data = ahead[0][1]
        field, value = data[1], data[2] if ahead[0][0] == 'Set' else 0
        if field == TILE_HIGH:
            return [self.step('SET', self.value('UNSORTED'), 0, value >> 7)], 1
        if field == Y_LOW and len(ahead) > 1 and ahead[1][0] == 'Set' and ahead[1][1][1] == Y_HIGH:
            return [self.step('SET', self.value('Y'), 0, value | ahead[1][1][2] << 8)], 2
        return [self.step('SET', self.of_field(field, at), 0, value)], 1

    def copy_bytes(self, ahead):
        pairs = []
        for name, data, _ in ahead:
            if name != 'CopyByte':
                break
            pairs.append((data[1] | data[2] << 8, data[3] | data[4] << 8))
        if pairs[0] == (0x0105, 0x0100):
            used = 5 if pairs[2:5] == [(0x0107, 0x0102), (0x0108, 0x0103), (0x0109, 0x0104)] else 2
            return [self.step('RUN', self.number['ROUTINE_NOTE_LEFT_PLACE'], 0, int(used == 2))], used
        (to, source), second = pairs[0], pairs[1]
        if second != (to + 1, source + 1):
            raise ValueError('half a word is copied')
        return [self.step('COPY', self.of_byte(to)[0], self.of_byte(source)[0])], 2


def scripts(rom, number):
    """The steps of all, and where each script of the lists begins."""
    copies, sources = [], []
    records = rom.u16(RECORDS, WORLDS)
    for world in range(WORLDS):
        record = rom.u8(0xC60000 | records[world], 23)
        places = rom.unpack(rom.u24(PLACES, 10)[record[RECORD_PLACES]])
        stored = rom.unpack(rom.u24(SCRIPTS, 10)[record[RECORD_SCRIPTS]])
        at = 0
        for size in (7, 3, 3):
            at += 1 + places[at] * size
        events = [places[at + 1 + 2 * n] | places[at + 2 + 2 * n] << 8 for n in range(places[at])]
        script = Script(lambda place, stored=stored: stored[place - FIRST_STORED:place - FIRST_STORED + 10], WORLD_BANK,
                        number, world)
        script.copies = copies
        script.follow(FIRST_STORED)
        for event in events:
            if event:
                script.follow(event)
        ground = script.reached(GROUND_SCRIPT) if world == 0 else ()
        sources.append((script, ground, [FIRST_STORED], events))
    engine = Script(lambda place: rom.bytes(ENGINE_BANK << 16 | place, 10), ENGINE_BANK, number, WORLDS)
    engine.copies = copies
    for place in ENGINE_SCRIPTS + (TRAIL_SCRIPT,):
        engine.follow(place)
    sources.append((engine, (), ENGINE_SCRIPTS, []))

    steps, starts = [], []
    for script, ground, first, events in sources:
        made = script.steps(ground)
        begins, count = {}, len(steps)
        for place, some in made:
            begins[place] = count
            count += len(some)
        for _, some in made:
            for step in some:
                if isinstance(step[2], tuple):
                    step[2] = begins[step[2][1]]
                steps.append(step)
        starts.append(([begins[place] for place in first], [begins[place] if place else NO_STEP for place in events]))
    return steps, starts, copies


# ---- pictures ----

PICTURE_BYTES = (2, 2, 2, 2, 4, 2, 8, 1)
FIELD_CLEAR, FIELD_UP, FIELD_DOWN, GO_BACK, SHOW, NOTHING, SEND, OVER = range(8)
KEPT_TILES = 0x7EC800


def pictures(rom, number):
    kinds = {name: number['PICTURE_' + name] for name in ('END', 'SHOW', 'NOTHING', 'GO_TO', 'ADD', 'CLEAR', 'PUT_TILES')}
    commands, order, drawn = {}, [], {}
    starts = [PICTURE_BANK << 16 | place for place in rom.u16(PICTURE_LIST, PICTURES)] + list(MARK_PICTURES)

    def picture(place):
        if place not in drawn:
            count = rom.u8(place)[0]
            parts = []
            for n in range(count):
                x, y = rom.s8(place + 1 + 4 * n, 2)
                tile = rom.u16(place + 3 + 4 * n)[0]
                if tile & 0x3E00:
                    raise ValueError('a part of the picture at %06X has colours of its own' % place)
                parts.append((x, y, tile >> 14 & 1, tile >> 15, tile & 0x1FF))
            drawn[place] = (len(drawn), parts)
        return drawn[place][0]

    for start in starts:
        at = start
        while at not in commands:
            data = rom.bytes(at, 8)
            code = data[0]
            order.append(at)
            bank = at & 0xFF0000
            ends = False
            if code == SHOW:
                commands[at] = (kinds['SHOW'], 0, picture(bank | data[1] | data[2] << 8), data[3])
                ends = data[3] == 0
            elif code == NOTHING:
                commands[at] = (kinds['NOTHING'], 0, 0, data[1])
            elif code == GO_BACK and data[1] & 0x80:
                commands[at] = (kinds['GO_TO'], 0, ('at', at + signed(data[1])), 0)
                ends = True
            elif code in (GO_BACK, OVER):
                commands[at] = (kinds['END'], 0, 0, 0)
                ends = True
            elif code in (FIELD_CLEAR, FIELD_UP, FIELD_DOWN):
                value = number['VALUE_NUMBER'] + data[1] - NUMBERS_FROM
                commands[at] = (kinds['CLEAR' if code == FIELD_CLEAR else 'ADD'], 0, value,
                                (0, 1, 0xFFFF)[code])
            else:
                source, target, size = data[1] << 16 | data[2] | data[3] << 8, data[4] | data[5] << 8, data[6] | data[7] << 8
                commands[at] = (kinds['PUT_TILES'], size // 32, (source - KEPT_TILES) // 32, target // 16)
            if ends:
                break
            at += PICTURE_BYTES[code]
        else:
            if order and at != start and order[-1] + PICTURE_BYTES[rom.u8(order[-1])[0]] == at:
                order.append(('to', at))
    name_at = NAME_PARTS
    name_parts = [(rom.s8(name_at + 4 * n)[0], rom.s8(name_at + 1 + 4 * n)[0], 0, 0,
                   rom.u16(name_at + 2 + 4 * n)[0] & 0x1FF) for n in range(NAME_PART_COUNT)]

    place_of = {}
    for n, at in enumerate(order):
        if not isinstance(at, tuple):
            place_of[at] = n
    steps = []
    for at in order:
        if isinstance(at, tuple):
            steps.append((kinds['GO_TO'], 0, place_of[at[1]], 0))
            continue
        kind, count, to, x = commands[at]
        steps.append((kind, count, place_of[to[1]] if isinstance(to, tuple) else to, x))
    first = [place_of[start] for start in starts] + [len(steps)]
    steps.append((kinds['SHOW'], 0, len(drawn), 0))
    all_parts, rows = [], []
    for _, parts in sorted(drawn.values()) + [(len(drawn), name_parts)]:
        rows.append((len(all_parts), len(parts)))
        all_parts += parts
    return first, steps, rows, all_parts


def build(rom, pack):
    number = enums()
    first, picture_steps, rows, parts = pictures(rom, number)
    pack.numbers('world_picture_scripts', 'u16', first)
    pack.records('world_picture_steps', 'BBHH', picture_steps)
    pack.records('world_pictures', 'HH', rows)
    pack.records('world_parts', 'bb??H', parts)
    steps, starts, copies = scripts(rom, number)
    pack.records('world_steps', 'BBHii', steps)
    pack.numbers('world_first_steps', 'u16', [first[0] for first, _ in starts[:WORLDS]])
    pack.records('world_event_scripts', 'HH', [(events + [NO_STEP] * 2)[:2] for _, events in starts[:WORLDS]])
    pack.numbers('world_engine_scripts', 'u16', starts[WORLDS][0])
    pack.records('world_tile_copies', '8B', copies)
