import struct, socket, subprocess, sys, time, glob, os, re
BASE = r'C:\serverside_re\cache'

def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def sql(q, db='BlGame01_RE', out=False):
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d',db,'-I','-h','-1','-W','-Q',q],
                     capture_output=True,text=True)
    return r.stdout.strip() if out else None

def restore():
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(2)
    sql('SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET SINGLE_USER WITH ROLLBACK IMMEDIATE;')
    r=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','master','-I','-h','-1','-W','-Q',
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True,text=True)
    if 'successfully processed' not in r.stdout+r.stderr: print('RESTORE FAIL',r.stdout[-200:])
    sql('SET NOCOUNT ON; ALTER DATABASE BlGame01_RE SET MULTI_USER;')
    subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-i',
        BASE+r'\tests\e2e\seed_test_data.sql'],capture_output=True)
    time.sleep(2)

def mk(name='probe', limit=10, base=28, uni=28, rec=28, pay=1, nrec=1, trunc=None, nameLen=None):
    if nameLen is not None: name = 'x'*nameLen
    b = struct.pack('<QQQ', 0xabcd, 4, 86)
    nl = len(name) if nameLen is None else nameLen
    b += struct.pack('<H', nl) + name.encode('utf-16le')
    b += struct.pack('<I', limit)
    b += struct.pack('<H', base) + bytes(((i%256)+1) for i in range(base))
    b += struct.pack('<H', uni) + bytes((0x51+i)%256 for i in range(uni))
    b += struct.pack('<H', rec) + b''.join(struct.pack('<I',1001+i) for i in range(rec))
    b += struct.pack('<H', pay)
    for i in range(nrec): b += struct.pack('<IHI',823410,1,100+i)
    if trunc is not None: b = b[:trunc]
    return b

def run(exe,conf,wd,port,payload):
    logs=glob.glob(wd+r'\log\cached*.log')
    marks={f:os.path.getsize(f) for f in logs}
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    logs2=glob.glob(wd+r'\log\cached*.log')
    marks.update({f:0 for f in logs2 if f not in marks})
    try:
        s=socket.create_connection(('127.0.0.1',port),3)
        b=struct.pack('<H',173)+payload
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
                if line and ('Contract' in line or 'contract' in line or 'Packet.cpp' in line
                             or 'PacketUtil' in line or 'PacketBuffer' in line):
                    lines.append(line)
    db=sql('SET NOCOUNT ON; SELECT GuildID,ContractCount FROM dbo.GuildUniformCount WHERE GuildID=4; '
           'SELECT COUNT(*) FROM dbo.GuildUniform;',out=True)
    return out,lines,db

cases={
 'base27': lambda: mk(base=27),
 'uni29': lambda: mk(uni=29),
 'rec0': lambda: mk(rec=0),
 'pay11': lambda: mk(pay=11),
 'midbase': lambda: mk(trunc=52),
 'limit0': lambda: mk(limit=0),
 'emptyname': lambda: mk(name=''),
 'name65': lambda: mk(nameLen=65),
 'paytrunc': lambda: mk(trunc=214),
 'valid': lambda: mk(),
 'quota': lambda: mk(limit=5),
 'noguild': lambda: mk(guildId=999) if False else mk().replace(struct.pack('<Q',4), struct.pack('<Q',999), 1),
}
name=sys.argv[1] if len(sys.argv)>1 else 'base27'
pl=cases[name]()
restore()
if name=='quota': sql('SET NOCOUNT ON; UPDATE dbo.GuildUniformCount SET ContractCount=5 WHERE GuildID=4;')
a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,pl)
restore()
if name=='quota': sql('SET NOCOUNT ON; UPDATE dbo.GuildUniformCount SET ContractCount=5 WHERE GuildID=4;')
b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,pl)
print('CASE',name,'len',len(pl))
def norm_reply(v):
    parts=v.split(' ')
    if len(parts)>=2 and len(parts[1])>=32:
        return parts[0]+' '+parts[1][:-16]+'TIMESTAMP'
    return v
def norm_log(line):
    return re.sub(r'(registrationTime:)(-?\d+)', r'\1<T>', line)
print('orig',a[0]); print('ours',b[0])
print('db orig',a[2]); print('db ours',b[2])
for x,y in zip(a[1],b[1]):
    if norm_log(x)!=norm_log(y): print('O',x[:260]); print('R',y[:260])
print('logs',len(a[1]),len(b[1]))
same = norm_reply(a[0])==norm_reply(b[0]) and [norm_log(x) for x in a[1]]==[norm_log(x) for x in b[1]] and a[2]==b[2]
print('RESULT','SAME' if same else 'DIFF')
