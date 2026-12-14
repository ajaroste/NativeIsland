param([Parameter(Mandatory)][string]$Exe)
$ErrorActionPreference='Stop'
$path=(Resolve-Path $Exe).Path
$startup=[Diagnostics.Stopwatch]::StartNew()
$process=Start-Process -FilePath $path -ArgumentList '--smoke-test' -PassThru
if(!$process.WaitForInputIdle(10000)){throw 'UI did not enter its message loop'}
"CI_START input_idle_ms=$($startup.Elapsed.TotalMilliseconds)"
Start-Sleep -Seconds 5
$process.Refresh()
$start=$process.TotalProcessorTime.TotalSeconds
$elapsed=[Diagnostics.Stopwatch]::StartNew()
$working=foreach($i in 1..15){
  if($process.WaitForExit(1000)){throw "Early smoke exit $($process.ExitCode)"}
  $process.Refresh()
  $process.WorkingSet64
}
$cpu=100*($process.TotalProcessorTime.TotalSeconds-$start)/$elapsed.Elapsed.TotalSeconds/[Environment]::ProcessorCount
$ws=($working|Measure-Object -Average).Average/1MB
"CI_IDLE verification, seconds=$($elapsed.Elapsed.TotalSeconds) mean_ws_MiB=$ws machine_cpu_percent=$cpu logical_processors=$([Environment]::ProcessorCount)"
if(!$process.WaitForExit(30000) -or $process.ExitCode -ne 0){throw 'Smoke shutdown failed'}
$profile=Start-Process -FilePath $path -ArgumentList '--profile-hover' -Wait -PassThru
if(Test-Path hover-failure.txt){Get-Content hover-failure.txt}
if($profile.ExitCode -ne 0){throw "Hover profile failed $($profile.ExitCode)"}
$frames=@(Import-Csv hover-frames.csv | ForEach-Object {[double]$_.frame_ms} | Sort-Object)
if(!$frames.Count){throw 'No frames recorded'}
$mean=($frames|Measure-Object -Average).Average
$p95=$frames[[int][Math]::Ceiling(.95*$frames.Count)-1]
$p99=$frames[[int][Math]::Ceiling(.99*$frames.Count)-1]
"CI_FRAMES count=$($frames.Count) mean_ms=$mean p95_ms=$p95 p99_ms=$p99"
