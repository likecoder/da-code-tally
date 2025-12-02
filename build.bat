@echo off
setlocal enabledelayedexpansion

:: Code Tally Build Script
:: Usage: build.bat [debug|release] [clean]

:: Default configuration
set BUILD_TYPE=Release
set CLEAN_BUILD=0
set GENERATOR="Visual Studio 16 2019"
set PLATFORM="x64"

:: Parse command line arguments
for %%i in (%*) do (
    if /i "%%i"=="debug" set BUILD_TYPE=Debug
    if /i "%%i"=="release" set BUILD_TYPE=Release
    if /i "%%i"=="clean" set CLEAN_BUILD=1
)

:: Check if CMake is available
cmake --version >nul 2>&1
if errorlevel 1 (
    echo Error: CMake is not installed or not in PATH
    exit /b 1
)

:: Create build directory
if not exist build mkdir build
cd build

:: Clean build if requested
if %CLEAN_BUILD% equ 1 (
    echo Cleaning build directory...
    rd /s /q . 2>nul
    mkdir build
    cd build
)

:: Generate build files
echo Generating build files with CMake...
cmake .. -G %GENERATOR% -A %PLATFORM% -DCMAKE_BUILD_TYPE=%BUILD_TYPE%
if errorlevel 1 (
    echo Error: CMake configuration failed
    exit /b 1
)

:: Build project
echo Building project...
cmake --build . --config %BUILD_TYPE%
if errorlevel 1 (
    echo Error: Build failed
    exit /b 1
)

:: Build tests
echo Building tests...
cmake --build . --config %BUILD_TYPE% --target test_code_tally
if errorlevel 1 (
    echo Warning: Tests build failed
)

:: Run tests if available
if exist "tests\%BUILD_TYPE%\test_code_tally.exe" (
    echo Running tests...
    "tests\%BUILD_TYPE%\test_code_tally.exe"
    if errorlevel 1 (
        echo Tests failed
    ) else (
        echo Tests passed
    )
)

:: Return to root directory
cd ..

echo Build completed successfully!
echo Binaries are in: build/bin/%BUILD_TYPE%
