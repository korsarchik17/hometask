#pragma once

namespace biv {
    void bubble_sort_classic(int* arr, const int size);
    void bubble_sort_no_swapped_opt(int* arr, const int size);
    void bubble_sort_bound_opt(int* arr, const int size);
    void shaker_sort(int* arr, const int size);
    void shaker_sort_bound_opt(int* arr, const int size);
    void odd_even_sort(int* arr, const int size);
    void comb_sort(int* arr, const int size);
    void selection_sort(int* arr, const int size);
    void insertion_sort(int* arr, const int size);
    void insertion_sort_binary(int* arr, const int size);
    void shell_sort(int* arr, const int size);
    void quick_sort_median3(int* arr, const int size);
    void merge_sort(int* arr, const int size);
    void heap_sort(int* arr, const int size);
    void introsort(int* arr, const int size);
    void msd_sort(int* arr, const int size);
    void lsd_sort(int* arr, const int size);
}
