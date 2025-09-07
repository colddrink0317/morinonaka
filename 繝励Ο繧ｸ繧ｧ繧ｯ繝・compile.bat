@echo off
echo 豁｣蝨ｨ險ｭ螳・Visual Studio 迺ｰ蠅・..
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
echo 豁｣蝨ｨ邱ｨ隴ｯ蟆域｡・..
cl /EHsc /Fe:x64\Debug\GameSample01.exe *.cpp /I. /link user32.lib d3d11.lib d3dcompiler.lib dxgi.lib xinput.lib
if %ERRORLEVEL% EQU 0 (
    echo 邱ｨ隴ｯ謌仙粥・・
    echo 豁｣蝨ｨ驕玖｡碁♀謌ｲ...
    x64\Debug\GameSample01.exe
) else (
    echo 邱ｨ隴ｯ螟ｱ謨暦ｼ・
    pause
)
