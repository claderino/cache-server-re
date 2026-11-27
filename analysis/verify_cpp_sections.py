"""Verify all C++ composed cmd 25 sections against the captured original."""
import struct

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# (name, logical start of section framing, byte length)
SECTIONS = [
    ("base", 0, 535),
    ("weapon", 540, 1203),
    ("costumeA", 1733, 309),
    ("costumeB", 2029, 1345),
    ("grocery", 3364, 3913),
    ("grocery2", 7264, 91),
    ("gem", 7345, 1161),
    ("quest", 8496, 3026),
    ("accessoryA", 12989, 2011),
    ("accessoryB", 14987, 1419),
    ("skill1", 16579, 546),
    ("skill2", 17115, 754),
]

total = 0
exact = 0
for name, start, length in SECTIONS:
    got = open("analysis/cpp_%s.bin" % name, "rb").read()
    want = out[start:start + len(got)]
    diffs = [i for i in range(min(len(got), len(want))) if got[i] != want[i]]
    total += len(got)
    exact += len(got) - len(diffs)
    print("%-12s %5d bytes  diffs=%4d %s" %
          (name, len(got), len(diffs), "EXACT" if not diffs else "first %s" % diffs[:4]))
print("TOTAL %d bytes, exact %d (%.1f%%)" % (total, exact, 100.0 * exact / total))
