#!/usr/bin/env python3
"""Compare normalized handler log lines for one probe between orig and ours."""
import socket, struct, subprocess, sys, time, re, glob, os
BASE = r'C:\serverside_re\cache'
cmd = int(sys.argv[1], 0)
payload = bytes.fromhex(sys.argv[2])
needle = sys.argv[3]

def run(exe, conf, wd, port, tag):
    for f in glob.glob(wd + r'\log\cached*.log'):
        os.remove(f)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf + "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"],capture_output=True)
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    b=struct.pack('<H',cmd)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(3)
    try: s.recv(8192)
    except Exception: pass
    s.close()
    time.sleep(0.5)
    lines=[]
    for f in glob.glob(wd + r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if needle in line:
                line=re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip())
                lines.append(line)
    return lines

a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,'orig')
b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,'ours')
print('orig lines',len(a),'ours',len(b))
for x in a: print('O',x[:220])
for x in b: print('R',x[:220])
print('SAME' if a==b else 'DIFF')
