"""sound.py: songs and effects as events, and the instruments as 16-bit sound."""
import struct


# The kinds of an event, in the order of SoundEventKind (src/data/sound_tables.h).
KINDS = (
    'NOTE', 'TIE', 'REST', 'END', 'VOLUME', 'VOLUME_FADE', 'PAN', 'PAN_FADE', 'SLIDE', 'VIBRATO', 'VIBRATO_OFF',
    'TREMOLO', 'TREMOLO_OFF', 'PAN_LOOP', 'PAN_LOOP_OFF', 'NOISE_RATE', 'NOISE_RATE_STEP', 'NOISE', 'PITCH_MOD',
    'ECHO', 'OCTAVE', 'OCTAVE_STEP', 'TRANSPOSE', 'TRANSPOSE_STEP', 'DETUNE', 'INSTRUMENT', 'ATTACK', 'DECAY',
    'SUSTAIN_LEVEL', 'SUSTAIN_RATE', 'ENVELOPE_RESET', 'LOOP_START', 'LOOP_END', 'SLUR_ON', 'SLUR_OFF', 'ROLL_ON',
    'ROLL_OFF', 'LENGTH', 'EFFECT_TRACK', 'TEMPO', 'TEMPO_FADE', 'ECHO_VOLUME', 'ECHO_VOLUME_FADE', 'SONG_VOLUME',
    'JUMP_ON_PASS', 'JUMP', 'ECHO_FEEDBACK', 'ECHO_FILTER', 'MARK', 'JUMP_AT_LEVEL', 'PERCUSSION', 'EXPRESSION',
)
EVENT = 'I5B3x'                 # SoundEvent
SONG = '16I16B48B2B2x'          # SoundSong
EFFECT = '2IB3x'                # SoundEffect
INSTRUMENT = '3IH4B2x'          # SoundInstrument
NO_TRACK = 0xFFFFFFFF
AN_END = 0                      # the first event of all is the end of a track

LENGTHS = 14                    # a note's byte is its semitone times this and its length
FIRST_TIE, FIRST_REST, FIRST_COMMAND = 0xA8, 0xB6, 0xC4
SEMITONES = 12                  # an octave is kept as so many

# A command's kind and what its bytes are: t ticks, v value, r rate, L the depth and shape of a vibrato or tremolo,
# a a place in the song (two bytes), e an effect whose first or second track goes on. A number is the value itself.
COMMANDS = {
    0xC4: ('VOLUME', 'v'), 0xC5: ('VOLUME_FADE', 'tv'), 0xC6: ('PAN', 'v'), 0xC7: ('PAN_FADE', 'tv'),
    0xC8: ('SLIDE', 'tv'), 0xC9: ('VIBRATO', 'trL'), 0xCA: ('VIBRATO_OFF', ''), 0xCB: ('TREMOLO', 'trL'),
    0xCC: ('TREMOLO_OFF', ''), 0xCD: ('PAN_LOOP', 'tv'), 0xCE: ('PAN_LOOP_OFF', ''), 0xCF: ('NOISE_RATE', 'v'),
    0xD0: ('NOISE', 1), 0xD1: ('NOISE', 0), 0xD2: ('PITCH_MOD', 1), 0xD3: ('PITCH_MOD', 0), 0xD4: ('ECHO', 1),
    0xD5: ('ECHO', 0), 0xD6: ('OCTAVE', 'v'), 0xD7: ('OCTAVE_STEP', SEMITONES),
    0xD8: ('OCTAVE_STEP', 0x100 - SEMITONES), 0xD9: ('TRANSPOSE', 'v'), 0xDA: ('TRANSPOSE_STEP', 'v'),
    0xDB: ('DETUNE', 'v'), 0xDC: ('INSTRUMENT', 'v'), 0xDD: ('ATTACK', 'v'), 0xDE: ('DECAY', 'v'),
    0xDF: ('SUSTAIN_LEVEL', 'v'), 0xE0: ('SUSTAIN_RATE', 'v'), 0xE1: ('ENVELOPE_RESET', ''),
    0xE2: ('LOOP_START', 'v'), 0xE3: ('LOOP_END', ''), 0xE4: ('SLUR_ON', ''), 0xE5: ('SLUR_OFF', ''),
    0xE6: ('ROLL_ON', ''), 0xE7: ('ROLL_OFF', ''), 0xE8: ('LENGTH', 't'), 0xE9: ('EFFECT_TRACK', 'e'),
    0xEA: ('EFFECT_TRACK', 'e'), 0xF0: ('TEMPO', 'v'), 0xF1: ('TEMPO_FADE', 'tv'), 0xF2: ('ECHO_VOLUME', 'v'),
    0xF3: ('ECHO_VOLUME_FADE', 'tv'), 0xF4: ('SONG_VOLUME', 'v'), 0xF5: ('JUMP_ON_PASS', 'va'), 0xF6: ('JUMP', 'a'),
    0xF7: ('ECHO_FEEDBACK', 'tv'), 0xF8: ('ECHO_FILTER', 'tv'), 0xF9: ('MARK', 'v'), 0xFA: ('JUMP_AT_LEVEL', 'va'),
    0xFB: ('PERCUSSION', 1), 0xFC: ('PERCUSSION', 0), 0xFD: ('EXPRESSION', 'v'),
}
COMMANDS.update({code: ('END', '') for code in (0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xFE, 0xFF)})
LAST_OF_TRACK = ('END', 'JUMP', 'EFFECT_TRACK')
NOISE_RATES = 32                # a noise's byte from here on is a change of the rate there is


