import struct, socket, subprocess, sys, time
BASE = r'C:\serverside_re\cache'

def run(exe, conf, wd, port, payload):
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+conf+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    b=struct.pack('<H',104)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(5)
    try: r=s.recv(8192); return '%d %s'%(len(r),r.hex()[:200])
    except Exception: return 'NO REPLY'

# minimal valid: h q Q c h 6i Q tail(c h q s q q q h c q s s)
def wstr(s): return struct.pack('<H',len(s))+s.encode('utf-16le')
tail = struct.pack('<B H Q', 1, 1, 6) + wstr('') + struct.pack('<QQQ', 100,200,300) + struct.pack('<H',1) + struct.pack('<B',1) + struct.pack('<Q',6) + wstr('') + wstr('')
payload = struct.pack('<Q',6) + bytes([1,1]) + struct.pack('<H',1) + struct.pack('<6i',100,200,300,400,500,600) + bytes([0]) + tail
print('payload len',len(payload),payload.hex()[:120])
o=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,payload)
m=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,payload)
print('orig',o)
print('ours',m)
