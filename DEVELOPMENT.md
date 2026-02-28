# CUDA Image Processor Project - Installation and Development Guide

## Quick Start Guide

### Prerequisites

- NVIDIA GPU with compute capability 5.0+ (Maxwell or newer)
- CUDA Toolkit 11.0 or higher
- Visual Studio 2019+ or other C++17 compatible compiler
- CMake 3.18+ (optional but recommended)
- Git version 2.0+

### Step 1: Clone Repository

```bash
git clone https://github.com/YOUR_USERNAME/cuda_image_processor.git
cd cuda_image_processor
```

### Step 2: Verify CUDA Installation

```bash
# Check CUDA compiler
nvcc --version

# Check GPU
nvidia-smi
```

### Step 3: Build Project

**Option A - Windows (CMake):**

```bash
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
cd ..
```

**Option B - Windows (Batch Script):**

```bash
build.bat
```

**Option C - Linux/Mac (Bash Script):**

```bash
bash build.sh
```

### Step 4: Run Project

**Windows:**

```bash
build\Release\cuda_image_processor.exe --test
```

**Linux/Mac:**

```bash
./build/bin/cuda_image_processor --test
```

## Detailed Development Setup

### Windows Setup with Visual Studio

1. **Install Visual Studio 2019:**
   - Download from: https://visualstudio.microsoft.com/
   - Install "Desktop development with C++"

2. **Install CUDA Toolkit:**
   - Download from: https://developer.nvidia.com/cuda-downloads
   - Select Windows → x86_64 → Version → exe (local)
   - Run installer with Visual Studio integration

3. **Install CMake:**
   - Download from: https://cmake.org/download/
   - Add to PATH during installation

4. **Build with Visual Studio:**
   ```bash
   mkdir build
   cd build
   cmake .. -G "Visual Studio 16 2019"
   cmake --build . --config Release --parallel 8
   cd ..
   ```

### Linux Setup (Ubuntu 20.04+)

1. **Install CUDA Toolkit:**

   ```bash
   wget https://developer.download.nvidia.com/compute/cuda/11.8.0/local_installers/cuda_11.8.0_520.61.05_linux.run
   sudo sh cuda_11.8.0_520.61.05_linux.run
   ```

2. **Set environment variables:**

   ```bash
   export PATH=/usr/local/cuda/bin:$PATH
   export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH
   ```

3. **Install build tools:**

   ```bash
   sudo apt-get update
   sudo apt-get install build-essential cmake git
   ```

4. **Build project:**
   ```bash
   bash build.sh
   ```

### macOS Setup

1. **Install Xcode Command Line Tools:**

   ```bash
   xcode-select --install
   ```

2. **Install Homebrew:**

   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

3. **Install CUDA and CMake:**

   ```bash
   brew install cmake
   # Download CUDA from NVIDIA website for Mac
   ```

4. **Build project:**
   ```bash
   bash build.sh
   ```

## Project Directory Structure

```
cuda_image_processor/
│
├── include/                          # Header files
│   └── image_processor.h            # Main class definition
│
├── src/                             # Source code
│   ├── main.cpp                    # Program entry point (650 lines)
│   ├── image_processor.cpp         # GPU memory management (400 lines)
│   ├── image_utils.cpp             # Image I/O utilities (300 lines)
│   └── cuda_kernels.cu             # CUDA kernel implementations (300 lines)
│
├── data/                            # Data directory
│   ├── input/                      # Input images (upload your images here)
│   └── output/                     # Processed output images (auto-created)
│
├── build/                           # Build output (generated)
│   ├── bin/                        # Linux/Mac executables
│   ├── Release/                    # Windows executables
│   └── obj/                        # Object files
│
├── scripts/                         # Utility scripts
│   ├── generate_sample_data.py     # Generate test images
│   └── batch_process.sh            # Batch processing helper
│
├── CMakeLists.txt                  # CMake build configuration
├── Makefile                        # Make build (alternative)
├── build.sh                        # Build script for Linux/Mac
├── run.sh                          # Run script for Linux/Mac
├── build.bat                       # Build script for Windows
├── run.bat                         # Run script for Windows
├── README.md                       # Usage guide (this file)
├── PROJECT_DESCRIPTION.md          # Detailed project analysis
├── DEVELOPMENT.md                  # Development guidelines
├── LICENSE                         # MIT License
├── .gitignore                      # Git ignore file
└── .gitattributes                  # Git attributes
```

## File Purpose Summary

| File                  | Lines | Purpose                                     |
| --------------------- | ----- | ------------------------------------------- |
| `main.cpp`            | 650   | CLI argument parsing, batch processing loop |
| `image_processor.cpp` | 400   | GPU memory allocation, CUDA API calls       |
| `image_utils.cpp`     | 300   | PPM file I/O, test image generation         |
| `cuda_kernels.cu`     | 300   | 4 GPU kernels for image processing          |
| `image_processor.h`   | 100   | Class and function declarations             |

**Total: ~1,750 lines of production code**

## Compilation Process

### CMake Compilation

```
CMakeLists.txt
     ↓
cmake .. ─→ CMakeCache.txt, Makefile
     ↓
cmake --build . ─→ Object files (.obj)
     ↓
Linker ─→ cuda_image_processor.exe
```

### Direct CUDA Compilation (Windows)

