import socket, struct, subprocess, time, sys
BASE = r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def restore():
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    for db,q in [('master','SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')]:
        subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',
        'SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET MULTI_USER;'],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    time.sleep(2)
def run(exe,wd,conf,port,payload,lo,hi):
    restore()
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(10)
    s=None
    for _ in range(4):
        try: s=socket.create_connection(('127.0.0.1',port),3); break
        except Exception: time.sleep(3)
    out={}
    for cmd in range(lo,hi):
        b=struct.pack('<H',cmd)+payload
        try:
            s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(0.6)
            r=s.recv(8192); out[cmd]='%d %s'%(len(r),r.hex()[:120])
        except Exception: out[cmd]='NO REPLY'
    s.close()
    return out
lo=int(sys.argv[1]) if len(sys.argv)>1 else 255
hi=int(sys.argv[2]) if len(sys.argv)>2 else 343
payload=bytes.fromhex(sys.argv[3]) if len(sys.argv)>3 else b'\x02'*64
a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,payload,lo,hi)
b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run',BASE+r'\run\config',20301,payload,lo,hi)
d=[c for c in range(lo,hi) if a[c]!=b[c]]
for c in d[:50]: print('cmd',c,'\n O',a[c],'\n R',b[c])
print('HIGH SWEEP diffs=%d/%d: %s'%(len(d),hi-lo,d))
