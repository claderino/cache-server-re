import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'

def stop():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.5)

def run(exe, conf, wd, port, payload):
    stop()
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(8)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError:
        return 'CONNFAIL'
    b = struct.pack('<H', 12) + payload
    s.sendall(struct.pack('<H', len(b) + 2) + b)
    s.settimeout(2)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex())
    except Exception:
        return 'NO REPLY'

# h q q q c b : pcId, pcObjectId, gameTID, type, blob
args = [int(x, 0) for x in sys.argv[1].split()]
pcId, pcObj, gameTid, typ = args[:4]
payload = (struct.pack('<Q', pcId) + struct.pack('<Q', pcObj) +
           struct.pack('<Q', gameTid) + struct.pack('<B', typ) +
           struct.pack('<H', 0))
o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
        BASE + r'\analysis\orig_test', 20401, payload)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config', BASE + r'\run', 20301, payload)
print('args', args)
print('orig', o)
print('ours', m)
print('RESULT', 'SAME' if o == m else 'DIFF')
