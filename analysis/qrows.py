import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT depot,pos,data_id,level,"
                          "durability,gem_1 FROM dbo.WeaponProperty WHERE pcid=171"],
                   capture_output=True, text=True)
for line in r.stdout.splitlines():
    print(repr(line))