def made_up_tempo(tempo):
    """The driver counts 5.25 ms a step where the songs' tempos were written for 4.875, and adds 20/256 for it. The
    fastest come out over 255 and start again from the slowest."""
    return tempo + (tempo * 20 >> 8) & 0xFF


# What a value byte means where the event holds something plainer: a pan and an expression are doubled, a loop is played
# once more than its byte says unless that is 0, and the rest have bits without a meaning.
VALUES = {
    'VOLUME': lambda v: v & 0x7F, 'VOLUME_FADE': lambda v: v & 0x7F,
    'PAN': lambda v: v * 2 & 0xFF, 'PAN_FADE': lambda v: v * 2 & 0xFF, 'EXPRESSION': lambda v: v * 2 & 0xFF,
    'OCTAVE': lambda v: v * SEMITONES & 0xFF,
    'ATTACK': lambda v: v & 0x0F, 'DECAY': lambda v: v & 7,
    'SUSTAIN_LEVEL': lambda v: v & 7, 'SUSTAIN_RATE': lambda v: v & 0x1F,
    'LOOP_START': lambda v: v + 1 & 0xFF if v else 0,
    'TEMPO': made_up_tempo, 'TEMPO_FADE': made_up_tempo,
    'ECHO_FILTER': lambda v: v & 3, 'MARK': lambda v: v & 0x0F, 'JUMP_AT_LEVEL': lambda v: v & 0x0F,
}

# The parts the sound program was made of: each has its length in front. Their places in the sound memory are what the
# effects' own addresses are counted from.
PROGRAM, PROGRAM_AT = 0xC724C3, 0x0200
EFFECT_SETS, EFFECTS_AT = (0xC74309, 0xC75B0B), 0x2F00
FIXED_SAMPLES, FIXED_SAMPLES_AT = 0xC740B4, 0x4700
FIXED_PLACES, FIXED_ENVELOPES, FIXED_TUNINGS = 0xC742B7, 0xC742DD, 0xC742F3
NOTE_PITCHES_AT, VIBRATO_RANGES_AT, ECHO_FILTERS_AT, NOTE_LENGTHS_AT = 0x1D6D, 0x1D87, 0x1D93, 0x1DB3
PULSE_WAVE_AT, PULSE_WAVE_BYTES, PULSE_WAVE_LOOP = 0x1DC2, 45, 9
PULSE_WAVE_TUNING, PULSE_WAVE_ENVELOPE = b'\xe1\x00', b'\xff\xe0'       # the program itself puts these in
EFFECTS_OF_A_SET = 256
VIBRATO_RANGES = 12

