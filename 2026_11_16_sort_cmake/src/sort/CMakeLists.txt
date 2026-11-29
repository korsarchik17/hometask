# Динамическая библиотека (sort.dll на Windows, libsort.so на Linux)
add_library(${SORT_LIB} SHARED sort.cpp sort.hpp)

# Включает __declspec(dllexport) в sort.hpp только при сборке самой библиотеки
target_compile_definitions(${SORT_LIB} PRIVATE SORT_EXPORTS)

# Все, кто линкуется с библиотекой, автоматически увидят sort.hpp
target_include_directories(${SORT_LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
