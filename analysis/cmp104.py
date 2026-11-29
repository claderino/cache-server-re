import struct, socket, subprocess, sys, time
exec(open('analysis/probe104.py').read().split('# minimal valid')[0])

def restore():
    subprocess.run(['powershell','-NoProfile','-Command',
        "Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like '" + BASE + r"\\*' } | Stop-Process -Force"],capture_output=True)
    time.sleep(0.5)
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","master","-I","-h","-1","-W","-Q",
        "RESTORE DATABASE BlGame01_RE FROM DISK='C:\\serverside_re\\cache\\analysis\\db\\BlGame01.bak' WITH REPLACE"],capture_output=True)
    subprocess.run(["sqlcmd","-S","localhost\\SQLEXPRESS","-E","-d","BlGame01_RE","-I","-h","-1","-W","-i",
        "C:\\serverside_re\\cache\\tests\\e2e\\seed_test_data.sql"],capture_output=True)

def wstr(s): return struct.pack('<H',len(s))+s.encode('utf-16le')
tail = struct.pack('<B H Q', 1, 1, 6) + wstr('') + struct.pack('<QQQ', 100,200,300) + struct.pack('<H',1) + struct.pack('<B',1) + struct.pack('<Q',6) + wstr('') + wstr('')
payload = struct.pack('<Q',6) + bytes([1,1]) + struct.pack('<H',1) + struct.pack('<6i',100,200,300,400,500,600) + bytes([0]) + tail
restore(); a=run(BASE+r'\analysis\orig\CacheDaemon.exe',BASE+r'\analysis\orig_test',BASE+r'\analysis\orig_test',20401,payload)
ba=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',
    'SET NOCOUNT ON; SELECT * FROM dbo.SeasonContentsGuildCombatRecord'],capture_output=True,text=True).stdout.strip()
restore(); b=run(BASE+r'\build\CacheDaemon.exe',BASE+r'\run\config',BASE+r'\run',20301,payload)
bb=subprocess.run(['sqlcmd','-S','localhost\\SQLEXPRESS','-E','-d','BlGame01_RE','-I','-h','-1','-W','-Q',
    'SET NOCOUNT ON; SELECT * FROM dbo.SeasonContentsGuildCombatRecord'],capture_output=True,text=True).stdout.strip()
print('orig',a)
print('ours',b)
print('db orig',ba)
print('db ours',bb)
print('RESULT', 'SAME' if (a==b and ba==bb) else 'DIFF')
