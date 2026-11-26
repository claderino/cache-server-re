$c='C:\serverside_re\cache'
function Reset-Grade { sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildMember SET Grade=1 WHERE GuildID=4 AND PCID=86" 2>&1 | Out-Null }
function Get-Grade { $o=sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "SET NOCOUNT ON; SELECT CAST(Grade AS VARCHAR(10)) FROM dbo.GuildMember WHERE GuildID=4 AND PCID=86" -W -h-1 2>&1; if($o -match '^\s*(\d+)\s*$'){$matches[1]}else{'NONE'} }
$res=@()
foreach($v in @('orig','ours')){
 if($v -eq 'orig'){$exe="$c\analysis\orig\CacheDaemon.exe";$conf="$c\analysis\orig_test";$port=20401;$wd="$c\analysis\orig_test"}else{$exe="$c\build\CacheDaemon.exe";$conf="$c\run\config";$port=20301;$wd="$c\run"}
 Reset-Grade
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
p=struct.pack('<Q',2)+struct.pack('<Q',4)+struct.pack('<Q',86)+bytes([5])
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(137,p)); s.settimeout(3); print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
 $g=Get-Grade
 $res += [pscustomobject]@{Variant=$v;Reply=$out;Grade=$g}
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$res | Format-Table -AutoSize | Out-File "$c\analysis\member_grade_diff.txt"
$o=$res[0];$n=$res[1]
if($o.Reply -eq $n.Reply -and $o.Grade -eq $n.Grade){Write-Output "PASS member_grade orig=$($o.Reply)/grade=$($o.Grade) ours=$($n.Reply)/grade=$($n.Grade)"}else{Write-Output "FAIL member_grade orig=$($o.Reply)/grade=$($o.Grade) ours=$($n.Reply)/grade=$($n.Grade)"}
Reset-Grade


