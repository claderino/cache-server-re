import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
tables = ["QuestList", "RandomStore", "ClientOption", "RecycleTimeProperty",
          "DiscoveryArea", "ActivatedTeleport", "ExtraCreatureProperty",
          "ContentQuotaProperty"]
for t in tables:
    r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT COLUMN_NAME FROM "
                              "INFORMATION_SCHEMA.COLUMNS WHERE TABLE_NAME='%s' "
                              "ORDER BY ORDINAL_POSITION" % t], capture_output=True, text=True)
    cols = [l.strip() for l in r.stdout.splitlines() if l.strip() and "rows affected" not in l]
    print(t, cols[:6])
