#include "test_utils.hpp"

SORT_TESTS(bubble_sort_no_swapped_opt, biv::bubble_sort_no_swapped_opt)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
