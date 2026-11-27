import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
for t in ["DiscoveryArea", "ExtraCreatureProperty", "ContentQuotaProperty", "ActivatedTeleport"]:
    r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.%s WHERE pcid=171" % t],
                       capture_output=True, text=True)
    print("===", t)
    for line in r.stdout.splitlines()[:3]:
        print(line[:200])
