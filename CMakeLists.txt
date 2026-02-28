cmake_minimum_required(VERSION 3.18)
project(CUDAImageProcessor LANGUAGES CUDA CXX)

# Set CUDA standard BEFORE other settings
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set CUDA architecture (Turing for GTX 1650)
set(CMAKE_CUDA_ARCHITECTURES 75)

# Find CUDA toolkit components
find_package(CUDAToolkit REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Add source files
set(SOURCES
    src/main.cpp
    src/image_processor.cpp
    src/image_utils.cpp
    src/cuda_kernels.cu
)

# Add executable
add_executable(cuda_image_processor ${SOURCES})

# MSVC warning flags MUST go through host compiler for CUDA 13
if(MSVC)
    target_compile_options(cuda_image_processor PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:/W4>
        $<$<COMPILE_LANGUAGE:CUDA>:-Xcompiler="/W4">
    )
else()
    target_compile_options(cuda_image_processor PRIVATE -Wall -Wextra -O3)
endif()

# Link CUDA runtime and cudart
target_link_libraries(cuda_image_processor PRIVATE CUDA::cudart)

# Set output directory
set_target_properties(cuda_image_processor PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

message(STATUS "CUDA found at: ${CUDA_TOOLKIT_ROOT_DIR}")
message(STATUS "Building for CUDA architecture: 75")