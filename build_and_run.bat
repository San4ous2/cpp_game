@echo off
setlocal
cd /d "%~dp0"
rem Bundled raylib 5.5: https://github.com/raysan5/raylib/releases/tag/5.5
rem Official package: raylib-5.5_win64_msvc16.zip; licence in vendor\raylib\LICENSE.

set "GAME_VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%GAME_VSWHERE%" goto missing_tools
set "GAME_VS_DIR="
for /f "usebackq tokens=*" %%I in (`"%GAME_VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "GAME_VS_DIR=%%I"
if not defined GAME_VS_DIR goto missing_tools
call "%GAME_VS_DIR%\VC\Auxiliary\Build\vcvarsall.bat" x64
if errorlevel 1 goto failed

if not exist build mkdir build
if not exist build goto failed
pushd build
cl.exe /nologo /std:c++17 /EHsc /MD /Zi /Od /W4 /FC /utf-8 "..\*.cpp" /Fe:Game.exe /Fd:Game.pdb /link /DEBUG "..\vendor\raylib\raylib.lib" opengl32.lib gdi32.lib winmm.lib user32.lib shell32.lib ole32.lib uuid.lib comdlg32.lib
set "GAME_BUILD_RESULT=%errorlevel%"
popd
if not "%GAME_BUILD_RESULT%"=="0" goto failed
if /i "%~1"=="--build-only" exit /b 0
"build\Game.exe"
exit /b

:missing_tools
echo Microsoft x64 C++ tools were not found.
echo In Visual Studio Installer, enable Desktop development with C++, MSVC tools and a Windows SDK.
:failed
echo Build failed. Read the error message above.
if /i not "%~1"=="--build-only" pause
exit /b 1
