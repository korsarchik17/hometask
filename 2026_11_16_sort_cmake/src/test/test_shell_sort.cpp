#include "test_utils.hpp"

SORT_TESTS(shell_sort, biv::shell_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
