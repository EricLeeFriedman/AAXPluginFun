@echo off
rem Builds HelloGain with Visual Studio, then runs the audio test.
rem Usage: build.cmd [Debug or Release]   (default: Release)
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
echo Done. The plugins are in build\HelloGain_artefacts\%CONFIG%
exit /b 0

:no_vs
echo Visual Studio with the "Desktop development with C++" workload was not found.
exit /b 1

:no_cmake
echo CMake was not found in "%VSDIR%". Add "C++ CMake tools for Windows" in the Visual Studio Installer.
exit /b 1

:failed
echo.
echo Build or test FAILED. See the messages above.
exit /b 1
