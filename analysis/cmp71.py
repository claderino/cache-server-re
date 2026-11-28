import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'

def stop():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.5)

def start(exe, conf, wd, port):
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    for _ in range(60):
        try:
            s = socket.create_connection(('127.0.0.1', port), 0.4)
            s.close()
            return True
        except OSError:
            time.sleep(0.25)
    return False

def probe(port, payload):
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError as e:
        return 'CONNFAIL ' + str(e)
    s.sendall(struct.pack('<H', len(payload) + 2) + payload)
    s.settimeout(2)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex())
    except Exception:
        return 'NO REPLY'

def run(exe, conf, wd, port, payload):
    stop()
    if not start(exe, conf, wd, port):
        return 'STARTFAIL'
    return probe(port, payload)

vals = sys.argv[1].split()
tid, postKind, pcId, postId, itemId, result = (int(x, 0) for x in vals)
payload = struct.pack('<HQQQQQQ', 71, tid, postKind, pcId, postId, itemId, result)
o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
        BASE + r'\analysis\orig_test', 20401, payload)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config',
        BASE + r'\run', 20301, payload)
print('case', vals)
print('orig', o)
print('ours', m)
print('RESULT', 'SAME' if o == m else 'DIFF')
