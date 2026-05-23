cmake_minimum_required(VERSION 3.16)

project(proc_monitor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(procmon_core
    src/cpu.cpp
    src/memory.cpp
    src/load.cpp
    src/network.cpp
    src/disk.cpp
    src/process.cpp
    src/format.cpp
    src/dashboard.cpp
)

target_include_directories(procmon_core PUBLIC include)
target_compile_options(procmon_core PRIVATE -Wall -Wextra -pedantic)

add_executable(procmon src/main.cpp)
target_link_libraries(procmon PRIVATE procmon_core)
target_compile_options(procmon PRIVATE -Wall -Wextra -pedantic)

enable_testing()

add_executable(procmon_tests tests/test_parsers.cpp)
target_link_libraries(procmon_tests PRIVATE procmon_core)
target_compile_options(procmon_tests PRIVATE -Wall -Wextra -pedantic)

add_test(NAME parser_tests COMMAND procmon_tests)
