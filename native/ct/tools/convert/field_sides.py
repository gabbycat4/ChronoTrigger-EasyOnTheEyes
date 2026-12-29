"""field_sides.py: what stands beside the places that are narrower than a wide window (src/data/field_sides_tables.h,
src/field/map_sides.c).

It is laid in map tiles, and they come from the game's own maps: from this one and from others with the same art. Two
rules serve most places:

  - A place whose rim is all of one colour goes on with it: the dark round a room, in the shade that this room has.
  - For all others field_side_patches.py says from which map a piece is cut out and where it goes. A piece is laid so
    that wherever two of them meet, tiles stand side by side that do so somewhere in the game, or that fit as well.
    Where no piece fits, the two are cut into each other here, along the line where they differ least, in new tiles.

Rooms have few pieces, which close a wall that ran into the edge of the screen, and the dark round them (`fill`).
"""
import copy
import functools
import struct

from . import field_moving, field_places, field_side_bridge, field_side_earth, field_side_growth, \
    field_side_mist, field_side_moonlight, field_side_rooms, field_side_scatter, field_side_sea, field_side_shapes, \
    field_side_valley, field_side_water
from . import field_side_halls
from . import field_side_huts
from . import field_side_more
from . import last_battle_sides
from . import pack as packing
from .field_side_patches import ENDS, SIDES
from .field_side_quilt import Quilt
from .field_side_sky import NightSky
from .side_by_side import side_by_side


PLACES, NOTHING = 512, 0xFF
COLUMNS = 52                            # map tiles in a picture of 32:9, and a little more
SCREEN = 16                             # and in the original's
MAP_SIDE = 64                           # map tiles that a map has room for each way
SET_TILES = 512                         # from here on a number means one of the new tiles
FIRST_TILE = 1024                       # FIELD_SIDE_TILES (field/field_video.h)
DOTS = 16
TIME_GATES = 0x1A6, 0x1A7               # scenes take their pictures out of these maps: nothing is added to layer 1
WATER_FIRST = 81                        # the first colour of Lavos' water


COPIED = (                              # place; from column, row to column, row; to column, row; layers
    (0x0F4, 16, 48, 31, 63, 48, 16, (0, 1)),
    (0x1B3, 29, 0, 31, 6, 7, 2, (0,)), (0x1B3, 12, 9, 12, 13, 9, 4, (0,)), (0x1B3, 5, 0, 20, 9, 0, 0, (0,)))


