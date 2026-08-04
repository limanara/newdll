@echo off
setlocal
where cmake >nul 2>nul || (echo CMake nao encontrado. Instale Visual Studio 2022 com CMake.& pause & exit /b 1)
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build
if errorlevel 1 exit /b 1
cmake --build build --config Release
if errorlevel 1 exit /b 1
echo DLL criada em build\Release\CPMClient.dll
pause
