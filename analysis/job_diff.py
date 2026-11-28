import socket, struct, subprocess, time, sys
exec(open('analysis/job_probe.py').read().split("old=sql")[0])

def defrag(data):
    out=b''; off=0
    while off+2<=len(data):
        n=struct.unpack_from('<H',data,off)[0]
        if n<8 or off+n>len(data): break
        out+=data[off+8:off+n]; off+=n
    return out

old=sql('SET NOCOUNT ON; SELECT job FROM dbo.CreatureProperty WHERE pcid=171')
sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=6 WHERE pcid=171')
try: a=defrag(capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401))
finally: sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%old)
sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=7 WHERE pcid=171')
try: b=defrag(capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401))
finally: sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%old)
print('lens',len(a),len(b))
# find common prefix/suffix
i=0
while i<min(len(a),len(b)) and a[i]==b[i]: i+=1
j=0
while j<min(len(a),len(b))-i and a[len(a)-1-j]==b[len(b)-1-j]: j+=1
print('common prefix',i,'suffix',j)
print('removed region',a[i:len(a)-j][:100].hex())
print('inserted region',b[i:len(b)-j][:100].hex())
print('context before',a[max(0,i-40):i].hex())
print('context after',a[len(a)-j:len(a)-j+40].hex())
