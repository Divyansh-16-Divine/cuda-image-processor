# CUDA Image Processor - Windows Git Bash Setup Guide

## Complete Step-by-Step Commands for Git Bash Terminal

### Prerequisites Check

Before running any commands, verify your system has the required tools:

```bash
# Check Git installation
git --version
# Expected: git version 2.x.x or higher

# Check CUDA
nvcc --version
# Expected: release 11.x, V11.x

# Check GPU driver
nvidia-smi
# Expected: NVIDIA-SMI xxx

# Check compiler (MSVC)
cl
# Or check DevToolset availability
```

### Step 1: Navigate to Project Directory

```bash
# Change to CUDA workspace
cd /c/Users/DIVYANSH/CUDA/cuda_image_processor

# Verify directory structure
ls -la
# Should show: include/ src/ data/ build/ scripts/ *.md files

# List source files
ls -la src/
# Should show: main.cpp, image_processor.cpp, image_utils.cpp, cuda_kernels.cu
```

### Step 2: Initialize Git Repository

```bash
# Initialize git in project directory
git init

# Show git initialization
git status
# Expected: On branch master, no commits yet
```

### Step 3: Configure Git User (First Time Only)

```bash
# Set global git config (one-time setup)
git config --global user.name "Your Name"
git config --global user.email "your.email@example.com"

# Verify configuration
git config --global user.name
git config --global user.email

# Or configure just for this project (local config)
git config user.name "Your Name"
git config user.email "your.email@example.com"
```

### Step 4: Add All Files to Git

```bash
# Show files that will be added
git status

# Add all files (respects .gitignore rules)
git add .

# Verify what will be committed
git status
# Expected: All files show as "new file"

# View staged changes
git diff --cached --name-only
```

### Step 5: Create Initial Commit

```bash
# Commit with descriptive message
git commit -m "Initial commit: CUDA GPU image processor with 4 kernels"

# View commit
git log --oneline
# Expected: One commit with message

# View commit details
git log -p
# Shows full diff of changes
```

### Step 6: Create GitHub Repository

**Online on GitHub.com:**

1. Go to https://github.com/new
2. Enter repository name: `cuda_image_processor`
3. Select "Private" or "Public"
4. DO NOT initialize with README (we have one)
5. Click "Create repository"
6. Copy the repository URL (HTTPS or SSH)

**Example URL:**

```
https://github.com/YOUR_USERNAME/cuda_image_processor.git
```

### Step 7: Add Remote Repository

```bash
# Add remote origin pointing to GitHub
git remote add origin https://github.com/YOUR_USERNAME/cuda_image_processor.git

# Verify remote was added
git remote -v
# Expected: both fetch and push URLs shown

# Change branch name to 'main' (GitHub default)
git branch -M main

# View branch information
git branch -a
# Expected: * main
```

### Step 8: Push to GitHub

```bash
# Push code to GitHub
git push -u origin main
# First time will show: "Branch 'main' set up to track 'origin/main'"
# May need GitHub authentication

# Verify push succeeded
git log --oneline -5
git remote -v

# Check GitHub: Visit https://github.com/YOUR_USERNAME/cuda_image_processor
```

### Step 9: Build Project

```bash
# Navigate to project root
pwd
# Should show: /c/Users/DIVYANSH/CUDA/cuda_image_processor

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake ..
# Expected: Configuration complete, Generators set

# Build the project
cmake --build . --config Release --parallel 4
# Expected: "Built target cuda_image_processor"

# Check executable
ls -la Release/ bin/
# or Windows command: dir Release\

cd ..
```

### Step 10: Run Program

```bash
# Run with test images
./build/Release/cuda_image_processor.exe --test
# or on Windows path style:
build\Release\cuda_image_processor.exe --test

# Expected output:
# ==============================================
#      CUDA Image Processor v1.0
# ==============================================
# Generating 5 test images...
# [Processing details...]
# ==============================================
#   Processing Complete
# ==============================================
# Total images: 5
# Successfully processed: 5
# Total time: XXXX ms

# Verify output files created
ls -la data/output/
# Should show: processed_1.ppm, processed_2.ppm, etc.
```

### Step 11: Commit Build Success

```bash
# View current status
git status
# May show: data/output/ as untracked (will be ignored by .gitignore)

# Check what would be committed
git add .
git status

# Commit successful build
git commit -m "Build successful: All tests pass"

# or if nothing new to commit
git status
# Expected: "nothing to commit, working tree clean"
```

### Step 12: Push Updates

```bash
# Add any new changes
git add .

# Check status
git status

# Commit
git commit -m "Add execution logs and test results"

# Push to GitHub
git push origin main

# Verify on GitHub website
# Visit: https://github.com/YOUR_USERNAME/cuda_image_processor
```

### Step 13: Create Release/Tag

