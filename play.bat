@echo off
setlocal
cd /d "%~dp0"
if not defined SFML_ROOT set "SFML_ROOT=C:\SFML-2.6.1"
set "PATH=%SFML_ROOT%\bin;%PATH%"
cmake -S . -B build -G "MinGW Makefiles" -DSFML_DIR="%SFML_ROOT%/lib/cmake/SFML" -DCMAKE_BUILD_TYPE=Release || goto fail
cmake --build build --parallel || goto fail
cd build
Frostbound.exe
if errorlevel 1 goto fail
exit /b 0
:fail
echo Verify CMake, SFML_ROOT, g++ and mingw32-make. See README.md.
pause
exit /b 1
