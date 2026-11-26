$c='C:\serverside_re\cache'
$tests = @(
 @{n='len_excl_chars'; expr='u16(109)+u32(10)+u16(10100)+u16(6)+utf16("garena")'; off=0},
 @{n='len_excl_bytes'; expr='u16(109)+u32(10)+u16(10100)+u16(12)+utf16("garena")'; off=0},
 @{n='len_excl_nopub'; expr='u16(109)+u32(10)+u16(10100)'; off=0},
 @{n='len_plus2_chars'; expr='u16(109)+u32(10)+u16(10100)+u16(6)+utf16("garena")'; off=4}
)
foreach ($t in $tests) {
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 300
  $p = Start-Process -FilePath "$c\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text',"--conf=$c\analysis\orig_test") -WorkingDirectory "$c\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$c\analysis\orig_test\stdout.txt" -RedirectStandardError "$c\analysis\orig_test\stderr.txt"
  Start-Sleep -Seconds 3
  $env:PROBE_EXPR=$t.expr; $env:PROBE_OFF=[string]$t.off
  $out = python -c @'
import os,socket,struct
expr=os.environ['PROBE_EXPR']; off=int(os.environ['PROBE_OFF'])
def u16(v): return struct.pack('<H',v)
def u32(v): return struct.pack('<I',v)
def utf16(s): return s.encode('utf-16le')
p=eval(expr, {'u16':u16,'u32':u32,'utf16':utf16})
body=struct.pack('<H',1)+p
frame=struct.pack('<H',len(body)+off)+body
try:
 s=socket.create_connection(('127.0.0.1',20401),3); s.sendall(frame); s.settimeout(3)
 d=s.recv(128); print('REPLY',d.hex())
except Exception as e: print('ERR',e)
'@
  Write-Output ("{0}: {1}" -f $t.n, ($out -join ' '))
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
