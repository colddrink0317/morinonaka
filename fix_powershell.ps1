# PowerShell 問題修正腳本
# 此腳本用於修正常見的 PowerShell 問題

Write-Host "=== PowerShell 問題修正工具 ===" -ForegroundColor Green

# 1. 修正執行政策
Write-Host "1. 修正執行政策..." -ForegroundColor Yellow
try {
    Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser -Force
    Write-Host "   ✓ 執行政策已設定為 RemoteSigned" -ForegroundColor Green
} catch {
    Write-Host "   ✗ 無法設定執行政策: $($_.Exception.Message)" -ForegroundColor Red
}

# 2. 檢查編碼設定
Write-Host "2. 檢查編碼設定..." -ForegroundColor Yellow
$OutputEncoding = [System.Text.Encoding]::UTF8
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
Write-Host "   ✓ 編碼已設定為 UTF-8" -ForegroundColor Green

# 3. 檢查 Visual Studio 環境
Write-Host "3. 檢查 Visual Studio 環境..." -ForegroundColor Yellow
$vsPath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if (Test-Path $vsPath) {
    Write-Host "   ✓ 找到 Visual Studio 2022 Community" -ForegroundColor Green
} else {
    $vsPath = "${env:ProgramFiles}\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
    if (Test-Path $vsPath) {
        Write-Host "   ✓ 找到 Visual Studio 2022 Community" -ForegroundColor Green
    } else {
        Write-Host "   ✗ 未找到 Visual Studio 2022" -ForegroundColor Red
        Write-Host "     請安裝 Visual Studio 2022 Community 版本" -ForegroundColor Yellow
    }
}

# 4. 建立編譯腳本
Write-Host "4. 建立編譯腳本..." -ForegroundColor Yellow
$compileScript = @"
@echo off
echo 正在設定 Visual Studio 環境...
call "$vsPath"
echo 正在編譯專案...
cl /EHsc /Fe:x64\Debug\GameSample01.exe *.cpp /I. /link user32.lib d3d11.lib d3dcompiler.lib dxgi.lib xinput.lib
if %ERRORLEVEL% EQU 0 (
    echo 編譯成功！
    echo 正在運行遊戲...
    x64\Debug\GameSample01.exe
) else (
    echo 編譯失敗！
    pause
)
"@

$compileScript | Out-File -FilePath "プロジェクト\compile.bat" -Encoding UTF8
Write-Host "   ✓ 編譯腳本已建立: compile.bat" -ForegroundColor Green

# 5. 建立 PowerShell 編譯腳本
Write-Host "5. 建立 PowerShell 編譯腳本..." -ForegroundColor Yellow
$psCompileScript = @"
# PowerShell 編譯腳本
param(
    [switch]$Run,
    [switch]$Clean
)

Write-Host "=== 遊戲編譯工具 ===" -ForegroundColor Green

# 設定 Visual Studio 環境
`$vsPath = "${vsPath}"
if (Test-Path `$vsPath) {
    Write-Host "設定 Visual Studio 環境..." -ForegroundColor Yellow
    cmd /c "`"`$vsPath`" && set" | ForEach-Object {
        if (`$_ -match "^([^=]+)=(.*)$") {
            [Environment]::SetEnvironmentVariable(`$matches[1], `$matches[2])
        }
    }
} else {
    Write-Host "錯誤: 找不到 Visual Studio 環境" -ForegroundColor Red
    exit 1
}

# 清理舊檔案
if (`$Clean) {
    Write-Host "清理舊檔案..." -ForegroundColor Yellow
    Remove-Item -Path "x64\Debug\*.obj" -Force -ErrorAction SilentlyContinue
    Remove-Item -Path "x64\Debug\GameSample01.exe" -Force -ErrorAction SilentlyContinue
}

# 編譯
Write-Host "正在編譯..." -ForegroundColor Yellow
`$compileArgs = @(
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

if (`$LASTEXITCODE -eq 0) {
    Write-Host "編譯成功！" -ForegroundColor Green
    if (`$Run) {
        Write-Host "正在運行遊戲..." -ForegroundColor Yellow
        & "x64\Debug\GameSample01.exe"
    }
} else {
    Write-Host "編譯失敗！" -ForegroundColor Red
}
"@

$psCompileScript | Out-File -FilePath "プロジェクト\compile.ps1" -Encoding UTF8
Write-Host "   ✓ PowerShell 編譯腳本已建立: compile.ps1" -ForegroundColor Green

Write-Host "`n=== 修正完成 ===" -ForegroundColor Green
Write-Host "使用方法:" -ForegroundColor Cyan
Write-Host "  編譯: .\compile.ps1" -ForegroundColor White
Write-Host "  編譯並運行: .\compile.ps1 -Run" -ForegroundColor White
Write-Host "  清理並編譯: .\compile.ps1 -Clean" -ForegroundColor White
Write-Host "  傳統批次檔: .\compile.bat" -ForegroundColor White
