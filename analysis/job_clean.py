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
    s.sendall(struct.pack('<H',len(p)+2)+p); s.settimeout(15)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close(); return data

out={}
for val in ['6','7']:
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    sql("SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171"%val)
    raw=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
    out[val]=(raw,defrag(raw))
    print('job',val,'raw',len(raw),'logical',len(out[val][1]))
a,b=out['6'][1],out['7'][1]
i=0
while i<min(len(a),len(b)) and a[i]==b[i]: i+=1
j=0
while j<min(len(a),len(b))-i and a[len(a)-1-j]==b[len(b)-1-j]: j+=1
print('prefix',i,'suffix',j,'a-only',len(a)-i-j,'b-only',len(b)-i-j)
if i<len(a)-j: print('a region',a[i:i+80].hex())
if i<len(b)-j: print('b region',b[i:i+80].hex())
print('context',a[max(0,i-30):i].hex())
for off in range(len(a)-60):
    if a[off:off+60] != b[off:off+60] and a[off+60:off+120] == b[off:off+60]:
        print('deletion candidate at',off,'removed',a[off:off+60][:40].hex())
        break
