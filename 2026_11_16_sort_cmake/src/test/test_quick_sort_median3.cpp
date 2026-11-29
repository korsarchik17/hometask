#include "test_utils.hpp"

SORT_TESTS(quick_sort_median3, biv::quick_sort_median3)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
