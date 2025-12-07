# Quick Build Guide for Glance AI Assistant

## Prerequisites
- Windows 10/11
- Visual Studio 2022 with "Desktop development with C++" workload
- vcpkg package manager
- CMake 3.20+

## One-Time Setup

### 1. Install vcpkg (if not installed)
```powershell
cd C:\dev
git clone https://github.com/microsoft/vcpkg
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
```

### 2. Clone Glance Repository
```powershell
cd C:\Users\<YourUsername>\Desktop
git clone <repository-url> glance2
cd glance2
```

## Build Instructions

### Simple 3-Step Build

```powershell
# Step 1: Install dependencies (takes 15-30 minutes first time)
vcpkg install --triplet x64-windows

# Step 2: Configure CMake
cmake --preset=x64-windows

# Step 3: Build the application
cmake --build build --config Release
```

### Run the Application
```powershell
cd build\Release
.\glance.exe
```

## Troubleshooting

### Missing DLLs
If you get DLL errors when running, deploy Qt dependencies:
```powershell
cd build\Release
windeployqt glance.exe
```

### Build Errors
Clean and rebuild:
```powershell
rm -r -fo build
cmake --preset=x64-windows
cmake --build build --config Release
```

### CMake Can't Find vcpkg
Make sure vcpkg is properly integrated:
```powershell
cd C:\Users\vinny\vcpkg
.\vcpkg integrate install
```

## What's Included
- Audio capture using PortAudio
- Speech-to-text using Whisper.cpp
- Qt6-based graphical interface
- LLM integration via HTTP client
- All dependencies bundled

## Project Structure
```
glance2/
├── build/Release/glance.exe  ← Your executable
├── models/                    ← Whisper AI models
├── src/                       ← Source code
├── include/                   ← Headers
└── vcpkg.json                ← Dependencies config
```

## Development Build
For debugging:
```powershell
cmake --build build --config Debug
.\build\Debug\glance.exe
```

## Clean Build
To start fresh:
```powershell
rm -r -fo build, vcpkg_installed
vcpkg install --triplet x64-windows
cmake --preset=x64-windows
cmake --build build --config Release
```
