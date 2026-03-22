cmake_minimum_required(VERSION 3.10)

project(BowlingScoreCalculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_library(bowling_lib
    src/Roll.cpp
    src/Frame.cpp
    src/BowlingGame.cpp
    src/BowlingGameParser.cpp
    src/FrameScorer.cpp
    src/BowlingGameScorer.cpp
)

add_executable(bowling_calculator src/main.cpp)
target_link_libraries(bowling_calculator PRIVATE bowling_lib)

include(FetchContent)
FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.13.0
)
FetchContent_MakeAvailable(Catch2)
add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE bowling_lib Catch2::Catch2WithMain)
