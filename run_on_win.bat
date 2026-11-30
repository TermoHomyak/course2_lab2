@echo off
rem Run course2_lab2 on data from ip_filter.tsv.
rem
rem   run_on_win.bat            print result to console
rem   run_on_win.bat out.txt    save result to file
setlocal
cd /d "%~dp0"

set "EXE=build\windows-gcc\course2_lab2.exe"
set "DATA=ip_filter.tsv"

if not exist "%EXE%" (
    echo [run] binary not found: %EXE%
    echo [run] build it first: cmake --build --preset windows-gcc
    exit /b 1
)
if not exist "%DATA%" (
    echo [run] data file not found: %CD%\%DATA%
    exit /b 1
)

if "%~1"=="" (
    "%EXE%" < "%DATA%"
) else (
    "%EXE%" < "%DATA%" > "%~1"
    echo [run] saved to %~1
)
