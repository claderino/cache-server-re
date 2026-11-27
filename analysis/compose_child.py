"""Generic byte-exact child-section composer: auto-map DB fields to wire offsets.

Usage: python analysis/compose_child.py <TypeId> <TableName> <FirstOffset> <RecordLen> <Count>
"""
import struct
import subprocess
import sys

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


def defrag(path):
    blob = open(path, "rb").read()
    out = b""
    off = 0
    while off + 2 <= len(blob):
        (length,) = struct.unpack_from("<H", blob, off)
        out += blob[off + 8:off + length]
        off += length
    return out


type_id = int(sys.argv[1])
table = sys.argv[2]
first = int(sys.argv[3])
rlen = int(sys.argv[4])
count = int(sys.argv[5])
marker = int(sys.argv[6]) if len(sys.argv) > 6 else 7801

out = defrag("analysis/mut_base.bin")
marks = []
i = first
while i + 6 < len(out):
    if (struct.unpack_from("<H", out, i)[0] == marker and
            struct.unpack_from("<H", out, i + 2)[0] == type_id):
        marks.append(i)
        i += 6
    else:
        i += 1
marks = marks[:count]
print("marks", marks)

cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='%s' ORDER BY ORDINAL_POSITION" % table
                             ).strip().splitlines() if l.strip() and "rows affected" not in l]
order_col = "id" if "id" in cols else ("data_id" if "data_id" in cols else None)
order_sql = " ORDER BY %s" % order_col if order_col else ""
raw = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.%s "
                            "WHERE pcid=171%s" % (table, order_sql)).strip().splitlines()]
rows = [dict(zip(cols, r)) for r in raw if len(r) == len(cols) and r[cols.index("pcid")] == "171"][:count]
print("rows", len(rows), "cols", len(cols))

recs = [out[m:m + rlen] for m in marks]


def asint(s):
    if s == "NULL":
        return None
    try:
        return int(s, 0) if s.lower().startswith("0x") else int(s)
    except ValueError:
        return None


# auto-map: find (offset,width,col) where value matches ALL rows
patches = []
for name in cols:
    vals = [asint(r[name]) for r in rows]
    if any(v is None for v in vals):
        continue
    best = None
    for width in (8, 4, 2, 1):
        for off_i in range(rlen - width + 1):
            if all(int.from_bytes(rec[off_i:off_i + width], "little") ==
                   (v & ((1 << (8 * width)) - 1)) for rec, v in zip(recs, vals)):
                if any(v != 0 for v in vals):
                    best = (off_i, width, name)
                    break
        if best:
            break
    if best:
        patches.append(best)
print("patches", patches)

# next-key pointer: find u16 field equal to low16 of next row's id
next_off = None
for off_i in range(rlen - 1):
    keycol = "id" if "id" in cols else "data_id"
    if all(struct.unpack_from("<H", rec, off_i)[0] ==
           (int(rows[k + 1][keycol]) & 0xFFFF if k + 1 < len(rows) else
            struct.unpack_from("<H", rec, off_i)[0])
           for k, rec in enumerate(recs[:-1])):
        next_off = off_i
        break
print("next-key offset", next_off)

tmpl = bytearray(recs[0])
composed = bytearray(out[marks[0] - 13:marks[0]])
for k, row in enumerate(rows):
    rec = bytearray(tmpl)
    for off_i, width, name in patches:
        v = asint(row[name]) or 0
        rec[off_i:off_i + width] = (v & ((1 << (8 * width)) - 1)).to_bytes(width, "little")
    if next_off is not None:
        nk = int(rows[k + 1][keycol]) & 0xFFFF if k + 1 < len(rows) else \
            struct.unpack_from("<H", recs[-1], next_off)[0]
        rec[next_off:next_off + 2] = struct.pack("<H", nk)
        if k + 1 == len(rows):
            rec[next_off + 3:next_off + 5] = recs[-1][next_off + 3:next_off + 5]
    composed += rec
want = out[marks[0] - 13:marks[0] + rlen * len(rows)]
diffs = [i for i in range(min(len(composed), len(want))) if composed[i] != want[i]]
print("composed %d want %d diffs %d first %s" %
      (len(composed), len(want), len(diffs), diffs[:16]))
for i in diffs[:8]:
    lo = max(0, i - 3)
    print("  diff %d got=%s want=%s" % (i, composed[lo:i + 6].hex(), want[lo:i + 6].hex()))
