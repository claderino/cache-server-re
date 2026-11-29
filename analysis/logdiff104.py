import socket, struct, subprocess, time, re, glob, os
exec(open('analysis/probe104.py').read().split('# minimal valid')[0])
def wstr(s): return struct.pack('<H',len(s))+s.encode('utf-16le')
tail = struct.pack('<B H Q', 1, 1, 6) + wstr('') + struct.pack('<QQQ', 100,200,300) + struct.pack('<H',1) + struct.pack('<B',1) + struct.pack('<Q',6) + wstr('') + wstr('')
payload = struct.pack('<Q',6) + bytes([1,1]) + struct.pack('<H',1) + struct.pack('<6i',100,200,300,400,500,600) + bytes([0]) + tail
def run(exe,conf,wd,port,tag):
    for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3); b=struct.pack('<H',104)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(3)
    try: s.recv(8192)
    except: pass
    s.close(); time.sleep(0.3)
    out=[]
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'UpdateSeasonContentsGuildCombatRecord' in line or 'season contents guild combat' in line:
                out.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    return out
def restore():
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","BlGame01_RE","-I","-h","-1","-W","-i",
        "C:\\serverside_re\\cache\\tests\\e2e\\seed_test_data.sql"],capture_output=True)
restore()
a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,'orig')
restore()
b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,'ours')
for x,y in zip(a,b):
    if x!=y:
        print('ORIG',repr(x)); print('OURS',repr(y)); print()
print('SAME' if a==b else 'DIFF')
