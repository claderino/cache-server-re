import socket, struct, subprocess, time
BASE = r'C:\serverside_re\cache'
SQL = ["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","BlGame01_RE","-I","-h","-1","-W","-Q"]
def sql(s): return subprocess.run(SQL+[s],capture_output=True,text=True,timeout=30).stdout.strip()
def capture(exe, conf, wd, port):
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    p=struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
    s.sendall(struct.pack('<H',len(p)+2)+p); s.settimeout(10)
    data=b''
    while True:
        try:
            r=s.recv(65536)
            if not r: break
            data+=r
        except Exception: break
    s.close(); return data
old=sql('SET NOCOUNT ON; SELECT job FROM dbo.CreatureProperty WHERE pcid=171')
for val in [old,'7','1']:
    sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%val)
    try:
        a=capture(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401)
        b=capture(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301)
        print('job',val,'orig',len(a),'ours',len(b),'same',a==b,'orig[16400:16420]',a[16400:16420].hex() if len(a)>16420 else '')
    finally:
        sql('SET NOCOUNT ON; UPDATE dbo.CreatureProperty SET job=%s WHERE pcid=171'%old)
print('restored',old)
