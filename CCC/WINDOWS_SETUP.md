# COMPILATION & RUN INSTRUCTIONS FOR WINDOWS

## 📋 Prerequisites

You need one of the following C++ compilers installed:

### Option 1: MinGW (Recommended for Windows)
Download from: https://www.mingw-w64.org/

```bash
# Check if installed
g++ --version
```

### Option 2: Microsoft Visual C++ (MSVC)
Part of Visual Studio or Visual Studio Build Tools

### Option 3: Clang for Windows
Download from: https://releases.llvm.org/download.html

---

## 🔧 Setup for Windows

### Step 1: Check Your Compiler
Open Command Prompt or PowerShell:

```powershell
# For GCC/MinGW
g++ --version

# For MSVC
cl

# For Clang
clang --version
```

If none work, install MinGW or Visual Studio.

### Step 2: Navigate to Project Directory

```powershell
# Using path from your setup
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"
```

---

## 🏗️ Compilation Methods

### Method 1: Direct Compilation (Easiest)

#### Using MinGW/GCC
```bash
g++ -std=c++17 -o optimal_game_strategy.exe optimal_game_strategy.cpp
```

#### Using MSVC
```bash
cl /std:latest optimal_game_strategy.cpp
```

### Method 2: Using Makefile

First, ensure you have `make` installed:

```bash
# Check if make is available
make --version

# If not, you can install it:
# Option A: Via Chocolatey (if installed)
choco install make

# Option B: Via MinGW installation
```

Then run:
```bash
# Build everything
make

# Run main program
make run

# Run analysis program
make run-analysis
```

### Method 3: Using CMake (If Preferred)

Create `CMakeLists.txt`:
```cmake
cmake_minimum_required(VERSION 3.10)
project(OptimalGameStrategy)

set(CMAKE_CXX_STANDARD 17)

add_executable(optimal_game_strategy optimal_game_strategy.cpp)
add_executable(analysis_and_utilities analysis_and_utilities.cpp)
```

Then:
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

## ▶️ Running the Programs

### After Compilation

#### From Command Prompt/PowerShell
```bash
# Run main program
optimal_game_strategy.exe

# Run analysis program
analysis_and_utilities.exe

# Or with full path
"C:\Users\vybhav\OneDrive\Desktop\CCC\optimal_game_strategy.exe"
```

#### From Visual Studio Code

Add to `.vscode/tasks.json`:
```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "compile",
            "command": "g++",
            "args": [
                "-std=c++17",
                "-o",
                "optimal_game_strategy.exe",
                "optimal_game_strategy.cpp"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        },
        {
            "label": "run",
            "command": "optimal_game_strategy.exe",
            "group": {
                "kind": "test",
                "isDefault": true
            },
            "dependsOn": ["compile"]
        }
    ]
}
```

Then press `Ctrl+Shift+B` to build, and `Ctrl+Shift+D` to run.

---

## 📝 Complete Windows Setup Guide

### Step-by-Step

#### 1. Install MinGW (If needed)
- Download from: https://www.mingw-w64.org/
- Run installer
- Select components you need
- Add to PATH

#### 2. Verify Installation
```powershell
g++ --version
```

#### 3. Navigate to Project
```powershell
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"
```

#### 4. Compile (Choose one method)

**Simple:**
```bash
g++ -std=c++17 optimal_game_strategy.cpp -o game.exe
```

**With optimization:**
```bash
g++ -std=c++17 -O2 optimal_game_strategy.cpp -o game.exe
```

**Both programs:**
```bash
g++ -std=c++17 optimal_game_strategy.cpp -o game.exe
g++ -std=c++17 analysis_and_utilities.cpp -o analysis.exe
```

#### 5. Run
```powershell
.\game.exe
.\analysis.exe
```

---

## ⚙️ Compilation Flags Explained

```bash
g++ -std=c++17 -o output.exe input.cpp
     ^^^^^^^^^^    ^^^^^^^   ^^^^^^
     C++ version   Output    Input file
```

### Common Flags

| Flag | Meaning | Example |
|------|---------|---------|
| `-std=c++17` | Use C++17 standard | `g++ -std=c++17 file.cpp` |
| `-o` | Output file name | `-o myprogram.exe` |
| `-Wall` | Show all warnings | `g++ -Wall file.cpp` |
| `-O2` | Optimization level 2 | `g++ -O2 file.cpp` |
| `-g` | Debug info | `g++ -g file.cpp` |

### Recommended Compilation
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o game.exe optimal_game_strategy.cpp
```

---

## 🐛 Common Windows Issues & Solutions

### Issue: "g++ is not recognized"
**Solution**: MinGW not installed or not in PATH
```bash
# Check PATH
echo %PATH%

