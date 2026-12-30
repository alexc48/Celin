cmake_minimum_required(VERSION 3.20)

project(engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(main 
    src/main.cpp 
    src/display.cpp 
    src/bitboard.cpp 
    src/input.cpp 
    src/board.cpp 
    src/movegen.cpp
    src/eval.cpp
    src/engine.cpp)

add_executable(perft
    src/perft.cpp
    src/movegen.cpp
    src/board.cpp
    src/bitboard.cpp
    src/input.cpp
    src/eval.cpp)

target_include_directories(main PRIVATE include)
target_include_directories(perft PRIVATE include)
if(MSVC)
    target_compile_options(main PRIVATE /W4 /permissive- /utf-8)
    target_compile_options(perft PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(main PRIVATE -Wall -Wextra -Wshadow -Wconversion)
    target_compile_options(perft PRIVATE -Wall -Wextra -Wshadow -Wconversion)
endif()