# Test suite for Audio Assistant
cmake_minimum_required(VERSION 3.20)

# Find Google Test
find_package(GTest REQUIRED)
include(GoogleTest)

# Create test executable
add_executable(AudioAssistantTests
    AudioCaptureTest.cpp
    PubSubBrokerTest.cpp
    IntegrationTest.cpp
)

# Link against main project sources and Google Test
target_link_libraries(AudioAssistantTests
    GTest::GTest
    GTest::Main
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

# Include directories
target_include_directories(AudioAssistantTests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${PORTAUDIO_INCLUDE_DIR}
)

# Compile the same source files that are used in the main executable
target_sources(AudioAssistantTests PRIVATE
    ../src/audio/AudioCapture.cpp
    ../src/audio/AudioObserver.cpp
    ../src/network/WebSocketClient.cpp
    ../src/network/PubSubClient.cpp
    ../src/server/PubSubBroker.cpp
    ../src/server/PubSubServer.cpp
)

# Discover and register tests
gtest_discover_tests(AudioAssistantTests)

# Enable testing
enable_testing()
