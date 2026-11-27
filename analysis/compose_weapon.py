"""Compose cmd 25's WeaponProperty child section from the DB and verify byte-exact."""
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
                            "SELECT * FROM dbo.WeaponProperty WHERE pcid=171").strip().splitlines()]
rows = [dict(zip(cols, r)) for r in raw if len(r) == len(cols) and r[4] == "171"]
rows.sort(key=lambda r: int(r["id"]))

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

# framing bytes before first record and the record template
first = 553
header = out[540:first]                 # 13 bytes
tmpl = bytearray(out[first:first + 119])

# field patches: (offset, width, column)
PATCH = [(6, 1, "depot"), (9, 1, "pos"), (13, 4, "data_id"), (4, 1, "level"),
         (60, 1, "durability"), (70, 4, "appearance_item_data_id"),
         (76, 1, "appearance_item_level"), (79, 4, "gem_1"), (85, 4, "gem_2"),
         (91, 4, "gem_3"), (97, 4, "gem_4"), (103, 4, "gem_5")]

# record offset 113 holds low16 of the NEXT record's id (map next-key pointer)
NEXT_KEY_OFF = 113
LAST_NEXT_KEY = 5636  # end-sentinel for this cache container


def compose_record(index, row):
    rec = bytearray(tmpl)
    for offset, width, col in PATCH:
        raw = row[col]
        v = 0 if raw == "NULL" else (int(raw, 0) if raw.lower().startswith("0x") else int(raw))
        rec[offset:offset + width] = (v & ((1 << (8 * width)) - 1)).to_bytes(width, "little")
    next_key = int(rows[index + 1]["id"]) & 0xFFFF if index + 1 < len(rows) else LAST_NEXT_KEY
    rec[NEXT_KEY_OFF:NEXT_KEY_OFF + 2] = struct.pack("<H", next_key)
    if index + 1 == len(rows):
        rec[116:118] = struct.pack("<H", 0x1C5D)  # end-of-list sentinel
    return bytes(rec)


composed = bytearray(header)
for i, row in enumerate(rows):
    composed += compose_record(i, row)

want = out[540:first + 119 * len(rows)]
n = min(len(composed), len(want))
diffs = [i for i in range(n) if composed[i] != want[i]]
print("rows", len(rows), "composed", len(composed), "want", len(want), "diffs", len(diffs))
print("first diffs:", diffs[:20])
if diffs:
    i = diffs[0]
    print("got :", composed[i - 4:i + 20].hex(" "))
    print("want:", want[i - 4:i + 20].hex(" "))
