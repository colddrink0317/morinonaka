@echo off
echo 正在編譯測試版本...
cl /EHsc /Fe:x64\Debug\GameSample01.exe *.cpp /I. /link user32.lib d3d11.lib d3dcompiler.lib dxgi.lib xinput.lib
if %ERRORLEVEL% EQU 0 (
    echo 編譯成功！
    echo 正在運行測試...
    x64\Debug\GameSample01.exe
) else (
    echo 編譯失敗！
    pause
)
