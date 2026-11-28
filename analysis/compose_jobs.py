"""Compose cmd 25 season-combat and time-attack job sections from DB."""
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

START = 18591  # season-combat count field

# --- season combat: c, h, i*8 (35 bytes per record) ---
sc = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM "
                           "dbo.SeasonContentsCombatRecord WHERE pcid=171").splitlines()]
sc = [r for r in sc if len(r) >= 10 and r[0] == "171"]
o = bytearray(struct.pack("<H", len(sc)))
for r in sc:
    vals = [int(v) for v in r[1:11]]
    o += struct.pack("<B", vals[0]) + struct.pack("<H", vals[1])
    o += struct.pack("<8I", *vals[2:10])

# --- time attack: c, h, h, i, h, i, s ---
ta = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM "
                           "dbo.SeasonContentsTimeAttackRecord WHERE pcid=171").splitlines()]
ta = [r for r in ta if len(r) >= 7 and r[0] == "171"]
o += struct.pack("<H", len(ta))
for r in ta:
    season, typ, a, b, c, d = (int(v) for v in r[1:7])
    s = " ".join(r[7:])
    enc = s.encode("utf-16le")
    o += (struct.pack("<B", season) + struct.pack("<H", typ) + struct.pack("<H", a) +
          struct.pack("<I", b) + struct.pack("<H", c) + struct.pack("<I", d) +
          struct.pack("<H", len(s)) + enc)

# --- duel bot training room: u16 season, u16 dungeon, 20 u8 scores ---
DB_ROWS = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.DuelBotTrainingRoomScore "
            "WHERE pcid=171").splitlines()
db = [parts for parts in (r.split() for r in DB_ROWS)
      if len(parts) >= 23 and parts[0] == "171"]
o += struct.pack("<H", len(db))
for r in db:
    season, dungeon = int(r[1]), int(r[2])
    scores = [int(v) & 0xFF for v in r[3:23]]
    o += struct.pack("<HH", season, dungeon) + bytes(scores)

want = out[START:START + len(o)]
diffs = [i for i in range(min(len(o), len(want))) if o[i] != want[i]]
print("rows sc", len(sc), "ta", len(ta), "db", len(db))
print("composed", len(o), "want", len(want), "diffs", len(diffs), "first", diffs[:16])
print("boundaries: combat", 18591, "ta", 18591 + len(sc) * 35 + 2,
      "duel", 18591 + len(sc) * 35 + 2 + 2 + sum(17 + 2 * len(" ".join(r[7:])) for r in ta) + 2)
if diffs:
    i = diffs[0]
    print("got :", o[max(0, i - 4):i + 20].hex(" "))
    print("want:", want[max(0, i - 4):i + 20].hex(" "))
