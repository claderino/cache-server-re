$ErrorActionPreference = 'SilentlyContinue'
$base = 'C:\serverside_re\cache'
$exe  = "$base\analysis\orig\CacheDaemon.exe"
$conf = "$base\analysis\orig_test"
$port = 20401

function Reset-Product {
  sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildCraftProduct SET ItemDataID=823445,ItemLevel=1,ItemAmount=3,RemainingAmount=0 WHERE CraftID=1" | Out-Null
}
function Capture($name) {
  Get-Process -Name CacheDaemon | Where-Object { $_.Path -like "$base\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 300
  $null = Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $conf -WindowStyle Hidden -PassThru -RedirectStandardOutput "$conf\stdout.txt" -RedirectStandardError "$conf\stderr.txt"
  Start-Sleep -Seconds 6
  python -c "
import socket,struct,sys
def frame(c,p):
 x=struct.pack('<H',c)+p
 return struct.pack('<H',len(x)+2)+x
s=socket.create_connection(('127.0.0.1',$port),2); s.sendall(frame(95,struct.pack('<Q',6))); s.settimeout(3)
r=s.recv(8192); open(r'$base\analysis\$name.txt','w').write(r.hex())
"
}

Reset-Product; Capture 'prod_base'
$baseHex = Get-Content "$base\analysis\prod_base.txt"
foreach ($set in @('ItemDataID=823999','ItemLevel=7','ItemAmount=9','RemainingAmount=5')) {
  Reset-Product
  sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildCraftProduct SET $set WHERE CraftID=1" | Out-Null
  Capture ('prod_' + ($set.Split('=')[0]))
  $h = Get-Content "$base\analysis\prod_$($set.Split('=')[0]).txt"
  $d = @()
  for ($i=0; $i -lt [Math]::Min($baseHex.Length,$h.Length); $i+=2) {
    if ($baseHex.Substring($i,2) -ne $h.Substring($i,2)) { $d += ($i/2) }
  }
  "$set -> diff $($d -join ',')"
}
Reset-Product
Remove-Item "$base\analysis\prod_*.txt"
