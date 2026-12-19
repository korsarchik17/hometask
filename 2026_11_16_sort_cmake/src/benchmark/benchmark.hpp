#pragma once

#include <vector>

namespace biv {
struct NamedSort {
    const char *name;
    void (*func)(int *, const int);
};

double check_sort(void (*sort_func)(int *arr, const int size), const int *arr,
                  const int size);
void generate_array(int *arr, const int size);
void write_markdown(const char *file_name, const NamedSort *funcs,
                    const int func_count, const int *sizes,
                    const int sizes_count,
                    const std::vector<std::vector<double>> &times);
} // namespace biv
