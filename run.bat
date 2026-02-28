@echo off
REM run.bat - Run script for CUDA Image Processor (Windows)

echo.
echo ==========================================
echo CUDA Image Processor - Run Script
echo ==========================================
echo.

REM Check if executable exists
if not exist "build\Release\cuda_image_processor.exe" (
    if not exist "build\cuda_image_processor.exe" (
        echo ERROR: Executable not found!
        echo Please build the project first using: build.bat
        pause
        exit /B 1
    )
)

REM Find the correct executable path
set EXECUTABLE=
if exist "build\Release\cuda_image_processor.exe" (
    set EXECUTABLE=build\Release\cuda_image_processor.exe
) else if exist "build\cuda_image_processor.exe" (
    set EXECUTABLE=build\cuda_image_processor.exe
)

REM Create output directory if it doesn't exist
if not exist "data\output" mkdir data\output

echo Running: %EXECUTABLE%
echo.

REM Run with command line arguments
if "%1"=="" (
    echo Running with 5 test images...
    %EXECUTABLE% --test
) else (
    %EXECUTABLE% %*
)

echo.
echo Output saved to: data\output\
pause
