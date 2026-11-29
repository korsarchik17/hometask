# Корневой CMakeLists.txt (build.bat запускает cmake именно на эту папку)
cmake_minimum_required(VERSION 3.14)
project(sort_cmake CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Полезный ключик для тех, кто использует Visual Studio.
set(CMAKE_SUPPRESS_REGENERATION true)

# Для замеров времени нужна оптимизированная сборка
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Все exe и dll кладём в одну папку bin, чтобы exe находили sort.dll
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# googletest лежит в ../lib/googletest (папка lib в .gitignore)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)             # gmock не подключаем
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)   # нужно для Visual Studio
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../lib/googletest ${CMAKE_BINARY_DIR}/googletest)

# Имя нашей библиотеки: тесты и замеры подключают её через ${SORT_LIB}
set(SORT_LIB sort)

enable_testing()

add_subdirectory(sort)       # библиотека сортировок
add_subdirectory(test)       # тесты на googletest
add_subdirectory(benchmark)  # замеры времени
