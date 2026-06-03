@echo off
REM Build and run gravity.exe using raylib
set "PROJECT_DIR=%~dp0"
set "RAYLIB_DIR=C:\Users\aleks\raylib-master"
set "RAYLIB_SRC=%RAYLIB_DIR%\src"
set "OUTPUT=%PROJECT_DIR%gravity.exe"

echo Building gravity.cpp...
g++ "%PROJECT_DIR%gravity.cpp" -I"%RAYLIB_SRC%" -L"%RAYLIB_SRC%" -lraylib -lopengl32 -lgdi32 -lwinmm -luser32 -lshell32 -o "%OUTPUT%"
if errorlevel 1 (
    echo.
    echo Build failed.
    pause
    exit /b 1
)

echo.
echo Build succeeded.
echo Running gravity.exe...
"%OUTPUT%"
