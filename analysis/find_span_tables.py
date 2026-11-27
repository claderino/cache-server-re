"""Find which small DB tables contribute to the 11522-13002 cmd 25 span."""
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
span = out[11522:13002]

tables = ["EffectProperty", "RecycleTimeProperty", "DiscoveryArea",
          "ActivatedTeleport", "ClientOption", "SummonedProperty",
          "ExtraCreatureProperty", "ContentQuotaProperty", "SkillPage",
          "RandomStore", "QuestList", "RaidDungeonBindProperty",
          "RaidDungeonUnbindProperty"]
for t in tables:
    r = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.%s WHERE pcid=171" % t)
    rows = [l.split() for l in r.splitlines() if l.strip() and "rows affected" not in l]
    if not rows:
        continue
    print("=== %s (%d rows) ===" % (t, len(rows)))
    for row in rows[:4]:
        for v in row:
            try:
                n = int(v, 0)
            except ValueError:
                continue
            if 0 < n < 1000000:
                pat4 = struct.pack("<I", n)
                pat2 = struct.pack("<H", n & 0xFFFF)
                a = span.find(pat4)
                b = span.find(pat2)
                if a >= 0 or b >= 0:
                    print("  val %-10d u32@%s u16@%s" % (n, a, b))
