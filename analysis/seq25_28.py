import socket, struct, subprocess, sys, time
BASE = r'C:\serverside_re\cache'

def run(exe, conf, wd, port):
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"], capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf + "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(8)
    s = socket.create_connection(('127.0.0.1', port), 3)
    s.settimeout(3)
    def send(cmd, pl, collect=True):
        b = struct.pack('<H', cmd) + pl
        s.sendall(struct.pack('<H', len(b)+2) + b)
        if not collect: return b''
        data = b''
        while True:
            try:
                r = s.recv(65536)
                if not r: break
                data += r
                if len(data) > 1000: break
            except Exception: break
        return data
    lc = send(25, struct.pack('<QQQQ',2,171,0,0))
    ul = send(28, struct.pack('<QQ',2,171))
    s.close()
    return len(lc), lc[:8].hex(), len(ul), ul.hex()[:80]

o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test', BASE + r'\analysis\orig_test', 20401)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config', BASE + r'\run', 20301)
print('orig', o)
print('ours', m)
