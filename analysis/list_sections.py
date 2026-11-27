"""List all cmd 25 child sections by scanning per-record markers."""
import struct
from collections import OrderedDict

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

marks = []
i = 540
while i + 6 < len(out):
    if out[i] == 0x79 and out[i + 1] == 0x1E:
        tid = struct.unpack_from("<H", out, i + 2)[0]
        cnt = struct.unpack_from("<H", out, i + 4)[0]
        if 0 < tid < 200 and cnt > 0:
            marks.append((i, tid, cnt))
            i += 6
        else:
            i += 1
    else:
        i += 1

groups = OrderedDict()
for pos, tid, cnt in marks:
    groups.setdefault(tid, []).append((pos, cnt))

for tid, entries in groups.items():
    positions = [e[0] for e in entries]
    strides = [positions[k + 1] - positions[k] for k in range(len(positions) - 1)]
    print("type %3d  count=%2d  first=%5d  last=%5d  strides=%s" %
          (tid, len(entries), positions[0], positions[-1], strides[:6]))
