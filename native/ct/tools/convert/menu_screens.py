"""menu_screens.py: what the menus' screens are laid out by (src/data/menu_screens_tables.h): the lists of window
commands with all that they lead to, which are values from line to line, the places of the hand, the mixing of the
layers and the shading, and the menus' own texts.

The lists lie in the bank of the menus' data. A command is its number and a record whose length a table has. The
places of tiles and of tables in the work RAM become columns, rows and kinds here.
"""
import struct

BANK = 0xFF0000

# The lists, in the order of enum MenuList. A list that only one version has is empty in the other.
LISTS = (
    ('MAIN_CHOICES', 0xBD2E), ('MAIN_CHOSEN', 0xBD51),
    ('EQUIP_PANEL', 0xBD74), ('EQUIP_SCREEN', 0xBDCD), ('EQUIP_BACK', 0xBDEF),
    ('MEMBER_WINDOW', 0xBE0E), ('EMPTY_WINDOW', 0xBE15), ('EQUIP_VALUES', 0xBE1C),
    ('EQUIP_ONE_MEMBER', 0xBE26), ('EQUIP_MEMBERS', 0xBE5B), ('EQUIP_PLACES', 0xBE6D),
    ('EQUIP_LIST_GLIDES', 0xBEA4), ('EQUIP_PLACES_AGAIN', 0xBEBD), ('EQUIP_COMPARED', 0xBEE2),
    ('EQUIP_LIST', 0xBEEC),
    ('ORDER', 0xBF05), ('ACTIVE_ALONE', 0xBF48), ('ORDER_CHOOSE', 0xBF7B),
    ('TECH_SCREEN', 0xBFA0), ('TECH_CHOOSE', 0xBFDA), ('TECH_MEMBER_PANEL', 0xC01F),
    ('TECH_MARKED', 0xC026), ('TECH_EMPTY_PANEL', 0xC030), ('TECH_CLOSED', 0xC037),
    ('TECH_CHOOSE_LAYERS', 0xC042), ('TECH_TARGET', 0xC056),
    ('ITEM_PANEL', 0xC05D), ('ITEM_SCREEN', 0xC0A6), ('ITEM_FACTS', 0xC0D5),
    ('ITEM_MEMBERS', 0xC0E4),
    ('SLOTS', 0xC0ED), ('SAVE_CHOOSE', 0xC138), ('SLOT_NUMBERS', 0xC15E),
    ('SLOT_MEMBER', 0xC168), ('SAVE_QUESTION', 0xC16F), ('QUESTION_DONE', 0xC191),
    ('FILES', 0xC322), ('FILES_FINISHED', 0xC36B), ('FILE_DELETE', 0xC391),
    ('SETTINGS_TEXTS', 0xC19C), ('SETTINGS_WINDOWS', 0xC1B9), ('SETTINGS_CHOOSE', 0xC1F6),
    ('SHOP', 0xC213), ('SHOP_COMMANDS', 0xC2B0), ('SHOP_BUY', 0xC2C1),
    ('SHOP_SELL', 0xC2CB), ('SHOP_MEMBERS', 0xC2D5), ('SHOP_COUNT', 0xC2DE),
    ('SHOP_EQUIPMENT', 0xC309), ('SHOP_COMPARED', 0xC318),
    ('SHOP_FACTS_WEAPON', 0), ('SHOP_FACTS_ARMOUR', 1), ('SHOP_FACTS_HELMET', 2),
    ('SHOP_FACTS_ACCESSORY', 3), ('SHOP_FACTS_OTHER', 4),
    ('NAME', 0xC3BC), ('NAME_ENTERED', 0xC41F), ('MODE', 0xC429),
)

# enum MenuCommandKind
FILL, COPY, WINDOW, FRAME, INSIDE, SWAP, TEXT, PLACE, LINES, KEPT, KEPT_BEFORE, KEPT_EDGES, HANDS, MIX, SHADING = (
    range(15))

