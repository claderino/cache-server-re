#!/usr/bin/env python3
"""Diff original cmd25 logical streams for two CreatureProperty.job values."""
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
def capture(exe, conf, wd, port):
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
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

old=sql('SET NOCOUNT ON; SELECT job FROM dbo.CreatureProperty WHERE pcid=171')
a_val,b_val = sys.argv[1],sys.argv[2]
try:
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%a_val)
    a=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%b_val)
    b=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
    oa=capture(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301)
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%a_val)
    ob=capture(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301)
    print('orig lens',len(a),len(b),'ours lens',len(oa),len(ob))
    print('orig change runs:')
    runs=[]; i=0
    while i<min(len(a),len(b)):
        if a[i]==b[i]: i+=1; continue
        st=i
        while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
        runs.append((st,i-1))
    for lo,hi in runs[:10]: print(' %d..%d a=%s b=%s'%(lo,hi,a[lo:hi+1][:24].hex(),b[lo:hi+1][:24].hex()))
    print('ours change runs:')
    runs=[]; i=0
    while i<min(len(oa),len(ob)):
        if oa[i]==ob[i]: i+=1; continue
        st=i
        while i<min(len(oa),len(ob)) and oa[i]!=ob[i]: i+=1
        runs.append((st,i-1))
    for lo,hi in runs[:20]: print(' %d..%d a=%s b=%s'%(lo,hi,oa[lo:hi+1][:24].hex(),ob[lo:hi+1][:24].hex()))
    print('ours change run count',len(runs))
    print('orig(b_val) vs ours(b_val):')
    runs=[]; i=0
    while i<min(len(b),len(oa)):
        if b[i]==oa[i]: i+=1; continue
        st=i
        while i<min(len(b),len(oa)) and b[i]!=oa[i]: i+=1
        runs.append((st,i-1))
    print(' total',len(runs))
    for lo,hi in runs[:8]: print(' %d..%d orig=%s ours=%s'%(lo,hi,b[lo:hi+1][:24].hex(),oa[lo:hi+1][:24].hex()))
    runs=[]; i=0
    while i<min(len(a),len(b)):
        if a[i]==b[i]: i+=1; continue
        st=i
        while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
        runs.append((st,i-1))
    print('runs',len(runs))
    for lo,hi in runs[:30]:
        print(' %d..%d a=%s b=%s'%(lo,hi,a[lo:hi+1][:32].hex(),b[lo:hi+1][:32].hex()))
finally:
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%old)
print('restored',old)
