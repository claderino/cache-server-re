import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'

def stop():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.4)

def run(exe, conf, wd, port, cmd, payload):
    stop()
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(6)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError:
        return 'CONNFAIL'
    b = struct.pack('<H', cmd) + payload
    s.sendall(struct.pack('<H', len(b) + 2) + b)
    s.settimeout(2)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex())
    except Exception:
        return 'NO REPLY'

cmd = int(sys.argv[1], 0)
name = sys.argv[2]
fmt = sys.argv[3]
vals = [int(x, 0) for x in sys.argv[4].split()]
payload = struct.pack('<' + fmt, *vals)
o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
        BASE + r'\analysis\orig_test', 20401, cmd, payload)
m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config', BASE + r'\run', 20301, cmd, payload)
print('case', name, vals)
print('orig', o)
print('ours', m)
print('RESULT', 'SAME' if o == m else 'DIFF')
