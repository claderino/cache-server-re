#!/usr/bin/env python3
"""Differential sweep with a UTF-16 name-bearing payload."""
import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'
CMDS = [7,10,11,12,15,16,19,22,25,28,31,34,37,40,43,46,49,52,55,59,62,
        65,71,74,89,92,95,101,104,107,110,113,116,119,122,125,128,131,134,
        137,140,143,146,149,152,155,158,161,164,167,170,173,176,179,182,185,
        188,191,194,197,203]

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
    time.sleep(5)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
    except OSError:
        return 'CONNFAIL'
    b = struct.pack('<H', cmd) + payload
    s.sendall(struct.pack('<H', len(b) + 2) + b)
    s.settimeout(8)
    try:
        r = s.recv(8192)
        return '%d %s' % (len(r), r.hex()[:180])
    except Exception:
        return 'NO REPLY'

name = 'TestGuild'.encode('utf-16le')
payload = struct.pack('<QQ', 2, 171) + struct.pack('<H', 9) + name + struct.pack('<QQQ', 6, 1, 100)
diffs = []
for cmd in CMDS:
    o = run(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
            BASE + r'\analysis\orig_test', 20401, cmd, payload)
    m = run(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config',
            BASE + r'\run', 20301, cmd, payload)
    if o != m:
        diffs.append(cmd)
        print('cmd %d DIFF\n  orig=%s\n  ours=%s' % (cmd, o, m), flush=True)
print('SWEEP4 DONE; diffs=%d of %d (%s)' % (len(diffs), len(CMDS), diffs))

