#!/usr/bin/env python3
"""Compare orig vs ours for a set of commands with given payloads."""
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
        return '%d %s' % (len(r), r.hex()[:160])
    except Exception:
        return 'NO REPLY'

payloads = {
    'empty': b'',
    'q': struct.pack('<QQQQ', 2, 6, 171, 100),
}
cmds = [int(x) for x in sys.argv[1].split()]
for cmd in cmds:
    for name, pl in payloads.items():
        o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
                BASE + r'\analysis\orig_test', 20401, cmd, pl)
        m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config',
                BASE + r'\run', 20301, cmd, pl)
        print('cmd %-3d %-5s %s' % (cmd, name, 'SAME' if o == m else 'DIFF'), flush=True)
        if o != m:
            print('  orig=%s\n  ours=%s' % (o, m), flush=True)
