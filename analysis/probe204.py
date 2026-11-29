import struct, socket, subprocess, time, sys
BASE = r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def run(exe,conf,wd,port,payload):
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(0.6)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    b=struct.pack('<H',204)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
    try: r=s.recv(8192); return '%d %s'%(len(r),r.hex())
    except Exception as e: return 'NO REPLY'
cases={
 'short': b'',
 'one_q': struct.pack('<Q',2),
 'two_q': struct.pack('<QQ',2,6),
 'three_q': struct.pack('<QQQ',2,6,171),
 'four_q': struct.pack('<QQQQ',2,6,171,100),
 'zero_pc': struct.pack('<QQ',2,0),
}
name=sys.argv[1] if len(sys.argv)>1 else 'four_q'
pl=cases[name]
print('case',name,pl.hex())
print('orig',run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,pl))
print('ours',run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,pl))
