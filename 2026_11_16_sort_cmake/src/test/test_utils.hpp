#pragma once

#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

#include "sort.hpp"

// 4 тестовых случая для одной сортировки.
// NAME — имя набора тестов, FN — вызываемая функция сортировки.
// Результат сравниваем с эталоном std::sort.
#define SORT_TESTS(NAME, FN)                                                   \
    TEST(NAME, Equal_without_equal_elements) {                                 \
        std::vector<int> v(500);                                               \
        std::iota(v.begin(), v.end(), -250);                                   \
        std::mt19937 gen(1);                                                   \
        std::shuffle(v.begin(), v.end(), gen);                                 \
        std::vector<int> expected = v;                                         \
        std::sort(expected.begin(), expected.end());                           \
        FN(v.data(), static_cast<int>(v.size()));                              \
        ASSERT_EQ(v, expected);                                                \
    }                                                                          \
                                                                               \
    TEST(NAME, With_equal_elements) {                                          \
        std::vector<int> v(500);                                               \
        std::mt19937 gen(2);                                                   \
        for (auto& x : v) x = static_cast<int>(gen() % 5);                     \
        std::vector<int> expected = v;                                         \
        std::sort(expected.begin(), expected.end());                           \
        FN(v.data(), static_cast<int>(v.size()));                              \
        ASSERT_EQ(v, expected);                                                \
    }                                                                          \
                                                                               \
    TEST(NAME, Sorted_and_reversed) {                                          \
        std::vector<int> sorted(300);                                          \
        std::iota(sorted.begin(), sorted.end(), 0);                            \
        std::vector<int> v = sorted;                                           \
        FN(v.data(), static_cast<int>(v.size()));                              \
        ASSERT_EQ(v, sorted);                                                  \
        std::reverse(v.begin(), v.end());                                      \
        FN(v.data(), static_cast<int>(v.size()));                              \
        ASSERT_EQ(v, sorted);                                                  \
    }                                                                          \
                                                                               \
    TEST(NAME, Empty_single_and_two_elements) {                                \
        int dummy[1] = {0};                 /* пустой массив, но не nullptr */ \
        FN(dummy, 0);                                                          \
        ASSERT_EQ(dummy[0], 0);                                                \
        int one[1] = {42};                                                     \
        FN(one, 1);                                                            \
        ASSERT_EQ(one[0], 42);                                                 \
        int two[2] = {2, 1};                                                   \
        FN(two, 2);                                                            \
        ASSERT_EQ(two[0], 1);                                                  \
        ASSERT_EQ(two[1], 2);                                                  \
    }
