"""Byte-exact QuestProperty composer with explicit flag offsets."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout.strip()


blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='QuestProperty' ORDER BY ORDINAL_POSITION"
                             ).splitlines() if l.strip() and "rows affected" not in l]
raw = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.QuestProperty "
                            "WHERE pcid=171").splitlines()]
rows = [dict(zip(cols, r)) for r in raw if len(r) == len(cols) and r[0] == "171"]

first, rlen, count = 8509, 131, 23
recs = [out[m:m + rlen] for m in range(first, first + rlen * count, rlen)]

# explicit layout derived from value correlation
PATCH = [(6, 1, "reward_multiplication_factor"),
         (9, 1, "current_mission_variation"),
         (12, 1, "current_mission_step")]
for i in range(1, 6):
    PATCH.append((15 + (i - 1) * 7, 1, "mission_completion_%d" % i))
    PATCH.append((18 + (i - 1) * 7, 2, "mission_achievement_value_%d" % i))

# verify patches against DB first
for off_i, width, name in PATCH:
    if name not in cols:
        continue
    ok = all(int.from_bytes(rec[off_i:off_i + width], "little") ==
             int(rows[k][name]) & ((1 << (8 * width)) - 1)
             for k, rec in enumerate(recs))
    print("%-32s off=%2d w=%d %s" % (name, off_i, width, "OK" if ok else "MISMATCH"))
