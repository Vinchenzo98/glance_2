# Glance AI Assistant - Quick Start Guide

Get up and running with Glance in under 30 minutes!

## Prerequisites Checklist

Before you begin, ensure you have:

- [ ] Windows 10/11 (64-bit)
- [ ] Visual Studio 2022 installed
- [ ] CMake 3.20+ installed
- [ ] Git installed
- [ ] Python 3.6+ installed
- [ ] Internet connection (for downloading dependencies)

## Step-by-Step Setup (30 minutes)

### 1. Install vcpkg (5 minutes)

Open PowerShell as Administrator:

```powershell
# Create dev directory
New-Item -ItemType Directory -Path C:\dev -Force
cd C:\dev

# Clone vcpkg
git clone https://github.com/microsoft/vcpkg
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Integrate with system
.\vcpkg integrate install

# Set environment variable
[System.Environment]::SetEnvironmentVariable('VCPKG_ROOT', 'C:\dev\vcpkg', 'User')

# Restart PowerShell for env var to take effect
```

### 2. Install Ollama (5 minutes)

Download and install Ollama from: https://ollama.ai/download

After installation, start Ollama server:

```powershell
# Start Ollama server (keep this running)
ollama serve
```

In a new terminal, pull a model (e.g., llama2):

```powershell
ollama pull llama2
```

### 3. Clone Glance Repository (1 minute)

```powershell
cd C:\Users\$env:USERNAME\Projects
git clone <repository-url> glance2
cd glance2
```

### 4. Install Dependencies via vcpkg (10-15 minutes)

This step takes the longest on first run:

```powershell
# Make sure VCPKG_ROOT is set
echo $env:VCPKG_ROOT  # Should show: C:\dev\vcpkg

# Install all dependencies
C:\dev\vcpkg\vcpkg install --triplet x64-windows

# This installs: Qt6, PortAudio, nlohmann-json, spdlog, cpp-httplib, gtest
# First time: 10-15 minutes
# Subsequent builds: <1 minute (cached)
```

### 5. Download Whisper Model (2-3 minutes)

```powershell
# Run model download script
python scripts\download_model.py

# Verify model downloaded
dir models\ggml-base.en.bin  # Should show ~74 MB file
```

### 6. Build Glance (5 minutes)

```powershell
# Configure CMake
cmake --preset=x64-windows

# Build Release version
cmake --build build --config Release

# Expected output: build\Release\glance.exe
```

### 7. Run Glance! (30 seconds)

```powershell
# Make sure Ollama is running in another terminal
# ollama serve

# Launch Glance
.\build\Release\glance.exe
```

## First Use

1. **Check Status Bar**: Should show "Ready"
2. **Click "Start Recording"**
3. **Speak into your microphone**: "Hello, can you introduce yourself?"
4. **Stop speaking for 1.5 seconds** (VAD triggers)
5. **Watch**:
   - Transcription appears in "Transcription" panel
   - Status bar shows "Waiting for LLM response..."
   - LLM response appears in "LLM Response" panel
6. **Done!** You just completed a full voice-to-AI loop

## Troubleshooting Quick Fixes

### "Failed to initialize PortAudio"
```powershell
# Check microphone is connected
# Go to Windows Settings > Sound > Input
# Enable microphone access for desktop apps
```

### "Failed to load Whisper model"
```powershell
# Re-download model
python scripts\download_model.py

# Or download manually:
# https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin
# Save to: models\ggml-base.en.bin
```

### "LLM request failed"
```powershell
# Ensure Ollama is running
ollama serve  # In separate terminal

# Check Ollama is accessible
curl http://0.0.0.0:8080/api/llm-text

# If port is wrong, change in Settings dialog
```

### "Missing DLL errors"
```powershell
# Copy Qt DLLs
cd build\Release
windeployqt glance.exe

# Copy PortAudio DLL
copy C:\dev\vcpkg\installed\x64-windows\bin\portaudio.dll .
```

### Build fails
```powershell
# Clean and rebuild
rm -r build
cmake --preset=x64-windows
cmake --build build --config Release
```

## Configuration Tips

### Settings Dialog (click "Settings" button)

**VAD Threshold**:
- Default: -40 dB
- Quiet room: -45 dB (more sensitive)
- Noisy room: -35 dB (less sensitive)

**Silence Duration**:
- Default: 1.5 seconds
- Quick responses: 1.0 second
- Longer thoughts: 2.0 seconds

**Whisper Threads**:
- Default: 4 threads
- More CPU cores: 8 threads (faster)
- Less CPU: 2 threads (slower but less CPU)

**LLM Endpoint**:
- Default: `http://0.0.0.0:8080/api/llm-text`
- Custom: Change if Ollama runs on different port

## Performance Expectations

With default settings (ggml-base.en model, 4 threads):

| Metric | Target | Typical |
|--------|--------|---------|
| Audio Latency | <50ms | 30ms |
| Transcription (3s audio) | <500ms | 300-400ms |
| HTTP Request | <1000ms | 200-800ms |
| Total End-to-End | <2000ms | 1000-1500ms |

## Testing

Run unit tests:

```powershell
# Run all tests
ctest --test-dir build --config Release --output-on-failure

# Run specific test
.\build\Release\glance_tests.exe --gtest_filter=AudioBufferTest.*
```

## Next Steps

- **Read ARCHITECTURE_PHASE1.md**: Understand the system design
- **Read BUILD.md**: Detailed build instructions and troubleshooting
- **Read PHASE1_SUMMARY.md**: Complete implementation details
- **Check README.md**: Full feature documentation

## Common Use Cases

### Voice Transcription Only
1. Start recording
2. Speak
3. Read transcription (ignore LLM response)

### Quick Q&A
1. Start recording
2. Ask question
3. Get answer in 1-2 seconds

### Conversation Mode
1. Keep recording enabled
2. Speak, wait for response
3. Speak again (continues conversation)

## Support

For detailed documentation:
- **Build Issues**: See `docs/BUILD.md`
- **Architecture**: See `ARCHITECTURE_PHASE1.md`
- **Implementation**: See `PHASE1_SUMMARY.md`

For bugs or questions:
- Check logs in `logs/glance.log`
- Run with verbose logging (check Logger.cpp)

---

**Estimated total setup time**: 30 minutes (first time)
**Subsequent builds**: <5 minutes

Enjoy using Glance AI Assistant! 🎙️🤖
