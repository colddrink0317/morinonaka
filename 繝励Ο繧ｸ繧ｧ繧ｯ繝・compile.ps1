# PowerShell 邱ｨ隴ｯ閻ｳ譛ｬ
param(
    [switch],
    [switch]
)

Write-Host "=== 驕頑梓邱ｨ隴ｯ蟾･蜈ｷ ===" -ForegroundColor Green

# 險ｭ螳・Visual Studio 迺ｰ蠅・
$vsPath = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if (Test-Path $vsPath) {
    Write-Host "險ｭ螳・Visual Studio 迺ｰ蠅・.." -ForegroundColor Yellow
    cmd /c ""$vsPath" && set" | ForEach-Object {
        if ($_ -match "^([^=]+)=(.*)$") {
            [Environment]::SetEnvironmentVariable($matches[1], $matches[2])
        }
    }
} else {
    Write-Host "骭ｯ隱､: 謇ｾ荳榊芦 Visual Studio 迺ｰ蠅・ -ForegroundColor Red
    exit 1
}

# 貂・炊闊頑ｪ疲｡・
if ($Clean) {
    Write-Host "貂・炊闊頑ｪ疲｡・.." -ForegroundColor Yellow
    Remove-Item -Path "x64\Debug\*.obj" -Force -ErrorAction SilentlyContinue
    Remove-Item -Path "x64\Debug\GameSample01.exe" -Force -ErrorAction SilentlyContinue
}

# 邱ｨ隴ｯ
Write-Host "豁｣蝨ｨ邱ｨ隴ｯ..." -ForegroundColor Yellow
$compileArgs = @(
    "/EHsc",
    "/Fe:x64\Debug\GameSample01.exe",
    "*.cpp",
    "/I.",
    "/link",
    "user32.lib",
    "d3d11.lib", 
    "d3dcompiler.lib",
    "dxgi.lib",
    "xinput.lib"
)

& cl @compileArgs

if ($LASTEXITCODE -eq 0) {
    Write-Host "邱ｨ隴ｯ謌仙粥・・ -ForegroundColor Green
    if ($Run) {
        Write-Host "豁｣蝨ｨ驕玖｡碁♀謌ｲ..." -ForegroundColor Yellow
        & "x64\Debug\GameSample01.exe"
    }
} else {
    Write-Host "邱ｨ隴ｯ螟ｱ謨暦ｼ・ -ForegroundColor Red
}
