add_library(sort SHARED sort.cpp)
target_compile_definitions(sort PRIVATE SORT_EXPORTS)
target_include_directories(sort PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")