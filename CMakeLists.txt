cmake_minimum_required(VERSION 4.3)
project(BlackjackCpp)

set(CMAKE_CXX_STANDARD 20)

# Core application library
add_library(BlackjackLib
        src/model/Player.cpp
        src/model/Game.cpp
        src/model/Shoe.cpp
        src/model/Card.cpp
        src/strategy/Strategy.h
        src/strategy/Move.cpp
        src/strategy/Move.h
        src/model/Hand.cpp
        src/model/Hand.h
        src/strategy/DealerStrategy.cpp
        src/strategy/DealerStrategy.h
        src/model/Turn.cpp
        src/model/Turn.h
        src/exceptions/InvalidEnumOptionException.h
        src/exceptions/InvalidSplitException.h
        src/utils/DeckFactory.cpp
        src/utils/DeckFactory.h
        src/exceptions/InvalidShoeInitializationException.h
        src/strategy/BasicStrategy.cpp
        src/strategy/BasicStrategy.h
        src/model/Round.cpp
        src/model/Round.h
        src/strategy/LivePlayerStrategy.cpp
        src/strategy/LivePlayerStrategy.h
        src/utils/GameIO.cpp
        src/utils/GameIO.h
        src/exceptions/EmptyShoeException.h
        src/controllers/GameController.cpp
        src/controllers/GameController.h
)

target_include_directories(
        BlackjackLib
        PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

# Main application
add_executable(
        BlackjackCpp
        src/main.cpp
)

target_link_libraries(
        BlackjackCpp
        PRIVATE
        BlackjackLib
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
add_executable(
        BlackjackCppTests
        tests/MainTest.cpp
        tests/model/CardTest.cpp
        tests/model/HandTest.cpp
        tests/model/PlayerTest.cpp
        tests/model/RoundTest.cpp
        tests/model/ShoeTest.cpp
        tests/model/TurnTest.cpp
        tests/TestUtilities.cpp
        tests/TestUtilities.h
        tests/strategy/BasicStrategyTest.cpp
        tests/strategy/DealerStrategyTest.cpp
        tests/strategy/HandValues.h
)

target_link_libraries(
        BlackjackCppTests
        PRIVATE
        BlackjackLib
        GTest::gtest_main
)

enable_testing()

# Register tests with CTest/CLion
include(GoogleTest)
gtest_discover_tests(BlackjackCppTests)