class Maps:
    """The places as the game has them, out of the sections of field_places.py."""

    def __init__(self, rom):
        pack, moving = packing.Pack(), packing.Pack()
        field_places.build(rom, pack)
        field_moving.build(rom, moving)
        self.records = list(struct.iter_unpack('<4B2H5Bx', pack.data('place_records')))
        self.layouts = list(struct.iter_unpack('<4I10B4b3B3x', pack.data('place_layouts')))
        tiles = pack.data('layout_tiles')
        self.tiles = list(struct.unpack('<%dH' % (len(tiles) // 2), tiles))
        self.copy_pieces()
        self.sets = (pack.blocks_of('place_tile_sets'), pack.blocks_of('place_over_sets'))
        self.sheet_sets = pack.data('ground_sheet_sets')
        self.sheets = (pack.blocks_of('ground_sheets'), pack.blocks_of('over_sheets'))
        self.colours_of = pack.data('place_colours')
        self.moving, self.moving_sheets = moving.data('place_moving_tiles'), moving.blocks_of('moving_tile_sheets')
        self.ground_sets = {}
        self.sets_of, self.seen_parts = {}, {}
        for place, record in enumerate(self.records):
            if record[1] != NOTHING:
                self.sets_of.setdefault(record[4], []).append(record[1])
                self.seen_parts.setdefault(record[4], set()).add(self.limits(place))

    def copy_pieces(self):
        """Some scripts lay one piece of the map over another as the place begins, and sides stand beside that. Such a
        place has a layout of its own here, as others may show the same map without it."""
        for place in dict.fromkeys(piece[0] for piece in COPIED):
            record, layout = self.records[place], self.layouts[self.records[place][4]]
            starts = []
            for layer in range(3):
                many = layout[4 + layer * 2] * layout[5 + layer * 2]
                starts.append(len(self.tiles))
                self.tiles += self.tiles[layout[layer]:layout[layer] + many]
            self.records[place] = (*record[:4], len(self.layouts), *record[5:])
            self.layouts.append((*starts, *layout[3:]))
        for place, first, top, last, foot, to_column, to_row, layers in COPIED:
            for layer in layers:
                columns, _ = self.size(self.layout(place), layer)
                start = self.layouts[self.layout(place)][layer]
                for row in range(foot - top + 1):
                    for column in range(last - first + 1):
                        self.tiles[start + (to_row + row) * columns + to_column + column] = \
                            self.tiles[start + (top + row) * columns + first + column]

    def set_for(self, layout, own):
        """The set of map tiles that a layout's numbers are of: a place's own, if some place shows it with that."""
        return own if own in self.sets_of[layout] else self.sets_of[layout][0]

    def together(self, layout, one, other):
        """Whether some place shows both of two tiles: maps have places side by side that have nothing in common."""
        return any(all(left <= column <= right and top <= row <= bottom for column, row in (one, other))
                   for left, right, top, bottom in self.seen_parts[layout])

    def layout(self, place):
        return self.records[place][4]

    def size(self, layout, layer):
        return self.layouts[layout][4 + layer * 2:6 + layer * 2]

    def limits(self, place):
        """The first and last column and row that may be seen. They can lie past the layer, where it goes round."""
        left, right, top, bottom, whole = self.records[place][6:11]
        columns, rows = self.size(self.layout(place), 0)
        if whole:
            return 0, columns - 1, 0, rows - 1
        return left, right if left >= columns else min(right, columns - 1), \
            top, bottom if top >= rows else min(bottom, rows - 1)

    def seen(self, place, layer):
        layout = self.layouts[self.layout(place)]
        if layer == 2 and (not layout[10] or self.records[place][2] == NOTHING):
            return False
        return bool((layout[18] | layout[19]) >> layer & 1)

    def goes_along(self, place, layer):
        """Whether a layer that is seen keeps step with the first."""
        own_2, own_3, half, x_2, y_2, x_3, y_3 = self.layouts[self.layout(place)][11:18]
        if layer == 1 and (own_2 or half or x_2 or y_2) or layer == 2 and (own_3 or x_3 or y_3):
            return False
        return self.seen(place, layer)

    def tile(self, layout, layer, column, row):
        columns, rows = self.size(layout, layer)
        return self.tiles[self.layouts[layout][layer] + row % rows * columns + column % columns]

    def colours(self, place):
        number = self.records[place][3]
        colours = [0] * 256
        if number != NOTHING:
            values = struct.unpack_from('<105H', self.colours_of, number * 210)
            for n, colour in enumerate(values):
                colours[(n // 15 + 1) * 16 + n % 15 + 1] = colour
        return colours

    def ground(self, number):
        """The tiles that a set of map tiles is drawn with, and which of them move by themselves."""
        if number not in self.ground_sets:
            art, moves = bytearray(1024 * 64), set()
            for n, sheet in enumerate(self.sheet_sets[number * 8:number * 8 + 6]):
                if sheet != NOTHING:
                    data = self.sheets[0][sheet][:(128 if n < 5 else 124) * 64]
                    art[(256 + n * 128) * 64:(256 + n * 128) * 64 + len(data)] = data
            for n in range(12):
                first, *others = struct.unpack_from('<17H', self.moving, number * 12 * 34 + n * 34)
                if first != 0xFFFF:
                    data = self.moving_sheets[number][others[8] * 64:others[8] * 64 + 256]
                    art[first * 64:first * 64 + len(data)] = data
                    moves.update(range(first, first + 4))
            self.ground_sets[number] = bytes(art), moves
        return self.ground_sets[number]


class Look:
    """What a map tile looks like: 16 rows of 16 dots, each 16 times its palette and its colour's number there, or 0 for
    see-through, and the cells that it is made of."""

    def __init__(self, dots, cells):
        self.dots, self.cells = dots, cells


class Side:
    """The sides of some layers of a place, that are laid together."""

    def __init__(self, maps, place, layers, first, last, top, rows, columns):
        self.maps, self.place, self.layers = maps, place, layers
        self.first, self.last, self.top, self.rows, self.columns = first, last, top, rows, columns
        self.layout = maps.layout(place)
        self.set, self.over = maps.records[place][1], maps.records[place][2]
        self.colours = maps.colours(place)
        self.cells = {}                 # (column, row): the layout, column and row that it is taken from
        self.mended = {}                # (layer, column, row): a Look of its own
        self.looks = {}

    def sent(self):
        """Ready to go from one process to another: without the maps, which are there already."""
        self.maps = None
        return self

    def lay(self, fill, patches):
        if fill is not None:
            for row in range(self.top, self.top + self.rows):
                for column in self.beside():
                    self.cells[column, row] = fill
        for layout, from_x, from_y, column, row, wide, high in patches:
            for y in range(high):
                for x in range(wide):
                    self.cells[column + x, row + y] = (layout, from_x + x, from_y + y)

    def without(self, layer):
        """The same side for its other layers alone."""
        if layer not in self.layers:
            return self
        rest = copy.copy(self)
        rest.layers = [other for other in self.layers if other != layer]
        return rest

    def put_sky(self, skies):
        """The rows of a sky for the left and the right of layer 2. The open sea below it stays as it is."""
        high = len(skies[0]) // DOTS
        for layer, column, row in list(self.mended):
            if row == high or self.number(1, self.source(column, row)) == field_side_bridge.SEA:
                del self.mended[layer, column, row]
        for dots, at in zip(skies, (self.first - self.columns, self.last + 1)):
            for row in range(len(dots) // DOTS):
                for column in range(self.columns):
                    look = [line[column * DOTS:column * DOTS + DOTS] for line in dots[row * DOTS:row * DOTS + DOTS]]
                    self.mended[1, at + column, row] = Look(look, [(None, 0, 0, 0, 0)] * 4)

    def beside(self):
        return [*range(self.first - self.columns, self.first), *range(self.last + 1, self.last + 1 + self.columns)]

    def source(self, column, row):
        """Where the tile at a place comes from: of the side, or of the place itself."""
        if not self.top <= row < self.top + self.rows:
            return None
        if self.first <= column <= self.last:
            return self.layout, column, row
        return self.cells.get((column, row))

    def number(self, layer, source):
        return self.maps.tile(source[0], layer, source[1], source[2])

    def set_of(self, source):
        return self.maps.set_for(source[0], self.set)

    def has_too(self, tiles, tile):
        """Whether this place's own set has the same tile under the same number as another set."""
        return self.maps.ground(tiles)[0][tile * 64:tile * 64 + 64] == self.maps.ground(self.set)[0][tile * 64:tile * 64 + 64]

    def look(self, layer, column, row):
        return self.mended.get((layer, column, row)) or self.look_of(layer, self.source(column, row))

    def look_of(self, layer, source):
        number, tiles = self.number(layer, source), self.set_of(source)
        if (layer, number, tiles) not in self.looks:
            if layer < 2:
                art, _ = self.maps.ground(tiles)
                cells, colours = self.maps.sets[0][tiles], 16
            else:
                art, cells, colours = self.maps.sheets[1][self.over], self.maps.sets[1][self.over], 4
            cells = [struct.unpack_from('<H4B', cells, (number * 4 + n) * 6) for n in range(4)]
            dots = [[0] * DOTS for _ in range(DOTS)]
            for n, (tile, palette, _, across, down) in enumerate(cells):
                for y in range(8):
                    for x in range(8):
                        dot = art[tile * 64 + (7 - y if down else y) * 8 + (7 - x if across else x)]
                        dots[n // 2 * 8 + y][n % 2 * 8 + x] = palette * colours + dot if dot else 0
            if layer < 2 and tiles != self.set:
                cells = [cell if self.has_too(tiles, cell[0]) else (None, 0, cell[2], 0, 0) for cell in cells]
            self.looks[layer, number, tiles] = Look(dots, cells)
        return self.looks[layer, number, tiles]

    def put_end(self, layer, x, y, wide, high, to_x, to_y):
        """A rectangle of the layer's dots once more at a place beside it."""
        dots = {}
        for down in range(high):
            for across in range(wide):
                look = self.look(layer, (x + across) // DOTS, (y + down) // DOTS)
                dots.setdefault(((to_x + across) // DOTS, (to_y + down) // DOTS), {})[
                    (to_x + across) % DOTS, (to_y + down) % DOTS] = look.dots[(y + down) % DOTS][(x + across) % DOTS]
        for (column, row), new in dots.items():
            if self.first <= column <= self.last:
                continue
            there = self.look(layer, column, row)
            rows = [[new.get((n, line)) or there.dots[line][n] for n in range(DOTS)] for line in range(DOTS)]
            for quarter in range(4):
                top, left = quarter // 2 * 8, quarter % 2 * 8
                self.one_palette(rows, [(n, line) for line in range(top, top + 8) for n in range(left, left + 8)])
            self.mended[layer, column, row] = Look(rows, [(None, 0, cell[2], 0, 0) for cell in there.cells])

    # ---- where two pieces do not fit ----

    def goes_round_wider(self):
        return self.last - self.first + 1 + 2 * self.columns == MAP_SIDE

    def ground_layers(self):
        return [layer for layer in self.layers if layer < 2]

    def seen_dot(self, looks, x, y):
        """The colour of what lies in front, of the looks of layer 1 and layer 2."""
        quarter = y // 8 * 2 + x // 8
        first = [(look.cells[quarter][2], look.dots[y][x]) for look in looks]
        front = [dot for high, dot in first if high and dot] + [dot for high, dot in first if not high and dot]
        return self.colours[front[0]] if front else self.colours[0]

    def edge(self, looks, side):
        """The colours along a side of a tile: 'left', 'right', 'top' or 'foot'."""
        places = {'left': [(0, n) for n in range(DOTS)], 'right': [(DOTS - 1, n) for n in range(DOTS)],
                  'top': [(n, 0) for n in range(DOTS)], 'foot': [(n, DOTS - 1) for n in range(DOTS)]}[side]
        return [self.seen_dot(looks, x, y) for x, y in places]

    def next_to(self, source, across, down):
        """What stands beside a tile in the map it is from, or nothing at that map's edge."""
        layout, column, row = source
        columns, rows = self.maps.size(layout, self.layers[0])
        if not 0 <= column + across < columns or not 0 <= row + down < rows:
            return None
        if 0 in self.layers and not self.maps.together(layout, (column, row), (column + across, row + down)):
            return None
        return layout, column + across, row + down

    def does_not_fit(self, here, there, down):
        """Whether two tiles side by side, or one above the other, are seen to be cut: they differ along their edge by
        much more than either does from what stood there in its own map."""
        one, other = self.source(*here), self.source(*there)
        if one is None or other is None or self.next_to(one, not down, down) == other:
            return False
        layers = self.ground_layers()
        far, near = ('foot', 'top') if down else ('right', 'left')
        edge = self.edge([self.look(layer, *here) for layer in layers], far)
        edge_there = self.edge([self.look(layer, *there) for layer in layers], near)
        apart = differ(edge, edge_there)
        usual = []
        after, before = self.next_to(one, not down, down), self.next_to(other, -(not down), -down)
        if after:
            usual.append(differ(edge, self.edge([self.look_of(layer, after) for layer in layers], near)))
        if before:
            usual.append(differ(self.edge([self.look_of(layer, before) for layer in layers], far), edge_there))
        return apart > (max(usual) * 5 // 4 if usual else 0) + 4 * DOTS

    def mend(self):
        """Cuts pieces that do not fit into each other. Each run of tiles along a seam is done in one go."""
        columns = range(self.first - self.columns, self.last + 1 + self.columns)
        rows = range(self.top, self.top + self.rows)
        for down in (False, True):
            lines, along = (rows, columns) if down else (columns, rows)
            for line in lines[:-1]:
                run = []
                for place in [*along, None]:
                    here, there = ((place, line), (place, line + 1)) if down else ((line, place), (line + 1, place))
                    if place is not None and self.does_not_fit(here, there, down):
                        run.append((here, there))
                        continue
                    if run:
                        self.cut(run, down)
                    run = []

    def cut(self, run, down):
        """Along a run of pairs of tiles: the one goes on into the other up to the line where they differ least."""
        layers = self.ground_layers()
        strips = []
        for here, there in run:
            after = self.next_to(self.source(*here), not down, down)
            before = self.next_to(self.source(*there), -(not down), -down)
            tiles = []                  # place, what it has if it is the one's, and if it is the other's
            for place, other, first in ((here, before, True), (there, after, False)):
                if self.first <= place[0] <= self.last or other is None:
                    continue
                own = [self.look(layer, *place) for layer in layers]
                taken = [self.look_of(layer, other) for layer in layers]
                tiles.append((place, own, taken) if first else (place, taken, own))
            strips.append((tiles, len(tiles) == 1 and tiles[0][0] == there))
        apart = []                      # for each line across the seam, how far the two differ at each of its 32 dots
        for tiles, _ in strips:
            for n in range(DOTS):
                line = [None] * (2 * DOTS)
                for place, one, other in tiles:
                    at = 0 if place in (pair[0] for pair in run) else DOTS
                    for deep in range(DOTS):
                        x, y = (n, deep) if down else (deep, n)
                        line[at + deep] = colours_apart(self.seen_dot(one, x, y), self.seen_dot(other, x, y))
                apart.append(line)
        cuts = least_line(apart)
        for number, (tiles, _) in enumerate(strips):
            for place, one, other in tiles:
                at = 0 if place == run[number][0] else DOTS
                taken = [[cuts[number * DOTS + (x if down else y)] > at + (y if down else x) for x in range(DOTS)]
                         for y in range(DOTS)]
                for layer, first, second in zip(layers, one, other):
                    self.mended[(layer, *place)] = self.joined(first, second, taken)

    def joined(self, one, other, taken):
        """A look with the dots of one where `taken` says so, and else of the other. A quarter with tiles that move is
        not divided."""
        _, moves = self.maps.ground(self.set)
        dots = [[0] * DOTS for _ in range(DOTS)]
        cells = []
        for quarter in range(4):
            top, left = quarter // 2 * 8, quarter % 2 * 8
            places = [(x, y) for y in range(top, top + 8) for x in range(left, left + 8)]
            many = sum(taken[y][x] for x, y in places)
            pair = one.cells[quarter], other.cells[quarter]
            whole = many in (0, 64) or any(cell is not None and cell[0] in moves for cell in pair)
            more = one if many >= 32 else other
            cells.append(more.cells[quarter] if whole else (None, 0, more.cells[quarter][2], 0, 0))
            for x, y in places:
                look = more if whole else one if taken[y][x] else other
                dots[y][x] = look.dots[y][x]
            if not whole:
                self.one_palette(dots, places)
        return Look(dots, cells)

    def one_palette(self, dots, places, colours=16):
        """The dots of a tile in the palette that most of them have, the others in its colours that come nearest."""
        many = {}
        for x, y in places:
            if dots[y][x]:
                many[dots[y][x] // colours] = many.get(dots[y][x] // colours, 0) + 1
        if len(many) < 2:
            return
        palette = max(sorted(many), key=many.get)
        for x, y in places:
            dot = dots[y][x]
            if dot and dot // colours != palette:
                dots[y][x] = min(range(palette * colours + 1, palette * colours + colours),
                                 key=lambda n: colours_apart(self.colours[n], self.colours[dot]))


def colours_apart(one, other):
    if one == other:
        return 0
    return sum(abs((one >> part & 31) - (other >> part & 31)) for part in (0, 5, 10))


def differ(edge, other):
    """How far two edges are apart; a dot may have its like one further on."""
    all_dots = 0
    for n in range(DOTS):
        near = other[max(n - 1, 0):n + 2]
        all_dots += min(colours_apart(edge[n], colour) for colour in near)
    return all_dots


def least_line(apart):
    """For each line the place where a cut across them all goes over the least difference; None can not be passed."""
    never = 1 << 30
    wide = len(apart[0])
    sums, froms = [], []
    before = [0] * (wide + 1)
    for line in apart:
        costs, came = [], []
        for cut in range(wide + 1):     # the first dot that is the other's
            near = [n for n in (cut, cut - 1, cut + 1) if 0 <= n <= wide]
            best = min(near, key=lambda n: before[n])
            beside = [line[n] for n in (cut - 1, cut) if 0 <= n < wide]
            open_dots = [cost for cost in beside if cost is not None]
            # The edge between the two tiles, where one of them can not be changed, is open to a cut as well.
            cost = sum(open_dots) * 2 // len(open_dots) if open_dots else never
            costs.append(min(before[best] + cost, never))
            came.append(best)
        sums.append(costs)
        froms.append(came)
        before = costs
    cut = min(range(wide + 1), key=lambda n: before[n])
    cuts = []
    for came in reversed(froms):
        cuts.append(cut)
        cut = came[cut]
    return cuts[::-1]


# ---- the two rules ----

def rim(side):
    """The tiles of the place's own first and last column."""
    return [(side.layout, column, row) for column in (side.first, side.last)
            for row in range(side.top, side.top + side.rows)]


def one_colour(side, source):
    """The colour of a tile that has only one, in all its layers together, or None."""
    looks = [side.look_of(layer, source) for layer in side.ground_layers()]
    colours = {side.seen_dot(looks, x, y) for x in range(DOTS) for y in range(DOTS)}
    return colours.pop() if len(colours) == 1 else None


def of_one_colour(maps, place):
    """The side of a place whose rim is all of one colour, or None. Nothing is needed beside pure black, unless another
    layer goes on there."""
    left, right, top, bottom = maps.limits(place)
    if place in TIME_GATES or maps.records[place][1] == NOTHING or bottom < top:
        return None
    if not SCREEN <= right - left + 1 < COLUMNS - 2:
        return None
    layers = [layer for layer in range(3) if maps.goes_along(place, layer)]
    side = Side(maps, place, layers, left, right, top, bottom - top + 1, (COLUMNS - (right - left + 1) + 1) // 2)
    sources = rim(side)
    colours = {one_colour(side, source) for source in sources}
    overs = {side.number(2, source) for source in sources} if 2 in layers else {0}
    others = any(maps.seen(place, layer) and not maps.goes_along(place, layer) for layer in (1, 2))
    if len(colours) != 1 or None in colours or len(overs) != 1 or colours == {0} and not others:
        return None
    side.lay(sources[0], ())
    return side


def patches_of(patches):
    """The patches of a line of the table, seven numbers each."""
    numbers = [int(n) for n in patches.replace(';', ' ').replace(',', ' ').split()]
    return zip(*[iter(numbers)] * 7)


def composed(maps):
    """The sides of the table, by place."""
    sides, coasts = {}, {place for places, *_ in (*field_side_sea.SIDES, *field_side_more.SIDES,
                                                  *field_side_rooms.SIDES) for place in places}
    lines = (*(line for line in SIDES if line[0][0] not in coasts), *field_side_sea.SIDES, *field_side_more.SIDES,
             *field_side_huts.SIDES, *field_side_rooms.SIDES)

    def of_line(number):
        places, layers, first, last, top, rows, columns, fill, patches = lines[number]
        side = Side(maps, places[0], [int(n) - 1 for n in layers], first, last, top, rows, columns)
        side.lay(fill, patches_of(patches))
        if side.ground_layers() and places[0] not in (*field_side_sea.AS_LAID, *field_side_more.AS_LAID,
                                                         *field_side_huts.RIMS, *field_side_rooms.AS_LAID):
            side.mend()
        if places[0] in field_side_huts.RIMS:
            field_side_huts.lay(side, Look)
        for of, layer, grow in field_side_growth.GROWN:
            if places[0] in of and layer in side.layers:
                grow(side, Look)
        for of, finish in field_side_more.FINISHED:
            if places[0] in of and 0 in side.layers:
                finish(side)
        for of, sky, high in field_side_sea.SKIES:
            if places[0] in of:
                side.put_sky(field_side_bridge.cape(whole_layer(maps, *field_side_bridge.PATTERN)[1], sky, high * DOTS))
        field_side_rooms.put(side, places[0])
        for of, layer, ends in ENDS:
            if places[0] in of and layer - 1 in side.layers:
                for end in ends:
                    side.put_end(layer - 1, *end)
        return side.sent()

    for line, side in zip(lines, side_by_side(of_line, len(lines))):
        side.maps = maps
        for place in line[0]:
            sides.setdefault(place, []).append(side)
    return sides


def in_front(own, row):
    """Whether the layer's tiles stand in front in a row: as most of those do that have anything in them, there or,
    if that row is empty, in all the layer."""
    for rows in ([row], sorted({at for _, at in own})):
        marks = [look.cells[y // 8 * 2 + x // 8][2] for (_, at), look in own.items() if at in rows
                 for y in (0, 8) for x in (0, 8) if any(any(line[x:x + 8]) for line in look.dots[y:y + 8])]
        if marks:
            return max(set(marks), key=marks.count)
    return 0


def painted(maps, places, layer, first, last, rows, paint):
    """The side of a layer that is worked out dot by dot: `paint` gives the rows of the left and of the right one, out
    of the layer's own picture. `first` ALL_ROUND: the layer goes round with its sides as a wider one."""
    columns = (COLUMNS - SCREEN) // 2
    if first is ALL_ROUND:
        first, last = last if isinstance(last, tuple) else (0, last)
        columns = (MAP_SIDE - (last - first + 1)) // 2
    top, rows = rows if isinstance(rows, tuple) else (0, rows)
    side = Side(maps, places[0], [layer], first, last, top, rows, columns)
    own = {(column, row): side.look(layer, column, top + row) for row in range(rows)
           for column in range(first, last + 1)}
    picture = [[dot for column in range(first, last + 1) for dot in own[column, y // DOTS].dots[y % DOTS]]
               for y in range(rows * DOTS)]
    colours = 4 if layer == 2 else 16
    for dots, at, edge in zip(paint(side, picture), (first - columns, last + 1), (first, last)):
        for row in range(rows):
            high = in_front(own, row)
            for column in range(columns):
                look = [list(line[column * DOTS:column * DOTS + DOTS])
                        for line in dots[row * DOTS:row * DOTS + DOTS]]
                for quarter in range(4):
                    top, left = quarter // 2 * 8, quarter % 2 * 8
                    side.one_palette(look, [(x, y) for y in range(top, top + 8) for x in range(left, left + 8)],
                                     colours)
                side.mended[layer, at + column, side.top + row] = Look(look, [(None, 0, high, 0, 0)] * 4)
    return side


def quilted(sources=(), layings=1, first=1, **how):
    """More of the layer's own picture, laid of pieces of it (field_side_quilt.py). `sources`: other places whose
    layer has the same art: place, layer, the columns and rows of dots, and what row of the picture the first is. Of
    several `layings` from `first` on the one is taken whose pieces fit best."""
    def paint(side, picture):
        colours = side.colours
        apart = functools.lru_cache(None)(lambda one, other: colours_apart(colours[one], colours[other]))
        others = []
        for place, layer, x, end_x, y, end_y, at in sources:
            _, whole = whole_layer(side.maps, place, layer)
            others.append((whole[y:end_y], x, end_x, -at))
        wide, there = side.columns * DOTS, len(picture[0])

        def laid(chance):
            quilt = Quilt(picture, apart, least_line, sources=others, chance=chance, **how)
            if side.goes_round_wider():
                rows = quilt.lay(there, 2 * wide, True, True)
                return quilt.cost, [row[wide:] for row in rows], [row[:wide] for row in rows]
            return (*reversed((quilt.lay(there, wide, True, False), quilt.lay(-wide, wide, False, True), quilt.cost)),)

        return min((laid(chance) for chance in range(first, first + layings)), key=lambda one: one[0])[1:]
    return paint


def valley(side, picture):
    """The valley of the North Cape, of place 1CB's picture, which has nothing else in it (field_side_valley.py)."""
    apart = functools.lru_cache(None)(lambda one, other: colours_apart(side.colours[one], side.colours[other]))
    _, clean = whole_layer(side.maps, 0x1CB, 1)
    return [field_side_valley.beside(clean[:len(picture)], on_left, side.columns * DOTS, apart, least_line)
            for on_left in (True, False)]


def earth(side, picture):
    apart = functools.lru_cache(None)(lambda one, other: colours_apart(side.colours[one], side.colours[other]))
    return [field_side_earth.beside(picture, on_left, side.columns * DOTS, apart, least_line)
            for on_left in (True, False)]


def scattered(lay=field_side_scatter.scattered, **how):
    """The things of a layer's sky at other places (field_side_scatter.py)."""
    def paint(side, picture):
        def bright(dot):
            return sum(side.colours[dot] >> part & 31 for part in (0, 5, 10))
        wide = side.columns * DOTS
        rows = lay(picture, 2 * wide, bright, **how)
        return [row[wide:] for row in rows], [row[:wide] for row in rows]
    return paint


def water(side, picture):
    waves = [[dot - WATER_FIRST for dot in row] for row in picture]
    return [[[wave + WATER_FIRST for wave in row] for row in field_side_water.beside(waves, on_left, side.columns * DOTS)]
            for on_left in (True, False)]


def night_sky(side, picture):
    sky = NightSky(picture, side.colours, least_line, colours_apart)
    return sky.beside(True, side.columns * DOTS, 3), sky.beside(False, side.columns * DOTS, 34)


def whole_layer(maps, place, layer):
    side = Side(maps, place, [layer], 0, 0, 0, 1, 0)
    columns, rows = maps.size(side.layout, layer)
    return side, [[dot for column in range(columns)
                   for dot in side.look_of(layer, (side.layout, column, y // DOTS)).dots[y % DOTS]]
                  for y in range(rows * DOTS)]


def bridge(side, picture):
    return field_side_bridge.bridge(whole_layer(side.maps, side.place, side.layers[0])[1])


def bridge_broken(side, picture):
    shore = next(line for line in field_side_sea.SIDES if side.place in line[0])
    laid = Side(side.maps, side.place, [0, 1], *shore[2:7])
    laid.lay(shore[7], patches_of(shore[8]))
    rows = [[dot for column in range(*field_side_bridge.SHORE) for dot in laid.look(1, column, y // DOTS).dots[y % DOTS]]
            for y in range(16 * DOTS)]
    whole = whole_layer(side.maps, side.place, side.layers[0])[1]
    at = field_side_bridge.PLAIN * DOTS
    return field_side_bridge.broken(whole, [row[at:at + DOTS] for row in whole[4 * DOTS:5 * DOTS]], rows)


def mist(side, picture):
    return [field_side_mist.beside(picture, on_left, side.columns * DOTS) for on_left in (True, False)]


def both(shape, **how):
    """A function of field_side_shapes.py for either side."""
    def paint(side, picture):
        return [shape(picture, on_left, side.columns * DOTS, **how) for on_left in (True, False)]
    return paint


def rays(side, picture):
    def bright(dot):
        return sum(side.colours[dot] >> part & 31 for part in (0, 5, 10))
    return [field_side_shapes.rays(picture, on_left, side.columns * DOTS, (128, 126), bright)
            for on_left in (True, False)]


def last_battle(side, picture):
    return last_battle_sides.burst(bytes(dot for row in picture for dot in row), side.columns * DOTS)


def omen_deck(side, picture):
    """The deck of the Black Omen comes to its end, and the Earth's rim goes on behind it."""
    rows = []
    for on_left in (True, False):
        wide = side.columns * DOTS
        deck = field_side_shapes.tips(picture, on_left, wide, 84, 1.4)
        rim = field_side_shapes.earth_rim(picture, on_left, wide, 84)
        rows.append([[one or other for one, other in zip(*two)] for two in zip(deck, rim)])
    return rows


def moonlit(side, picture):
    return [field_side_moonlight.beside(picture, on_left, side.columns * DOTS) for on_left in (True, False)]


def tower_sky(from_x, down):
    """The same sky behind Magus' tower, which hides what is on the left: the tower's picture has the sky from `from_x`
    on in its first column, and so many dots lower. What is above the bridge's picture is in the one of place 0B6,
    which has the sky lowest."""
    lowest = 64

    def paint(side, picture):
        of, whole = whole_layer(side.maps, 0x01C, 1)
        above = whole_layer(side.maps, 0x0B6, 1)[1][lowest - down:lowest]
        like = {dot: min(range(17, 32), key=lambda n: colours_apart(side.colours[n], of.colours[dot]))
                for dot in range(64, 128)}
        wide = side.columns * DOTS
        _, more = night_sky(side, whole)
        rows = []
        for y in range(len(picture)):
            row = max(0, y - down)
            own = above[y] if y < down else [like.get(dot, dot) for dot in whole[row]]
            beside = [like.get(dot, dot) for dot in more[row]]
            rows.append((own[from_x:] + beside)[:wide] if from_x else beside)
        return [line[:1] * wide for line in picture], rows
    return paint


# Places, layer, its first and last column, rows, and what is painted beside it.
ALL_ROUND = None
CLOUDS = quilted(piece=(48, 48), cut=16)                    # the white ones that a floor stands on
HIGH_CLOUDS = quilted(piece=(48, 48), cut=16, first=4)      # those round the Blackbird
VALLEY = quilted(((0x1CB, 1, 0, 92, 0, 256, 0), (0x1CB, 1, 164, 256, 0, 256, 0), (0x1CB, 1, 0, 256, 0, 80, 0)),
                 piece=(40, 48), cut=16, moved=18, goes_round=False, again=2500, tries=400, layings=4)
LAVA_FROM = ((0x12A, 1, 580, 1024, 304, 640), (0x12A, 1, 800, 960, 0, 300), (0x12A, 1, 0, 100, 0, 300),
             (0x1CA, 1, 0, 80, 0, 512), (0x1CA, 1, 176, 256, 0, 512))
LAVA = quilted(tuple((*source, 0) for source in LAVA_FROM), piece=(48, 48), cut=16, level=112, moved=60, goes_round=False,
               again=6000, tries=200)
LAVA_BELOW = quilted(tuple((*source, 0) for source in LAVA_FROM[3:]), piece=(48, 48), cut=16, level=96, moved=60,
                     goes_round=False, again=4000, tries=200)
SHADE = scattered(field_side_scatter.clustered)
PAINTED = (
    ((0x0D1, 0x0D2, 0x0D3, 0x0E2, 0x0F1, 0x0F2, 0x0D6, 0x0D7, 0x0D8, 0x0DA, 0x0DC, 0x158, 0x0D9, 0x0DD), 2, ALL_ROUND, 31,
     16, quilted(piece=(112, 64), cut=20, again=1000, tries=300)),
    ((0x0B0, 0x1BE, 0x1BF), 2, ALL_ROUND, 31, 16, scattered(joined=.35, room=8, small=40, chance=7)),
    ((0x0AD,), 1, ALL_ROUND, 15, 16, quilted(piece=(72, 72), cut=16)),
    ((0x020, 0x059, 0x087, 0x15D), 1, ALL_ROUND, field_side_bridge.KEPT - 1, 7, bridge),
    ((0x085,), 1, ALL_ROUND, field_side_bridge.BROKEN, 16, bridge_broken),
    *field_side_halls.PAINTED,
    ((0x008, 0x055), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x00A,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x014,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x024,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x071,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x0D0, 0x0E3), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x110,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x133, 0x15F), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x1D2,), 2, ALL_ROUND, 15, 16, SHADE),
    ((0x106, 0x107), 2, ALL_ROUND, 15, 16, quilted()),
    ((0x1E1,), 1, ALL_ROUND, 15, 16, quilted()),
    ((0x1E1,), 2, ALL_ROUND, 15, 16, quilted(piece=(80, 56), cut=24, again=500, tries=600, layings=6)),
    ((0x16E,), 1, ALL_ROUND, 15, 16, CLOUDS),
    ((0x1C1,), 1, ALL_ROUND, 15, 32, CLOUDS),
    ((0x0A5,), 1, 0, 15, 18, moonlit),
    ((0x0B0, 0x1BE), 1, 0, 31, 18, moonlit),
    ((0x105,), 1, 48, 63, (19, 21), LAVA),
    ((0x12D, 0x1CA), 1, 0, 15, 32, LAVA_BELOW),
    ((0x1B0,), 1, ALL_ROUND, 15, 16, CLOUDS),
    ((0x179,), 1, ALL_ROUND, 15, 16, CLOUDS),
    ((0x16A,), 1, ALL_ROUND, 15, 16, HIGH_CLOUDS),
    ((0x16B, 0x16C, 0x16D), 1, ALL_ROUND, 15, 16, HIGH_CLOUDS),
    ((0x15A,), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x15B,), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x15C, 0x15E, 0x1C8), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x15D,), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x1C9,), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x1CB,), 2, ALL_ROUND, 15, 16, both(field_side_shapes.tips)),
    ((0x18D,), 1, 0, 15, 16, valley),
    ((0x1CB,), 1, 0, 15, 16, valley),
    ((0x06B,), 0, 0, 15, 16, omen_deck),
    ((0x06B,), 1, ALL_ROUND, 15, 16, earth),
    ((0x06B,), 2, 0, 15, 16, both(field_side_shapes.earth_rim, last=84)),
    ((0x1D8,), 1, ALL_ROUND, 15, 16, quilted()),
    ((0x106, 0x107), 1, 0, 15, 16, mist),
    ((0x1D3, 0x1A7), 1, 0, 15, 16, water),
    ((0x1A6,), 1, 0, 15, 16, water),
    ((0x01C, 0x05A, 0x15B), 1, 0, 15, 16, night_sky),
    ((0x01C, 0x05A, 0x15B), 0, ALL_ROUND, (0, 47), 64,
     both(field_side_shapes.tower_shade, top=16, storey=256, dark=111, rims=(101, 100))),
    ((0x1DF,), 0, 0, 15, (1, 14), last_battle),
    ((0x04B,), 1, 0, 15, 16, tower_sky(112, 32)),
    ((0x0B6,), 1, 0, 15, 16, tower_sky(0, 64)),
)


# ---- as the game reads them ----

class Written:
    """The sets of sides, each with its new map tiles and their dots."""

    def __init__(self):
        self.tiles, self.tiles_at = [], {}
        self.sets, self.looks, self.art, self.over_art, self.numbers = [], [], [], [], {}

    def number_of(self, sides):
        key = tuple(id(side) for side in sides)
        if key not in self.numbers:
            self.numbers[key] = len(self.sets)
            self.add(sides)
        return self.numbers[key]

    def add(self, sides):
        records, looks, art = b'', {}, ({}, {})
        for side in sides:
            for layer in side.layers:
                numbers = []
                for row in range(side.top, side.top + side.rows):
                    for column in side.beside():
                        mended = side.mended.get((layer, column, row))
                        if mended is None and layer < 2 and side.set_of(side.source(column, row)) != side.set:
                            mended = side.look(layer, column, row)
                        if mended is None:
                            numbers.append(side.number(layer, side.source(column, row)))
                        else:
                            look = self.map_tile(mended, art[layer == 2], 4 if layer == 2 else 16)
                            numbers.append(SET_TILES + looks.setdefault(look, len(looks)))
                block = tuple(numbers)
                if block not in self.tiles_at:
                    self.tiles_at[block] = len(self.tiles)
                    self.tiles += numbers
                records += struct.pack('<6BHI', layer, side.first, side.last, side.columns, side.top, side.rows, 0,
                                       self.tiles_at[block])
        self.sets.append(records)
        self.looks.append(b''.join(looks))
        self.art.append(b''.join(art[0]))
        self.over_art.append(b''.join(art[1]))

    @staticmethod
    def map_tile(look, art, colours):
        cells = b''
        for quarter, (tile, palette, high, across, down) in enumerate(look.cells):
            if tile is None:
                top, left = quarter // 2 * 8, quarter % 2 * 8
                dots = [look.dots[y][x] for y in range(top, top + 8) for x in range(left, left + 8)]
                palette = max(dots) // colours
                tile = FIRST_TILE + art.setdefault(bytes(dot % colours for dot in dots), len(art))
            cells += struct.pack('<H4B', tile, palette, high, across, down)
        return cells


def all_sides(maps):
    sides = composed(maps)
    of_layer_1 = {place for places, layer, *_ in PAINTED if layer == 0 for place in places}
    for place in range(PLACES):
        side = None if place in of_layer_1 or place in sides and 0 in sides[place][0].layers else of_one_colour(maps, place)
        if side is not None:
            sides[place] = [side] + sides.get(place, [])
    made = side_by_side(lambda number: painted(maps, *PAINTED[number]).sent(), len(PAINTED))
    for (places, layer, *_), side in zip(PAINTED, made):
        side.maps = maps
        for place in places:
            others = [other.without(layer) for other in sides.get(place, []) if other.layers != [layer]]
            sides[place] = [side] + others if layer == 0 else others + [side]
    return sides


def build(rom, pack):
    maps, written = Maps(rom), Written()
    sides = {place: side for place, side in all_sides(maps).items()
             if place not in field_side_rooms.WITHOUT_SIDES}
    pack.blocks('place_rooms', field_side_rooms.records(maps, PLACES))
    pack.numbers('side_set_of_place', 'u16', [written.number_of(sides[place]) if place in sides else 0xFFFF
                                              for place in range(PLACES)])
    pack.blocks('side_sets', written.sets)
    pack.numbers('side_tiles', 'u16', written.tiles)
    pack.blocks('side_looks', written.looks)
    pack.blocks('side_art', written.art)
    pack.blocks('side_over_art', written.over_art)
