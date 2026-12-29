"""pack.py: the sections of game.dat and the file's form (src/data/data.c reads it).

    pack.numbers('move_costs', 'u8', values)           an array of numbers
    pack.records('attack_records', 'BBHB3x', rows)     an array of structs: rows of values by a struct format
    pack.raw('title_tiles', data, element=32)          bytes, counted in elements of so many
    pack.blocks('messages', [b'...', b'...'])          blocks of different lengths (data_blocks)

A record's format is the C struct's own layout, its padding written out with x, little end first.
Section names are at most 39 letters (32 for blocks) and used once.

`write` makes the file of them.
"""
import struct

NAME_BYTES = 40
ALIGNMENT = 16
FORMAT = 3

CODES = {'u8': 'B', 's8': 'b', 'u16': 'H', 's16': 'h', 'u32': 'I', 's32': 'i'}


class Pack:
    def __init__(self):
        self.sections = []          # name, element bytes, count, data
        self.names = set()

    def raw(self, name, data, element=1):
        data = bytes(data)
        if name in self.names or len(name) >= NAME_BYTES:
            raise ValueError('section name used twice or too long: ' + name)
        if len(data) % element:
            raise ValueError('%s: %d bytes are not whole elements of %d' % (name, len(data), element))
        self.names.add(name)
        self.sections.append((name, element, len(data) // element, data))

    def numbers(self, name, kind, values):
        code = CODES[kind]
        self.raw(name, struct.pack('<%d%s' % (len(values), code), *values), struct.calcsize('<' + code))

    def records(self, name, form, rows):
        one = struct.Struct('<' + form)
        self.raw(name, b''.join(one.pack(*row) for row in rows), one.size)

    def blocks(self, name, blocks):
        starts = [0]
        for block in blocks:
            starts.append(starts[-1] + len(block))
        self.numbers(name + '.starts', 'u32', starts)
        self.raw(name, b''.join(blocks))

    # ---- lengthening what is there ----

    def data(self, name):
        return next(data for own, _, _, data in self.sections if own == name)

    def shape(self, name):
        """The bytes of an element, and how many there are."""
        return next((element, count) for own, element, count, _ in self.sections if own == name)

    def change(self, name, data):
        """Other bytes for a section, in elements of the size it has."""
        for at, (own, element, _, _) in enumerate(self.sections):
            if own == name:
                if len(data) % element:
                    raise ValueError('%s: %d bytes are not whole elements of %d' % (name, len(data), element))
                self.sections[at] = (name, element, len(data) // element, bytes(data))
                return
        raise ValueError('no section of the name ' + name)

    def add(self, name, data):
        """More elements behind a section's."""
        self.change(name, self.data(name) + bytes(data))

    def put(self, name, number, data):
        """Other bytes for the elements from a number on."""
        all_data = bytearray(self.data(name))
        element, _ = self.shape(name)
        at = number * element
        if at + len(data) > len(all_data):
            raise ValueError('%s has no element %d' % (name, number))
        all_data[at:at + len(data)] = data
        self.change(name, all_data)

    def widen(self, name, element, data):
        """A section again in elements of another size."""
        self.names.remove(name)
        self.sections = [section for section in self.sections if section[0] != name]
        self.raw(name, data, element)

    def blocks_of(self, name):
        starts = struct.unpack('<%dI' % (len(self.data(name + '.starts')) // 4), self.data(name + '.starts'))
        data = self.data(name)
        return [data[start:end] for start, end in zip(starts, starts[1:])]

    def change_blocks(self, name, blocks):
        """Other blocks for a section made by blocks()."""
        starts = [0]
        for block in blocks:
            starts.append(starts[-1] + len(block))
        self.change(name + '.starts', struct.pack('<%dI' % len(starts), *starts))
        self.change(name, b''.join(blocks))


def write(path, pack):
    sections = pack.sections
    head = 24 + (NAME_BYTES + 16) * len(sections)
    first = (head + ALIGNMENT - 1) // ALIGNMENT * ALIGNMENT
    table, body = [], []
    at = first
    for name, element, count, data in sections:
        table.append(struct.pack('<%ds4I' % NAME_BYTES, name.encode(), element, count, at, len(data)))
        body.append(data + bytes(-len(data) % ALIGNMENT))
        at += len(body[-1])
    header = struct.pack('<8s4I', b'CTDATA', FORMAT, 0, len(sections), at)
    with open(path, 'wb') as f:
        f.write((header + b''.join(table)).ljust(first, b'\0') + b''.join(body))
    return len(sections)
