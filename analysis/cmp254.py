import struct, socket, subprocess, sys, time, glob, os, re
BASE = r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def sql(q, out=False):
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',q],
                     capture_output=True,text=True)
    return r.stdout.strip() if out else None
def restore():
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql('SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    sql('SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET MULTI_USER;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    time.sleep(2)
def run(exe,conf,wd,port,payload):
    logs=glob.glob(wd+r'\log\cached*.log'); marks={f:os.path.getsize(f) for f in logs}
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    logs2=glob.glob(wd+r'\log\cached*.log'); marks.update({f:0 for f in logs2 if f not in marks})
    try:
        s=socket.create_connection(('127.0.0.1',port),3)
        b=struct.pack('<H',254)+payload
        s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(5)
        r=s.recv(8192); s.close(); out='%d %s'%(len(r),r.hex())
    except Exception as e: out='NO REPLY '+str(e)
    time.sleep(0.6)
    lines=[]
    for f in logs2:
        with open(f,encoding='utf-8',errors='replace') as fh:
            fh.seek(marks.get(f,0))
            for line in fh:
                line=re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip())
                if line and ('RaidDungeon' in line or 'raid dungeon' in line): lines.append(line)
    db=sql('SET NOCOUNT ON; SELECT RaidDungeonDataID,ProgressStep FROM dbo.RaidDungeon ORDER BY RaidDungeonID DESC',True)
    return out,lines,db
cases={
 'success': struct.pack('<QIQ',2,6,171),
 'zero_data': struct.pack('<QIQ',2,0,171),
 'zero_exp': struct.pack('<QIQ',2,6,0),
 'short': struct.pack('<Q',2),
}
name=sys.argv[1] if len(sys.argv)>1 else 'success'
pl=cases[name]
restore(); a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,pl)
restore(); b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,pl)
print('CASE',name)
print('orig',a[0]); print('ours',b[0])
print('db orig',a[2]); print('db ours',b[2])
for x,y in zip(a[1],b[1]):
    if x!=y: print('O',x[:240]); print('R',y[:240])
print('logs',len(a[1]),len(b[1]))
print('RESULT','SAME' if a[0]==b[0] and a[1]==b[1] and a[2].split('\n')[0]==b[2].split('\n')[0] else 'DIFF')
