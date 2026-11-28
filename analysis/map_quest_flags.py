#!/usr/bin/env python3
"""Flip one QuestProperty mission_completion bit and locate changed wire offsets."""
import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'
SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]

def sql(s):
    r = subprocess.run(SQL + [s], capture_output=True, text=True)
    if r.returncode: print('SQLERR', r.stderr.strip()[:200])
    return r.stdout

def capture():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like 'C:\\serverside_re\\cache\\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.4)
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "$null=Start-Process -FilePath '" + BASE + r"\analysis\orig\CacheDaemon.exe' "
        "-ArgumentList @('--text','--conf=" + BASE + r"\analysis\orig_test') "
        "-WorkingDirectory '" + BASE + r"\analysis\orig_test' -WindowStyle Hidden "
        "-PassThru -RedirectStandardOutput '" + BASE + r"\analysis\orig_test\stdout.txt' "
        "-RedirectStandardError '" + BASE + r"\analysis\orig_test\stderr.txt'"],
        capture_output=True)
    time.sleep(8)
    s = socket.create_connection(("127.0.0.1", 20401), 3)
    payload = struct.pack("<H", 25) + struct.pack("<QQQQ", 2, 171, 0, 0)
    s.sendall(struct.pack("<H", len(payload) + 2) + payload)
    s.settimeout(3)
    data = b""
    while True:
        try:
            r = s.recv(65536)
            if not r: break
            data += r
        except Exception: break
    out = b""; off = 0
    while off + 2 <= len(data):
        (length,) = struct.unpack_from("<H", data, off)
        if length < 8 or off + length > len(data): break
        out += data[off + 8:off + length]
        off += length
    return out

def diffs(a, b):
    runs = []
    i = 0
    while i < min(len(a), len(b)):
        if a[i] == b[i]: i += 1; continue
        st = i
        while i < min(len(a), len(b)) and a[i] != b[i]: i += 1
        runs.append((st, i - 1))
    return runs

col = sys.argv[1]
data_id = int(sys.argv[2])
newval = int(sys.argv[3])
old = sql("SET NOCOUNT ON; SELECT %s FROM dbo.QuestProperty WHERE pcid=171 AND data_id=%d" % (col, data_id)).strip()
print('column', col, 'data_id', data_id, 'old', old, 'new', newval)
base = capture()
sql("SET NOCOUNT ON; UPDATE dbo.QuestProperty SET %s=%d WHERE pcid=171 AND data_id=%d" % (col, newval, data_id))
try:
    mut = capture()
    runs = diffs(base, mut)
    print('logical lengths', len(base), len(mut), 'diff runs', len(runs))
    for lo, hi in runs[:30]:
        print('  %d..%d base=%s mut=%s' % (lo, hi, base[lo:hi+1][:16].hex(), mut[lo:hi+1][:16].hex()))
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.QuestProperty SET %s=%s WHERE pcid=171 AND data_id=%d" % (col, old, data_id))
print('restored')
