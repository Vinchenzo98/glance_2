# Audio Assistant - Quick Start Guide

## 🚀 Installation
Install Dependencies

## Windows (using vcpkg):
bash vcpkg install qt6 boost portaudio openssl nlohmann-json gtest

## Linux (Ubuntu/Debian):
bashsudo apt-get install qt6-base-dev qt6-websockets-dev libboost-all-dev \
portaudio19-dev libssl-dev nlohmann-json3-dev libgtest-dev

# macOS (Homebrew):
bashbrew install qt@6 boost portaudio openssl nlohmann-json googletest

# 🔨 Build
bash cd C:\Users\vinny\Desktop\glance2\audio-assistant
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