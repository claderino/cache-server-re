$keys=@(0,4,5,6,7,18446744073709551615)
foreach($k in $keys){
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "C:\serverside_re\cache\*" } | Stop-Process -Force
  $null=Start-Process -FilePath "C:\serverside_re\cache\analysis\orig\CacheDaemon.exe" -ArgumentList @('--text','--conf=C:\serverside_re\cache\analysis\orig_test') -WorkingDirectory "C:\serverside_re\cache\analysis\orig_test" -WindowStyle Hidden -PassThru -RedirectStandardOutput "C:\serverside_re\cache\analysis\orig_test\stdout.txt" -RedirectStandardError "C:\serverside_re\cache\analysis\orig_test\stderr.txt"
  Start-Sleep -Seconds 7
  $o = python tests\e2e\guildlist_one.py 20401 $k
  Get-Process -Name CacheDaemon -ErrorAction SilentlyContinue | Where-Object { $_.Path -like "C:\serverside_re\cache\*" } | Stop-Process -Force
  $null=Start-Process -FilePath "C:\serverside_re\cache\build\CacheDaemon.exe" -ArgumentList @('--text','--conf=C:\serverside_re\cache\run\config') -WorkingDirectory "C:\serverside_re\cache\run" -WindowStyle Hidden -PassThru -RedirectStandardOutput "C:\serverside_re\cache\run\stdout.txt" -RedirectStandardError "C:\serverside_re\cache\run\stderr.txt"
  Start-Sleep -Seconds 7
  $m = python tests\e2e\guildlist_one.py 20301 $k
  if($o -eq $m){ Write-Output "key=$k SAME len=$($o.Length/2)" } else { Write-Output "key=$k DIFF`n orig=$o`n ours=$m" }
}
