#pragma once

#include <string>
#include <vector>

namespace biv {

using sort_function = void (*)(int*, const int);

struct SortInfo {
    std::string name;
    sort_function function;
};

std::vector<int> create_random_array(const int size);

double measure_sort_time(sort_function function, const std::vector<int>& source);

void write_results(const std::string& file_name,
                   const std::vector<SortInfo>& sorts,
                   const std::vector<int>& sizes);

}
