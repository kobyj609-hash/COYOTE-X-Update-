@echo off
setlocal
set "UE=%USERPROFILE%\Epic Games\UE_5.8"
if not exist "%UE%\Engine\Build\BatchFiles\RunUAT.bat" set "UE=C:\Program Files\Epic Games\UE_5.8"
if not exist "%UE%\Engine\Build\BatchFiles\RunUAT.bat" goto fail
set "PROJECT=%~1"
if not defined PROJECT set /p "PROJECT=Full path to original CoyoteX.uproject: "
set "PROJECT=%PROJECT:"=%"
if not exist "%PROJECT%" goto fail
for %%I in ("%PROJECT%") do set "ROOT=%%~dpI"
if not exist "%ROOT%Source\CoyoteX\CoyoteX.cpp" goto fail
copy /-Y "%ROOT%Source\CoyoteX\CoyoteX.cpp" "%ROOT%Source\CoyoteX\CoyoteX.cpp.recovery-backup" || goto fail
copy /Y "%~dp0Source\CoyoteX\CoyoteX.cpp" "%ROOT%Source\CoyoteX\CoyoteX.cpp" || goto fail
call "%UE%\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="%PROJECT%" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive -archivedirectory="%ROOT%Dist-Recovery" -utf8output > "%ROOT%Recovery-build.log" 2>&1
if errorlevel 1 goto fail
echo Build complete. Check Dist-Recovery and test launcher.
pause
exit /b 0
:fail
echo Build failed or prerequisite missing. Check Recovery-build.log if present.
pause
exit /b 1
