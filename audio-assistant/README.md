# Audio Assistant - Phase 1: Core Audio Streaming

A C++ desktop application for real-time audio streaming with Qt6 GUI and WebSocket-based pub/sub architecture.

## Overview

This is Phase 1 of the Real-Time AI Assistant project, implementing the core audio streaming functionality. The system captures audio from the microphone, routes it through an observer pattern, and transmits it via WebSocket to a pub/sub server for distribution to multiple clients.

## Architecture

```
┌──────────────────────────────────┐
│   C++ Desktop Application        │
│                                  │
│  ┌────────────────────────────┐ │
│  │   Audio Capture Thread     │ │
│  │   (PortAudio)              │ │
│  └───────────┬────────────────┘ │
│              │                   │
│              ▼                   │
│  ┌────────────────────────────┐ │
│  │   Observer Pattern         │ │
│  │   (AudioObserver)          │ │
│  └───────────┬────────────────┘ │
│              │                   │
│              ▼                   │
│  ┌────────────────────────────┐ │
│  │   WebSocket Client         │ │
│  │   (Qt WebSockets)          │ │
│  └───────────┬────────────────┘ │
│              │                   │
└──────────────┼───────────────────┘
               │ TCP/WebSocket
               ▼
┌──────────────────────────────────┐
│   C++ WebSocket Server           │
│                                  │
│  ┌────────────────────────────┐ │
│  │   Pub/Sub Broker           │ │
│  │   (Message Router)         │ │
│  └────────────────────────────┘ │
└──────────────────────────────────┘
```

## Features

### Implemented
- Low-latency audio capture using PortAudio
- Observer pattern for audio data distribution
- Qt6-based GUI with audio controls and connection status
- WebSocket client with auto-reconnect and exponential backoff
- Pub/Sub client for topic-based messaging
- WebSocket server with pub/sub broker
- Thread-safe message routing
- Latency measurement and monitoring

### Success Criteria
- End-to-end latency < 100ms
- Stable WebSocket connections with auto-reconnect
- Thread-safe concurrent audio processing

## Technology Stack

- **Language:** C++17
- **Build System:** CMake 3.20+
- **GUI Framework:** Qt 6.x
- **Audio:** PortAudio
- **Networking:** Qt WebSockets, Boost.Asio
- **JSON:** nlohmann/json
- **Testing:** Google Test

## Project Structure

```
audio-assistant/
├── CMakeLists.txt          # Main build configuration
├── README.md               # This file
├── .gitignore              # Git ignore patterns
├── src/
│   ├── main.cpp            # Application entry point
│   ├── audio/              # Audio capture components
│   │   ├── AudioCapture.h/.cpp      # PortAudio wrapper
│   │   └── AudioObserver.h/.cpp     # Observer pattern
│   ├── network/            # Network communication
│   │   ├── WebSocketClient.h/.cpp   # WebSocket client
│   │   └── PubSubClient.h/.cpp      # Pub/Sub client
│   ├── server/             # Server components
│   │   ├── PubSubBroker.h/.cpp      # Message broker
│   │   └── PubSubServer.h/.cpp      # WebSocket server
│   ├── ui/                 # Qt GUI components
│   │   ├── MainWindow.h/.cpp        # Main window
│   │   └── MainWindow.ui            # Qt Designer UI file
│   └── utils/              # Utility classes
│       ├── Logger.h         # Logging utility
│       └── Base64.h         # Base64 encoding/decoding
├── tests/                  # Test suite
│   ├── CMakeLists.txt
│   ├── AudioCaptureTest.cpp
│   ├── PubSubBrokerTest.cpp
│   └── IntegrationTest.cpp
└── third_party/            # External dependencies
```

## Building

### Prerequisites

#### Windows
```bash
# Install dependencies via vcpkg
vcpkg install qt6 boost-asio portaudio openssl nlohmann-json gtest
```

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get install \
    cmake \
    g++ \
    qt6-base-dev \
    qt6-websockets-dev \
    libboost-all-dev \
    portaudio19-dev \
    libssl-dev \
    nlohmann-json3-dev \
    libgtest-dev
```

#### macOS
```bash
brew install cmake qt@6 boost portaudio openssl nlohmann-json googletest
```

### Build Steps

```bash
# Clone the repository
cd audio-assistant

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build .

# Run tests
ctest --output-on-failure

# Run the application
./AudioAssistant

# Run the server (in a separate terminal)
./AudioServer
```

### CMake Options

```bash
# Debug build
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Specify Qt6 location (if not found automatically)
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64

