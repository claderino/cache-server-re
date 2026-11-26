$c='C:\serverside_re\cache'
function Reset-Guild { sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.Guild SET StaffCaptainGradeAuthority=32727,ElderGradeAuthority=6929,GeneralGradeAuthority=2304,LowerGradeAuthority=0 WHERE GuildID=4" 2>&1 | Out-Null }
function Get-Auth { $o=sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "SET NOCOUNT ON; SELECT CAST(StaffCaptainGradeAuthority AS VARCHAR(20))+','+CAST(ElderGradeAuthority AS VARCHAR(20))+','+CAST(GeneralGradeAuthority AS VARCHAR(20))+','+CAST(LowerGradeAuthority AS VARCHAR(20)) FROM dbo.Guild WHERE GuildID=4" -W -h-1 2>&1; if($o -match '^\s*([\d,]+)\s*$'){$matches[1]}else{'NONE'} }
$res=@()
foreach($v in @('orig','ours')){
 if($v -eq 'orig'){$exe="$c\analysis\orig\CacheDaemon.exe";$conf="$c\analysis\orig_test";$port=20401;$wd="$c\analysis\orig_test"}else{$exe="$c\build\CacheDaemon.exe";$conf="$c\run\config";$port=20301;$wd="$c\run"}
 Reset-Guild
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
p=struct.pack('<Q',2)+struct.pack('<Q',4)+struct.pack('<I',1)+struct.pack('<I',2)+struct.pack('<I',3)+struct.pack('<I',4)
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame(134,p)); s.settimeout(3); print(s.recv(256).hex())
except Exception as e: print('ERR')
'@
 $auth=Get-Auth
 $res += [pscustomobject]@{Variant=$v;Reply=$out;Auth=$auth}
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\*" } | Stop-Process -Force
$res | Format-Table -AutoSize | Out-File "$c\analysis\grade_authority_diff.txt"
$o=$res[0];$n=$res[1]
if($o.Reply -eq $n.Reply -and $o.Auth -eq $n.Auth){Write-Output "PASS grade_authority orig=$($o.Reply)/auth=$($o.Auth) ours=$($n.Reply)/auth=$($n.Auth)"}else{Write-Output "FAIL grade_authority orig=$($o.Reply)/auth=$($o.Auth) ours=$($n.Reply)/auth=$($n.Auth)"}
Reset-Guild
