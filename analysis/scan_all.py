"""Scan the cmd 25 stream for all repeated 6-byte record markers."""
import struct
from collections import Counter

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# collect candidate markers: 6 bytes where bytes 4-5 == 0x0001 (count 1)
cands = []
for i in range(540, len(out) - 6):
    if out[i + 4] == 1 and out[i + 5] == 0 and out[i + 2] != 0:
        cands.append((i, struct.unpack_from("<HH", out, i)))

# group by the first two u16 values
groups = {}
for pos, (a, b) in cands:
    groups.setdefault((a, b), []).append(pos)

for (a, b), positions in sorted(groups.items(), key=lambda kv: kv[1][0]):
    if len(positions) < 2:
        continue
    strides = [positions[k + 1] - positions[k] for k in range(len(positions) - 1)]
    common = Counter(strides).most_common(2)
    print("marker u16=(%d,%d) count=%d first=%d last=%d strides=%s" %
          (a, b, len(positions), positions[0], positions[-1], common))
