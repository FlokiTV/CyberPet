param(
  [Parameter(Mandatory=$true)][ValidateSet('dev','prod')][string]$Profile,
  [switch]$Upload,
  [string]$Port,
  [string]$Cli
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if($Upload -and -not $Port){throw 'Informe -Port explicitamente para gravar.'}
if(-not $Cli){
  $cmd=Get-Command arduino-cli -ErrorAction SilentlyContinue
  if($cmd){$Cli=$cmd.Source}
  else{$Cli=Join-Path $env:LOCALAPPDATA 'Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe'}
}
if(-not (Test-Path -LiteralPath $Cli -PathType Leaf)){throw 'Arduino CLI nao encontrado. Informe -Cli com caminho completo.'}
$name=if($Profile -eq 'dev'){'CyberpetDev'}else{'CyberpetProd'}
$sketch=Join-Path $root "firmware\$Profile\$name"
$library=Join-Path $root 'firmware\shared\CyberpetCore'
$out=Join-Path $root "build\$Profile"
& $Cli compile --fqbn arduino:avr:leonardo --library $library --output-dir $out $sketch
if($LASTEXITCODE -ne 0){exit $LASTEXITCODE}
if($Upload){
  & $Cli upload --fqbn arduino:avr:leonardo --port $Port --input-dir $out $sketch
  if($LASTEXITCODE -ne 0){exit $LASTEXITCODE}
}
Write-Output "Perfil $Profile compilado. Binarios: $out"
