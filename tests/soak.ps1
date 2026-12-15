param([Parameter(Mandatory)][string]$Exe,
      [ValidateRange(1,720)][int]$Hours=168,
      [string]$Output="soak-$(Get-Date -Format yyyyMMdd-HHmmss).csv")
$ErrorActionPreference='Stop'
if(Test-Path -LiteralPath $Output){throw 'Choose an unused output path'}
$process=Start-Process -FilePath (Resolve-Path -LiteralPath $Exe).Path -ArgumentList '--desktop-ui' -PassThru
$elapsed=[Diagnostics.Stopwatch]::StartNew()
$limit=[TimeSpan]::FromHours($Hours)
try {
  do {
    if($process.WaitForExit(10000)){throw "Early exit, code $($process.ExitCode)"}
    $process.Refresh()
    [pscustomobject]@{
      UTC=[DateTime]::UtcNow.ToString('o')
      Seconds=$elapsed.Elapsed.TotalSeconds
      WorkingSet=$process.WorkingSet64
      PrivateBytes=$process.PrivateMemorySize64
      Handles=$process.HandleCount
      CpuSeconds=$process.TotalProcessorTime.TotalSeconds
      Threads=$process.Threads.Count
      Responding=$process.Responding
    } | Export-Csv -LiteralPath $Output -Append -NoTypeInformation
  } while($elapsed.Elapsed -lt $limit)
} finally {
  if(!$process.HasExited){
    Start-Process -FilePath $Exe -ArgumentList '--quit' -Wait
    if(!$process.WaitForExit(15000)){throw 'Shutdown timed out'}
  }
}
if($process.ExitCode -ne 0){throw "Shutdown failed $($process.ExitCode)"}
