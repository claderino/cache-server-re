import socket, struct, subprocess, time, sys
BASE = r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def restore():
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',
        'SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;'],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',
        'SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET MULTI_USER;'],capture_output=True)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    time.sleep(2)

def run(exe,conf,wd,port,payload,timeout=0.6):
    restore()
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    out={}
    for cmd in range(0,256):
        b=struct.pack('<H',cmd)+payload
        try:
            s.sendall(struct.pack('<H',len(b)+2)+b)
            s.settimeout(timeout)
            r=s.recv(8192)
            out[cmd]='%d %s'%(len(r),r.hex()[:120])
        except Exception:
            out[cmd]='NO REPLY'
    s.close()
    return out
payload = bytes.fromhex(sys.argv[1]) if len(sys.argv)>1 else b'\x02'*64
a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,payload)
b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,payload)
d=[c for c in range(256) if a[c]!=b[c]]
for c in d[:40]:
    print('cmd',c,'\n O',a[c],'\n R',b[c])
print('WIDE SWEEP diffs=%d/256: %s'%(len(d),d))
