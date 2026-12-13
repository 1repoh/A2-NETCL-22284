@echo off
rem Builds everything the A2 editor needs, in order:
rem   1. ShaderCompileWorker  (without it the editor exits during init:
rem      "Couldn't launch ShaderCompileWorker.exe")
rem   2. A2Editor, Win64 Development
rem
rem Usage:  BuildAll.bat <engine root>
rem    e.g. BuildAll.bat D:\UE_A2
rem The engine root is the folder containing Engine\Build\BatchFiles.

setlocal
if "%~1"=="" (
    echo Usage: %~nx0 ^<engine root^>
    exit /b 2
)
set "ENGINE=%~f1"
set "PROJECT=%~dp0A2.uproject"
set "BUILD=%ENGINE%\Engine\Build\BatchFiles\Build.bat"

if not exist "%BUILD%" (
    echo Not an engine root: "%ENGINE%" ^(no Engine\Build\BatchFiles\Build.bat^)
    exit /b 2
)

echo === ShaderCompileWorker Win64 Development ===
call "%BUILD%" ShaderCompileWorker Win64 Development -waitmutex
if errorlevel 1 exit /b 1

echo === A2Editor Win64 Development ===
call "%BUILD%" A2Editor Win64 Development "-Project=%PROJECT%" -waitmutex
if errorlevel 1 exit /b 1

echo.
echo Done. Launch with an ABSOLUTE project path:
echo   "%ENGINE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJECT%"
endlocal