# enum MenuLineKind, by how the channel works and which register it feeds, with how the values lie in a run
LINE_KINDS = {
    (0x02, 0x0D): (1, '<H'), (0x02, 0x0E): (2, '<H'), (0x02, 0x0F): (3, '<H'), (0x02, 0x10): (4, '<H'),
    (0x42, 0x11): (5, None), (0x02, 0x12): (6, '<H'), (0x03, 0x0D): (7, '<HH'), (0x00, 0x05): (8, '<B'),
    (0x00, 0x2C): (9, '<B'), (0x04, 0x26): (10, '<BBBB'), (0x00, 0x29): (11, '<B'), (0x40, 0x31): (12, None),
    (0x01, 0x31): (13, '<BB'),
}
LINE_MODE, LINE_MATHS_LIGHT = 8, 13
RUNS_MOST = 24
MIXED = 0x9680


class Lists:
    def __init__(self, rom):
        self.rom = rom
        self.commands, self.runs, self.hands, self.mixes, self.shades = [], [], [], [], []
        self.lengths = BANK | 0xBD18       # by the command's number: the bytes of its record, less one

    def number(self, of, what):
        """The place of a thing in its section; a thing that is there already is not made again."""
        if what not in of:
            of.append(what)
        return of.index(what)

    def run_list(self, raw, form, kind):
        """A table of runs: so many lines, and their value. With bit 7 each line has a value of its own; where the
        values lie elsewhere (form None) that is one of the values of menu_line_table a line."""
        rows, at = [], 0
        while raw[at]:
            lines, at = raw[at], at + 1
            if form is None:
                rows.append((lines & 0x7F, lines >> 7, 0, 0, 0, 0))
                at += 2
                continue
            if lines & 0x80:
                raise ValueError('a value for each line')
            values = list(struct.unpack_from(form, raw, at))
            at += struct.calcsize(form)
            if kind == LINE_MODE:
                values = [values[0] & 7]
            if kind == LINE_MATHS_LIGHT:
                if values[1] & 0xE0 != 0xE0:
                    raise ValueError('light of one colour')
                values[1] &= 0x1F
            rows.append(tuple([lines, 0] + (values + [0] * 4)[:4]))
        if len(rows) > RUNS_MOST:
            raise ValueError('too many runs')
        return self.number(self.runs, tuple(rows))

    def hand_places(self, raw):
        """Six bytes a place: across, down, and where up, down, left and right lead. Those behind the last that anything
        leads to are not places: the tables were copied longer than they are."""
        rows = [tuple(raw[at:at + 6]) for at in range(0, len(raw), 6)]
        last = 0
        for n, row in enumerate(rows):
            if n > last:
                break
            last = max([last] + [to & 0x7F for to in row[2:]])
        # places that nothing leads to, but that the screen begins on
        while (last + 1 < len(rows) and max(to & 0x7F for to in rows[last + 1][2:]) < len(rows)
               and rows[last + 1][1] >= 0x17):
            last += 1
        rows = rows[:last + 1]
        self.hands.append(rows)
        return sum(len(before) for before in self.hands[:-1]), len(rows)

    def mix(self, raw):
        """The picture unit's registers from $2123 to $2132."""
        of_layer = [raw[n >> 1] >> (n % 2 * 4) & 15 for n in range(6)]
        logic = [raw[7] >> (n * 2) & 3 for n in range(4)] + [raw[8] >> (n * 2) & 3 for n in range(2)]
        use = [(bits >> 1 & 1) | (bits & 1) << 1 | (bits >> 3 & 1) << 2 | (bits >> 2 & 1) << 3 | how << 4
               for bits, how in zip(of_layer, logic)]
        if raw[15] != 0xE0 or raw[13] & 0xCD:
            raise ValueError('another mix')
        rest = [raw[13] >> 4 & 3, raw[13] >> 1 & 1, raw[14], 0]
        return self.number(self.mixes, tuple(use + list(raw[3:7]) + list(raw[9:13]) + rest))

    def shading(self, raw):
        parts, at = [], 0
        while not raw[at] & 0x80:
            parts.append((raw[at], raw[at + 1]))
            at += 2
        return self.number(self.shades, tuple(parts))

    def bytes_command(self, to, channel, place):
        """Commands 10 and 14: a table copied to where the last command said."""
        count = self.rom.u8(BANK | place)[0]
        raw = bytes(self.rom.u8(BANK | place + 1, count)) + bytes(8)
        row = dict(kind=None)
        if channel:
            number, kind, form = channel
            row.update(kind=LINES, column=number, row=kind, number=self.run_list(raw, form, kind))
        elif to == 0x9380:
            first, places = self.hand_places(raw[:count])
            row.update(kind=HANDS, number=first, width=places)
        elif to == MIXED:
            row.update(kind=MIX, number=self.mix(raw))
        elif to == 0x9D99:
            row.update(kind=SHADING, number=self.shading(raw))
        elif to in (0x969A, 0x9710):
            # The second is also where the marks of the saved games lie, which are of another kind.
            marks = place in (0xBB68, 0xBB76)
            number = self.run_list(raw, None if marks else '<H', 0)
            row.update(kind=KEPT if to == 0x969A else KEPT_BEFORE, number=number)
        elif to == 0x9750:
            row.update(kind=KEPT_EDGES, number=self.run_list(raw, '<BBBB', 0))
        elif to == 0x4E00:
            return              # a stray: a table that was meant for a channel, over tiles that are never seen
        else:
            raise ValueError('a table to %04X' % to)
        self.commands.append(row)

    def add(self, place):
        start, at, to, channel = len(self.commands), place, None, None
        while True:
            command = self.rom.u8(BANK | at)[0]
            if command & 0x80:
                return start
            size = self.rom.u8(self.lengths + command)[0] + 1
            d = self.rom.u8(BANK | at + 1, size)
            at += size + 1
            word = d[0] | d[1] << 8
            row = None
            if command == 0:
                tile = d[2] | d[3] << 8
                row = dict(kind=FILL, number=word // 2, tile=tile & 0x3FF, look=tile >> 8 & 0xFC)
            elif command in (2, 16):
                row = dict(kind=COPY if command == 2 else SWAP, from_column=d[0], from_row=d[1], column=d[2], row=d[3],
                           width=d[4], height=d[5])
            elif command in (4, 18, 20):
                row = dict(kind={4: WINDOW, 18: FRAME, 20: INSIDE}[command], design=d[0], look=d[1], column=d[2],
                           row=d[3], width=d[4], height=d[5])
            elif command == 6:
                row = dict(kind=TEXT, number=word, column=d[2], row=d[3], how=d[4])
            elif command == 8:
                to, channel = word, None
                if 0x2E00 <= word < 0x5E00:
                    row = dict(kind=PLACE, number=(word - 0x2E00) // 2)
            elif command == 12:
                kind, form = LINE_KINDS[(d[2], d[3])]
                channel = (word >> 4 & 7, kind, form)
            elif command in (10, 14):
                self.bytes_command(to, channel, word)
                channel = None
            else:
                raise ValueError('command %d' % command)
            if row:
                self.commands.append(row)
            if command == 12 and self.rom.u8(BANK | at)[0] not in (10, 14):
                # The screen fills the table in itself: the channel alone is set up.
                self.commands.append(dict(kind=LINES, column=channel[0], row=channel[1],
                                          number=self.run_list(bytes(8), '<H', 0)))
                channel = None


FIELDS = ('kind', 'look', 'design', 'how', 'column', 'row', 'width', 'height', 'from_column', 'from_row',
          'tile', 'number')

# ---- the texts ----

TEXTS = 64
END, NEW_LINE, GO_TO, NUMBER, INSERT, NAME, PALETTE, SIGN, BLANKS, MODE, LOOK, HEX, BELOW = range(13)

# enum MenuValue, by where the original has the value.
VALUES = (
    0x9AE0, 0x9AA2, 0x9A93, 0x9ACF, 0x9A97, 0x9A99, 0x9ACD, 0x9ACE,
    0x9AC6, 0x9AC7, 0x9AC8, 0x9AC9, 0x9ACA, 0x9ACB, 0x9ACC, 0x9AA3, 0x9ABB, 0x9ABD,
    0x9B1C, 0x9B1D, 0x9B1E, 0x9B1F, 0x9B20, 0x9B21, 0x9B22, 0x9B23, 0x9B24, 0x9B25,
    0x9D96, 0x2C53, 0x98C4, 0x98C0, 0x9890, 0x0D4D, 0x04CB, 0x1044, 0x0F00,
)
WEARERS, WEARERS_FIRST = 0x9890, 64             # seven names of six letters
# The looks: text_looks[0] to [10], then the one of few hit points, that of the way to the next technique, and the plain
# one.
LOOKS = {0x0D4D + n: n for n in range(11)}
LOOKS.update({0x0D5D: 11, 0x0D5E: 12, 0x0051: 13})


def text(rom, bank, at, out, inside=False):
    """One text. What a value is comes in place of where it is, and a text within a text is written out."""
    while True:
        code = rom.u8(bank << 16 | at)[0]
        d = rom.u8(bank << 16 | at + 1, 4) if at < 0xFFFB else [0] * 4
        at += 1
        word = d[0] | d[1] << 8
        if code >= 16:
            out.append(code)
        elif code == END:
            if not inside:
                out.append(END)
            return
        elif code == NEW_LINE:
            out.append(NEW_LINE)
        elif code == GO_TO:
            out += (GO_TO, word // 2 % 32, word // 64)
            at += 2
        elif code == NUMBER:
            out += (NUMBER, VALUES.index(word), d[2])
            at += 4
        elif code == INSERT:
            if d[2] == 0x7E:
                out.append(INSERT)
            else:
                text(rom, d[2], word, out, True)
            at += 3
        elif code == NAME:
            wearer = (word - WEARERS) // 6
            out += (NAME, WEARERS_FIRST + wearer if 0 <= wearer < 7 else VALUES.index(word))
            at += 2
        elif code == PALETTE:
            out += (PALETTE, LOOKS[word])
            at += 2
        elif code == SIGN:
            out.append(SIGN)
            at += 2
        elif code in (BLANKS, MODE, LOOK):
            out += (code, d[0])
            at += 1
        elif code == BELOW:
            out += (BELOW, d[0], VALUES.index(d[1] | d[2] << 8))
            at += 3
        else:
            raise ValueError('text code %d' % code)


def menu_texts(rom):
    out = []
    for place in rom.u16(BANK | 0xC457, TEXTS):
        one = []
        text(rom, 0xFF, place, one)
        out.append(bytes(one))
    return out


def build(rom, pack):
    lists, starts = Lists(rom), []
    facts = rom.u16(0xC2DFC5, 5)
    for name, place in LISTS:
        starts.append(len(lists.commands))
        if name.startswith('SHOP_FACTS'):
            place = facts[place]
        lists.add(place)
    starts.append(len(lists.commands))
    pack.numbers('menu_list_starts', 'u16', starts)
    pack.records('menu_commands', '10B2H', [[row.get(field, 0) for field in FIELDS] for row in lists.commands])
    pack.records('menu_run_lists', 'Bx' + 'BB4H' * RUNS_MOST,
                 [[len(runs)] + [v for run in runs for v in run] + [0] * 6 * (RUNS_MOST - len(runs))
                  for runs in lists.runs])
    pack.records('menu_hand_places', '6B', [place for places in lists.hands for place in places])
    pack.records('menu_mixes', '18B', lists.mixes)
    most = 12
    pack.records('menu_shadings', 'B' + 'BB' * most,
                 [[len(parts)] + [v for part in parts for v in part] + [0] * 2 * (most - len(parts))
                  for parts in lists.shades])
    pack.blocks('menu_texts', menu_texts(rom))
