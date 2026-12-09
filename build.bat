@echo off
setlocal
set "CC=gcc"
where gcc >nul 2>&1
if errorlevel 1 (
  if exist "C:\msys64\ucrt64\bin\gcc.exe" set "CC=C:\msys64\ucrt64\bin\gcc.exe"
  if exist "C:\msys64\mingw64\bin\gcc.exe" set "CC=C:\msys64\mingw64\bin\gcc.exe"
)
set "FLAGS=-O2 -std=c11 -municode -finput-charset=UTF-8 -Wall"

echo Building msgbox.exe (console subsystem) ...
"%CC%" %FLAGS% -o msgbox.exe msgbox.c
if errorlevel 1 goto :fail

echo Building msgboxw.exe (GUI subsystem, no console) ...
"%CC%" %FLAGS% -mwindows -DGUI_BUILD -o msgboxw.exe msgbox.c
if errorlevel 1 goto :fail

echo.
echo Done. Outputs:
echo   msgbox.exe  - console version (--help / --dry-run work)
echo   msgboxw.exe - GUI version, no black console window
exit /b 0

:fail
echo Build FAILED.
exit /b 1
