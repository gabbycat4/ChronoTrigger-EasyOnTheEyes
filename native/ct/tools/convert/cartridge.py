"""cartridge.py: reading the player's cartridge.

A place is written as the game's own number, bank and address together (0xCC0000).
"""
import hashlib
import os
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))
FILE, SHA1 = 'Chrono Trigger (USA).sfc', 'de5822f4f2f7a55acb8926d4c0eaa63d5d989312'


class Cartridge:
    def __init__(self):
        path = os.path.join(ROOT, 'references', FILE)
        if not os.path.exists(path):
            raise SystemExit('not there: ' + path)
        with open(path, 'rb') as f:
            self.data = f.read()
        if hashlib.sha1(self.data).hexdigest() != SHA1:
            raise SystemExit('wrong dump: ' + path)

    def _offset(self, place):
        bank = place >> 16
        if not 0xC0 <= bank <= 0xFF:
            raise ValueError('not a place in the cartridge: %06X' % place)
        return place - 0xC00000

    def bytes(self, place, size):
        at = self._offset(place)
        return self.data[at:at + size]

    def _numbers(self, place, count, code, size):
        return list(struct.unpack('<%d%s' % (count, code), self.bytes(place, count * size)))

    def u8(self, place, count=1):
        return self._numbers(place, count, 'B', 1)

    def s8(self, place, count=1):
        return self._numbers(place, count, 'b', 1)

    def u16(self, place, count=1):
        return self._numbers(place, count, 'H', 2)

    def s16(self, place, count=1):
        return self._numbers(place, count, 'h', 2)

    def u24(self, place, count=1):
        raw = self.bytes(place, count * 3)
        return [raw[i] | raw[i + 1] << 8 | raw[i + 2] << 16 for i in range(0, count * 3, 3)]

    def u32(self, place, count=1):
        return self._numbers(place, count, 'I', 4)

    def unpack(self, place):
        """A packed block unpacked."""
        return self.unpack_size(place)[0]

    def unpack_size(self, place):
        """(the unpacked bytes, how many packed ones). It begins with a word: how far on, from the block's start and 2
        behind it, its first part ends. A part is groups of a byte of flags and eight items, lowest bit first: 0 a byte as
        it is, 1 a copy, two bytes: how far back, and over that the length less 3. The byte where a part ends says how
        that word is split (its top two bits clear: 12 bits back and 4 of length, else 11 and 5) and how many items the
        one group behind it has, 0 at the very end; the word after it says where that group ends."""
        d, o = self.data, self._offset(place)
        end = o + 2 + (d[o] | d[o + 1] << 8)
        wide = bool(d[end] & 0xC0)
        back, shift = (0x7FF, 3) if wide else (0xFFF, 4)
        i, out, left = o + 2, bytearray(), 8
        while True:
            while i != end:
                flags = d[i]
                i += 1
                items, left = left, 8
                for bit in range(items):
                    if flags >> bit & 1:
                        word = d[i] | d[i + 1] << 8
                        i += 2
                        start = len(out) - (word & back)
                        for k in range((word >> 8 >> shift) + 3):
                            out.append(out[start + k])
                    else:
                        out.append(d[i])
                        i += 1
            items = d[end] & 0x3F
            if items == 0:
                return bytes(out), end + 1 - o
            left = items
            i = end + 3
            end = o + (d[end + 1] | d[end + 2] << 8)
