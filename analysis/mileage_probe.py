import socket, struct, subprocess, sys, time
BASE=r'C:\serverside_re\cache'
def ps(c): subprocess.run(['powershell','-NoProfile','-Command',c],capture_output=True)
def run(cmd,payload,exe,wd,port):
    ps("Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '"+BASE+r"\*' } | Stop-Process -Force")
    time.sleep(0.6)
    ps("Start-Process -FilePath '"+exe+"' -ArgumentList @('--text','--conf="+wd+"') -WorkingDirectory '"+wd+"' -WindowStyle Hidden")
    time.sleep(8)
    s=socket.create_connection(('127.0.0.1',port),3)
    b=struct.pack('<H',cmd)+payload
    s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(4)
    try: r=s.recv(8192); out='%d %s'%(len(r),r.hex())
    except Exception: out='NO REPLY'
    s.close(); time.sleep(0.4)
    logs=[]
    import glob,os,re
    for f in glob.glob(wd+r'\log\cached*.log'):
        for line in open(f,encoding='utf-8',errors='replace'):
            if 'MileageDepositStateToTheDeposit' in line or 'MileageDepositNotify' in line:
                logs.append(re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip()))
    return out,logs
cmd=int(sys.argv[1]); pl=bytes.fromhex(sys.argv[2])
o=run(cmd,pl,BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',20401)
print('ORIG reply',o[0])
for l in o[1]: print('O',l[:260])
