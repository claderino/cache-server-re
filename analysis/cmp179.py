import struct, socket, subprocess, sys, time, glob, os, re
BASE = r'C:\serverside_re\cache'

def ps(cmd):
    subprocess.run(['powershell','-NoProfile','-Command',cmd],capture_output=True)

def sql(q, db='BlGame01_RE'):
    return subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],
                          capture_output=True,text=True).stdout.strip()

def restore(setup=True):
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql("SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;")
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True,text=True)
    if 'successfully processed' not in r.stdout+r.stderr: print('RESTORE FAIL',r.stdout[-300:],r.stderr[-300:])
    sql("SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET MULTI_USER;")
    time.sleep(2)
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    if setup:
        subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
                        BASE+r'\analysis\seed179.sql'],capture_output=True)

def run(exe,conf,wd,port,payload):
    for f in glob.glob(wd+r'\log\cached*.log'): os.remove(f)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    try:
        s=socket.create_connection(('127.0.0.1',port),3)
        b=struct.pack('<H',179)+payload
        s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
        r=s.recv(8192); s.close()
        out='%d %s'%(len(r),r.hex())
    except Exception as e:
        out='NO REPLY '+str(e)
    time.sleep(0.4)
    lines=[]
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'GuildUniform' in line or 'guild uniform' in line:
                lines.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    db=sql("SET NOCOUNT ON; SELECT GuildID,ContractCount FROM dbo.GuildUniformCount WHERE GuildID=4; "
           "SELECT UniformID,UniformState FROM dbo.GuildUniform WHERE UniformID=777;")
    return out,lines,db

cases={
 'valid': struct.pack('<QQQQ',2,4,777,86),
 'invalid': struct.pack('<QQQQ',2,0,777,86),
 'notleader': struct.pack('<QQQQ',2,4,777,999),
 'noguild': struct.pack('<QQQQ',2,999,777,86),
 'short': struct.pack('<Q',2),
}
name=sys.argv[1] if len(sys.argv)>1 else 'valid'
pl=cases[name]
restore(); a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,pl)
restore(); b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,pl)
print('CASE',name)
print('orig reply',a[0]); print('ours reply',b[0])
print('db orig',a[2]); print('db ours',b[2])
for x,y in zip(a[1],b[1]):
    if x!=y: print('O',x); print('R',y)
print('logs',len(a[1]),len(b[1]))
print('RESULT','SAME' if a[0]==b[0] and a[1]==b[1] and a[2]==b[2] else 'DIFF')
