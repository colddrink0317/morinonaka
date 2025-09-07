@echo off
chcp 65001 >nul
echo 正在設定 Visual Studio 環境...
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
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
