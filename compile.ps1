# PowerShell 編譯腳本
param(
    [switch]$Run,
    [switch]$Clean
)

Write-Host "=== 遊戲編譯工具 ===" -ForegroundColor Green

# 設定編碼
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

# 設定 Visual Studio 環境
$vsPath = "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if (-not (Test-Path $vsPath)) {
    $vsPath = "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
}

if (Test-Path $vsPath) {
    Write-Host "設定 Visual Studio 環境..." -ForegroundColor Yellow
    cmd /c "`"$vsPath`" && set" | ForEach-Object {
        if ($_ -match "^([^=]+)=(.*)$") {
            [Environment]::SetEnvironmentVariable($matches[1], $matches[2])
        }
    }
} else {
    Write-Host "錯誤: 找不到 Visual Studio 環境" -ForegroundColor Red
    Write-Host "請確認已安裝 Visual Studio 2022 Community" -ForegroundColor Yellow
    exit 1
}

# 清理舊檔案
if ($Clean) {
    Write-Host "清理舊檔案..." -ForegroundColor Yellow
    Remove-Item -Path "x64\Debug\*.obj" -Force -ErrorAction SilentlyContinue
    Remove-Item -Path "x64\Debug\GameSample01.exe" -Force -ErrorAction SilentlyContinue
}

# 編譯
Write-Host "正在編譯..." -ForegroundColor Yellow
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
    Write-Host "編譯成功！" -ForegroundColor Green
    if ($Run) {
        Write-Host "正在運行遊戲..." -ForegroundColor Yellow
        & "x64\Debug\GameSample01.exe"
    }
} else {
    Write-Host "編譯失敗！" -ForegroundColor Red
}
