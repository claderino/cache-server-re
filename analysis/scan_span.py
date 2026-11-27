import struct
from collections import Counter

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# scan 11522..13002 for repeated 6-byte headers with small counts
cands = []
for i in range(11522, 13002 - 6):
    a, b, c = struct.unpack_from("<HHH", out, i)
    if 0 < c <= 4 and 0 < b < 400:
        cands.append((i, a, b, c))

groups = {}
for pos, a, b, c in cands:
    groups.setdefault((a, b, c), []).append(pos)
for key, positions in sorted(groups.items(), key=lambda kv: kv[1][0]):
    if len(positions) >= 2:
        strides = [positions[k+1] - positions[k] for k in range(len(positions)-1)]
        print("hdr=(%d,%d,%d) count=%d first=%d last=%d strides=%s" %
              (key[0], key[1], key[2], len(positions), positions[0],
               positions[-1], Counter(strides).most_common(3)))
