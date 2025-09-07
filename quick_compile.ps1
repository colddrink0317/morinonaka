# 快速編譯腳本 - 避免路徑檢查問題
param(
    [switch]$Run
)

Write-Host "=== 快速編譯工具 ===" -ForegroundColor Green

# 設定編碼
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8

# 直接嘗試編譯，不檢查路徑
Write-Host "正在嘗試編譯..." -ForegroundColor Yellow

try {
    # 嘗試使用現有的編譯器
    $result = & cl /EHsc /Fe:x64\Debug\GameSample01.exe *.cpp /I. /link user32.lib d3d11.lib d3dcompiler.lib dxgi.lib xinput.lib 2>&1
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✓ 編譯成功！" -ForegroundColor Green
        if ($Run) {
            Write-Host "正在運行遊戲..." -ForegroundColor Yellow
            & "x64\Debug\GameSample01.exe"
        }
    } else {
        Write-Host "✗ 編譯失敗！" -ForegroundColor Red
        Write-Host "錯誤訊息:" -ForegroundColor Yellow
        Write-Host $result -ForegroundColor Red
        Write-Host "`n解決方案:" -ForegroundColor Cyan
        Write-Host "1. 請先執行 simple_compile.bat 來設定 Visual Studio 環境" -ForegroundColor White
        Write-Host "2. 或使用 Visual Studio 直接編譯專案" -ForegroundColor White
    }
} catch {
    Write-Host "✗ 找不到編譯器！" -ForegroundColor Red
    Write-Host "請先執行 simple_compile.bat 來設定 Visual Studio 環境" -ForegroundColor Yellow
}
