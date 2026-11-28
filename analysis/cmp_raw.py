import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'
cmd = int(sys.argv[1], 0)
payload = bytes.fromhex(sys.argv[2])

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
    # Do NOT poll by connecting: the daemon serves exactly one connection and
    # closes its listener after that, so a probe connection would consume it.
    time.sleep(8)
    return True

def probe(port):
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError as e:
        return 'CONNFAIL'
    b = struct.pack('<H', cmd) + payload
    s.sendall(struct.pack('<H', len(b) + 2) + b)
    s.settimeout(2)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex())
    except Exception:
        return 'NO REPLY'

def run(exe, conf, wd, port):
    stop()
    if not start(exe, conf, wd, port):
        return 'STARTFAIL'
    return probe(port)

o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
        BASE + r'\analysis\orig_test', 20401)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config', BASE + r'\run', 20301)
print('cmd', cmd, 'payload', payload.hex())
print('orig', o)
print('ours', m)
print('RESULT', 'SAME' if o == m else 'DIFF')
