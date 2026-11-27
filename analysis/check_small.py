import subprocess
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]
qs = [
    "SELECT flags FROM dbo.QuestList WHERE pcid=171",
    "SELECT random_store_number FROM dbo.RandomStore WHERE pcid=171",
    "SELECT optionData FROM dbo.ClientOption WHERE pcid=171",
    "SELECT time FROM dbo.RecycleTimeProperty WHERE pcid=171",
    "SELECT flags FROM dbo.DiscoveryArea WHERE pcid=171",
    "SELECT flags FROM dbo.ActivatedTeleport WHERE pcid=171",
    "SELECT vitality1 FROM dbo.ExtraCreatureProperty WHERE pcid=171",
    "SELECT quantity FROM dbo.ContentQuotaProperty WHERE pcid=171",
]
for q in qs:
    r = subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; " + q], capture_output=True, text=True)
    print(q.split("FROM")[1].strip()[:28], r.stdout.strip().splitlines()[0] if r.stdout.strip() else "?")
