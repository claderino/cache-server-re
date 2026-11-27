import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
         "WHERE TABLE_NAME='CreatureProperty' ORDER BY ORDINAL_POSITION").strip().splitlines()
row = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.CreatureProperty "
        "WHERE pcid=171").strip().split()
print("columns:", len(cols), "values:", len(row))
for i, (c, v) in enumerate(zip(cols, row)):
    if i >= 95:
        print("ordinal %d  %-28s %s" % (i + 1, c, v))
