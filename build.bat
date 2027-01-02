@echo off
rem Builds all CForge libraries with GCC. Usage: build.bat [test]
setlocal enabledelayedexpansion
cd /d "%~dp0"
if not exist build mkdir build
if not exist lib mkdir lib
set FLAGS=-std=c11 -O2 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -Iinclude

for %%f in (src\*.c) do (
    gcc %FLAGS% -c %%f -o build\%%~nf.o || goto :fail
)
if exist libcforge.a del libcforge.a
del /q lib\*.a 2>nul
for %%f in (src\*.c) do (
    set N=%%~nf
    set DEPS=
    if !N!==queue set DEPS=build\deque.o
    if !N!==statistics set DEPS=build\arraylist.o
    if !N!==hypothesis set DEPS=build\distributions.o
    if !N!==matrixd set DEPS=build\algebra.o
    if !N!==matrix set DEPS=build\matrixd.o build\algebra.o
    if !N!==numeric set DEPS=build\matrixd.o build\algebra.o
    if !N!==dataframe set DEPS=build\numeric.o build\matrixd.o build\algebra.o
    ar rcs lib\lib!N!.a build\!N!.o !DEPS! || goto :fail
    ar rcs libcforge.a build\!N!.o || goto :fail
)
echo Libraries built in the lib folder, plus libcforge.a

if /i not "%~1"=="test" exit /b 0
for %%t in (tests\*.c) do (
    gcc %FLAGS% %%t libcforge.a -lm -o build\%%~nt.exe || goto :fail
    build\%%~nt.exe || goto :fail
)
exit /b 0

:fail
echo Build or test failed.
exit /b 1
