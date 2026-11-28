import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'
subprocess.run(['powershell','-NoProfile','-Command',
    "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
time.sleep(0.5)
subprocess.run(['powershell','-NoProfile','-Command',
    "Start-Process -FilePath '" + BASE + r"\build\CacheDaemon.exe' -ArgumentList @('--text','--conf=" + BASE + r"\run\config') -WorkingDirectory '" + BASE + r"\run' -WindowStyle Hidden"],capture_output=True)
time.sleep(8)
s=socket.create_connection(('127.0.0.1',20301),3)
p=struct.pack('<H',25)+struct.pack('<QQQQ',2,171,0,0)
s.sendall(struct.pack('<H',len(p)+2)+p)
s.settimeout(20)
data=b''
t=time.time()
try:
    while True:
        r=s.recv(65536)
        if not r: break
        data+=r
        if len(data)>19000: break
except Exception as e:
    print('recv stopped',type(e).__name__)
print('bytes',len(data),'elapsed',round(time.time()-t,2),'md5',__import__('hashlib').md5(data).hexdigest())
