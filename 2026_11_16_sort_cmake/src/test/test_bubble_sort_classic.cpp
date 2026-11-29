#include "test_utils.hpp"

SORT_TESTS(bubble_sort_classic, biv::bubble_sort_classic)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
