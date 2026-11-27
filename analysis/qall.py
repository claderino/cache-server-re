import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.WeaponProperty "
                          "WHERE pcid=171 ORDER BY id"], capture_output=True, text=True)
for line in r.stdout.splitlines()[:12]:
    print(line)
