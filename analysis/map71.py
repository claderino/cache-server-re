import socket, struct, subprocess, sys, time

BASE = r'C:\serverside_re\cache'
payload = bytes(range(1, 49))  # distinct bytes 01..30 hex

def stop():
    subprocess.run(['powershell', '-NoProfile', '-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | "
        "Where-Object { $_.Path -like '" + BASE + r"\*' } | Stop-Process -Force"],
        capture_output=True)
    time.sleep(0.5)

stop()
subprocess.run(['powershell', '-NoProfile', '-Command',
    "Start-Process -FilePath '" + BASE + r"\analysis\orig\CacheDaemon.exe' "
    "-ArgumentList @('--text','--conf=" + BASE + r"\analysis\orig_test') "
    "-WorkingDirectory '" + BASE + r"\analysis\orig_test' -WindowStyle Hidden"], capture_output=True)
time.sleep(8)
s = socket.create_connection(('127.0.0.1', 20401), 3)
b = struct.pack('<H', 71) + payload
s.sendall(struct.pack('<H', len(b) + 2) + b)
s.settimeout(2)
try:
    r = s.recv(8192)
    print('reply', len(r), r.hex())
except Exception:
    print('NO REPLY')
time.sleep(1)
