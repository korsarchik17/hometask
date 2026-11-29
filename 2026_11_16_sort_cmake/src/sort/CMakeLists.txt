add_library(${SORT_LIB} SHARED sort.cpp sort.hpp)

target_compile_definitions(${SORT_LIB} PRIVATE SORT_EXPORTS)

target_include_directories(${SORT_LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
