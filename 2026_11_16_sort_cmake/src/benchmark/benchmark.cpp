#include "benchmark.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

#include "sort.hpp"

namespace biv {

std::vector<int> create_random_array(const int size) {
    std::mt19937 generator(2026);
    std::vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = generator() % 1000000;
    }
    return arr;
}

double measure_sort_time(sort_function function, const std::vector<int>& source) {
    std::vector<int> arr = source;

    auto start = std::chrono::steady_clock::now();
    function(arr.data(), static_cast<int>(arr.size()));
    auto finish = std::chrono::steady_clock::now();

    if (!std::is_sorted(arr.begin(), arr.end())) {
        return -1;
    }

    std::chrono::duration<double, std::milli> time = finish - start;
    return time.count();
}

void write_results(const std::string& file_name,
                   const std::vector<SortInfo>& sorts,
                   const std::vector<int>& sizes) {
    std::vector<std::vector<int>> arrays;
    for (int size : sizes) {
        arrays.push_back(create_random_array(size));
    }

    std::ofstream file(file_name);
    file << "# Результаты замеров сортировок\n\n";
    file << "Время сортировки в миллисекундах. Массивы из случайных чисел.\n\n";

    file << "| Сортировка |";
    for (int size : sizes) {
        file << " " << size << " |";
    }
    file << "\n|---|";
    for (size_t i = 0; i < sizes.size(); i++) {
        file << "---:|";
    }
    file << "\n";

    file << std::fixed << std::setprecision(3);
    int done = 0;
    for (const SortInfo& sort : sorts) {
        file << "| " << sort.name << " |";
        for (const std::vector<int>& arr : arrays) {
            double time = measure_sort_time(sort.function, arr);
            if (time < 0) {
                file << " ошибка |";
            } else {
                file << " " << time << " |";
            }
        }
        file << "\n";

        done++;
        std::cout << "done " << done << " of " << sorts.size() << std::endl;
    }
}

}

int main() {
    std::vector<biv::SortInfo> sorts = {
        {"Пузырёк классический", biv::bubble_sort_classic},
        {"Пузырёк с выходом без обменов", biv::bubble_sort_no_swapped_opt},
        {"Пузырёк с правой границей", biv::bubble_sort_bound_opt},
        {"Шейкерная", biv::shaker_sort},
        {"Шейкерная с правой границей", biv::shaker_sort_bound_opt},
        {"Чёт-нечет", biv::odd_even_sort},
        {"Расчёской", biv::comb_sort},
        {"Выбором", biv::selection_sort},
        {"Вставками", biv::insertion_sort},
        {"Вставками с бинарным поиском", biv::insertion_sort_binary},
        {"Шелла", biv::shell_sort},
        {"Быстрая (медиана трёх)", biv::quick_sort_median3},
        {"Слиянием", biv::merge_sort},
        {"Пирамидальная", biv::heap_sort},
    };

    std::vector<int> sizes = {10000, 100000};

    biv::write_results("benchmark_results.md", sorts, sizes);

    return 0;
}
