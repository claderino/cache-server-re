#!/usr/bin/env python3
"""Differential sweep with structured payloads: h(tid=2), q,q,q,q fields."""
import subprocess, socket, struct, sys, time

BASE = r'C:\serverside_re\cache'
CMDS = [7, 12, 19, 31, 43, 52, 65, 89, 92, 95, 113, 146]

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

def probe(exe, conf, wd, port, cmd):
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE.replace('\\', '\\\\') + r"\*' } | "
        "Stop-Process -Force"], capture_output=True)
    time.sleep(0.3)
    subprocess.Popen([exe, '--text', f'--conf={conf}'], cwd=wd,
                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(7)
    try:
        s = socket.create_connection(('127.0.0.1', port), 2)
        s.sendall(frame(cmd, struct.pack('<QQQQ', 2, 6, 171, 1)))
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

same, diffs = 0, []
for cmd in CMDS:
    o = probe(BASE + r'\analysis\orig\CacheDaemon.exe', BASE + r'\analysis\orig_test',
              BASE + r'\analysis\orig_test', 20401, cmd)
    m = probe(BASE + r'\build\CacheDaemon.exe', BASE + r'\run\config',
              BASE + r'\run', 20301, cmd)
    if o == m:
        same += 1
    else:
        diffs.append(cmd)
        print(f'DIFF {cmd}: orig={o[:100]} ours={m[:100]}', flush=True)

print(f'STRUCTURED SWEEP: {same}/{len(CMDS)} same, {len(diffs)} differ')
