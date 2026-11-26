$c='C:\serverside_re\cache'
$cands = @(
 @{n='chars6';   p='u16(109)+u32(10)+u16(10100)+u16(6)+utf16("garena")'},
 @{n='bytes12';  p='u16(109)+u32(10)+u16(10100)+u16(12)+utf16("garena")'},
 @{n='econ_u16'; p='u16(109)+u16(10)+u16(10100)+u16(6)+utf16("garena")'},
 @{n='port_u32'; p='u16(109)+u32(10)+u32(10100)+u16(6)+utf16("garena")'},
 @{n='game_u32'; p='u32(109)+u32(10)+u16(10100)+u16(6)+utf16("garena")'},
 @{n='empty_s';  p='u16(109)+u32(10)+u16(10100)+u16(0)'},
 @{n='ascii6';   p='u16(109)+u32(10)+u16(10100)+u16(6)+ascii("garena")'},
 @{n='nopub';    p='u16(109)+u32(10)+u16(10100)'},
 @{n='onlyh';    p='u16(109)'}
)
foreach ($cand in $cands) {
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 300
  $p = Start-Process -FilePath "$c\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text',"--conf=$c\analysis\orig_test") -WorkingDirectory "$c\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$c\analysis\orig_test\stdout.txt" -RedirectStandardError "$c\analysis\orig_test\stderr.txt"
  Start-Sleep -Seconds 3
  $env:PROBE_EXPR=$cand.p
  $env:PROBE_PORT='20401'
  $out = python -c @'
import os,socket,struct
expr=os.environ['PROBE_EXPR']; port=int(os.environ['PROBE_PORT'])
def u16(v): return struct.pack('<H',v)
def u32(v): return struct.pack('<I',v)
def utf16(s): return s.encode('utf-16le')
def ascii_(s): return s.encode('ascii')
p=eval(expr, {'u16':u16,'u32':u32,'utf16':utf16,'ascii':ascii_})
body=struct.pack('<H',1)+p
frame=struct.pack('<H',len(body)+2)+body
try:
 s=socket.create_connection(('127.0.0.1',port),3); s.sendall(frame); s.settimeout(3)
 d=s.recv(128); print('REPLY',d.hex())
except Exception as e: print('ERR',e)
'@
  Write-Output ("{0}: {1}" -f $cand.n, ($out -join ' '))
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
