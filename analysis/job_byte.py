import socket, struct, subprocess, time
exec(open('analysis/job_clean.py').read().split('out={}')[0])
subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
    "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=7 WHERE pcid=171')
raw=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
a=defrag(raw)
print('logical len',len(a))
print('16400..16420',a[16400:16420].hex())
subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
    "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
