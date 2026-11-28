import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'
subprocess.run(['powershell','-NoProfile','-Command',
    "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"], capture_output=True)
time.sleep(0.5)
subprocess.run(['powershell','-NoProfile','-Command',
    "Start-Process -FilePath '" + BASE + r"\build\CacheDaemon.exe' -ArgumentList @('--text','--conf=" + BASE + r"\run\config') -WorkingDirectory '" + BASE + r"\run' -WindowStyle Hidden"], capture_output=True)
time.sleep(8)
s = socket.create_connection(('127.0.0.1', 20301), 3)
p = struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
s.sendall(struct.pack('<H',len(p)+2)+p)
s.settimeout(3)
data=b''
while True:
    try:
        r=s.recv(65536)
        if not r: break
        data+=r
    except Exception: break
out=b''; off=0
while off+2<=len(data):
    n=struct.unpack_from('<H',data,off)[0]
    if n<8 or off+n>len(data): break
    out+=data[off+8:off+n]; off+=n
base=open(BASE+r'\analysis\lc_base.bin','rb').read()
print('len',len(out),'base',len(base))
runs=[]; i=0
while i<min(len(out),len(base)):
    if out[i]==base[i]: i+=1; continue
    st=i
    while i<min(len(out),len(base)) and out[i]!=base[i]: i+=1
    runs.append((st,i-1))
print('diff runs',len(runs))
for lo,hi in runs[:40]:
    print(' %d..%d ours=%s base=%s'%(lo,hi,out[lo:hi+1][:24].hex(),base[lo:hi+1][:24].hex()))