# The songs and what they play.
SHORT_SONGS, SONG_COUNT = 0xC70A98, 0xC70AE9
SAMPLE_PLACES, SAMPLE_LOOPS, SAMPLE_TUNINGS, SAMPLE_ENVELOPES = 0xC70AEA, 0xC70BA4, 0xC70C20, 0xC70C9C
SONG_PLACES, SONG_SAMPLES = 0xC70D18, 0xC70E11
SONG_SETTINGS, DRUM_KITS = 0xC7241D, 0xC71871
SAMPLES = 62
FIXED_INSTRUMENTS = 9
SAMPLES_OF_A_SONG, DRUMS = 16, 12
SONG_HEADER = 36                # where it was written for, the end, two sets of eight tracks

BLOCK_BYTES, BLOCK_VALUES = 9, 16
MOST_PASSES = 1000              # of a loop, until it comes round to where it was


def block_with_length(rom, place):
    return rom.bytes(place + 2, rom.u16(place)[0])


def word(data, at):
    return data[at] | data[at + 1] << 8


class Tracks:
    """All events, one song or set of effects after the other. The first is an end."""

    def __init__(self, lengths):
        self.lengths = lengths
        self.rows = [(0, KINDS.index('END'), 0, 0, 0, 0)]

    def event(self, data, at):
        """The byte's kind and operands, and how many bytes they take."""
        code = data[at]
        if code < FIRST_COMMAND:
            kind = 'NOTE' if code < FIRST_TIE else 'TIE' if code < FIRST_REST else 'REST'
            return kind, {'v': code // LENGTHS if kind == 'NOTE' else 0, 't': self.lengths[code % LENGTHS]}, 1
        kind, layout = COMMANDS[code]
        if isinstance(layout, int):
            return kind, {'v': layout}, 1
        operands, size = {}, 1
        for part in layout:
            byte = data[at + size]
            size += 1
            if part == 'a':
                operands['a'] = byte | data[at + size] << 8
                size += 1
            elif part == 'e':
                operands['e'] = byte, code == 0xEA
            elif part == 'L':
                operands['v'] = (byte & 0x3F) + 1 if byte else 0        # 0 as a whole: none
                operands['s'] = 2 if byte >= 0xC0 else 1 if byte >= 0x80 else 0
            else:
                operands[part] = VALUES.get(kind, int)(byte) if part == 'v' else byte
        if kind == 'NOISE_RATE' and operands['v'] >= NOISE_RATES:
            kind, operands['v'] = 'NOISE_RATE_STEP', operands['v'] % NOISE_RATES
        return kind, operands, size

    def add(self, data, base, starts, effect_place=None):
        """Follows the tracks from `starts` through every jump. `base` is the place of the first byte of `data` as its
        own jumps count places, which start again from 0 after 0xFFFF. Gives back a function from a place to the
        number of its event."""
        def offset(place):
            return place - base & 0xFFFF

        found = {}
        to_do = [offset(place) for place in starts]
        while to_do:
            at = to_do.pop()
            while at not in found:
                kind, operands, size = found[at] = self.event(data, at)
                if 'e' in operands:
                    operands['a'] = effect_place(*operands['e'])
                    if operands['a'] is None:           # it goes on with nothing: that is its end
                        kind, operands, size = found[at] = 'END', {}, size
                if 'a' in operands:
                    operands['a'] = offset(operands['a'])
                    to_do.append(operands['a'])
                if kind in LAST_OF_TRACK:
                    break
                at += size
        places = sorted(found)
        numbers = {at: len(self.rows) + i for i, at in enumerate(places)}
        for i, at in enumerate(places):
            kind, operands, size = found[at]
            if kind not in LAST_OF_TRACK and places[i + 1] != at + size:
                raise ValueError('two readings of the same track at offset %04X' % at)
            self.rows.append((numbers[operands['a']] if 'a' in operands else 0, KINDS.index(kind),
                              operands.get('v', 0), operands.get('t', 0), operands.get('r', 0), operands.get('s', 0)))
        return lambda place: numbers[offset(place)]

    def endless(self, at):
        """Whether an effect's track never comes to an end: it runs into a loop that is played for ever."""
        loops = []
        seen = set()
        while True:
            target, kind, value = self.rows[at][:3]
            kind = KINDS[kind]
            if kind == 'END':
                return False
            if kind == 'LOOP_START':
                if value == 0:
                    return True
                loops.append(at)
            elif kind == 'LOOP_END' and loops:
                loops.pop()
            elif kind in ('JUMP', 'EFFECT_TRACK'):
                if at in seen:
                    return True
                seen.add(at)
                at = target
                continue
            at += 1


def songs(rom, tracks):
    count = rom.u8(SONG_COUNT)[0]
    samples = rom.u8(SONG_SAMPLES, count * SAMPLES_OF_A_SONG * 2)[::2]
    settings = rom.u8(SONG_SETTINGS, count * 2)
    kits = rom.u8(DRUM_KITS, count * DRUMS * 3)
    rows = []
    for n, place in enumerate(rom.u24(SONG_PLACES, count)):
        data = block_with_length(rom, place)
        base, none = word(data, 0), word(data, 2)       # the address of its first event, and what stands for no track
        named = [word(data, 4 + i * 2) for i in range(16)]
        number = tracks.add(data, base - SONG_HEADER, [at for at in named if at != none])
        kit = []
        for instrument, note, pan in zip(*[iter(kits[n * DRUMS * 3:(n + 1) * DRUMS * 3])] * 3):
            kit += [instrument, note, pan * 2 & 0xFF, pan < 0x80]
        rows.append([number(at) if at != none else NO_TRACK for at in named]
                    + samples[n * SAMPLES_OF_A_SONG:(n + 1) * SAMPLES_OF_A_SONG] + kit
                    + [settings[n * 2 + 1], settings[n * 2] & 0x0F])
    return rows


def effects(rom, tracks):
    rows = []
    for at in EFFECT_SETS:
        data = block_with_length(rom, at)
        named = [word(data, i * 2) for i in range(EFFECTS_OF_A_SET * 2)]

        def place(effect, second):
            at = named[effect * 2 + second]
            return at if at >> 8 else None

        number = tracks.add(data, EFFECTS_AT, [at for at in named if at >> 8], place)
        starts = [number(at) if at >> 8 else NO_TRACK for at in named]
        for pair in zip(starts[::2], starts[1::2]):
            rows.append(pair + (any(start != NO_TRACK and tracks.endless(start) for start in pair),))
    return rows


def clamp(value):
    return -32768 if value < -32768 else 32767 if value > 32767 else value


def decode(data, before, before_that):
    """The 15-bit values of whole packed blocks, from the two values before them on; and the last two."""
    out = []
    for at in range(0, len(data), BLOCK_BYTES):
        head = data[at]
        shift, way = head >> 4, head >> 2 & 3
        for byte in data[at + 1:at + BLOCK_BYTES]:
            for nibble in (byte >> 4, byte & 15):
                nibble -= nibble >> 3 << 4
                value = nibble << shift >> 1 if shift <= 12 else (nibble >> 3) << 11
                if way == 1:
                    value += before + (-before >> 4)
                elif way == 2:
                    value += 2 * before + (-before * 3 >> 5) - before_that + (before_that >> 4)
                elif way == 3:
                    value += 2 * before + (-before * 13 >> 6) - before_that + (before_that * 3 >> 4)
                value = ((clamp(value) << 1 & 0xFFFF) ^ 0x8000) - 0x8000 >> 1
                out.append(value)
                before_that, before = before, value
    return out, before, before_that


def sample(data, at, loop):
    """An instrument's sound from its packed blocks at `at`: 16-bit values, where the loop starts in them (their number
    for none). `loop` counts bytes.

    A block is made from the two values before it, so a loop comes out differently on each pass until it has the same
    two before it again. So all of the passes are written out, and the loop goes round where the sound itself does. A
    sound without a loop stops as its last block begins."""
    size = BLOCK_BYTES
    while not data[at + size - BLOCK_BYTES] & 1:
        size += BLOCK_BYTES
    looped = data[at + size - BLOCK_BYTES] & 2
    blocks = data[at:at + size]
    values, before, before_that = decode(blocks, 0, 0)
    if not looped:
        values = values[:-BLOCK_VALUES]
        return [v * 2 for v in values], len(values)
    passes = {(before, before_that): len(values)}       # where a pass began, by the two values before it
    for _ in range(MOST_PASSES):
        again, before, before_that = decode(blocks[loop:], before, before_that)
        values += again
        if (before, before_that) in passes:
            return [v * 2 for v in values], passes[before, before_that]
        passes[before, before_that] = len(values)
    raise ValueError('a loop that does not come round')


class Instruments:
    def __init__(self):
        self.values = []
        self.rows = []

    def add(self, data, at, loop, tuning, envelope):
        """`tuning` and `envelope` are the two bytes of each as they stand."""
        values, start = sample(data, at, loop)
        after = (values[start:] + [0, 0, 0])[:3]
        if not envelope[0] & 0x80:
            raise ValueError('an instrument without an envelope')
        self.rows.append((len(self.values) + 1, len(values), start, tuning[0] << 8 | tuning[1],
                          envelope[0] & 15, envelope[0] >> 4 & 7, envelope[1] >> 5, envelope[1] & 31))
        self.values += [0] + values + after


def instruments(rom, program):
    """The fixed ones, the pulse wave, then the songs' samples from number 1 on."""
    made = Instruments()
    fixed = block_with_length(rom, FIXED_SAMPLES)
    places = block_with_length(rom, FIXED_PLACES)
    envelopes = block_with_length(rom, FIXED_ENVELOPES)
    tunings = block_with_length(rom, FIXED_TUNINGS)
    for n in range(FIXED_INSTRUMENTS):
        at, loop = struct.unpack_from('<2H', places, n * 4)
        made.add(fixed, at - FIXED_SAMPLES_AT, loop - at, tunings[n * 2:n * 2 + 2], envelopes[n * 2:n * 2 + 2])
    at = PULSE_WAVE_AT - PROGRAM_AT
    made.add(program[at:at + PULSE_WAVE_BYTES], 0, PULSE_WAVE_LOOP, PULSE_WAVE_TUNING, PULSE_WAVE_ENVELOPE)
    loops = rom.u16(SAMPLE_LOOPS, SAMPLES)
    for n, place in enumerate(rom.u24(SAMPLE_PLACES, SAMPLES)):
        made.add(block_with_length(rom, place), 0, loops[n], rom.bytes(SAMPLE_TUNINGS + n * 2, 2),
                 rom.bytes(SAMPLE_ENVELOPES + n * 2, 2))
    return made


def build(rom, pack):
    program = block_with_length(rom, PROGRAM)

    def table(at, size):
        return program[at - PROGRAM_AT:at - PROGRAM_AT + size]

    tracks = Tracks(table(NOTE_LENGTHS_AT, LENGTHS))
    song_rows = songs(rom, tracks)
    effect_rows = effects(rom, tracks)
    pack.records('sound_events', EVENT, tracks.rows)
    pack.records('sound_songs', SONG, song_rows)
    pack.records('sound_effects', EFFECT, effect_rows)

    made = instruments(rom, program)
    pack.records('sound_instruments', INSTRUMENT, made.rows)
    pack.numbers('sound_sample_values', 's16', made.values)
    pack.numbers('note_pitches', 'u16', struct.unpack('<12H', table(NOTE_PITCHES_AT, 24)))
    pack.raw('vibrato_ranges', table(VIBRATO_RANGES_AT, VIBRATO_RANGES))
    pack.raw('sound_echo_filters', table(ECHO_FILTERS_AT, 32), 8)

    pack.raw('short_song_requests', rom.bytes(SHORT_SONGS, 64), 4)
