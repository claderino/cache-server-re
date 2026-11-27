"""Identify the unmodeled u16 at WeaponProperty record offset 113."""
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
                            "WHERE pcid=171 ORDER BY id").strip().splitlines()]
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
wire = [struct.unpack_from("<H", out, m + 113)[0] for m in marks]
print("wire u16:", wire)

for name in cols:
    try:
        vals = [int(r[name], 0) if r[name].lower().startswith("0x") else int(r[name]) for r in rows]
    except (ValueError, AttributeError):
        continue
    for label, fn in (("low16", lambda v: v & 0xFFFF),
                      ("high16", lambda v: (v >> 16) & 0xFFFF),
                      ("mod100000", lambda v: v % 100000)):
        got = [fn(v) for v in vals]
        if got == wire:
            print("MATCH %-28s %s" % (name, label))
    # try offset by one row
    if [v & 0xFFFF for v in vals[1:]] + [0] == wire:
        print("SHIFT MATCH", name)

# print id low16 for comparison
print("id low16:", [int(r['id']) & 0xFFFF for r in rows])
print("data_id low16:", [int(r['data_id']) & 0xFFFF for r in rows])
