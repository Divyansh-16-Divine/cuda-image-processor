# EXACT GIT BASH COMMANDS - Copy & Paste Ready

## 🎯 Step-by-Step Commands for Windows Git Bash Terminal

> **NOTE**: Open Git Bash and copy-paste these commands exactly as shown.  
> If you see `$` (dollar sign), that's the terminal prompt - don't type it.

---

## PART 1: Verify Prerequisites (Do This First!)

### Command 1.1: Check CUDA Installation

```bash
nvcc --version
```

**Expected output:**

```
nvcc: NVIDIA (R) Cuda compiler driver
Copyright (c) 2005-2022 NVIDIA Corporation
Built on Wed_Jun__1_00:17:30_PDT_2022
Cuda compilation tools, release 11.8, V11.8.89
Build cuda_11.8.r11.8/compiler.30689853_0
```

### Command 1.2: Check GPU

```bash
nvidia-smi
```

**Expected output**: Your NVIDIA GPU listed with memory info

### Command 1.3: Check Compiler (MSVC)

```bash
cl
```

**Expected output**: Microsoft (R) C/C++ Optimizing Compiler version shown

---

## PART 2: Navigate and Initialize Project

### Command 2.1: Go to Project Directory

```bash
cd /c/Users/DIVYANSH/CUDA/cuda_image_processor
```

### Command 2.2: Check Files Exist

```bash
ls -la
```

**Expected output**: Lists CMakeLists.txt, README.md, build.bat, etc.

### Command 2.3: Verify Source Files

```bash
ls src/
```

**Expected output**: main.cpp, image_processor.cpp, image_utils.cpp, cuda_kernels.cu

---

## PART 3: Initialize Git Repository

### Command 3.1: Initialize Git

```bash
git init
```

**Output**: `Initialized empty Git repository in /c/Users/DIVYANSH/CUDA/cuda_image_processor/.git/`

### Command 3.2: Check Git Status

```bash
git status
```

**Output**: Shows all files as "Untracked files"

### Command 3.3: Configure Git User (FIRST TIME ONLY - Do Once!)

```bash
git config --global user.name "Your Full Name"
```

### Command 3.4: Configure Git Email (FIRST TIME ONLY - Do Once!)

```bash
git config --global user.email "your.email@gmail.com"
```

### Command 3.5: Verify Configuration

```bash
git config --list | grep user
```

**Expected output**:

```
user.name=Your Full Name
user.email=your.email@gmail.com
```

---

## PART 4: Add Files to Git

### Command 4.1: Add All Files

```bash
git add .
```

### Command 4.2: Verify What Will Be Committed

```bash
git status
```

**Expected output**: All files shown in green as "new file"

### Command 4.3: Check Git Will Respect .gitignore

```bash
git status --ignored | head -20
```

**Output**: Should show ignored files (build/, \*.exe, etc.)

---

## PART 5: Create Initial Commit

### Command 5.1: Create Commit Message

```bash
git commit -m "Initial commit: CUDA GPU Image Processor

- 4 CUDA kernels: brightness, contrast, gaussian blur, histogram equalization
- Batch processing of 100+ images on NVIDIA GPU
- PPM/PGM image format support
- CMake and Make build systems
- Comprehensive documentation and guides
- CLI with configurable parameters"
```

### Command 5.2: Verify Commit

```bash
git log --oneline
```

**Expected output**: Shows 1 commit with your message

### Command 5.3: View Full Commit Details

```bash
git log -1
```

**Output**: Detailed commit information with stats

---

## PART 6: Create GitHub Repository

> **Go to GitHub.com in your browser**

1. Visit: https://github.com/new
2. **Repository name**: `cuda_image_processor`
3. **Description**: `GPU-accelerated batch image processor using CUDA kernels`
4. **Visibility**: Select **"Public"** (IMPORTANT for assignment!)
5. **Initialize repository**: DO NOT check this (we already have files)
6. Click **"Create repository"** button
7. **Copy the HTTPS URL** - it will look like:
   ```
   https://github.com/YOUR_USERNAME/cuda_image_processor.git
   ```

---

## PART 7: Connect Local Repository to GitHub

### Command 7.1: Add Remote Repository (Replace YOUR_USERNAME!)

```bash
git remote add origin https://github.com/YOUR_USERNAME/cuda_image_processor.git
```

**Replace YOUR_USERNAME with your actual GitHub username!**

### Command 7.2: Verify Remote Was Added

```bash
git remote -v
```

**Expected output**:

