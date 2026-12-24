#include <gtest/gtest.h>

#include "sort.hpp"

TEST(bubble_sort_no_swapped_opt, without_equal_elements) {
    int actual[] = {1,8,2,5,3,11};
    const int actual_size = sizeof(actual) / sizeof(actual[0]);
    int expected[] = {1,2,3,5,8,11};

    biv::bubble_sort_no_swapped_opt(actual, actual_size);

    for (int i = 0; i < actual_size; i++) {
        ASSERT_EQ(expected[i], actual[i])
        << "Массив ожидаемый и отсортированный отличаются в элементе с индексом "
        << i << ": "
        << "есть " << actual[i]
        << ", а должен быть " << expected[i];
    }
}


TEST(bubble_sort_no_swapped_opt, repeated_values_and_zero) {
    int actual[] = {101, 2, 0, 10, 2, 101, 0, 1};
    const int expected[] = {0, 0, 1, 2, 2, 10, 101, 101};
    const int size = sizeof(actual) / sizeof(actual[0]);
    static_assert(sizeof(actual) == sizeof(expected));

    biv::bubble_sort_no_swapped_opt(actual, size);

    for (int i = 0; i < size; ++i) {
        ASSERT_EQ(expected[i], actual[i]) << "i = " << i;
    }
}

TEST(bubble_sort_no_swapped_opt, reverse_order) {
    int actual[] = {20, 19, 18, 17, 16, 15, 14, 13, 12, 11,
                    10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    const int size = sizeof(actual) / sizeof(actual[0]);

    biv::bubble_sort_no_swapped_opt(actual, size);

    for (int i = 0; i < size; ++i) {
        ASSERT_EQ(i + 1, actual[i]) << "i = " << i;
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}