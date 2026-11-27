import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT optionType, optionData "
                          "FROM dbo.ClientOption WHERE pcid=171 ORDER BY optionType"],
                   capture_output=True, text=True)
for line in r.stdout.splitlines():
    parts = line.split()
    if len(parts) >= 2:
        print(parts[0], parts[1][:40], "len", len(parts[1]) // 2)
        open("analysis/clientopt_%s.bin" % parts[0], "wb").write(bytes.fromhex(parts[1][2:]))