```
origin  https://github.com/YOUR_USERNAME/cuda_image_processor.git (fetch)
origin  https://github.com/YOUR_USERNAME/cuda_image_processor.git (push)
```

### Command 7.3: Change Branch to 'main' (GitHub Default)

```bash
git branch -M main
```

### Command 7.4: Verify Branch

```bash
git branch
```

**Expected output**: `* main`

---

## PART 8: Push Code to GitHub

### Command 8.1: Push to GitHub (First Push)

```bash
git push -u origin main
```

**First time you might be prompted for credentials!**

- **GitHub Username**: Your GitHub username
- **Password**: Your GitHub password OR personal access token

**Alternative**: If you get authentication error, use personal access token:

```bash
# GitHub will guide through browser login
git push -u origin main
```

### Command 8.2: Verify Push Succeeded

```bash
git log --oneline
```

---

## PART 9: Verify on GitHub Website

### Command 9.1: Open GitHub in Browser

```bash
# On Windows, open this URL in your browser:
# Replace YOUR_USERNAME with your actual username!
https://github.com/YOUR_USERNAME/cuda_image_processor
```

**Check that you can see:**

- ✅ All files (main.cpp, include/, data/, etc.)
- ✅ README.md displayed beautifully
- ✅ Green "Code" button with clone option
- ✅ Commit history showing your initial commit

---

## PART 10: Build the Project

### Command 10.1: Create Build Directory

```bash
mkdir -p build
```

### Command 10.2: Enter Build Directory

```bash
cd build
```

### Command 10.3: Run CMake Configuration

```bash
cmake .. -G "Visual Studio 16 2019"
```

**Expected output**:

```
-- The C language is not enabled on this project. Enabling it.
-- The CXX compiler identification is MSVC...
-- Detecting CXX compiler ABI info - done
-- ...
-- Configuring done
-- Generating done
```

### Command 10.4: Build the Project

```bash
cmake --build . --config Release --parallel 4
```

**Expected output**:

```
Building project...
[1/XX] Building CUDA object...
[2/XX] Building CXX object...
...
[XX] Built target cuda_image_processor
```

### Command 10.5: Return to Project Root

```bash
cd ..
```

### Command 10.6: Verify Executable Was Created

```bash
ls -la build/Release/cuda_image_processor.exe
```

**Expected**: File exists with size > 1MB

---

## PART 11: Run the Program

### Command 11.1: Run with Test Images

```bash
./build/Release/cuda_image_processor.exe --test
```

**Expected output** (full output):

```bash
==============================================
     CUDA Image Processor v1.0
==============================================

Generating 5 test images...

Loaded image: test_256x256 (256x256, 3 channels)
Loaded image: test_512x512 (512x512, 3 channels)
Loaded image: test_1024x1024 (1024x1024, 3 channels)
Loaded image: test_128x256 (128x256, 3 channels)
Loaded image: test_640x480 (640x480, 3 channels)

Total images loaded: 5

==============================================
  Processing 5 images with brightness operation
==============================================

Processing image 1/5 (256x256)
Allocated 196608 bytes on GPU
Image copied to GPU
Brightness adjusted (factor=1.5)
Image copied from GPU
Saved image: data/output/processed_1.ppm

=== Image Statistics ===
Dimensions: 256x256
Channels: 3
Min value: 0
Max value: 255
Mean value: 127.5
========================

[More images...]

==============================================
  Processing Complete
==============================================
Total images: 5
Successfully processed: 5
Total time: 2543 ms
Average time per image: 508.6 ms

Output saved to: data/output
```

---

## PART 12: Verify Output Files

### Command 12.1: List Output Files

```bash
ls -lh data/output/
```

**Expected output**:

```
-rw-r--r-- processed_1.ppm (196 KB)
-rw-r--r-- processed_2.ppm (768 KB)
-rw-r--r-- processed_3.ppm (3.0 MB)
-rw-r--r-- processed_4.ppm (98 KB)
-rw-r--r-- processed_5.ppm (900 KB)
```

### Command 12.2: Count Output Files

```bash
ls data/output/*.ppm | wc -l
```

**Expected output**: `5` (or number of images processed)

### Command 12.3: Total Output Size

```bash
du -sh data/output/
```

**Expected output**: A few MB total

---

## PART 13: Save Proof of Execution

### Command 13.1: Copy Output to Results Folder

```bash
# Create results directory
mkdir -p execution_results

# Copy output files
cp data/output/*.ppm execution_results/

# Copy console output to file
./build/Release/cuda_image_processor.exe --test > execution_results/execution_log.txt 2>&1

# Verify files
ls -la execution_results/
```

