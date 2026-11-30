cmake_minimum_required(VERSION 3.25)

project(tictactoe_view LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main application
add_executable(main main.cpp)

target_include_directories(main PRIVATE solution)

# Google Test library
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

# Test application
add_executable(g-tests g-tests.cpp)

target_include_directories(g-tests PRIVATE .)

target_link_libraries(g-tests PRIVATE GTest::gtest_main)

# CTest integration
enable_testing()

include(GoogleTest)

gtest_discover_tests(g-tests)