```
nvcc -c cuda_kernels.cu ─→ cuda_kernels.obj
cl main.cpp ─→ main.obj
cl image_processor.cpp ─→ image_processor.obj
cl image_utils.cpp ─→ image_utils.obj

link *.obj cudart.lib ─→ cuda_image_processor.exe
```

## Running Examples

### Test with Generated Images

```bash
# Generate 5 test images
cuda_image_processor --test

# Output: data/output/processed_1.ppm through processed_5.ppm
```

### Process with Custom Brightness

```bash
cuda_image_processor --test --operation brightness --factor 1.8
```

### Batch Process Folder

```bash
cuda_image_processor --input my_photos --output enhanced --operation blur --factor 2.0
```

### Generate Large Batch

```bash
cuda_image_processor --generate 50 --operation contrast --factor 1.5
```

## Debugging

### Enable Debug Output

```bash
# Windows (with debug symbols)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Linux/Mac
cmake .. -DCMAKE_BUILD_TYPE=Debug
make VERBOSE=1
```

### CUDA Debugging Tools

```bash
# With NVIDIA Nsight:
# Open Visual Studio → Debug → Launch with NVIDIA Nsight

# Command line:
compute-sanitizer ./cuda_image_processor --test

#With gdb on Linux:
gdb ./cuda_image_processor
```

### Common Issues and Solutions

| Issue                        | Solution                           |
| ---------------------------- | ---------------------------------- |
| `nvcc: command not found`    | Add CUDA/bin to PATH               |
| `cudart.lib not found`       | Add CUDA/lib/x64 to library path   |
| `Error: No devices detected` | Install NVIDIA driver, update CUDA |
| `Out of memory`              | Reduce image size with `--factor`  |
| `CMake configuration fails`  | Delete build/ and retry            |

## Performance Profiling

### NVIDIA Profiler (Linux)

```bash
# Generate profile
nvprof ./cuda_image_processor --test

# Analyze output
nvvp
```

### Windows Performance Analysis

```bash
# With Visual Studio debugger
# Tools → Graphics Debugger → Start Graphics Debugging

# Or with NVIDIA Nsight:
# Launch Nsight with cuda_image_processor as target
```

### Key Metrics to Monitor

- GPU utilization: Should be >90%
- Memory bandwidth: Check against PCIe max (12-16 GB/s)
- Kernel execution time: Should be <100ms for typical image
- Memory transfer time: H2D and D2H symmetrical

## Code Style Guidelines

This project follows Google C++ Style Guide:

- **Naming**: `snake_case` for variables, `CamelCase` for classes
- **Indentation**: 4 spaces (not tabs)
- **Line length**: Max 100 characters
- **Comments**: Doxygen-style for functions

**Example:**

```cpp
// Perform histogram equalization on image
//
// Args:
//   imgData: Input/output image data structure
//
// Returns:
//   true if successful, false on error
bool ImageProcessor::histogramEqualization(ImageData* imgData) {
    // Implementation
}
```

## Testing Checklist

Before submitting:

- [ ] Code compiles without warnings
- [ ] All 5 test images process successfully
- [ ] Output files created in data/output/
- [ ] Timing statistics printed
- [ ] No memory leaks (check with valgrind/Dr. Memory)
- [ ] README.md matches actual usage
- [ ] PROJECT_DESCRIPTION.md is complete
- [ ] All source files include headers
- [ ] .gitignore prevents binary commits

## Publishing to GitHub

### Initial Setup

```bash
# Initialize git
git init
git add .
git commit -m "Initial commit: CUDA image processor"

# Add remote
git remote add origin https://github.com/YOUR_USERNAME/cuda_image_processor.git
git branch -M main
git push -u origin main
```

### Regular Workflow

```bash
# Make changes
git add src/main.cpp
git commit -m "Add feature: GPU histogram equalization"
git push

# Create release
git tag -a v1.0 -m "Version 1.0: Initial release"
git push origin v1.0
```

### .gitignore Verification

Verify build artifacts won't be committed:

```bash
git status --ignored
```

## Continuous Integration (GitHub Actions)

Optional: Setup automated builds

Create `.github/workflows/build.yml`:

```yaml
name: Build and Test
on: [push, pull_request]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Build
        run: bash build.sh
```

## Documentation Standards

All code should include:

1. **File header**: Project, copyright, purpose
2. **Function comments**: Parameters, return values, exceptions
3. **Inline comments**: Complex logic, non-obvious code
4. **Type documentation**: Class members should be documented

## Release Checklist

Before final submission:

- [ ] All features implemented
- [ ] Code passes style check
- [ ] Comprehensive README.md
- [ ] PROJECT_DESCRIPTION.md with lessons learned
- [ ] Proof of execution screenshots saved
- [ ] Version tagged in git
- [ ] Public repository URL works
- [ ] Download/clone works from clean directory
- [ ] Build from scratch succeeds
- [ ] Program runs with --test flag

## Support & Resources

- CUDA Documentation: https://docs.nvidia.com/cuda/
- CUDA Code Samples: https://github.com/NVIDIA/cuda-samples
- StackOverflow tag: [cuda]
- NVIDIA Forums: https://forums.developer.nvidia.com/

## Next Steps

1. Push to GitHub: `git push`
2. Submit URL in assignment
3. Add execution screenshots to README
4. Optionally: Create GitHub Pages documentation
5. Optionally: Add CI/CD pipeline with GitHub Actions

---

Questions? Check PROJECT_DESCRIPTION.md for detailed technical explanation.
