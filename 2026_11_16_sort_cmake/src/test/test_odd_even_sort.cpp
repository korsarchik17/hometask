#include "test_utils.hpp"

SORT_TESTS(odd_even_sort, biv::odd_even_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
