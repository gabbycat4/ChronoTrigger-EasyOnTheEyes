"""movies.py: the movies of the PlayStation version, from the player's own disc.

They go into files of their own beside game.dat, sector for sector as the disc has them: the game has a decoder for
them (src/movie/). Without the disc there are none, and the game plays without. Nothing else is taken from the disc.
Its folder CROSTR has files of the same kind with sound alone, which is no movie's.
"""
import glob
import hashlib
import os
import struct

from .cartridge import ROOT

SECTOR, HEAD, DATA = 2352, 24, 2048             # of a sector's bytes, those before its data, and the data's
FIRST_DESCRIPTOR = 16
# The file beside game.dat (src/movie/movie_stream.c has the names too), and on the disc.
FILES = {
    'opening.str': ('OP.STR', 'c05a477989a6e395ea58cac77a40939a2d02371f'),
    'robo.str': ('M1.STR', '3fe4b07ad32e1cd8fdfccead43896a68223bf5fe'),
    'reptites.str': ('M2.STR', '5a670ecf9bd3088a8c1785981e1b819805a6b696'),
    'masamune.str': ('M3.STR', '2d4716d36fe1ce42b72a1855112e897b6a5d9a64'),
    'magus.str': ('M4.STR', 'd4bf5ba54601fdab325cfed1ee3e52854a6f388f'),
    'dactyls.str': ('M5.STR', 'ee69639d61bcdd002de471b24148ffd6b1b11bac'),
    'epoch.str': ('M6.STR', 'dec21f1cb470098abd511aa63988835f97793ad4'),
    'ocean_palace.str': ('M7.STR', 'caec07fccd27a2da57e2da5bbf53d40785e3d264'),
    'ending.str': ('ENOSP1.STR', '861bf079fb7d0ef1bf4893d39ae53b756379d56d'),
    'ending_last.str': ('ENOSP2.STR', '1417347043a5a52ea286f2637488be4252b3eb6b'),
}


class Disc:
    def __init__(self, file):
        self.file = file

    def sectors(self, first, count):
        self.file.seek(first * SECTOR)
        return self.file.read(count * SECTOR)

    def data(self, first, size):
        count = (size + DATA - 1) // DATA
        raw = self.sectors(first, count)
        return b''.join(raw[at + HEAD:at + HEAD + DATA] for at in range(0, len(raw), SECTOR))[:size]

    def folder(self, first, size):
        """What is in a folder: name to (first sector, bytes)."""
        data, found = self.data(first, size), {}
        for start in range(0, len(data), DATA):         # no entry goes over the end of a sector
            at = start
            while at < start + DATA and data[at]:
                name = data[at + 33:at + 33 + data[at + 32]].split(b';')[0].decode('latin-1')
                found[name] = struct.unpack_from('<I', data, at + 2) + struct.unpack_from('<I', data, at + 10)
                at += data[at]
        return found

    def movies(self):
        """The folder with the movies; empty when this is not such a disc."""
        descriptor = self.data(FIRST_DESCRIPTOR, DATA)
        if descriptor[1:6] != b'CD001':
            return {}
        root = struct.unpack_from('<I', descriptor, 156 + 2) + struct.unpack_from('<I', descriptor, 156 + 10)
        folder = self.folder(*root).get('MOVIE')
        return self.folder(*folder) if folder else {}


def is_right(data, sha1):
    return hashlib.sha1(data).hexdigest() == sha1


def is_there(path, sha1):
    if not os.path.exists(path):
        return False
    with open(path, 'rb') as f:
        return is_right(f.read(), sha1)


def take(assets):
    """The movies into the folder of the game's data, if they are to be had. Says whether all of them are there."""
    missing = {name: file for name, file in FILES.items() if not is_there(os.path.join(assets, name), file[1])}
    references = os.path.join(ROOT, 'references')
    images = [path for part in ('*.bin', '*/*.bin') for path in glob.glob(os.path.join(references, part))]
    for path in sorted(images):
        if not missing:
            break
        with open(path, 'rb') as f:
            disc = Disc(f)
            on_disc = disc.movies()
            if not on_disc.keys() >= {file for file, _ in FILES.values()}:
                continue                                # another game's disc
            for name, (file, sha1) in list(missing.items()):
                first, size = on_disc[file]
                data = disc.sectors(first, size // DATA)
                if not is_right(data, sha1):
                    raise SystemExit('another %s than the one expected: %s' % (file, path))
                with open(os.path.join(assets, name), 'wb') as out:
                    out.write(data)
                del missing[name]
    return not missing
