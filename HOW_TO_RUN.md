# How to Run the Audio Assistant Application

This guide will walk you through building and running the Real-Time AI Assistant Audio Streaming application.

---

## Prerequisites

Before building the application, ensure you have the following dependencies installed:

### Required Tools
- **CMake** 3.20 or higher
- **C++ Compiler** with C++17 support:
  - Windows: Visual Studio 2019+ or MinGW-w64
  - Linux: GCC 7+ or Clang 5+
  - macOS: Xcode 10+ or Clang 5+

### Required Libraries

#### 1. Qt 6.x
**Windows:**
```bash
# Download Qt installer from https://www.qt.io/download
# Install Qt 6.x with the following components:
# - Qt 6.x for Desktop
# - Qt WebSockets
# - Qt Network
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install qt6-base-dev qt6-websockets-dev
```

**macOS (Homebrew):**
```bash
brew install qt@6
```

#### 2. Boost Libraries
**Windows:**
```bash
# Download from https://www.boost.org/
# Or use vcpkg:
vcpkg install boost-system boost-thread boost-asio
```

**Linux:**
```bash
sudo apt-get install libboost-all-dev
```

**macOS:**
```bash
brew install boost
```

#### 3. PortAudio
**Windows:**
```bash
# Download from http://www.portaudio.com/
# Or use vcpkg:
vcpkg install portaudio
```

**Linux:**
```bash
sudo apt-get install portaudio19-dev
```

**macOS:**
```bash
brew install portaudio
```

#### 4. OpenSSL
**Windows:**
```bash
# Download from https://slproweb.com/products/Win32OpenSSL.html
# Or use vcpkg:
vcpkg install openssl
```

**Linux:**
```bash
sudo apt-get install libssl-dev
```

**macOS:**
```bash
brew install openssl
```

#### 5. nlohmann/json
**Windows:**
```bash
vcpkg install nlohmann-json
```

**Linux:**
```bash
sudo apt-get install nlohmann-json3-dev
```

**macOS:**
```bash
brew install nlohmann-json
```

#### 6. Google Test (for testing)
**Windows:**
```bash
vcpkg install gtest
```

**Linux:**
```bash
sudo apt-get install libgtest-dev
```

**macOS:**
```bash
brew install googletest
```

---

## Building the Application

### Step 1: Navigate to Project Directory
```bash
cd C:\Users\vinny\Desktop\glance2\audio-assistant
```

### Step 2: Create Build Directory
```bash
mkdir build
cd build
```

### Step 3: Configure with CMake

**Windows (Visual Studio):**
```bash
cmake .. -G "Visual Studio 16 2019" -A x64
```

**Windows (MinGW):**
```bash
cmake .. -G "MinGW Makefiles"
```

**Linux/macOS:**
```bash
cmake ..
```

**With vcpkg (Windows):**
```bash
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
```

### Step 4: Build
```bash
cmake --build . --config Release
```

Or for Debug build:
```bash
cmake --build . --config Debug
```

**Expected Output:**
- `AudioAssistant.exe` (or `AudioAssistant` on Linux/macOS) - Client application
- `AudioServer.exe` (or `AudioServer` on Linux/macOS) - Server application

---

## Running the Application

### Step 1: Start the Server

Open a **first terminal** and run:

**Windows:**
```bash
cd C:\Users\vinny\Desktop\glance2\audio-assistant\build
.\AudioServer.exe
```

**Linux/macOS:**
```bash
cd ~/Desktop/glance2/audio-assistant/build
./AudioServer
```

**Expected Output:**
```
[PubSubServer] Server started on port 8080
[PubSubServer] Waiting for connections...
```

### Step 2: Start the Client Application

Open a **second terminal** and run:

**Windows:**
```bash
cd C:\Users\vinny\Desktop\glance2\audio-assistant\build
.\AudioAssistant.exe
```

**Linux/macOS:**
```bash
cd ~/Desktop/glance2/audio-assistant/build
./AudioAssistant
```

**Expected Output:**
- A Qt window will open with the title "Audio Streaming Assistant"
- You should see "Status: Connected" (green) if the server connection is successful