# Enable verbose output
cmake --build . --verbose
```

## Usage

### Starting the Server

```bash
# Default port: 8080
./AudioServer
```

### Starting the Client

```bash
# Connect to ws://localhost:8080
./AudioAssistant
```

### GUI Controls

1. **Connection Status**: Shows WebSocket connection state (green = connected, red = disconnected)
2. **Latency Display**: Shows round-trip time to server in milliseconds
3. **Start Capture**: Begin capturing audio from microphone
4. **Stop Capture**: Stop audio capture
5. **Activity Log**: Real-time log of events and errors

### Configuration

Edit `src/main.cpp` to change server URL:

```cpp
auto pubSubClient = std::make_unique<network::PubSubClient>(
    "ws://your-server:8080"  // Change this
);
```

Edit `src/audio/AudioCapture.h` to change audio settings:

```cpp
struct AudioConfig {
    int sampleRate = 48000;      // Sample rate (Hz)
    int channels = 1;            // Number of channels (1=mono, 2=stereo)
    int framesPerBuffer = 512;   // Buffer size (smaller = lower latency)
    PaSampleFormat format = paInt16;  // Sample format
};
```

## Testing

### Running All Tests

```bash
cd build
ctest --output-on-failure
```

### Running Specific Tests

```bash
# Run only audio tests
./AudioAssistantTests --gtest_filter=AudioCaptureTest.*

# Run only broker tests
./AudioAssistantTests --gtest_filter=PubSubBrokerTest.*

# Run integration tests (requires hardware)
./AudioAssistantTests --gtest_filter=IntegrationTest.* --gtest_also_run_disabled_tests
```

### Test Coverage

- **AudioCaptureTest.cpp**: Unit tests for audio capture and observer pattern
- **PubSubBrokerTest.cpp**: Unit tests for pub/sub message broker
- **IntegrationTest.cpp**: End-to-end integration tests

Note: Some tests are disabled by default as they require audio hardware. Enable with `--gtest_also_run_disabled_tests`.

## Troubleshooting

### No Audio Device Found

```
[AudioCapture] No input device found
```

**Solution**: Ensure your system has a working microphone. Check audio settings in your OS.

### WebSocket Connection Failed

```
[WebSocketClient] Error: Connection refused
```

**Solution**: Ensure the server is running on the specified port (default: 8080).

### Port Already in Use

```
[PubSubServer] Bind error: Address already in use
```

**Solution**: Kill the process using port 8080 or change the port in the code.

### CMake Cannot Find Qt6

```
CMake Error: Could not find a package configuration file provided by "Qt6"
```

**Solution**: Set `CMAKE_PREFIX_PATH`:
```bash
cmake .. -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64
```

### PortAudio Errors on Linux

```
ALSA lib pcm.c:8526:(snd_pcm_recover) underrun occurred
```

**Solution**: This is a warning, not an error. Increase `framesPerBuffer` in AudioConfig to reduce underruns.

## Performance Tuning

### Reducing Latency

1. **Decrease audio buffer size**: Smaller `framesPerBuffer` (e.g., 256 or 128)
2. **Use low-latency audio API**: ASIO on Windows, JACK on Linux
3. **Optimize network**: Use localhost or low-latency network
4. **Disable audio processing**: Remove unnecessary processing in audio callback

### Improving Stability

1. **Increase buffer size**: Larger `framesPerBuffer` (e.g., 1024 or 2048)
2. **Enable reconnection**: Already implemented with exponential backoff
3. **Add error handling**: Wrap audio callbacks in try-catch blocks

## Next Steps (Future Phases)

- **Phase 2A**: Video streaming integration
- **Phase 2B**: RAG (Retrieval-Augmented Generation) system for document search
- **Phase 3A**: Privacy features (transcript hiding during screen sharing)
- **Phase 3B**: AI real-time suggestions using Claude API
- **Phase 3C**: Full system integration

## Contributing

This is Phase 1 of a multi-phase project. Follow the coding agent workflow:

1. Read `ARCHITECTURE_PHASE1.md` for detailed specifications
2. Follow the project plan in `PROJECT_PLAN.md`
3. Use the scaffolding created by `cpp-scaffold-architect` agent
4. Implement features according to the phase requirements
5. Write tests following TDD approach
6. Run code review agent before committing

## License

[Add your license here]

## Contact

[Add contact information]

## Acknowledgments

- PortAudio library for cross-platform audio I/O
- Qt6 framework for GUI and networking
- Boost.Asio for async networking
- nlohmann/json for JSON parsing
- Google Test for testing framework