# If MinGW is installed but not in PATH:
# 1. Find MinGW installation directory (e.g., C:\MinGW\bin)
# 2. Add to PATH:
set PATH=%PATH%;C:\MinGW\bin
# (Permanent: System Properties → Environment Variables)
```

### Issue: "No such file"
**Solution**: Wrong directory
```bash
# List files to verify you're in right folder
dir

# Then navigate correctly
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"
```

### Issue: Permission denied when running .exe
**Solution**: Run in PowerShell with correct syntax
```powershell
# Correct way
.\optimal_game_strategy.exe

# Or full path
& "C:\Users\vybhav\OneDrive\Desktop\CCC\optimal_game_strategy.exe"
```

### Issue: "Long filename or invalid syntax"
**Solution**: Use quotes for paths with spaces
```bash
# Correct
g++ -o "my program.exe" "my file.cpp"

# Incorrect (will fail)
g++ -o my program.exe my file.cpp
```

---

## 📦 Installing MinGW on Windows

### Using Online Installer
1. Go to: https://sourceforge.net/projects/mingw-w64/files/
2. Download the latest online installer
3. Run installer and select:
   - Version: Latest (e.g., 11.2.0)
   - Architecture: x86_64
   - Threads: posix
   - Exception: seh
4. Install to: `C:\mingw64` (recommended)
5. Add to PATH: `C:\mingw64\bin`
6. Verify: Open new Command Prompt and type `g++ --version`

### Using Chocolatey (If you have it)
```bash
choco install mingw
```

---

## 🎯 Quick Reference

### In Windows Command Prompt:
```bash
# Navigate
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"

# Compile
g++ -std=c++17 -o game.exe optimal_game_strategy.cpp

# Run
game.exe
```

### In PowerShell:
```powershell
# Navigate
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"

# Compile
g++ -std=c++17 -o game.exe optimal_game_strategy.cpp

# Run
.\game.exe
```

### In VS Code Terminal:
```bash
# Compile and run in one command
g++ -std=c++17 -o game.exe optimal_game_strategy.cpp && .\game.exe
```

---

## 🔗 Using in Visual Studio Code

### Setup VS Code for C++
1. Install C++ Extension by Microsoft
2. Create `.vscode\c_cpp_properties.json`:
```json
{
    "configurations": [
        {
            "name": "Win32",
            "includePath": [
                "${workspaceFolder}/**"
            ],
            "defines": [
                "_DEBUG",
                "UNICODE",
                "_UNICODE"
            ],
            "compilerPath": "C:\\mingw64\\bin\\g++.exe",
            "cStandard": "c17",
            "cppStandard": "c++17",
            "intelliSenseMode": "gcc-x64"
        }
    ],
    "version": 4
}
```

### Create Launch Configuration
Create `.vscode\launch.json`:
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "(gdb) Launch",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/optimal_game_strategy.exe",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "externalConsole": true,
            "MIMode": "gdb",
            "miDebuggerPath": "C:\\mingw64\\bin\\gdb.exe",
            "preLaunchTask": "compile",
            "setupCommands": [
                {
                    "description": "Enable pretty-printing for gdb",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ]
        }
    ]
}
```

---

## ✅ Verification Checklist

- [ ] C++ compiler installed (`g++ --version` works)
- [ ] Project files in correct directory
- [ ] Can navigate to directory in terminal
- [ ] Can compile without errors
- [ ] Executable runs and produces output
- [ ] All test cases pass

---

## 📞 Windows-Specific Notes

1. **Executable extension**: Windows requires `.exe` extension
2. **Path separators**: Use `\` or `/` in command line (both work)
3. **Quotes for spaces**: Always quote paths with spaces
4. **Line endings**: Windows uses `\r\n`, C++ handles automatically
5. **Backslash escaping**: Not needed in command line, only in strings

---

## 🎓 Example Complete Workflow

```powershell
# 1. Open PowerShell or Command Prompt

# 2. Navigate to project
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"

# 3. Verify files exist
dir

# 4. Compile
g++ -std=c++17 -o optimal_game.exe optimal_game_strategy.cpp

# 5. Verify executable created
dir *.exe

# 6. Run
.\optimal_game.exe

# Expected Output:
# [===== OPTIMAL GAME STRATEGY ===== ]
# [Test Case 1: Simple Example]
# Coins: 8 15 3 7
# Maximum score for Player 1: 22
# ... (more output) ...
```

---

**You're ready to go! 🚀**

If you have issues, check:
1. Is g++ installed? (`g++ --version`)
2. Are files in the right place? (`dir`)
3. Can you compile? (`g++ -std=c++17 optimal_game_strategy.cpp`)
4. Can you run? (`.\a.exe` or `.\optimal_game_strategy.exe`)
