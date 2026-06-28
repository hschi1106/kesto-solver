cmake_minimum_required(VERSION 3.16)

project(kesto-solver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(kesto_core
    src/board.cpp
    src/transition.cpp
    src/replay.cpp
    src/pruning.cpp
    src/heuristic.cpp
    src/solver.cpp
)

target_include_directories(kesto_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(kesto-solver
    src/main.cpp
)

target_link_libraries(kesto-solver PRIVATE kesto_core)

enable_testing()
add_subdirectory(tests)
