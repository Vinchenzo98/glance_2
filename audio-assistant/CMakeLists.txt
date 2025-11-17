cmake_minimum_required(VERSION 3.20)

# Set toolchain file BEFORE project()
set(CMAKE_TOOLCHAIN_FILE "C:/Users/vinny/vcpkg/scripts/buildsystems/vcpkg.cmake")

# Compiler - Using Clang
set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang.exe")
set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang++.exe")

# Alternative: MinGW (commented out)
# set($ENV{CXX} "C:/MinGW/bin/g++.exe")
# set($ENV{CMAKE_C_COMPILER}  "C:/MinGW/bin/gcc.exe")


project(AudioAssistant VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# Enable Qt's automatic MOC, RCC, and UIC processing
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network WebSockets)
find_package(Boost REQUIRED COMPONENTS system thread)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

# PortAudio
find_library(PORTAUDIO_LIBRARY portaudio)
find_path(PORTAUDIO_INCLUDE_DIR portaudio.h)


# Source files
set(SOURCES
    src/main.cpp
    src/audio/AudioCapture.cpp
    src/audio/AudioObserver.cpp
    src/network/WebSocketClient.cpp
    src/network/PubSubClient.cpp
    src/ui/MainWindow.cpp
)

set(HEADERS
    src/audio/AudioCapture.h
    src/audio/AudioObserver.h
    src/network/WebSocketClient.h
    src/network/PubSubClient.h
    src/ui/MainWindow.h
)

# Create executable
add_executable(AudioAssistant ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(AudioAssistant
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::WebSockets
    Boost::system
    Boost::thread
    OpenSSL::SSL
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
    ${PORTAUDIO_LIBRARY}
)

target_include_directories(AudioAssistant PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${PORTAUDIO_INCLUDE_DIR}
)

# Server executable
add_executable(AudioServer
    src/server/PubSubBroker.cpp
    src/server/PubSubServer.cpp
)

target_link_libraries(AudioServer
    Boost::system
    Boost::thread
    nlohmann_json::nlohmann_json
)

# Tests
enable_testing()
add_subdirectory(tests)
find_package(GTest CONFIG REQUIRED)
