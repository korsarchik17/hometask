cmake_minimum_required(VERSION 3.20)
project(SortingLib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# Полезный ключик для тех, кто использует Visual Studio.
set(CMAKE_SUPPRESS_REGENERATION true)

enable_testing()

set(BUILD_GMOCK OFF)
add_subdirectory(../lib/googletest lib/googletest)

add_subdirectory(sort)
add_subdirectory(benchmark)
add_subdirectory(test)