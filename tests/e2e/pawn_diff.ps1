$c='C:\serverside_re\cache'
$svr='localhost\SQLEXPRESS'
$db='BlGame01_RE'
function Set-Pawn($money) {
  sqlcmd -S $svr -E -d $db -Q "IF NOT EXISTS(SELECT 1 FROM dbo.Pawn WHERE PawnOwnerPCID=999999 AND EconomyServiceID=777777) INSERT INTO dbo.Pawn(PawnOwnerPCID,EconomyServiceType,EconomyServiceID,PawnReason,PawnMoneyAmount,FeeMoneyAmount,PawnState,RegistrationTime,LastStateUpdateTime) VALUES(999999,2,777777,4,$money,0,1,GETDATE(),GETDATE()) ELSE UPDATE dbo.Pawn SET PawnMoneyAmount=$money WHERE PawnOwnerPCID=999999 AND EconomyServiceID=777777" 2>&1 | Out-Null
}
function Get-Pawn {
  $o = sqlcmd -S $svr -E -d $db -Q "SET NOCOUNT ON; SELECT PawnMoneyAmount FROM dbo.Pawn WHERE PawnOwnerPCID=999999 AND EconomyServiceID=777777" -W -h-1 2>&1
  if ($o -match '^\s*(\d+)\s*$') { $matches[1] } else { 'NONE' }
}
$results=@()
foreach ($variant in @('orig','ours')) {
  if ($variant -eq 'orig') { $exe="$c\analysis\orig\CacheDaemon.exe"; $conf="$c\analysis\orig_test"; $port=20401; $wd="$c\analysis\orig_test" }
  else { $exe="$c\build\CacheDaemon.exe"; $conf="$c\run\config"; $port=20301; $wd="$c\run" }
  foreach ($case in @(@{n='add_nopawn';cmd=43;pcid=84;svc=4;amt=100;reset=0},
                      @{n='sub_nopawn';cmd=46;pcid=84;svc=4;amt=100;reset=0},
                      @{n='add_ok';cmd=43;pcid=999999;svc=777777;amt=50;reset=1000},
                      @{n='sub_ok';cmd=46;pcid=999999;svc=777777;amt=50;reset=1000})) {
    if ($case.reset -eq 1000) { Set-Pawn 1000 }
    Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
    Start-Sleep -Milliseconds 250
    $null = Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $wd -WindowStyle Hidden -PassThru -RedirectStandardOutput "$wd\stdout.txt" -RedirectStandardError "$wd\stderr.txt"
    Start-Sleep -Seconds 3
    $env:PCMD=[string]$case.cmd; $env:PPC=[string]$case.pcid; $env:PSVC=[string]$case.svc; $env:PAMT=[string]$case.amt; $env:PPORT=[string]$port
    $out=python -c @'
import os,socket,struct
cmd=int(os.environ['PCMD']); pc=int(os.environ['PPC']); svc=int(os.environ['PSVC']); amt=int(os.environ['PAMT']); port=int(os.environ['PPORT'])
def frame(c,p):
 b=struct.pack('<H',c)+p
 return struct.pack('<H',len(b)+2)+b
p=struct.pack('<Q',2)+struct.pack('<Q',pc)+bytes([2])+struct.pack('<Q',svc)+bytes([4])+struct.pack('<Q',amt)
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(cmd,p)); s.settimeout(3)
 print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
    $money = if ($case.reset -eq 1000) { Get-Pawn } else { '-' }
    $results += [pscustomobject]@{Variant=$variant;Case=$case.n;Reply=$out;DBMoney=$money}
  }
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$results | Format-Table -AutoSize | Out-File "$c\analysis\pawn_diff.txt"
$by=@{}
foreach($r in $results){ if(-not $by.ContainsKey($r.Case)){$by[$r.Case]=@{}}; $by[$r.Case][$r.Variant]=@($r.Reply,$r.DBMoney) }
foreach($k in $by.Keys){
 $o=$by[$k]['orig']; $n=$by[$k]['ours']
 $ok=($o[0] -eq $n[0]) -and ($o[1] -eq $n[1])
 Write-Output ("{0} {1} orig={2}/{3} ours={4}/{5}" -f $(if($ok){'PASS'}else{'FAIL'}),$k,$o[0],$o[1],$n[0],$n[1])
}
