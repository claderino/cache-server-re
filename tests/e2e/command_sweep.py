#!/usr/bin/env python3
"""Compare original vs reconstruction replies for a set of commands with a generic payload.

Starts a fresh daemon per probe because the original closes its listener after
one connection. Reports commands where the two binaries differ.
"""
import subprocess, socket, struct, sys, time

BASE = r'C:\serverside_re\cache'
CMDS = [1, 2, 3, 4, 7, 10, 11, 12, 15, 16, 19, 22, 25, 28, 31, 34, 40, 43, 46, 49,
        52, 55, 59, 62, 65, 68, 74, 77, 80, 83, 86, 89, 92, 95, 98, 101, 104, 107,
        110, 113, 116, 119, 125, 131, 134, 137, 140, 146, 152, 161, 164, 170, 173,
        176, 179, 182, 185, 188, 191, 194, 197, 200]

def frame(c, p=b''):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

def recv_raw(sock, timeout=1.5):
    sock.settimeout(timeout)
    try:
        head = sock.recv(2)
        if len(head) < 2: return None
        total = struct.unpack('<H', head)[0]
        data = b''
        while len(data) < total - 2:
            c = sock.recv(total - 2 - len(data))
            if not c: return None
            data += c
        return (head + data).hex()
    except Exception:
        return None

def probe(exe, conf, wd, cmd, port):
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.3)
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf +
        "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"], capture_output=True)
    time.sleep(7)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
        s.sendall(frame(cmd))
        return recv_raw(s)
    except Exception:
        return 'ERR'

orig_exe = BASE + r'\analysis\orig\CacheDaemon.exe'
orig_conf = BASE + r'\analysis\orig_test'
our_exe = BASE + r'\build\CacheDaemon.exe'
our_conf = BASE + r'\run\config'

diffs = []
same = 0
for cmd in CMDS:
    o = probe(orig_exe, orig_conf, orig_conf, cmd, 20401)
    m = probe(our_exe, our_conf, BASE + r'\run', cmd, 20301)
    if o == m:
        same += 1
    else:
        diffs.append((cmd, o, m))
        print(f'DIFF cmd {cmd}: orig={o} ours={m}')

print(f'SWEEP: {same}/{len(CMDS)} same, {len(diffs)} differ')
