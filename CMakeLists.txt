cmake_minimum_required(VERSION 3.20)
project(glance VERSION 0.1.0 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for clangd/IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Include CMake modules
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Find required packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia)
find_package(portaudio REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(spdlog REQUIRED)
find_package(httplib REQUIRED)

# Enable Qt MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Whisper.cpp integration via FetchContent
include(FetchContent)
FetchContent_Declare(
    whisper
    GIT_REPOSITORY https://github.com/ggerganov/whisper.cpp.git
    GIT_TAG v1.5.4
    GIT_SHALLOW TRUE
)
set(WHISPER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(whisper)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
    # Remove /WX for now to allow warnings during development
    add_compile_options(/utf-8)  # Enable UTF-8 source encoding
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Source files
set(GLANCE_SOURCES
    src/main.cpp
    src/audio/AudioCapture.cpp
    src/audio/AudioBuffer.cpp
    src/audio/VoiceActivityDetector.cpp
    src/transcription/TranscriptionEngine.cpp
    src/transcription/ModelLoader.cpp
    src/network/LLMClient.cpp
    src/network/RequestBuilder.cpp
    src/core/AudioManager.cpp
    src/core/ConfigManager.cpp
    src/core/Logger.cpp
    src/ui/MainWindow.cpp
    src/ui/AudioVisualizer.cpp
    src/ui/SettingsDialog.cpp
    src/utils/ErrorHandler.cpp
    src/utils/PerformanceTimer.cpp
)

# Header files
set(GLANCE_HEADERS
    src/audio/AudioCapture.h
    src/audio/AudioBuffer.h
    src/audio/VoiceActivityDetector.h
    src/transcription/TranscriptionEngine.h
    src/transcription/ModelLoader.h
    src/network/LLMClient.h
    src/network/RequestBuilder.h
    src/core/AudioManager.h
    src/core/ConfigManager.h
    src/core/Logger.h
    src/ui/MainWindow.h
    src/ui/AudioVisualizer.h
    src/ui/SettingsDialog.h
    src/utils/ErrorHandler.h
    src/utils/PerformanceTimer.h
    include/glance/Version.h
)

# UI files
set(GLANCE_UI_FILES
    src/ui/MainWindow.ui
    src/ui/SettingsDialog.ui
)

# Resource files
set(GLANCE_RESOURCES
    resources/resources.qrc
)

# Main executable
qt_add_executable(glance
    ${GLANCE_SOURCES}
    ${GLANCE_HEADERS}
    ${GLANCE_UI_FILES}
    ${GLANCE_RESOURCES}
)

# Include directories
target_include_directories(glance PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link libraries
target_link_libraries(glance PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Multimedia
    portaudio
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    httplib::httplib
    whisper
)

# Windows specific settings
if(WIN32)
    set_target_properties(glance PROPERTIES
        WIN32_EXECUTABLE ON
    )
endif()

# Installation rules
install(TARGETS glance
    RUNTIME DESTINATION bin
)

install(FILES models/ggml-base.en.bin
    DESTINATION share/glance/models
    OPTIONAL
)

# Enable testing
enable_testing()
add_subdirectory(tests)

# CPack configuration for packaging
include(InstallRequiredSystemLibraries)
set(CPACK_PACKAGE_NAME "Glance")
set(CPACK_PACKAGE_VENDOR "Glance AI")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "AI Voice Assistant")
set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_PACKAGE_INSTALL_DIRECTORY "Glance")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")

if(WIN32)
    set(CPACK_GENERATOR "NSIS;ZIP")
    set(CPACK_NSIS_DISPLAY_NAME "Glance AI Assistant")
    set(CPACK_NSIS_PACKAGE_NAME "Glance")
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
endif()

include(CPack)
