"""Correlate WeaponProperty record bytes with DB columns across all 10 rows."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='WeaponProperty' ORDER BY ORDINAL_POSITION"
                             ).strip().splitlines() if l.strip() and "rows affected" not in l]
rawrows = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; "
                                "SELECT * FROM dbo.WeaponProperty WHERE pcid=171"
                                ).strip().splitlines()]
rows = [r for r in rawrows if len(r) == len(cols) and r[4] == "171"]
print("cols", len(cols), "rows", len(rows))

blob = open("analysis/lc_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

marks = []
i = 553
while i + 6 < len(out):
    if out[i] == 0x79 and out[i + 1] == 0x1E and struct.unpack_from("<H", out, i + 2)[0] == 109:
        marks.append(i)
        i += 6
    else:
        i += 1
recs = [out[m + 6:(marks[k + 1] if k + 1 < len(marks) else m + 119)] for k, m in enumerate(marks)]
print("records", len(recs), "record bytes", len(recs[0]))

# for each byte offset, find DB columns whose low byte matches all rows
found = {}
for off_i in range(min(len(r) for r in recs)):
    vals = [r[off_i] for r in recs[:len(rows)]]
    for ci, name in enumerate(cols):
        dbvals = []
        ok = True
        for ri in range(min(len(rows), len(recs))):
            raw = rows[ri][ci]
            if raw == "NULL":
                ok = False
                break
            try:
                v = int(raw, 0) if raw.lower().startswith("0x") else int(raw)
            except ValueError:
                ok = False
                break
            dbvals.append(v & 0xFF)
        if ok and len(dbvals) == len(vals) and dbvals == vals and any(vals):
            found.setdefault(name, []).append(off_i)

for name, offsets in found.items():
    print("%-28s byte offsets %s" % (name, offsets[:10]))
