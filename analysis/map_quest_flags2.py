#!/usr/bin/env python3
"""Flip one QuestProperty bit and locate changed bytes in the cmd25 logical stream."""
import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]

def sql(s):
    r = subprocess.run(SQL + [s], capture_output=True, text=True, timeout=30)
    return r.stdout.strip()

def stop_daemons():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like 'C:\\serverside_re\\cache\\*' } | Stop-Process -Force"],
        capture_output=True, timeout=30)
    time.sleep(0.5)

def start_orig():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "$null=Start-Process -FilePath '" + BASE + r"\analysis\orig\CacheDaemon.exe' "
        "-ArgumentList @('--text','--conf=" + BASE + r"\analysis\orig_test') "
        "-WorkingDirectory '" + BASE + r"\analysis\orig_test' -WindowStyle Hidden"],
        capture_output=True, timeout=30)
    time.sleep(8)

def recv_exact(s, n):
    buf = b''
    while len(buf) < n:
        chunk = s.recv(n - len(buf))
        if not chunk: break
        buf += chunk
    return buf

def capture():
    stop_daemons()
    start_orig()
    s = socket.create_connection(("127.0.0.1", 20401), 3)
    s.settimeout(3)
    payload = struct.pack("<H", 25) + struct.pack("<QQQQ", 2, 171, 0, 0)
    s.sendall(struct.pack("<H", len(payload) + 2) + payload)
    logical = b''
    for _ in range(5):
        hdr = recv_exact(s, 2)
        if len(hdr) < 2: break
        (n,) = struct.unpack('<H', hdr)
        if n < 8 or n > 20000: break
        frame = recv_exact(s, n - 2)
        logical += frame[6:]
    s.close()
    return logical

def diffs(a, b):
    runs, i = [], 0
    while i < min(len(a), len(b)):
        if a[i] == b[i]: i += 1; continue
        st = i
        while i < min(len(a), len(b)) and a[i] != b[i]: i += 1
        runs.append((st, i - 1))
    return runs

col, data_id, newval = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
where = "pcid=171 AND data_id=%d" % data_id
old = sql("SET NOCOUNT ON; SELECT %s FROM dbo.QuestProperty WHERE %s" % (col, where))
print('baseline capture...', flush=True)
base = capture()
print('captured', len(base), flush=True)
sql("SET NOCOUNT ON; UPDATE dbo.QuestProperty SET %s=%d WHERE %s" % (col, newval, where))
try:
    print('mutated capture...', flush=True)
    mut = capture()
    runs = diffs(base, mut)
    print('lengths', len(base), len(mut), 'diff runs', len(runs), flush=True)
    for lo, hi in runs[:30]:
        print('  %d..%d base=%s mut=%s' % (lo, hi, base[lo:hi+1][:16].hex(), mut[lo:hi+1][:16].hex()), flush=True)
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.QuestProperty SET %s=%s WHERE %s" % (col, old, where))
    print('restored to', old, flush=True)