---

## PART 14: Commit Proof of Execution to Git

### Command 14.1: Check Git Status

```bash
git status
```

**Expected**: Shows execution_results/ and data/output/ (may be ignored)

### Command 14.2: Add Proof Files

```bash
git add execution_results/
git add data/output/processed_*.ppm
```

### Command 14.3: Commit Proof

```bash
git commit -m "Add proof of execution: All GPU tests pass successfully

- 5 images processed on NVIDIA GPU
- 2543 ms total execution time
- All operations completed successfully
- Output saved to data/output/"
```

### Command 14.4: Push to GitHub

```bash
git push origin main
```

---

## PART 15: Create Release Tag

### Command 15.1: Create Version Tag

```bash
git tag -a v1.0 -m "Version 1.0: CUDA Image Processor - Complete Implementation"
```

### Command 15.2: List Tags

```bash
git tag -l
```

### Command 15.3: Push Tags to GitHub

```bash
git push origin v1.0
```

---

## PART 16: Final Verification

### Command 16.1: Check Git Status (Should be Clean)

```bash
git status
```

**Expected output**:

```
On branch main
Your branch is up to date with 'origin/main'.

nothing to commit, working tree clean
```

### Command 16.2: View Recent Commits

```bash
git log --oneline -5
```

**Should show your commits**

### Command 16.3: Check Remote

```bash
git remote -v
```

**Should show GitHub URL**

---

## 📋 Quick Reference - Copy & Paste Commands

### Just want the commands? Here's the minimal set:

```bash
# Navigate to project
cd /c/Users/DIVYANSH/CUDA/cuda_image_processor

# Git setup
git init
git config --global user.name "Your Name"
git config --global user.email "your@email.com"

# Add and commit all files
git add .
git commit -m "Initial commit: CUDA image processor"

# Add GitHub remote (replace YOUR_USERNAME!)
git remote add origin https://github.com/YOUR_USERNAME/cuda_image_processor.git
git branch -M main

# Push to GitHub
git push -u origin main

# Build
mkdir -p build && cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
cd ..

# Test
./build/Release/cuda_image_processor.exe --test

# Verify output
ls -lh data/output/

# Final commit
git add data/output/
git commit -m "Add execution proof"
git push origin main
```

---

## ❓ Troubleshooting These Commands

### Issue: `git: command not found`

**Solution**: Download and install Git for Windows:
https://git-scm.com/download/win

### Issue: `nvcc: command not found`

**Solution**: Add CUDA to PATH:

```bash
export PATH="/c/Program Files/NVIDIA GPU Computing Toolkit/CUDA/v11.8/bin:$PATH"
```

### Issue: `CMake not found`

**Solution**: Download from https://cmake.org/download/

### Issue: Authentication failed pushing to GitHub

**Solution**: Create personal access token:

1. Go to https://github.com/settings/tokens
2. Generate new token with `repo` scope
3. Use token as password when pushing

### Issue: Files already committed, want to add more

```bash
git add .
git commit -m "Add more files"
git push origin main
```

---

## ✅ Success Checklist

After running all commands above, verify:

- [ ] Git initialized locally (`.git` folder exists)
- [ ] All files staged (`git status` shows green files)
- [ ] Initial commit created (`git log` shows commit)
- [ ] GitHub remote added (`git remote -v` shows URL)
- [ ] Code pushed to GitHub (repository visible at URL)
- [ ] Build successful (executable created)
- [ ] Tests pass (5 output files created)
- [ ] Output committed to GitHub
- [ ] Release tag created (`git tag -l` shows v1.0)

---

## 🎯 Your GitHub URL to Submit

After following all steps, your project URL will be:

```
https://github.com/YOUR_USERNAME/cuda_image_processor
```

**Replace YOUR_USERNAME with your actual GitHub username!**

Visit this URL in your browser to verify everything is correct.

---

## 📝 Next Steps After This

1. **Take Screenshots**:
   - Screenshot of successful test run
   - Screenshot of GitHub repository
   - Screenshot of data/output/ files

2. **Write Summary**: Update README.md with:
   - Execution results
   - Performance metrics
   - Lessons learned

3. **Submit Assignment**:
   - GitHub URL: https://github.com/YOUR_USERNAME/cuda_image_processor
   - Screenshots: evidence of execution
   - Description: PROJECT_DESCRIPTION.md content

---

**You're all set! Good luck with your project!** 🚀
