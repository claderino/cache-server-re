$ErrorActionPreference = 'SilentlyContinue'
$base = 'C:\serverside_re\cache'
$exe  = "$base\analysis\orig\CacheDaemon.exe"
$conf = "$base\analysis\orig_test"
$wd   = $conf
$port = 20401

function Reset-Craft {
  sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildCraft SET RecipeID=129,CraftScale=1,ContractType=1,ContractorPCID=165,DesignatedRecipient=0,CraftState=4,CraftStartTime='2023-05-26 19:00:14.510',CraftEndTime='2023-05-26 10:00:14.510',LastStateUpdateTime='2026-11-26 16:28:35.637' WHERE GuildID=6" | Out-Null
}

function Capture-Frame($name) {
  Get-Process -Name CacheDaemon | Where-Object { $_.Path -like "$base\*" } | Stop-Process -Force
  Start-Sleep -Milliseconds 300
  $null = Start-Process -FilePath $exe -ArgumentList @('--text',"--conf=$conf") -WorkingDirectory $wd -WindowStyle Hidden -PassThru -RedirectStandardOutput "$wd\stdout.txt" -RedirectStandardError "$wd\stderr.txt"
  Start-Sleep -Seconds 6
  python "$base\tests\e2e\craft_field_probe.py" $port "$base\analysis\$name.txt"
}

Reset-Craft
Capture-Frame 'craft_base'

$changes = @(
  @{col='RecipeID';            val='777'},
  @{col='CraftScale';          val='7'},
  @{col='ContractType';        val='8'},
  @{col='ContractorPCID';      val='999'},
  @{col='DesignatedRecipient'; val='9'},
  @{col='CraftState';          val='10'},
  @{col='RecipientPCID';       val='888'},
  @{col='CraftStartTime';      val="'2020-01-02 03:04:05.000'"},
  @{col='CraftEndTime';        val="'2020-02-03 04:05:06.000'"},
  @{col='LastStateUpdateTime'; val="'2020-03-04 05:06:07.000'"}
)

foreach ($c in $changes) {
  Reset-Craft
  sqlcmd -S localhost\SQLEXPRESS -E -d BlGame01_RE -Q "UPDATE dbo.GuildCraft SET $($c.col)=$($c.val) WHERE GuildID=6" | Out-Null
  Capture-Frame ('craft_' + $c.col)
}

$baseHex = Get-Content "$base\analysis\craft_base.txt"
Write-Output "base length $($baseHex.Length / 2) bytes"
foreach ($c in $changes) {
  $h = Get-Content "$base\analysis\craft_$($c.col).txt"
  $diffs = @()
  for ($i = 0; $i -lt [Math]::Min($baseHex.Length, $h.Length); $i += 2) {
    if ($baseHex.Substring($i,2) -ne $h.Substring($i,2)) { $diffs += ($i / 2) }
  }
  Write-Output ("{0,-22} len={1,4} diffbytes={2}" -f $c.col, ($h.Length/2), ($diffs -join ','))
}
Reset-Craft
