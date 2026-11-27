"""Map WeaponProperty record layout by matching blob records to DB rows via data_id."""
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

# match each record to a row via data_id (u32 LE at full-record offset 13)
matched = []
for rec in recs:
    did = struct.unpack_from("<I", rec, 13)[0]
    row = next((r for r in rows if int(r["data_id"]) == did), None)
    matched.append(row)
print("matched", sum(1 for r in matched if r), "of", len(recs))

for ci, name in enumerate(cols):
    for width in (1, 2, 4, 8):
        for byte_off in range(119 - width + 1):
            ok = True
            for rec, row in zip(recs, matched):
                if row is None or row[name] == "NULL":
                    ok = False
                    break
                try:
                    v = int(row[name], 0) if row[name].lower().startswith("0x") else int(row[name])
                except ValueError:
                    ok = False
                    break
                got = int.from_bytes(rec[byte_off:byte_off + width], "little")
                if got != (v & ((1 << (8 * width)) - 1)):
                    ok = False
                    break
            if ok:
                print("%-28s w=%d off=%d" % (name, width, byte_off))
                break
