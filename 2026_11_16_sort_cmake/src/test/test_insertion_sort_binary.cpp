#include "test_utils.hpp"

SORT_TESTS(insertion_sort_binary, biv::insertion_sort_binary)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
