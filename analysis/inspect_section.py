import struct
import subprocess
import sys

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


blob = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(blob):
    (length,) = struct.unpack_from("<H", blob, off)
    out += blob[off + 8:off + length]
    off += length

marker = int(sys.argv[1]); tid = int(sys.argv[2]); rlen = int(sys.argv[3])
positions = []
for i in range(540, len(out) - 6):
    if (struct.unpack_from("<H", out, i)[0] == marker and
            struct.unpack_from("<H", out, i + 2)[0] == tid and
            struct.unpack_from("<H", out, i + 4)[0] == 1):
        positions.append(i)

print("positions", positions)
for k, pos in enumerate(positions):
    rec = out[pos:pos + rlen]
    did = struct.unpack_from("<I", rec, 13)[0] if rlen >= 17 else 0
    tbl = q("SET QUOTED_IDENTIFIER ON; SELECT pcid FROM dbo.WeaponProperty WHERE pcid=171 AND data_id=%d" % did).strip()
    tbl2 = q("SET QUOTED_IDENTIFIER ON; SELECT pcid FROM dbo.CostumeProperty WHERE pcid=171 AND data_id=%d" % did).strip()
    tbl3 = q("SET QUOTED_IDENTIFIER ON; SELECT pcid FROM dbo.AccessoryProperty WHERE pcid=171 AND data_id=%d" % did).strip()
    where = "Weapon" if tbl else ("Costume" if tbl2 else ("Accessory" if tbl3 else "?"))
    print("%2d off=%5d data_id=%-8d %s" % (k, pos, did, where))
