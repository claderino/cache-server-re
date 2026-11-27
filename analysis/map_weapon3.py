"""Map WeaponProperty fields to record byte offsets using full 119-byte records."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='WeaponProperty' ORDER BY ORDINAL_POSITION"
                             ).strip().splitlines() if l.strip() and "rows affected" not in l]
raw = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; "
                            "SELECT * FROM dbo.WeaponProperty WHERE pcid=171"
                            ).strip().splitlines()]
rows = [r for r in raw if len(r) == len(cols) and r[4] == "171"]
print("cols", len(cols), "rows", len(rows))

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
print("records", len(recs))

for ci, name in enumerate(cols):
    matches = []
    for byte_off in range(119):
        ok = True
        for ri in range(min(len(rows), len(recs))):
            rawv = rows[ri][ci]
            if rawv == "NULL":
                ok = False
                break
            try:
                v = int(rawv, 0) if rawv.lower().startswith("0x") else int(rawv)
            except ValueError:
                ok = False
                break
            if (v & 0xFF) != recs[ri][byte_off]:
                ok = False
                break
        if ok:
            matches.append(byte_off)
    if matches:
        print("%-28s byte offsets %s" % (name, matches[:6]))
