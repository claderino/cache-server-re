#!/usr/bin/env python3
"""Batch log-parity check for a set of commands."""
import socket, struct, subprocess, sys, time, re, glob, os
BASE = r'C:\serverside_re\cache'
payload = bytes.fromhex(sys.argv[2]) if len(sys.argv) > 2 else struct.pack('<QQQQ', 2, 6, 171, 100)

def run(exe, conf, wd, port, cmd):
    for f in glob.glob(wd + r'\log\cached*.log'):
        os.remove(f)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.4)
    subprocess.run(['powershell','-NoProfile','-Command',
        "Start-Process -FilePath '" + exe + "' -ArgumentList @('--text','--conf=" + conf + "') -WorkingDirectory '" + wd + "' -WindowStyle Hidden"],capture_output=True)
    time.sleep(6)
    s=socket.create_connection(('127.0.0.1',port),3)
    b=struct.pack('<H',cmd)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(3)
    try: s.recv(8192)
    except Exception: pass
    s.close(); time.sleep(0.3)
    lines=[]
    for f in glob.glob(wd + r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'HandleCacheGame' in line or 'Job context' in line or '[job context]' in line:
                line=re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip())
                lines.append(line)
    return lines

cmds = [int(x) for x in sys.argv[1].split()]
for cmd in cmds:
    try:
        a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,cmd)
        b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,cmd)
    except Exception as e:
        print(cmd,'ERR',type(e).__name__,flush=True); continue
    same = a==b
    print('cmd %d %s orig=%d ours=%d'%(cmd,'SAME' if same else 'DIFF',len(a),len(b)),flush=True)
    if not same:
        sa=set(a); sb=set(b)
        for x in list(sa-sb)[:4]: print('  O-only',x[:200],flush=True)
        for x in list(sb-sa)[:4]: print('  R-only',x[:200],flush=True)