---

## Using the Application

### Main Window Interface

The application window has three main sections:

#### 1. Connection Status
- **Status Label**: Shows connection status (Connected/Disconnected)
  - Green = Connected to server
  - Red = Disconnected
- **Latency Label**: Shows current network latency in milliseconds

#### 2. Audio Controls
- **Start Capture Button**: Begins capturing audio from your microphone
- **Stop Capture Button**: Stops audio capture

#### 3. Activity Log
- Shows real-time log messages of application activity
- Timestamps for all events
- Connection status changes
- Audio capture start/stop events

### Step-by-Step Usage

1. **Verify Connection**
   - Ensure "Status: Connected" is displayed in green
   - Check that latency is showing (e.g., "Latency: 15 ms")

2. **Start Audio Capture**
   - Click the "Start Capture" button
   - You should see: `[timestamp] Audio capture started` in the log
   - Audio from your microphone will now be streamed to the server

3. **Monitor Activity**
   - Watch the activity log for real-time updates
   - Check latency values (target: < 100ms)

4. **Stop Audio Capture**
   - Click the "Stop Capture" button
   - You should see: `[timestamp] Audio capture stopped` in the log

---

## Running Tests

### Run All Tests
```bash
cd C:\Users\vinny\Desktop\glance2\audio-assistant\build
ctest --output-on-failure
```

### Run Specific Test
```bash
# Audio capture tests
ctest -R AudioCaptureTest --verbose

# Pub/Sub broker tests
ctest -R PubSubBrokerTest --verbose

# Integration tests
ctest -R IntegrationTest --verbose
```

### Run Tests with Detailed Output
```bash
ctest --verbose
```

**Expected Test Results:**
```
Test project C:/Users/vinny/Desktop/glance2/audio-assistant/build
    Start 1: AudioCaptureTest
1/3 Test #1: AudioCaptureTest .................   Passed    0.15 sec
    Start 2: PubSubBrokerTest
2/3 Test #2: PubSubBrokerTest .................   Passed    0.12 sec
    Start 3: IntegrationTest
3/3 Test #3: IntegrationTest ..................   Passed    1.23 sec

100% tests passed, 0 tests failed out of 3
```

---

## Troubleshooting

### Server Won't Start

**Problem:** Port already in use
```
Error: Address already in use
```

**Solution:**
1. Check if another instance is running:
   ```bash
   # Windows
   netstat -ano | findstr :8080

   # Linux/macOS
   lsof -i :8080
   ```
2. Kill the existing process or change the port in `PubSubServer.cpp`

---

### Client Can't Connect to Server

**Problem:** Connection refused
```
[WebSocketClient] Error: Connection refused
```

**Solutions:**
1. Ensure the server is running first
2. Check firewall settings:
   - Windows: Allow AudioServer.exe through Windows Firewall
   - Linux: `sudo ufw allow 8080`
3. Verify the URL in main.cpp: `ws://localhost:8080`

---

### No Audio Devices Found

**Problem:**
```
[AudioCapture] No input device found
```

**Solutions:**
1. Check if microphone is connected
2. Verify microphone permissions:
   - Windows: Settings > Privacy > Microphone
   - macOS: System Preferences > Security & Privacy > Microphone
   - Linux: Check ALSA/PulseAudio configuration
3. List available devices:
   ```cpp
   auto devices = AudioCapture::getInputDevices();
   for (const auto& device : devices) {
       std::cout << device << std::endl;
   }
   ```

---

### High Latency

**Problem:** Latency > 100ms

**Solutions:**
1. Reduce buffer size in `AudioCapture.h`:
   ```cpp
   int framesPerBuffer = 256; // Instead of 512
   ```
2. Check network connection (if running on different machines)
3. Close other applications using audio
4. Use wired network instead of WiFi

---

### CMake Can't Find Dependencies

**Problem:**
```
CMake Error: Could not find Qt6
```

**Solutions:**

**For Qt:**
```bash
# Set Qt path
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64"
```

**For Boost:**
```bash
cmake .. -DBOOST_ROOT="C:/boost_1_82_0"
```

