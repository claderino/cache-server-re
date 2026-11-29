import socket, struct, subprocess, time
exec(open('analysis/job_clean.py').read().split('out={}')[0])

def restore():
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)

restore()
sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=7 WHERE pcid=171')
b=defrag(capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401))
restore()
a=defrag(open('analysis/lc_base.bin','rb').read())
print('lens',len(a),len(b))
for cut in range(16380,16460):
    c=a[:cut]+a[cut+60:]
    if len(c)!=len(b): continue
    diffs=[i for i in range(len(c)) if c[i]!=b[i]]
    if len(diffs)<12:
        print('cut',cut,'diffs',len(diffs),diffs[:12])
