cmake_minimum_required(VERSION 4.3)
project(BlackjackCpp)

set(CMAKE_CXX_STANDARD 20)

# Main application
add_executable(BlackjackCpp
        src/main.cpp
)

# GoogleTest
include(FetchContent)

FetchContent_Declare(
        googletest
        # Current Release v1.18.0 
        URL https://github.com/google/googletest/archive/063de7e9578f82b369302001269680b4b1553359.zip
)

FetchContent_MakeAvailable(googletest)

# Test executable
add_executable(BlackjackCppTests
        tests/MainTest.cpp
)

target_link_libraries(
        BlackjackCppTests
        PRIVATE
        GTest::gtest_main
)

# Register tests with CTest/CLion
include(GoogleTest)
gtest_discover_tests(BlackjackCppTests)