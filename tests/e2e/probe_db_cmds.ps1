$c='C:\serverside_re\cache'
$tests = @(
 @{n='builder_ok';    cmd=34; pid=161},
 @{n='builder_bad';   cmd=34; pid=999999},
 @{n='postcount_0';   cmd=59; pid=0},
 @{n='postcount_161'; cmd=59; pid=161},
 @{n='charinfo_161';  cmd=31; pid=161},
 @{n='postcap_161';   cmd=52; pid=161}
)
foreach ($t in $tests) {
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 250
  $p=Start-Process -FilePath "$c\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text',"--conf=$c\analysis\orig_test") -WorkingDirectory "$c\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$c\analysis\orig_test\stdout.txt" -RedirectStandardError "$c\analysis\orig_test\stderr.txt"
  Start-Sleep -Seconds 3
  $env:PCMD=[string]$t.cmd; $env:PPID=[string]$t.pid
  $out=python -c @'
import os,socket,struct
cmd=int(os.environ['PCMD']); pid=int(os.environ['PPID'])
def frame(c,p):
 b=struct.pack('<H',c)+p
 return struct.pack('<H',len(b)+2)+b
p=struct.pack('<Q',2)+struct.pack('<Q',pid)
try:
 s=socket.create_connection(('127.0.0.1',20401),3); s.sendall(frame(cmd,p)); s.settimeout(3)
 print(s.recv(512).hex())
except Exception as e: print('ERR')
'@
  Write-Output ("{0}: {1}" -f $t.n,$out)
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
