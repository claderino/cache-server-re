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
        subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',BASE+r'\analysis\seed_mileage.sql'],capture_output=True)
    time.sleep(2)
def run(cmd,payload,exe,wd,port,conf=None):
    if conf is None: conf=wd
    for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(10)
    s=None
    for _ in range(4):
        try: s=socket.create_connection(('127.0.0.1',port),3); break
        except Exception: time.sleep(3)
    if s is None: raise RuntimeError('connect failed %d'%port)
    b=struct.pack('<H',cmd)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
    try: r=s.recv(8192); out='%d %s'%(len(r),r.hex())
    except Exception: out='NO REPLY'
    s.close(); time.sleep(0.6)
    lines=[]
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'MileageDepositStateToTheDeposit' in line or 'MileageDepositNotify' in line:
                lines.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    db=sql('SET NOCOUNT ON; SELECT COUNT(*) FROM dbo.MileageDeposit; SELECT COUNT(*) FROM dbo.MileageDepositArchive; '
           'SELECT MileageDepositID,DepositState,DepositErrorNo FROM dbo.MileageDeposit',out=True)
    return out,lines,db
cases={
 'succ_fail':(243,struct.pack('<QQ',2,6),False),
 'succ_invalid':(243,struct.pack('<QQ',2,0),False),
 'succ_ok':(243,struct.pack('<QQ',777,6),True),
 'fail_fail':(244,struct.pack('<QI',2,6),False),
 'fail_ok':(244,struct.pack('<QI',777,6),True),
 'short':(243,struct.pack('<Q',2),False),
}
name=sys.argv[1] if len(sys.argv)>1 else 'succ_fail'
cmd,pl,seed=cases[name]
restore(seed); a=run(cmd,pl,BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',20401)
restore(seed); b=run(cmd,pl,BASE+r'\build\CacheDaemon.exe',BASE+r'\run',20301,BASE+r'\run\config')
print('CASE',name)
print('reply',a[0],'|',b[0])
print('db orig',repr(a[2])); print('db ours',repr(b[2]))
for x,y in zip(a[1],b[1]):
    if x!=y: print('O',x[:260]); print('R',y[:260])
print('logs',len(a[1]),len(b[1]))
print('RESULT','SAME' if a[0]==b[0] and a[1]==b[1] and a[2]==b[2] else 'DIFF')
