$c='C:\serverside_re\cache'
$svr='localhost\SQLEXPRESS'; $db='BlGame01_RE'
function Reset-Pawn {
  sqlcmd -S $svr -E -d $db -Q "IF NOT EXISTS(SELECT 1 FROM dbo.Pawn WHERE PawnOwnerPCID=999998 AND EconomyServiceID=777776) INSERT INTO dbo.Pawn(PawnOwnerPCID,EconomyServiceType,EconomyServiceID,PawnReason,PawnMoneyAmount,FeeMoneyAmount,PawnState,RegistrationTime,LastStateUpdateTime) VALUES(999998,2,777776,4,500,0,1,GETDATE(),GETDATE()) ELSE UPDATE dbo.Pawn SET PawnState=1 WHERE PawnOwnerPCID=999998 AND EconomyServiceID=777776" 2>&1 | Out-Null
}
function Get-PawnState {
  $o = sqlcmd -S $svr -E -d $db -Q "SET NOCOUNT ON; SELECT CAST(PawnState AS INT) FROM dbo.Pawn WHERE PawnOwnerPCID=999998 AND EconomyServiceID=777776" -W -h-1 2>&1
  if ($o -match '^\s*(\d+)\s*$') { $matches[1] } else { 'NONE' }
}
function Get-PawnId {
  $o = sqlcmd -S $svr -E -d $db -Q "SET NOCOUNT ON; SELECT CAST(PawnID AS VARCHAR(30)) FROM dbo.Pawn WHERE PawnOwnerPCID=999998 AND EconomyServiceID=777776" -W -h-1 2>&1
  if ($o -match '^\s*(\d+)\s*$') { $matches[1] } else { '0' }
}
$results=@()
foreach ($variant in @('orig','ours')) {
  if ($variant -eq 'orig') { $exe="$c\analysis\orig\CacheDaemon.exe"; $conf="$c\analysis\orig_test"; $port=20401; $wd="$c\analysis\orig_test" }
  else { $exe="$c\build\CacheDaemon.exe"; $conf="$c\run\config"; $port=20301; $wd="$c\run" }
  Reset-Pawn
  $pawnId = Get-PawnId
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 250
  $null = Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $wd -WindowStyle Hidden -PassThru -RedirectStandardOutput "$wd\stdout.txt" -RedirectStandardError "$wd\stderr.txt"
  Start-Sleep -Seconds 3
  $env:PPORT=[string]$port; $env:PPAWN=[string]$pawnId
  $out=python -c @'
import os,socket,struct
port=int(os.environ['PPORT']); pawn=int(os.environ['PPAWN'])
def frame(c,p):
 b=struct.pack('<H',c)+p
 return struct.pack('<H',len(b)+2)+b
p=struct.pack('<Q',2)+struct.pack('<Q',0)+struct.pack('<Q',pawn)+struct.pack('<Q',999998)+bytes([2])+struct.pack('<Q',777776)
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(40,p)); s.settimeout(3)
 print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
  $state = Get-PawnState
  $results += [pscustomobject]@{Variant=$variant;PawnId=$pawnId;Reply=$out;State=$state}
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$results | Format-Table -AutoSize | Out-File "$c\analysis\cancel_pawn_diff.txt"
$o=$results[0]; $n=$results[1]
if (($o.Reply -eq $n.Reply) -and ($o.State -eq $n.State)) { Write-Output "PASS cancel_pawn orig=$($o.Reply)/state=$($o.State) ours=$($n.Reply)/state=$($n.State)" }
else { Write-Output "FAIL cancel_pawn orig=$($o.Reply)/state=$($o.State) ours=$($n.Reply)/state=$($n.State)" }
sqlcmd -S $svr -E -d $db -Q "DELETE FROM dbo.Pawn WHERE PawnOwnerPCID=999998 AND EconomyServiceID=777776" 2>&1 | Out-Null
