@echo off
rem Compiles and runs one program against CForge. Usage: run.bat myapp.c
if "%~1"=="" (echo Usage: run.bat file.c & exit /b 1)
if not exist "%~dp0libcforge.a" (echo Run build.bat first. & exit /b 1)
gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -I"%~dp0include" "%~1" "%~dp0libcforge.a" -lm -o "%~dpn1.exe" || exit /b 1
"%~dpn1.exe"
