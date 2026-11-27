import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; SELECT TOP 16 data_id,"
                          "mission_completion_3,mission_completion_4,mission_completion_5,"
                          "mission_achievement_value_3,mission_achievement_value_4,"
                          "mission_achievement_value_5 FROM dbo.QuestProperty WHERE pcid=171"],
                   capture_output=True, text=True)
for line in r.stdout.splitlines()[:16]:
    print(line)
