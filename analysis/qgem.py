import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
for table in ("GemProperty", "AccessoryProperty", "CostumeProperty"):
    r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT TOP 5 * FROM dbo.%s "
                              "WHERE pcid=171" % table], capture_output=True, text=True)
    print("===", table, "===")
    for line in r.stdout.splitlines()[:6]:
        print(line[:200])
