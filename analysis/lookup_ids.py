import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout.strip()


tables = ["WeaponProperty", "CostumeProperty", "AccessoryProperty", "GemProperty",
          "GroceryProperty", "QuestProperty", "EffectProperty", "RecycleTimeProperty",
          "ExtraCreatureProperty", "ContentQuotaProperty", "SummonedProperty",
          "AcquiredSkill1", "AcquiredSkill2", "RandomStore"]

blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

positions = []
for i in range(540, len(out) - 6):
    if (struct.unpack_from("<H", out, i)[0] == 10070 and
            struct.unpack_from("<H", out, i + 2)[0] == 64 and
            struct.unpack_from("<H", out, i + 4)[0] == 1):
        positions.append(i)

for k, pos in enumerate(positions[:20]):
    did = struct.unpack_from("<I", out, pos + 13)[0]
    found = []
    for t in tables:
        r = q("SET QUOTED_IDENTIFIER ON; SELECT pcid FROM dbo.%s WHERE pcid=171 AND data_id=%d" % (t, did))
        if r.splitlines() and r.splitlines()[0].strip().isdigit():
            found.append(t)
    print("%2d did=%-8d %s" % (k, did, found))
