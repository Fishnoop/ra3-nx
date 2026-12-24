#!/usr/bin/env python3
"""Scheduling words of a DKSH made safe (Maxwell).

Each group of 32 bytes is one control word (3 x 21 bits: stall 4, yield 1, write barrier 3, read barrier 3, wait mask 6,
reuse 4) and three instructions. uam 1.1 writes two things that go wrong on the console at random (documented by other
ports, e.g. DRVSF-NX's uam/PATCHES.md, items 7 and 8):
 - stall 0 = the instruction is issued together with the next one: gave wrong results for whole warps. It becomes 1.
 - a barrier is active one clock after the instruction that sets it. If the next instruction waits on it, or begins
   another block, the stall must be at least 2.

usage: takt.py file.dksh ...   (in place; prints totals)
"""
import struct, sys

FLOW = ((0xfff0, 0xe240), (0xfff0, 0xe290), (0xfff0, 0xe2a0), (0xfff0, 0xe2b0), (0xfff8, 0xf0f8), (0xfff0, 0xe300),
        (0xfff0, 0xe340), (0xfff0, 0xe350), (0xfff0, 0xe330), (0xfff0, 0xe320), (0xfff0, 0xe260))
TARGET = (0xe240, 0xe290, 0xe2a0, 0xe2b0)


def patch(data):
    b = bytearray(data)
    magic, hsz, coff, csz, poff, nprog = struct.unpack_from('<6I', b, 0)
    if magic != 0x48534b44 or nprog != 1:
        raise SystemExit('not a DKSH with one program')
    kind, entry, gprs, cb_off, cb_size = struct.unpack_from('<5I', b, poff)
    end = cb_off if cb_size and cb_off else csz
    start = 0x80
    if entry != 0x30 or end % 32 and not cb_size:
        raise SystemExit('unexpected layout: entry %x end %x' % (entry, end))
    ins = []  # (address of the instruction, control word address, slot, word)
    stop = None
    for g in range(start, end - 31, 32):
        for k in range(3):
            w = struct.unpack_from('<Q', b, coff + g + 8 + 8 * k)[0]
            ins.append((g + 8 + 8 * k, coff + g, k, w))
    # the code ends at the endless branch after the last EXIT ("BRA to itself")
    for n, (a, _, _, w) in enumerate(ins):
        off = (w >> 20) & 0xffffff
        if (w >> 48) & 0xfff0 == 0xe240 and off - (1 << 24 if off >> 23 else 0) in (-8, -16):
            stop = n
    if stop is None:
        raise SystemExit('no end')
    ins = ins[:stop + 1]
    targets = set()
    for a, _, _, w in ins:
        if (w >> 48) & 0xfff0 in TARGET:
            off = (w >> 20) & 0xffffff
            off -= 1 << 24 if off >> 23 else 0
            t = a + 8 + off
            targets.add(t + 8 if t % 32 == 0 else t)

    def get(n):
        _, c, k, _ = ins[n]
        return struct.unpack_from('<Q', b, c)[0] >> (21 * k) & 0x1fffff

    pairs = late = 0
    for n in range(len(ins)):
        s = get(n)
        stall, wr, rd = s & 15, s >> 5 & 7, s >> 8 & 7
        new = stall
        if stall == 0:
            new = 1
            pairs += 1
        sets = {x for x in (wr, rd) if x != 7}
        if sets and new < 2 and n + 1 < len(ins):
            t = ins[n][3] >> 48
            wait = get(n + 1) >> 11 & 63
            if any(wait >> x & 1 for x in sets) or ins[n + 1][0] in targets or any(t & m == v for m, v in FLOW) \
                    or any(ins[n + 1][3] >> 48 & m == v for m, v in FLOW):
                new = 2
                late += 1
        if new != stall:
            _, c, k, _ = ins[n]
            w = struct.unpack_from('<Q', b, c)[0]
            w = w & ~(15 << 21 * k) | new << 21 * k
            struct.pack_into('<Q', b, c, w)
    return bytes(b), len(ins), pairs, late


if __name__ == '__main__':
    tot = [0, 0, 0]
    for p in sys.argv[1:]:
        d = open(p, 'rb').read()
        n, *c = patch(d)
        if n != d:
            open(p, 'wb').write(n)
        tot = [x + y for x, y in zip(tot, c)]
    print('%d files, %d instructions, %d pairs split, %d barrier stalls raised' % (len(sys.argv) - 1, *tot))
