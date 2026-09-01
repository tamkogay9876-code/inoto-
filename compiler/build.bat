@echo off
REM Build script for Inoto Compiler (Windows)

echo Building Inoto Compiler...

REM Create build directory
if not exist build mkdir build
cd build

REM Generate build files with CMake
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

REM Build the project
cmake --build . --config Release

REM Check if build was successful
if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Executable: build\Release\inotoc.exe
) else (
    echo Build failed!
    cd ..
    exit /b 1
)

cd ..