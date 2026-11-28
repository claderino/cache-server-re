import socket, struct, subprocess, time
exec(open('analysis/job_probe.py').read().split("old=sql")[0])
def frames(data):
    out=[]; off=0
    while off+2<=len(data):
        n=struct.unpack_from('<H',data,off)[0]
        if n<8 or off+n>len(data): break
        out.append(n); off+=n
    return out,off
old=sql('SET NOCOUNT ON; SELECT job FROM dbo.CreatureProperty WHERE pcid=171')
for val in [old,'7']:
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%val)
    try:
        d=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
        f,off=frames(d)
        print('job',val,'raw',len(d),'frames',f,'consumed',off)
    finally:
        sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%old)
