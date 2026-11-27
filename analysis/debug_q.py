import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


cols = [l.strip() for l in q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
                             "WHERE TABLE_NAME='QuestProperty' ORDER BY ORDINAL_POSITION"
                             ).strip().splitlines() if l.strip() and "rows affected" not in l]
raw = [l.split() for l in q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.QuestProperty "
                            "WHERE pcid=171 ORDER BY id").strip().splitlines()]
print("cols", len(cols), cols[:5])
print("raw lines", len(raw))
for line in raw[:5]:
    print(len(line.split()) if isinstance(line, str) else line, str(line)[:80])
