#pragma once

// Экспорт функций из dll на Windows (на Linux макрос пустой).
#if defined(_WIN32)
    #ifdef SORT_EXPORTS
        #define SORT_API __declspec(dllexport)
    #else
        #define SORT_API __declspec(dllimport)
    #endif
#else
    #define SORT_API
#endif

// Все функции сортируют массив arr из size элементов по возрастанию.
// Считаем, что arr != nullptr, но size может быть равен 0.
namespace biv {
    SORT_API void bubble_sort_classic(int* arr, const int size);
    SORT_API void bubble_sort_no_swapped_opt(int* arr, const int size);
    SORT_API void bubble_sort_bound_opt(int* arr, const int size);
    SORT_API void shaker_sort(int* arr, const int size);
    SORT_API void shaker_sort_bound_opt(int* arr, const int size);
    SORT_API void odd_even_sort(int* arr, const int size);
    SORT_API void comb_sort(int* arr, const int size);
    SORT_API void selection_sort(int* arr, const int size);
    SORT_API void insertion_sort(int* arr, const int size);
    SORT_API void insertion_sort_binary(int* arr, const int size);
    SORT_API void shell_sort(int* arr, const int size);
    SORT_API void quick_sort_median3(int* arr, const int size);
    SORT_API void merge_sort(int* arr, const int size);
    SORT_API void heap_sort(int* arr, const int size);
}
