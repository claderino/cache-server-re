"""Print exact wire map of cmd 25 base-section typed tail."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


meta = q("SELECT COLUMN_NAME,DATA_TYPE FROM INFORMATION_SCHEMA.COLUMNS "
         "WHERE TABLE_NAME='CreatureProperty' ORDER BY ORDINAL_POSITION").strip().splitlines()
cols = []
for line in meta:
    p = line.split()
    if len(p) >= 2:
        cols.append((p[0], p[1]))
row = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.CreatureProperty "
        "WHERE pcid=171").strip().split()
vals = dict(zip((c for c, _ in cols), row))

blob = open("analysis/lc_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

pos = 331
while pos + 2 <= 540:
    (idv,) = struct.unpack_from("<H", out, pos)
    if not (90 <= idv <= 200):
        break
    nxt = None
    for w in (1, 2, 4, 8):
        p2 = pos + 2 + w
        if p2 + 2 > 540:
            continue
        (cand,) = struct.unpack_from("<H", out, p2)
        if cand > idv and 90 <= cand <= 200:
            nxt = (w, p2, cand)
            break
    if not nxt:
        w = 540 - pos - 2
        p2 = 540
        cand = None
    else:
        w, p2, cand = nxt
    raw = out[pos + 2:pos + 2 + w]
    ordinal = idv + 4
    name = cols[ordinal - 1][0] if ordinal - 1 < len(cols) else "?"
    dbv = vals.get(name, "?")
    print("id=%3d off=%3d w=%d raw=%-20s db%-26s=%s" %
          (idv, pos, w, raw.hex(), name, dbv))
    if cand is None:
        break
    pos = p2
