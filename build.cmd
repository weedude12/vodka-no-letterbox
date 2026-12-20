@echo off
rem Builds VODKA-NoLetterbox.dll with MSVC (Visual Studio 2022, "Desktop development with C++").
rem "build.cmd test" also builds test.exe (see tests\test.c).
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set "VS=%%i"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cl /nologo /O2 /MT /W4 /LD src\noletterbox.c /Fe:VODKA-NoLetterbox.dll /link psapi.lib || exit /b 1
if "%1"=="test" cl /nologo /O2 /MT /W4 tests\test.c /Fe:test.exe /link psapi.lib || exit /b 1
