"""Map cmd 25 base-section triples to CreatureProperty columns."""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def query(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = query("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
             "WHERE TABLE_NAME='CreatureProperty' ORDER BY ORDINAL_POSITION").strip().splitlines()
row = query("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.CreatureProperty "
            "WHERE pcid=171").strip().split()
d = dict(zip(cols, row))

a = open("analysis/lc_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(a):
    (length,) = struct.unpack_from("<H", a, off)
    out += a[off + 8:off + length]
    off += length

triples = []
i = 30
while i + 3 <= 315:
    triples.append((struct.unpack_from("<H", out, i)[0], out[i + 2]))
    i += 3

bad = 0
for idv, val in triples:
    col = cols[idv + 3] if idv + 3 < len(cols) else "?"
    dbv = d.get(col, "?")
    try:
        dbnum = int(dbv)
    except ValueError:
        dbnum = None
    # byte values are u8 encodings of the DB's signed tinyint
    if dbnum < 0:
        dbnum += 256
    if dbnum != val:
        bad += 1
        if bad <= 15:
            print("MISMATCH id=%d col=%s blob=%d db=%s" % (idv, col, val, dbv))
print("base-section triples matching after u8/signed fix: %d of %d" %
      (len(triples) - bad, len(triples)))
print("race=%s sex=%s job=%s" % (d.get("race"), d.get("sex"), d.get("job")))
print("name=%s" % d.get("name"))
