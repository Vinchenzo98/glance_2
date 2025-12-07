🧰 1. Prerequisites

You must install the following:

CMake

https://cmake.org/download/

Git

https://git-scm.com/downloads

C++ Compiler Options

Use one of the following (recommended in order):

Visual Studio with MSVC
https://visualstudio.microsoft.com/downloads/

LLVM / Clang
https://github.com/llvm/llvm-project/releases

MinGW-w64 (if you prefer GCC on Windows)
https://www.mingw-w64.org/

🪟 2. Windows Setup
2.1. Required Packages
vcpkg (recommended)

Used to install audio + helper libraries.

Install guide:
https://learn.microsoft.com/en-us/vcpkg/get_started

Clone & bootstrap:

git clone https://github.com/microsoft/vcpkg
cd vcpkg
bootstrap-vcpkg.bat

Chocolatey (optional, but useful)

https://chocolatey.org/install

Ninja (faster CMake builds)

Install via Chocolatey:

choco install ninja


or download from:
https://github.com/ninja-build/ninja/releases

🎤 3. Install Project Dependencies

We need:

PortAudio → for microphone recording

Whisper.cpp → for on-device transcription

nlohmann-json (optional)

OpenSSL (optional, for networking features)

Install via vcpkg:
vcpkg install portaudio nlohmann-json openssl

Clone Whisper.cpp

Either include it as a submodule or download:

git clone https://github.com/ggerganov/whisper.cpp


Then download a model:

cd whisper.cpp/models
./download-ggml-model.sh base.en


Windows (PowerShell):

.\models\download-ggml-model.ps1 base.en

🖼️ 4. (Optional) GUI Framework Setup

If your desktop app includes a GUI, choose one:

Qt 6 (recommended)

Download installer:
https://www.qt.io/download-qt-installer-oss

Select:

Qt 6.x.x

QtCore / QtGui / QtWidgets (minimal needed)

OR use ImGui, SDL2, wxWidgets, or pure CLI.
⚙️ 5. Configure Your CMake Project

Here is the recommended CMakeLists.txt structure:

cmake_minimum_required(VERSION 3.25)
project(WhisperDesktopApp CXX)

set(CMAKE_CXX_STANDARD 17)

# vcpkg integration
set(CMAKE_TOOLCHAIN_FILE "C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake")

# PortAudio
find_package(portaudio CONFIG REQUIRED)

# Whisper.cpp
add_subdirectory(external/whisper.cpp)

add_executable(WhisperApp
    src/main.cpp
    src/AudioRecorder.cpp
    src/AudioRecorder.h
)

target_link_libraries(WhisperApp
    PRIVATE portaudio
    PRIVATE whisper
)

🔨 6. Build the Project
cd C:\path\to\WhisperDesktopApp
mkdir build && cd build
cmake .. -G Ninja
cmake --build . --config Release

▶️ 7. Run the App

Your app will record and transcribe:

./WhisperApp.exe


Typical flow inside app:

Start microphone capture

Save raw PCM audio (16 kHz recommended)

Pass audio buffer → Whisper

Receive transcription text

Display it on UI or save to file

📈 8. Recommended Audio Settings (for Whisper)
Setting	Value
Sample Rate	16,000 Hz
Channels	Mono
Format	16-bit PCM (signed)
Buffer Size	256–512 frames
🐛 9. Common Issues
PortAudio: No Audio Device

Ensure microphone permissions are enabled

Check Windows "Input device" settings

Try WASAPI instead of DirectSound

Whisper: Model Not Found

Ensure the model file exists:

./external/whisper.cpp/models/ggml-base.en.bin

CMake Cannot Find PortAudio

Use:

cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

🧪 10. Testing (optional)

Add tests using CTest:

ctest --output-on-failure

📝 Success Checklist

✔ Project builds
✔ Microphone records audio
✔ Whisper loads model
✔ Transcription appears
✔ Latency < 300–500ms (depends on model & hardware)

Want Me to Generate Code?

I can generate:

✅ AudioRecorder.cpp and AudioRecorder.h
✅ PortAudio recording loop
✅ Whisper transcription C++ code
✅ Full working main.cpp
✅ GUI version using Qt

Just say:
"Generate the full C++ example code" or
"Make a Qt GUI version"