$c='C:\serverside_re\cache'
$outFile="$c\analysis\hello_brute.txt"
"results" | Set-Content $outFile
$widths = @(2,4)
foreach ($w0 in $widths) { foreach ($w1 in $widths) { foreach ($w2 in $widths) { foreach ($w3 in $widths) {
  foreach ($slen in @(6,12)) {
    Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
    Start-Sleep -Milliseconds 200
    $p = Start-Process -FilePath "$c\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text',"--conf=$c\analysis\orig_test") -WorkingDirectory "$c\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "$c\analysis\orig_test\stdout.txt" -RedirectStandardError "$c\analysis\orig_test\stderr.txt"
    Start-Sleep -Seconds 2
    $env:W0=[string]$w0; $env:W1=[string]$w1; $env:W2=[string]$w2; $env:W3=[string]$w3; $env:SLEN=[string]$slen
    $r = python -c @'
import os,socket,struct
w=[int(os.environ[k]) for k in ('W0','W1','W2','W3')]
slen=int(os.environ['SLEN'])
def num(v,n): return v.to_bytes(n,'little')
payload=num(109,w[0])+num(10,w[1])+num(10100,w[2])+num(slen,w[3])+'garena'.encode('utf-16le')
body=struct.pack('<H',1)+payload
frame=struct.pack('<H',len(body)+2)+body
try:
 s=socket.create_connection(('127.0.0.1',20401),2); s.sendall(frame); s.settimeout(2)
 d=s.recv(128); print(d.hex())
except Exception as e: print('ERR')
'@
    $line = "w=$w0,$w1,$w2,$w3 slen=$slen -> $r"
    Add-Content $outFile $line
    if ($r -like '060002*') { Write-Output "SUCCESS $line" }
  }
}}}}
Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "$c\analysis\orig\*" } | Stop-Process -Force
