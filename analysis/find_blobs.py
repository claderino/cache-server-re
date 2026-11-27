import struct
import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout.strip()


d = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(d):
    (ln,) = struct.unpack_from("<H", d, off)
    out += d[off + 8:off + ln]
    off += ln
span = out[11522:13002]

tables = ["QuestList", "RandomStore", "ClientOption", "RecycleTimeProperty",
          "DiscoveryArea", "ActivatedTeleport", "ExtraCreatureProperty",
          "ContentQuotaProperty", "SkillPage"]
for t in tables:
    cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                                 "WHERE TABLE_NAME='%s' AND DATA_TYPE='varbinary' "
                                 "ORDER BY ORDINAL_POSITION" % t).splitlines()
            if l.strip() and "rows affected" not in l]
    for c in cols:
        r = q("SET QUOTED_IDENTIFIER ON; SELECT %s FROM dbo.%s WHERE pcid=171" % (c, t))
        for line in r.splitlines()[:3]:
            if not line.startswith("0x") or len(line) < 6:
                continue
            blob = bytes.fromhex(line[2:])
            p = span.find(blob)
            print("%s.%s len=%d found@%s" % (t, c, len(blob), 11522 + p if p >= 0 else -1))
