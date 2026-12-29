#!/usr/bin/env python3
"""convert.py: makes assets/game.dat, the game's data, from the player's own cartridge (the American one).

    python3 native/ct/tools/convert.py      (from the repository's root)

Each part's tables are described in convert/<part>.py by a function
build(rom, pack): it reads the cartridge through `rom` (convert/cartridge.py)
and adds sections to `pack` (convert/pack.py). The cartridge's places are
written there and nowhere else. Data the game would unpack is unpacked here.
The parts are those of src/data/parts.h.

With the disc of the PlayStation version its movies are put beside game.dat
(convert/movies.py).
"""
import concurrent.futures
import importlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from convert import movies
from convert.cartridge import Cartridge
from convert.pack import Pack, write

ALONE = 'field_sides'


def parts():
    with open(os.path.join(os.path.dirname(HERE), 'src', 'data', 'parts.h')) as f:
        return re.findall(r'^(?:SOUND_)?PART\((\w+)\)$', f.read(), re.M)


def convert(of):
    """The sections of some parts, by part."""
    rom, pack, made = Cartridge(), Pack(), {}
    for part in of:
        before = len(pack.sections)
        importlib.import_module('convert.' + part).build(rom, pack)
        made[part] = len(pack.sections) - before
    sections = iter(pack.sections)
    return {part: [next(sections) for _ in range(count)] for part, count in made.items()}


def whole():
    """The scenery beside the places takes longest and needs no other part, nor another it: it is made meanwhile."""
    names = parts()
    made = {}
    with concurrent.futures.ProcessPoolExecutor(2) as pool:
        for sections in pool.map(convert, ([ALONE], [part for part in names if part != ALONE])):
            made.update(sections)
    pack = Pack()
    pack.sections = [section for part in names for section in made[part]]
    pack.names = {section[0] for section in pack.sections}
    if len(pack.names) != len(pack.sections):
        raise SystemExit('two parts have a section of the same name')
    return pack


def main(argv):
    if argv:
        sys.exit(__doc__)
    out = os.path.join(os.path.dirname(HERE), 'assets', 'game.dat')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    sections = write(out, whole())
    print('%s: %d sections, %d bytes' % (out, sections, os.path.getsize(out)))
    if movies.take(os.path.dirname(out)):
        print('with the movies')


if __name__ == '__main__':
    main(sys.argv[1:])
