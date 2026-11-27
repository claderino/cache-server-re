"""Map the WeaponProperty child-section record layout by value correlation."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
         "WHERE TABLE_NAME='WeaponProperty' ORDER BY ORDINAL_POSITION").strip().splitlines()
lines = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.WeaponProperty "
          "WHERE pcid=171").strip().splitlines()
rows = [l.split() for l in lines]
print("rows", len(rows), "cols", len(cols))

blob = open("analysis/lc_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# locate the 10 type-109 record markers
marks = []
i = 553
while i + 6 < len(out):
    if out[i] == 0x79 and out[i + 1] == 0x1E and struct.unpack_from("<H", out, i + 2)[0] == 109:
        marks.append(i)
        i += 6
    else:
        i += 1
print("marks", marks[:12])

for rec_i, start in enumerate(marks[:3]):
    end = marks[rec_i + 1] if rec_i + 1 < len(marks) else start + 119
    rec = out[start:end]
    print("record", rec_i, "len", len(rec))
    print("  ", rec[:60].hex(" "))
    # for each DB column, search its little-endian value in the record
    for ci, name in enumerate(cols):
        raw = rows[rec_i][ci]
        if raw == "NULL":
            continue
        try:
            v = int(raw, 0) if raw.lower().startswith("0x") else int(raw)
        except ValueError:
            continue
        for w in (1, 2, 4, 8):
            needle = (v & ((1 << (8 * w)) - 1)).to_bytes(w, "little")
            at = rec.find(needle)
            if at >= 0:
                print("   %-28s w=%d val=%-20d at %d" % (name, w, v, at))
                break
