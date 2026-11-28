import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'

def defrag(data):
    out=b''; off=0
    while off+2<=len(data):
        n=struct.unpack_from('<H',data,off)[0]
        if n<8 or off+n>len(data): break
        out+=data[off+8:off+n]; off+=n
    return out

def capture(exe, conf, wd, port):
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"], capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf + "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    p=struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
    s.sendall(struct.pack('<H',len(p)+2)+p)
    s.settimeout(3)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close()
    return data, defrag(data)

ra,a=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
rb,b=capture(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301)
print('raw lengths',len(ra),len(rb),'sha',__import__('hashlib').md5(ra).hexdigest(),__import__('hashlib').md5(rb).hexdigest())
rr=[]; j=0
while j<min(len(ra),len(rb)):
    if ra[j]==rb[j]: j+=1; continue
    st=j
    while j<min(len(ra),len(rb)) and ra[j]!=rb[j]: j+=1
    rr.append((st,j-1))
print('raw runs',len(rr))
for lo,hi in rr[:10]: print(' RAW %d..%d orig=%s ours=%s'%(lo,hi,ra[lo:hi+1][:24].hex(),rb[lo:hi+1][:24].hex()))
runs=[]; i=0
while i<min(len(a),len(b)):
    if a[i]==b[i]: i+=1; continue
    st=i
    while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
    runs.append((st,i-1))
print('len orig',len(a),'ours',len(b),'runs',len(runs))
for lo,hi in runs[:30]:
    print(' %d..%d orig=%s ours=%s'%(lo,hi,a[lo:hi+1][:24].hex(),b[lo:hi+1][:24].hex()))
