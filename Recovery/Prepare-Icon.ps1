$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$root='C:\COYOTE X V5.4.1'
$dir=Join-Path $root 'Build\Windows'
New-Item -ItemType Directory -Force -Path $dir | Out-Null
$ico=Join-Path $dir 'Application.ico'
if(Test-Path $ico){Copy-Item $ico ($ico+'.bak') -Force}
$frames=@()
foreach($size in @(16,24,32,48,64,128,256)){
$b=New-Object Drawing.Bitmap($size,$size)
$g=[Drawing.Graphics]::FromImage($b)
$g.SmoothingMode=[Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([Drawing.Color]::FromArgb(16,9,28))
$g.ScaleTransform($size/300.0,$size/300.0)
function Poly($coords,$color){
$pts=New-Object 'System.Collections.Generic.List[System.Drawing.PointF]'
for($i=0;$i -lt $coords.Count;$i+=2){$pts.Add([Drawing.PointF]::new($coords[$i],$coords[$i+1]))}
$brush=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($color))
try{$g.FillPolygon($brush,$pts.ToArray())}finally{$brush.Dispose()}
}
Poly @(35,18,112,76,150,64,188,76,265,18,247,139,270,177,207,224,150,284,93,224,30,177,53,139) '#B982FF'
Poly @(45,36,112,88,150,76,188,88,255,36,236,139,258,177,200,216,150,268,100,216,42,177,64,139) '#28163F'
Poly @(45,36,112,88,64,139) '#7941B5'
Poly @(255,36,188,88,236,139) '#7941B5'
Poly @(65,143,129,161,93,176) '#F0D5FF'
Poly @(235,143,171,161,207,176) '#F0D5FF'
Poly @(126,216,150,228,174,216,150,246) '#CDA0FF'
$m=New-Object IO.MemoryStream
$b.Save($m,[Drawing.Imaging.ImageFormat]::Png)
$frames+= [pscustomobject]@{Size=$size;Bytes=$m.ToArray()}
$m.Dispose();$g.Dispose();$b.Dispose()
}
$f=[IO.File]::Create($ico);$w=[IO.BinaryWriter]::new($f)
try{$w.Write([uint16]0);$w.Write([uint16]1);$w.Write([uint16]$frames.Count);$offset=6+16*$frames.Count
foreach($frame in $frames){$n=$frame.Size % 256;$w.Write([byte]$n);$w.Write([byte]$n);$w.Write([byte]0);$w.Write([byte]0);$w.Write([uint16]1);$w.Write([uint16]32);$w.Write([uint32]$frame.Bytes.Length);$w.Write([uint32]$offset);$offset+=$frame.Bytes.Length}
foreach($frame in $frames){$w.Write([byte[]]$frame.Bytes)}}finally{$w.Dispose()}
Write-Host "ICO created: $ico" -ForegroundColor Green
