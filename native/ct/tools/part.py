#!/usr/bin/env python3
"""part.py: makes one part of game.dat in memory, from the cartridge, and prints its sections. For the writer of the part.

    python3 native/ct/tools/part.py field_map
"""
import importlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from convert.cartridge import Cartridge
from convert.pack import Pack


def main(argv):
    if len(argv) != 1:
        sys.exit(__doc__)
    pack = Pack()
    importlib.import_module('convert.' + argv[0]).build(Cartridge(), pack)
    for name, element, count, _ in sorted(pack.sections):
        print('%-40s %d of %d bytes' % (name, count, element))


if __name__ == '__main__':
    main(sys.argv[1:])
