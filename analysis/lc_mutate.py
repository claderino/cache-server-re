import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def sql(q, db='BlGame01_RE'):
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],
                   capture_output=True)
def restore(mutation=None):
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql('ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    sql('ALTER DATABASE BlGame01_RE SET MULTI_USER;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    if mutation: sql(mutation)
    time.sleep(2)
def capture(exe,port,wd,conf):
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(10)
    s=None
    for attempt in range(4):
        try:
            s=socket.create_connection(('127.0.0.1',port),3); break
        except Exception:
            time.sleep(3)
    if s is None: raise RuntimeError('cannot connect to %d'%port)
    p=struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
    s.sendall(struct.pack('<H',len(p)+2)+p); s.settimeout(15)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close(); time.sleep(0.3)
    out=b''; off=0
    while off+2<=len(data):
        n=struct.unpack_from('<H',data,off)[0]
        if n<8 or off+n>len(data): break
        out+=data[off+8:off+n]; off+=n
    return out
def diffs(a,b,label):
    runs=[]; i=0
    while i<min(len(a),len(b)):
        if a[i]==b[i]: i+=1; continue
        st=i
        while i<min(len(a),len(b)) and a[i]!=b[i]: i+=1
        runs.append((st,i-1))
    print(label,'len',len(a),len(b),'diff runs',len(runs))
    for lo,hi in runs[:30]: print('  %d..%d a=%s b=%s'%(lo,hi,a[lo:hi+1][:20].hex(),b[lo:hi+1][:20].hex()))
    return runs
mutation=sys.argv[1] if len(sys.argv)>1 else None
ORIG=BASE+r'\analysis\orig\CacheDaemon.exe'; OWD=BASE+r'\analysis\orig_test'; OCONF=OWD
OURS=BASE+r'\build\CacheDaemon.exe'; WWD=BASE+r'\run'; WCONF=WWD+r'\config'
restore(None)
base=capture(ORIG,20401,OWD,OCONF)
restore(mutation)
o=capture(ORIG,20401,OWD,OCONF)
restore(mutation)
m=capture(OURS,20301,WWD,WCONF)
print('MUTATION',mutation)
diffs(o,base,'ORIG-MUT vs ORIG-BASE')
diffs(m,base,'OURS-MUT vs ORIG-BASE')
diffs(o,m,'ORIG vs OURS')
