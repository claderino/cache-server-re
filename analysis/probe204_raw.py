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
    except Exception: return 'NO REPLY'
pl=bytes.fromhex(sys.argv[1]); tag=sys.argv[2] if len(sys.argv)>2 else 'x'
print(tag,'orig',run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,pl))