```bash
# Create version tag
git tag -a v1.0 -m "Release v1.0: Complete CUDA image processor"

# List tags
git tag -l

# Push tags to GitHub
git push origin v1.0

# Or push all tags
git push origin --tags

# Create GitHub Release (optional)
# Go to GitHub → Releases → Create release from tag
```

## Common Git Commands Reference

### Check Status

```bash
git status                          # Current status
git log --oneline -10              # Last 10 commits
git diff                           # Untracked changes
git diff --cached                  # Staged changes
```

### Make Changes

```bash
git add src/main.cpp               # Stage specific file
git add .                          # Stage all changes
git commit -m "Message"            # Commit staged changes
git push origin main               # Push to GitHub
```

### Undo Changes

```bash
git checkout -- file.cpp           # Discard changes in file
git reset HEAD file.cpp            # Unstage file
git revert <commit>                # Undo commit (new commit)
git reset --soft HEAD~1            # Undo last commit, keep changes
```

### Branching (Optional)

```bash
git checkout -b feature/blur       # Create new branch
git checkout main                  # Switch to main
git merge feature/blur             # Merge branch
git branch -d feature/blur         # Delete branch
```

## Sample Complete Session

```bash
# 1. Navigate to project
cd /c/Users/DIVYANSH/CUDA/cuda_image_processor

# 2. Check status
git status

# 3. Add all files
git add .

# 4. Initial commit
git commit -m "Initial commit: CUDA GPU image processor

- 4 CUDA kernels: brightness, contrast, blur, histogram
- Batch processing of multiple images
- PPM image format support
- CMake build system
- Comprehensive documentation"

# 5. Add remote (replace with your GitHub URL)
git remote add origin https://github.com/YOUR_USERNAME/cuda_image_processor.git
git branch -M main

# 6. Push to GitHub
git push -u origin main

# 7. Verify on GitHub
# Visit: https://github.com/YOUR_USERNAME/cuda_image_processor

# 8. View commit
git log -1 --stat
```

## Troubleshooting

### Issue: "fatal: not a git repository"

```bash
# Solution: Initialize git
git init
git config user.name "Name"
git config user.email "email@example.com"
```

### Issue: "fatal: Authentication failed"

```bash
# Solution: Use GitHub token or setup SSH Key
# Option 1: Use HTTPS with token
git clone https://TOKEN@github.com/USERNAME/REPO.git

# Option 2: Setup SSH key
ssh-keygen -t ed25519 -C "email@example.com"
# Add public key to GitHub Settings → SSH Keys
```

### Issue: "error: failed to push some refs"

```bash
# Solution: Pull changes first
git pull origin main --rebase
git push origin main
```

### Issue: "Your branch is ahead of 'origin/main'"

```bash
# Solution: Push changes
git push origin main
```

## Verification Checklist

After completing all steps:

- [ ] Project directory contains all files
- [ ] `git status` shows "nothing to commit, working tree clean"
- [ ] `git remote -v` shows GitHub URL
- [ ] Repository visible on GitHub.com
- [ ] README.md, PROJECT_DESCRIPTION.md visible on GitHub
- [ ] Source files visible in src/ folder on GitHub
- [ ] Can clone repository: `git clone REPO_URL`
- [ ] Program builds from clean clone
- [ ] Program runs with `--test` flag
- [ ] Output files created in data/output/

## Next Steps

1. **Test Clone**: Verify repo can be cloned fresh

   ```bash
   cd /tmp
   git clone https://github.com/YOUR_USERNAME/cuda_image_processor.git test_clone
   cd test_clone
   bash build.sh
   ./build/bin/cuda_image_processor --test
   ```

2. **Create Execution Proof**:

   ```bash
   # Take screenshot of console output
   # Save to: screenshots/execution_proof.png
   # Add to README
   ```

3. **Document Results**:

   ```bash
   # Update README with execution results
   # Edit PROJECT_DESCRIPTION.md with lessons learned
   git add .
   git commit -m "Add execution proof and finalize documentation"
   git push origin main
   ```

4. **Submit Assignment**:
   - URL: https://github.com/YOUR_USERNAME/cuda_image_processor
   - Evidence: data/output/\*.ppm files
   - Description: PROJECT_DESCRIPTION.md

---

## Complete Final Verification

```bash
# Final status check
cd /c/Users/DIVYANSH/CUDA/cuda_image_processor
echo "=== Directory Structure ==="
tree /L 2
echo ""
echo "=== Git Status ==="
git status
echo ""
echo "=== Remote Config ==="
git remote -v
echo ""
echo "=== Recent Commits ==="
git log --oneline -5
echo ""
echo "=== File Count ==="
find . -type f ! -path "./build/*" -o ! -path "./.git/*" | wc -l
```

**You're ready to submit!** 🎉
