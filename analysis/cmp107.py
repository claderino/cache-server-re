import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'

def stop():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.4)

def run(exe, conf, wd, port, payload):
    stop()
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(6)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError:
        return 'CONNFAIL'
    b = struct.pack('<H', 107) + payload
    s.sendall(struct.pack('<H', len(b) + 2) + b)
    s.settimeout(2)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex())
    except Exception:
        return 'NO REPLY'

which = sys.argv[1]
if which == 'full':
    payload = (struct.pack('<Q', 2) + struct.pack('<B', 1) +
               struct.pack('<HH', 1, 1) + struct.pack('<I', 5) +
               struct.pack('<H', 0) + struct.pack('<I', 0) +
               struct.pack('<H', 0) + struct.pack('<I', 0) +
               struct.pack('<Q', 0))
elif which == 'short':
    payload = struct.pack('<QQQQ', 2, 6, 171, 100)
else:
    payload = bytes.fromhex(which)
o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
        BASE + r'\analysis\orig_test', 20401, payload)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config', BASE + r'\run', 20301, payload)
print('which', which, 'payload', payload.hex())
print('orig', o)
print('ours', m)
print('RESULT', 'SAME' if o == m else 'DIFF')
