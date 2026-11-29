#include "test_utils.hpp"

SORT_TESTS(selection_sort, biv::selection_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
