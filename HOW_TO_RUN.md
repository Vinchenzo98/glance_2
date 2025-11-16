# Audio Assistant - Quick Start Guide

## 🚀 Installation
### Pre requesites

CMake 
https://cmake.org/download/

Git
https://git-scm.com/install/



## Windows Install:

### Windows Specific Packages

**C++ compiler - VSCode, Visual Studio**
https://code.visualstudio.com/docs/languages/cpp

**vcpkg**
https://learn.microsoft.com/en-us/vcpkg/get_started/get-started?pivots=shell-powershell

**Chocholatley**
https://chocolatey.org/install

**Ninja**
https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages
choco install ninja


### C++ Compiler
#### LLVM/Clang Compiler

Download and install LLVM (includes Clang)
`https://github.com/llvm/llvm-project/releases`

**OR**
#### via winget
```winget install --id=LLVM.LLVM```

**OR**
#### Add to SYSTEM PATH in env variables
`C:/Program Files/LLVM/bin`

#### CMAKELIST.txt
**Ensure Cmake has been run in the project and copy below into CMAKELIST.txt**

- C Compiler: ```set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang.exe")```
- C++ Compiler: ```set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang++.exe")```


Ensure LLVM is installed at this location, or update the paths in [audio-assistant/CMakeLists.txt](audio-assistant/CMakeLists.txt).

### Installation

```vcpkg install qt boost portaudio openssl nlohmann-json gtest```

**Note:** This will take 15-30 minutes as Qt and dependencies are built from source.


# 🔨 Build
bash cd C:\path\to\project\glance2\audio-assistant
mkdir build && cd build
cmake ..
cmake --build . --config Release

# ▶️ Run
Terminal 1 - Start Server:
bash.\AudioServer.exe
Terminal 2 - Start Client:
bash.\AudioAssistant.exe

# 🎙️ Using the App

Check Connection - Status should show green "Connected"
Click "Start Capture" - Begin streaming audio
Click "Stop Capture" - End streaming

Target Latency: < 100ms

# 🐛 Common Issues
Port Already in Use
bash# Windows
netstat -ano | findstr :8080


# Kill process or change port in PubSubServer.cpp
Can't Connect to Server

# Start server first

Check firewall (allow port 8080)
Verify URL: ws://localhost:8080

# No Audio Device

Check microphone is connected
Grant microphone permissions
Verify device in system settings

# High Latency (>100ms)

Reduce buffer size in AudioCapture.h (try 256 instead of 512)
Use wired network
Close other audio applications

CMake Can't Find Qt
bashcmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64"

# ✅ Testing
bash# Run all tests
ctest --output-on-failure

# Run specific test
ctest -R AudioCaptureTest --verbose

# 📝 Success Checklist

 Server starts without errors
 Client connects (green status)
 Audio capture works
 Latency < 100ms
 All tests pass


Need Help? Check logs in console output and Activity Log panel.