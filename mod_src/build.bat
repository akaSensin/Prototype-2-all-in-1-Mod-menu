@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" || exit /b 1
cd /d "%~dp0"

echo [1/3] Compiling version resource...
rc /nologo /fo version.res version.rc || exit /b 1

echo [2/3] Compiling and linking winmm.dll (x86)...
cl /nologo /LD /O2 /EHsc /MT /std:c++17 /W3 ^
    /DWIN32_LEAN_AND_MEAN /DNOMINMAX ^
    dllmain.cpp winmm_proxy.cpp log.cpp engine.cpp overlay.cpp version.res ^
    /Fe:winmm.dll ^
    /link /DEF:winmm.def /SUBSYSTEM:WINDOWS /MACHINE:X86 ^
    user32.lib gdi32.lib shell32.lib d3d9.lib ole32.lib windowscodecs.lib || exit /b 1

echo [3/3] Deploying winmm.dll next to prototype2.exe...
copy /Y winmm.dll "..\winmm.dll" || exit /b 1

echo BUILD SUCCESS: ..\winmm.dll
endlocal