**For PortAudio:**
```bash
cmake .. -DPORTAUDIO_INCLUDE_DIR="C:/portaudio/include" -DPORTAUDIO_LIBRARY="C:/portaudio/lib/portaudio.lib"
```

---

## Testing Multiple Clients

To test with multiple clients streaming audio:

1. **Start the server** (Terminal 1):
   ```bash
   .\AudioServer.exe
   ```

2. **Start first client** (Terminal 2):
   ```bash
   .\AudioAssistant.exe
   ```

3. **Start second client** (Terminal 3):
   ```bash
   .\AudioAssistant.exe
   ```

4. **Start audio capture** on both clients
5. Monitor the server terminal for connection and message routing logs

---

## Performance Monitoring

### Measure End-to-End Latency

The client displays latency in the UI. Target is **< 100ms**.

### Check CPU Usage

**Windows:**
- Open Task Manager
- Look for AudioAssistant.exe and AudioServer.exe

**Linux:**
```bash
top -p $(pgrep AudioAssistant)
```

**macOS:**
```bash
top | grep AudioAssistant
```

### Memory Profiling

**Windows (Visual Studio):**
- Use Performance Profiler: Debug > Performance Profiler > Memory Usage

**Linux:**
```bash
valgrind --leak-check=full ./AudioAssistant
```

---

## Advanced Configuration

### Change Server Port

Edit `src/server/PubSubServer.cpp`:
```cpp
PubSubServer::PubSubServer(uint16_t port)
    : ioContext_(), port_(9000) { // Change from 8080 to 9000
```

Edit `src/main.cpp`:
```cpp
auto pubSubClient = std::make_unique<network::PubSubClient>(
    "ws://localhost:9000" // Change from 8080
);
```

### Adjust Audio Buffer Size

Edit `src/audio/AudioCapture.h`:
```cpp
struct AudioConfig {
    int sampleRate = 48000;
    int channels = 1;
    int framesPerBuffer = 256; // Smaller = lower latency, higher CPU
    PaSampleFormat format = paInt16;
};
```

### Enable Debug Logging

Edit `src/utils/Logger.h`:
```cpp
static void init(LogLevel level = LogLevel::DEBUG) { // Change from INFO
```

---

## Next Steps

After successfully running the application:

1. **Phase 1 Testing**
   - Verify latency < 100ms
   - Test with multiple clients
   - Run all unit tests

2. **Phase 2A Preparation**
   - Review video integration architecture
   - Plan WebRTC vs WebSocket for video

3. **Create Phase Summary**
   - Document completion status
   - Create SUMMARY_PHASE_1.md
   - Share results with team

---

## Getting Help

### Check Logs
- Server logs: Console output from AudioServer
- Client logs: Activity log in the GUI + console output

### Common Log Messages

**Success:**
```
[AudioCapture] Initialized successfully
[AudioCapture] Started capturing
[WebSocketClient] Connected
[PubSubClient] Subscribed to topic: audio-stream
```

**Errors:**
```
[AudioCapture] Failed to initialize: [error]
[WebSocketClient] Error: [error message]
[PubSubClient] Cannot publish: not connected
```

### Documentation
- Architecture: `ARCHITECTURE_PHASE1.md`
- Project Plan: `PROJECT_PLAN.md`
- Scaffolding Report: `PHASE1_SCAFFOLDING_COMPLETE.md`

---

## Summary Checklist

Before moving to Phase 2:

- [ ] Project builds without errors
- [ ] All tests pass
- [ ] Server starts successfully
- [ ] Client connects to server
- [ ] Audio capture works
- [ ] Latency < 100ms
- [ ] Multiple clients can connect
- [ ] Reconnection works after server restart
- [ ] No memory leaks detected
- [ ] Documentation is complete

---

**Project Location:** `C:\Users\vinny\Desktop\glance2\audio-assistant\`

**Quick Start:**
```bash
# Terminal 1
cd audio-assistant/build
.\AudioServer.exe

# Terminal 2
cd audio-assistant/build
.\AudioAssistant.exe
```

**Good luck with Phase 1! 🎵**
