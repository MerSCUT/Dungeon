@echo off
title UE Project Cleaner ^& Generator

echo ==============================================
echo    Cleaning UE Project and Regenerating
echo ==============================================
echo.

:CheckProcesses
set "ProcessFound=0"

:: Check UE5 Editor
tasklist /FI "IMAGENAME eq UnrealEditor.exe" 2>NUL | find /I "UnrealEditor.exe" >NUL
if "%ERRORLEVEL%"=="0" (
    echo [WARNING] UnrealEditor.exe is running.
    set "ProcessFound=1"
)

:: Check Live Coding Console
tasklist /FI "IMAGENAME eq LiveCodingConsole.exe" 2>NUL | find /I "LiveCodingConsole.exe" >NUL
if "%ERRORLEVEL%"=="0" (
    echo [WARNING] LiveCodingConsole.exe is running.
    set "ProcessFound=1"
)

:: Check Visual Studio
tasklist /FI "IMAGENAME eq devenv.exe" 2>NUL | find /I "devenv.exe" >NUL
if "%ERRORLEVEL%"=="0" (
    echo [WARNING] Visual Studio [devenv.exe] is running.
    set "ProcessFound=1"
)

:: Check Rider
tasklist /FI "IMAGENAME eq rider64.exe" 2>NUL | find /I "rider64.exe" >NUL
if "%ERRORLEVEL%"=="0" (
    echo [WARNING] Rider [rider64.exe] is running.
    set "ProcessFound=1"
)

if "%ProcessFound%"=="1" (
    echo.
    echo [BLOCKED] To prevent file access errors during deletion, please save your work and close the above programs.
    echo Once closed, press any key to re-check... ^(or press Ctrl+C to terminate the script^)
    pause >nul
    cls
    goto CheckProcesses
)

echo [PASSED] No relevant running processes found. Starting cleanup...
echo.

echo [1/3] Deleting temporary directories and files...
IF EXIST "Intermediate" ( rmdir /s /q "Intermediate" && echo  - Removed Intermediate )
IF EXIST "Binaries" ( rmdir /s /q "Binaries" && echo  - Removed Binaries )
IF EXIST ".vs" ( rmdir /s /q ".vs" && echo  - Removed .vs )
IF EXIST "*.sln" ( del /q "*.sln" && echo  - Removed .sln files )

echo.
echo [2/3] Locating .uproject file...
set "UPROJECT_FILE="
for %%i in (*.uproject) do (
    set "UPROJECT_FILE=%%~fi"
)

IF "%UPROJECT_FILE%"=="" (
    echo [ERROR] No .uproject file found in the current directory!
    pause
    exit /b
)
echo  - Found: %UPROJECT_FILE%

echo.
echo [3/3] Generating Visual Studio project files...
:: Default Epic Games Launcher install path for Unreal Version Selector
set "UVS_PATH=E:\UnrealEngine\Epic Games\Launcher\Engine\Binaries\Win64\UnrealVersionSelector.exe"

IF EXIST "%UVS_PATH%" (
    "%UVS_PATH%" /projectfiles "%UPROJECT_FILE%"
    echo  - Project files generated successfully!
) ELSE (
    echo [WARNING] UnrealVersionSelector.exe not found at the default path.
    echo Please manually right-click your .uproject file and select "Generate Visual Studio project files".
)

echo.
echo Done! Press any key to exit.
pause >nul