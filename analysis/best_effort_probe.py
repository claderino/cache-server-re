import socket, struct, subprocess, sys, time, glob, os, re
BASE=r'C:\serverside_re\cache'
cmd=int(sys.argv[1]); pl=bytes.fromhex(sys.argv[2] if len(sys.argv)>2 else '02000000000000000600000000000000')
exe=BASE+r'\analysis\orig\CacheDaemon.exe'; wd=BASE+r'\analysis\orig_test'; port=20401
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
time.sleep(0.6)
for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+wd+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
time.sleep(8)
marks={f:os.path.getsize(f) for f in glob.glob(wd+r'\log\cached*.log')}
s=socket.create_connection(('127.0.0.1',port),3)
b=struct.pack('<H',cmd)+pl
s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(3)
try: r=s.recv(8192); print('reply %d %s'%(len(r),r.hex()))
except Exception: print('reply NO REPLY')
s.close(); time.sleep(0.5)
for f in glob.glob(wd+r'\log\cached*.log'):
    with open(f,encoding='utf-8',errors='replace') as fh:
        fh.seek(marks.get(f,0))
        for line in fh:
            line=re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip())
            if line and (line.startswith('CachePacketHandler.cpp') or line.startswith('JobContext.cpp') or line.startswith('Packet')):
                print('O',line)
