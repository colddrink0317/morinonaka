@echo off
chcp 65001 >nul
echo === 簡化編譯腳本 ===
echo.

REM 嘗試常見的 Visual Studio 路徑
set "VS_PATH="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
)

if "%VS_PATH%"=="" (
    echo 錯誤: 找不到 Visual Studio 2022
    echo 請確認已安裝 Visual Studio 2022
    echo.
    echo 常見安裝路徑:
    echo   - C:\Program Files\Microsoft Visual Studio\2022\Community\
    echo   - C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\
    echo   - C:\Program Files\Microsoft Visual Studio\2022\Professional\
    echo   - C:\Program Files\Microsoft Visual Studio\2022\Enterprise\
    pause
    exit /b 1
)

echo 找到 Visual Studio: %VS_PATH%
echo 正在設定環境...
call "%VS_PATH%"

echo 正在編譯專案...
cl /EHsc /Fe:x64\Debug\GameSample01.exe *.cpp /I. /link user32.lib d3d11.lib d3dcompiler.lib dxgi.lib xinput.lib

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ✓ 編譯成功！
    echo 正在運行遊戲...
    x64\Debug\GameSample01.exe
) else (
    echo.
    echo ✗ 編譯失敗！
    echo 請檢查錯誤訊息
    pause
)
