# Glance AI Assistant

A C++ desktop AI assistant with voice interaction capabilities.

## Features

- **Voice Capture**: Real-time audio capture from microphone using PortAudio
- **Speech Transcription**: Local transcription using Whisper.cpp (ggml-base.en model)
- **LLM Integration**: Send transcriptions to Ollama LLM endpoint
- **Qt6 GUI**: Professional desktop interface with audio visualization
- **Low Latency**: <2 second end-to-end response time
- **Standalone**: Distributable .exe with minimal dependencies

## Architecture

Phase 1 implements the core voice interaction loop:
1. Capture audio from microphone
2. Detect silence using Voice Activity Detection (VAD)
3. Transcribe speech locally with Whisper.cpp
4. Send transcription to Ollama LLM
5. Display response in GUI

## Prerequisites

### Windows
- Windows 10/11 (64-bit)
- Visual Studio 2022 with C++ Desktop Development workload
- CMake 3.20+
- vcpkg package manager

### Required Dependencies (installed via vcpkg)
- Qt6 (Base, Widgets, Multimedia)
- PortAudio
- nlohmann-json
- spdlog
- cpp-httplib
- Google Test

### External Dependencies
- Whisper.cpp (fetched automatically via CMake)
- Ollama LLM server (must be running locally)

## Build Instructions

### 1. Install vcpkg

```bash
cd C:\dev
git clone https://github.com/microsoft/vcpkg
cd vcpkg
bootstrap-vcpkg.bat
vcpkg integrate install
```

### 2. Set VCPKG_ROOT environment variable

```bash
setx VCPKG_ROOT "C:\dev\vcpkg"
```

### 3. Clone the repository

```bash
git clone <repository-url>
cd glance2
```

### 4. Install dependencies

```bash
vcpkg install --triplet x64-windows
```

### 5. Download Whisper model

The application will attempt to download the model automatically on first run.
Alternatively, manually download:

```bash
# Download ggml-base.en model (74MB)
# URL: https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin
# Place in: models/ggml-base.en.bin
```

### 6. Configure CMake

```bash
cmake --preset=x64-windows
```

### 7. Build

```bash
cmake --build build --config Release
```

### 8. Run

```bash
build\Release\glance.exe
```

## Running the Application

### 1. Start Ollama Server

Before running Glance, start the Ollama LLM server:

```bash
ollama serve
```

The server should be accessible at `http://0.0.0.0:8080/api/llm-text`

### 2. Launch Glance

```bash
build\Release\glance.exe
```

### 3. Usage

1. Click "Start Recording"
2. Speak into your microphone
3. Stop speaking for 1.5 seconds (silence detection)
4. View transcription in the "Transcription" panel
5. View LLM response in the "LLM Response" panel
6. Click "Clear" to reset the display
7. Click "Settings" to configure audio, VAD, and LLM parameters

## Configuration

Settings are stored in `%APPDATA%/Glance/glance.ini`

Key settings:
- **VAD Threshold**: -40 dB (adjust for microphone sensitivity)
- **Silence Duration**: 1.5 seconds (time to wait before transcription)
- **LLM Endpoint**: `http://0.0.0.0:8080/api/llm-text`
- **Whisper Threads**: 4 (CPU cores for transcription)

## Testing

### Run unit tests

```bash
cmake --build build --config Release --target glance_tests
ctest --test-dir build --config Release
```

## Project Structure

```
glance2/
├── src/
│   ├── audio/           # Audio capture (PortAudio)
│   ├── transcription/   # Whisper.cpp integration
│   ├── network/         # HTTP client (Ollama)
│   ├── core/            # Application logic
│   ├── ui/              # Qt6 GUI
│   └── utils/           # Utilities
├── tests/
│   └── unit/            # Unit tests
├── models/              # Whisper model files
├── resources/           # Icons and resources
└── docs/                # Documentation
```

## Troubleshooting

### "Failed to load Whisper model"
- Ensure `models/ggml-base.en.bin` exists
- Check model file size (~74MB)
- Try downloading manually from HuggingFace

### "LLM request failed"
- Ensure Ollama server is running (`ollama serve`)
- Check endpoint in Settings matches Ollama port
- Verify firewall isn't blocking connections

### "No microphone found"
- Check microphone is connected and enabled in Windows
- Try selecting a different device in Settings
- Ensure PortAudio drivers are installed

### Build errors
- Verify VCPKG_ROOT environment variable is set
- Ensure all vcpkg dependencies are installed
- Check Visual Studio 2022 is installed with C++ workload

## Performance

Target metrics (Phase 1):
- Audio capture latency: <50ms
- Transcription latency: <500ms
- HTTP request latency: <1000ms
- Total end-to-end: <2000ms
- Memory usage: <500MB

## License

MIT License - see LICENSE file for details

## Contributing

Phase 1 is the foundation. Future phases will add:
- Streaming transcription
- GPU acceleration
- Multi-language support
- Conversation history
- Cloud LLM fallback

## Credits

- [Whisper.cpp](https://github.com/ggerganov/whisper.cpp) by Georgi Gerganov
- [PortAudio](http://www.portaudio.com/) by Ross Bencina and Phil Burk
- [cpp-httplib](https://github.com/yhirose/cpp-httplib) by Yuji Hirose
- [nlohmann/json](https://github.com/nlohmann/json) by Niels Lohmann
- [spdlog](https://github.com/gabime/spdlog) by Gabi Melman
- [Qt6](https://www.qt.io/) by The Qt Company

## Support

For issues and questions, see ARCHITECTURE_PHASE1.md for detailed documentation.
