param(
  [string]$Port = 'COM12',
  [ValidateRange(10,3600)][int]$DurationSeconds = 180,
  [string]$Label = 'calibracao',
  [switch]$ForceSleep
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$dir=Join-Path $root 'logs'
[IO.Directory]::CreateDirectory($dir) | Out-Null
$safeLabel=$Label -replace '[^a-zA-Z0-9_-]','_'
$file=Join-Path $dir ("touch-{0}-{1}.csv" -f (Get-Date -Format 'yyyyMMdd-HHmmss'),$safeLabel)
$serial=[IO.Ports.SerialPort]::new($Port,115200,[IO.Ports.Parity]::None,8,[IO.Ports.StopBits]::One)
$serial.DtrEnable=$true
$serial.RtsEnable=$true
$serial.ReadTimeout=500
$serial.WriteTimeout=1000
$writer=[IO.StreamWriter]::new($file,$false,[Text.Encoding]::UTF8)
$writer.AutoFlush=$true
$writer.WriteLine('pc_time,ms,raw,filtered,base,threshold,candidate,touched,taps,mood,idle,calibrated')
$rows=0;$edges=0;$maxTaps=0;$lastTouch=-1;$lastMood=-1;$buf='';$lastMs=-1;$maxGap=0;$bad=0
try {
  $serial.Open()
  Start-Sleep -Milliseconds 250
  $serial.DiscardInBuffer()
  $serial.Write('T')
  if($ForceSleep){$serial.Write('s');Write-Output 'Sono de teste solicitado; modo automatico sera restaurado ao terminar.'}
  $sw=[Diagnostics.Stopwatch]::StartNew()
  $nextSummary=5
  Write-Output "CAPTURANDO $Port por $DurationSeconds s: $file"
  while($sw.Elapsed.TotalSeconds -lt $DurationSeconds){
    $chunk=$serial.ReadExisting()
    if($chunk){
      $buf+=$chunk
      while(($i=$buf.IndexOf("`n")) -ge 0){
        $line=$buf.Substring(0,$i).Trim()
        $buf=$buf.Substring($i+1)
        if($line -notmatch '^\d+,-?\d+,\d+,\d+,\d+,[01],[01],\d+,\d+,\d+,[01]$'){if($line){$bad++};continue}
        $v=$line.Split(',')
        $writer.WriteLine(('{0},{1}' -f [DateTimeOffset]::Now.ToString('o'),$line))
        $rows++
        $ms=[long]$v[0];$touch=[int]$v[6];$taps=[int]$v[7];$mood=[int]$v[8]
        if($lastMs -ge 0 -and $ms -ge $lastMs){$maxGap=[Math]::Max($maxGap,$ms-$lastMs)}
        $lastMs=$ms
        $maxTaps=[Math]::Max($maxTaps,$taps)
        if($lastTouch -ge 0 -and $touch -ne $lastTouch){
          $edges++
          $event=if($touch){'PRESS'}else{'RELEASE'}
          Write-Output ("{0} ms {1} taps={2} raw={3} base={4} threshold={5}" -f $ms,$event,$taps,$v[1],$v[3],$v[4])
        }
        if($mood -ne $lastMood){
          Write-Output ("{0} ms mood={1} taps={2}" -f $ms,$mood,$taps)
        }
        $lastTouch=$touch;$lastMood=$mood
      }
    }
    if($sw.Elapsed.TotalSeconds -ge $nextSummary){
      Write-Output ("Resumo: amostras={0} bordas={1} maxToques={2} maiorIntervalo={3}ms invalidas={4}" -f $rows,$edges,$maxTaps,$maxGap,$bad)
      if($rows -eq 0){$serial.Write('T')}
      $nextSummary+=5
    }
    Start-Sleep -Milliseconds 8
  }
} finally {
  if($serial.IsOpen){try{if($ForceSleep){$serial.Write('a')};$serial.Write('q')}catch{};$serial.Close()}
  $serial.Dispose()
  $writer.Dispose()
  Write-Output "CSV: $file | amostras=$rows | bordas=$edges | maxToques=$maxTaps | invalidas=$bad"
}
if($rows -eq 0){throw 'Nenhuma amostra recebida. Feche o monitor serial da IDE e confirme a porta.'}
