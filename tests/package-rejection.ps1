param([Parameter(Mandatory)][string]$Package)
$ErrorActionPreference='Stop'
$check=Join-Path $PSScriptRoot '../installer/Test-ReleasePackage.ps1'
$actual=(Get-FileHash -LiteralPath $Package -Algorithm SHA256).Hash
foreach($example in @(
  @{hash=('0'*64); expected='Package SHA256 mismatch'},
  @{hash=$actual; expected='Untrusted package signature'}
)){
  try {
    & $check -Path $Package -ExpectedSha256 $example.hash -PublisherCertificateSha256 ('0'*64) -InstalledVersion '0.0.0.0' -IdentityName NativeIsland.Desktop
    throw 'Unsafe package accepted'
  } catch {
    if($_.Exception.Message -ne $example.expected){throw}
    "Rejected as expected — $($_.Exception.Message)"
  }
}
