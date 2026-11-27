"""Derive wire value widths for cmd 25's typed tail by locating consecutive ids."""
import struct

blob = open("analysis/lc_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# ids run from 98 upward; find each id's byte offset by scanning forward
start = 331  # name prefix at 317, "Auriel" at 319..330
ids = []
pos = start
while pos + 2 <= 540:
    (idv,) = struct.unpack_from("<H", out, pos)
    if not (90 <= idv <= 200):
        break
    ids.append((idv, pos))
    pos += 2
    # next id starts after value; find it by scanning ahead up to 10 bytes
    found = None
    for w in (1, 2, 4, 8):
        nxt = pos + w
        if nxt + 2 > 540:
            continue
        (cand,) = struct.unpack_from("<H", out, nxt)
        if cand == idv + 1 or (90 <= cand <= 200 and cand > idv):
            found = (w, cand)
            break
    if not found:
        break
    pos += found[0]

for idv, pos in ids[:60]:
    print("id=%d off=%d" % (idv, pos))
print("last offset", ids[-1][1] if ids else None, "count", len(ids))
