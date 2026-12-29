"""scene_quilt.py: long strips of clouds, hills and houses from the short ones of the cartridge, for a wide window. No
part itself.

A strip on a horizon comes round after 64 to 128 dots. `quilt` lays pieces of it over each other, each from another
place of the art and at another height, and cuts every two of them apart along the line on which they differ least: it
winds down between the clouds, and no edge is seen. What stands out, and would be known again, is let in seldom. What
goes where is by chance, but the same each time.
"""
import random
import struct


BARE = 60                               # how different a dot is from none
DRAWS = 100                             # drawn at most for each that is tried: most may not come where they would


def differ(one, other):
    """How different two dots are, 15-bit colours or None where nothing is."""
    if one is None or other is None:
        return 0 if one is other else BARE
    return sum(abs((one >> at & 31) - (other >> at & 31)) for at in (0, 5, 10))


def seam(cost):
    """The way from the top to the bottom that costs least, one dot aside in a row at most: its price, and for each row
    the first dot that belongs to the right piece."""
    wide, sums, ways = len(cost[0]), list(cost[0]), []
    for row in cost[1:]:
        way = [min((sums[to], abs(to - x), to) for to in range(max(0, x - 1), min(wide, x + 2)))[2]
               for x in range(wide)]
        sums = [row[x] + sums[way[x]] for x in range(wide)]
        ways.append(way)
    at = sums.index(min(sums))
    price, out = sums[at], [at]
    for way in reversed(ways):
        at = way[at]
        out.append(at)
    return price, out[::-1]


def quilt(piece, art_wide, colour_of, length, overlap, pieces, heights, seldom=(), tries=60, number=1, plainly=0):
    """Rows of `length` dots that come round in themselves.

    `piece(x, height)`: the column of dots at x of the art, which goes round, when it lies at that height;
    `colour_of`: a dot's colour, or None. `pieces`, `heights`: the least and the most dots that a piece shows, and
    the heights to choose from. `seldom`: (first, end, apart): what lies there in the art comes only that many dots
    after the last time. `plainly`: what a piece costs for each time that its own part of the art has been taken."""
    chance = random.Random(number)
    taken = [0] * art_wide
    last_at = {}                        # of each that comes seldom, where it was last

    def columns(x, wide, height):
        return [piece((x + n) % art_wide, height) for n in range(wide)]

    def cost_of(left, right):
        colours = [[(colour_of(a), colour_of(b)) for a, b in zip(one, other)] for one, other in zip(left, right)]
        return [[differ(*colours[x][row]) for x in range(len(left))] for row in range(len(left[0]))]

    def joined(left, right, cuts):
        return [[(right if x >= cuts[row] else left)[x][row] for row in range(len(cuts))] for x in range(len(left))]

    def comes_too_soon(x, wide, at):
        found = {}
        for one in seldom:
            first, end, apart = one
            for turn in (0, art_wide):
                if x < end + turn and x + wide > first + turn:
                    # a part of it is no better than all of it: it is cut off in its middle
                    if x > first + turn or x + wide < end + turn:
                        return None
                    here = at + first + turn - x
                    before = last_at.get(one)
                    if before is not None and here - before < apart:
                        return None
                    if one in began and here + apart > length + began[one]:
                        return None
                    found[one] = here
        return found

    began = {}
    out = None
    while out is None or len(out) < length + overlap:
        best, tried = None, 0
        for _ in range(DRAWS * tries):
            if tried == tries:
                break
            wide = chance.randrange(*pieces) + 2 * overlap
            x, height = chance.randrange(art_wide), chance.choice(heights)
            at = 0 if out is None else len(out) - overlap
            found = comes_too_soon(x, wide, at)
            if found is None:
                continue
            tried += 1
            new = columns(x, wide, height)
            price, cuts = (0, None) if out is None else seam(cost_of(out[-overlap:], new[:overlap]))
            if at + wide >= length + overlap:       # the last one: how well it leads back to the beginning
                price += seam(cost_of(new[length - at:length - at + overlap], out[:overlap]))[0]
            price += plainly * sum(taken[(x + n) % art_wide] for n in range(wide)) / wide
            if best is None or price < best[0]:
                best = price, cuts, new, x, wide, found
        if best is None:
            raise ValueError('nothing of the art may come here')
        _, cuts, new, x, wide, found = best
        out = new if out is None else out[:-overlap] + joined(out[-overlap:], new[:overlap], cuts) + new[overlap:]
        for one, here in found.items():
            last_at[one] = here
            began.setdefault(one, here)
        for n in range(wide):
            taken[(x + n) % art_wide] += 1
    # the end runs over into the beginning
    tail = out[length:length + overlap]
    out = joined(tail, out[:overlap], seam(cost_of(tail, out[:overlap]))[1]) + out[overlap:length]
    return [[column[row] for column in out] for row in range(len(out[0]))]


def lowered(rows):
    """For `quilt`: a strip over nothing that lies lower by its height, its foot cut off."""
    return lambda x, height: [0] * height + [rows[y][x] for y in range(len(rows) - height)]


def pack_strip(pack, name, rows, palette, colours):
    """A strip of dots, numbers among all colours, as tiles, each once, the first empty, and its map row by row. With
    256 `colours` a dot keeps its number, else it is the one in the palette."""
    numbers, cells = {bytes(64): 0}, []
    for top in range(0, len(rows), 8):
        for left in range(0, len(rows[0]), 8):
            tile = bytes(dot % colours for row in rows[top:top + 8] for dot in row[left:left + 8])
            cells.append(struct.pack('<H4B', numbers.setdefault(tile, len(numbers)), palette, 0, 0, 0))
    pack.raw(name + '_tiles', b''.join(numbers), 64)
    pack.raw(name, b''.join(cells), 6)
