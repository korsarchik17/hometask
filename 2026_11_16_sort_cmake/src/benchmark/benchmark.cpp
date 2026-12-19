#include "sort.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

#include "benchmark.hpp"

int main() {

    biv::NamedSort funcs_arr[] = {
        {"bubble_sort_classic", biv::bubble_sort_classic},
        {"bubble_sort_no_swapped_opt", biv::bubble_sort_no_swapped_opt},
        {"bubble_sort_bound_opt", biv::bubble_sort_bound_opt},

        {"shaker_sort", biv::shaker_sort},
        {"shaker_sort_bound_opt", biv::shaker_sort_bound_opt},

        {"odd_even_sort", biv::odd_even_sort},

        {"comb_sort", biv::comb_sort},

        {"selection_sort", biv::selection_sort},

        {"insertion_sort", biv::insertion_sort},
        {"insertion_sort_binary", biv::insertion_sort_binary},

        {"shell_sort", biv::shell_sort},

        {"quick_sort_median3", biv::quick_sort_median3},
        {"merge_sort", biv::merge_sort},
        {"heap_sort", biv::heap_sort},

        {"introsort", biv::introsort},
        {"msd_sort", biv::msd_sort},
        {"lsd_sort", biv::lsd_sort},
    };
    const int func_count = sizeof(funcs_arr) / sizeof(funcs_arr[0]);

    const int sizes[] = {10000, 100000};
    const int sizes_count = sizeof(sizes) / sizeof(sizes[0]);

    std::vector<std::vector<double>> times(func_count,
                                           std::vector<double>(sizes_count));

    for (int s = 0; s < sizes_count; s++) {
        std::vector<int> arr_to_check(sizes[s]);
        biv::generate_array(arr_to_check.data(), sizes[s]);

        for (int i = 0; i < func_count; i++) {
            times[i][s] =
                biv::check_sort(funcs_arr[i].func, arr_to_check.data(),
                                sizes[s]);
            std::cout << funcs_arr[i].name << " (" << sizes[s]
                      << "): " << times[i][s] << " s" << std::endl;
        }
    }

    biv::write_markdown("benchmark_results.md", funcs_arr, func_count, sizes,
                        sizes_count, times);

    return 0;
}

double biv::check_sort(void (*sort_func)(int *arr, const int size),
                       const int *arr, const int size) {
    std::vector<int> arr_copy(arr, arr + size);

    auto start = std::chrono::steady_clock::now();
    sort_func(arr_copy.data(), size);
    auto end = std::chrono::steady_clock::now();

    if (!std::is_sorted(arr_copy.begin(), arr_copy.end())) {
        return -1;
    }

    double duration = std::chrono::duration<double>(end - start).count();
    return duration;
}

void biv::generate_array(int *arr, const int size) {
    std::mt19937 generator(2026);
    for (int i = 0; i < size; i++) {
        arr[i] = generator() % 200000;
    }
}

void biv::write_markdown(const char *file_name, const NamedSort *funcs,
                         const int func_count, const int *sizes,
                         const int sizes_count,
                         const std::vector<std::vector<double>> &times) {
    std::ofstream file(file_name);

    file << "# Результаты замеров сортировок\n\n";
    file << "Время сортировки в секундах. Массивы из случайных чисел.\n\n";

    file << "| Сортировка |";
    for (int s = 0; s < sizes_count; s++) {
        file << " " << sizes[s] << " |";
    }
    file << "\n|---|";
    for (int s = 0; s < sizes_count; s++) {
        file << "---:|";
    }
    file << "\n";

    file << std::fixed << std::setprecision(6);
    for (int i = 0; i < func_count; i++) {
        file << "| " << funcs[i].name << " |";
        for (int s = 0; s < sizes_count; s++) {
            if (times[i][s] < 0) {
                file << " ошибка |";
            } else {
                file << " " << times[i][s] << " |";
            }
        }
        file << "\n";
    }
}
