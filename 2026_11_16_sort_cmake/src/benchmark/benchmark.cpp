#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "sort.hpp"

using SortFn = void (*)(int*, const int);

struct Item {
    const char* name;
    SortFn fn;
};

// Возвращает время сортировки копии массива в миллисекундах (или -1, если результат неверный)
static double measure(SortFn fn, const std::vector<int>& source) {
    std::vector<int> copy = source;  // у каждой сортировки своя копия
    const auto start = std::chrono::steady_clock::now();
    fn(copy.data(), static_cast<int>(copy.size()));
    const auto finish = std::chrono::steady_clock::now();
    if (!std::is_sorted(copy.begin(), copy.end())) return -1.0;
    return std::chrono::duration<double, std::milli>(finish - start).count();
}

int main() {
    const Item items[] = {
        {"Пузырёк классический", biv::bubble_sort_classic},
        {"Пузырёк с выходом без обменов", biv::bubble_sort_no_swapped_opt},
        {"Пузырёк с правой границей", biv::bubble_sort_bound_opt},
        {"Шейкерная", biv::shaker_sort},
        {"Шейкерная с границей", biv::shaker_sort_bound_opt},
        {"Чёт-нечет", biv::odd_even_sort},
        {"Расчёской", biv::comb_sort},
        {"Выбором", biv::selection_sort},
        {"Вставками", biv::insertion_sort},
        {"Вставками (бинарный поиск)", biv::insertion_sort_binary},
        {"Шелла", biv::shell_sort},
        {"Быстрая (медиана трёх)", biv::quick_sort_median3},
        {"Слиянием", biv::merge_sort},
        {"Пирамидальная", biv::heap_sort},
    };
    const int sizes[] = {10000, 100000};

    std::mt19937 gen(2026);
    std::vector<std::vector<int>> sources;
    for (const int n : sizes) {
        std::vector<int> a(n);
        for (auto& x : a) x = static_cast<int>(gen());
        sources.push_back(a);
    }

    std::ostringstream out;
    out << "# Результаты замеров сортировок\n\n";
    out << "Массивы случайных `int`, время в миллисекундах (один запуск).\n\n";
    out << "| Сортировка | 10 000 | 100 000 |\n|---|---:|---:|\n";

    for (const auto& it : items) {
        out << "| " << it.name << " |";
        for (const auto& src : sources) {
            const double t = measure(it.fn, src);
            char buf[64];
            if (t < 0) std::snprintf(buf, sizeof buf, " ОШИБКА |");
            else       std::snprintf(buf, sizeof buf, " %.3f |", t);
            out << buf;
        }
        out << "\n";
        std::fprintf(stderr, "готово: %s\n", it.name);
    }

    std::printf("%s", out.str().c_str());
    std::ofstream("benchmark_results.md") << out.str();
    return 0;
}
