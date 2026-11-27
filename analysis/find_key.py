"""Find the std::map key: which DB column is monotonic in blob record order?"""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='WeaponProperty' ORDER BY ORDINAL_POSITION"
                             ).strip().splitlines() if l.strip() and "rows affected" not in l]
raw = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.WeaponProperty "
                            "WHERE pcid=171").strip().splitlines()]
rows = [dict(zip(cols, r)) for r in raw if len(r) == len(cols) and r[4] == "171"]

blob = open("analysis/mut_base.bin", "rb").read()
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
recs = [out[m:m + 119] for m in marks]
ordered = []
for rec in recs:
    did = struct.unpack_from("<I", rec, 13)[0]
    row = next(r for r in rows if int(r["data_id"]) == did)
    ordered.append(row)

for name in cols:
    vals = []
    ok = True
    for r in ordered:
        v = r[name]
        if v == "NULL":
            ok = False
            break
        try:
            vals.append(int(v, 0) if v.lower().startswith("0x") else int(v))
        except ValueError:
            ok = False
            break
    if ok and len(vals) == len(ordered) and vals == sorted(vals):
        print("MONOTONIC ASC  %-28s %s" % (name, vals[:5]))
    if ok and len(vals) == len(ordered) and vals == sorted(vals, reverse=True):
        print("MONOTONIC DESC %-28s %s" % (name, vals[:5]))

# also try composite keys
for a, b in [("depot", "pos"), ("pos", "depot")]:
    vals = [(int(r[a]) << 32) | int(r[b]) for r in ordered]
    if vals == sorted(vals):
        print("MONOTONIC ASC composite", a, b, vals[:5])
