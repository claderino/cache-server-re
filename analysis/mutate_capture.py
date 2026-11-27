"""Mutate one DB field, capture cmd 25 reply, diff reassembled streams."""
import socket
import struct
import subprocess
import sys

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def sql(s):
    return subprocess.run(SQL + [s], capture_output=True, text=True).stdout


def capture(tag):
    # restart the original daemon
    subprocess.run(["powershell", "-NoProfile", "-Command",
                    "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
                    "Where-Object { $_.Path -like 'C:\\serverside_re\\cache\\*' } | "
                    "Stop-Process -Force"], capture_output=True)
    subprocess.run(["powershell", "-NoProfile", "-Command",
                    "$null=Start-Process -FilePath 'C:\\serverside_re\\cache\\analysis\\orig\\CacheDaemon.exe' "
                    "-ArgumentList @('--text','--conf=C:\\serverside_re\\cache\\analysis\\orig_test') "
                    "-WorkingDirectory 'C:\\serverside_re\\cache\\analysis\\orig_test' -WindowStyle Hidden "
                    "-PassThru -RedirectStandardOutput 'C:\\serverside_re\\cache\\analysis\\orig_test\\stdout.txt' "
                    "-RedirectStandardError 'C:\\serverside_re\\cache\\analysis\\orig_test\\stderr.txt'; "
                    "Start-Sleep -Seconds 8"], capture_output=True)
    s = socket.create_connection(("127.0.0.1", 20401), 3)
    payload = struct.pack("<H", 25) + struct.pack("<QQQQ", 2, 171, 0, 0)
    s.sendall(struct.pack("<H", len(payload) + 2) + payload)
    s.settimeout(3)
    data = b""
    while True:
        try:
            r = s.recv(65536)
            if not r:
                break
            data += r
        except Exception:
            break
    open("analysis/mut_%s.bin" % tag, "wb").write(data)
    return data


def defrag(blob):
    out = b""
    off = 0
    while off + 2 <= len(blob):
        (length,) = struct.unpack_from("<H", blob, off)
        out += blob[off + 8:off + length]
        off += length
    return out


def diff_runs(a, b):
    runs = []
    i = 0
    while i < min(len(a), len(b)):
        if a[i] == b[i]:
            i += 1
            continue
        start = i
        while i < min(len(a), len(b)) and a[i] != b[i]:
            i += 1
        runs.append((start, i - 1))
    return runs


baseline = capture("base")
mutation = sys.argv[1]
sql(mutation)
mutated = capture("test")
# restore
sql("SET QUOTED_IDENTIFIER ON; UPDATE dbo.WeaponProperty SET durability=85 "
    "WHERE pcid=171 AND depot=2 AND pos=3")
a, b = defrag(baseline), defrag(mutated)
runs = diff_runs(a, b)
print("logical lengths", len(a), len(b), "diff runs", len(runs))
for lo, hi in runs[:20]:
    print("  %d..%d  base=%s  mut=%s" % (lo, hi, a[lo:hi + 1][:24].hex(), b[lo:hi + 1][:24].hex()))
