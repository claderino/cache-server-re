$c='C:\serverside_re\cache'
$tests = @(
 @{n='econ'; p='u16(109)+u16(1)+u32(0x7f000001)+u16(10100)+u16(6)+utf16("garena")'},
 @{n='pub';  p='u16(109)+u16(10)+u32(0x7f000001)+u16(10100)+u16(6)+utf16("bogus1")'},
 @{n='port'; p='u16(109)+u16(10)+u32(0x7f000001)+u16(0)+u16(6)+utf16("garena")'}
)
foreach ($t in $tests) {
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 250
  $p=Start-Process -FilePath "$c\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text',"--conf=$c\analysis\orig_test") -WorkingDirectory "$c\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$c\analysis\orig_test\stdout.txt" -RedirectStandardError "$c\analysis\orig_test\stderr.txt"
  Start-Sleep -Seconds 3
  $env:P=$t.p
  $out=python -c @'
import os,socket,struct
p=eval(os.environ['P'],{'u16':lambda v:struct.pack('<H',v),'u32':lambda v:struct.pack('<I',v),'utf16':lambda s:s.encode('utf-16le')})
b=struct.pack('<H',1)+p
try:
 s=socket.create_connection(('127.0.0.1',20401),3); s.sendall(struct.pack('<H',len(b)+2)+b); s.settimeout(2); print(s.recv(64).hex())
except Exception as e: print('ERR')
'@
  Write-Output ("{0}: {1}" -f $t.n,$out)
}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
