import socket, struct, subprocess, sys, time, glob, os, re
BASE=r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def sql(q,db='BlGame01_RE',out=False):
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],capture_output=True,text=True)
    return r.stdout.strip() if out else None
def restore():
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql('ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    sql('ALTER DATABASE BlGame01_RE SET MULTI_USER;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    time.sleep(2)
def run(payload,exe,wd,conf,port):
    for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(10)
    s=None
    for _ in range(4):
        try: s=socket.create_connection(('127.0.0.1',port),3); break
        except Exception: time.sleep(3)
    b=struct.pack('<H',285)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
    try: r=s.recv(8192); reply='%d %s'%(len(r),r.hex())
    except Exception: reply='NO REPLY'
    s.close(); time.sleep(0.5)
    lines=[]
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'DuelBotTrainingRoomScore' in line:
                lines.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    db=sql('SET NOCOUNT ON; SELECT * FROM dbo.DuelBotTrainingRoomScore WHERE PCID=171 ORDER BY DuelBotTrainingRoomVersion,OppositionDuelBotJob',out=True)
    return reply,lines,db
def pl(flag=0,pcid=171,version=1,job=1,grades=None):
    if grades is None: grades=bytes(range(1,21))
    return struct.pack('<QQ',2,pcid)+struct.pack('<hh',version,job)+bytes([flag])+struct.pack('<hh',6,3)+grades
cases={'update':pl(0),'insert':pl(1),'invalid':pl(0,pcid=0),'short':pl(0)[:20]}
name=sys.argv[1] if len(sys.argv)>1 else 'update'
p=cases[name]
restore(); a=run(p,BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
restore(); b=run(p,BASE+r'\build\CacheDaemon.exe',BASE+r'\run',BASE+r'\run\config',20301)
print('CASE',name)
print('reply',a[0],'|',b[0])
for x,y in zip(a[1],b[1]):
    if x!=y: print('O',x[:300]); print('R',y[:300])
print('logs',len(a[1]),len(b[1]))
print('db orig',repr(a[2][:300])); print('db ours',repr(b[2][:300]))
print('RESULT','SAME' if a[0]==b[0] and a[1]==b[1] and a[2]==b[2] else 'DIFF')
