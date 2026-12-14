# Release gate for a separately trusted publisher. Does not install or trust a certificate.
param(
  [Parameter(Mandatory)][string]$Path,
  [Parameter(Mandatory)][ValidatePattern('^[0-9a-fA-F]{64}$')][string]$ExpectedSha256,
  [Parameter(Mandatory)][ValidatePattern('^[0-9a-fA-F]{64}$')][string]$PublisherCertificateSha256,
  [Parameter(Mandatory)][version]$InstalledVersion,
  [Parameter(Mandatory)][string]$IdentityName
)
$ErrorActionPreference = 'Stop'
$file = (Resolve-Path -LiteralPath $Path).Path
if ([IO.Path]::GetExtension($file) -ne '.msix') { throw 'Expected an MSIX' }
$stream = [IO.File]::OpenRead($file)
try {
  $hash = (Get-FileHash -InputStream $stream -Algorithm SHA256).Hash
  if ($hash -ne $ExpectedSha256) { throw 'Package SHA256 mismatch' }
  $signature = Get-AuthenticodeSignature -LiteralPath $file
  if ($signature.Status -ne 'Valid' -or !$signature.SignerCertificate) { throw 'Untrusted package signature' }
  $signer = $signature.SignerCertificate
  $sha = [Security.Cryptography.SHA256]::Create()
  try { $fingerprint = [BitConverter]::ToString($sha.ComputeHash($signer.RawData)).Replace('-','') }
  finally { $sha.Dispose() }
  if ($fingerprint -ne $PublisherCertificateSha256) { throw 'Unexpected signing certificate' }
  Add-Type -AssemblyName System.IO.Compression
  $stream.Position = 0
  $archive = [IO.Compression.ZipArchive]::new($stream,[IO.Compression.ZipArchiveMode]::Read,$true)
  try {
    $manifest = $archive.GetEntry('AppxManifest.xml')
    if (!$manifest -or $manifest.Length -gt 1048576) { throw 'Invalid MSIX manifest' }
    $xml = [xml]::new()
    $xml.XmlResolver = $null
    $settings = [Xml.XmlReaderSettings]::new()
    $settings.DtdProcessing = [Xml.DtdProcessing]::Prohibit
    $settings.CloseInput = $true
    $reader = [Xml.XmlReader]::Create($manifest.Open(),$settings)
    try { $xml.Load($reader) } finally { $reader.Dispose() }
    $identity = $xml.Package.Identity
    if ($identity.Name -cne $IdentityName -or $identity.Publisher -ne $signer.Subject -or
        $identity.ProcessorArchitecture -ne 'x64') { throw 'Unexpected package identity' }
    if ([version]$identity.Version -le $InstalledVersion) { throw 'Version must increase' }
    [pscustomobject]@{Identity=$identity.Name; Version=$identity.Version; SHA256=$hash}
  } finally { $archive.Dispose() }
} finally { $stream.Dispose() }
