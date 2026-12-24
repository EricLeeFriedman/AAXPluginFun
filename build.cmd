@echo off
rem Builds HelloGain with Visual Studio, then runs the audio test.
rem Usage: build.cmd [Debug or Release]   (default: Release)
rem The window waits for a key at the end. Set NOPAUSE=1 to skip that in scripts.
setlocal
cd /d "%~dp0"

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :no_vs
set "VSDIR="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR goto :no_vs

set "CMAKEBIN=%VSDIR%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin"
if not exist "%CMAKEBIN%\cmake.exe" goto :no_cmake

"%CMAKEBIN%\cmake.exe" -S . -B build -A x64 || goto :failed
"%CMAKEBIN%\cmake.exe" --build build --config %CONFIG% --parallel || goto :failed
"%CMAKEBIN%\ctest.exe" --test-dir build -C %CONFIG% -R AudioTests --output-on-failure || goto :failed

echo.
echo Build and audio test PASSED.
echo To try the plugin, open:
echo   %CD%\build\HelloGain\HelloGain_artefacts\%CONFIG%\Standalone\HelloGain.exe
echo Its window can take 5 to 10 seconds to appear.
echo HelloGainTests.exe is only the audio test. It closes by itself.
set "RESULT=0"
goto :finish

:no_vs
echo Visual Studio with the "Desktop development with C++" workload was not found.
goto :failed

:no_cmake
echo CMake was not found in "%VSDIR%". Add "C++ CMake tools for Windows" in the Visual Studio Installer.

:failed
echo.
echo Build or test FAILED. See the messages above.
set "RESULT=1"

:finish
if not defined CI if not defined NOPAUSE pause
exit /b %RESULT%
