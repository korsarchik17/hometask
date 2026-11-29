#include "test_utils.hpp"

SORT_TESTS(merge_sort, biv::merge_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
