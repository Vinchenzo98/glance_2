cmake_minimum_required(VERSION 3.20)

# Find GTest
find_package(GTest REQUIRED)

# Enable testing
enable_testing()

# Test sources
set(TEST_SOURCES
    unit/AudioBufferTest.cpp
    unit/VADTest.cpp
    unit/ConfigManagerTest.cpp
)

# Create test executable
add_executable(glance_tests ${TEST_SOURCES})

# Include directories
target_include_directories(glance_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/include
)

# Link libraries
target_link_libraries(glance_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    Qt6::Core
    portaudio
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)

# Add test
add_test(NAME glance_tests COMMAND glance_tests)

# Copy test data
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/testdata
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
