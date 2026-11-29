#!/usr/bin/env python3
"""Mutate a DB value, compare orig vs ours cmd25 logical streams, restore."""
import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]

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
    s.sendall(struct.pack('<H',len(p)+2)+p); s.settimeout(15)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close()
    return defrag(data)

table,col,where,newval = sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4]
old = sql("SET NOCOUNT ON; SELECT %s FROM dbo.%s WHERE %s"%(col,table,where))
sql("SET NOCOUNT ON; UPDATE dbo.%s SET %s=%s WHERE %s"%(table,col,newval,where))
try:
    a=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
    b=capture(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301)
    runs=[]; i=0
    while i<min(len(a),len(b)):
        if a[i]==b[i]: i+=1; continue
        st=i
        while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
        runs.append((st,i-1))
    print(table+'.'+col,'=',newval,'runs',len(runs))
    for lo,hi in runs[:10]: print(' %d..%d orig=%s ours=%s'%(lo,hi,a[lo:hi+1][:16].hex(),b[lo:hi+1][:16].hex()))
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.%s SET %s=%s WHERE %s"%(table,col,old,where))
    print('restored',old)
