@echo off
REM build.bat - Build script for CUDA Image Processor (Windows)

echo.
echo ==========================================
echo CUDA Image Processor - Build Script
echo ==========================================
echo.

REM Check if build directory exists
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

REM Create output directory
if not exist "data\output" (
    echo Creating data\output directory...
    mkdir data\output
)

REM Check for CUDA installation
nvcc --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CUDA compiler (nvcc) not found!
    echo Please install CUDA Toolkit and add it to PATH
    pause
    exit /B 1
)

echo CUDA Toolkit found:
nvcc --version
echo.

REM Try CMake first (preferred)
cmake --version >nul 2>&1
if errorlevel 0 (
    echo Building with CMake...
    cd build
    cmake .. -G "Visual Studio 16 2019"
    cmake --build . --config Release
    cd ..
    echo.
    echo Build successful!
    echo Executable: build\Release\cuda_image_processor.exe
    goto end
)

REM Fallback to direct CUDA compilation
echo Using direct CUDA compilation...
cd build
nvcc -c -arch=sm_75 --std=c++17 -I..\include ..\src\cuda_kernels.cu
if errorlevel 1 (
    echo CUDA compilation failed
    pause
    exit /B 1
)

REM Compile C++ files
cl /std:c++17 /O2 /I..\include /c ..\src\main.cpp ..\src\image_processor.cpp ..\src\image_utils.cpp
if errorlevel 1 (
    echo C++ compilation failed
    pause
    exit /B 1
)

REM Link
link cuda_kernels.obj main.obj image_processor.obj image_utils.obj cudart.lib -out:cuda_image_processor.exe
if errorlevel 1 (
    echo Linking failed
    pause
    exit /B 1
)

cd ..
echo.
echo Build successful!
echo Executable: build\cuda_image_processor.exe

:end
echo.
echo You can now run the program with:
echo   build\cuda_image_processor.exe --help
echo   build\cuda_image_processor.exe --test
pause
