$c='C:\serverside_re\cache'
$svr='localhost\SQLEXPRESS'; $db='BlGame01_RE'
function Reset-Bank { sqlcmd -S $svr -E -d $db -Q "UPDATE dbo.GuildBank SET ItemAmount=1000 WHERE GuildID=5 AND ItemDataID=810603 AND ItemLevel=1" 2>&1 | Out-Null }
function Get-Bank { $o=sqlcmd -S $svr -E -d $db -Q "SET NOCOUNT ON; SELECT CAST(ItemAmount AS VARCHAR(30)) FROM dbo.GuildBank WHERE GuildID=5 AND ItemDataID=810603 AND ItemLevel=1" -W -h-1 2>&1; if($o -match '^\s*(\d+)\s*$'){$matches[1]}else{'NONE'} }
$res=@()
foreach($v in @('orig','ours')){
 if($v -eq 'orig'){$exe="$c\analysis\orig\CacheDaemon.exe";$conf="$c\analysis\orig_test";$port=20401;$wd="$c\analysis\orig_test"}else{$exe="$c\build\CacheDaemon.exe";$conf="$c\run\config";$port=20301;$wd="$c\run"}
 Reset-Bank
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
p=struct.pack('<Q',2)+struct.pack('<Q',5)+struct.pack('<I',810603)+struct.pack('<H',1)+struct.pack('<Q',10)+struct.pack('<Q',1000000)
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(143,p)); s.settimeout(3); print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
 $bank=Get-Bank
 $res += [pscustomobject]@{Variant=$v;Reply=$out;Bank=$bank}
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$res | Format-Table -AutoSize | Out-File "$c\analysis\guild_deposit_diff.txt"
$o=$res[0];$n=$res[1]
if($o.Reply -eq $n.Reply -and $o.Bank -eq $n.Bank){Write-Output "PASS guild_deposit orig=$($o.Reply)/bank=$($o.Bank) ours=$($n.Reply)/bank=$($n.Bank)"}else{Write-Output "FAIL guild_deposit orig=$($o.Reply)/bank=$($o.Bank) ours=$($n.Reply)/bank=$($n.Bank)"}
Reset-Bank

