@echo off
echo ======================================================
echo    Algorithm Visualizer - Build Script
echo ======================================================
echo.

:: Check for cmake
where cmake >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] CMake not found. Install from https://cmake.org/download/
    pause & exit /b 1
)

echo [1/3] Configuring project (downloading SFML if needed)...
if not exist build mkdir build
cd build

:: Try MinGW first
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release >nul 2>&1
if %errorlevel% neq 0 (
    echo       MinGW not found, trying default generator...
    cmake .. -DCMAKE_BUILD_TYPE=Release
)
if %errorlevel% neq 0 (
    echo [ERROR] CMake configuration failed.
    cd ..
    pause & exit /b 1
)

echo [2/3] Building (this may take a few minutes first time)...
cmake --build . --config Release -j4
if %errorlevel% neq 0 (
    echo [ERROR] Build failed.
    cd ..
    pause & exit /b 1
)

echo [3/3] Done!
echo.
echo    Run: AlgoVisualizer.exe
echo.
cd ..

:: Auto-launch
if exist AlgoVisualizer.exe (
    echo Launching...
    start "" AlgoVisualizer.exe
) else (
    echo Executable not found in expected location.
)
pause
