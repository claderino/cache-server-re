import socket, struct, subprocess, sys, time, glob, os, re
BASE=r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def sql(q,db='BlGame01_RE',out=False):
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],capture_output=True,text=True)
    return r.stdout.strip() if out else None
def restore(seed=None):
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql('ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    sql('ALTER DATABASE BlGame01_RE SET MULTI_USER;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    if seed:
        subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',BASE+r'\analysis\seed_abort_craft.sql'],capture_output=True)
    time.sleep(2)
def run(payload,exe,wd,conf,port):
    for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(10)
    s=None
    for _ in range(4):
        try: s=socket.create_connection(('127.0.0.1',port),3); break
        except Exception: time.sleep(3)
    b=struct.pack('<H',300)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
    try: r=s.recv(8192); reply='%d %s'%(len(r),r.hex())
    except Exception: reply='NO REPLY'
    s.close(); time.sleep(0.5)
    lines=[]
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'AbortCraft' in line or 'abort craft' in line:
                lines.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    db=sql('SET NOCOUNT ON; SELECT CraftID,PCID,CraftState FROM dbo.Craft ORDER BY CraftID',out=True)
    return reply,lines,db
cases={
 'success':(struct.pack('<QQQ',2,6,777),True),
 'db_fail':(struct.pack('<QQQ',2,6,171),False),
 'invalid':(struct.pack('<QQQ',2,0,777),False),
 'short':(struct.pack('<Q',2),False),
}
name=sys.argv[1] if len(sys.argv)>1 else 'success'
p,seed=cases[name]
restore(seed); a=run(p,BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
restore(seed); b=run(p,BASE+r'\build\CacheDaemon.exe',BASE+r'\run',BASE+r'\run\config',20301)
print('CASE',name)
print('reply',a[0],'|',b[0])
for x,y in zip(a[1],b[1]):
    if x!=y: print('O',x[:260]); print('R',y[:260])
print('logs',len(a[1]),len(b[1]))
print('db orig',repr(a[2])); print('db ours',repr(b[2]))
print('RESULT','SAME' if a[0]==b[0] and a[1]==b[1] and a[2]==b[2] else 'DIFF')
