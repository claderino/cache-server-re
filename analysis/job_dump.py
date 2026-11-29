import socket, struct, subprocess, sys, time
exec(open('analysis/verify_patch.py').read().split('table,col,where,newval =')[0])
old = sql("SET NOCOUNT ON; SELECT job FROM dbo.CreatureProperty WHERE pcid=171")
sql("SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=7 WHERE pcid=171")
try:
    a = capture(BASE+r'\analysis\orig\CacheDaemon.exe', BASE+r'\analysis\orig_test', BASE+r'\analysis\orig_test', 20401)
    b = capture(BASE+r'\build\CacheDaemon.exe', BASE+r'\run\config', BASE+r'\run', 20301)
    print('lens',len(a),len(b))
    runs=[]; i=0
    while i<min(len(a),len(b)):
        if a[i]==b[i]: i+=1; continue
        st=i
        while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
        runs.append((st,i-1))
    print('runs',len(runs))
    for lo,hi in runs[:6]: print(' %d..%d orig=%s ours=%s'%(lo,hi,a[lo:hi+1][:24].hex(),b[lo:hi+1][:24].hex()))
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171"%old)
