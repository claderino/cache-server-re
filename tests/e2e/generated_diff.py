import subprocess, socket, struct, sys, time

BASE = r'C:\serverside_re\cache'
CMDS = [1, 10, 11, 12, 15, 16, 37, 71, 104, 122, 128, 149, 155, 158, 167]

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

def probe(exe, conf, wd, port, cmd):
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | "
        "Stop-Process -Force"], capture_output=True)
    time.sleep(0.3)
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(7)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
        s.sendall(frame(cmd, struct.pack('<QQQQ', 2, 0, 0, 0)))
        s.settimeout(2)
        out = b''
        while True:
            c = s.recv(4096)
            if not c:
                break
            out += c
            if len(out) >= 8 and len(out) >= struct.unpack_from('<H', out, 0)[0]:
                break
        return out.hex()
    except Exception:
        return 'NONE'

for cmd in CMDS:
    o = probe(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
              BASE + r'\analysis\orig_test', 20401, cmd)
    m = probe(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config',
              BASE + r'\run', 20301, cmd)
    print(f'{cmd}: {"SAME" if o == m else "DIFF"}  orig={o[:120]} ours={m[:120]}', flush=True)
