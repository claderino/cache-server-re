$c='C:\serverside_re\cache'
function Reset-Craft { sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildCraft SET CraftState=3 WHERE CraftID=1" 2>&1 | Out-Null }
function Get-State { $o=sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "SET NOCOUNT ON; SELECT CAST(CraftState AS VARCHAR(10)) FROM dbo.GuildCraft WHERE CraftID=1" -W -h-1 2>&1; if($o -match '^\s*(\d+)\s*$'){$matches[1]}else{'NONE'} }
$res=@()
foreach($v in @('orig','ours')){
 if($v -eq 'orig'){$exe="$c\analysis\orig\CacheDaemon.exe";$conf="$c\analysis\orig_test";$port=20401;$wd="$c\analysis\orig_test"}else{$exe="$c\build\CacheDaemon.exe";$conf="$c\run\config";$port=20301;$wd="$c\run"}
 Reset-Craft
 Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
 Start-Sleep -Milliseconds 250
 $null=Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $wd -WindowStyle Hidden -PassThru -RedirectStandardOutput "$wd\stdout.txt" -RedirectStandardError "$wd\stderr.txt"
 Start-Sleep -Seconds 3
 $env:P=$port
 $out=python -c @'
import os,socket,struct
port=int(os.environ['P'])
def frame(c,p):
 b=struct.pack('<H',c)+p
 return struct.pack('<H',len(b)+2)+b
p=struct.pack('<Q',2)+struct.pack('<Q',1)+struct.pack('<Q',6)
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(164,p)); s.settimeout(3); print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
 $st=Get-State
 $res += [pscustomobject]@{Variant=$v;Reply=$out;State=$st}
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$res | Format-Table -AutoSize | Out-File "$c\analysis\finish_craft_diff.txt"
$o=$res[0];$n=$res[1]
if($o.Reply -eq $n.Reply -and $o.State -eq $n.State){Write-Output "PASS finish_craft orig=$($o.Reply)/state=$($o.State) ours=$($n.Reply)/state=$($n.State)"}else{Write-Output "FAIL finish_craft orig=$($o.Reply)/state=$($o.State) ours=$($n.Reply)/state=$($n.State)"}
