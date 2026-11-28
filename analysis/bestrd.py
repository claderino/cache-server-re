#!/usr/bin/env python3
import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'
SQL = ["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","BlGame01_RE","-I","-h","-1","-W","-Q"]
def sql(s): return subprocess.run(SQL+[s],capture_output=True,text=True,timeout=30).stdout.strip()
def defrag(data):
    out=b''; off=0
    while off+2<=len(data):
        n=struct.unpack_from('<H',data,off)[0]
        if n<8 or off+n>len(data): break
        out+=data[off+8:off+n]; off+=n
    return out
def capture():
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '" + BASE + r"\analysis\orig\CacheDaemon.exe' -ArgumentList @('--text','--conf=" + BASE + r"\analysis\orig_test') -WorkingDirectory '" + BASE + r"\analysis\orig_test' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',20401),3)
    p=struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
    s.sendall(struct.pack('<H',len(p)+2)+p); s.settimeout(10)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close(); return defrag(data)

w = "pcid=171 AND SeasonContentsType=5"
old = sql("SET NOCOUNT ON; SELECT BestRecordDetail FROM dbo.SeasonContentsTimeAttackRecord WHERE "+w)
print('old len chars', len(old))
a = capture()
sql("SET NOCOUNT ON; UPDATE dbo.SeasonContentsTimeAttackRecord SET BestRecordDetail=N'ABCD' WHERE "+w)
try:
    b = capture()
    lo,hi = 18620, 18840
    print('BASE:')
    for i in range(lo,hi,16): print(' %5d %s'%(i,a[i:i+16].hex()))
    print('MUT:')
    for i in range(lo,hi,16): print(' %5d %s'%(i,b[i:i+16].hex()))
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.SeasonContentsTimeAttackRecord SET BestRecordDetail=N'%s' WHERE %s"%(old,w))
    print('restored')
