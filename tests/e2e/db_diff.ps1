$c='C:\serverside_re\cache'
$tests = @(
 @{n='builder_ok';    cmd=34; pid=161},
 @{n='builder_bad';   cmd=34; pid=999999},
 @{n='postcount_0';   cmd=59; pid=0},
 @{n='postcount_161'; cmd=59; pid=161},
 @{n='postcap_161';   cmd=52; pid=161}
)
$results = @()
foreach ($variant in @('orig','ours')) {
  if ($variant -eq 'orig') { $exe="$c\analysis\orig\CacheDaemon.exe"; $conf="$c\analysis\orig_test"; $port=20401; $wd="$c\analysis\orig_test" }
  else { $exe="$c\build\CacheDaemon.exe"; $conf="$c\run\config"; $port=20301; $wd="$c\run" }
  foreach ($t in $tests) {
    Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
    Start-Sleep -Milliseconds 250
    $null = Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $wd -WindowStyle Hidden -PassThru -RedirectStandardOutput "$wd\stdout.txt" -RedirectStandardError "$wd\stderr.txt"
    Start-Sleep -Seconds 3
    $env:PCMD=[string]$t.cmd; $env:PPID=[string]$t.pid; $env:PPORT=[string]$port
    $out=python -c @'
import os,socket,struct
cmd=int(os.environ['PCMD']); pid=int(os.environ['PPID']); port=int(os.environ['PPORT'])
def frame(c,p):
 b=struct.pack('<H',c)+p
 return struct.pack('<H',len(b)+2)+b
try:
 s=socket.create_connection(('127.0.0.1',port),3)
 s.sendall(frame(cmd,struct.pack('<Q',2)+struct.pack('<Q',pid))); s.settimeout(3)
 print(s.recv(512).hex())
except Exception as e: print('ERR')
'@
    $results += [pscustomobject]@{Variant=$variant; Test=$t.n; Reply=$out}
  }
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$results | Format-Table -AutoSize | Out-File "$c\analysis\db_diff.txt"
$byTest = @{}
foreach ($r in $results) { if (-not $byTest.ContainsKey($r.Test)) { $byTest[$r.Test]=@{} }; $byTest[$r.Test][$r.Variant]=$r.Reply }
foreach ($k in $byTest.Keys) {
  $match = ($byTest[$k]['orig'] -eq $byTest[$k]['ours'])
  Write-Output ("{0} {1} orig={2} ours={3}" -f $(if($match){'PASS'}else{'FAIL'}),$k,$byTest[$k]['orig'],$byTest[$k]['ours'])
}
