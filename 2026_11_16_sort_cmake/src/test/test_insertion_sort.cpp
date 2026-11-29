#include "test_utils.hpp"

SORT_TESTS(insertion_sort, biv::insertion_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
