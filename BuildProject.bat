@echo off
title UE Project Auto Builder

echo ==============================================
echo    Building UE Project via MSBuild
echo ==============================================
echo.

:: 1. Locating the .sln file
echo [1/3] Locating .sln file...
set "SLN_FILE="
for %%i in (*.sln) do (
    set "SLN_FILE=%%~fi"
)

if "%SLN_FILE%"=="" (
    echo [ERROR] No .sln file found! 
    echo Please run the Cleaner/Generator script first.
    pause
    exit /b
)
echo  - Found: %SLN_FILE%
echo.

:: 2. Locating MSBuild.exe via vswhere
echo [2/3] Locating MSBuild.exe...
set "VSWHERE_PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist "%VSWHERE_PATH%" (
    echo [ERROR] Visual Studio Installer [vswhere.exe] not found!
    echo Cannot automatically detect MSBuild path.
    pause
    exit /b
)

set "MSBUILD_PATH="
for /f "usebackq tokens=*" %%i in (`"%VSWHERE_PATH%" -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do (
    set "MSBUILD_PATH=%%i"
)

if "%MSBUILD_PATH%"=="" (
    echo [ERROR] MSBuild.exe could not be located!
    echo Make sure MSBuild component is installed in Visual Studio.
    pause
    exit /b
)
echo  - Found: %MSBUILD_PATH%
echo.

:: 3. Compiling the project
echo [3/3] Compiling project [Development Editor ^| Win64]...
echo -----------------------------------------------------------

:: 清理上一次可能残留的临时日志
if exist "MSBuild_Temp.log" del /q "MSBuild_Temp.log"

:: 使用 /fl 和 /flp 参数将日志同时输出到 MSBuild_Temp.log 文件中
"%MSBUILD_PATH%" "%SLN_FILE%" /t:Build /p:Configuration="Development Editor" /p:Platform="Win64" /maxcpucount /fl /flp:LogFile=MSBuild_Temp.log

echo -----------------------------------------------------------

:: 在临时日志中精确查找 "Result: Succeeded" 字符串
findstr /C:"Result: Succeeded" "MSBuild_Temp.log" >nul

if %ERRORLEVEL% EQU 0 (
    echo [SUCCESS] Unreal Build Tool reported "Result: Succeeded"!
    echo ^(Ignored MSBuild solution-level warnings/errors^)
) else (
    echo [ERROR] Build failed! "Result: Succeeded" not found in log.
    echo Please check the compile errors above.
)

:: 无论成功与否，清理临时日志文件
if exist "MSBuild_Temp.log" del /q "MSBuild_Temp.log"

echo.
echo Done! Press any key to exit.
pause >nul